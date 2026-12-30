; Generated native x86-64 assembly.
far_zip_space:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push -1
        pop rbx
        cmp edi, 16859136
        ja kfar_LBB0_4
        cmp qword[arc+36936], 0
        jne kfar_LBB0_4
        mov r14d, edi
        mov rax, qword[client_prefix]
        add rax, r14
        mov ecx, dword[client_width]
        mov edx, dword[client_height]
        imul rdx, rcx
        lea rdx, [rax + 4*rdx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kfar_LBB0_4
        mov qword[arc+36936], r14
        mov rbx, qword[client_prefix]
        add rbx, r14
        mov qword[client_prefix], rbx
        add rbx, rax
        mov qword[frame], rbx
        sub rbx, r14
kfar_LBB0_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
kfar_LCPI1_0:
        db 16 dup 0
kfar_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rdi
        or qword[prefs], -1
        mov qword[client_prefix], 2629744
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 4037744
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB1_531
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], 800
        mov dword[client_height], 440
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
        je kfar_LBB1_531
        or dword[scroll_pane], -1
        mov qword[panes], r14
        or qword[view], -1
        lea rdi, [media_generation]
        call read_volumes
        mov qword[volume_mask], rax
        mov rax, qword[panes]
        push 2
        pop rcx
        mov dword[rax + 1318968], ecx
        mov dword[rax + 4096], ecx
        or dword[prefs+56], -1
        lea rdx, [kfar_L_str]
        xor r13d, r13d
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[prefs], rax
        test rax, rax
        js kfar_LBB1_22
        lea rcx, [kfar_L_str_1]
        push 10
        pop r14
        push 29
        pop r13
        mov rdi, r14
        mov rsi, r13
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rdx, qword[prefs]
        lea rcx, [kfar_L_str_2]
        mov rdi, r14
        mov rsi, r13
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rdx, qword[prefs]
        lea rcx, [kfar_L_str_3]
        mov rdi, r14
        mov rsi, r13
        xor r13d, r13d
        xor r8d, r8d
        call native_call
        test r12, r12
        jle kfar_LBB1_22
        test r15, r15
        jle kfar_LBB1_22
        mov qword[rbp - 88], rax
        mov qword[rbp - 48], rbx
        mov qword[prefs+16], r12
        mov rdx, qword[prefs]
        lea rcx, [kfar_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kfar_LBB1_7
        mov qword[prefs+24], rax
kfar_LBB1_7:
        lea rbx, [panel_keys]
        lea r14, [prefs]
        xor r12d, r12d
        xor r13d, r13d
kfar_LBB1_8:
        cmp r12, 5259488
        je kfar_LBB1_13
        mov rdx, qword[rbx]
        xor ecx, ecx
        cmp r13, 2
        setb cl
        add ecx, ecx
        lea rdi, [settings_path]
        lea rsi, [kfar_L_str_5]
        call r15
        cmp r13, 1
        ja kfar_LBB1_11
        lea ecx, [rax - 1]
        cmp ecx, 4
        push 2
        pop rcx
        cmovae eax, ecx
        mov rcx, qword[panes]
        mov dword[rcx + r12 + 4096], eax
        jmp kfar_LBB1_12
kfar_LBB1_11:
        cmp eax, 14
        mov ecx, 0
        cmovae eax, ecx
        mov rcx, qword[panes]
        mov dword[rcx + r12 - 2625632], eax
kfar_LBB1_12:
        mov dword[r14 + 4*r13 + 40], eax
        inc r13
        add r12, 1314872
        add rbx, 8
        jmp kfar_LBB1_8
kfar_LBB1_13:
        lea rdi, [settings_path]
        lea rsi, [kfar_L_str_6]
        lea rdx, [kfar_L_str_7]
        lea rcx, [rbp - 176]
        push 16
        pop r8
        xor r9d, r9d
        call qword[prefs+16]
        test eax, eax
        mov rbx, qword[rbp - 48]
        mov r13d, 0
        jne kfar_LBB1_20
        lea rsi, [kfar_L_str_8]
        lea rdi, [rbp - 176]
        call compare_text
        test eax, eax
        jne kfar_LBB1_16
        and dword[prefs+56], 0
kfar_LBB1_16:
        lea rsi, [kfar_L_str_9]
        lea rdi, [rbp - 176]
        call compare_text
        test eax, eax
        jne kfar_LBB1_18
        mov dword[prefs+56], 1
kfar_LBB1_18:
        lea rsi, [kfar_L_str_10]
        lea rdi, [rbp - 176]
        call compare_text
        test eax, eax
        jne kfar_LBB1_20
        mov dword[prefs+56], 2
kfar_LBB1_20:
        mov rax, qword[media_generation]
        mov qword[prefs+8], rax
        mov rax, qword[rbp - 88]
        test rax, rax
        jle kfar_LBB1_22
        mov qword[prefs+32], rax
kfar_LBB1_22:
        mov rax, qword[volume_mask]
        bsf r14, rax
        cmove r14d, r13d
        mov rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov edi, 1314872
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov al, byte[rbx]
        cmp al, 47
        jne kfar_LBB1_24
kfar_LBB1_23:
        mov rdi, qword[panes]
        mov rsi, rbx
        call open_initial_directory
        jmp kfar_LBB1_26
kfar_LBB1_24:
        add al, -48
        cmp al, 5
        ja kfar_LBB1_26
        cmp byte[rbx + 1], 58
        je kfar_LBB1_23
kfar_LBB1_26:
        push 16
        pop r12
        call far_paint
        lea r15, [rbp - 176]
kfar_LBB1_27:
        mov edi, dword[dialog]
        cmp dword[info], 0
        je kfar_LBB1_29
        xor eax, eax
        jmp kfar_LBB1_32
kfar_LBB1_29:
        cmp edi, 14
        jne kfar_LBB1_31
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rax, [rax + 4*rax]
        jmp kfar_LBB1_32
kfar_LBB1_31:
        cmp dword[scroll_pane], 0
        push 20
        pop rax
        push 1
        pop rcx
        cmovns rax, rcx
kfar_LBB1_32:
        movzx esi, byte[retry_resize]
        xor esi, 1
        shl esi, 12
        or rsi, 539
        mov ecx, dword[vf+4108]
        or ecx, dword[scan+12304]
        mov ecx, 0
        cmovne rax, rcx
        cmp dword[arc+32800], 0
        mov rdx, rax
        cmovne rdx, rcx
        mov dword[rbp - 88], edi
        cmp edi, 19
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB1_531
        mov r14, rax
        mov eax, dword[dialog]
        cmp eax, 18
        je kfar_LBB1_44
        cmp eax, 19
        jne kfar_LBB1_47
        mov rdi, r15
        call read_volumes
        mov rcx, qword[rbp - 176]
        cmp rcx, qword[media_generation]
        jne kfar_LBB1_48
        cmp rax, qword[volume_mask]
        jne kfar_LBB1_48
        cmp dword[arc+32800], 0
        je kfar_LBB1_76
        cmp dword[arc+32820], 0
        mov eax, dword[arc+32776]
        mov edi, dword[arc+32804]
        mov rcx, qword[arc]
        je kfar_LBB1_106
        imul rdx, rdi, 8232
        add rdx, rcx
        add rdx, 27
kfar_LBB1_40:
        cmp rdi, rax
        jae kfar_LBB1_105
        lea esi, [rdi + 1]
        mov dword[arc+32804], esi
        cmp byte[rdx], 0
        je kfar_LBB1_43
        test byte[rdx - 11], 1
        jne kfar_LBB1_190
kfar_LBB1_43:
        add rdx, 8232
        inc rdi
        jmp kfar_LBB1_40
kfar_LBB1_44:
        mov rdi, r15
        call kfm_media
        mov rax, qword[rbp - 176]
        xor ebx, ebx
        cmp rax, qword[ed+72]
        je kfar_LBB1_51
        cmp dword[ed+64], 0
        jne kfar_LBB1_51
        mov dword[ed+64], 1
        lea rax, [kfar_L_str_173]
        jmp kfar_LBB1_49
kfar_LBB1_47:
        call update_media
        mov ebx, eax
        jmp kfar_LBB1_51
kfar_LBB1_48:
        call zip_leave
        lea rax, [kfar_L_str_169]
kfar_LBB1_49:
        mov qword[status], rax
kfar_LBB1_50:
        push 1
        pop rbx
kfar_LBB1_51:
        test ebx, ebx
        je kfar_LBB1_58
        cmp dword[scan+12304], 0
        je kfar_LBB1_54
        call scan_stop
kfar_LBB1_54:
        call close_actions
        mov byte[menu_open], 0
        mov eax, dword[dialog]
        test eax, eax
        jne kfar_LBB1_56
        and dword[screen_number], 0
        call screen_media
        mov eax, dword[dialog]
kfar_LBB1_56:
        and dword[vf+4108], 0
        mov byte[quick_active], 0
        xor ecx, ecx
        cmp eax, 18
        jne kfar_LBB1_59
        push 18
        pop rax
        jmp kfar_LBB1_60
kfar_LBB1_58:
        mov eax, dword[dialog]
        mov ecx, dword[vf+4108]
        jmp kfar_LBB1_60
kfar_LBB1_59:
        and dword[vf+4104], 0
kfar_LBB1_60:
        cmp eax, 21
        jne kfar_LBB1_66
        cmp dword[scan+12304], 0
        je kfar_LBB1_66
        test ecx, ecx
        je kfar_LBB1_68
        call file_search_tick
        test eax, eax
        je kfar_LBB1_71
        cmp dword[view+60], 0
        je kfar_LBB1_72
        mov dword[scan+12308], 1
        jmp kfar_LBB1_74
kfar_LBB1_66:
        test ecx, ecx
        je kfar_LBB1_116
        call file_search_tick
        mov ebx, eax
        jmp kfar_LBB1_116
kfar_LBB1_68:
        mov r12d, dword[scan+12316]
        test r12, r12
        je kfar_LBB1_75
        add r12, qword[transfer]
        mov rdx, qword[scan+12344]
        test rdx, rdx
        js kfar_LBB1_77
        mov ecx, dword[scan+12336]
        mov eax, dword[scan+12340]
        cmp ecx, eax
        je kfar_LBB1_78
        jmp kfar_LBB1_82
kfar_LBB1_71:
        xor ebx, ebx
        jmp kfar_LBB1_116
kfar_LBB1_72:
        cmp qword[view+40], 0
        je kfar_LBB1_74
        lea rdi, [scan+8192]
        xor esi, esi
        push 1
        pop rdx
        call scan_add
kfar_LBB1_74:
        mov rsi, qword[view]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[view], -1
        and qword[status], 0
        push 1
        pop rbx
        jmp kfar_LBB1_116
kfar_LBB1_75:
        call scan_stop
        jmp kfar_LBB1_115
kfar_LBB1_76:
        xor ebx, ebx
        jmp kfar_LBB1_51
kfar_LBB1_77:
        lea rsi, [r12 + 4]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, rax
        mov qword[scan+12344], rax
        and qword[scan+12336], 0
        push -1
        pop rax
        test rdx, rdx
        js kfar_LBB1_79
kfar_LBB1_78:
        mov r8d, 16384
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
kfar_LBB1_79:
        lea rcx, [rax - 1]
        cmp rcx, 16383
        ja kfar_LBB1_110
        mov ecx, eax
        and ecx, 1023
        jne kfar_LBB1_110
        and dword[scan+12336], 0
        shr rax, 10
        mov dword[scan+12340], eax
        xor ecx, ecx
kfar_LBB1_82:
        add r12, 4
kfar_LBB1_83:
        cmp ecx, eax
        jae kfar_LBB1_115
        lea eax, [rcx + 1]
        mov dword[scan+12336], eax
        mov r13d, ecx
        shl r13, 10
        lea rax, [read_buffer]
        cmp byte[r13 + rax + 32], 0
        je kfar_LBB1_86
        lea rbx, [rax + r13]
        add rbx, 32
        jmp kfar_LBB1_87
kfar_LBB1_86:
        lea rsi, [rax + r13]
        add rsi, 16
        mov rdi, r15
        call alias_name
        mov rbx, r15
kfar_LBB1_87:
        mov rdi, rbx
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfar_LBB1_103
        mov rdi, rbx
        mov esi, 984
        call ft_name
        test eax, eax
        je kfar_LBB1_103
        lea rdi, [scan+8192]
        mov rsi, r12
        mov rdx, rbx
        call child_path
        test eax, eax
        je kfar_LBB1_103
        lea rax, [read_buffer]
        add rax, r13
        mov r15b, byte[rax]
        mov rdi, rbx
        lea rsi, [scan]
        call match_mask
        mov cl, byte[scan+4096]
        test r15b, 16
        jne kfar_LBB1_94
        test eax, eax
        je kfar_LBB1_96
        test cl, cl
        jne kfar_LBB1_96
        lea rdi, [scan+8192]
        xor esi, esi
        push 1
        pop rdx
        jmp kfar_LBB1_95
kfar_LBB1_94:
        test eax, eax
        setne al
        test cl, cl
        sete cl
        and cl, al
        movzx edx, cl
        lea rdi, [scan+8192]
        push 1
        pop rsi
kfar_LBB1_95:
        call scan_add
        lea r15, [rbp - 176]
        jmp kfar_LBB1_104
kfar_LBB1_96:
        test eax, eax
        lea r15, [rbp - 176]
        je kfar_LBB1_104
        lea rax, [read_buffer]
        cmp qword[r13 + rax + 8], 0
        je kfar_LBB1_104
        push 4
        pop rdi
        lea rsi, [scan+8192]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[view], rax
        test rax, rax
        js kfar_LBB1_103
        lea rax, [read_buffer]
        add rax, r13
        add rax, 8
        mov rax, qword[rax]
        mov qword[view+8], rax
        xorps xmm0, xmm0
        movups dqword[view+16], xmm0
        and dword[view+60], 0
        and qword[view+80], 0
        call detect_charset
        mov edi, dword[scan+12296]
        test edi, edi
        je kfar_LBB1_101
        dec edi
        call select_charset
kfar_LBB1_101:
        cmp dword[view+60], 0
        je kfar_LBB1_294
        mov rsi, qword[view]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[view], -1
kfar_LBB1_103:
        mov dword[scan+12308], 1
kfar_LBB1_104:
        mov ecx, dword[scan+12336]
        mov eax, dword[scan+12340]
        jmp kfar_LBB1_83
kfar_LBB1_105:
        and dword[arc+32820], 0
        and dword[arc+32804], 0
        xor edi, edi
kfar_LBB1_106:
        mov edx, edi
        cmp edi, eax
        cmovbe edi, eax
        imul rsi, rdx, 8232
        add rcx, rsi
        add rcx, 27
kfar_LBB1_107:
        cmp rdx, rax
        jae kfar_LBB1_172
        cmp byte[rcx], 0
        jne kfar_LBB1_171
        inc rdx
        mov dword[arc+32804], edx
        add rcx, 8232
        jmp kfar_LBB1_107
kfar_LBB1_110:
        test rax, rax
        je kfar_LBB1_112
        mov dword[scan+12308], 1
kfar_LBB1_112:
        mov rsi, qword[scan+12344]
        test rsi, rsi
        js kfar_LBB1_114
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB1_114:
        or qword[scan+12344], -1
        mov eax, dword[r12]
        mov dword[scan+12316], eax
kfar_LBB1_115:
        push 1
        pop rbx
        push 16
        pop r12
kfar_LBB1_116:
        test r14b, 16
        jne kfar_LBB1_130
        bt r14d, 12
        jb kfar_LBB1_119
        test byte[retry_resize], 1
        je kfar_LBB1_134
kfar_LBB1_119:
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
        jle kfar_LBB1_134
        mov r13, rax
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], ebx
        movzx edx, r13w
        mov r12d, r13d
        shr r12d, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r15d, dword[client_height]
        imul r15, rax
        lea rsi, [4*r15]
        mov qword[rbp - 72], rdx
        lea eax, [4*rdx]
        mov rbx, r12
        imul rbx, rax
        mov qword[rbp - 80], rcx
        lea r14, [rcx + rbx]
        mov qword[rbp - 64], rsi
        cmp rbx, rsi
        jbe kfar_LBB1_122
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB1_133
kfar_LBB1_122:
        mov qword[rbp - 96], r14
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r13
        call native_call
        cmp rax, r13
        jne kfar_LBB1_131
        mov rax, qword[rbp - 72]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp rbx, qword[rbp - 64]
        jae kfar_LBB1_125
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 96]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB1_125:
        mov r15, qword[panes]
        xor r12d, r12d
        mov r14, qword[rbp - 56]
kfar_LBB1_126:
        cmp r12, 2629744
        je kfar_LBB1_164
        lea rbx, [r15 + r12]
        mov rdi, rbx
        call pane_track
        cmp dword[r15 + r12 + 4108], edx
        jbe kfar_LBB1_129
        mov dword[r15 + r12 + 4108], edx
kfar_LBB1_129:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r12, 1314872
        jmp kfar_LBB1_126
kfar_LBB1_130:
        call screen_close_request
        test eax, eax
        je kfar_LBB1_479
        jmp kfar_LBB1_531
kfar_LBB1_131:
        cmp rbx, qword[rbp - 64]
        jbe kfar_LBB1_133
        mov rax, qword[rbp - 80]
        lea rdx, [rax + 4*r15]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB1_133:
        mov byte[retry_resize], 1
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov ebx, dword[rbp - 48]
        mov r14, qword[rbp - 56]
kfar_LBB1_134:
        test ebx, ebx
        je kfar_LBB1_136
kfar_LBB1_135:
        or dword[scroll_pane], -1
        jmp kfar_LBB1_137
kfar_LBB1_136:
        xor ebx, ebx
kfar_LBB1_137:
        call kfm_modifiers
        push 1
        pop rcx
        test al, 3
        jne kfar_LBB1_140
        push 2
        pop rcx
        test al, 4
        jne kfar_LBB1_140
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
kfar_LBB1_140:
        cmp ecx, dword[modifier_row]
        je kfar_LBB1_142
        mov dword[modifier_row], ecx
        push 1
        pop rbx
kfar_LBB1_142:
        test r14b, 1
        mov dword[rbp - 48], ebx
        je kfar_LBB1_146
        call kfm_key_event
        mov rcx, rax
        shr rcx, 32
        mov edi, ecx
        and edi, 65535
        je kfar_LBB1_146
        and ecx, 128
        jne kfar_LBB1_146
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov rdx, rax
        shr rdx, 48
        mov esi, eax
        call far_key
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test eax, eax
        jne kfar_LBB1_531
kfar_LBB1_146:
        test r14b, 2
        jne kfar_LBB1_148
        cmp dword[scroll_pane], 0
        js kfar_LBB1_196
kfar_LBB1_148:
        call nav_pointer
        mov r13, rax
        shr rax, 32
        test r13d, r13d
        js kfar_LBB1_150
        mov ecx, eax
        and ecx, 1
        jne kfar_LBB1_151
kfar_LBB1_150:
        or dword[scroll_pane], -1
kfar_LBB1_151:
        test r13d, r13d
        js kfar_LBB1_159
        and eax, 256
        je kfar_LBB1_159
        or dword[scroll_pane], -1
        cmp byte[menu_open], 1
        jne kfar_LBB1_165
        movzx esi, r13w
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push -2
        pop rdi
        idiv edi
        mov ecx, eax
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv edi
        add ecx, esi
        add ecx, -564
        cmp ecx, -552
        jb kfar_LBB1_178
        shr r13d, 16
        add eax, r13d
        cmp eax, 28
        jl kfar_LBB1_178
        cmp eax, 154
        jge kfar_LBB1_178
        add al, -28
        movzx eax, al
        mov cl, 18
        div cl
        movzx ebx, al
        add ebx, dword[menu_top]
        call screen_count
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp ebx, eax
        jae kfar_LBB1_196
        mov edi, ebx
        call screen_switch
        jmp kfar_LBB1_195
kfar_LBB1_159:
        mov eax, dword[scroll_pane]
        test eax, eax
        js kfar_LBB1_196
        imul rbx, rax, 1314872
        add rbx, qword[panes]
        sar r13d, 16
        sub r13d, dword[scroll_grab]
        add r13d, -40
        mov rdi, rbx
        call pane_track
        xor esi, esi
        test r13d, r13d
        jle kfar_LBB1_193
        mov rcx, rax
        shr rcx, 32
        test ecx, ecx
        je kfar_LBB1_193
        cmp r13d, ecx
        jge kfar_LBB1_192
        imul r13d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r13d
        cdq
        idiv ecx
        mov esi, eax
        jmp kfar_LBB1_193
kfar_LBB1_164:
        and qword[last_click], 0
        push 1
        pop rbx
        push 16
        pop r12
        lea r15, [rbp - 176]
        jmp kfar_LBB1_135
kfar_LBB1_165:
        mov ebx, dword[dialog]
        cmp ebx, 22
        jne kfar_LBB1_179
        movzx esi, r13w
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push -2
        pop rdi
        idiv edi
        mov ecx, eax
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv edi
        add ecx, esi
        add ecx, -564
        cmp ecx, -552
        jb kfar_LBB1_194
        shr r13d, 16
        add eax, r13d
        cmp eax, 30
        jl kfar_LBB1_194
        cmp eax, 156
        jge kfar_LBB1_194
        mov rcx, qword[actions]
        add al, -30
        movzx eax, al
        mov dl, 18
        div dl
        movzx edi, al
        add edi, dword[rcx + 20]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp edi, dword[rcx + 16]
        jae kfar_LBB1_196
        call choose_action
        jmp kfar_LBB1_195
kfar_LBB1_171:
        mov edi, edx
kfar_LBB1_172:
        cmp edi, eax
        jne kfar_LBB1_176
        call zip_forget
        lea rax, [kfar_L_str_170]
        mov qword[status], rax
        mov eax, dword[arc+32780]
        shl rax, 4
        xor ecx, ecx
kfar_LBB1_174:
        cmp rax, rcx
        je kfar_LBB1_50
        lea rdx, [arc]
        and dword[rcx + rdx + 20], 0
        add rcx, 16
        jmp kfar_LBB1_174
kfar_LBB1_176:
        mov dword[arc+32812], 1
        lea eax, [rdi + 1]
        mov dword[arc+32804], eax
        call far_zip_extract
        test eax, eax
        je kfar_LBB1_252
        call zip_forget
        lea rax, [kfar_L_str_171]
        jmp kfar_LBB1_49
kfar_LBB1_178:
        mov byte[menu_open], 0
        jmp kfar_LBB1_195
kfar_LBB1_179:
        mov byte[quick_active], 0
        mov eax, ebx
        and eax, -2
        cmp eax, 20
        jne kfar_LBB1_242
        movzx esi, r13w
        mov r12d, r13d
        shr r12d, 16
        cmp ebx, 20
        jne kfar_LBB1_257
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push -2
        pop rcx
        idiv ecx
        mov ebx, eax
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        mov r13d, eax
        lea eax, [rbx + rsi]
        add eax, -560
        cmp eax, -544
        jb kfar_LBB1_278
        add r13d, r12d
        lea eax, [r13 - 24]
        xor edi, edi
        cmp eax, 22
        jb kfar_LBB1_184
        lea eax, [r13 - 68]
        push 1
        pop rdi
        cmp eax, 21
        ja kfar_LBB1_185
kfar_LBB1_184:
        mov r12, rsi
        call scan_field
        mov rsi, r12
kfar_LBB1_185:
        add ebx, esi
        mov eax, r13d
        and eax, -16
        cmp eax, 96
        jne kfar_LBB1_187
        xor eax, eax
        cmp ebx, 402
        setae al
        cmp ebx, 214
        lea edi, [rax + 4*rax + 61]
        push 60
        pop rax
        cmovb edi, eax
        xor esi, esi
        xor edx, edx
        call scan_key
kfar_LBB1_187:
        cmp ebx, 299
        ja kfar_LBB1_278
        add r13d, -146
        cmp r13d, 15
        ja kfar_LBB1_278
        cmp ebx, 160
        push 1
        pop rdi
        push 28
        jmp kfar_LBB1_275
kfar_LBB1_190:
        lea rsi, [arc+32840]
        call far_zip_check
        push 1
        pop rbx
        test eax, eax
        je kfar_LBB1_51
        call zip_forget
        mov dword[arc+32824], ebx
        mov dword[arc+32796], ebx
        jmp kfar_LBB1_51
kfar_LBB1_192:
        mov esi, edx
kfar_LBB1_193:
        mov rdi, rbx
        call scroll_to
        or dword[rbp - 48], eax
        jmp kfar_LBB1_196
kfar_LBB1_194:
        call close_actions
kfar_LBB1_195:
        push 1
        pop rax
        mov dword[rbp - 48], eax
kfar_LBB1_196:
        xor ebx, ebx
        push 8
        pop r13
kfar_LBB1_197:
        cmp ebx, 2
        je kfar_LBB1_208
        test ebx, ebx
        mov eax, 512
        cmove eax, r13d
        test eax, r14d
        je kfar_LBB1_203
        mov rdi, r15
        test ebx, ebx
        je kfar_LBB1_201
        call kfm_hscroll
        jmp kfar_LBB1_202
kfar_LBB1_201:
        call kfm_scroll
kfar_LBB1_202:
        mov esi, eax
        cmp dword[dialog], 0
        je kfar_LBB1_204
kfar_LBB1_203:
        inc ebx
        jmp kfar_LBB1_197
kfar_LBB1_204:
        mov r8d, dword[rbp - 176]
        cmp r8d, 2621440
        jb kfar_LBB1_203
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        jge kfar_LBB1_203
        shr r8d, 16
        mov eax, dword[client_height]
        add eax, -96
        cdq
        idiv r12d
        shl eax, 4
        add eax, 40
        cmp r8d, eax
        jge kfar_LBB1_203
        mov rax, qword[panes]
        shr edi, 1
        xor edx, edx
        cmp ecx, edi
        setae dl
        imul rcx, rdx, 1314872
        lea rdi, [rax + rcx]
        add esi, dword[rax + rcx + 4108]
        call scroll_to
        or dword[rbp - 48], eax
        jmp kfar_LBB1_203
kfar_LBB1_208:
        cmp dword[rbp - 88], 14
        jne kfar_LBB1_230
        cmp dword[dialog], 14
        mov ebx, dword[rbp - 48]
        jne kfar_LBB1_476
        cmp dword[batch+4128], 0
        je kfar_LBB1_231
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfar_LBB1_240
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfar_LBB1_241
        cmp qword[batch+4168], 0
        jne kfar_LBB1_398
        cmp dword[batch+4156], 0
        jne kfar_LBB1_398
        mov r15d, dword[batch+4136]
        mov dword[batch+4140], r15d
        mov r12d, dword[ft_used]
        mov esi, r12d
        lea r14, [kfar_L_str_245]
        sub esi, r15d
        jb kfar_LBB1_393
        lea r14, [kfar_L_str_245]
        cmp esi, 17
        jb kfar_LBB1_393
        mov eax, dword[active]
        imul rbx, rax, 1314872
        add rbx, qword[panes]
        mov rax, qword[transfer]
        mov qword[rbp - 56], rax
        lea rdi, [rax + r15]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 88], rdi
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        lea r14, [kfar_L_str_281]
        cmp eax, -4095
        jb kfar_LBB1_393
        mov eax, r13d
        and eax, 4088
        add eax, r15d
        add eax, 24
        lea r14, [kfar_L_str_282]
        mov dword[rbp - 64], eax
        cmp eax, r12d
        ja kfar_LBB1_393
        mov rax, qword[rbp - 56]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 88]
        mov ecx, r13d
        call ft_join
        lea r14, [kfar_L_str_282]
        test eax, eax
        je kfar_LBB1_393
        lea rdi, [ft_target]
        mov rsi, rbx
        mov rdx, qword[rbp - 88]
        mov ecx, r13d
        call ft_join
        lea r14, [kfar_L_str_282]
        test eax, eax
        je kfar_LBB1_393
        lea rdi, [ft_source]
        lea rsi, [rbp - 176]
        call ft_stat
        lea r14, [kfar_L_str_283]
        test rax, rax
        jne kfar_LBB1_393
        mov rcx, qword[rbp - 56]
        add rcx, r15
        mov rax, qword[rbp - 176]
        lea r14, [kfar_L_str_283]
        cmp rax, qword[rcx]
        jne kfar_LBB1_393
        mov rdx, rcx
        mov rax, qword[rbp - 168]
        mov ecx, dword[rcx + 12]
        lea r14, [kfar_L_str_283]
        cmp rax, rcx
        jne kfar_LBB1_393
        mov ecx, dword[rdx + 8]
        lea r14, [kfar_L_str_283]
        cmp ecx, dword[rbp - 160]
        jne kfar_LBB1_393
        test al, 1
        je kfar_LBB1_227
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea r14, [kfar_L_str_284]
        je kfar_LBB1_393
kfar_LBB1_227:
        lea rdi, [ft_target]
        lea rsi, [rbp - 176]
        call ft_stat
        cmp rax, -3
        je kfar_LBB1_377
        lea r14, [kfar_L_str_285]
        test rax, rax
        je kfar_LBB1_393
        lea r14, [kfar_L_str_226]
        jmp kfar_LBB1_393
kfar_LBB1_230:
        mov ebx, dword[rbp - 48]
        jmp kfar_LBB1_476
kfar_LBB1_231:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov ebx, dword[rax + 4*rcx]
        lea rdi, [rbp - 216]
        mov esi, ebx
        call batch_entry
        cmp qword[batch+4168], 0
        jne kfar_LBB1_255
        cmp dword[batch+4156], 0
        mov r14d, 0
        jne kfar_LBB1_256
        mov r12, qword[panes]
        mov eax, dword[active]
        imul r13, rax, 1314872
        lea rdi, [r12 + r13]
        imul r15, rbx, 40
        lea rbx, [r15 + rdi]
        add rbx, 4152
        mov rsi, rbx
        call item_path
        lea r14, [kfar_L_str_286]
        test eax, eax
        je kfar_LBB1_256
        mov rdi, rbx
        call source_matches
        lea r14, [kfar_L_str_225]
        test eax, eax
        je kfar_LBB1_256
        lea rax, [r12 + r13]
        add rax, 4152
        mov ecx, dword[batch]
        cmp ecx, 5
        jne kfar_LBB1_253
kfar_LBB1_236:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        jne kfar_LBB1_238
        mov rdx, qword[rax + r15 + 32]
kfar_LBB1_238:
        lea rdi, [dest_path]
        lea rsi, [target_directory]
        call child_path
        lea r14, [kfar_L_str_229]
        test eax, eax
        je kfar_LBB1_256
        lea rdi, [dest_path]
        lea rsi, [rbp - 176]
        call ft_stat
        cmp rax, -3
        lea r14, [kfar_L_str_226]
        mov ecx, 0
        cmove r14, rcx
        test rax, rax
        lea rax, [kfar_L_str_278]
        cmove r14, rax
        jmp kfar_LBB1_256
kfar_LBB1_240:
        xor r13d, r13d
        xor edx, edx
        xor esi, esi
        lea r14, [kfar_L_str_274]
        jmp kfar_LBB1_399
kfar_LBB1_241:
        xor r13d, r13d
        xor edx, edx
        xor esi, esi
        lea r14, [kfar_L_str_243]
        jmp kfar_LBB1_399
kfar_LBB1_242:
        cmp ebx, 19
        jne kfar_LBB1_265
        cmp dword[arc+32836], 0
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jne kfar_LBB1_196
        cmp dword[arc+32796], 0
        mov dword[rbp - 48], eax
        jne kfar_LBB1_196
        cmp dword[arc+32800], 0
        mov dword[rbp - 48], eax
        jne kfar_LBB1_196
        movzx edx, r13w
        mov ecx, r13d
        shr ecx, 16
        mov eax, dword[client_height]
        lea edi, [rax - 20]
        mov esi, dword[client_width]
        shr esi, 1
        cmp ecx, edi
        jae kfar_LBB1_293
        xor edi, edi
        cmp edx, esi
        setae dil
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp dword[active], edi
        jne kfar_LBB1_196
        cmp r13d, 2621439
        ja kfar_LBB1_295
        push 14
kfar_LBB1_250:
        pop rdi
        xor esi, esi
        xor edx, edx
        call zip_key
        jmp kfar_LBB1_195
kfar_LBB1_252:
        inc dword[arc+32808]
        jmp kfar_LBB1_50
kfar_LBB1_253:
        test byte[rax + r15 + 24], 1
        lea r14, [kfar_L_str_287]
        jne kfar_LBB1_256
        cmp ecx, 7
        jne kfar_LBB1_236
kfar_LBB1_255:
        xor r14d, r14d
kfar_LBB1_256:
        mov rsi, qword[rbp - 216]
        mov edx, dword[rbp - 208]
        mov r13d, dword[rbp - 204]
        push 16
        pop r12
        jmp kfar_LBB1_399
kfar_LBB1_257:
        mov eax, dword[client_height]
        lea ecx, [rax - 20]
        cmp r12d, ecx
        jge kfar_LBB1_272
        cmp r13d, 1703936
        jb kfar_LBB1_278
        add r12d, -26
        shr r12d, 4
        add eax, -80
        cdq
        push 16
        pop rcx
        idiv ecx
        cmp r12d, eax
        jae kfar_LBB1_278
        add r12d, dword[scan+12332]
        cmp r12d, dword[scan+12324]
        jae kfar_LBB1_278
        call clock_ticks
        cmp dword[scan+12328], r12d
        jne kfar_LBB1_317
        mov rcx, qword[last_click]
        test rcx, rcx
        je kfar_LBB1_317
        mov rdx, rax
        sub rdx, rcx
        cmp rdx, 35
        jg kfar_LBB1_317
        and qword[last_click], 0
        xor edi, edi
        call scan_goto
        jmp kfar_LBB1_278
kfar_LBB1_265:
        mov eax, dword[vf+4104]
        or eax, dword[vf+4108]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jne kfar_LBB1_196
        cmp ebx, 17
        jne kfar_LBB1_281
        cmp dword[view+72], 0
        je kfar_LBB1_281
        movzx esi, r13w
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push -2
        pop rdi
        idiv edi
        mov ecx, eax
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv edi
        add ecx, esi
        add ecx, -12
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp ecx, 551
        ja kfar_LBB1_196
        shr r13d, 16
        add eax, r13d
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 32
        jl kfar_LBB1_196
        mov dword[rbp - 48], ecx
        cmp eax, 141
        jg kfar_LBB1_196
        add al, -32
        movzx eax, al
        mov cl, 22
        div cl
        movzx edi, al
        call select_charset
        jmp kfar_LBB1_195
kfar_LBB1_272:
        push 65
        pop rdi
        cmp esi, 116
        jb kfar_LBB1_277
        push 28
        pop rdi
        cmp esi, 260
        jb kfar_LBB1_277
        cmp esi, 372
        push 1
        pop rdi
        push 61
kfar_LBB1_275:
        pop rax
        cmovb edi, eax
kfar_LBB1_277:
        xor esi, esi
        xor edx, edx
        call scan_key
kfar_LBB1_278:
        mov eax, dword[dialog]
        cmp eax, 21
        push 16
        pop r12
        ja kfar_LBB1_280
        mov ecx, 2490368
        bt ecx, eax
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jb kfar_LBB1_196
kfar_LBB1_280:
        and dword[screen_number], 0
        jmp kfar_LBB1_195
kfar_LBB1_281:
        lea eax, [rbx - 15]
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 3
        jb kfar_LBB1_196
        test ebx, ebx
        je kfar_LBB1_301
        cmp ebx, 18
        jne kfar_LBB1_306
        cmp dword[ed+44], 0
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jne kfar_LBB1_196
        mov dword[rbp - 48], eax
        cmp r13d, 1441792
        jb kfar_LBB1_196
        movzx esi, r13w
        mov eax, dword[client_height]
        add eax, -48
        cdq
        idiv r12d
        mov dword[rbp - 48], ecx
        mov dword[rbp - 56], esi
        cmp esi, 8
        jb kfar_LBB1_196
        shr r13d, 16
        shl eax, 4
        add eax, 22
        mov dword[rbp - 48], ecx
        cmp r13d, eax
        jae kfar_LBB1_196
        mov eax, dword[client_width]
        add eax, -8
        mov dword[rbp - 48], ecx
        cmp dword[rbp - 56], eax
        jae kfar_LBB1_196
        mov ebx, dword[ed+32]
        add r13d, -22
        shr r13d, 4
        mov r15d, dword[ed+16]
kfar_LBB1_290:
        add r13d, -1
        jae kfar_LBB1_354
        cmp ebx, r15d
        jae kfar_LBB1_354
        mov edi, ebx
        call next_line
        mov ebx, eax
        jmp kfar_LBB1_290
kfar_LBB1_293:
        cmp edx, esi
        push 1
        pop rbx
        mov edi, ebx
        push 63
        pop rax
        cmovb edi, eax
        xor esi, esi
        xor edx, edx
        call zip_key
kfar_LBB1_336:
        mov dword[rbp - 48], ebx
        jmp kfar_LBB1_196
kfar_LBB1_294:
        call start_file_search
        jmp kfar_LBB1_115
kfar_LBB1_295:
        lea ebx, [rcx - 40]
        shr ebx, 4
        add ebx, dword[arc+32788]
        mov dword[rbp - 48], edx
        cmp ebx, dword[arc+32780]
        jae kfar_LBB1_196
        add eax, -96
        cdq
        idiv r12d
        shl eax, 4
        add eax, 40
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp ecx, eax
        jae kfar_LBB1_196
        call clock_ticks
        cmp dword[arc+32784], ebx
        jne kfar_LBB1_318
        mov rcx, qword[last_click]
        test rcx, rcx
        je kfar_LBB1_318
        mov rdx, rax
        sub rdx, rcx
        cmp rdx, 35
        jg kfar_LBB1_318
        and qword[last_click], 0
        push 28
        jmp kfar_LBB1_250
kfar_LBB1_301:
        movzx ecx, r13w
        mov edx, dword[client_width]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ecx, edx
        jge kfar_LBB1_196
        mov rsi, rcx
        mov ebx, r13d
        shr ebx, 16
        mov eax, dword[client_height]
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp ebx, eax
        jge kfar_LBB1_196
        mov r9, rdx
        lea ecx, [rax - 20]
        cmp ebx, ecx
        jge kfar_LBB1_332
        shr r9d, 1
        xor edi, edi
        mov rcx, rsi
        cmp ecx, r9d
        setae dil
        cmp r13d, 1179647
        ja kfar_LBB1_337
        call choose_disk
        jmp kfar_LBB1_195
kfar_LBB1_306:
        movzx ecx, r13w
        mov edx, dword[client_width]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        mov rax, rcx
        mov qword[rbp - 64], rcx
        mov qword[rbp - 72], rdx
        cmp ecx, edx
        jge kfar_LBB1_196
        mov ecx, r13d
        shr ecx, 16
        mov edx, dword[client_height]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        mov qword[rbp - 96], rcx
        mov qword[rbp - 80], rdx
        cmp ecx, edx
        jge kfar_LBB1_196
        call name_dialog
        test eax, eax
        je kfar_LBB1_319
        mov rax, qword[rbp - 72]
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
        mov r13d, eax
        add r13d, dword[rbp - 96]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 56], rsi
        lea r12d, [rsi + rax]
        add r12d, -16
        cmp r12d, 539
        ja kfar_LBB1_329
        cmp r13d, 44
        jl kfar_LBB1_329
        cmp r13d, 65
        jg kfar_LBB1_329
        shr r12d, 3
        mov ebx, dword[view_start]
kfar_LBB1_313:
        mov dword[caret], ebx
        test r12d, r12d
        je kfar_LBB1_328
        mov edi, ebx
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfar_LBB1_328
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r12d, eax
        jb kfar_LBB1_328
        mov edi, ebx
        call next_char
        mov ebx, eax
        jmp kfar_LBB1_313
kfar_LBB1_317:
        mov qword[last_click], rax
        mov dword[scan+12328], r12d
        jmp kfar_LBB1_278
kfar_LBB1_318:
        mov dword[arc+32784], ebx
        mov qword[last_click], rax
        jmp kfar_LBB1_195
kfar_LBB1_319:
        test ebx, ebx
        je kfar_LBB1_345
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ebx, 2
        jne kfar_LBB1_196
        mov rax, qword[rbp - 72]
        add eax, -576
        cdq
        push -2
        pop rsi
        idiv esi
        mov rcx, qword[rbp - 64]
        add ecx, eax
        add ecx, -16
        mov rax, qword[rbp - 80]
        add eax, -192
        cdq
        idiv esi
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp ecx, 147
        ja kfar_LBB1_196
        mov rcx, qword[rbp - 96]
        add eax, ecx
        add eax, -41
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test eax, eax
        js kfar_LBB1_196
        mov dword[rbp - 48], ecx
        cmp eax, 119
        jg kfar_LBB1_196
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfar_LBB1_325:
        test ecx, ecx
        je kfar_LBB1_368
        test rax, rax
        je kfar_LBB1_368
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfar_LBB1_325
kfar_LBB1_328:
        mov dword[anchor], ebx
kfar_LBB1_329:
        add r13d, -134
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp r13d, 23
        push 16
        pop r12
        ja kfar_LBB1_196
        mov rcx, qword[rbp - 56]
        add ecx, dword[rbp - 64]
        lea eax, [rcx - 336]
        cmp eax, 97
        ja kfar_LBB1_334
kfar_LBB1_331:
        push 28
        pop rdi
        xor esi, esi
        call dialog_key
        jmp kfar_LBB1_195
kfar_LBB1_332:
        imul eax, esi, 10
        add eax, 9
        xor edx, edx
        div r9d
        mov ebx, eax
        mov eax, dword[modifier_row]
        imul rax, rax, 80
        lea rcx, [keybar]
        add rax, rcx
        mov rax, qword[rax + 8*rbx]
        cmp byte[rax], 0
        push 1
        pop rax
        mov dword[rbp - 48], eax
        je kfar_LBB1_196
        add ebx, 59
        call kfm_modifiers
        mov edi, ebx
        xor esi, esi
        mov edx, eax
        call far_key
        jmp kfar_LBB1_344
kfar_LBB1_334:
        add ecx, -446
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ecx, 109
        ja kfar_LBB1_196
        push 1
        pop rbx
        mov edi, ebx
        xor esi, esi
        call dialog_key
        jmp kfar_LBB1_336
kfar_LBB1_337:
        cmp r13d, 2621439
        ja kfar_LBB1_358
        xor eax, eax
        cmp ecx, r9d
        setae al
        mov qword[rbp - 48], rcx
        mov ecx, 0
        cmovb r9d, ecx
        mov dword[active], edi
        mov rbx, qword[panes]
        imul r15, rax, 1314872
        lea rdi, [rbx + r15]
        mov r13, r9
        call panel_name_cols
        mov ecx, dword[rbx + r15 + 4096]
        lea edx, [rcx - 1]
        push 61
        pop rdi
        cmp edx, 2
        jb kfar_LBB1_342
        neg r13d
        mov rdx, qword[rbp - 48]
        add edx, r13d
        add edx, -12
        shr edx, 3
        cmp edx, eax
        jl kfar_LBB1_342
        push 64
        pop rdi
        cmp ecx, 4
        je kfar_LBB1_342
        xor esi, esi
        cmp ecx, 3
        setne sil
        lea eax, [rax + 2*rsi]
        add eax, 7
        xor edi, edi
        cmp edx, eax
        setl dil
        add edi, 63
kfar_LBB1_342:
        xor esi, esi
        push 4
        pop rdx
        call far_key
kfar_LBB1_343:
        lea r15, [rbp - 176]
kfar_LBB1_344:
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test eax, eax
        je kfar_LBB1_196
        jmp kfar_LBB1_531
kfar_LBB1_345:
        cmp r13d, 2621440
        mov rcx, qword[rbp - 96]
        mov rsi, qword[rbp - 80]
        jb kfar_LBB1_347
        lea eax, [rsi - 96]
        cdq
        idiv r12d
        shl eax, 4
        add eax, 40
        cmp ecx, eax
        jl kfar_LBB1_348
kfar_LBB1_347:
        and qword[last_click], 0
kfar_LBB1_348:
        lea eax, [rsi - 20]
        cmp ecx, eax
        jge kfar_LBB1_370
        mov qword[rbp - 56], r14
        lea eax, [r13 - 1310720]
        cmp eax, 1048575
        mov r8, qword[rbp - 64]
        ja kfar_LBB1_379
        cmp r8d, 15
        jb kfar_LBB1_379
        lea ecx, [r8 - 15]
        mov eax, ecx
        xor edx, edx
        mov si, 26
        div si
        push 1
        pop rsi
        mov dword[rbp - 48], esi
        cmp ecx, 207
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov r14, qword[rbp - 56]
        ja kfar_LBB1_196
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp dx, 15
        ja kfar_LBB1_196
        movzx eax, ax
        lea rcx, [on_click.keys]
        mov edi, dword[rcx + 4*rax]
        mov rdx, qword[rbp - 64]
        lea eax, [rdx - 41]
        cmp eax, 26
        setb al
        lea ecx, [rdx - 145]
        cmp ecx, 26
        setb cl
        or cl, al
        add edx, -171
        cmp edx, 26
        setb al
        or al, cl
        movzx edx, al
        shl edx, 2
        xor esi, esi
        call on_key
        jmp kfar_LBB1_344
kfar_LBB1_354:
        and dword[ed+88], 0
        cmp dword[ed+92], 0
        jne kfar_LBB1_356
        mov eax, dword[ed+28]
        mov dword[ed+96], eax
kfar_LBB1_356:
        call kfm_modifiers
        xor ecx, ecx
        test al, 3
        setne cl
        mov dword[ed+92], ecx
        mov esi, dword[rbp - 56]
        add esi, -8
        shr esi, 3
        add esi, dword[ed+36]
        mov edi, ebx
        call set_column
kfar_LBB1_357:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        push 16
        pop r12
        lea r15, [rbp - 176]
        jmp kfar_LBB1_196
kfar_LBB1_358:
        mov dword[rbp - 64], edi
        add eax, -96
        cdq
        idiv r12d
        mov ecx, eax
        shl eax, 4
        add eax, 40
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp ebx, eax
        jge kfar_LBB1_196
        mov qword[rbp - 56], r14
        xor eax, eax
        mov rdi, r9
        cmp esi, edi
        setae al
        mov edx, dword[rbp - 64]
        mov dword[active], edx
        mov rdx, qword[panes]
        mov qword[rbp - 72], rdx
        mov edx, 0
        cmovae edx, edi
        imul rax, rax, 1314872
        mov qword[rbp - 80], rax
        sub esi, edx
        lea eax, [r9 - 18]
        cmp esi, eax
        jae kfar_LBB1_492
        mov r8, rsi
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp r8d, 4
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov r14, qword[rbp - 56]
        jl kfar_LBB1_196
        add r8d, -4
        mov rdx, r9
        add edx, -26
        mov rax, qword[rbp - 72]
        mov rsi, qword[rbp - 80]
        mov eax, dword[rax + rsi + 4096]
        xor edi, edi
        cmp eax, 2
        sete dil
        inc edi
        cmp eax, 1
        push 3
        pop rax
        cmove edi, eax
        mov eax, edx
        cdq
        idiv edi
        mov esi, eax
        mov eax, r8d
        cdq
        idiv esi
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp eax, edi
        jae kfar_LBB1_196
        imul eax, ecx
        add ebx, -40
        shr ebx, 4
        add ebx, eax
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 80]
        add ebx, dword[rcx + rdx + 4108]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ebx, dword[rcx + rdx + 4100]
        jae kfar_LBB1_196
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        mov dword[rax + rcx + 4104], ebx
        call clock_ticks
        mov rcx, qword[last_click]
        test rcx, rcx
        je kfar_LBB1_522
        mov rdx, rax
        sub rdx, rcx
        cmp rdx, 35
        jg kfar_LBB1_522
        mov ecx, dword[clicked_pane]
        cmp ecx, dword[active]
        jne kfar_LBB1_522
        cmp dword[clicked_row], ebx
        jne kfar_LBB1_522
        and qword[last_click], 0
        push 28
        pop rdi
        xor esi, esi
        xor edx, edx
        call far_key
        mov r14, qword[rbp - 56]
        jmp kfar_LBB1_344
kfar_LBB1_368:
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test rax, rax
        push 16
        pop r12
        lea r15, [rbp - 176]
        je kfar_LBB1_196
        bsf rax, rax
        mov dword[volume_choice], eax
        jmp kfar_LBB1_331
kfar_LBB1_370:
        add esi, -5
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ecx, esi
        jge kfar_LBB1_196
        mov r11, qword[rbp - 72]
        add r11d, -8
        mov eax, dword[modifier_row]
        imul rdi, rax, 96
        xor ecx, ecx
        xor esi, esi
        push 12
        pop r8
        lea r9, [commands]
        mov r10, qword[rbp - 64]
kfar_LBB1_372:
        cmp rsi, 12
        je kfar_LBB1_357
        mov eax, ecx
        xor edx, edx
        div r8d
        add eax, 4
        cmp r10d, eax
        jb kfar_LBB1_376
        lea eax, [r11 + rcx]
        xor edx, edx
        div r8d
        add eax, 2
        cmp r10d, eax
        jae kfar_LBB1_376
        lea rax, [rdi + 8*rsi]
        mov rax, qword[r9 + rax]
        cmp byte[rax], 0
        jne kfar_LBB1_499
kfar_LBB1_376:
        add ecx, r11d
        inc rsi
        jmp kfar_LBB1_372
kfar_LBB1_377:
        mov eax, dword[rbp - 64]
        mov dword[batch+4140], eax
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfar_LBB1_392
        mov eax, dword[rbp - 64]
        cmp eax, dword[ft_used]
        lea r14, [kfar_L_str_245]
        mov eax, 0
        cmove r14, rax
        jmp kfar_LBB1_393
kfar_LBB1_379:
        lea eax, [r13 - 2621440]
        cmp eax, 851967
        ja kfar_LBB1_386
        cmp r8d, 4
        jb kfar_LBB1_386
        lea ecx, [r8 - 4]
        mov eax, ecx
        xor edx, edx
        mov si, 60
        div si
        movzx esi, ax
        mov rax, qword[rbp - 72]
        add eax, -8
        cdq
        push 60
        pop rdi
        idiv edi
        cmp eax, esi
        jbe kfar_LBB1_386
        mov rax, qword[volume_mask]
kfar_LBB1_383:
        add esi, -1
        jae kfar_LBB1_496
        test rax, rax
        je kfar_LBB1_496
        lea rdx, [rax - 1]
        and rax, rdx
        jmp kfar_LBB1_383
kfar_LBB1_386:
        mov rcx, qword[rbp - 72]
        shr ecx, 1
        xor eax, eax
        cmp r8d, ecx
        setae al
        mov dword[rbp - 100], eax
        mov eax, 0
        mov qword[rbp - 72], rcx
        cmovae eax, ecx
        cmp r13d, 1245184
        jb kfar_LBB1_390
        mov rcx, qword[rbp - 64]
        mov ebx, ecx
        sub ebx, eax
        lea eax, [r13 - 3670016]
        cmp eax, 786431
        ja kfar_LBB1_500
        cmp ebx, 4
        jl kfar_LBB1_500
        cmp ebx, 63
        jg kfar_LBB1_500
kfar_LBB1_390:
        mov edi, dword[rbp - 100]
        call choose_disk
kfar_LBB1_391:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        push 16
        pop r12
        jmp kfar_LBB1_509
kfar_LBB1_392:
        xor r14d, r14d
kfar_LBB1_393:
        test r14, r14
        jne kfar_LBB1_396
        cmp dword[batch+12], 0
        je kfar_LBB1_396
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        push 16
        pop r12
        jmp kfar_LBB1_398
kfar_LBB1_396:
        test r14, r14
        push 16
        pop r12
        je kfar_LBB1_398
        xor r13d, r13d
        xor edx, edx
        xor esi, esi
        jmp kfar_LBB1_399
kfar_LBB1_398:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov r13d, dword[rcx + rax + 12]
        xor r14d, r14d
kfar_LBB1_399:
        mov eax, dword[batch+12]
        mov ebx, r13d
        and ebx, 16
        test r14, r14
        jne kfar_LBB1_415
        test eax, eax
        je kfar_LBB1_415
        test ebx, ebx
        je kfar_LBB1_415
        mov eax, dword[batch+4156]
        mov r15d, dword[batch]
        test eax, eax
        jne kfar_LBB1_406
        cmp r15d, 6
        jne kfar_LBB1_406
        mov qword[rbp - 88], rsi
        mov r15d, edx
        call cross_volume
        test eax, eax
        je kfar_LBB1_414
        mov r15d, dword[batch]
        mov eax, dword[batch+4156]
kfar_LBB1_406:
        xor edi, edi
        cmp r15d, 6
        setne dil
        add edi, 29
        cmp r15d, 5
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        lea r14, [dest_path]
        mov ecx, 0
        cmove r14, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je kfar_LBB1_408
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfar_LBB1_409
kfar_LBB1_408:
        lea rsi, [source_path]
        mov rdx, r14
kfar_LBB1_409:
        call kfm_mutate
        mov ebx, dword[rbp - 48]
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfar_LBB1_412
        cmp rax, -16
        jne kfar_LBB1_412
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        lea r15, [rbp - 176]
        jmp kfar_LBB1_475
kfar_LBB1_412:
        test rax, rax
        jle kfar_LBB1_430
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        push 1
        pop rax
        lea r15, [rbp - 176]
        jne kfar_LBB1_475
        jmp kfar_LBB1_460
kfar_LBB1_414:
        mov eax, dword[batch+12]
        mov edx, r15d
        mov rsi, qword[rbp - 88]
kfar_LBB1_415:
        test r14, r14
        jne kfar_LBB1_446
        test eax, eax
        lea r15, [rbp - 176]
        je kfar_LBB1_448
        test ebx, ebx
        jne kfar_LBB1_448
        cmp rsi, 16385
        jb kfar_LBB1_448
        mov qword[rbp - 56], r13
        mov r13, qword[batch+4168]
        test r13, r13
        mov dword[rbp - 64], edx
        jne kfar_LBB1_424
        mov ecx, dword[batch]
        cmp ecx, 5
        je kfar_LBB1_424
        push 1
        pop rax
        cmp ecx, 6
        jne kfar_LBB1_448
        mov qword[rbp - 88], rsi
        call cross_volume
        test eax, eax
        je kfar_LBB1_447
        mov r13, qword[batch+4168]
        mov rsi, qword[rbp - 88]
kfar_LBB1_424:
        test r13, r13
        je kfar_LBB1_438
kfar_LBB1_425:
        mov qword[rbp - 88], rsi
        mov r15, rsi
        sub r15, qword[batch+4144]
        mov eax, 16384
        cmp r15, rax
        cmovae r15, rax
        dec r13
        push 5
        pop rdi
        mov rsi, r13
        lea rdx, [read_buffer]
        mov rcx, r15
        xor r8d, r8d
        call native_call
        lea r14, [kfar_L_str_291]
        test rax, rax
        jle kfar_LBB1_468
        mov rbx, rax
        lea r14, [kfar_L_str_291]
        cmp rax, r15
        ja kfar_LBB1_468
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, rbx
        call kfm_stream
        lea r14, [kfar_L_str_292]
        test rax, rax
        jne kfar_LBB1_468
        add rbx, qword[batch+4144]
        mov qword[batch+4144], rbx
        cmp rbx, qword[rbp - 88]
        jae kfar_LBB1_467
kfar_LBB1_429:
        xor r14d, r14d
        jmp kfar_LBB1_468
kfar_LBB1_430:
        test ecx, ecx
        jne kfar_LBB1_433
        cmp rax, -6
        jne kfar_LBB1_433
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
        mov rdx, r14
        call kfm_mutate
kfar_LBB1_433:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfar_LBB1_442
        cmp rax, -14
        mov dword[batch+4152], 1
        lea r14, [kfar_L_str_276]
        lea rcx, [kfar_L_str_275]
        cmove r14, rcx
        lea r15, [rbp - 176]
kfar_LBB1_435:
        and dword[batch+4160], 0
        test rax, rax
        je kfar_LBB1_437
        cmp dword[batch+4152], 0
        je kfar_LBB1_472
kfar_LBB1_437:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfar_LBB1_472
kfar_LBB1_438:
        mov rax, rsi
        shr rax, 32
        lea r14, [kfar_L_str_288]
        jne kfar_LBB1_468
        mov rbx, rsi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r14, [kfar_L_str_289]
        test rax, rax
        js kfar_LBB1_468
        mov r13, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfar_LBB1_482
        push 6
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r14, [kfar_L_str_290]
        jmp kfar_LBB1_468
kfar_LBB1_442:
        lea r14, [kfar_L_str_277]
        cmp rax, -12
        lea r15, [rbp - 176]
        je kfar_LBB1_435
        test rax, rax
        je kfar_LBB1_480
        cmp rax, -4
        jne kfar_LBB1_481
        lea r14, [kfar_L_str_278]
        jmp kfar_LBB1_435
kfar_LBB1_446:
        lea r15, [rbp - 176]
        jmp kfar_LBB1_448
kfar_LBB1_447:
        mov eax, dword[batch+12]
kfar_LBB1_448:
        test r14, r14
        jne kfar_LBB1_472
        test eax, eax
        je kfar_LBB1_472
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        je kfar_LBB1_454
        cmp eax, 6
        jne kfar_LBB1_453
        push 3
        pop rdi
        jmp kfar_LBB1_454
kfar_LBB1_453:
        shr ebx, 1
        or ebx, 2
        mov edi, ebx
kfar_LBB1_454:
        cmp eax, 7
        lea rdx, [dest_path]
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea r14, [kfar_L_str_280]
        lea rcx, [kfar_L_str_278]
        cmove r14, rcx
        test rax, rax
        jne kfar_LBB1_473
kfar_LBB1_455:
        mov eax, dword[batch+4128]
        test eax, eax
        je kfar_LBB1_457
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfar_LBB1_457:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        mov ebx, dword[rbp - 48]
        jne kfar_LBB1_460
        cmp dword[batch+4132], 0
        je kfar_LBB1_461
        mov dword[dialog], 9
        jmp kfar_LBB1_466
kfar_LBB1_460:
        call repaint_due
        jmp kfar_LBB1_475
kfar_LBB1_461:
        cmp dword[batch+12], 0
        je kfar_LBB1_463
        xor edi, edi
        call end_batch
        jmp kfar_LBB1_466
kfar_LBB1_463:
        test eax, eax
        je kfar_LBB1_465
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfar_LBB1_465:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
kfar_LBB1_466:
        push 1
        pop rax
        jmp kfar_LBB1_475
kfar_LBB1_467:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea r14, [kfar_L_str_293]
        test rax, rax
        je kfar_LBB1_483
kfar_LBB1_468:
        test r14, r14
        jne kfar_LBB1_471
        cmp qword[batch+4168], 0
        lea r15, [rbp - 176]
        je kfar_LBB1_472
        call repaint_due
        jmp kfar_LBB1_474
kfar_LBB1_471:
        lea r15, [rbp - 176]
kfar_LBB1_472:
        test r14, r14
        je kfar_LBB1_455
kfar_LBB1_473:
        mov rdi, r14
        call end_batch
        push 1
        pop rax
kfar_LBB1_474:
        mov ebx, dword[rbp - 48]
kfar_LBB1_475:
        or ebx, eax
kfar_LBB1_476:
        cmp dword[info], 0
        je kfar_LBB1_478
        call advance_info
        or ebx, eax
kfar_LBB1_478:
        test ebx, ebx
        je kfar_LBB1_27
kfar_LBB1_479:
        call far_paint
        jmp kfar_LBB1_27
kfar_LBB1_480:
        xor r14d, r14d
        jmp kfar_LBB1_435
kfar_LBB1_481:
        lea r14, [kfar_L_str_279]
        jmp kfar_LBB1_435
kfar_LBB1_482:
        inc r13
        mov qword[batch+4168], r13
        mov rsi, rbx
        jmp kfar_LBB1_425
kfar_LBB1_483:
        mov eax, dword[rbp - 64]
        shl rax, 8
        mov edx, dword[rbp - 56]
        or rdx, rax
        cmp dword[batch], 6
        jne kfar_LBB1_487
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea r14, [kfar_L_str_278]
        cmp rax, -4
        je kfar_LBB1_468
        cmp rax, -12
        jne kfar_LBB1_490
        lea r14, [kfar_L_str_294]
        jmp kfar_LBB1_468
kfar_LBB1_487:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfar_LBB1_489
        cmp rax, -4
        lea r14, [kfar_L_str_296]
        lea rax, [kfar_L_str_278]
        cmove r14, rax
        jmp kfar_LBB1_468
kfar_LBB1_489:
        xor edi, edi
        call close_stream
        jmp kfar_LBB1_429
kfar_LBB1_490:
        lea r14, [kfar_L_str_295]
        test rax, rax
        js kfar_LBB1_468
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfar_L_str_275]
        cmovne rax, rcx
        mov r14, rax
        jmp kfar_LBB1_468
kfar_LBB1_492:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        lea r13, [rax + rcx]
        mov rdi, r13
        call pane_track
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test edx, edx
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov r14, qword[rbp - 56]
        je kfar_LBB1_196
        shr rdx, 32
        sub ebx, edx
        add ebx, -40
        js kfar_LBB1_507
        cmp ebx, eax
        jge kfar_LBB1_507
        mov eax, dword[rbp - 64]
        mov dword[scroll_pane], eax
        mov dword[scroll_grab], ebx
        jmp kfar_LBB1_508
kfar_LBB1_496:
        bsf rsi, rax
        push 54
        pop rax
        cmove esi, eax
        mov eax, ecx
        xor edx, edx
        push 60
        pop rcx
        div ecx
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp edx, 57
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov r14, qword[rbp - 56]
        ja kfar_LBB1_196
        mov dword[rbp - 48], eax
        cmp esi, 53
        ja kfar_LBB1_196
        mov eax, dword[active]
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        call set_volume
        and qword[status], 0
        jmp kfar_LBB1_195
kfar_LBB1_499:
        lea eax, [rsi + 77]
        lea ebx, [rsi + 59]
        cmp esi, 10
        cmovae ebx, eax
        call kfm_modifiers
        mov edi, ebx
        xor esi, esi
        mov edx, eax
        call on_key
        push 16
        pop r12
        jmp kfar_LBB1_343
kfar_LBB1_500:
        cmp eax, 786431
        ja kfar_LBB1_511
        xor eax, eax
        mov rcx, qword[rbp - 72]
        cmp dword[rbp - 64], ecx
        setae al
        imul r14, rax, 1314872
        add r14, qword[panes]
        xor r12d, r12d
kfar_LBB1_502:
        cmp r12d, 4
        je kfar_LBB1_391
        mov edi, r12d
        call column_x
        add eax, 4
        lea r13d, [r12 + 1]
        cmp ebx, eax
        jl kfar_LBB1_506
        mov edi, r13d
        call column_x
        add eax, 2
        cmp ebx, eax
        jge kfar_LBB1_506
        mov rdi, r14
        mov esi, r12d
        call sort_pane
kfar_LBB1_506:
        mov r12d, r13d
        jmp kfar_LBB1_502
kfar_LBB1_507:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        mov r15d, dword[rax + rcx + 4108]
        mov rdi, r13
        call panel_capacity
        mov esi, eax
        neg esi
        test ebx, ebx
        cmovns esi, eax
        add esi, r15d
        mov rdi, r13
        call scroll_to
kfar_LBB1_508:
        and qword[last_click], 0
        push 1
        pop rax
        mov dword[rbp - 48], eax
kfar_LBB1_509:
        lea r15, [rbp - 176]
kfar_LBB1_510:
        mov r14, qword[rbp - 56]
        jmp kfar_LBB1_196
kfar_LBB1_511:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp r13d, 2621440
        push 16
        pop r12
        lea r15, [rbp - 176]
        mov r14, qword[rbp - 56]
        jb kfar_LBB1_196
        mov rax, qword[rbp - 80]
        add eax, -96
        mov qword[rbp - 80], rax
        cdq
        idiv r12d
        mov r13d, eax
        shl eax, 4
        add eax, 40
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp dword[rbp - 96], eax
        jge kfar_LBB1_196
        xor eax, eax
        mov rcx, qword[rbp - 72]
        cmp dword[rbp - 64], ecx
        setae al
        mov ecx, dword[rbp - 100]
        mov dword[active], ecx
        mov rcx, qword[panes]
        imul rax, rax, 1314872
        mov qword[rbp - 64], rcx
        mov qword[rbp - 184], rax
        lea rdi, [rcx + rax]
        mov qword[rbp - 192], rdi
        call pane_track
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp ebx, 4
        jl kfar_LBB1_196
        mov rcx, qword[rbp - 72]
        add ecx, -4
        push 1
        pop rsi
        mov dword[rbp - 48], esi
        cmp ebx, ecx
        jge kfar_LBB1_196
        mov rcx, qword[rbp - 72]
        add ecx, -18
        cmp ebx, ecx
        jge kfar_LBB1_525
        mov rax, qword[rbp - 96]
        add eax, -40
        cwd
        mov cx, 16
        idiv cx
        movsx ebx, ax
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 184]
        add ebx, dword[rcx + rdx + 4108]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ebx, dword[rcx + rdx + 4100]
        mov r14, qword[rbp - 56]
        jae kfar_LBB1_196
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 184]
        mov dword[rax + rcx + 4104], ebx
        call clock_ticks
        mov rdx, qword[last_click]
        mov ecx, dword[active]
        test rdx, rdx
        je kfar_LBB1_523
        mov rsi, rax
        sub rsi, rdx
        cmp rsi, 35
        jg kfar_LBB1_523
        cmp dword[clicked_pane], ecx
        jne kfar_LBB1_523
        cmp dword[clicked_row], ebx
        jne kfar_LBB1_523
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfar_LBB1_524
kfar_LBB1_522:
        mov ecx, dword[rbp - 64]
kfar_LBB1_523:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], ebx
        mov qword[last_click], rax
kfar_LBB1_524:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jmp kfar_LBB1_510
kfar_LBB1_525:
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test edx, edx
        mov r14, qword[rbp - 56]
        je kfar_LBB1_196
        shr rdx, 32
        mov rsi, qword[rbp - 96]
        sub esi, edx
        add esi, -40
        js kfar_LBB1_529
        cmp esi, eax
        jge kfar_LBB1_529
        mov eax, dword[rbp - 100]
        mov dword[scroll_pane], eax
        mov dword[scroll_grab], esi
        jmp kfar_LBB1_530
kfar_LBB1_529:
        mov rax, qword[rbp - 80]
        cdq
        push -16
        pop rcx
        idiv ecx
        test esi, esi
        cmovs r13d, eax
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 184]
        add r13d, dword[rax + rcx + 4108]
        mov rdi, qword[rbp - 192]
        mov esi, r13d
        call scroll_to
kfar_LBB1_530:
        and qword[last_click], 0
        jmp kfar_LBB1_524
kfar_LBB1_531:
        cmp qword[prefs], 0
        js kfar_LBB1_540
        cmp qword[prefs+32], 0
        je kfar_LBB1_539
        lea r13, [panel_keys]
        mov r14, -2625632
        xor r15d, r15d
        lea rbx, [prefs]
kfar_LBB1_534:
        cmp r15, 4
        je kfar_LBB1_539
        mov rax, qword[panes]
        lea rcx, [rax + r14]
        cmp r15, 2
        lea rax, [rax + r14 + 2629728]
        cmovae rax, rcx
        mov r12d, dword[rax]
        cmp r12d, dword[rbx + 4*r15 + 40]
        je kfar_LBB1_538
        lea rdi, [rbp - 176]
        call kfm_media
        mov rax, qword[rbp - 176]
        cmp rax, qword[prefs+8]
        jne kfar_LBB1_539
        mov rdx, qword[r13]
        lea rdi, [settings_path]
        lea rsi, [kfar_L_str_5]
        mov ecx, r12d
        call qword[prefs+32]
        test eax, eax
        jne kfar_LBB1_539
kfar_LBB1_538:
        inc r15
        add r13, 8
        add r14, 1314872
        jmp kfar_LBB1_534
kfar_LBB1_539:
        mov rdx, qword[prefs]
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[prefs], -1
        xorps xmm0, xmm0
        movups dqword[prefs+16], xmm0
        and qword[prefs+32], 0
kfar_LBB1_540:
        add rsp, 184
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
        mov dword[rdi + 4116], esi
        call volume_path
        mov dword[rbx + 4120], eax
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp load_pane
open_initial_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rdx, rsi
        mov rbx, rdi
        mov esi, 4096
        call copy_text
        mov r14d, eax
        mov dword[rbx + 4120], 1
        xor r15d, r15d
        mov r12, qword[volume_mask]
        push 1
        pop r13
        lea rdi, [rbp - 48]
kfar_LBB4_1:
        cmp r15, 54
        je kfar_LBB4_9
        bt r12, r15
        jae kfar_LBB4_13
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
kfar_LBB4_4:
        cmp rcx, rdx
        je kfar_LBB4_8
        mov sil, byte[rbx + rdx]
        cmp sil, byte[rbp + rdx - 48]
        jne kfar_LBB4_7
        inc rdx
        jmp kfar_LBB4_4
kfar_LBB4_7:
        cmp ecx, edx
        je kfar_LBB4_8
        lea rdi, [rbp - 48]
kfar_LBB4_13:
        inc r15
        jmp kfar_LBB4_1
kfar_LBB4_8:
        mov dword[rbx + 4116], r15d
        mov dword[rbx + 4120], eax
        mov r13d, eax
kfar_LBB4_9:
        cmp r14d, r13d
        jbe kfar_LBB4_14
        dec r14d
        cmp byte[rbx + r14], 47
        jne kfar_LBB4_14
        mov byte[rbx + r14], 0
        mov r13d, dword[rbx + 4120]
        jmp kfar_LBB4_9
kfar_LBB4_14:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
far_paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 360
        mov eax, dword[dialog]
        cmp eax, 17
        je kfar_LBB5_73
        cmp eax, 18
        je kfar_LBB5_15
        cmp eax, 21
        je kfar_LBB5_62
        cmp eax, 19
        jne kfar_LBB5_78
        xor edi, edi
        call zip_move
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 128
        call kfm_box
        mov edi, dword[active]
        xor edi, 1
        call panel
        mov r14d, dword[client_width]
        shr r14d, 1
        mov r15d, dword[active]
        imul r15d, r14d
        lea edi, [r15 + 4]
        lea r8d, [r14 - 8]
        lea eax, [r14 - 24]
        cdq
        push 8
        pop rcx
        idiv ecx
        mov r13d, eax
        push 1
        pop rsi
        push 17
        pop rcx
        mov dword[rbp - 96], edi
        mov dword[rbp - 112], r8d
        mov edx, r8d
        mov r8d, 32896
        call kfm_box
        cmp dword[arc+32792], 0
        lea rax, [source_path]
        lea rsi, [arc+36944]
        cmove rsi, rax
        lea edx, [r13 - 5]
        lea r12, [paint_archive.label]
        mov rdi, r12
        call clipped
        lea edi, [r15 + 8]
        lea rcx, [kfar_L_str_19]
        push 2
        pop rbx
        mov esi, ebx
        xor edx, edx
        call kfm_text
        lea edi, [r15 + 40]
        mov esi, ebx
        xor edx, edx
        mov rcx, r12
        call kfm_text
        lea edi, [r15 + 12]
        lea rcx, [kfar_L_str_20]
        push 19
        pop rbx
        mov dword[rbp - 88], edi
        mov esi, ebx
        mov edx, 16776960
        call kfm_text
        lea edi, [r14 + r15]
        add edi, -88
        lea rcx, [kfar_L_str_21]
        mov dword[rbp - 100], edi
        mov esi, ebx
        mov edx, 16776960
        call kfm_text
        cmp dword[arc+32780], 0
        jne kfar_LBB5_6
        lea rcx, [kfar_L_str_22]
        push 40
        pop rsi
        mov edi, dword[rbp - 88]
        mov edx, 65535
        call kfm_text
kfar_LBB5_6:
        mov r9d, dword[arc+32788]
        lea rax, [arc]
        add r13d, -11
        mov qword[rbp - 120], r13
        mov ebx, r9d
        shl ebx, 4
        add ebx, 40
        mov rcx, r9
        shl rcx, 4
        lea rdi, [rcx + rax]
        add rdi, 16
kfar_LBB5_7:
        mov eax, dword[arc+32780]
        mov esi, dword[client_height]
        cmp r9, rax
        jae kfar_LBB5_68
        mov ecx, dword[arc+32788]
        lea eax, [rsi - 96]
        cdq
        push 16
        pop r8
        idiv r8d
        add eax, ecx
        cmp r9, rax
        jae kfar_LBB5_68
        mov rsi, qword[rdi]
        mov rax, rsi
        shr rax, 32
        mov eax, dword[arc+32784]
        mov r12d, 16776960
        jne kfar_LBB5_12
        xor r12d, r12d
        cmp r9, rax
        je kfar_LBB5_12
        test rsi, rsi
        mov r12d, 16777215
        mov edx, 65535
        cmove r12d, edx
kfar_LBB5_12:
        mov qword[rbp - 56], rsi
        mov qword[rbp - 72], rdi
        mov r13, qword[rdi - 8]
        shl ecx, 4
        mov dword[rbp - 48], ebx
        sub ebx, ecx
        mov qword[rbp - 64], r9
        cmp r9, rax
        jne kfar_LBB5_14
        mov edi, dword[rbp - 96]
        mov esi, ebx
        mov edx, dword[rbp - 112]
        push 16
        pop rcx
        mov r8d, 32896
        call kfm_box
kfar_LBB5_14:
        mov r15, r13
        shr r15, 32
        mov eax, r13d
        imul r13, rax, 8232
        mov rax, qword[arc]
        add rax, r13
        mov ecx, dword[arc+32792]
        lea rsi, [rcx + rax]
        add rsi, 4129
        lea r14, [paint_archive.leaf]
        mov rdi, r14
        mov rdx, r15
        call memcpy
        mov byte[r15 + r14], 0
        lea r15, [paint_archive.label]
        mov rdi, r15
        mov rsi, r14
        mov rdx, qword[rbp - 120]
        call clipped
        mov edi, dword[rbp - 88]
        mov esi, ebx
        mov edx, r12d
        mov rcx, r15
        call kfm_text
        mov rax, qword[arc]
        mov esi, dword[rax + r13 + 8]
        mov rdi, r15
        call compact_size
        cmp dword[rbp - 56], 0
        lea rcx, [kfar_L_str_23]
        cmove rcx, r15
        mov edi, dword[rbp - 100]
        mov esi, ebx
        mov edx, r12d
        call kfm_text
        mov r9, qword[rbp - 64]
        inc r9
        mov ebx, dword[rbp - 48]
        add ebx, 16
        mov rdi, qword[rbp - 72]
        add rdi, 16
        jmp kfar_LBB5_7
kfar_LBB5_15:
        mov ebx, dword[client_width]
        mov r13d, 1024
        cmp ebx, 8207
        jg kfar_LBB5_17
        lea eax, [rbx - 16]
        cdq
        push 8
        pop rcx
        idiv ecx
        mov r13d, eax
kfar_LBB5_17:
        mov r14d, dword[client_height]
        lea eax, [r14 - 48]
        push 16
        pop rcx
        cdq
        idiv ecx
        mov dword[rbp - 88], eax
        call edit_column
        mov dword[rbp - 92], eax
        mov edi, dword[ed+28]
        call line_begin
        mov r15d, dword[ed+32]
        cmp r15d, eax
        jbe kfar_LBB5_19
        mov dword[ed+32], eax
        mov r15d, eax
kfar_LBB5_19:
        push 1
        pop r12
        mov dword[rbp - 124], eax
kfar_LBB5_20:
        cmp r12d, dword[rbp - 88]
        jae kfar_LBB5_23
        cmp eax, r15d
        jbe kfar_LBB5_23
        mov edi, eax
        call prev_line
        inc r12d
        jmp kfar_LBB5_20
kfar_LBB5_23:
        cmp eax, r15d
        jbe kfar_LBB5_25
        mov dword[ed+32], eax
kfar_LBB5_25:
        mov eax, dword[rbp - 92]
        mov ecx, eax
        sub ecx, dword[ed+36]
        jb kfar_LBB5_28
        cmp ecx, r13d
        jb kfar_LBB5_29
        mov eax, dword[rbp - 92]
        sub eax, r13d
        inc eax
kfar_LBB5_28:
        mov dword[ed+36], eax
kfar_LBB5_29:
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov ecx, r14d
        xor r8d, r8d
        call kfm_box
        mov edx, dword[client_width]
        push 19
        pop rcx
        xor edi, edi
        xor esi, esi
        mov r8d, 32896
        call kfm_box
        lea edx, [r13 - 16]
        lea r14, [paint_editor.line]
        lea rsi, [source_path]
        mov rdi, r14
        call clipped
        cmp dword[ed+52], 0
        lea rax, [kfar_L_str_41]
        lea rcx, [kfar_L_str_40]
        cmove rcx, rax
        push 1
        pop rbx
        push 8
        pop rdi
        mov esi, ebx
        xor edx, edx
        call kfm_text
        push 24
        pop rdi
        mov esi, ebx
        xor edx, edx
        mov rcx, r14
        call kfm_text
        mov edi, dword[client_width]
        add edi, -96
        cmp dword[ed+48], 0
        lea rax, [kfar_L_str_43]
        lea rcx, [kfar_L_str_42]
        cmove rcx, rax
        mov esi, ebx
        xor edx, edx
        call kfm_text
        mov edx, dword[ed+32]
        mov qword[rbp - 112], r13
kfar_LBB5_30:
        cmp r15d, dword[rbp - 88]
        je kfar_LBB5_59
        mov dword[rbp - 100], r15d
        shl r15d, 4
        add r15d, 22
        mov dword[rbp - 120], r15d
        mov dword[rbp - 64], 0
        mov ecx, dword[ed+16]
        mov dword[rbp - 72], ecx
        xor r15d, r15d
        mov dword[rbp - 96], edx
kfar_LBB5_32:
        mov eax, dword[ed+36]
        mov qword[rbp - 48], rax
        lea r14d, [rax + r13]
kfar_LBB5_33:
        cmp edx, dword[rbp - 72]
        jae kfar_LBB5_55
        mov ebx, edx
        mov r12d, r15d
        mov edi, edx
        call newline_at
        test eax, eax
        jne kfar_LBB5_55
        cmp r12d, r14d
        jae kfar_LBB5_55
        mov edi, ebx
        mov esi, r12d
        call cells_at
        mov r13d, eax
        mov edi, ebx
        call following
        mov edx, eax
        lea r15d, [r12 + r13]
        cmp r15d, dword[rbp - 48]
        jbe kfar_LBB5_33
        cmp r15d, r14d
        ja kfar_LBB5_33
        mov dword[rbp - 56], edx
        cmp ebx, dword[ed+28]
        lea r14, [paint_editor.line]
        jb kfar_LBB5_41
        cmp ebx, dword[ed+88]
        jae kfar_LBB5_41
kfar_LBB5_40:
        mov eax, r12d
        sub eax, dword[rbp - 48]
        lea edi, [8*rax + 8]
        lea edx, [8*r13]
        mov esi, dword[rbp - 120]
        push 16
        pop rcx
        mov r8d, 128
        call kfm_box
        mov eax, dword[ed+16]
        mov dword[rbp - 72], eax
        mov eax, dword[ed+36]
        mov qword[rbp - 48], rax
        jmp kfar_LBB5_43
kfar_LBB5_41:
        call edit_first
        cmp ebx, eax
        jb kfar_LBB5_43
        call edit_last
        cmp ebx, eax
        jb kfar_LBB5_40
kfar_LBB5_43:
        mov edi, ebx
        call byte_at
        cmp eax, 32
        jb kfar_LBB5_48
        cmp r12d, dword[rbp - 48]
        jb kfar_LBB5_48
        mov r13, qword[rbp - 112]
        mov r12d, dword[rbp - 64]
        mov edx, dword[rbp - 56]
kfar_LBB5_46:
        cmp ebx, edx
        jae kfar_LBB5_54
        mov edi, ebx
        call byte_at
        mov edx, dword[rbp - 56]
        mov ecx, r12d
        inc r12d
        mov byte[rcx + r14], al
        inc ebx
        jmp kfar_LBB5_46
kfar_LBB5_48:
        mov edx, dword[rbp - 56]
kfar_LBB5_49:
        sub r13d, 1
        jb kfar_LBB5_53
        cmp r12d, dword[rbp - 48]
        jb kfar_LBB5_52
        mov ecx, dword[rbp - 64]
        mov eax, ecx
        inc ecx
        mov dword[rbp - 64], ecx
        mov byte[rax + r14], 32
kfar_LBB5_52:
        inc r12d
        jmp kfar_LBB5_49
kfar_LBB5_53:
        mov r13, qword[rbp - 112]
        jmp kfar_LBB5_32
kfar_LBB5_54:
        mov dword[rbp - 64], r12d
        jmp kfar_LBB5_32
kfar_LBB5_55:
        mov eax, dword[rbp - 64]
        lea rcx, [paint_editor.line]
        mov byte[rax + rcx], 0
        push 8
        pop rdi
        mov r14d, dword[rbp - 120]
        mov esi, r14d
        mov edx, 65535
        call kfm_text
        mov ebx, dword[rbp - 96]
        cmp dword[rbp - 124], ebx
        jne kfar_LBB5_57
        mov eax, dword[rbp - 92]
        sub eax, dword[ed+36]
        mov esi, dword[ed+48]
        test esi, esi
        push 14
        pop rcx
        cmovne esi, ecx
        lea edi, [8*rax + 8]
        push 8
        pop rdx
        push 2
        pop rcx
        cmove edx, ecx
        push 16
        pop rax
        cmove ecx, eax
        add esi, r14d
        mov r8d, 16776960
        call kfm_box
kfar_LBB5_57:
        mov edi, ebx
        call line_end
        cmp eax, dword[ed+16]
        mov r13, qword[rbp - 112]
        mov r15d, dword[rbp - 100]
        jae kfar_LBB5_59
        mov edi, ebx
        call next_line
        mov edx, eax
        inc r15d
        jmp kfar_LBB5_30
kfar_LBB5_59:
        mov esi, dword[client_height]
        add esi, -20
        mov rax, qword[status]
        test rax, rax
        lea rcx, [kfar_L_str_44]
        cmovne rcx, rax
        push 8
        pop rdi
        mov edx, 16776960
        call kfm_text
        cmp dword[ed+44], 0
        je kfar_LBB5_241
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        cmp dword[ed+44], 1
        jne kfar_LBB5_134
        lea rcx, [kfar_L_str_45]
        push 16
        pop rbx
        push 30
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfar_L_str_46]
        push 88
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        jmp kfar_LBB5_145
kfar_LBB5_62:
        xor edi, edi
        call scan_move
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 128
        call kfm_box
        lea rbx, [paint_results.line]
        lea rsi, [kfar_L_str_35]
        mov rdi, rbx
        call ft_append
        mov esi, dword[scan+12324]
        mov rdi, rax
        call ft_number
        cmp dword[scan+12308], 0
        lea rcx, [kfar_L_str_37]
        lea rsi, [kfar_L_str_36]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        push 12
        pop rdi
        push 4
        pop rsi
        mov edx, 16776960
        mov rcx, rbx
        call kfm_text
        mov r13d, dword[scan+12332]
        lea r15, [4*r13 + 4]
        mov r12d, r13d
        shl r12d, 4
        add r12d, 26
kfar_LBB5_63:
        mov ecx, dword[scan+12324]
        cmp r13, rcx
        jae kfar_LBB5_70
        mov esi, dword[scan+12332]
        mov eax, dword[client_height]
        add eax, -80
        cdq
        push 16
        pop rdi
        idiv edi
        add eax, esi
        cmp r13, rax
        jae kfar_LBB5_70
        shl esi, 4
        mov dword[rbp - 48], r12d
        sub r12d, esi
        mov ebx, dword[scan+12328]
        cmp r13, rbx
        jne kfar_LBB5_67
        mov edx, dword[client_width]
        add edx, -16
        push 8
        pop rdi
        mov esi, r12d
        push 16
        pop rcx
        mov r8d, 32896
        call kfm_box
        mov ebx, dword[scan+12328]
kfar_LBB5_67:
        mov rax, qword[transfer]
        mov ecx, r15d
        and ecx, -4
        neg rcx
        mov ecx, dword[rax + rcx + 1048576]
        lea rsi, [rax + rcx]
        add rsi, 4
        mov eax, dword[client_width]
        add eax, -32
        cdq
        push 8
        pop rcx
        idiv ecx
        lea r14, [paint_results.line]
        mov rdi, r14
        mov edx, eax
        call clipped
        cmp r13, rbx
        mov edx, 65535
        mov eax, 0
        cmove edx, eax
        push 12
        pop rdi
        mov esi, r12d
        mov rcx, r14
        call kfm_text
        inc r13
        add r15, 4
        mov r12d, dword[rbp - 48]
        add r12d, 16
        jmp kfar_LBB5_63
kfar_LBB5_68:
        add esi, -35
        mov edx, dword[client_width]
        push 35
        pop rcx
        xor edi, edi
        xor r8d, r8d
        call kfm_box
        cmp dword[arc+32800], 0
        je kfar_LBB5_122
        mov esi, dword[arc+32808]
        lea rbx, [paint_archive.label]
        mov rdi, rbx
        call ft_number
        lea rsi, [kfar_L_str_24]
        mov rdi, rax
        call ft_append
        mov esi, dword[client_height]
        add esi, -35
        cmp dword[arc+32820], 0
        lea rcx, [kfar_L_str_25]
        cmove rcx, rbx
        jmp kfar_LBB5_123
kfar_LBB5_70:
        mov eax, dword[scan+12304]
        test eax, eax
        je kfar_LBB5_83
        mov edx, dword[scan+12316]
        test edx, edx
        je kfar_LBB5_83
        mov rcx, qword[transfer]
        add rcx, rdx
        add rcx, 4
        jmp kfar_LBB5_85
kfar_LBB5_73:
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        xor r8d, r8d
        call kfm_box
        mov edx, dword[client_width]
        push 19
        pop rcx
        xor edi, edi
        xor esi, esi
        mov r8d, 32896
        call kfm_box
        mov eax, dword[client_width]
        mov edx, 999
        cmp eax, 8207
        jg kfar_LBB5_75
        add eax, -16
        cdq
        push 8
        pop rcx
        idiv ecx
        mov edx, eax
        add edx, -25
kfar_LBB5_75:
        lea r14, [paint_view.line]
        lea rsi, [source_path]
        mov rdi, r14
        call clipped
        push 8
        pop rdi
        push 1
        pop rbx
        mov esi, ebx
        xor edx, edx
        mov rcx, r14
        call kfm_text
        mov rsi, qword[view+16]
        mov rdi, r14
        call decimal
        mov edi, -192
        add edi, dword[client_width]
        mov esi, ebx
        xor edx, edx
        mov rcx, r14
        call kfm_text
        mov edi, dword[client_width]
        add edi, -88
        mov eax, dword[view+64]
        cmp rax, 3
        jne kfar_LBB5_86
        cmp dword[view+68], 0
        je kfar_LBB5_86
        lea rcx, [kfar_L_str_49]
        jmp kfar_LBB5_87
kfar_LBB5_78:
        mov rsi, qword[view]
        test rsi, rsi
        js kfar_LBB5_80
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[view], -1
kfar_LBB5_80:
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov r8d, 128
        call kfm_box
        xor edi, edi
        call panel
        push 1
        pop rdi
        call panel
        mov esi, dword[client_height]
        add esi, -35
        mov edx, dword[client_width]
        push 35
        pop rcx
        xor edi, edi
        xor r8d, r8d
        call kfm_box
        call current
        mov rsi, qword[status]
        mov r14d, 16776960
        test rsi, rsi
        jne kfar_LBB5_148
        test rax, rax
        je kfar_LBB5_146
        mov rsi, qword[rax + 32]
        jmp kfar_LBB5_147
kfar_LBB5_83:
        test ecx, ecx
        lea rcx, [kfar_L_str_37]
        je kfar_LBB5_85
        mov ecx, dword[scan+12328]
        mov rdx, qword[transfer]
        lea ecx, [4*rcx + 4]
        mov rsi, rdx
        sub rsi, rcx
        mov ecx, dword[rsi + 1048576]
        add rcx, rdx
        add rcx, 4
kfar_LBB5_85:
        mov rsi, qword[status]
        test rsi, rsi
        cmove rsi, rcx
        test eax, eax
        cmovne rsi, rcx
        mov eax, dword[client_width]
        add eax, -32
        cdq
        push 8
        pop rcx
        idiv ecx
        lea r14, [paint_results.line]
        mov rdi, r14
        mov edx, eax
        call clipped
        mov esi, dword[client_height]
        add esi, -46
        push 12
        pop rbx
        mov edi, ebx
        mov edx, 16777215
        mov rcx, r14
        call kfm_text
        mov esi, dword[client_height]
        add esi, -20
        mov edx, dword[client_width]
        push 20
        pop rcx
        xor edi, edi
        xor r8d, r8d
        call kfm_box
        mov esi, dword[client_height]
        add esi, -20
        cmp dword[scan+12304], 0
        lea rax, [kfar_L_str_39]
        lea rcx, [kfar_L_str_38]
        cmove rcx, rax
        mov edi, ebx
        mov edx, 16776960
        call kfm_text
        jmp kfar_LBB5_241
kfar_LBB5_86:
        lea rcx, [charset_names]
        mov rcx, qword[rcx + 8*rax]
kfar_LBB5_87:
        push 1
        pop rsi
        xor ebx, ebx
        xor edx, edx
        call kfm_text
        mov r13, qword[view+16]
        lea r15, [paint_view.digits]
kfar_LBB5_88:
        mov esi, dword[client_height]
        lea eax, [rsi - 48]
        cdq
        push 16
        pop rcx
        idiv ecx
        cmp ebx, eax
        jae kfar_LBB5_119
        mov rax, qword[view+8]
        cmp r13, rax
        jae kfar_LBB5_119
        mov ecx, ebx
        shl ecx, 4
        add ecx, 22
        mov dword[rbp - 56], ecx
        cmp dword[view+84], 0
        je kfar_LBB5_114
        xor ecx, ecx
kfar_LBB5_92:
        cmp rcx, 82
        je kfar_LBB5_94
        mov byte[rcx + r14], 32
        inc rcx
        jmp kfar_LBB5_92
kfar_LBB5_94:
        xor ecx, ecx
        xor edx, edx
kfar_LBB5_95:
        cmp rdx, 16
        je kfar_LBB5_97
        mov rsi, r13
        shr rsi, cl
        and esi, 15
        mov sil, byte[rsi + r15]
        mov rdi, rdx
        xor rdi, 15
        mov byte[rdi + r14], sil
        inc rdx
        add rcx, 4
        jmp kfar_LBB5_95
kfar_LBB5_97:
        mov qword[rbp - 88], rbx
        mov dword[rbp - 72], 152
        push 20
        pop rbx
        mov qword[rbp - 48], rbx
        xor r14d, r14d
        push 66
        pop rbx
        mov qword[rbp - 64], r13
kfar_LBB5_98:
        lea r12, [r14 + r13]
        mov r15d, ebx
        cmp r14, 15
        ja kfar_LBB5_117
        cmp r12, rax
        jae kfar_LBB5_117
        mov rdi, r12
        call read_at
        test eax, eax
        js kfar_LBB5_116
        mov r13d, eax
        cmp qword[view+32], r12
        ja kfar_LBB5_110
        cmp r12, qword[view+40]
        jae kfar_LBB5_110
        mov eax, dword[client_width]
        cmp eax, 8207
        mov rsi, qword[rbp - 48]
        jg kfar_LBB5_106
        add eax, -16
        cdq
        push 8
        pop rcx
        idiv ecx
        cmp rsi, rax
        jbe kfar_LBB5_106
        lea rcx, [r14 + 66]
        jmp kfar_LBB5_108
kfar_LBB5_106:
        mov edi, dword[rbp - 72]
        mov esi, dword[rbp - 56]
        push 16
        pop rcx
        mov edx, ecx
        mov r8d, 128
        call kfm_box
        mov eax, dword[client_width]
        lea rcx, [r14 + 66]
        cmp eax, 8207
        jg kfar_LBB5_109
        add eax, -16
        cdq
        push 8
        pop rsi
        idiv esi
kfar_LBB5_108:
        cmp rcx, rax
        jae kfar_LBB5_110
kfar_LBB5_109:
        lea edi, [8*rcx + 8]
        mov esi, dword[rbp - 56]
        push 8
        pop rdx
        push 16
        pop rcx
        mov r8d, 128
        call kfm_box
kfar_LBB5_110:
        mov eax, r13d
        shr eax, 4
        lea rdx, [paint_view.digits]
        mov al, byte[rax + rdx]
        lea rcx, [paint_view.line]
        mov r12, qword[rbp - 48]
        mov byte[r12 + rcx - 2], al
        mov eax, r13d
        and eax, 15
        mov al, byte[rax + rdx]
        mov byte[r12 + rcx - 1], al
        lea eax, [r13 - 32]
        cmp eax, 95
        push 46
        pop rdi
        cmovb edi, r13d
        cmp r13d, 128
        jb kfar_LBB5_113
        mov eax, dword[view+64]
        cmp eax, 2
        ja kfar_LBB5_113
        add r13d, -128
        shl rax, 8
        lea rdx, [legacy_codepoints]
        add rax, rdx
        movzx edi, word[rax + 2*r13]
kfar_LBB5_113:
        add r15, rcx
        mov rsi, r15
        call encode_glyph
        add ebx, eax
        inc r14
        mov rax, qword[view+8]
        add r12, 3
        mov qword[rbp - 48], r12
        add dword[rbp - 72], 24
        mov r13, qword[rbp - 64]
        jmp kfar_LBB5_98
kfar_LBB5_114:
        mov rdi, r13
        mov rsi, r14
        call text_row
        mov r13, rax
        mov edx, dword[view+56]
        test edx, edx
        je kfar_LBB5_118
        mov eax, dword[view+52]
        lea edi, [8*rax + 8]
        shl edx, 3
        mov esi, dword[rbp - 56]
        push 16
        pop rcx
        mov r8d, 128
        call kfm_box
        jmp kfar_LBB5_118
kfar_LBB5_116:
        mov rax, qword[rbp - 64]
        lea r12, [rax + r14]
        inc r12
kfar_LBB5_117:
        lea r14, [paint_view.line]
        mov byte[r15 + r14], 0
        mov r13, r12
        mov rbx, qword[rbp - 88]
        lea r15, [paint_view.digits]
kfar_LBB5_118:
        push 8
        pop rdi
        mov esi, dword[rbp - 56]
        mov edx, 65535
        mov rcx, r14
        call kfm_text
        inc ebx
        jmp kfar_LBB5_88
kfar_LBB5_119:
        add esi, -20
        mov rcx, qword[status]
        test rcx, rcx
        jne kfar_LBB5_136
        cmp dword[view+84], 0
        je kfar_LBB5_135
        lea rcx, [kfar_L_str_50]
        jmp kfar_LBB5_136
kfar_LBB5_122:
        mov esi, dword[client_height]
        add esi, -35
        mov rax, qword[status]
        test rax, rax
        lea rcx, [kfar_L_str_26]
        cmovne rcx, rax
kfar_LBB5_123:
        push 8
        pop rdi
        mov edx, 16776960
        call kfm_text
        mov esi, dword[client_height]
        add esi, -20
        lea rcx, [kfar_L_str_27]
        push 8
        pop rdi
        mov edx, 65535
        call kfm_text
        mov edi, dword[client_width]
        shr edi, 1
        mov esi, dword[client_height]
        add esi, -20
        lea rcx, [kfar_L_str_28]
        mov edx, 65535
        call kfm_text
        mov esi, dword[arc+32836]
        test esi, esi
        je kfar_LBB5_125
        lea rdi, [paint_archive.label]
        call paint_mask
kfar_LBB5_125:
        cmp dword[arc+32796], 0
        je kfar_LBB5_133
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfar_L_str_29]
        push 16
        pop r14
        push 20
        pop rsi
        mov edi, r14d
        mov edx, 11397364
        call dialog_text
        mov eax, dword[active]
        xor rax, 1
        imul rsi, rax, 1314872
        add rsi, qword[panes]
        lea rbx, [paint_archive.label]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        cmp dword[arc+32816], 0
        push 60
        pop rax
        push 40
        pop rsi
        cmove esi, eax
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        cmp dword[arc+32816], 0
        je kfar_LBB5_132
        lea rcx, [kfar_L_str_30]
        push 16
        pop rdi
        push 60
        pop rsi
        mov edx, 11397364
        call dialog_text
        mov ecx, dword[arc+32832]
        cmp ecx, 32
        push 32
        pop rax
        cmovb eax, ecx
        xor ecx, ecx
kfar_LBB5_128:
        cmp rax, rcx
        je kfar_LBB5_130
        mov byte[rcx + rbx], 42
        inc rcx
        jmp kfar_LBB5_128
kfar_LBB5_130:
        mov byte[rax + rbx], 0
        push 96
        pop rdi
        push 60
        pop rsi
        mov edx, 11397364
        mov rcx, rbx
        call dialog_text
        cmp dword[arc+32824], 0
        je kfar_LBB5_132
        lea rcx, [kfar_L_str_31]
        push 16
        pop rdi
        push 80
        pop rsi
        mov edx, 11397364
        call dialog_text
kfar_LBB5_132:
        lea rcx, [kfar_L_str_32]
        push 16
        pop rdi
        push 108
        pop rsi
        mov edx, 11320525
        call dialog_text
kfar_LBB5_133:
        call quick_paint
        call draw_grip
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
kfar_LBB5_134:
        lea rcx, [kfar_L_str_47]
        push 16
        pop rbx
        push 18
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rdi, [paint_editor.line]
        call paint_far_field
        mov rax, qword[edit_error]
        test rax, rax
        lea rcx, [kfar_L_str_48]
        cmovne rcx, rax
        mov rax, qword[status]
        test rax, rax
        cmovne rcx, rax
        push 115
        pop rsi
        mov edi, ebx
        jmp kfar_LBB5_144
kfar_LBB5_135:
        cmp dword[view+88], 0
        lea rax, [kfar_L_str_52]
        lea rcx, [kfar_L_str_51]
        cmove rcx, rax
kfar_LBB5_136:
        push 8
        pop rdi
        mov edx, 16776960
        call kfm_text
        cmp dword[view+72], 0
        je kfar_LBB5_241
        mov ecx, -576
        mov eax, dword[client_width]
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov edx, -192
        mov eax, dword[client_height]
        add eax, edx
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfar_L_str_64]
        push 16
        pop rdi
        push 10
        pop rsi
        mov edx, 11397364
        call dialog_text
        lea r14, [reltable.far_paint.297]
        xor r13d, r13d
        push 20
        pop rbx
        mov r12, r14
        xor r15d, r15d
kfar_LBB5_138:
        cmp r15, 5
        je kfar_LBB5_143
        mov eax, dword[view+76]
        cmp r15, rax
        jne kfar_LBB5_141
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 12]
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        lea esi, [rax + r13]
        add esi, 32
        mov edx, 552
        mov ecx, ebx
        mov r8d, 3561074
        call kfm_box
        mov esi, r13d
        jmp kfar_LBB5_142
kfar_LBB5_141:
        imul rsi, r15, 22
kfar_LBB5_142:
        movsxd rcx, dword[r12]
        add rcx, r14
        add esi, 34
        mov edi, ebx
        mov edx, 15330802
        call dialog_text
        inc r15
        add r12, 4
        add r13d, 22
        jmp kfar_LBB5_138
kfar_LBB5_143:
        lea rcx, [kfar_L_str_65]
        push 16
        pop rdi
        mov esi, 150
kfar_LBB5_144:
        mov edx, 11320525
kfar_LBB5_145:
        call dialog_text
        jmp kfar_LBB5_241
kfar_LBB5_146:
        mov eax, dword[active]
        imul rsi, rax, 1314872
        add rsi, qword[panes]
kfar_LBB5_147:
        mov r14d, 65535
kfar_LBB5_148:
        mov eax, dword[client_width]
        add eax, -16
        cdq
        push 8
        pop r15
        idiv r15d
        lea r12, [far_paint.line]
        mov rdi, r12
        mov edx, eax
        call clipped
        mov esi, dword[client_height]
        add esi, -35
        mov edi, r15d
        mov edx, r14d
        mov rcx, r12
        call kfm_text
        push 1
        pop r13
        lea r15, [keybar]
kfar_LBB5_149:
        cmp r13, 11
        je kfar_LBB5_151
        mov eax, dword[client_width]
        imul eax, ebx
        cdq
        mov qword[rbp - 48], r15
        mov r15d, ebx
        push 10
        pop rbx
        idiv ebx
        mov r14d, eax
        lea r12, [far_paint.line]
        mov rdi, r12
        mov rsi, r13
        call decimal
        lea edi, [r14 + 2]
        mov esi, dword[client_height]
        add esi, -14
        push 2
        pop rdx
        mov ecx, 16777215
        mov r8, r12
        call small
        lea edi, [r14 + 16]
        mov esi, dword[client_height]
        add esi, -18
        mov eax, dword[client_width]
        imul eax, r13d
        cdq
        idiv ebx
        mov ebx, r15d
        mov r15, qword[rbp - 48]
        sub eax, r14d
        lea edx, [rax - 17]
        push 17
        pop rcx
        mov r8d, 32896
        call kfm_box
        add r14d, 20
        mov esi, dword[client_height]
        add esi, -14
        mov eax, dword[modifier_row]
        imul rax, rax, 80
        mov r8, qword[r15 + rax]
        mov edi, r14d
        push 7
        pop rdx
        xor ecx, ecx
        call small
        inc r13
        add r15, 8
        inc ebx
        jmp kfar_LBB5_149
kfar_LBB5_151:
        mov esi, dword[dialog]
        cmp esi, 1
        jne kfar_LBB5_155
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        xor r14d, r14d
        lea r15, [reltable.far_paint]
        push 14
        pop rbx
        push 16
        pop r12
kfar_LBB5_153:
        cmp r14, 32
        je kfar_LBB5_240
        movsxd rcx, dword[r14 + r15]
        add rcx, r15
        mov edi, ebx
        mov esi, r12d
        mov edx, 15330802
        call dialog_text
        add r14, 4
        add r12d, 21
        jmp kfar_LBB5_153
kfar_LBB5_155:
        lea eax, [rsi - 15]
        cmp eax, 1
        ja kfar_LBB5_157
        lea rdi, [far_paint.line]
        call paint_mask
        jmp kfar_LBB5_240
kfar_LBB5_157:
        test esi, esi
        push 14
        pop r12
        je kfar_LBB5_240
        cmp esi, 20
        je kfar_LBB5_166
        cmp esi, 22
        jne kfar_LBB5_174
        mov ecx, -576
        mov eax, dword[client_width]
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov edx, -192
        mov eax, dword[client_height]
        add eax, edx
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        call current
        mov rsi, qword[rax + 32]
        lea rbx, [rbp - 400]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        push 16
        pop rdi
        push 6
        pop rsi
        mov edx, 11397364
        mov rcx, rbx
        call dialog_text
        mov r14, qword[actions]
        mov ecx, dword[r14 + 20]
        imul r15, rcx, 24
        add r15, 32
        imul r12d, ecx, 18
        add r12d, 30
kfar_LBB5_161:
        mov eax, dword[r14 + 16]
        cmp rcx, rax
        jae kfar_LBB5_240
        mov ebx, dword[r14 + 20]
        lea eax, [rbx + 7]
        cmp rcx, rax
        jae kfar_LBB5_240
        mov eax, dword[r14 + 24]
        mov qword[rbp - 48], rcx
        cmp rcx, rax
        jne kfar_LBB5_165
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 12]
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        imul ecx, ebx, 18
        sub eax, ecx
        lea esi, [rax + r12]
        mov edx, 552
        push 17
        pop rcx
        mov r8d, 32896
        call kfm_box
        mov r14, qword[actions]
kfar_LBB5_165:
        imul ebx, ebx, -18
        add ebx, r12d
        mov rsi, qword[r14 + r15]
        mov r13, r15
        lea r15, [rbp - 400]
        mov rdi, r15
        push 66
        pop rdx
        call clipped
        mov eax, dword[r14 + 24]
        mov r14, qword[rbp - 48]
        cmp r14, rax
        mov edx, 11397364
        mov eax, 0
        cmove edx, eax
        push 20
        pop rdi
        mov esi, ebx
        mov rcx, r15
        mov r15, r13
        call dialog_text
        mov rcx, r14
        inc rcx
        mov r14, qword[actions]
        add r15, 24
        add r12d, 18
        jmp kfar_LBB5_161
kfar_LBB5_166:
        mov ecx, -576
        mov eax, dword[client_width]
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov edx, -192
        mov eax, dword[client_height]
        add eax, edx
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfar_L_str_103]
        push 16
        pop rbx
        push 6
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfar_L_str_104]
        push 50
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        xor r13d, r13d
        push 26
        pop rbx
        lea r14, [rbp - 400]
        push 66
        pop r15
        push 20
        pop r12
kfar_LBB5_167:
        cmp r13d, 2
        je kfar_LBB5_172
        cmp r13d, dword[scan+12300]
        jne kfar_LBB5_170
        mov rdi, r14
        mov esi, ebx
        call paint_field_at
        jmp kfar_LBB5_171
kfar_LBB5_170:
        test r13d, r13d
        lea rsi, [scan+4096]
        lea rax, [scan]
        cmove rsi, rax
        mov rdi, r14
        mov edx, r15d
        call clipped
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
        lea esi, [rbx + rax]
        add esi, -2
        mov edx, 540
        mov ecx, r12d
        mov r8d, 1582386
        call kfm_box
        mov edi, r12d
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r14
        call dialog_text
kfar_LBB5_171:
        inc r13d
        add ebx, 44
        jmp kfar_LBB5_167
kfar_LBB5_172:
        test byte[vf+4100], 1
        lea rax, [kfar_L_str_106]
        lea rcx, [kfar_L_str_105]
        cmove rcx, rax
        push 16
        pop rdi
        push 96
        pop rbx
        mov esi, ebx
        mov edx, 11397364
        call dialog_text
        test byte[vf+4100], 2
        lea rax, [kfar_L_str_108]
        lea rcx, [kfar_L_str_107]
        cmove rcx, rax
        mov edi, 214
        mov esi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfar_L_str_109]
        mov edi, 402
        mov esi, ebx
        mov edx, 11397364
        call dialog_text
        mov eax, dword[scan+12296]
        test eax, eax
        je kfar_LBB5_182
        dec eax
        lea rcx, [charset_names]
        mov rcx, qword[rcx + 8*rax]
        jmp kfar_LBB5_183
kfar_LBB5_174:
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        mov ebx, dword[dialog]
        cmp ebx, 14
        je kfar_LBB5_205
        cmp ebx, 2
        je kfar_LBB5_184
        cmp ebx, 8
        je kfar_LBB5_200
        cmp ebx, 9
        je kfar_LBB5_199
        cmp ebx, 1
        jne kfar_LBB5_202
        xor r14d, r14d
        lea r15, [reltable.far_paint.298]
        push 16
        pop rbx
kfar_LBB5_180:
        cmp r14, 32
        je kfar_LBB5_240
        movsxd rcx, dword[r14 + r15]
        add rcx, r15
        mov edi, ebx
        mov esi, r12d
        mov edx, 15330802
        call dialog_text
        add r14, 4
        add r12d, 20
        jmp kfar_LBB5_180
kfar_LBB5_182:
        lea rcx, [kfar_L_str_110]
kfar_LBB5_183:
        push 96
        pop rsi
        mov edi, 434
        mov edx, 11397364
        call dialog_text
        mov rax, qword[edit_error]
        test rax, rax
        lea rcx, [kfar_L_str_111]
        cmovne rcx, rax
        push 16
        pop rbx
        push 118
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call dialog_text
        lea rcx, [kfar_L_str_112]
        mov edi, ebx
        mov esi, 146
        mov edx, 11397364
        jmp kfar_LBB5_239
kfar_LBB5_184:
        cmp dword[dialog_pane], 0
        lea rax, [kfar_L_str_128]
        lea rcx, [kfar_L_str_127]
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
        lea r12, [rbp - 400]
        push 28
        pop r13
        xor eax, eax
kfar_LBB5_185:
        cmp r15, 53
        ja kfar_LBB5_197
        cmp ebx, 161
        jge kfar_LBB5_197
        mov rcx, qword[disk_choices]
        bt rcx, r15
        jae kfar_LBB5_191
        lea r14d, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfar_LBB5_196
        mov rdi, r12
        cmp r15, 47
        ja kfar_LBB5_192
        mov esi, r15d
        call volume_path
        jmp kfar_LBB5_193
kfar_LBB5_191:
        mov r14d, eax
        jmp kfar_LBB5_196
kfar_LBB5_192:
        push 16
        pop rsi
        lea rdx, [kfar_L_str_129]
        call copy_text
        movzx eax, byte[rbp - 386]
        add eax, r15d
        add al, -48
        mov byte[rbp - 386], al
kfar_LBB5_193:
        mov eax, dword[volume_choice]
        cmp r15, rax
        jne kfar_LBB5_195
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
kfar_LBB5_195:
        lea esi, [rbx + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r12
        call dialog_text
        add ebx, 24
kfar_LBB5_196:
        inc r15
        mov eax, r14d
        jmp kfar_LBB5_185
kfar_LBB5_197:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfar_LBB5_240
        lea rcx, [kfar_L_str_130]
        push 41
        pop rsi
        mov edi, 188
        jmp kfar_LBB5_238
kfar_LBB5_199:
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
        lea r14, [rbp - 400]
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
        lea rcx, [kfar_L_str_126]
        push 89
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call dialog_text
        mov eax, dword[active]
        imul rsi, rax, 1314872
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
        lea rcx, [kfar_L_str_48]
        mov edi, ebx
        mov esi, 144
        jmp kfar_LBB5_238
kfar_LBB5_200:
        lea rsi, [info_path]
        lea rbx, [rbp - 400]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfar_L_str_143]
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
        lea rcx, [kfar_L_str_144]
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
        lea rcx, [kfar_L_str_145]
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
        lea rcx, [kfar_L_str_146]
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
        je kfar_LBB5_208
        lea rcx, [kfar_L_str_147]
        push 16
        pop rdi
        mov esi, 140
        jmp kfar_LBB5_238
kfar_LBB5_202:
        call name_dialog
        test eax, eax
        je kfar_LBB5_210
        call caret_column
        mov r15d, eax
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        lea rdi, [rbp - 400]
        push 66
        pop rdx
        call clipped
        mov ebx, dword[dialog]
        cmp ebx, 13
        jne kfar_LBB5_212
        mov eax, dword[active]
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        call marked_count
        cmp eax, 2
        setae cl
        jmp kfar_LBB5_213
kfar_LBB5_205:
        cmp dword[batch+12], 0
        je kfar_LBB5_211
        mov eax, dword[batch]
        cmp eax, 5
        jne kfar_LBB5_231
        lea rsi, [kfar_L_str_114]
        jmp kfar_LBB5_232
kfar_LBB5_208:
        cmp dword[totals+24], 0
        je kfar_LBB5_240
        lea rcx, [kfar_L_str_148]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfar_LBB5_239
kfar_LBB5_210:
        cmp ebx, 6
        lea rax, [kfar_L_str_132]
        lea rdx, [kfar_L_str_133]
        cmove rdx, rax
        cmp ebx, 5
        lea rcx, [kfar_L_str_131]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfar_L_str_48]
        push 68
        pop rsi
        mov edi, ebx
        jmp kfar_LBB5_238
kfar_LBB5_211:
        lea rsi, [kfar_L_str_113]
        jmp kfar_LBB5_232
kfar_LBB5_212:
        xor ecx, ecx
kfar_LBB5_213:
        cmp ebx, 13
        sete r12b
        lea eax, [rbx - 5]
        cmp eax, 2
        setb dl
        and r12b, cl
        or r12b, dl
        cmp r12b, 1
        jne kfar_LBB5_226
        cmp ebx, 6
        lea rdx, [kfar_L_str_149]
        lea rcx, [kfar_L_str_150]
        cmove rcx, rdx
kfar_LBB5_215:
        push 2
        pop r13
kfar_LBB5_216:
        add ebx, -11
        cmp eax, r13d
        push 20
        pop rax
        push 14
        pop rsi
        cmovb esi, eax
        cmp ebx, 3
        cmovb esi, eax
        push 16
        pop rdi
        mov edx, 11397364
        call dialog_text
        mov r14d, -576
        mov eax, dword[client_width]
        add eax, r14d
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
        mov edx, 540
        mov r8d, 1582386
        call kfm_box
        lea rdi, [rbp - 76]
        call selection_columns
        test eax, eax
        je kfar_LBB5_218
        mov r8d, eax
        add r14d, dword[client_width]
        mov eax, r14d
        cdq
        idiv r13d
        mov ecx, dword[rbp - 76]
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
kfar_LBB5_218:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 400]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfar_LBB5_220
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
kfar_LBB5_220:
        mov eax, dword[dialog]
        cmp eax, 13
        ja kfar_LBB5_223
        mov ecx, 14432
        bt ecx, eax
        jae kfar_LBB5_223
        mov eax, dword[active]
        imul rsi, rax, 1314872
        add rsi, qword[panes]
        lea rbx, [rbp - 400]
        push 53
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfar_L_str_157]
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
kfar_LBB5_223:
        mov rax, qword[edit_error]
        test rax, rax
        setne sil
        mov edx, 16766604
        mov ecx, 11320525
        cmove edx, ecx
        lea rcx, [kfar_L_str_158]
        cmovne rcx, rax
        or r12b, sil
        jne kfar_LBB5_225
        mov eax, dword[dialog]
        lea edx, [rax - 14]
        add eax, -7
        cmp eax, -2
        lea rcx, [kfar_L_str_160]
        lea rax, [kfar_L_str_159]
        cmovae rcx, rax
        cmp edx, -3
        cmovae rcx, rax
        mov edx, 11320525
kfar_LBB5_225:
        push 16
        pop rdi
        push 106
        pop rsi
        call dialog_text
        mov ebx, -576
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
        lea rcx, [kfar_L_str_161]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfar_L_str_162]
        mov edi, 476
        mov esi, 138
        mov edx, 15330802
        jmp kfar_LBB5_239
kfar_LBB5_226:
        cmp ebx, 10
        je kfar_LBB5_267
        cmp ebx, 11
        push 2
        pop r13
        je kfar_LBB5_265
        cmp ebx, 12
        je kfar_LBB5_266
        cmp ebx, 13
        jne kfar_LBB5_268
        lea rcx, [kfar_L_str_151]
        jmp kfar_LBB5_216
kfar_LBB5_231:
        cmp eax, 6
        lea rax, [kfar_L_str_115]
        lea rsi, [kfar_L_str_116]
        cmove rsi, rax
kfar_LBB5_232:
        lea rbx, [rbp - 400]
        mov rdi, rbx
        call ft_append
        lea rsi, [kfar_L_str_41]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [kfar_L_str_117]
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
        je kfar_LBB5_235
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfar_LBB5_235
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfar_L_str_118]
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
kfar_LBB5_235:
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
        je kfar_LBB5_260
        lea rcx, [kfar_L_str_119]
        push 16
        pop rdi
        push 126
kfar_LBB5_237:
        pop rsi
kfar_LBB5_238:
        mov edx, 11320525
kfar_LBB5_239:
        call dialog_text
kfar_LBB5_240:
        call quick_paint
kfar_LBB5_241:
        cmp dword[vf+4104], 0
        je kfar_LBB5_243
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfar_L_str_163]
        push 16
        pop rbx
        push 18
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rdi, [rbp - 400]
        call paint_far_field
        test byte[vf+4100], 1
        lea rax, [kfar_L_str_106]
        lea rcx, [kfar_L_str_105]
        cmove rcx, rax
        push 80
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        call dialog_text
        test byte[vf+4100], 2
        lea rax, [kfar_L_str_108]
        lea rcx, [kfar_L_str_107]
        cmove rcx, rax
        push 104
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        call dialog_text
        mov rax, qword[edit_error]
        test rax, rax
        lea rcx, [kfar_L_str_164]
        cmovne rcx, rax
        mov edi, ebx
        mov esi, 142
        mov edx, 11320525
        call dialog_text
kfar_LBB5_243:
        cmp byte[menu_open], 1
        jne kfar_LBB5_259
        mov ecx, -576
        mov eax, dword[client_width]
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edi, eax
        mov edx, -192
        mov eax, dword[client_height]
        add eax, edx
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfar_L_str_165]
        push 16
        pop rdi
        push 6
        pop rsi
        mov edx, 11397364
        call dialog_text
        call screen_active
        mov r13d, eax
        mov r12d, dword[menu_top]
        imul r15d, r12d, 18
        add r15d, 28
        mov r14d, r12d
        mov dword[rbp - 72], eax
kfar_LBB5_245:
        call screen_count
        cmp r14d, eax
        jae kfar_LBB5_258
        lea eax, [r12 + 7]
        cmp r14d, eax
        jae kfar_LBB5_258
        mov ebx, 11397364
        cmp r14d, dword[menu_at]
        mov eax, 0
        cmove ebx, eax
        jne kfar_LBB5_249
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 12]
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        imul ecx, r12d, 18
        sub eax, ecx
        lea esi, [rax + r15]
        mov edx, 552
        push 17
        pop rcx
        mov r8d, 32896
        call kfm_box
kfar_LBB5_249:
        imul r12d, r12d, -18
        add r12d, r15d
        lea eax, [r14 + 55]
        cmp r14d, 36
        movzx eax, al
        push 32
        pop rcx
        cmovae eax, ecx
        lea ecx, [r14 + 48]
        cmp r14d, 10
        movzx ecx, cl
        cmovae ecx, eax
        mov byte[rbp - 76], cl
        mov word[rbp - 75], 46
        push 16
        pop rdi
        mov esi, r12d
        mov edx, ebx
        lea rcx, [rbp - 76]
        call dialog_text
        test r14d, r14d
        je kfar_LBB5_252
        cmp r13d, r14d
        jne kfar_LBB5_253
        xor eax, eax
        jmp kfar_LBB5_254
kfar_LBB5_252:
        push 48
        pop rdi
        mov esi, r12d
        mov edx, ebx
        lea rcx, [kfar_L_str_5]
        call dialog_text
        jmp kfar_LBB5_257
kfar_LBB5_253:
        test r13d, r13d
        setne al
        cmp r14d, r13d
        seta cl
        and cl, al
        movzx eax, cl
        mov edi, r14d
        sub edi, eax
        call screen_link
        mov rax, qword[rax]
kfar_LBB5_254:
        mov qword[rbp - 48], r15
        lea rcx, [rax + 24]
        lea r13, [rax + 40]
        test rax, rax
        lea rdx, [dialog]
        cmove rcx, rdx
        mov edx, dword[rcx]
        lea rcx, [source_path]
        cmove r13, rcx
        lea rcx, [kfar_L_str_166]
        cmp edx, 18
        jne kfar_LBB5_256
        lea rcx, [rax + 4136]
        test rax, rax
        lea rsi, [ed]
        cmove rcx, rsi
        cmp dword[rcx + 52], 0
        lea rcx, [kfar_L_str_167]
        lea rsi, [kfar_L_str_6]
        cmove rcx, rsi
kfar_LBB5_256:
        lea rsi, [rax + 8432]
        test rax, rax
        lea rax, [scan]
        cmove rsi, rax
        cmp edx, 21
        cmove r13, rsi
        lea rax, [kfar_L_str_34]
        cmove rcx, rax
        push 48
        pop rdi
        mov esi, r12d
        mov edx, ebx
        call dialog_text
        lea r15, [rbp - 400]
        mov rdi, r15
        mov rsi, r13
        push 52
        pop rdx
        call clipped
        mov edi, 128
        mov esi, r12d
        mov edx, ebx
        mov rcx, r15
        call dialog_text
        mov r13d, dword[rbp - 72]
        mov r15, qword[rbp - 48]
kfar_LBB5_257:
        inc r14d
        mov r12d, dword[menu_top]
        add r15d, 18
        jmp kfar_LBB5_245
kfar_LBB5_258:
        lea rcx, [kfar_L_str_168]
        push 16
        pop rdi
        mov esi, 156
        mov edx, 11320525
        call dialog_text
kfar_LBB5_259:
        call draw_grip
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB5_260:
        cmp dword[batch+4156], 0
        je kfar_LBB5_262
        mov rsi, qword[batch+4144]
        lea rbx, [rbp - 400]
        mov rdi, rbx
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -400
        cmp dword[batch], 7
        lea rax, [kfar_L_str_120]
        lea rsi, [kfar_L_str_121]
        cmove rsi, rax
        jmp kfar_LBB5_272
kfar_LBB5_262:
        cmp qword[batch+4168], 0
        je kfar_LBB5_269
        cmp dword[batch+4128], 0
        je kfar_LBB5_270
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfar_LBB5_271
kfar_LBB5_265:
        lea rcx, [kfar_L_str_152]
        jmp kfar_LBB5_216
kfar_LBB5_266:
        lea rcx, [kfar_L_str_153]
        jmp kfar_LBB5_216
kfar_LBB5_267:
        lea rcx, [kfar_L_str_154]
        jmp kfar_LBB5_215
kfar_LBB5_268:
        cmp ebx, 4
        lea rdx, [kfar_L_str_155]
        lea rcx, [kfar_L_str_156]
        cmove rcx, rdx
        jmp kfar_LBB5_216
kfar_LBB5_269:
        lea rcx, [kfar_L_str_125]
        push 16
        pop rdi
        push 122
        jmp kfar_LBB5_237
kfar_LBB5_270:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 40
        imul rax, rax, 1314872
        add rax, qword[panes]
        add rax, rcx
        add rax, 4152
kfar_LBB5_271:
        mov r14, qword[rax]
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
        pop rbx
        mov edx, 544
        mov ecx, ebx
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
        div r14
        cmp dword[batch], 6
        mov ecx, 16711680
        mov r8d, 16742144
        cmove r8d, ecx
        mov edx, eax
        mov ecx, ebx
        call kfm_box
        mov esi, dword[batch+4144]
        lea rbx, [rbp - 400]
        mov rdi, rbx
        call ft_number
        lea rsi, [kfar_L_str_122]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, r14d
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfar_L_str_123]
        lea rsi, [kfar_L_str_124]
        cmove rsi, rcx
        mov rdi, rax
kfar_LBB5_272:
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfar_LBB5_239
screen_close_request:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call close_actions
        xor eax, eax
        mov byte[quick_active], al
        mov byte[menu_open], al
        mov ecx, dword[dialog]
        cmp ecx, 18
        jne kfar_LBB6_2
        cmp dword[ed+52], 0
        je kfar_LBB6_2
kfar_LBB6_23:
        and qword[vf+4104], 0
        mov byte[closing_screens], 1
        mov dword[ed+44], 1
        xor eax, eax
kfar_LBB6_24:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfar_LBB6_2:
        lea rdx, [parked]
        push 1
        pop rax
        mov ebx, eax
kfar_LBB6_3:
        mov rdx, qword[rdx]
        test rdx, rdx
        je kfar_LBB6_24
        cmp dword[rdx + 24], 18
        jne kfar_LBB6_6
        cmp dword[rdx + 4188], 0
        jne kfar_LBB6_7
kfar_LBB6_6:
        inc ebx
        add rdx, 16
        jmp kfar_LBB6_3
kfar_LBB6_7:
        cmp ecx, 8
        je kfar_LBB6_10
        cmp ecx, 14
        jne kfar_LBB6_11
        push 1
        pop rdi
        call close_stream
        and dword[dialog], 0
        jmp kfar_LBB6_13
kfar_LBB6_10:
        call stop_info
        mov ecx, dword[dialog]
kfar_LBB6_11:
        cmp ecx, 19
        jne kfar_LBB6_13
        call zip_leave
kfar_LBB6_13:
        cmp dword[scan+12304], 0
        je kfar_LBB6_15
        call scan_stop
kfar_LBB6_15:
        mov eax, dword[dialog]
        cmp eax, 17
        je kfar_LBB6_19
        cmp eax, 18
        je kfar_LBB6_20
        cmp eax, 21
        je kfar_LBB6_21
        and dword[dialog], 0
        jmp kfar_LBB6_21
kfar_LBB6_20:
        and dword[ed+44], 0
        jmp kfar_LBB6_21
kfar_LBB6_19:
        and dword[view+72], 0
kfar_LBB6_21:
        call screen_active
        dec eax
        cmp eax, ebx
        adc ebx, 0
        mov edi, ebx
        call screen_switch
        xor eax, eax
        cmp dword[dialog], 18
        jne kfar_LBB6_24
        cmp dword[ed+52], 0
        jne kfar_LBB6_23
        jmp kfar_LBB6_24
pane_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        mov r15d, dword[client_height]
        lea eax, [r15 - 96]
        push 16
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        shl ebx, 4
        call panel_capacity
        xor edx, edx
        cmp r15d, 112
        jl kfar_LBB7_1
        mov esi, dword[r14 + 4100]
        mov ecx, esi
        sub ecx, eax
        jle kfar_LBB7_1
        imul eax, ebx
        cdq
        idiv esi
        cmp eax, 10
        push 9
        pop rsi
        cmovge esi, eax
        sub ebx, esi
        mov eax, dword[r14 + 4108]
        imul eax, ebx
        cdq
        idiv ecx
        mov rdx, rbx
        shl rdx, 32
        shl rax, 32
        or rcx, rax
        mov ebx, esi
        jmp kfar_LBB7_4
kfar_LBB7_1:
        xor ecx, ecx
kfar_LBB7_4:
        mov eax, ebx
        or rax, rdx
        mov rdx, rcx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
move_selection:
        mov eax, dword[rdi + 4100]
        test eax, eax
        je kfar_LBB8_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        add esi, dword[rdi + 4104]
        xor ecx, ecx
        test esi, esi
        cmovg ecx, esi
        lea r14d, [rax - 1]
        cmp ecx, eax
        cmovb r14d, ecx
        mov dword[rdi + 4104], r14d
        mov r15d, dword[rdi + 4108]
        cmp r14d, r15d
        jae kfar_LBB8_3
        mov dword[rbx + 4108], r14d
        mov r15d, r14d
kfar_LBB8_3:
        mov rdi, rbx
        call panel_capacity
        add r15d, eax
        cmp r14d, r15d
        jb kfar_LBB8_5
        sub r14d, eax
        inc r14d
        mov dword[rbx + 4108], r14d
kfar_LBB8_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
kfar_LBB8_6:
        ret
        align 16
kfar_LCPI9_0:
        dd 0
        dd 0
        dd 0
        dd 4294967295
far_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r12d, esi
        mov r13d, edi
        cmp byte[menu_open], 0
        je kfar_LBB9_4
        cmp r13d, 88
        je kfar_LBB9_3
        cmp r13d, 1
        jne kfar_LBB9_23
kfar_LBB9_3:
        mov byte[menu_open], 0
        jmp kfar_LBB9_26
kfar_LBB9_4:
        mov r14d, edx
        cmp r13d, 88
        je kfar_LBB9_7
        cmp r13d, 15
        jne kfar_LBB9_15
        test r14b, 4
        je kfar_LBB9_15
kfar_LBB9_7:
        mov eax, dword[dialog]
        test eax, eax
        je kfar_LBB9_9
        lea ecx, [rax - 19]
        cmp ecx, -2
        setb cl
        cmp eax, 21
        setne dl
        test dl, cl
        jne kfar_LBB9_15
kfar_LBB9_9:
        cmp dword[vf+4108], 0
        jne kfar_LBB9_15
        mov ecx, dword[vf+4104]
        or ecx, dword[scan+12304]
        jne kfar_LBB9_15
        cmp eax, 18
        jne kfar_LBB9_13
        cmp dword[ed+44], 0
        jne kfar_LBB9_15
kfar_LBB9_13:
        cmp eax, 17
        jne kfar_LBB9_82
        cmp dword[view+72], 0
        je kfar_LBB9_82
kfar_LBB9_15:
        mov r15d, r14d
        and r15d, 8
        cmp r13d, 67
        jne kfar_LBB9_19
        test r15d, r15d
        je kfar_LBB9_19
        xor ebx, ebx
        push 13
        pop rdi
        push 99
        pop rsi
        push 17
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfar_LBB9_106
        lea rax, [kfar_L_str_178]
        mov qword[status], rax
        jmp kfar_LBB9_106
kfar_LBB9_19:
        call screen_active
        mov dword[rbp - 80], eax
        mov ebx, dword[dialog]
        mov rax, qword[media_generation]
        mov qword[rbp - 120], rax
        test ebx, ebx
        je kfar_LBB9_43
        cmp ebx, 22
        jne kfar_LBB9_39
        cmp r13d, 1
        jne kfar_LBB9_58
        call close_actions
        jmp kfar_LBB9_92
kfar_LBB9_23:
        mov eax, r13d
        and eax, -257
        cmp eax, 28
        jne kfar_LBB9_29
        mov edi, dword[menu_at]
kfar_LBB9_25:
        call screen_switch
        jmp kfar_LBB9_26
kfar_LBB9_29:
        cmp r13d, 327
        je kfar_LBB9_90
        cmp r13d, 337
        je kfar_LBB9_89
        cmp r13d, 329
        je kfar_LBB9_85
        cmp r13d, 335
        je kfar_LBB9_36
        cmp r13d, 336
        je kfar_LBB9_86
        cmp r13d, 328
        jne kfar_LBB9_87
        mov eax, dword[menu_at]
        test eax, eax
        jne kfar_LBB9_37
kfar_LBB9_36:
        call screen_count
kfar_LBB9_37:
        dec eax
        jmp kfar_LBB9_38
kfar_LBB9_39:
        cmp ebx, 19
        jne kfar_LBB9_61
        cmp dword[arc+32836], 0
        jne kfar_LBB9_61
        cmp dword[arc+32796], 0
        jne kfar_LBB9_61
        cmp dword[arc+32800], 0
        jne kfar_LBB9_61
kfar_LBB9_43:
        mov al, byte[quick_active]
        test al, al
        je kfar_LBB9_49
        mov edx, r13d
        and edx, 127
        xor r9d, r9d
        cmp edx, 56
        ja kfar_LBB9_46
        mov rcx, 90076391130791936
        bt rcx, rdx
        jb kfar_LBB9_93
kfar_LBB9_46:
        mov ecx, r14d
        and ecx, 4
        cmp edx, 28
        jne kfar_LBB9_130
        test ecx, ecx
        je kfar_LBB9_130
        and r14d, 3
        neg r14d
        mov edi, 0
        sbb edi, edi
        or edi, 1
        call quick_find
        jmp kfar_LBB9_92
kfar_LBB9_49:
        mov ecx, r14d
        and ecx, 4
kfar_LBB9_50:
        mov edx, r12d
        and edx, -2048
        cmp edx, 55296
        je kfar_LBB9_60
        cmp r12d, 1114111
        ja kfar_LBB9_60
        cmp r12d, 127
        je kfar_LBB9_60
        cmp r13d, 63
        ja kfar_LBB9_60
        cmp r12d, 32
        jb kfar_LBB9_60
        test ecx, ecx
        jne kfar_LBB9_60
        test al, al
        je kfar_LBB9_77
        xor r9d, r9d
        cmp dword[quick_chars], 63
        jbe kfar_LBB9_79
        jmp kfar_LBB9_93
kfar_LBB9_58:
        mov rsi, qword[actions]
        mov edi, dword[rsi + 24]
        mov eax, r13d
        and eax, -257
        cmp eax, 28
        jne kfar_LBB9_65
kfar_LBB9_59:
        call choose_action
        jmp kfar_LBB9_92
kfar_LBB9_60:
        mov byte[quick_active], 0
kfar_LBB9_61:
        mov eax, ebx
        and eax, -2
        cmp eax, 20
        jne kfar_LBB9_63
        mov edi, r13d
        mov esi, r12d
        mov edx, r14d
        call scan_key
        jmp kfar_LBB9_92
kfar_LBB9_63:
        cmp ebx, 19
        jne kfar_LBB9_71
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        call zip_key
        jmp kfar_LBB9_92
kfar_LBB9_65:
        xor r9d, r9d
        mov ecx, 0
        cmp r13d, 327
        je kfar_LBB9_146
        mov ecx, dword[rsi + 16]
        cmp r13d, 336
        je kfar_LBB9_134
        cmp r13d, 335
        je kfar_LBB9_70
        cmp r13d, 328
        jne kfar_LBB9_135
        test edi, edi
        cmovne ecx, edi
kfar_LBB9_70:
        dec ecx
        jmp kfar_LBB9_146
kfar_LBB9_71:
        mov rdx, qword[panes]
        mov edi, dword[active]
        cmp ebx, 17
        jne kfar_LBB9_115
        cmp dword[view+72], 0
        je kfar_LBB9_115
        cmp r13d, 336
        je kfar_LBB9_152
        cmp r13d, 328
        je kfar_LBB9_151
        cmp r13d, 1
        jne kfar_LBB9_154
        and dword[view+72], 0
        jmp kfar_LBB9_92
kfar_LBB9_77:
        test r14b, 8
        je kfar_LBB9_61
        lea rdi, [kfar_L_str_37]
        xor esi, esi
        call begin_edit
        and dword[quick_chars], 0
        mov byte[quick_active], 1
        and qword[status], 0
kfar_LBB9_79:
        mov r14d, dword[caret]
        mov edi, r13d
        mov esi, r12d
        call edit_name
        cmp dword[caret], r14d
        je kfar_LBB9_91
        xor edi, edi
        call quick_find
        test eax, eax
        je kfar_LBB9_91
        inc dword[quick_chars]
        jmp kfar_LBB9_92
kfar_LBB9_82:
        mov byte[quick_active], 0
        call screen_active
        and dword[menu_top], 0
        mov dword[menu_at], eax
        mov byte[menu_open], 1
        cmp r13d, 15
        jne kfar_LBB9_26
        mov ebx, eax
        test r14b, 3
        je kfar_LBB9_149
        call screen_count
        mov r14d, eax
        dec r14d
        jmp kfar_LBB9_150
kfar_LBB9_85:
        mov eax, dword[menu_at]
        xor ecx, ecx
        sub eax, 7
        cmovb eax, ecx
kfar_LBB9_38:
        mov dword[menu_at], eax
        jmp kfar_LBB9_26
kfar_LBB9_86:
        mov ebx, dword[menu_at]
        inc ebx
        call screen_count
        mov ecx, eax
        mov eax, ebx
        xor edx, edx
        div ecx
        mov dword[menu_at], edx
        jmp kfar_LBB9_26
kfar_LBB9_87:
        lea eax, [r12 - 65]
        lea ecx, [r12 + 32]
        cmp eax, 26
        cmovae ecx, r12d
        lea eax, [rcx - 48]
        lea edx, [rcx - 97]
        add ecx, -87
        cmp edx, 26
        push -1
        pop rbx
        cmovb ebx, ecx
        cmp eax, 10
        cmovb ebx, eax
        call screen_count
        cmp ebx, eax
        jae kfar_LBB9_26
        mov edi, ebx
        jmp kfar_LBB9_25
kfar_LBB9_89:
        mov ebx, dword[menu_at]
        add ebx, 7
        call screen_count
        lea ecx, [rax - 1]
        cmp ebx, eax
        cmovb ecx, ebx
        mov dword[menu_at], ecx
        jmp kfar_LBB9_26
kfar_LBB9_90:
        and dword[menu_at], 0
kfar_LBB9_26:
        mov ecx, dword[menu_at]
        mov esi, dword[menu_top]
        cmp ecx, esi
        mov eax, esi
        cmovb eax, ecx
        lea edx, [rax + 7]
        xor ebx, ebx
        cmp ecx, esi
        jb kfar_LBB9_28
        cmp ecx, edx
        jb kfar_LBB9_106
kfar_LBB9_28:
        lea esi, [rcx - 6]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[menu_top], eax
        jmp kfar_LBB9_106
kfar_LBB9_91:
        mov dword[anchor], r14d
        mov dword[caret], r14d
        lea rax, [prompt]
        mov byte[r14 + rax], 0
kfar_LBB9_92:
        xor r9d, r9d
kfar_LBB9_93:
        cmp byte[closing_screens], 1
        jne kfar_LBB9_97
        cmp dword[dialog], 18
        jne kfar_LBB9_97
        cmp dword[ed+44], 1
        je kfar_LBB9_97
        mov byte[closing_screens], 0
kfar_LBB9_97:
        mov r15, qword[rbp - 120]
        cmp r15, qword[media_generation]
        mov r14d, dword[rbp - 80]
        je kfar_LBB9_100
        cmp qword[arc+36936], 0
        jne kfar_LBB9_100
        mov r12, r9
        call screen_media
        mov r9, r12
kfar_LBB9_100:
        test r14d, r14d
        je kfar_LBB9_103
        mov eax, dword[dialog]
        cmp eax, 21
        ja kfar_LBB9_107
        mov ecx, 2490368
        bt ecx, eax
        jae kfar_LBB9_107
kfar_LBB9_103:
        test r9d, r9d
        je kfar_LBB9_105
        call screen_close_request
        xor ebx, ebx
        test eax, eax
        setne bl
        jmp kfar_LBB9_106
kfar_LBB9_105:
        xor ebx, ebx
kfar_LBB9_106:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB9_107:
        and dword[screen_number], 0
        cmp byte[closing_screens], 1
        jne kfar_LBB9_109
        mov byte[closing_screens], 0
        call screen_close_request
        mov ebx, eax
        jmp kfar_LBB9_106
kfar_LBB9_109:
        cmp ebx, 21
        je kfar_LBB9_103
        test eax, eax
        jne kfar_LBB9_103
        cmp r14d, 1
        je kfar_LBB9_103
        dec r14d
        cmp r14d, dword[parked_count]
        ja kfar_LBB9_103
        cmp r15, qword[media_generation]
        jne kfar_LBB9_103
        mov edi, r14d
        mov rbx, r9
        call screen_resume
        mov r9, rbx
        jmp kfar_LBB9_103
kfar_LBB9_115:
        cmp ebx, 17
        je kfar_LBB9_118
        cmp ebx, 18
        jne kfar_LBB9_121
        cmp dword[ed+44], 0
        jne kfar_LBB9_121
kfar_LBB9_118:
        mov ecx, dword[vf+4104]
        mov eax, dword[vf+4108]
        cmp r13d, 65
        je kfar_LBB9_140
        test ecx, ecx
        jne kfar_LBB9_140
        test eax, eax
        jne kfar_LBB9_140
kfar_LBB9_121:
        cmp ebx, 17
        je kfar_LBB9_157
        cmp ebx, 18
        jne kfar_LBB9_170
        and qword[status], 0
        cmp r13d, 284
        push 28
        pop r15
        cmovne r15d, r13d
        mov eax, dword[ed+44]
        test eax, eax
        je kfar_LBB9_186
        cmp eax, 1
        jne kfar_LBB9_195
        cmp r15d, 60
        je kfar_LBB9_221
        cmp r15d, 21
        je kfar_LBB9_221
        cmp r15d, 28
        je kfar_LBB9_221
        xor r9d, r9d
        cmp r15d, 49
        je kfar_LBB9_223
        cmp r15d, 1
        jne kfar_LBB9_93
        jmp kfar_LBB9_227
kfar_LBB9_130:
        cmp r13d, 1
        je kfar_LBB9_173
        cmp r13d, 14
        jne kfar_LBB9_50
        cmp dword[quick_chars], 0
        je kfar_LBB9_93
        push 14
        pop rdi
        xor esi, esi
        call edit_name
        xor r9d, r9d
        dec dword[quick_chars]
        jmp kfar_LBB9_93
kfar_LBB9_134:
        inc edi
        mov eax, edi
        xor edx, edx
        div ecx
        mov ecx, edx
        jmp kfar_LBB9_146
kfar_LBB9_135:
        test r12d, r12d
        je kfar_LBB9_145
        lea eax, [r12 - 65]
        lea edx, [r12 + 32]
        cmp eax, 26
        cmovae edx, r12d
        lea r8, [rsi + 48]
        xor eax, eax
kfar_LBB9_137:
        cmp rcx, rax
        je kfar_LBB9_145
        cmp dword[r8], edx
        je kfar_LBB9_183
        inc rax
        add r8, 24
        jmp kfar_LBB9_137
kfar_LBB9_140:
        test ecx, ecx
        je kfar_LBB9_174
        cmp r13d, 61
        je kfar_LBB9_198
        cmp r13d, 60
        je kfar_LBB9_197
        cmp r13d, 1
        jne kfar_LBB9_199
        and dword[vf+4104], 0
        jmp kfar_LBB9_92
kfar_LBB9_145:
        mov ecx, edi
kfar_LBB9_146:
        mov edi, dword[rsi + 20]
        cmp ecx, edi
        mov eax, edi
        cmovb eax, ecx
        lea edx, [rax + 7]
        mov dword[rsi + 24], ecx
        cmp ecx, edi
        jb kfar_LBB9_148
        cmp ecx, edx
        jb kfar_LBB9_93
kfar_LBB9_148:
        lea edi, [rcx - 6]
        cmp ecx, edx
        cmovae eax, edi
        mov dword[rsi + 20], eax
        jmp kfar_LBB9_93
kfar_LBB9_149:
        push 1
        pop r14
kfar_LBB9_150:
        add r14d, ebx
        call screen_count
        mov ecx, eax
        mov eax, r14d
        xor edx, edx
        div ecx
        mov edi, edx
        jmp kfar_LBB9_25
kfar_LBB9_151:
        mov eax, dword[view+76]
        add eax, 4
        jmp kfar_LBB9_153
kfar_LBB9_152:
        mov eax, dword[view+76]
        inc eax
kfar_LBB9_153:
        xor r9d, r9d
        push 5
        pop rcx
        xor edx, edx
        div ecx
        mov dword[view+76], edx
        jmp kfar_LBB9_93
kfar_LBB9_154:
        mov eax, r13d
        and eax, -257
        cmp eax, 28
        jne kfar_LBB9_177
        mov edi, dword[view+76]
kfar_LBB9_156:
        call select_charset
        jmp kfar_LBB9_92
kfar_LBB9_157:
        and qword[status], 0
        lea eax, [r13 - 327]
        cmp eax, 10
        ja kfar_LBB9_159
        and qword[view+40], 0
kfar_LBB9_159:
        cmp r13d, 1
        je kfar_LBB9_167
        cmp r13d, 60
        je kfar_LBB9_237
        cmp r13d, 61
        je kfar_LBB9_167
        cmp r13d, 62
        je kfar_LBB9_245
        cmp r13d, 66
        je kfar_LBB9_234
        cmp r13d, 68
        je kfar_LBB9_167
        cmp r13d, 327
        je kfar_LBB9_236
        cmp r13d, 76
        jne kfar_LBB9_238
kfar_LBB9_167:
        mov rsi, qword[view]
        test rsi, rsi
        js kfar_LBB9_169
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB9_169:
        or qword[view], -1
        mov eax, dword[view+48]
        test eax, eax
        push 21
        pop rcx
        cmove ecx, eax
        mov dword[dialog], ecx
        and dword[view+48], 0
        jmp kfar_LBB9_92
kfar_LBB9_170:
        imul rcx, rdi, 1314872
        lea eax, [rbx - 15]
        cmp eax, 1
        ja kfar_LBB9_184
        cmp r13d, 1
        jne kfar_LBB9_207
kfar_LBB9_172:
        and dword[dialog], 0
        jmp kfar_LBB9_92
kfar_LBB9_173:
        mov byte[quick_active], 0
        jmp kfar_LBB9_93
kfar_LBB9_174:
        test eax, eax
        je kfar_LBB9_203
        xor r9d, r9d
        cmp r13d, 1
        jne kfar_LBB9_93
        and dword[vf+4108], 0
        lea rax, [kfar_L_str_196]
kfar_LBB9_258:
        mov qword[status], rax
        jmp kfar_LBB9_93
kfar_LBB9_177:
        xor r9d, r9d
        cmp r13d, 17
        je kfar_LBB9_251
        cmp r13d, 20
        je kfar_LBB9_248
        cmp r13d, 22
        je kfar_LBB9_250
        cmp r13d, 38
        je kfar_LBB9_249
        cmp r13d, 32
        jne kfar_LBB9_93
        and dword[view+64], 0
        jmp kfar_LBB9_252
kfar_LBB9_183:
        mov edi, eax
        jmp kfar_LBB9_59
kfar_LBB9_184:
        test ebx, ebx
        je kfar_LBB9_214
kfar_LBB9_185:
        mov edi, r13d
        mov esi, r12d
        mov edx, r14d
        call on_key
        mov r9d, eax
        jmp kfar_LBB9_93
kfar_LBB9_186:
        xor r9d, r9d
        cmp r15d, 68
        je kfar_LBB9_191
        cmp r15d, 42
        je kfar_LBB9_93
        cmp r15d, 54
        je kfar_LBB9_93
        cmp r15d, 60
        je kfar_LBB9_271
        cmp r15d, 1
        jne kfar_LBB9_273
kfar_LBB9_191:
        cmp dword[ed+52], 0
        je kfar_LBB9_223
        cmp r15d, 68
        jne kfar_LBB9_194
        and r14d, 3
        jne kfar_LBB9_222
kfar_LBB9_194:
        mov dword[ed+44], 1
        jmp kfar_LBB9_93
kfar_LBB9_195:
        cmp r15d, 1
        jne kfar_LBB9_224
        and dword[ed+44], 0
        jmp kfar_LBB9_92
kfar_LBB9_197:
        xor byte[vf+4100], 1
        jmp kfar_LBB9_92
kfar_LBB9_198:
        xor byte[vf+4100], 2
        jmp kfar_LBB9_92
kfar_LBB9_199:
        mov eax, r13d
        and eax, -257
        cmp eax, 28
        jne kfar_LBB9_228
        cmp byte[prompt], 0
        je kfar_LBB9_278
        call valid_query
        test eax, eax
        je kfar_LBB9_280
        call compile_query
        and dword[vf+4104], 0
        jmp kfar_LBB9_206
kfar_LBB9_203:
        and qword[status], 0
        xor r9d, r9d
        cmp r13d, 65
        jne kfar_LBB9_93
        test r14b, 3
        je kfar_LBB9_270
        cmp dword[vf+4112], 0
        je kfar_LBB9_270
kfar_LBB9_206:
        call start_file_search
        jmp kfar_LBB9_92
kfar_LBB9_207:
        mov eax, r13d
        and eax, -257
        cmp eax, 28
        jne kfar_LBB9_233
        cmp ebx, 15
        sete sil
        lea r12, [rdx + rcx]
        add r12, 4175
        mov eax, dword[r12 - 75]
        shl sil, 2
        mov byte[rbp - 44], sil
        imul r13, rax, 40
        xor r14d, r14d
kfar_LBB9_209:
        cmp r13, r14
        je kfar_LBB9_172
        mov r15b, byte[r12 + r14]
        test r15b, 2
        jne kfar_LBB9_213
        mov rdi, qword[r12 + r14 + 9]
        lea rsi, [prompt]
        call match_mask
        test eax, eax
        je kfar_LBB9_213
        and r15b, -7
        or r15b, byte[rbp - 44]
        mov byte[r12 + r14], r15b
kfar_LBB9_213:
        add r14, 40
        jmp kfar_LBB9_209
kfar_LBB9_214:
        lea rax, [rdx + rcx]
        mov qword[rbp - 56], rax
        and qword[status], 0
        mov eax, r13d
        and eax, -257
        mov dword[rbp - 76], eax
        xor eax, 28
        mov esi, r14d
        and esi, 15
        mov dword[rbp - 48], esi
        or eax, esi
        sete byte[rbp - 44]
        mov qword[rbp - 64], rdx
        mov qword[rbp - 72], rcx
        jne kfar_LBB9_253
        mov qword[rbp - 112], rdi
        call current
        test rax, rax
        je kfar_LBB9_254
        test byte[rax + 23], 1
        jne kfar_LBB9_254
        mov rdi, qword[rax + 32]
        mov qword[rbp - 104], rax
        call extension
        lea rsi, [kfar_L_str_179]
        mov rdi, rax
        call compare_text
        test eax, eax
        mov rsi, qword[rbp - 104]
        jne kfar_LBB9_254
        mov rdi, qword[rbp - 56]
        call item_path
        test eax, eax
        je kfar_LBB9_395
        mov rax, qword[rbp - 112]
        xor eax, 1
        imul rax, rax, 1314872
        mov rsi, qword[rbp - 64]
        add rsi, rax
        mov rdx, qword[media_generation]
        lea rdi, [source_path]
        lea rcx, [arc]
        call far_zip_open
        cmp eax, 2049
        jb kfar_LBB9_360
        call zip_release
        lea rax, [kfar_L_str_252]
        jmp kfar_LBB9_396
kfar_LBB9_221:
        and dword[ed+44], 0
kfar_LBB9_222:
        xor edi, edi
        call editor_save
        test eax, eax
        je kfar_LBB9_92
kfar_LBB9_223:
        call leave_editor
        jmp kfar_LBB9_92
kfar_LBB9_224:
        cmp r15d, 28
        jne kfar_LBB9_259
        cmp byte[prompt], 0
        je kfar_LBB9_259
        push 1
        pop rdi
        call editor_save
        xor r9d, r9d
        test eax, eax
        je kfar_LBB9_93
kfar_LBB9_227:
        and dword[ed+44], 0
        jmp kfar_LBB9_93
kfar_LBB9_228:
        test r14b, 4
        je kfar_LBB9_230
        mov edi, r13d
        call name_shortcut
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
kfar_LBB9_230:
        test r14b, 3
        je kfar_LBB9_232
        push 1
        pop rsi
        mov edi, r13d
        call move_editor
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
kfar_LBB9_232:
        mov edi, r13d
        jmp kfar_LBB9_264
kfar_LBB9_233:
        mov edi, r13d
        mov esi, r12d
        mov edx, r14d
        call edit_mask
        jmp kfar_LBB9_92
kfar_LBB9_234:
        test r14b, 3
        je kfar_LBB9_279
        mov dword[view+72], 1
        mov eax, dword[view+64]
        mov dword[view+76], eax
        jmp kfar_LBB9_92
kfar_LBB9_236:
        and qword[view+16], 0
        jmp kfar_LBB9_92
kfar_LBB9_237:
        xor byte[view+88], 1
        and dword[view+92], 0
        jmp kfar_LBB9_92
kfar_LBB9_238:
        push 1
        pop r12
        cmp r13d, 328
        je kfar_LBB9_299
        cmp r13d, 331
        je kfar_LBB9_242
        cmp r13d, 336
        je kfar_LBB9_299
        cmp r13d, 333
        jne kfar_LBB9_298
kfar_LBB9_242:
        cmp dword[view+84], 0
        je kfar_LBB9_326
        mov rax, qword[view+16]
        cmp r13d, 333
        jne kfar_LBB9_338
        inc rax
        cmp rax, qword[view+8]
        jae kfar_LBB9_92
        jmp kfar_LBB9_340
kfar_LBB9_245:
        xor r9d, r9d
        xor dword[view+84], 1
        jne kfar_LBB9_93
        cmp dword[view+64], 3
        jne kfar_LBB9_93
        and byte[view+16], -2
        jmp kfar_LBB9_93
kfar_LBB9_248:
        mov dword[view+64], 4
        jmp kfar_LBB9_252
kfar_LBB9_249:
        mov dword[view+64], 2
        jmp kfar_LBB9_252
kfar_LBB9_250:
        push 3
        pop rdi
        jmp kfar_LBB9_156
kfar_LBB9_251:
        mov dword[view+64], 1
kfar_LBB9_252:
        and qword[view+40], 0
        and dword[view+92], 0
        and dword[view+72], 0
        jmp kfar_LBB9_93
kfar_LBB9_253:
        cmp r13d, 349
        je kfar_LBB9_256
kfar_LBB9_254:
        cmp r13d, 68
        jne kfar_LBB9_265
        mov eax, r14d
        and eax, 3
        je kfar_LBB9_265
kfar_LBB9_256:
        push 1
        pop rdi
        call associated_action
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
        lea rax, [kfar_L_str_180]
        jmp kfar_LBB9_258
kfar_LBB9_259:
        test r14b, 4
        je kfar_LBB9_261
        mov edi, r15d
        call name_shortcut
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
kfar_LBB9_261:
        test r14b, 3
        je kfar_LBB9_263
        push 1
        pop rsi
        mov edi, r15d
        call move_editor
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
kfar_LBB9_263:
        mov edi, r15d
kfar_LBB9_264:
        mov esi, r12d
        call edit_name
        jmp kfar_LBB9_92
kfar_LBB9_265:
        cmp byte[rbp - 44], 0
        je kfar_LBB9_267
        xor edi, edi
        call associated_action
        xor r9d, r9d
        test eax, eax
        jne kfar_LBB9_93
kfar_LBB9_267:
        cmp r13d, 65
        jne kfar_LBB9_282
        test r15d, r15d
        je kfar_LBB9_282
        call scan_query
        jmp kfar_LBB9_92
kfar_LBB9_270:
        lea rdi, [vf]
        xor esi, esi
        call begin_edit
        xor r9d, r9d
        mov eax, dword[vf+4096]
        mov dword[vf+4100], eax
        mov dword[vf+4104], 1
        jmp kfar_LBB9_93
kfar_LBB9_271:
        test r14b, 3
        je kfar_LBB9_325
        lea rdi, [source_path]
        xor esi, esi
        call begin_edit
        lea rdi, [ed+80]
        call kfm_media
        xor r9d, r9d
        mov dword[ed+44], 2
        jmp kfar_LBB9_93
kfar_LBB9_273:
        mov eax, r15d
        and eax, 127
        cmp eax, 29
        je kfar_LBB9_93
        cmp eax, 56
        je kfar_LBB9_92
        and dword[ed+88], 0
        mov eax, r14d
        and eax, 4
        cmp r15d, 30
        jne kfar_LBB9_347
        test eax, eax
        je kfar_LBB9_347
        mov eax, dword[ed+16]
        mov dword[ed+28], eax
        mov qword[ed+92], 1
        or dword[ed+40], -1
        jmp kfar_LBB9_92
kfar_LBB9_278:
        lea rax, [kfar_L_str_197]
        jmp kfar_LBB9_281
kfar_LBB9_279:
        xor edi, edi
        cmp dword[view+64], 1
        setne dil
        jmp kfar_LBB9_156
kfar_LBB9_280:
        lea rax, [kfar_L_str_187]
kfar_LBB9_281:
        mov qword[edit_error], rax
        jmp kfar_LBB9_92
kfar_LBB9_282:
        lea ecx, [r13 - 2]
        cmp ecx, 9
        ja kfar_LBB9_341
        mov eax, r14d
        and eax, 256
        je kfar_LBB9_341
        lea eax, [r13 + 47]
        cmp r13d, 11
        mov rcx, 8391722832462047315
        mov qword[rbp - 96], rcx
        movzx eax, al
        push 48
        pop rcx
        cmovne ecx, eax
        mov word[rbp - 88], 48
        mov byte[rbp - 88], cl
        mov rax, qword[prefs+16]
        test rax, rax
        je kfar_LBB9_356
        lea rdi, [settings_path]
        lea rsi, [kfar_L_str_256]
        lea r14, [dest_path]
        lea rdx, [rbp - 96]
        mov rcx, r14
        mov r8d, 4096
        xor r9d, r9d
        call rax
        test eax, eax
        jne kfar_LBB9_356
        mov al, byte[dest_path]
        test al, al
        je kfar_LBB9_356
        cmp al, 47
        jne kfar_LBB9_293
        lea r14, [dest_path]
        movsx eax, byte[dest_path+1]
        lea ecx, [rax - 65]
        lea edx, [rax + 32]
        cmp ecx, 26
        cmovae edx, eax
        cmp edx, 114
        jne kfar_LBB9_294
        movsx eax, byte[dest_path+2]
        lea ecx, [rax - 65]
        lea edx, [rax + 32]
        cmp ecx, 26
        cmovae edx, eax
        cmp edx, 100
        jne kfar_LBB9_294
        cmp byte[dest_path+3], 47
        jne kfar_LBB9_294
        cmp byte[dest_path+4], 49
        jne kfar_LBB9_294
        lea rax, [dest_path+5]
        lea rcx, [dest_path]
        mov dl, byte[dest_path+5]
        cmp dl, 47
        cmove rcx, rax
        test dl, dl
        lea r14, [kfar_L_str_258]
        cmovne r14, rcx
        mov al, byte[r14]
kfar_LBB9_293:
        cmp al, 47
        jne kfar_LBB9_383
kfar_LBB9_294:
        lea rsi, [rbp - 192]
        mov rdi, r14
        call ft_stat
        lea rcx, [kfar_L_str_260]
        test rax, rax
        jne kfar_LBB9_437
        test byte[rbp - 184], 16
        je kfar_LBB9_437
        push 12
        pop rdi
        mov esi, 844123478
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 53
        jbe kfar_LBB9_435
        lea rcx, [kfar_L_str_261]
        jmp kfar_LBB9_437
kfar_LBB9_298:
        mov eax, dword[client_height]
        add eax, -48
        push 16
        pop rcx
        cdq
        idiv ecx
        mov r12d, eax
kfar_LBB9_299:
        lea eax, [r13 - 328]
        cmp eax, 2
        jb kfar_LBB9_302
        cmp r13d, 335
        jne kfar_LBB9_330
        mov rax, qword[view+8]
        mov qword[view+16], rax
kfar_LBB9_302:
        mov r14, qword[view+16]
kfar_LBB9_303:
        add r12d, -1
        jae kfar_LBB9_92
        test r14, r14
        je kfar_LBB9_92
        cmp dword[view+84], 0
        je kfar_LBB9_308
        sub r14, 16
        mov r15d, 0
        cmovae r15, r14
kfar_LBB9_307:
        mov qword[view+16], r15
        mov r14, r15
        jmp kfar_LBB9_303
kfar_LBB9_308:
        mov dword[rbp - 44], r12d
        cmp dword[dialog], 18
        setne al
        cmp dword[view+64], 3
        sete cl
        and cl, al
        movzx r13d, cl
        lea r12d, [r13 + 1]
        not r13
        and r13, r14
        je kfar_LBB9_312
        mov r15, r13
        sub r15, r12
        mov rdi, r15
        call file_unit
        cmp eax, 10
        jne kfar_LBB9_313
        test r15, r15
        je kfar_LBB9_312
        mov rax, r15
        sub rax, r12
        jmp kfar_LBB9_314
kfar_LBB9_312:
        xor r15d, r15d
        jmp kfar_LBB9_315
kfar_LBB9_313:
        mov rax, r15
        mov r15, r13
kfar_LBB9_314:
        mov r13, rax
        mov rdi, rax
        call file_unit
        cmp eax, 13
        cmove r15, r13
kfar_LBB9_315:
        mov rcx, r15
        neg rcx
        sub r15, r12
kfar_LBB9_316:
        mov r13, rcx
        test rcx, rcx
        je kfar_LBB9_321
        lea rax, [r14 + r13]
        cmp rax, 4095
        ja kfar_LBB9_321
        mov rdi, r15
        call file_unit
        test eax, eax
        js kfar_LBB9_321
        cmp eax, 13
        je kfar_LBB9_321
        lea rcx, [r12 + r13]
        sub r15, r12
        cmp eax, 10
        jne kfar_LBB9_316
kfar_LBB9_321:
        neg r13
        mov r12d, dword[rbp - 44]
kfar_LBB9_322:
        mov r15, r13
        cmp r13, r14
        jae kfar_LBB9_307
        mov rdi, r15
        xor esi, esi
        call text_row
        cmp rax, r14
        jae kfar_LBB9_307
        mov r13, rax
        cmp rax, r15
        ja kfar_LBB9_322
        jmp kfar_LBB9_307
kfar_LBB9_325:
        xor edi, edi
        call editor_save
        jmp kfar_LBB9_92
kfar_LBB9_326:
        cmp dword[view+88], 0
        jne kfar_LBB9_92
        test r14b, 4
        push 1
        pop rax
        push 20
        pop rcx
        cmove ecx, eax
        mov eax, dword[view+92]
        cmp r13d, 333
        jne kfar_LBB9_361
        add eax, ecx
        cmp eax, 4095
        ja kfar_LBB9_92
        mov dword[view+92], eax
        jmp kfar_LBB9_92
kfar_LBB9_330:
        and r13d, -2
        xor r9d, r9d
        cmp r13d, 336
        jne kfar_LBB9_93
kfar_LBB9_331:
        sub r12d, 1
        jb kfar_LBB9_92
        cmp dword[view+84], 0
        mov rdi, qword[view+16]
        je kfar_LBB9_334
        lea rax, [rdi + 16]
        jmp kfar_LBB9_335
kfar_LBB9_334:
        xor esi, esi
        call text_row
        mov rdi, qword[view+16]
kfar_LBB9_335:
        cmp rax, qword[view+8]
        jae kfar_LBB9_92
        cmp rax, rdi
        jbe kfar_LBB9_92
        mov qword[view+16], rax
        jmp kfar_LBB9_331
kfar_LBB9_338:
        test rax, rax
        je kfar_LBB9_92
        dec rax
kfar_LBB9_340:
        mov qword[view+16], rax
        jmp kfar_LBB9_92
kfar_LBB9_341:
        mov eax, r14d
        and eax, 4
        cmp ecx, 3
        ja kfar_LBB9_357
        test eax, eax
        je kfar_LBB9_357
        dec r13d
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 72]
        mov dword[r14 + r15 + 4096], r13d
        mov rdi, qword[rbp - 56]
        call pane_track
        cmp dword[r14 + r15 + 4108], edx
        jbe kfar_LBB9_345
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        add rax, rcx
        add rax, 4108
        mov dword[rax], edx
kfar_LBB9_345:
        mov rdi, qword[rbp - 56]
        xor esi, esi
kfar_LBB9_346:
        call move_selection
        jmp kfar_LBB9_92
kfar_LBB9_347:
        mov r13b, 1
        cmp r15d, 45
        jne kfar_LBB9_349
        test eax, eax
        jne kfar_LBB9_351
kfar_LBB9_349:
        cmp r15d, 339
        jne kfar_LBB9_366
        mov eax, r14d
        and eax, 3
        je kfar_LBB9_366
kfar_LBB9_351:
        call edit_selected
        test eax, eax
        je kfar_LBB9_362
        call edit_first
        mov r12d, eax
        call edit_last
        mov r15d, eax
        mov edi, eax
        call gap_at
        mov edi, r12d
        add rdi, qword[ed]
        mov esi, r15d
        sub esi, r12d
        call text_clip_push
        test rax, rax
        js kfar_LBB9_376
        test r13b, r13b
        mov r9d, 0
        je kfar_LBB9_93
        mov edi, r15d
kfar_LBB9_355:
        xor esi, esi
        xor edx, edx
        call edit_replace
        jmp kfar_LBB9_92
kfar_LBB9_356:
        lea rax, [kfar_L_str_257]
        jmp kfar_LBB9_396
kfar_LBB9_357:
        lea ecx, [r13 - 61]
        cmp ecx, 6
        ja kfar_LBB9_363
        test eax, eax
        je kfar_LBB9_363
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        mov esi, dword[rax + rcx + 4112]
        lea eax, [2*r13 - 122]
        mov ecx, esi
        and ecx, -2
        xor esi, 1
        cmp ecx, eax
        cmovne esi, eax
        mov rdi, qword[rbp - 56]
        call sort_pane
        jmp kfar_LBB9_92
kfar_LBB9_360:
        mov dword[arc+32776], eax
        mov byte[arc+36944], 0
        and qword[arc+32808], 0
        and dword[arc+32836], 0
        and dword[arc+32800], 0
        mov dword[dialog], 19
        and qword[arc+32792], 0
        call zip_list
        xor eax, eax
        jmp kfar_LBB9_396
kfar_LBB9_361:
        xor r9d, r9d
        sub eax, ecx
        cmovb eax, r9d
        mov dword[view+92], eax
        jmp kfar_LBB9_93
kfar_LBB9_362:
        lea rax, [kfar_L_str_198]
        jmp kfar_LBB9_396
kfar_LBB9_363:
        cmp r13d, 68
        jne kfar_LBB9_377
        cmp dword[rbp - 48], 0
        jne kfar_LBB9_377
        push 1
        pop r9
        jmp kfar_LBB9_93
kfar_LBB9_366:
        test r14b, 4
        je kfar_LBB9_371
        xor r13d, r13d
        cmp r15d, 46
        je kfar_LBB9_351
        cmp r15d, 47
        je kfar_LBB9_373
        cmp r15d, 338
        je kfar_LBB9_351
        cmp r15d, 82
        je kfar_LBB9_351
kfar_LBB9_371:
        mov eax, r15d
        and eax, -257
        test r14b, 3
        je kfar_LBB9_397
        cmp eax, 82
        jne kfar_LBB9_397
kfar_LBB9_373:
        mov edi, 1048592
        call scratch_blocks
        test rax, rax
        je kfar_LBB9_414
        mov r14, rax
        lea r12, [rax + 16]
        mov esi, 524288
        mov rdi, r12
        call text_clip_read
        lea rcx, [rax - 524289]
        cmp rcx, -524288
        jae kfar_LBB9_415
        lea rax, [kfar_L_str_206]
        jmp kfar_LBB9_456
kfar_LBB9_376:
        lea rax, [kfar_L_str_199]
        jmp kfar_LBB9_396
kfar_LBB9_377:
        cmp r13d, 61
        jne kfar_LBB9_387
        cmp dword[rbp - 48], 0
        jne kfar_LBB9_387
        call current
        test rax, rax
        je kfar_LBB9_92
        mov r15, rax
        test byte[rax + 23], 1
        jne kfar_LBB9_92
        mov eax, dword[active]
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        mov rsi, r15
        call item_path
        test eax, eax
        je kfar_LBB9_448
        mov rdi, qword[r15]
        call view_path
        jmp kfar_LBB9_92
kfar_LBB9_383:
        add al, -48
        cmp al, 5
        ja kfar_LBB9_386
        cmp byte[r14 + 1], 58
        jne kfar_LBB9_386
        cmp byte[r14 + 2], 47
        je kfar_LBB9_294
kfar_LBB9_386:
        lea rax, [kfar_L_str_259]
        jmp kfar_LBB9_396
kfar_LBB9_387:
        cmp r13d, 62
        jne kfar_LBB9_412
        cmp dword[rbp - 48], 0
        jne kfar_LBB9_412
        call current
        test rax, rax
        je kfar_LBB9_92
        mov r15, rax
        test byte[rax + 23], 1
        jne kfar_LBB9_92
        mov eax, dword[active]
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        mov rsi, r15
        call item_path
        test eax, eax
        je kfar_LBB9_395
        call ft_allocate
        test eax, eax
        je kfar_LBB9_469
        mov rsi, qword[transfer]
        mov qword[ed], rsi
        mov eax, 524288
        lea rcx, [rsi + rax]
        mov qword[ed+8], rcx
        cmp qword[r15], rax
        jbe kfar_LBB9_470
kfar_LBB9_394:
        lea rax, [kfar_L_str_265]
        jmp kfar_LBB9_396
kfar_LBB9_395:
        lea rax, [kfar_L_str_195]
kfar_LBB9_396:
        mov qword[status], rax
        jmp kfar_LBB9_92
kfar_LBB9_397:
        lea ecx, [r15 - 327]
        cmp ecx, 10
        ja kfar_LBB9_449
        mov edx, 1879
        bt edx, ecx
        jae kfar_LBB9_449
        cmp dword[ed+92], 0
        jne kfar_LBB9_401
        mov eax, dword[ed+28]
        mov dword[ed+96], eax
kfar_LBB9_401:
        xor eax, eax
        test r14b, 3
        setne al
        mov dword[ed+92], eax
        push 1
        pop rax
        cmp r15d, 328
        je kfar_LBB9_406
        cmp r15d, 337
        je kfar_LBB9_405
        cmp r15d, 336
        je kfar_LBB9_406
        cmp r15d, 329
        jne kfar_LBB9_439
kfar_LBB9_405:
        mov eax, dword[client_height]
        add eax, -48
        push 16
        pop rcx
        cdq
        idiv ecx
kfar_LBB9_406:
        and r15d, -2
        mov r13d, eax
        neg r13d
        cmp r15d, 328
        cmovne r13d, eax
        mov edi, dword[ed+28]
        call line_begin
        mov r12d, eax
        mov eax, dword[ed+40]
        mov dword[rbp - 44], eax
        cmp eax, -1
        jne kfar_LBB9_408
        call edit_column
        mov dword[rbp - 44], eax
        mov dword[ed+40], eax
kfar_LBB9_408:
        mov r15d, dword[ed+16]
        mov r14d, r13d
        sar r14d, 31
        and r14d, r13d
kfar_LBB9_409:
        test r13d, r13d
        jle kfar_LBB9_433
        mov edi, r12d
        call line_end
        cmp eax, r15d
        jae kfar_LBB9_430
        mov edi, r12d
        call next_line
        mov r12d, eax
        dec r13d
        jmp kfar_LBB9_409
kfar_LBB9_412:
        mov eax, r13d
        or eax, 4
        cmp eax, 78
        jne kfar_LBB9_446
        lea rdi, [kfar_L_str_40]
        xor esi, esi
        call begin_edit
        xor r9d, r9d
        xor eax, eax
        cmp r13d, 78
        setne al
        add eax, 15
        mov dword[dialog], eax
        jmp kfar_LBB9_93
kfar_LBB9_414:
        lea rax, [kfar_L_str_205]
        jmp kfar_LBB9_396
kfar_LBB9_415:
        mov r13, r14
        add r13, 524304
        xor r15d, r15d
        xor ecx, ecx
kfar_LBB9_416:
        cmp rcx, rax
        jge kfar_LBB9_438
        movzx edx, byte[r12 + rcx]
        cmp edx, 10
        je kfar_LBB9_425
        cmp edx, 13
        je kfar_LBB9_421
        test edx, edx
        je kfar_LBB9_455
        cmp r15d, 524288
        jne kfar_LBB9_428
        jmp kfar_LBB9_445
kfar_LBB9_421:
        lea rdx, [rcx + 1]
        cmp rdx, rax
        jge kfar_LBB9_425
        cmp byte[r12 + rcx + 1], 10
        je kfar_LBB9_424
        mov rdx, rcx
kfar_LBB9_424:
        mov rcx, rdx
kfar_LBB9_425:
        mov esi, dword[ed+60]
        cmp esi, 1
        mov edx, 524287
        sbb edx, 0
        cmp r15d, edx
        ja kfar_LBB9_445
        mov dl, 10
        cmp esi, 1
        je kfar_LBB9_428
        mov esi, r15d
        inc r15d
        mov byte[r13 + rsi], 13
        cmp dword[ed+60], 2
        je kfar_LBB9_429
kfar_LBB9_428:
        mov esi, r15d
        inc r15d
        mov byte[r13 + rsi], dl
kfar_LBB9_429:
        inc rcx
        jmp kfar_LBB9_416
kfar_LBB9_430:
        mov r14d, r13d
        jmp kfar_LBB9_433
kfar_LBB9_431:
        test r12d, r12d
        je kfar_LBB9_434
        mov edi, r12d
        call prev_line
        mov r12d, eax
        inc r14d
kfar_LBB9_433:
        test r14d, r14d
        js kfar_LBB9_431
kfar_LBB9_434:
        mov edi, r12d
        mov esi, dword[rbp - 44]
        call set_column
        jmp kfar_LBB9_92
kfar_LBB9_435:
        mov rcx, qword[panes]
        mov edx, dword[active]
        imul rdx, rdx, 1314872
        lea rdi, [rcx + rdx]
        mov dword[rcx + rdx + 4116], eax
        mov rsi, r14
        call open_initial_directory
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 1314872
        cmp dword[rax + rcx + 4124], 0
        je kfar_LBB9_92
        lea rcx, [kfar_L_str_262]
kfar_LBB9_437:
        mov qword[status], rcx
        jmp kfar_LBB9_92
kfar_LBB9_438:
        call edit_last
        mov edi, eax
        mov rsi, r13
        mov edx, r15d
        call edit_replace
        jmp kfar_LBB9_457
kfar_LBB9_439:
        or dword[ed+40], -1
        cmp r15d, 327
        je kfar_LBB9_465
        cmp r15d, 333
        je kfar_LBB9_463
        cmp r15d, 331
        jne kfar_LBB9_467
        test r14b, 4
        je kfar_LBB9_481
        push -1
        jmp kfar_LBB9_444
kfar_LBB9_445:
        lea rax, [kfar_L_str_204]
        jmp kfar_LBB9_456
kfar_LBB9_446:
        cmp dword[rbp - 76], 55
        jne kfar_LBB9_451
        push 2
        pop rsi
        mov rdi, qword[rbp - 56]
        call mark_items
        jmp kfar_LBB9_92
kfar_LBB9_448:
        lea rax, [kfar_L_str_263]
        jmp kfar_LBB9_396
kfar_LBB9_449:
        cmp eax, 82
        jne kfar_LBB9_458
        xor byte[ed+48], 1
        jmp kfar_LBB9_92
kfar_LBB9_451:
        cmp r13d, 88
        je kfar_LBB9_92
        cmp r13d, 331
        je kfar_LBB9_485
        cmp r13d, 333
        jne kfar_LBB9_185
        push 16
        jmp kfar_LBB9_486
kfar_LBB9_455:
        lea rax, [kfar_L_str_207]
kfar_LBB9_456:
        mov qword[status], rax
kfar_LBB9_457:
        mov rdi, r14
        call release_pool
        call trim_names
        jmp kfar_LBB9_92
kfar_LBB9_458:
        cmp r15d, 339
        je kfar_LBB9_460
        cmp r15d, 14
        jne kfar_LBB9_491
kfar_LBB9_460:
        call edit_selected
        test eax, eax
        je kfar_LBB9_488
        call edit_last
kfar_LBB9_462:
        mov edi, eax
        jmp kfar_LBB9_355
kfar_LBB9_463:
        test r14b, 4
        je kfar_LBB9_482
        push 1
kfar_LBB9_444:
        pop rdi
        call edit_word
        jmp kfar_LBB9_484
kfar_LBB9_465:
        mov eax, 0
        test r14b, 4
        jne kfar_LBB9_484
        mov edi, dword[ed+28]
        call line_begin
        jmp kfar_LBB9_484
kfar_LBB9_467:
        test r14b, 4
        je kfar_LBB9_483
        mov eax, dword[ed+16]
        jmp kfar_LBB9_484
kfar_LBB9_469:
        lea rax, [kfar_L_str_264]
        jmp kfar_LBB9_396
kfar_LBB9_470:
        lea rdi, [source_path]
        mov edx, 524288
        call load_bounded
        mov r15, rax
        test rax, rax
        js kfar_LBB9_497
        and dword[ed+60], 0
        mov rsi, qword[ed]
        mov rax, r15
        neg rax
        push 1
        pop rcx
        push 1
        pop rdx
        push 2
        pop rdi
        mov r8d, ecx
kfar_LBB9_472:
        lea r9, [rax + rdx]
        cmp r9, 1
        je kfar_LBB9_499
        movzx r9d, byte[rsi + rdx - 1]
        test r9d, r9d
        je kfar_LBB9_502
        xor r10d, r10d
        test r8d, r8d
        je kfar_LBB9_480
        mov r8d, ecx
        cmp r9d, 10
        je kfar_LBB9_479
        mov r10d, ecx
        cmp r9d, 13
        jne kfar_LBB9_480
        mov r8d, edi
        cmp rdx, r15
        jge kfar_LBB9_479
        xor r8d, r8d
        cmp byte[rsi + rdx], 10
        setne r8b
        add r8d, r8d
kfar_LBB9_479:
        mov dword[ed+60], r8d
        xor r10d, r10d
kfar_LBB9_480:
        inc rdx
        mov r8d, r10d
        jmp kfar_LBB9_472
kfar_LBB9_481:
        mov edi, dword[ed+28]
        call preceding
        jmp kfar_LBB9_484
kfar_LBB9_482:
        mov edi, dword[ed+28]
        call following
        jmp kfar_LBB9_484
kfar_LBB9_483:
        mov edi, dword[ed+28]
        call line_end
kfar_LBB9_484:
        mov dword[ed+28], eax
        jmp kfar_LBB9_92
kfar_LBB9_485:
        push -16
kfar_LBB9_486:
        pop rcx
        mov eax, dword[client_height]
        add eax, -96
        cdq
        idiv ecx
        mov rdi, qword[rbp - 56]
        mov esi, eax
        jmp kfar_LBB9_346
kfar_LBB9_488:
        cmp r15d, 339
        jne kfar_LBB9_491
        mov edi, dword[ed+28]
        cmp edi, dword[ed+16]
        jae kfar_LBB9_503
        call following
        jmp kfar_LBB9_462
kfar_LBB9_491:
        cmp r15d, 14
        jne kfar_LBB9_494
        mov r13d, dword[ed+28]
        test r13d, r13d
        je kfar_LBB9_494
        mov edi, r13d
        call preceding
        mov dword[ed+28], eax
        mov edi, r13d
        jmp kfar_LBB9_355
kfar_LBB9_494:
        cmp r15d, 15
        je kfar_LBB9_507
        cmp r15d, 28
        jne kfar_LBB9_503
        push 10
        jmp kfar_LBB9_508
kfar_LBB9_497:
        cmp r15, -10
        je kfar_LBB9_394
        lea rax, [kfar_L_str_266]
        jmp kfar_LBB9_396
kfar_LBB9_499:
        mov eax, dword[prefs+56]
        cmp eax, 2
        ja kfar_LBB9_501
        mov dword[ed+60], eax
kfar_LBB9_501:
        mov rdi, qword[ed+8]
        mov rdx, r15
        call memcpy
        mov rax, qword[media_generation]
        mov qword[ed+72], rax
        mov dword[ed+16], r15d
        mov dword[ed+20], r15d
        mov dword[ed+24], r15d
        and dword[ed+64], 0
        xorps xmm0, xmm0
        movups dqword[ed+44], xmm0
        movaps xmm0, dqword[kfar_LCPI9_0]
        movups dqword[ed+28], xmm0
        and qword[ed+88], 0
        and qword[status], 0
        mov dword[dialog], 18
        jmp kfar_LBB9_92
kfar_LBB9_502:
        lea rax, [kfar_L_str_267]
        jmp kfar_LBB9_396
kfar_LBB9_503:
        lea eax, [r12 - 57344]
        cmp eax, -2049
        ja kfar_LBB9_92
        lea eax, [r12 - 32]
        cmp eax, 1114079
        ja kfar_LBB9_92
        and r14d, 12
        jne kfar_LBB9_92
        mov edi, r12d
        jmp kfar_LBB9_509
kfar_LBB9_507:
        push 9
kfar_LBB9_508:
        pop rdi
kfar_LBB9_509:
        call edit_put
        jmp kfar_LBB9_92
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
        sub ecx, dword[r14 + 4108]
        je kfar_LBB10_2
        add dword[r14 + 4104], ecx
        mov dword[r14 + 4108], ebx
        and qword[last_click], 0
        push 1
        pop rax
kfar_LBB10_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
kfar_LCPI11_0:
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
        imul rcx, rcx, 1314872
        lea rdx, [rax + rcx]
        mov qword[rbp - 56], rdx
        add rax, rcx
        add rax, 4100
        mov qword[rbp - 48], rax
        xor r12d, r12d
        lea r15, [source_path]
        lea r13, [info]
kfar_LBB11_1:
        cmp r12d, 16
        je kfar_LBB11_41
        mov ebx, dword[info+12]
        test ebx, ebx
        je kfar_LBB11_9
        dec ebx
        shl rbx, 4
        mov eax, dword[rbx + r13 + 24]
        mov byte[rax + r15], 0
        movsxd rdx, dword[rbx + r13 + 36]
        test rdx, rdx
        je kfar_LBB11_13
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
        je kfar_LBB11_15
        test rax, rax
        jne kfar_LBB11_7
        cmp dword[rbx + r13 + 32], 0
        je kfar_LBB11_8
kfar_LBB11_7:
        mov dword[totals+24], 1
kfar_LBB11_8:
        mov rdi, r14
        call close_info_frame
        jmp kfar_LBB11_18
kfar_LBB11_9:
        mov eax, dword[info+8]
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx]
        je kfar_LBB11_43
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul rbx, rax, 40
        mov rcx, qword[rbp - 56]
        mov cl, byte[rbx + rcx + 4175]
        test cl, 2
        jne kfar_LBB11_39
        cmp dword[info+4], 0
        je kfar_LBB11_19
        test cl, 4
        jne kfar_LBB11_20
        jmp kfar_LBB11_39
kfar_LBB11_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB11_17
        lea rcx, [rbx + r13]
        add rcx, 36
        inc eax
        mov dword[rcx], eax
        mov eax, dword[rcx - 8]
        mov dword[rcx - 4], eax
        jmp kfar_LBB11_39
kfar_LBB11_15:
        mov eax, dword[rbx + r13 + 32]
        test eax, eax
        je kfar_LBB11_25
        lea rcx, [rbx + r13]
        add rcx, 32
        dec eax
        mov dword[rcx], eax
        jmp kfar_LBB11_39
kfar_LBB11_17:
        mov dword[totals+24], 1
kfar_LBB11_18:
        dec dword[info+12]
kfar_LBB11_39:
        inc r12d
        jmp kfar_LBB11_1
kfar_LBB11_19:
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 4]
        jne kfar_LBB11_39
kfar_LBB11_20:
        mov rdi, qword[rbp - 56]
        lea r14, [rbx + rdi]
        add r14, 4152
        mov rsi, r14
        call item_path
        test eax, eax
        je kfar_LBB11_38
        cmp dword[info+4], 0
        jne kfar_LBB11_23
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov rax, qword[rbp - 48]
        mov eax, dword[rax]
        mov dword[info+8], eax
kfar_LBB11_23:
        mov rax, qword[rbp - 56]
        add rax, rbx
        add rax, 4175
        test byte[rax], 1
        jne kfar_LBB11_28
        movaps xmm0, dqword[kfar_LCPI11_0]
        movlps xmm0, qword[r14]
        jmp kfar_LBB11_27
kfar_LBB11_25:
        inc dword[rbx + r13 + 28]
        test byte[read_buffer], 16
        jne kfar_LBB11_32
        movaps xmm0, dqword[kfar_LCPI11_0]
        movlps xmm0, qword[read_buffer+8]
kfar_LBB11_27:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfar_LBB11_39
kfar_LBB11_28:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfar_LBB11_29:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfar_LBB11_29
kfar_LBB11_31:
        call push_info
        jmp kfar_LBB11_39
kfar_LBB11_32:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ebx, [rax + 1]
        cmp ebx, 4095
        ja kfar_LBB11_38
        cmp dword[info+12], 2048
        je kfar_LBB11_38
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
        je kfar_LBB11_36
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfar_LBB11_40
kfar_LBB11_36:
        lea rdi, [rbp - 85]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        lea rdx, [rbp - 85]
        call copy_text
        test eax, eax
        je kfar_LBB11_38
        mov ecx, eax
        cmp byte[rbp + rcx - 85], 0
        je kfar_LBB11_40
kfar_LBB11_38:
        mov dword[totals+24], 1
        jmp kfar_LBB11_39
kfar_LBB11_40:
        mov rcx, qword[rbp - 64]
        mov byte[rcx + r15], 47
        add eax, ebx
        mov edi, eax
        jmp kfar_LBB11_31
kfar_LBB11_41:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfar_LBB11_45
        mov qword[info+16], rcx
        jmp kfar_LBB11_44
kfar_LBB11_43:
        and dword[info], 0
kfar_LBB11_44:
        push 1
        pop rax
kfar_LBB11_45:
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
kfar_LBB12_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfar_LBB12_2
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
        jne kfar_LBB12_3
        inc rax
        jmp kfar_LBB12_1
kfar_LBB12_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        xor edx, edx
kfar_LBB12_3:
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
        ja kfar_LBB13_2
        lea rdx, [kfar_L_str_15]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp kfar_LBB13_5
kfar_LBB13_2:
        cmp ebx, 15
        ja kfar_LBB13_4
        lea rdx, [kfar_L_str_16]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -6
        mov byte[r14 + 4], bl
        push 6
        jmp kfar_LBB13_5
kfar_LBB13_4:
        lea r15d, [rbx + 1008]
        lea rdx, [kfar_L_str_17]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        shr r15d, 2
        add byte[r14 + 3], r15b
        and bl, 3
        add byte[r14 + 5], bl
        push 7
kfar_LBB13_5:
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
        add rdi, 4136
        mov qword[rbp - 56], rdi
        call release_pool
        and qword[rbx + 4124], 0
        and dword[rbx + 4108], 0
        and qword[rbx + 4100], 0
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        js kfar_LBB14_35
        mov eax, dword[rbx + 4120]
        cmp byte[rbx + rax], 0
        je kfar_LBB14_3
        mov eax, dword[rbx + 4100]
        lea ecx, [rax + 1]
        mov dword[rbx + 4100], ecx
        imul rax, rax, 40
        mov cl, byte[rbx + rax + 4175]
        and cl, -8
        or cl, 3
        mov byte[rbx + rax + 4175], cl
        mov byte[rbx + rax + 4177], 1
        lea rcx, [kfar_L_str_18]
        mov qword[rbx + rax + 4184], rcx
kfar_LBB14_3:
        lea r13, [read_buffer]
        push 13
        pop r14
        push 105
        pop r15
kfar_LBB14_4:
        mov r8d, 16384
        mov rdi, r14
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov rcx, r13
        call native_call
        test rax, rax
        jle kfar_LBB14_36
        shr eax, 10
        xor r12d, r12d
        mov qword[rbp - 72], rax
kfar_LBB14_6:
        cmp eax, r12d
        jbe kfar_LBB14_33
        cmp dword[rbx + 4100], 32768
        je kfar_LBB14_8
        mov r12d, r12d
        mov qword[rbp - 64], r12
        shl r12, 10
        cmp byte[r12 + r13 + 32], 0
        je kfar_LBB14_11
        lea r15, [r12 + r13]
        add r15, 32
        jmp kfar_LBB14_12
kfar_LBB14_11:
        lea rsi, [r12 + r13]
        add rsi, 16
        lea r15, [rbp - 85]
        mov rdi, r15
        call alias_name
kfar_LBB14_12:
        mov rdi, r15
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfar_LBB14_8
        mov r13d, eax
        inc r13d
        cmp r13d, dword[rbx + 4144]
        jbe kfar_LBB14_14
        mov r14d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
kfar_LBB14_16:
        cmp r14, rax
        je kfar_LBB14_21
        cmp qword[rcx], 0
        je kfar_LBB14_19
        inc rax
        add rcx, 8
        jmp kfar_LBB14_16
kfar_LBB14_14:
        mov rax, qword[rbp - 56]
        mov r14, qword[rax]
        jmp kfar_LBB14_25
kfar_LBB14_19:
        cmp r14d, eax
        jne kfar_LBB14_20
kfar_LBB14_21:
        cmp r14d, 1024
        je kfar_LBB14_8
        lea edi, [r14 + 1]
        call resize_names
        test eax, eax
        je kfar_LBB14_8
        mov rax, r14
        jmp kfar_LBB14_24
kfar_LBB14_20:
        mov r14d, eax
kfar_LBB14_24:
        mov rcx, qword[rbp - 56]
        lea rdx, [name_owner]
        mov qword[rdx + 8*rax], rcx
        shl r14d, 16
        add r14, qword[name_base]
        mov qword[rbx + 4136], r14
        mov dword[rbx + 4144], 65536
kfar_LBB14_25:
        lea rax, [read_buffer]
        add rax, r12
        mov ecx, r13d
        xor edx, edx
kfar_LBB14_26:
        cmp rcx, rdx
        je kfar_LBB14_28
        mov sil, byte[r15 + rdx]
        mov byte[r14 + rdx], sil
        inc rdx
        jmp kfar_LBB14_26
kfar_LBB14_28:
        add qword[rbx + 4136], rcx
        sub dword[rbx + 4144], r13d
        test r14, r14
        je kfar_LBB14_8
        mov ecx, dword[rbx + 4100]
        lea edx, [rcx + 1]
        mov dword[rbx + 4100], edx
        imul r15, rcx, 40
        mov qword[rbx + r15 + 4184], r14
        lea r13, [read_buffer]
        mov rcx, qword[r12 + r13 + 8]
        mov qword[rbx + r15 + 4152], rcx
        mov al, byte[rax]
        mov byte[rbx + r15 + 4176], al
        mov ecx, dword[r12 + r13 + 28]
        mov dword[rbx + r15 + 4160], ecx
        mov dword[rbx + r15 + 4164], edx
        mov ecx, dword[r12 + r13 + 1016]
        mov dword[rbx + r15 + 4168], ecx
        movzx ecx, word[r12 + r13 + 1020]
        mov word[rbx + r15 + 4172], cx
        mov cl, byte[r12 + r13 + 1022]
        mov byte[rbx + r15 + 4174], cl
        shr al, 4
        and al, 1
        mov cl, byte[rbx + r15 + 4175]
        and cl, -8
        or cl, al
        mov byte[rbx + r15 + 4175], cl
        test al, al
        jne kfar_LBB14_30
        mov rdi, r14
        call extension
        mov al, 2
        jmp kfar_LBB14_32
kfar_LBB14_30:
        xor eax, eax
kfar_LBB14_32:
        push 13
        pop r14
        mov r12, qword[rbp - 64]
        mov byte[rbx + r15 + 4177], al
        inc r12d
        push 105
        pop r15
        mov rax, qword[rbp - 72]
        jmp kfar_LBB14_6
kfar_LBB14_33:
        cmp dword[rbx + 4128], 0
        je kfar_LBB14_4
        jmp kfar_LBB14_34
kfar_LBB14_8:
        mov dword[rbx + 4128], 1
kfar_LBB14_34:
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
kfar_LBB14_35:
        mov dword[rbx + 4124], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfar_LBB14_36:
        setne al
        movzx eax, al
        mov dword[rbx + 4124], eax
        jmp kfar_LBB14_34
copy_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfar_LBB15_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae kfar_LBB15_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je kfar_LBB15_4
        mov byte[rdi + rax], cl
        inc rax
        jmp kfar_LBB15_1
kfar_LBB15_4:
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
kfar_LBB16_1:
        cmp rax, rcx
        je kfar_LBB16_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je kfar_LBB16_1
        mov edi, eax
        sub edi, ecx
        inc edi
kfar_LBB16_4:
        cmp edi, eax
        jae kfar_LBB16_5
        pop rbp
        jmp resize_names
kfar_LBB16_5:
        pop rbp
        ret
arrange:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov r14d, dword[rdi + 4100]
        shr r14d, 1
kfar_LBB17_1:
        dec r14d
        cmp r14d, -1
        je kfar_LBB17_2
        mov edx, dword[rbx + 4100]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfar_LBB17_1
kfar_LBB17_2:
        mov r14d, dword[rbx + 4100]
        lea r15, [rbx + 4152]
kfar_LBB17_3:
        cmp r14, 1
        jbe kfar_LBB17_6
        dec r14
        mov eax, r14d
        imul rax, rax, 40
        mov rcx, qword[r15 + 32]
        mov qword[rbp - 32], rcx
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movaps dqword[rbp - 48], xmm1
        movaps dqword[rbp - 64], xmm0
        mov rcx, qword[rbx + rax + 4184]
        mov qword[r15 + 32], rcx
        movups xmm0, dqword[rbx + rax + 4152]
        movups xmm1, dqword[rbx + rax + 4168]
        movups dqword[r15 + 16], xmm1
        movups dqword[r15], xmm0
        mov rcx, qword[rbp - 32]
        mov qword[rbx + rax + 4184], rcx
        movaps xmm0, dqword[rbp - 64]
        movaps xmm1, dqword[rbp - 48]
        movups dqword[rbx + rax + 4168], xmm1
        movups dqword[rbx + rax + 4152], xmm0
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call sift_down
        jmp kfar_LBB17_3
kfar_LBB17_6:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
release_pool:
        push rbp
        mov rbp, rsp
        mov eax, dword[name_blocks]
        shl rax, 3
        xor ecx, ecx
        lea rdx, [name_owner]
kfar_LBB18_1:
        cmp rax, rcx
        je kfar_LBB18_5
        cmp qword[rcx + rdx], rdi
        jne kfar_LBB18_4
        and qword[rcx + rdx], 0
kfar_LBB18_4:
        add rcx, 8
        jmp kfar_LBB18_1
kfar_LBB18_5:
        and dword[rdi + 8], 0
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
        add rdx, 2629744
        xor r14d, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kfar_LBB19_2
        add r15, 2629744
        lea rcx, [rax + 2629744]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
kfar_LBB19_2:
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
kfar_LBB20_1:
        cmp rcx, 8
        je kfar_LBB20_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfar_LBB20_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfar_LBB20_1
kfar_LBB20_3:
        mov eax, ecx
kfar_LBB20_4:
        cmp byte[rsi + 8], 32
        je kfar_LBB20_10
        mov ecx, eax
        lea r8, [rdi + rcx]
        inc r8
        mov byte[r8 - 1], 46
        add eax, 4
        xor edx, edx
kfar_LBB20_6:
        cmp rdx, 3
        je kfar_LBB20_10
        mov r9b, byte[rsi + rdx + 8]
        cmp r9b, 32
        je kfar_LBB20_9
        mov byte[r8 + rdx], r9b
        inc rdx
        jmp kfar_LBB20_6
kfar_LBB20_9:
        lea eax, [rcx + rdx]
        inc eax
kfar_LBB20_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
kfar_LBB21_1:
        cmp rcx, rax
        je kfar_LBB21_4
        cmp byte[rdi + rax], 0
        je kfar_LBB21_5
        inc rax
        jmp kfar_LBB21_1
kfar_LBB21_4:
        mov eax, ecx
kfar_LBB21_5:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfar_LBB22_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfar_LBB22_4
        test edx, edx
        jne kfar_LBB22_5
        jmp kfar_LBB22_3
kfar_LBB22_4:
        lea rcx, [rax + 1]
kfar_LBB22_5:
        inc rax
        jmp kfar_LBB22_1
kfar_LBB22_3:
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
        sub rsp, 56
        mov r15d, esi
        mov qword[rbp - 56], rdi
        lea r14, [rdi + 4152]
        mov dword[rbp - 44], edx
kfar_LBB23_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae kfar_LBB23_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4112]
        cmp r13d, edx
        jae kfar_LBB23_5
        mov eax, ebx
        imul rdi, rax, 40
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 40
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je kfar_LBB23_5
        mov ebx, r13d
kfar_LBB23_5:
        mov eax, r15d
        imul r13, rax, 40
        add r13, r14
        mov eax, ebx
        imul r15, rax, 40
        add r15, r14
        mov rdi, r13
        mov rsi, r15
        mov edx, r12d
        call precedes
        test eax, eax
        mov edx, dword[rbp - 44]
        je kfar_LBB23_7
        mov rax, qword[r13 + 32]
        mov qword[rbp - 64], rax
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movaps dqword[rbp - 80], xmm1
        movaps dqword[rbp - 96], xmm0
        mov rax, qword[r15 + 32]
        mov qword[r13 + 32], rax
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups dqword[r13 + 16], xmm1
        movups dqword[r13], xmm0
        mov rax, qword[rbp - 64]
        mov qword[r15 + 32], rax
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 80]
        movups dqword[r15 + 16], xmm1
        movups dqword[r15], xmm0
        mov r15d, ebx
        jmp kfar_LBB23_1
kfar_LBB23_7:
        add rsp, 56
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
        movzx esi, byte[rdi + 23]
        mov eax, esi
        shr eax, 1
        and eax, 1
        movzx r8d, byte[rbx + 23]
        bt r8d, 1
        mov ecx, eax
        sbb cl, 0
        jne kfar_LBB24_26
        mov ecx, edx
        and ecx, -2
        cmp ecx, 8
        jne kfar_LBB24_3
        test dl, 1
        mov r15, rdi
        cmove r15, rbx
        cmove rbx, rdi
kfar_LBB24_10:
        mov ecx, dword[rbx + 12]
        xor eax, eax
        cmp ecx, dword[r15 + 12]
        setb al
        jmp kfar_LBB24_26
kfar_LBB24_3:
        and esi, 1
        and r8b, 1
        mov eax, esi
        cmp sil, r8b
        jne kfar_LBB24_26
        test dl, 1
        mov r15, rdi
        cmove r15, rbx
        cmove rbx, rdi
        cmp ecx, 2
        je kfar_LBB24_22
        cmp ecx, 4
        je kfar_LBB24_11
        cmp ecx, 6
        je kfar_LBB24_21
        cmp ecx, 12
        je kfar_LBB24_19
        cmp ecx, 10
        je kfar_LBB24_17
        cmp ecx, 8
        je kfar_LBB24_10
        jmp kfar_LBB24_24
kfar_LBB24_11:
        mov eax, dword[r15 + 8]
        cmp dword[rbx + 8], eax
        jne kfar_LBB24_12
        add edx, -2
        shr edx, 1
        je kfar_LBB24_22
        cmp edx, 2
        je kfar_LBB24_21
        cmp edx, 5
        je kfar_LBB24_19
        cmp edx, 4
        jne kfar_LBB24_24
kfar_LBB24_17:
        mov eax, dword[r15 + 16]
        cmp dword[rbx + 16], eax
        jne kfar_LBB24_12
        mov al, byte[r15 + 22]
        cmp byte[rbx + 22], al
        je kfar_LBB24_20
        jmp kfar_LBB24_12
kfar_LBB24_19:
        movzx eax, word[r15 + 20]
        cmp word[rbx + 20], ax
        jne kfar_LBB24_12
kfar_LBB24_20:
        cmp ecx, 6
        jne kfar_LBB24_24
kfar_LBB24_21:
        mov rax, qword[r15]
        cmp qword[rbx], rax
        je kfar_LBB24_24
kfar_LBB24_12:
        seta al
        movzx eax, al
        jmp kfar_LBB24_26
kfar_LBB24_22:
        test byte[rbx + 23], 1
        jne kfar_LBB24_24
        mov rdi, qword[rbx + 32]
        call extension
        mov r14, rax
        mov rdi, qword[r15 + 32]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        jne kfar_LBB24_25
kfar_LBB24_24:
        mov rdi, qword[rbx + 32]
        mov rsi, qword[r15 + 32]
        call compare_text
kfar_LBB24_25:
        shr eax, 31
kfar_LBB24_26:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
quick_paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp byte[quick_active], 1
        jne kfar_LBB25_5
        mov ebx, dword[client_width]
        shr ebx, 1
        imul ebx, dword[active]
        lea edi, [rbx + 84]
        mov r15d, dword[client_height]
        lea r14d, [r15 - 68]
        push 48
        pop rcx
        mov esi, r14d
        mov edx, 160
        mov r8d, 32896
        call kfm_box
        lea edi, [rbx + 140]
        lea rcx, [kfar_L_str_34]
        mov esi, r14d
        mov edx, 16776960
        call kfm_text
        add ebx, 92
        mov qword[rbp - 56], r15
        lea esi, [r15 - 52]
        push 16
        pop rcx
        xor r15d, r15d
        mov qword[rbp - 64], rbx
        mov edi, ebx
        mov dword[rbp - 44], esi
        mov edx, 144
        xor r8d, r8d
        call kfm_box
        mov r13d, dword[caret]
        lea r12, [prompt]
        add r13, r12
kfar_LBB25_2:
        mov r14, r13
        mov ebx, r15d
        cmp r13, r12
        jbe kfar_LBB25_4
        mov rdi, r12
        mov rsi, r14
        call previous
        mov r13, rax
        mov rdi, rax
        call name_cells
        mov r15d, eax
        add r15d, ebx
        cmp r15d, 18
        jb kfar_LBB25_2
kfar_LBB25_4:
        mov r15, qword[rbp - 64]
        mov edi, r15d
        mov esi, dword[rbp - 44]
        mov edx, 65535
        mov rcx, r14
        call kfm_text
        lea edi, [r15 + 8*rbx]
        mov rsi, qword[rbp - 56]
        add esi, -38
        push 8
        pop rdx
        push 2
        pop rcx
        mov r8d, 16777215
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp kfm_box
kfar_LBB25_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_grip:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        mov ecx, dword[client_width]
        add eax, -2
        imul eax, ecx
        add eax, -3
        lea ecx, [rcx + 2*rcx]
        xor edx, edx
        mov rsi, 33924950251325647
kfar_LBB26_1:
        cmp edx, 3
        je kfar_LBB26_6
        mov edi, edx
        xor edi, 3
        mov r8, qword[frame]
        mov r9d, eax
kfar_LBB26_3:
        sub rdi, 1
        jb kfar_LBB26_4
        movsxd r9, r9d
        mov qword[r8 + 4*r9 - 4], rsi
        add r9d, -3
        jmp kfar_LBB26_3
kfar_LBB26_4:
        inc edx
        sub eax, ecx
        jmp kfar_LBB26_1
kfar_LBB26_6:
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
kfar_LBB27_1:
        cmp r9d, ecx
        je kfar_LBB27_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfar_LBB27_3:
        sub r11, 1
        jb kfar_LBB27_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp kfar_LBB27_3
kfar_LBB27_4:
        inc r9d
        add esi, eax
        jmp kfar_LBB27_1
kfar_LBB27_6:
        pop rbp
        ret
panel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov ecx, edi
        mov r15, qword[panes]
        mov eax, edi
        imul r13, rax, 1314872
        lea rdi, [r15 + r13]
        mov r14d, dword[client_width]
        shr r14d, 1
        mov r12d, r14d
        mov dword[rbp - 104], ecx
        imul r12d, ecx
        lea eax, [r12 + 4]
        mov dword[rbp - 100], eax
        lea ebx, [r14 - 8]
        lea eax, [r12 + r14]
        add eax, -4
        mov dword[rbp - 92], eax
        lea eax, [r14 - 38]
        mov dword[rbp - 52], eax
        mov qword[rbp - 48], rdi
        call panel_name_cols
        mov qword[rbp - 176], r15
        mov qword[rbp - 168], r13
        lea rcx, [r15 + r13]
        add rcx, 4096
        mov qword[rbp - 88], rcx
        mov esi, dword[rcx]
        xor ecx, ecx
        cmp esi, 2
        sete cl
        inc ecx
        cmp esi, 1
        push 3
        pop r15
        cmovne r15d, ecx
        mov ecx, eax
        lea eax, [r14 - 26]
        cdq
        idiv r15d
        mov qword[rbp - 128], rax
        lea eax, [r12 + 12]
        mov qword[rbp - 120], rax
        xor eax, eax
        mov dword[rbp - 96], esi
        cmp esi, 3
        setne al
        mov qword[rbp - 112], rcx
        lea eax, [rcx + 2*rax]
        lea eax, [8*rax + 56]
        mov qword[rbp - 80], rax
        push 8
        pop rsi
        push 1
        pop rcx
        mov r13d, dword[rbp - 100]
        mov edi, r13d
        mov edx, ebx
        mov r8d, 65535
        call kfm_box
        mov ecx, dword[client_height]
        add ecx, -52
        mov edi, r13d
        push 8
        pop rsi
        push 1
        pop rdx
        mov r8d, 65535
        call kfm_box
        mov qword[rbp - 192], r14
        lea edi, [r12 + r14]
        add edi, -5
        mov ecx, dword[client_height]
        add ecx, -52
        push 8
        pop rsi
        push 1
        pop r14
        mov edx, r14d
        mov r8d, 65535
        call kfm_box
        mov esi, dword[client_height]
        add esi, -44
        mov edi, r13d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 65535
        call kfm_box
        lea rcx, [rbp - 154]
        mov word[rcx], 110
        mov r14, qword[rbp - 88]
        mov eax, dword[r14 + 16]
        lea rdx, [kfar_L_str_66]
        mov al, byte[rax + rdx]
        mov byte[rcx], al
        push 18
        pop rbx
        mov rdi, qword[rbp - 120]
        mov esi, ebx
        mov edx, 16776960
        call kfm_text
        lea edi, [r12 + 36]
        lea rcx, [kfar_L_str_20]
        mov esi, ebx
        mov edx, 16776960
        call kfm_text
        mov rax, r14
        mov eax, dword[r14 + 16]
        mov dword[rbp - 56], eax
        mov qword[rbp - 184], r12
        mov rax, qword[rbp - 128]
        lea r13d, [r12 + rax]
        add r13d, 12
        push 1
        pop r12
        mov r14d, r12d
kfar_LBB28_1:
        cmp r12d, r15d
        jae kfar_LBB28_2
        lea edi, [r13 - 5]
        mov eax, dword[client_height]
        add eax, -96
        cdq
        push 16
        pop rcx
        idiv ecx
        shl eax, 4
        lea ecx, [rax + 18]
        mov esi, ebx
        mov edx, r14d
        mov r8d, 65535
        call kfm_box
        mov edi, r13d
        mov esi, ebx
        mov edx, 16776960
        lea rcx, [kfar_L_str_20]
        call kfm_text
        inc r12d
        add r13d, dword[rbp - 128]
        jmp kfar_LBB28_1
kfar_LBB28_2:
        mov eax, dword[rbp - 52]
        cdq
        push 8
        pop rcx
        idiv ecx
        mov ebx, eax
        cmp r15d, 1
        mov r13, qword[rbp - 120]
        jne kfar_LBB28_4
        mov rax, qword[rbp - 112]
        lea edi, [r13 + 8*rax]
        lea rcx, [kfar_L_str_21]
        push 18
        pop rsi
        mov edx, 16776960
        call kfm_text
kfar_LBB28_4:
        mov rax, qword[rbp - 80]
        add eax, r13d
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 88]
        mov eax, dword[rax]
        cmp eax, 3
        mov r14d, dword[rbp - 56]
        jne kfar_LBB28_6
        mov rax, qword[rbp - 80]
        lea edi, [rax + 72]
        lea rcx, [kfar_L_str_67]
        push 18
        pop rsi
        mov edx, 16776960
        call kfm_text
        mov rax, qword[rbp - 88]
        mov eax, dword[rax]
kfar_LBB28_6:
        and r14d, -2
        cmp eax, 3
        je kfar_LBB28_8
        test eax, eax
        jne kfar_LBB28_9
kfar_LBB28_8:
        cmp r14d, 12
        lea rax, [kfar_L_str_69]
        lea rdx, [kfar_L_str_70]
        cmove rdx, rax
        cmp r14d, 10
        lea rcx, [kfar_L_str_68]
        cmovne rcx, rdx
        push 18
        pop rsi
        mov rdi, qword[rbp - 80]
        mov edx, 16776960
        call kfm_text
kfar_LBB28_9:
        mov dword[rbp - 56], r14d
        add dword[rbp - 92], -14
        add ebx, -3
        lea r12, [panel.line]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        call clipped
        mov r14, qword[rbp - 184]
        lea edi, [r14 + 26]
        xor r8d, r8d
        mov r15d, dword[rbp - 104]
        cmp dword[active], r15d
        mov rax, qword[rbp - 192]
        lea edx, [rax - 52]
        sete r8b
        shl r8d, 15
        or r8d, 128
        push 1
        pop rbx
        mov dword[rbp - 144], edi
        mov esi, ebx
        push 16
        pop rcx
        call kfm_box
        lea edi, [r14 + 30]
        xor eax, eax
        cmp dword[active], r15d
        mov edx, 65535
        cmove edx, eax
        mov esi, ebx
        mov rcx, r12
        call kfm_text
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 168]
        add rax, rcx
        add rax, 4108
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 128]
        dec eax
        mov dword[rbp - 152], eax
        dec dword[rbp - 96]
        mov rcx, qword[rbp - 112]
        mov eax, ecx
        dec ecx
        mov qword[rbp - 112], rcx
        lea eax, [r13 + 8*rax]
        mov dword[rbp - 148], eax
        mov rax, qword[rbp - 80]
        add eax, 72
        mov dword[rbp - 140], eax
        xor ebx, ebx
kfar_LBB28_10:
        mov rdi, qword[rbp - 48]
        call panel_capacity
        cmp ebx, eax
        jae kfar_LBB28_12
        mov rax, qword[rbp - 136]
        mov esi, dword[rax]
        add esi, ebx
        cmp esi, dword[rax - 8]
        jae kfar_LBB28_12
        mov eax, dword[client_height]
        add eax, -96
        cdq
        push 16
        pop rcx
        idiv ecx
        mov ecx, eax
        mov eax, ebx
        xor edx, edx
        div ecx
        mov r14d, eax
        mov r12d, edx
        xor eax, eax
        mov ecx, dword[rbp - 104]
        cmp dword[active], ecx
        jne kfar_LBB28_18
        mov rax, qword[rbp - 136]
        cmp esi, dword[rax - 4]
        sete al
kfar_LBB28_18:
        mov ecx, esi
        imul r15, rcx, 40
        imul r14d, dword[rbp - 128]
        add r14d, dword[rbp - 100]
        shl r12d, 4
        add r12d, 40
        mov rcx, qword[rbp - 48]
        mov cl, byte[r15 + rcx + 4175]
        test al, al
        mov dword[rbp - 120], ebx
        je kfar_LBB28_19
        test cl, 4
        mov r13d, 16776960
        mov eax, 0
        cmove r13d, eax
        lea edi, [r14 + 4]
        mov esi, r12d
        mov edx, dword[rbp - 152]
        push 16
        pop rcx
        mov r8d, 32896
        call kfm_box
        jmp kfar_LBB28_21
kfar_LBB28_19:
        test cl, 1
        mov r13d, 16777215
        mov eax, 65535
        cmove r13d, eax
        test cl, 4
        mov eax, 16776960
        cmovne r13d, eax
kfar_LBB28_21:
        mov rax, qword[rbp - 48]
        mov rsi, qword[r15 + rax + 4184]
        lea rbx, [panel.line]
        mov rdi, rbx
        mov rdx, qword[rbp - 112]
        call clipped
        add r14d, 8
        mov edi, r14d
        mov dword[rbp - 68], r12d
        mov esi, r12d
        mov dword[rbp - 52], r13d
        mov edx, r13d
        mov rcx, rbx
        call kfm_text
        cmp dword[rbp - 96], 2
        mov ebx, dword[rbp - 120]
        jb kfar_LBB28_37
        mov rax, qword[rbp - 48]
        lea r14, [r15 + rax]
        add r14, 4175
        mov cl, byte[r14]
        mov eax, ecx
        and al, 2
        jne kfar_LBB28_37
        mov al, 1
        test cl, 1
        jne kfar_LBB28_25
        mov rax, qword[rbp - 48]
        add rax, r15
        add rax, 4152
        mov rsi, qword[rax]
        lea rdi, [panel.num]
        call compact_size
        mov al, byte[r14]
        and al, 1
kfar_LBB28_25:
        test al, al
        lea rcx, [kfar_L_str_23]
        lea rax, [panel.num]
        cmove rcx, rax
        mov edi, dword[rbp - 148]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 52]
        call kfm_text
        mov rax, qword[rbp - 88]
        cmp dword[rax], 4
        je kfar_LBB28_37
        mov eax, dword[rbp - 56]
        cmp eax, 12
        je kfar_LBB28_29
        cmp eax, 10
        jne kfar_LBB28_30
        mov rax, qword[rbp - 48]
        mov r14d, dword[r15 + rax + 4168]
        jmp kfar_LBB28_31
kfar_LBB28_29:
        mov rax, qword[rbp - 48]
        mov r14d, dword[r15 + rax + 4172]
        shl r14d, 16
        jmp kfar_LBB28_31
kfar_LBB28_30:
        mov rax, qword[rbp - 48]
        mov r14d, dword[r15 + rax + 4160]
kfar_LBB28_31:
        cmp r14d, 65536
        jb kfar_LBB28_37
        mov eax, r14d
        shr eax, 16
        and al, 31
        movzx eax, al
        mov cl, 10
        div cl
        mov esi, r14d
        shr esi, 25
        add esi, 1980
        mov ecx, r14d
        shr ecx, 21
        and ecx, 15
        movzx edx, ah
        or al, 48
        mov byte[panel.num], al
        or dl, 48
        mov byte[panel.num+1], dl
        mov dil, 46
        mov byte[panel.num+2], dil
        lea eax, [rcx - 10]
        cmp ecx, 10
        setae dl
        movzx eax, al
        cmovb eax, ecx
        or dl, 48
        mov byte[panel.num+3], dl
        or al, 48
        mov byte[panel.num+4], al
        mov byte[panel.num+5], dil
        lea rdi, [panel.num+6]
        call decimal
        mov rax, qword[rbp - 88]
        cmp dword[rax], 3
        jne kfar_LBB28_34
        movzx eax, word[panel.num+8]
        mov word[panel.num+6], ax
        mov byte[panel.num+8], 0
kfar_LBB28_34:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 52]
        lea rcx, [panel.num]
        call kfm_text
        mov rax, qword[rbp - 88]
        cmp dword[rax], 3
        jne kfar_LBB28_37
        cmp dword[rbp - 56], 12
        je kfar_LBB28_37
        mov eax, r14d
        shr eax, 11
        and al, 31
        movzx eax, al
        mov dl, 10
        div dl
        shr r14d, 5
        movzx ecx, ah
        or al, 48
        mov byte[rbp - 62], al
        or cl, 48
        mov byte[rbp - 61], cl
        mov byte[rbp - 60], 58
        and r14b, 63
        movzx eax, r14b
        div dl
        movzx ecx, ah
        or al, 48
        mov byte[rbp - 59], al
        or cl, 48
        mov byte[rbp - 58], cl
        mov byte[rbp - 57], 0
        mov edi, dword[rbp - 140]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 52]
        lea rcx, [rbp - 62]
        call kfm_text
kfar_LBB28_37:
        inc ebx
        jmp kfar_LBB28_10
kfar_LBB28_12:
        mov rdi, qword[rbp - 48]
        call pane_track
        mov r14, rdx
        test r14d, r14d
        je kfar_LBB28_14
        mov rbx, rax
        mov eax, dword[client_height]
        add eax, -96
        cdq
        push 16
        pop rcx
        idiv ecx
        shl eax, 4
        push 40
        pop rsi
        push 12
        pop r12
        mov r15d, dword[rbp - 92]
        mov edi, r15d
        mov edx, r12d
        mov ecx, eax
        mov r8d, 32896
        call kfm_box
        shr r14, 32
        add r14d, 40
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, 65535
        call kfm_box
kfar_LBB28_14:
        mov rdi, qword[rbp - 48]
        call marked_count
        mov ebx, eax
        lea rdi, [panel.line]
        mov esi, eax
        call ft_number
        lea rsi, [kfar_L_str_71]
        mov rdi, rax
        call ft_append
        mov rcx, qword[rbp - 136]
        mov esi, dword[rcx - 8]
        mov rdi, rax
        call ft_number
        mov rcx, qword[rbp - 176]
        mov rdx, qword[rbp - 168]
        cmp dword[rcx + rdx + 4128], 0
        je kfar_LBB28_38
        lea rsi, [kfar_L_str_36]
        jmp kfar_LBB28_39
kfar_LBB28_38:
        cmp dword[rcx + rdx + 4124], 0
        lea rcx, [kfar_L_str_73]
        lea rsi, [kfar_L_str_72]
        cmove rsi, rcx
kfar_LBB28_39:
        mov rdi, rax
        call ft_append
        mov rdi, qword[rbp - 184]
        add edi, 22
        mov esi, dword[client_height]
        add esi, -52
        mov rdx, qword[rbp - 192]
        add edx, -44
        push 16
        pop rcx
        mov r8d, 128
        call kfm_box
        mov esi, dword[client_height]
        add esi, -52
        test ebx, ebx
        mov eax, 65535
        mov edx, 16776960
        cmove edx, eax
        lea rcx, [panel.line]
        mov edi, dword[rbp - 144]
        call kfm_text
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 1314872
        cmp dword[rax + rcx + 4100], 0
        je kfar_LBB29_1
        lea rdx, [rax + rcx]
        mov eax, dword[rax + rcx + 4104]
        imul rax, rax, 40
        add rax, rdx
        add rax, 4152
        jmp kfar_LBB29_3
kfar_LBB29_1:
        xor eax, eax
kfar_LBB29_3:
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
kfar_LBB30_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je kfar_LBB30_9
        test r14d, r14d
        je kfar_LBB30_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb kfar_LBB30_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
kfar_LBB30_6:
        cmp eax, 3
        je kfar_LBB30_1
        mov r8b, byte[r15 + rax + 1]
        mov esi, r8d
        and sil, -64
        cmp sil, -128
        jne kfar_LBB30_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], r8b
        inc rax
        jmp kfar_LBB30_6
kfar_LBB30_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp kfar_LBB30_2
kfar_LBB30_9:
        mov byte[rbx + r13], 0
        add rsp, 8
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
kfar_LBB31_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfar_LBB31_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfar_LBB31_3:
        cmp rax, rsi
        je kfar_LBB31_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfar_LBB31_3
kfar_LBB31_4:
        mov eax, ecx
        mov byte[rdi + rax], 0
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
        js kfar_LBB32_58
        mov rax, qword[rbp - 56]
        add eax, 9
        cmp eax, dword[client_height]
        jg kfar_LBB32_58
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfar_LBB32_58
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
kfar_LBB32_4:
        movzx r13d, byte[r14]
        test r13d, r13d
        je kfar_LBB32_58
        cmp dword[rbp - 48], 0
        jle kfar_LBB32_58
        mov rdi, r14
        call name_cells
        cmp eax, 2
        jne kfar_LBB32_20
        cmp dword[rbp - 48], 1
        je kfar_LBB32_58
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
        je kfar_LBB32_22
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
kfar_LBB32_10:
        cmp r10d, 9
        je kfar_LBB32_21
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
kfar_LBB32_12:
        cmp rcx, rax
        jae kfar_LBB32_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp kfar_LBB32_12
kfar_LBB32_14:
        mov qword[rbp - 80], r8
        mov r13, qword[frame]
        xor r8d, r8d
        mov r14d, r9d
kfar_LBB32_15:
        cmp r8, 192
        je kfar_LBB32_19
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
        je kfar_LBB32_18
        mov eax, r9d
        mov dword[r13 + 4*rax], ebx
kfar_LBB32_18:
        inc r9d
        add r8, 16
        jmp kfar_LBB32_15
kfar_LBB32_19:
        mov r8, qword[rbp - 80]
        add r8, 16
        mov r9d, r14d
        add r9d, dword[rbp - 60]
        jmp kfar_LBB32_10
kfar_LBB32_20:
        dec dword[rbp - 48]
        jmp kfar_LBB32_23
kfar_LBB32_21:
        add dword[rbp - 44], 12
        mov r14, qword[rbp - 72]
        add r14, 3
        jmp kfar_LBB32_4
kfar_LBB32_22:
        add dword[rbp - 44], 6
        mov r13b, byte[r14]
kfar_LBB32_23:
        lea rcx, [r14 + 1]
        movzx eax, r13b
        test al, al
        js kfar_LBB32_25
        mov r14, rcx
        jmp kfar_LBB32_32
kfar_LBB32_25:
        add r13b, 62
        cmp r13b, 30
        jae kfar_LBB32_30
        movzx ecx, byte[rcx]
        mov edx, ecx
        and edx, -64
        cmp edx, 128
        jne kfar_LBB32_30
        and eax, 31
        shl eax, 6
        add r14, 2
        and ecx, 63
        mov edi, ecx
        or edi, eax
        add eax, ecx
        add eax, -1040
        cmp eax, 47
        ja kfar_LBB32_40
        add edi, -912
        jmp kfar_LBB32_29
kfar_LBB32_30:
        mov al, byte[r14 + 1]
        inc r14
        and al, -64
        cmp al, -128
        je kfar_LBB32_30
kfar_LBB32_31:
        push 63
        pop rax
kfar_LBB32_32:
        lea eax, [rax + 8*rax]
        mov ecx, dword[client_width]
        mov rdx, qword[rbp - 56]
        imul edx, ecx
        add edx, dword[rbp - 44]
        xor esi, esi
kfar_LBB32_33:
        cmp rsi, 9
        je kfar_LBB32_57
        lea edi, [rax + rsi]
        mov r8, qword[frame]
        xor r9d, r9d
kfar_LBB32_35:
        cmp r9, 5
        je kfar_LBB32_39
        movzx r10d, byte[r12 + rdi]
        bt r10d, r9d
        jae kfar_LBB32_38
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[r8 + 4*r10], ebx
kfar_LBB32_38:
        inc r9
        jmp kfar_LBB32_35
kfar_LBB32_39:
        inc rsi
        add rdx, rcx
        jmp kfar_LBB32_33
kfar_LBB32_40:
        mov eax, edi
        and eax, -16
        cmp eax, 1088
        jne kfar_LBB32_42
        add edi, -864
kfar_LBB32_29:
        mov eax, edi
        jmp kfar_LBB32_32
kfar_LBB32_42:
        cmp edi, 1105
        je kfar_LBB32_44
        cmp edi, 1025
        jne kfar_LBB32_45
kfar_LBB32_44:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfar_LBB32_32
kfar_LBB32_45:
        call compact_unicode_glyph
        test rax, rax
        je kfar_LBB32_31
        mov rdx, rax
        mov esi, dword[client_width]
        mov rdi, qword[rbp - 56]
        imul edi, esi
        add edi, dword[rbp - 44]
        xor r8d, r8d
        xor r9d, r9d
kfar_LBB32_47:
        cmp r9d, 9
        je kfar_LBB32_56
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
        jb kfar_LBB32_50
        or cl, byte[rdx + r10]
kfar_LBB32_50:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfar_LBB32_51:
        cmp rcx, 6
        je kfar_LBB32_55
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfar_LBB32_54
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfar_LBB32_54:
        inc rcx
        jmp kfar_LBB32_51
kfar_LBB32_55:
        or r8d, eax
        add rdi, rsi
        jmp kfar_LBB32_47
kfar_LBB32_56:
        push 63
        pop rax
        test r8d, r8d
        je kfar_LBB32_32
kfar_LBB32_57:
        add dword[rbp - 44], 6
        jmp kfar_LBB32_4
kfar_LBB32_58:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
paint_mask:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov eax, -576
        add eax, dword[client_width]
        push 2
        pop rcx
        cdq
        idiv ecx
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        cmp r14d, 15
        lea rax, [kfar_L_str_100]
        lea rcx, [kfar_L_str_101]
        cmove rcx, rax
        push 16
        pop r14
        mov edi, r14d
        mov esi, r14d
        mov edx, 11397364
        call dialog_text
        mov rdi, rbx
        call paint_far_field
        lea rcx, [kfar_L_str_102]
        push 90
        pop rsi
        mov edi, r14d
        mov edx, 11320525
        call dialog_text
        mov rax, qword[edit_error]
        test rax, rax
        lea rcx, [kfar_L_str_48]
        cmovne rcx, rax
        mov edi, r14d
        mov esi, 130
        mov edx, 11320525
        pop rbx
        pop r14
        pop rbp
        jmp dialog_text
zip_move:
        push rbp
        mov rbp, rsp
        add edi, dword[arc+32784]
        mov eax, dword[arc+32780]
        lea ecx, [rax - 1]
        cmp edi, eax
        cmovb ecx, edi
        xor edx, edx
        test edi, edi
        cmovs ecx, edx
        cmp eax, 1
        cmovb ecx, edx
        mov dword[arc+32784], ecx
        mov esi, dword[arc+32788]
        cmp ecx, esi
        jae kfar_LBB35_2
        mov dword[arc+32788], ecx
        mov esi, ecx
kfar_LBB35_2:
        mov eax, dword[client_height]
        add eax, -96
        push 16
        pop rdi
        cdq
        idiv edi
        add esi, eax
        cmp ecx, esi
        jb kfar_LBB35_4
        sub ecx, eax
        inc ecx
        mov dword[arc+32788], ecx
kfar_LBB35_4:
        pop rbp
        ret
compact_size:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
kfar_LBB36_1:
        cmp rsi, 100000
        jb kfar_LBB36_4
        cmp r14d, 5
        ja kfar_LBB36_4
        shr rsi, 10
        inc r14
        jmp kfar_LBB36_1
kfar_LBB36_4:
        mov rdi, rbx
        call decimal
        xor eax, eax
kfar_LBB36_5:
        mov ecx, eax
        inc eax
        cmp byte[rbx + rcx], 0
        jne kfar_LBB36_5
        lea rdx, [kfar_L_str_33]
        mov dl, byte[r14 + rdx]
        mov byte[rbx + rcx], dl
        mov eax, eax
        mov byte[rbx + rax], 0
        pop rbx
        pop r14
        pop rbp
        ret
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kfar_LBB37_1:
        mov cl, byte[rsi]
        test cl, cl
        je kfar_LBB37_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kfar_LBB37_1
kfar_LBB37_3:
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
        jb kfar_LBB38_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
kfar_LBB38_2:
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
previous:
        push rbp
        mov rbp, rsp
        dec rsi
kfar_LBB39_1:
        mov rax, rsi
        cmp rsi, rdi
        jbe kfar_LBB39_3
        mov cl, byte[rax]
        and cl, -64
        lea rsi, [rax - 1]
        cmp cl, -128
        je kfar_LBB39_1
kfar_LBB39_3:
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
        ja kfar_LBB40_3
        mov cl, byte[rdi + 1]
        and cl, -64
        cmp cl, -128
        jne kfar_LBB40_3
        mov cl, byte[rdi + 2]
        and cl, -64
        xor eax, eax
        cmp cl, -128
        sete al
        inc eax
kfar_LBB40_3:
        pop rbp
        ret
scan_move:
        push rbp
        mov rbp, rsp
        add edi, dword[scan+12328]
        mov eax, dword[scan+12324]
        lea ecx, [rax - 1]
        cmp edi, eax
        cmovb ecx, edi
        xor edx, edx
        test edi, edi
        cmovs ecx, edx
        cmp eax, 1
        cmovb ecx, edx
        mov dword[scan+12328], ecx
        mov esi, dword[scan+12332]
        cmp esi, ecx
        jbe kfar_LBB41_2
        mov dword[scan+12332], ecx
        mov esi, ecx
kfar_LBB41_2:
        mov eax, dword[client_height]
        add eax, -80
        push 16
        pop rdi
        cdq
        idiv edi
        add esi, eax
        cmp ecx, esi
        jb kfar_LBB41_4
        sub ecx, eax
        inc ecx
        mov dword[scan+12332], ecx
kfar_LBB41_4:
        pop rbp
        ret
edit_column:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, dword[ed+28]
        mov edi, ebx
        call line_begin
        mov r15d, eax
        xor r14d, r14d
kfar_LBB42_1:
        cmp r15d, ebx
        jae kfar_LBB42_2
        mov edi, r15d
        mov esi, r14d
        call cells_at
        add r14d, eax
        mov edi, r15d
        call following
        mov r15d, eax
        jmp kfar_LBB42_1
kfar_LBB42_2:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
line_begin:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
kfar_LBB43_1:
        mov r14d, ebx
        sub ebx, 1
        jb kfar_LBB43_3
        mov edi, ebx
        call newline_at
        test eax, eax
        je kfar_LBB43_1
kfar_LBB43_3:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
prev_line:
        push rbp
        mov rbp, rsp
        call preceding
        mov edi, eax
        pop rbp
        jmp line_begin
newline_at:
        push rbp
        mov rbp, rsp
        call byte_at
        cmp eax, 13
        sete cl
        cmp eax, 10
        sete al
        or al, cl
        movzx eax, al
        pop rbp
        ret
cells_at:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        call byte_at
        cmp eax, 9
        jne kfar_LBB46_2
        and r14d, 3
        push 4
        pop rax
        sub eax, r14d
        jmp kfar_LBB46_5
kfar_LBB46_2:
        add eax, -227
        cmp eax, 6
        ja kfar_LBB46_3
        mov edi, ebx
        call following
        mov ecx, eax
        sub ecx, ebx
        xor eax, eax
        cmp ecx, 3
        sete al
        inc eax
        jmp kfar_LBB46_5
kfar_LBB46_3:
        push 1
        pop rax
kfar_LBB46_5:
        pop rbx
        pop r14
        pop rbp
        ret
following:
        mov eax, dword[ed+16]
        cmp eax, edi
        jbe kfar_LBB47_15
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        call byte_at
        push 1
        pop r14
        cmp eax, 13
        jne kfar_LBB47_4
        lea edi, [rbx + 1]
        call byte_at
        mov r15d, r14d
        cmp eax, 10
        jne kfar_LBB47_10
        add ebx, 2
        jmp kfar_LBB47_14
kfar_LBB47_4:
        mov r15d, r14d
        cmp eax, 194
        jb kfar_LBB47_10
        cmp eax, 224
        jae kfar_LBB47_7
        push 2
        pop r15
        jmp kfar_LBB47_10
kfar_LBB47_7:
        cmp eax, 240
        jae kfar_LBB47_9
        push 3
        pop r15
        jmp kfar_LBB47_10
kfar_LBB47_9:
        xor ecx, ecx
        cmp eax, 245
        setb cl
        lea r15d, [rcx + 2*rcx]
        inc r15d
kfar_LBB47_10:
        mov r12d, r14d
        cmp r14d, r15d
        jae kfar_LBB47_13
        lea edi, [rbx + r12]
        call byte_at
        and eax, 192
        lea r14d, [r12 + 1]
        cmp eax, 128
        je kfar_LBB47_10
        lea eax, [rbx + 1]
kfar_LBB47_13:
        add ebx, r15d
        cmp r12d, r15d
        cmovb ebx, eax
kfar_LBB47_14:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
kfar_LBB47_15:
        ret
edit_first:
        push rbp
        mov rbp, rsp
        call edit_selected
        mov edx, dword[ed+28]
        mov ecx, dword[ed+96]
        cmp ecx, edx
        cmovae ecx, edx
        test eax, eax
        cmove ecx, edx
        mov eax, ecx
        pop rbp
        ret
edit_last:
        push rbp
        mov rbp, rsp
        call edit_selected
        mov edx, dword[ed+28]
        mov ecx, dword[ed+96]
        cmp ecx, edx
        cmovbe ecx, edx
        test eax, eax
        cmove ecx, edx
        mov eax, ecx
        pop rbp
        ret
byte_at:
        mov ecx, dword[ed+16]
        xor eax, eax
        cmp ecx, edi
        jbe kfar_LBB50_2
        push rbp
        mov rbp, rsp
        mov rax, qword[ed]
        mov edx, edi
        sub edx, ecx
        add edx, 524288
        cmp dword[ed+20], edi
        cmova edx, edi
        movzx eax, byte[rax + rdx]
        pop rbp
kfar_LBB50_2:
        ret
line_end:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edi
        mov r15d, dword[ed+16]
        cmp r15d, edi
        mov ebx, edi
        cmova ebx, r15d
kfar_LBB51_1:
        cmp r14d, r15d
        jae kfar_LBB51_4
        mov edi, r14d
        call newline_at
        test eax, eax
        jne kfar_LBB51_3
        inc r14d
        jmp kfar_LBB51_1
kfar_LBB51_3:
        mov ebx, r14d
kfar_LBB51_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
next_line:
        push rbp
        mov rbp, rsp
        call line_end
        mov edi, eax
        pop rbp
        jmp following
paint_far_field:
        push rbp
        mov rbp, rsp
        push 48
        pop rsi
        pop rbp
        jmp paint_field_at
preceding:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        test edi, edi
        je kfar_LBB54_1
        cmp ebx, 1
        je kfar_LBB54_5
        lea r14d, [rbx - 2]
        mov edi, r14d
        call byte_at
        cmp eax, 13
        jne kfar_LBB54_5
        lea edi, [rbx - 1]
        call byte_at
        cmp eax, 10
        je kfar_LBB54_11
kfar_LBB54_5:
        lea r14d, [rbx - 1]
        push 1
        pop r12
        mov r15d, r14d
        mov r13d, r14d
kfar_LBB54_6:
        add r13d, -1
        jae kfar_LBB54_10
        cmp r12d, 3
        ja kfar_LBB54_10
        mov edi, r15d
        call byte_at
        and eax, 192
        cmp eax, 128
        jne kfar_LBB54_10
        inc r12d
        mov r15d, r13d
        jmp kfar_LBB54_6
kfar_LBB54_10:
        mov edi, r15d
        call following
        cmp eax, ebx
        cmove r14d, r15d
        jmp kfar_LBB54_11
kfar_LBB54_1:
        mov r14d, ebx
kfar_LBB54_11:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
edit_selected:
        push rbp
        mov rbp, rsp
        cmp dword[ed+92], 0
        setne al
        mov ecx, dword[ed+28]
        cmp ecx, dword[ed+96]
        setne cl
        and cl, al
        movzx eax, cl
        pop rbp
        ret
paint_field_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, esi
        mov qword[rbp - 56], rdi
        call caret_column
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 44]
        call selection_columns
        mov r13d, eax
        mov r12d, -576
        mov eax, dword[client_width]
        add eax, r12d
        push 2
        pop r14
        cdq
        idiv r14d
        lea edi, [rax + 16]
        mov r15d, -192
        mov eax, dword[client_height]
        add eax, r15d
        cdq
        idiv r14d
        lea esi, [rbx + rax]
        add esi, -2
        push 20
        pop rcx
        mov edx, 540
        mov r8d, 1582386
        call kfm_box
        test r13d, r13d
        je kfar_LBB56_2
        lea esi, [rbx - 2]
        add r12d, dword[client_width]
        mov eax, r12d
        cdq
        idiv r14d
        mov ecx, dword[rbp - 44]
        lea edi, [rax + 8*rcx]
        add edi, 20
        add r15d, dword[client_height]
        mov eax, r15d
        cdq
        idiv r14d
        add esi, eax
        shl r13d, 3
        push 20
        pop r15
        mov edx, r13d
        mov ecx, r15d
        mov r8d, 3561074
        call kfm_box
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        push 66
        pop rdx
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call clipped
        mov edi, r15d
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp dialog_text
kfar_LBB56_2:
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        push 66
        pop rdx
        mov r13, qword[rbp - 56]
        mov rdi, r13
        call clipped
        push 20
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r13
        call dialog_text
        add r12d, dword[client_width]
        mov eax, r12d
        cdq
        idiv r14d
        mov rcx, qword[rbp - 64]
        lea edi, [rax + 8*rcx]
        add edi, 20
        add r15d, dword[client_height]
        mov eax, r15d
        cdq
        idiv r14d
        add ebx, eax
        push 1
        pop rdx
        push 16
        pop rcx
        mov esi, ebx
        mov r8d, 11397364
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp kfm_box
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
        jbe kfar_LBB57_2
        and dword[view_start], 0
        xor ebx, ebx
kfar_LBB57_2:
        xor r14d, r14d
        lea r12, [prompt]
        mov r15d, ebx
kfar_LBB57_3:
        cmp r15d, r13d
        jae kfar_LBB57_5
        mov edi, r15d
        add rdi, r12
        call name_cells
        add r14d, eax
        mov edi, r15d
        call next_char
        mov r15d, eax
        jmp kfar_LBB57_3
kfar_LBB57_6:
        mov edi, ebx
        add rdi, r12
        call name_cells
        sub r14d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfar_LBB57_5:
        cmp r14d, 67
        jae kfar_LBB57_6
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
kfar_LBB58_1:
        mov dword[rbp - 44], r15d
kfar_LBB58_2:
        cmp r14d, ebx
        jae kfar_LBB58_6
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r12d, eax
        add r12d, r15d
        cmp r12d, 66
        ja kfar_LBB58_6
        mov edi, r14d
        call next_char
        mov r14d, eax
        mov r15d, r12d
        cmp eax, r13d
        ja kfar_LBB58_2
        mov rax, qword[rbp - 56]
        mov dword[rax], r12d
        mov r15d, r12d
        jmp kfar_LBB58_1
kfar_LBB58_6:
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
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je kfar_LBB59_2
kfar_LBB59_1:
        inc eax
        mov dl, byte[rax + rcx]
        and dl, -64
        cmp dl, -128
        je kfar_LBB59_1
kfar_LBB59_2:
        pop rbp
        ret
read_at:
        push -1
        pop rax
        cmp qword[view+8], rdi
        jbe kfar_LBB60_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        mov rax, qword[view+24]
        mov rcx, rdi
        mov r15d, dword[view+80]
        sub rcx, rax
        jb kfar_LBB60_3
        cmp rcx, r15
        jb kfar_LBB60_11
kfar_LBB60_3:
        mov r12, r14
        and r12, -4096
        cmp r12, rax
        jne kfar_LBB60_5
        test r15d, r15d
        jne kfar_LBB60_7
kfar_LBB60_5:
        mov rsi, qword[view]
        xor r15d, r15d
        push 7
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne kfar_LBB60_12
        mov qword[view+24], r12
        and dword[view+80], 0
kfar_LBB60_7:
        mov r13d, r14d
        and r13d, 4095
        lea rbx, [view]
        push 5
        pop r12
kfar_LBB60_8:
        mov rsi, qword[view]
        mov eax, r15d
        lea rdx, [rax + rbx]
        add rdx, 96
        mov ecx, 4096
        sub rcx, rax
        mov rdi, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kfar_LBB60_12
        mov r15, rax
        add r15d, dword[view+80]
        mov dword[view+80], r15d
        cmp r13d, r15d
        jae kfar_LBB60_8
        sub r14, qword[view+24]
        mov rcx, r14
kfar_LBB60_11:
        lea rax, [view]
        movzx eax, byte[rcx + rax + 96]
        jmp kfar_LBB60_13
kfar_LBB60_12:
        mov dword[view+60], 1
        mov qword[view+8], r14
        lea rax, [kfar_L_str_58]
        mov qword[status], rax
        push -1
        pop rax
kfar_LBB60_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
kfar_LBB60_14:
        ret
encode_glyph:
        push rbp
        mov rbp, rsp
        cmp edi, 1114112
        push 63
        pop rcx
        cmovb ecx, edi
        cmp ecx, 128
        jae kfar_LBB61_3
        push 1
        jmp kfar_LBB61_2
kfar_LBB61_3:
        cmp ecx, 2048
        jae kfar_LBB61_5
        push 2
kfar_LBB61_2:
        pop rax
        jmp kfar_LBB61_6
kfar_LBB61_5:
        cmp ecx, 65536
        push 4
        pop rax
        sbb eax, 0
kfar_LBB61_6:
        mov eax, eax
        mov rdx, rax
kfar_LBB61_7:
        test edx, -2
        je kfar_LBB61_9
        mov edi, ecx
        and dil, 63
        or dil, -128
        mov byte[rsi + rdx - 1], dil
        shr ecx, 6
        dec rdx
        jmp kfar_LBB61_7
kfar_LBB61_9:
        cmp rax, 1
        je kfar_LBB61_12
        cmp eax, 2
        jne kfar_LBB61_13
        mov edx, 192
        jmp kfar_LBB61_14
kfar_LBB61_12:
        xor edx, edx
        jmp kfar_LBB61_14
kfar_LBB61_13:
        xor edx, edx
        cmp eax, 3
        setne dl
        or edx, 14
        shl edx, 4
kfar_LBB61_14:
        or edx, ecx
        mov byte[rsi], dl
        pop rbp
        ret
text_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rsi
        xor esi, esi
        cmp dword[view+88], 0
        jne kfar_LBB62_2
        mov esi, dword[view+92]
kfar_LBB62_2:
        mov eax, dword[client_width]
        mov dword[rbp - 44], 1024
        cmp eax, 8207
        jg kfar_LBB62_4
        add eax, -16
        push 8
        pop rcx
        cdq
        idiv ecx
        mov dword[rbp - 44], eax
kfar_LBB62_4:
        mov dword[rbp - 76], esi
        test rbx, rbx
        je kfar_LBB62_6
        and dword[view+56], 0
kfar_LBB62_6:
        call text_start
        mov rdi, rax
        add rax, 4096
        mov qword[rbp - 96], rax
        xor r14d, r14d
        xor ecx, ecx
kfar_LBB62_7:
        mov r15d, r14d
        cmp rdi, qword[view+8]
        jae kfar_LBB62_18
        cmp rdi, qword[rbp - 96]
        jae kfar_LBB62_18
        mov r12d, ecx
        mov qword[rbp - 72], r14
        mov r13, rdi
        lea rsi, [rbp - 84]
        call file_glyph
        test eax, eax
        je kfar_LBB62_17
        mov ecx, dword[rbp - 84]
        mov eax, eax
        cmp ecx, 13
        je kfar_LBB62_12
        cmp ecx, 10
        je kfar_LBB62_12
        mov qword[rbp - 64], rax
        and dword[rbp - 52], 0
        cmp ecx, 9
        push 46
        pop rdi
        push 32
        pop rax
        cmove edi, eax
        mov byte[rbp - 48], 0
        cmp ecx, 32
        cmovae edi, ecx
        lea r14, [rbp - 52]
        mov rsi, r14
        call encode_glyph
        mov dword[rbp - 80], eax
        mov rdi, r14
        call name_cells
        lea ecx, [rax + r12]
        cmp dword[view+88], 0
        je kfar_LBB62_21
        cmp ecx, dword[rbp - 44]
        ja kfar_LBB62_17
kfar_LBB62_21:
        test rbx, rbx
        je kfar_LBB62_22
        mov esi, dword[rbp - 76]
        sub r12d, esi
        mov rdi, r13
        jb kfar_LBB62_24
        mov edx, ecx
        sub edx, esi
        cmp edx, dword[rbp - 44]
        ja kfar_LBB62_24
        cmp qword[view+32], rdi
        ja kfar_LBB62_31
        cmp rdi, qword[view+40]
        jae kfar_LBB62_31
        mov edx, dword[view+56]
        test edx, edx
        jne kfar_LBB62_30
        mov dword[view+52], r12d
kfar_LBB62_30:
        add edx, eax
        mov dword[view+56], edx
kfar_LBB62_31:
        mov eax, dword[rbp - 80]
        xor edx, edx
kfar_LBB62_32:
        cmp rax, rdx
        je kfar_LBB62_35
        lea rsi, [r15 + rdx]
        mov r8b, byte[rbp + rdx - 52]
        mov esi, esi
        mov byte[rbx + rsi], r8b
        inc rdx
        jmp kfar_LBB62_32
kfar_LBB62_35:
        mov r14, qword[rbp - 72]
        add r14d, edx
        jmp kfar_LBB62_36
kfar_LBB62_24:
        mov r14, qword[rbp - 72]
        jmp kfar_LBB62_36
kfar_LBB62_22:
        mov r14, qword[rbp - 72]
        mov rdi, r13
kfar_LBB62_36:
        mov rax, qword[rbp - 64]
        add rdi, rax
        jmp kfar_LBB62_7
kfar_LBB62_17:
        mov rdi, r13
        jmp kfar_LBB62_18
kfar_LBB62_12:
        mov rdi, r13
        add rdi, rax
        cmp ecx, 13
        jne kfar_LBB62_18
        mov r14, rdi
        call file_unit
        cmp eax, 10
        jne kfar_LBB62_14
        cmp dword[dialog], 18
        setne al
        cmp dword[view+64], 3
        sete cl
        and cl, al
        movzx eax, cl
        lea rdi, [rax + r14]
        inc rdi
        jmp kfar_LBB62_18
kfar_LBB62_14:
        mov rdi, r14
kfar_LBB62_18:
        test rbx, rbx
        je kfar_LBB62_20
        mov byte[rbx + r15], 0
kfar_LBB62_20:
        mov rax, rdi
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text_start:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[dialog], 18
        je kfar_LBB63_5
        cmp dword[view+64], 3
        jne kfar_LBB63_5
        test rbx, rbx
        jne kfar_LBB63_7
        xor edi, edi
        call file_unit
        cmp eax, 65279
        jne kfar_LBB63_7
        push 2
        pop rbx
kfar_LBB63_5:
        mov rax, rbx
        jmp kfar_LBB63_6
kfar_LBB63_7:
        mov eax, ebx
        and eax, 1
        add rax, rbx
        mov rcx, qword[view+8]
        cmp rax, rcx
        cmovae rax, rcx
kfar_LBB63_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
file_glyph:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r14, rdi
        call file_byte
        or dword[rbx], -1
        test eax, eax
        js kfar_LBB64_8
        mov r15d, eax
        mov ecx, dword[dialog]
        mov eax, dword[view+64]
        cmp ecx, 18
        je kfar_LBB64_10
        cmp eax, 2
        ja kfar_LBB64_10
        cmp r15d, 128
        jb kfar_LBB64_5
        add r15d, -128
        shl rax, 8
        lea rcx, [legacy_codepoints]
        add rcx, rax
        movzx r15d, word[rcx + 2*r15]
kfar_LBB64_5:
        mov dword[rbx], r15d
kfar_LBB64_6:
        push 1
kfar_LBB64_7:
        pop r12
        jmp kfar_LBB64_9
kfar_LBB64_8:
        xor r12d, r12d
kfar_LBB64_9:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB64_10:
        cmp ecx, 18
        je kfar_LBB64_15
        cmp eax, 3
        jne kfar_LBB64_15
        mov rdi, r14
        call file_unit
        test eax, eax
        js kfar_LBB64_6
        mov r15d, eax
        lea eax, [r15 - 57344]
        cmp eax, -2049
        ja kfar_LBB64_23
        mov dword[rbx], r15d
        push 2
        jmp kfar_LBB64_7
kfar_LBB64_15:
        mov byte[rbp - 44], r15b
        push 1
        pop rax
kfar_LBB64_16:
        mov byte[rbp + rax - 44], 0
        inc rax
        cmp rax, 4
        jne kfar_LBB64_16
        mov edi, r15d
        call view_utf8_size
        push 1
        pop r12
        test eax, eax
        je kfar_LBB64_9
        mov qword[rbp - 56], rbx
        mov r12d, eax
        push 1
        pop r13
kfar_LBB64_19:
        cmp r12, r13
        je kfar_LBB64_22
        lea rdi, [r14 + r13]
        call file_byte
        mov ebx, eax
        mov edi, r15d
        mov esi, r13d
        mov edx, eax
        call view_continuation
        test eax, eax
        je kfar_LBB64_6
        mov byte[rbp + r13 - 44], bl
        inc r13
        jmp kfar_LBB64_19
kfar_LBB64_22:
        lea rsi, [r12 + rbp]
        add rsi, -44
        lea rdi, [rbp - 44]
        call raw_scalar
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        jmp kfar_LBB64_9
kfar_LBB64_23:
        push 2
        pop r12
        cmp r15d, 56319
        ja kfar_LBB64_9
        add r14, 2
        mov rdi, r14
        call file_unit
        lea ecx, [rax - 57344]
        cmp ecx, -1024
        jb kfar_LBB64_9
        shl r15d, 10
        add eax, r15d
        add eax, -56613888
        mov dword[rbx], eax
        push 4
        jmp kfar_LBB64_7
file_unit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        call file_byte
        push -1
        pop r15
        test eax, eax
        js kfar_LBB65_1
        mov ebx, eax
        cmp dword[dialog], 18
        je kfar_LBB65_3
        cmp dword[view+64], 3
        mov ecx, ebx
        jne kfar_LBB65_7
        inc r14
        mov rdi, r14
        call file_byte
        mov ecx, r15d
        test eax, eax
        js kfar_LBB65_7
        mov ecx, ebx
        shl ecx, 8
        or ecx, eax
        shl eax, 8
        or eax, ebx
        cmp dword[view+68], 0
        cmovne eax, ecx
        mov ecx, eax
        jmp kfar_LBB65_7
kfar_LBB65_1:
        mov ecx, r15d
        jmp kfar_LBB65_7
kfar_LBB65_3:
        mov ecx, ebx
kfar_LBB65_7:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
file_byte:
        push rbp
        mov rbp, rsp
        cmp dword[dialog], 18
        jne kfar_LBB66_2
        pop rbp
        jmp byte_at
kfar_LBB66_2:
        pop rbp
        jmp read_at
view_utf8_size:
        push rbp
        mov rbp, rsp
        cmp edi, 128
        jae kfar_LBB67_3
        push 1
kfar_LBB67_2:
        pop rax
        jmp kfar_LBB67_7
kfar_LBB67_3:
        lea ecx, [rdi - 245]
        xor eax, eax
        cmp ecx, -51
        jb kfar_LBB67_7
        cmp edi, 224
        jae kfar_LBB67_6
        push 2
        jmp kfar_LBB67_2
kfar_LBB67_6:
        cmp edi, 240
        push 4
        pop rax
        sbb eax, 0
kfar_LBB67_7:
        pop rbp
        ret
view_continuation:
        push rbp
        mov rbp, rsp
        lea ecx, [rdx - 192]
        xor eax, eax
        cmp ecx, -64
        jb kfar_LBB68_10
        cmp esi, 1
        jne kfar_LBB68_2
        cmp edi, 224
        jne kfar_LBB68_5
        cmp edx, 160
        jb kfar_LBB68_10
kfar_LBB68_5:
        cmp edi, 237
        jne kfar_LBB68_7
        cmp edx, 159
        ja kfar_LBB68_10
kfar_LBB68_7:
        cmp edi, 240
        jne kfar_LBB68_9
        cmp edx, 144
        jb kfar_LBB68_10
kfar_LBB68_9:
        cmp edx, 144
        setb al
        cmp edi, 244
        setne cl
        or cl, al
        movzx eax, cl
        jmp kfar_LBB68_10
kfar_LBB68_2:
        push 1
        pop rax
kfar_LBB68_10:
        pop rbp
        ret
raw_scalar:
        movzx eax, byte[rdi]
        test al, al
        js kfar_LBB69_1
        ret
kfar_LBB69_1:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        cmp al, -16
        setb cl
        cmp al, -32
        lea ecx, [8*rcx + 7]
        push 31
        pop rdx
        cmovae edx, ecx
        and eax, edx
kfar_LBB69_2:
        inc rdi
        cmp rdi, rsi
        jae kfar_LBB69_3
        shl eax, 6
        movzx ecx, byte[rdi]
        and ecx, 63
        or eax, ecx
        jmp kfar_LBB69_2
kfar_LBB69_3:
        pop rbp
        ret
panel_name_cols:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_width]
        shr eax, 1
        add eax, -38
        push 8
        pop rcx
        cdq
        idiv ecx
        mov ecx, dword[rdi + 4096]
        lea edx, [rcx - 1]
        cmp edx, 1
        ja kfar_LBB70_2
        xor edx, edx
        cmp ecx, 2
        sete dl
        inc edx
        cmp ecx, 1
        push 3
        pop rcx
        cmovne ecx, edx
        cdq
        idiv ecx
        mov ecx, eax
        jmp kfar_LBB70_3
kfar_LBB70_2:
        xor edx, edx
        cmp ecx, 3
        setne dl
        cmp ecx, 4
        lea edx, [rdx + rdx - 22]
        push -7
        pop rcx
        cmovne ecx, edx
        add ecx, eax
kfar_LBB70_3:
        mov eax, ecx
        pop rbp
        ret
panel_capacity:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        add eax, -96
        push 16
        pop rcx
        cdq
        idiv ecx
        mov ecx, dword[rdi + 4096]
        xor edx, edx
        cmp ecx, 2
        sete dl
        inc edx
        cmp ecx, 1
        push 3
        pop rcx
        cmovne ecx, edx
        imul eax, ecx
        pop rbp
        ret
marked_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4100]
        imul rcx, rax, 40
        xor edx, edx
        xor eax, eax
kfar_LBB72_1:
        cmp rcx, rdx
        je kfar_LBB72_2
        movzx esi, byte[rdi + rdx + 4175]
        bt esi, 2
        adc eax, 0
        add rdx, 40
        jmp kfar_LBB72_1
kfar_LBB72_2:
        pop rbp
        ret
progress_name:
        cmp dword[batch+4132], 0
        je kfar_LBB73_2
        lea rax, [kfar_L_str_134]
        ret
kfar_LBB73_2:
        cmp dword[batch+4128], 0
        je kfar_LBB73_4
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfar_LBB73_4:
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
        jb kfar_LBB74_2
        add edi, -48
        mov ebx, edi
        jmp kfar_LBB74_5
kfar_LBB74_2:
        push -1
        pop rbx
        cmp edi, 5
        ja kfar_LBB74_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfar_LBB74_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfar_LBB74_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
name_dialog:
        push rbp
        mov rbp, rsp
        mov eax, dword[dialog]
        cmp eax, 10
        ja kfar_LBB75_3
        mov ecx, 1048
        bt ecx, eax
        jae kfar_LBB75_3
        push 1
        pop rax
        jmp kfar_LBB75_4
kfar_LBB75_3:
        lea ecx, [rax - 11]
        cmp ecx, 3
        setb cl
        add eax, -5
        cmp eax, 2
        setb al
        or al, cl
        movzx eax, al
kfar_LBB75_4:
        pop rbp
        ret
batch_entry:
        push rbp
        mov rbp, rsp
        mov eax, dword[active]
        imul rcx, rax, 1314872
        add rcx, qword[panes]
        mov rax, rdi
        mov edx, esi
        imul rdx, rdx, 40
        mov rsi, qword[rdx + rcx + 4152]
        mov qword[rdi], rsi
        mov esi, dword[rdx + rcx + 4160]
        mov dword[rdi + 8], esi
        movzx esi, byte[rdx + rcx + 4176]
        mov dword[rdi + 12], esi
        mov rcx, qword[rdx + rcx + 4184]
        mov qword[rdi + 16], rcx
        pop rbp
        ret
screen_active:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, dword[dialog]
        cmp ecx, 21
        ja kfar_LBB77_3
        mov edx, 2490368
        bt edx, ecx
        jae kfar_LBB77_3
        mov ecx, dword[screen_number]
        mov eax, dword[parked_count]
        inc eax
        test ecx, ecx
        cmovne eax, ecx
kfar_LBB77_3:
        pop rbp
        ret
screen_count:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[parked_count]
        call screen_active
        cmp eax, 1
        sbb ebx, -1
        inc ebx
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
screen_link:
        push rbp
        mov rbp, rsp
        dec edi
        lea rax, [parked]
kfar_LBB79_1:
        sub edi, 1
        jb kfar_LBB79_3
        mov rax, qword[rax]
        add rax, 16
        jmp kfar_LBB79_1
kfar_LBB79_3:
        pop rbp
        ret
scan_stop:
        push rbp
        mov rbp, rsp
        mov rsi, qword[scan+12344]
        test rsi, rsi
        js kfar_LBB80_2
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB80_2:
        mov rsi, qword[view]
        test rsi, rsi
        js kfar_LBB80_4
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB80_4:
        or qword[view], -1
        or qword[scan+12344], -1
        and dword[vf+4108], 0
        and dword[scan+12304], 0
        pop rbp
        ret
close_actions:
        mov rdi, qword[actions]
        test rdi, rdi
        je kfar_LBB81_2
        push rbp
        mov rbp, rsp
        call release_pool
        and qword[actions], 0
        call trim_names
        and dword[dialog], 0
        pop rbp
kfar_LBB81_2:
        ret
screen_media:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop r15
        lea r14, [parked]
        push 6
        pop rbx
kfar_LBB82_1:
        mov rax, qword[r14]
        test rax, rax
        je kfar_LBB82_10
        mov ecx, dword[rax + 24]
        cmp ecx, 18
        je kfar_LBB82_4
        mov rdx, qword[rax + 32]
        cmp rdx, qword[media_generation]
        je kfar_LBB82_4
        cmp ecx, 17
        jne kfar_LBB82_7
        mov rsi, qword[rax + 4240]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB82_7:
        mov eax, dword[screen_number]
        cmp eax, r15d
        jbe kfar_LBB82_9
        dec eax
        mov dword[screen_number], eax
kfar_LBB82_9:
        mov rdi, r14
        call screen_remove
        jmp kfar_LBB82_1
kfar_LBB82_4:
        add rax, 16
        inc r15d
        mov r14, rax
        jmp kfar_LBB82_1
kfar_LBB82_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp trim_names
file_search_tick:
        cmp dword[dialog], 18
        je kfar_LBB83_1
        mov rax, qword[view+8]
        jmp kfar_LBB83_3
kfar_LBB83_1:
        mov eax, dword[ed+16]
kfar_LBB83_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13, qword[vf+45096]
        add r13, 32768
        cmp rax, r13
        mov qword[rbp - 56], rax
        cmovb r13, rax
        mov ecx, dword[view+60]
kfar_LBB83_4:
        test ecx, ecx
        jne kfar_LBB83_5
        mov rdi, qword[vf+45096]
        cmp rdi, r13
        jae kfar_LBB83_7
        lea rsi, [rbp - 44]
        call file_glyph
        mov ecx, dword[view+60]
        test eax, eax
        je kfar_LBB83_8
        test ecx, ecx
        jne kfar_LBB83_8
        mov r15d, eax
        mov ebx, dword[vf+4096]
        mov r12d, dword[rbp - 44]
        test bl, 1
        je kfar_LBB83_16
        mov edi, r12d
        call fold_scalar
        mov r12d, eax
kfar_LBB83_16:
        mov r14, qword[vf+45096]
        test bl, 2
        je kfar_LBB83_21
        mov al, byte[vf+45088]
        mov ecx, r14d
        and ecx, 8191
        lea rdx, [vf]
        mov byte[rcx + rdx + 36896], al
        cmp r12d, -1
        je kfar_LBB83_18
        mov edi, r12d
        call file_separator
        test eax, eax
        setne al
        jmp kfar_LBB83_20
kfar_LBB83_18:
        xor eax, eax
kfar_LBB83_20:
        movzx eax, al
        mov dword[vf+45088], eax
kfar_LBB83_21:
        mov eax, r15d
        add r14, rax
        mov qword[vf+45096], r14
        mov edi, dword[vf+4116]
        mov esi, r12d
        call find_advance
        mov dword[vf+4116], eax
        xor ecx, ecx
        cmp eax, dword[vf+4112]
        jne kfar_LBB83_4
        dec eax
        mov edx, dword[vf+4124]
        mov r15, r14
        sub r15, rdx
        lea rdx, [vf]
        mov eax, dword[rdx + 4*rax + 20512]
        mov dword[vf+4116], eax
        test bl, 2
        je kfar_LBB83_26
        mov eax, r15d
        and eax, 8191
        lea rdx, [vf]
        cmp byte[rax + rdx + 36896], 0
        je kfar_LBB83_4
        mov rdi, r14
        call file_unit
        mov edi, eax
        call file_separator
        mov ecx, dword[view+60]
        test eax, eax
        je kfar_LBB83_4
        test ecx, ecx
        jne kfar_LBB83_8
kfar_LBB83_26:
        cmp dword[dialog], 18
        jne kfar_LBB83_28
        mov dword[ed+28], r15d
        mov eax, dword[vf+45096]
        mov dword[ed+88], eax
        or dword[ed+40], -1
        jmp kfar_LBB83_29
kfar_LBB83_5:
        push 1
        pop rcx
        jmp kfar_LBB83_8
kfar_LBB83_7:
        xor ecx, ecx
kfar_LBB83_8:
        mov rax, qword[rbp - 56]
        cmp qword[vf+45096], rax
        jae kfar_LBB83_10
        xor eax, eax
        test ecx, ecx
        je kfar_LBB83_30
kfar_LBB83_10:
        and dword[vf+4108], 0
        push 1
        pop rax
        test ecx, ecx
        jne kfar_LBB83_30
        lea rcx, [kfar_L_str_175]
        mov qword[status], rcx
        jmp kfar_LBB83_30
kfar_LBB83_28:
        mov qword[view+16], r15
        mov qword[view+32], r15
        mov rax, qword[vf+45096]
        mov qword[view+40], rax
        and dword[view+92], 0
kfar_LBB83_29:
        and dword[vf+4108], 0
        and qword[status], 0
        push 1
        pop rax
kfar_LBB83_30:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
zip_leave:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call zip_release
        call update_media
        test eax, eax
        jne kfar_LBB84_4
        cmp dword[arc+32812], 0
        je kfar_LBB84_4
        mov eax, dword[active]
        xor rax, 1
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        call refresh_pane
        mov rbx, qword[panes]
        lea rsi, [rbx + 1314872]
        mov rdi, rbx
        call compare_text
        test eax, eax
        jne kfar_LBB84_4
        mov eax, dword[active]
        imul rax, rax, 1314872
        add rbx, rax
        mov rdi, rbx
        call refresh_pane
kfar_LBB84_4:
        and qword[status], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
zip_forget:
        push rbp
        mov rbp, rsp
        call far_zip_forget
        mov eax, dword[arc+32828]
        lea rcx, [arc]
kfar_LBB85_1:
        test rax, rax
        je kfar_LBB85_3
        dec rax
        mov dword[arc+32828], eax
        mov edx, eax
        mov byte[rdx + rcx + 32840], 0
        jmp kfar_LBB85_1
kfar_LBB85_3:
        and dword[arc+32800], 0
        and dword[arc+32820], 0
        and dword[arc+32832], 0
        pop rbp
        ret
zip_release:
        push rbp
        mov rbp, rsp
        call zip_forget
        call far_zip_close
        and qword[arc], 0
        mov rax, qword[arc+36936]
        test rax, rax
        je kfar_LBB86_2
        mov rcx, qword[client_prefix]
        sub rcx, rax
        sub qword[frame], rax
        mov qword[client_prefix], rcx
        and qword[arc+36936], 0
        mov eax, dword[client_width]
        mov edx, dword[client_height]
        imul rdx, rax
        lea rdx, [rcx + 4*rdx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB86_2:
        and dword[dialog], 0
        pop rbp
        ret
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
        jne kfar_LBB87_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfar_LBB87_9
kfar_LBB87_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne kfar_LBB87_4
        push 1
        pop rdi
        call close_stream
        lea rax, [kfar_L_str_172]
        mov qword[status], rax
        mov eax, dword[dialog]
kfar_LBB87_4:
        cmp eax, 8
        jne kfar_LBB87_6
        call stop_info
kfar_LBB87_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
kfar_LBB87_7:
        cmp r13, 2629744
        je kfar_LBB87_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4116]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfar_LBB87_12
        mov esi, r12d
        and rax, rbx
        je kfar_LBB87_15
kfar_LBB87_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4124], 0
        je kfar_LBB87_16
        mov eax, dword[r14 + r13 + 4120]
        cmp byte[rax + r15], 0
        je kfar_LBB87_16
        mov esi, dword[r15 + 4116]
kfar_LBB87_15:
        mov rdi, r15
        call set_volume
kfar_LBB87_16:
        add r13, 1314872
        jmp kfar_LBB87_7
kfar_LBB87_8:
        push 1
        pop rax
kfar_LBB87_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
refresh_pane:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4100], 0
        je kfar_LBB88_2
        mov edx, dword[rdi + 4104]
        imul rax, rdx, 40
        mov rsi, qword[rdi + rax + 4184]
        pop rbp
        jmp reload_at
kfar_LBB88_2:
        pop rbp
        jmp load_pane
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfar_LBB89_2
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
kfar_LBB89_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfar_LBB89_6
        test ebx, ebx
        je kfar_LBB89_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfar_LBB89_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfar_LBB89_6:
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
kfar_LBB90_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfar_LBB90_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfar_LBB90_1
kfar_LBB90_3:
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
        je kfar_LBB91_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB91_2:
        and dword[rbx + 12], 0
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
        mov ecx, dword[r14 + 4100]
        xor eax, eax
kfar_LBB92_1:
        cmp eax, ecx
        je kfar_LBB92_7
        mov edx, eax
        imul rdx, rdx, 40
        mov rdx, qword[r14 + rdx + 4184]
        xor esi, esi
kfar_LBB92_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfar_LBB92_5
        inc esi
        cmp r8b, dil
        je kfar_LBB92_3
kfar_LBB92_5:
        cmp r8b, dil
        je kfar_LBB92_6
        inc eax
        jmp kfar_LBB92_1
kfar_LBB92_6:
        mov ebx, eax
kfar_LBB92_7:
        mov rdi, r14
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp move_selection
screen_remove:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rax + 16]
        mov qword[rdi], rcx
        dec dword[parked_count]
        mov rdi, rax
        pop rbp
        jmp release_pool
scan_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov esi, 4096
        call ft_length
        and eax, -4
        mov r12d, dword[scan+12312]
        add eax, r12d
        add eax, 8
        mov ecx, dword[scan+12324]
        add ecx, ebx
        shl ecx, 2
        mov edx, 1048576
        sub edx, ecx
        cmp eax, edx
        jbe kfar_LBB94_2
        mov dword[scan+12308], 1
        jmp kfar_LBB94_6
kfar_LBB94_2:
        mov r13, qword[transfer]
        mov dword[scan+12312], eax
        lea rdi, [r12 + r13]
        add rdi, 4
        and dword[rdi - 4], 0
        mov esi, 4096
        mov rdx, r15
        call copy_text
        test r14d, r14d
        je kfar_LBB94_4
        mov eax, dword[scan+12320]
        lea rcx, [rax + r13]
        test rax, rax
        lea rax, [scan+12316]
        cmovne rax, rcx
        mov dword[rax], r12d
        mov dword[scan+12320], r12d
kfar_LBB94_4:
        test ebx, ebx
        je kfar_LBB94_6
        mov eax, dword[scan+12324]
        lea ecx, [rax + 1]
        mov dword[scan+12324], ecx
        lea eax, [4*rax + 4]
        sub r13, rax
        mov dword[r13 + 1048576], r12d
kfar_LBB94_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        je kfar_LBB95_12
        cmp eax, r14d
        je kfar_LBB95_12
        cmp byte[rbx], 46
        jne kfar_LBB95_6
        cmp eax, 1
        je kfar_LBB95_12
        cmp eax, 2
        jne kfar_LBB95_6
        cmp byte[rbx + 1], 46
        je kfar_LBB95_12
kfar_LBB95_6:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
        xor ecx, ecx
kfar_LBB95_7:
        cmp rdx, rsi
        je kfar_LBB95_8
        movzx r8d, byte[rbx + rsi]
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfar_LBB95_11
        bt rdi, r9
        jb kfar_LBB95_12
kfar_LBB95_11:
        inc rsi
        cmp r8b, 31
        ja kfar_LBB95_7
        jmp kfar_LBB95_12
kfar_LBB95_8:
        mov ecx, eax
kfar_LBB95_12:
        mov eax, ecx
        pop rbx
        pop r14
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
        jb kfar_LBB96_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfar_LBB96_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfar_LBB96_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfar_LBB96_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfar_LBB96_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
match_mask:
        push rbp
        mov rbp, rsp
        mov rdx, rsi
        push -1
        pop rsi
kfar_LBB97_1:
        inc esi
        cmp byte[rdi + rsi], 0
        jne kfar_LBB97_1
        pop rbp
        jmp match_mask_range
detect_charset:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor edi, edi
        call read_at
        mov ebx, eax
        push 1
        pop rdi
        call read_at
        mov ecx, 254
        mov edx, ebx
        xor edx, ecx
        mov esi, 255
        mov edi, eax
        xor edi, esi
        xor r8d, r8d
        or edi, edx
        sete r8b
        mov dword[view+68], r8d
        xor ebx, esi
        xor eax, ecx
        or eax, ebx
        sete al
        or r8b, al
        movzx eax, r8b
        push 4
        pop rdi
        sub edi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp select_charset
select_charset:
        push rbp
        mov rbp, rsp
        mov dword[view+64], edi
        and qword[view+40], 0
        and dword[view+92], 0
        and dword[view+72], 0
        cmp edi, 3
        jne kfar_LBB99_5
        cmp dword[view+84], 0
        jne kfar_LBB99_5
        mov rax, qword[view+16]
        test al, 1
        je kfar_LBB99_5
        cmp rax, qword[view+8]
        jae kfar_LBB99_5
        inc rax
        mov qword[view+16], rax
kfar_LBB99_5:
        pop rbp
        ret
start_file_search:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[view+60], 0
        mov eax, dword[vf+4120]
        mov dword[vf+4124], eax
        cmp dword[dialog], 18
        jne kfar_LBB100_2
        and dword[ed+92], 0
        mov edi, dword[ed+28]
        call following
        mov ebx, eax
        mov qword[vf+45096], rbx
        and dword[ed+88], 0
        jmp kfar_LBB100_7
kfar_LBB100_2:
        cmp qword[view+40], 0
        je kfar_LBB100_4
        mov rax, qword[view+32]
        xor ecx, ecx
        cmp dword[view+64], 3
        sete cl
        lea rdi, [rcx + rax]
        inc rdi
        jmp kfar_LBB100_5
kfar_LBB100_4:
        mov rdi, qword[view+16]
kfar_LBB100_5:
        call text_start
        and qword[view+40], 0
        mov rbx, rax
        mov qword[vf+45096], rax
        mov eax, dword[view+64]
        cmp eax, 2
        ja kfar_LBB100_9
        mov eax, dword[vf+4112]
        mov dword[vf+4124], eax
        jmp kfar_LBB100_7
kfar_LBB100_9:
        cmp eax, 3
        jne kfar_LBB100_7
        mov eax, dword[vf+4112]
        lea ecx, [rax + rax]
        mov dword[vf+4124], ecx
        xor edx, edx
        lea rsi, [vf]
kfar_LBB100_11:
        cmp rax, rdx
        je kfar_LBB100_7
        cmp dword[rsi + 4*rdx + 4128], 65536
        jb kfar_LBB100_14
        add ecx, 2
        mov dword[vf+4124], ecx
kfar_LBB100_14:
        inc rdx
        jmp kfar_LBB100_11
kfar_LBB100_7:
        mov dword[vf+4108], 1
        and dword[vf+4116], 0
        lea rax, [kfar_L_str_174]
        mov qword[status], rax
        xor edi, edi
        call text_start
        cmp rbx, rax
        jbe kfar_LBB100_8
        cmp dword[dialog], 18
        setne al
        cmp dword[view+64], 3
        sete cl
        and cl, al
        movzx edi, cl
        not rdi
        add rdi, qword[vf+45096]
        call file_unit
        mov edi, eax
        call file_separator
        jmp kfar_LBB100_16
kfar_LBB100_8:
        push 1
        pop rax
kfar_LBB100_16:
        mov dword[vf+45088], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
match_mask_range:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r12, rdx
        mov r14, rdi
        mov eax, esi
        add rax, rdi
        mov qword[rbp - 96], rax
        xor eax, eax
        mov qword[rbp - 56], rax
        mov rdx, 576478344489467905
        mov dword[rbp - 44], 0
        mov r15, r12
        mov qword[rbp - 72], rdi
kfar_LBB101_1:
        xor eax, eax
kfar_LBB101_2:
        movzx ecx, byte[r15]
        cmp rcx, 59
        ja kfar_LBB101_3
        bt rdx, rcx
        jb kfar_LBB101_6
kfar_LBB101_3:
        cmp ecx, 124
        je kfar_LBB101_6
        inc r15
        dec rax
        jmp kfar_LBB101_2
kfar_LBB101_6:
        mov qword[rbp - 104], rcx
        test rax, rax
        mov qword[rbp - 80], r15
        je kfar_LBB101_22
        xor ebx, ebx
        xor eax, eax
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 96]
        mov qword[rbp - 120], r12
kfar_LBB101_8:
        mov qword[rbp - 88], rbx
        mov rbx, rax
kfar_LBB101_9:
        cmp rbx, r14
        jbe kfar_LBB101_41
        cmp r15, r12
        jbe kfar_LBB101_13
        cmp byte[r15 - 1], 42
        je kfar_LBB101_12
kfar_LBB101_13:
        mov rdi, r14
        mov rsi, rbx
        call previous
        mov r13, rax
        mov rdi, rax
        mov rsi, rbx
        call scalar
        mov dword[rbp - 48], eax
        cmp r15, r12
        jbe kfar_LBB101_38
        cmp byte[r15 - 1], 93
        jne kfar_LBB101_34
        mov qword[rbp - 112], r13
        lea r13, [r15 - 1]
        mov rax, r12
        sub rax, r15
        xor edx, edx
        push 1
        pop r14
kfar_LBB101_16:
        lea rcx, [r15 + rdx]
        dec rcx
        cmp rcx, r12
        jbe kfar_LBB101_17
        lea rcx, [rdx - 1]
        cmp byte[r15 + rdx - 2], 91
        mov rdx, rcx
        jne kfar_LBB101_16
        add r15, rcx
        jmp kfar_LBB101_20
kfar_LBB101_34:
        mov rdi, r12
        mov rsi, r15
        call previous
        mov rbx, rax
        mov al, 1
        cmp byte[rbx], 63
        je kfar_LBB101_36
        mov rdi, rbx
        mov rsi, r15
        call scalar
        cmp eax, dword[rbp - 48]
        sete al
kfar_LBB101_36:
        movzx r12d, al
        mov r15, rbx
        jmp kfar_LBB101_37
kfar_LBB101_17:
        mov rcx, rax
        mov r15, r12
kfar_LBB101_20:
        cmp rcx, -1
        je kfar_LBB101_21
        cmp r15, r12
        je kfar_LBB101_21
        xor r12d, r12d
kfar_LBB101_27:
        cmp r13, r15
        jbe kfar_LBB101_33
        mov rdi, r15
        mov rsi, r13
        call previous
        mov rbx, rax
        mov rdi, rax
        mov rsi, r13
        call scalar
        mov r13d, eax
        mov rax, rbx
        sub rax, r15
        cmp rax, 2
        jl kfar_LBB101_29
        cmp byte[rbx - 1], 45
        mov eax, r13d
        jne kfar_LBB101_32
        dec rbx
        mov rdi, r15
        mov rsi, rbx
        call previous
        mov r14, rax
        mov rdi, rax
        mov rsi, rbx
        call scalar
        mov rbx, r14
        push 1
        pop r14
        jmp kfar_LBB101_32
kfar_LBB101_29:
        mov eax, r13d
kfar_LBB101_32:
        mov edx, dword[rbp - 48]
        cmp edx, r13d
        mov ecx, r14d
        cmova ecx, r12d
        cmp eax, edx
        cmovbe r12d, ecx
        mov r13, rbx
        jmp kfar_LBB101_27
kfar_LBB101_33:
        dec r15
        mov r14, qword[rbp - 72]
        mov r13, qword[rbp - 112]
kfar_LBB101_37:
        mov rbx, r13
        test r12d, r12d
        mov r12, qword[rbp - 120]
        jne kfar_LBB101_9
kfar_LBB101_38:
        cmp qword[rbp - 64], 0
        je kfar_LBB101_22
        mov rsi, qword[rbp - 88]
        cmp rsi, r14
        je kfar_LBB101_22
        mov rdi, r14
        call previous
        mov rbx, rax
        mov r15, qword[rbp - 64]
        mov qword[rbp - 88], rax
        jmp kfar_LBB101_9
kfar_LBB101_12:
        dec r15
        mov qword[rbp - 64], r15
        mov rax, rbx
        cmp r15, r12
        jne kfar_LBB101_8
        jmp kfar_LBB101_44
kfar_LBB101_41:
        mov rax, r15
        cmp r15, r12
        jbe kfar_LBB101_43
        lea r15, [rax - 1]
        cmp byte[rax - 1], 42
        je kfar_LBB101_41
kfar_LBB101_43:
        cmp rax, r12
        jne kfar_LBB101_22
kfar_LBB101_44:
        push 1
        pop rax
        mov qword[rbp - 56], rax
        cmp dword[rbp - 44], 0
        je kfar_LBB101_22
        jmp kfar_LBB101_45
kfar_LBB101_21:
        mov r14, qword[rbp - 72]
kfar_LBB101_22:
        mov rax, qword[rbp - 104]
        cmp eax, 124
        je kfar_LBB101_47
        test eax, eax
        mov rdx, 576478344489467905
        mov r15, qword[rbp - 80]
        jne kfar_LBB101_49
        jmp kfar_LBB101_24
kfar_LBB101_47:
        xor eax, eax
        cmp dword[rbp - 56], 0
        mov rdx, 576478344489467905
        mov r15, qword[rbp - 80]
        je kfar_LBB101_46
        cmp dword[rbp - 44], 0
        push 1
        pop rcx
        mov dword[rbp - 44], ecx
        jne kfar_LBB101_46
kfar_LBB101_49:
        inc r15
        mov r12, r15
        jmp kfar_LBB101_1
kfar_LBB101_24:
        mov rax, qword[rbp - 56]
        jmp kfar_LBB101_46
kfar_LBB101_45:
        xor eax, eax
kfar_LBB101_46:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scalar:
        push rbp
        mov rbp, rsp
        call raw_scalar
        mov edi, eax
        pop rbp
        jmp fold_scalar
fold_scalar:
        push rbp
        mov rbp, rsp
        lea eax, [rdi + 32]
        cmp edi, 127
        ja kfar_LBB103_2
        lea ecx, [rdi - 65]
        cmp ecx, 26
        cmovae eax, edi
        jmp kfar_LBB103_3
kfar_LBB103_2:
        cmp edi, 1025
        mov ecx, 1105
        cmovne ecx, edi
        lea edx, [rdi - 1040]
        cmp edx, 32
        cmovae eax, ecx
kfar_LBB103_3:
        pop rbp
        ret
file_separator:
        push rbp
        mov rbp, rsp
        cmp edi, 33
        jge kfar_LBB104_2
        push 1
        pop rax
kfar_LBB104_6:
        pop rbp
        ret
kfar_LBB104_2:
        xor eax, eax
        cmp edi, 127
        ja kfar_LBB104_6
        lea ecx, [rdi - 48]
        cmp ecx, 10
        jb kfar_LBB104_6
        lea ecx, [rdi - 65]
        lea edx, [rdi + 32]
        cmp ecx, 26
        cmovae edx, edi
        add edx, -97
        cmp edx, 26
        jb kfar_LBB104_6
        xor eax, eax
        cmp edi, 95
        setne al
        jmp kfar_LBB104_6
find_advance:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [vf]
kfar_LBB105_1:
        test eax, eax
        je kfar_LBB105_2
        mov edx, eax
        cmp dword[rcx + 4*rdx + 4128], esi
        je kfar_LBB105_4
        dec eax
        mov eax, dword[rcx + 4*rax + 20512]
        jmp kfar_LBB105_1
kfar_LBB105_2:
        mov ecx, dword[vf+4128]
        jmp kfar_LBB105_5
kfar_LBB105_4:
        mov ecx, esi
kfar_LBB105_5:
        xor edx, edx
        cmp ecx, esi
        sete dl
        add eax, edx
        pop rbp
        ret
screen_switch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        call screen_active
        mov byte[menu_open], 0
        cmp eax, ebx
        je kfar_LBB106_1
        mov r14d, eax
        mov r15d, dword[dialog]
        cmp r15d, 18
        jne kfar_LBB106_6
        test ebx, ebx
        je kfar_LBB106_6
        mov rax, qword[media_generation]
        cmp qword[ed+72], rax
        je kfar_LBB106_6
        cmp r14d, ebx
        mov edi, ebx
        sbb edi, 0
        call screen_link
        mov rax, qword[rax]
        cmp dword[rax + 24], 18
        jne kfar_LBB106_16
kfar_LBB106_6:
        cmp r15d, 18
        sete r13b
        cmp dword[ed+56], 0
        setne r12b
        test r14d, r14d
        je kfar_LBB106_23
        mov byte[rbp - 41], r12b
        mov r12b, 1
        cmp r15d, 21
        je kfar_LBB106_10
        cmp r15d, 17
        sete al
        cmp dword[view+48], 0
        setne r12b
        and r12b, al
        cmp r15d, 18
        jne kfar_LBB106_10
        mov edi, dword[ed+24]
        add edi, dword[ed+16]
        jmp kfar_LBB106_11
kfar_LBB106_10:
        mov eax, dword[scan+12324]
        shl eax, 2
        add eax, dword[scan+12312]
        xor edi, edi
        test r12b, 1
        cmovne edi, eax
kfar_LBB106_11:
        add edi, 20784
        call scratch_blocks
        test rax, rax
        je kfar_LBB106_15
        mov r15, rax
        mov eax, dword[dialog]
        mov dword[r15 + 24], eax
        mov rax, qword[media_generation]
        mov qword[r15 + 32], rax
        lea rdi, [r15 + 40]
        lea rdx, [source_path]
        mov esi, 4096
        call copy_text
        mov eax, dword[dialog]
        cmp eax, 17
        je kfar_LBB106_18
        cmp eax, 18
        jne kfar_LBB106_19
        mov edi, dword[ed+16]
        call gap_at
        lea rdi, [r15 + 4136]
        push 13
        pop rcx
        lea rsi, [ed]
        rep movsq
        lea rdi, [r15 + 20784]
        mov rsi, qword[ed]
        mov edx, dword[ed+16]
        call memcpy
        mov eax, dword[ed+16]
        lea rdi, [r15 + rax]
        add rdi, 20784
        mov rsi, qword[ed+8]
        mov edx, dword[ed+24]
        call memcpy
        jmp kfar_LBB106_19
kfar_LBB106_15:
        lea rax, [kfar_L_str_177]
        jmp kfar_LBB106_17
kfar_LBB106_16:
        lea rax, [kfar_L_str_176]
kfar_LBB106_17:
        mov qword[status], rax
        jmp kfar_LBB106_1
kfar_LBB106_18:
        lea rdi, [r15 + 4240]
        lea rsi, [view]
        mov edx, 4192
        call memcpy
        or qword[view], -1
kfar_LBB106_19:
        test r12b, 1
        je kfar_LBB106_22
        mov eax, dword[active]
        mov dword[r15 + 28], eax
        lea rdi, [r15 + 8432]
        lea rsi, [scan]
        mov edx, 12352
        call memcpy
        mov r12, r15
        add r12, 20784
        mov rsi, qword[transfer]
        mov edx, dword[scan+12312]
        mov rdi, r12
        call memcpy
        mov edx, dword[scan+12324]
        test edx, edx
        je kfar_LBB106_22
        mov eax, dword[scan+12312]
        add r12, rax
        mov rsi, qword[transfer]
        shl edx, 2
        sub rsi, rdx
        add rsi, 1048576
        mov rdi, r12
        call memcpy
kfar_LBB106_22:
        mov edi, r14d
        call screen_link
        mov rcx, qword[rax]
        mov qword[r15 + 16], rcx
        mov qword[rax], r15
        inc dword[parked_count]
        mov r12b, byte[rbp - 41]
kfar_LBB106_23:
        mov edi, ebx
        call screen_resume
        and qword[last_click], 0
        test ebx, ebx
        jne kfar_LBB106_1
        test r14d, r14d
        je kfar_LBB106_1
        call update_media
        test eax, eax
        je kfar_LBB106_27
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp screen_media
kfar_LBB106_27:
        and r13b, r12b
        je kfar_LBB106_1
        mov rdi, qword[panes]
        call refresh_pane
        mov edi, 1314872
        add rdi, qword[panes]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp refresh_pane
kfar_LBB106_1:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
screen_resume:
        mov dword[screen_number], edi
        and qword[status], 0
        and dword[dialog], 0
        test edi, edi
        je kfar_LBB107_15
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call screen_link
        mov rbx, rax
        mov r14, qword[rax]
        mov r15d, dword[r14 + 24]
        mov dword[dialog], r15d
        lea rdx, [r14 + 40]
        lea rdi, [source_path]
        mov esi, 4096
        call copy_text
        cmp r15d, 17
        je kfar_LBB107_7
        cmp r15d, 18
        jne kfar_LBB107_9
        lea rsi, [r14 + 4136]
        lea rdi, [ed]
        push 13
        pop rcx
        rep movsq
        mov rdi, qword[ed]
        lea rsi, [r14 + 20784]
        mov edx, dword[ed+16]
        call memcpy
        mov rdi, qword[ed+8]
        mov eax, dword[ed+16]
        lea rsi, [r14 + rax]
        add rsi, 20784
        mov edx, dword[ed+24]
        call memcpy
        mov rax, qword[ed+72]
        cmp rax, qword[media_generation]
        jne kfar_LBB107_4
        cmp dword[ed+64], 0
        jne kfar_LBB107_6
        jmp kfar_LBB107_8
kfar_LBB107_15:
        ret
kfar_LBB107_7:
        lea rsi, [r14 + 4240]
        lea rdi, [view]
        mov edx, 4192
        call memcpy
        jmp kfar_LBB107_8
kfar_LBB107_4:
        mov dword[ed+64], 1
kfar_LBB107_6:
        lea rax, [kfar_L_str_173]
        mov qword[status], rax
kfar_LBB107_8:
        mov r15d, dword[dialog]
kfar_LBB107_9:
        cmp r15d, 21
        je kfar_LBB107_12
        cmp r15d, 17
        jne kfar_LBB107_14
        cmp dword[view+48], 0
        je kfar_LBB107_14
kfar_LBB107_12:
        mov eax, dword[r14 + 28]
        mov dword[active], eax
        lea rsi, [r14 + 8432]
        lea rdi, [scan]
        mov edx, 12352
        call memcpy
        mov rdi, qword[transfer]
        add r14, 20784
        mov edx, dword[scan+12312]
        mov rsi, r14
        call memcpy
        mov edx, dword[scan+12324]
        test edx, edx
        je kfar_LBB107_14
        mov rdi, qword[transfer]
        shl edx, 2
        sub rdi, rdx
        add rdi, 1048576
        mov eax, dword[scan+12312]
        add r14, rax
        mov rsi, r14
        call memcpy
kfar_LBB107_14:
        mov rdi, rbx
        call screen_remove
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp trim_names
scratch_blocks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        add edi, 65535
        shr edi, 16
        mov ecx, dword[name_blocks]
        xor eax, eax
        lea r14, [name_owner]
        xor ebx, ebx
kfar_LBB108_1:
        cmp rax, 1024
        je kfar_LBB108_2
        mov r15, rax
        cmp rax, rcx
        jae kfar_LBB108_9
        cmp qword[r14 + 8*r15], 0
        jne kfar_LBB108_6
        mov eax, r15d
        sub eax, ebx
        inc eax
        cmp eax, edi
        jae kfar_LBB108_11
        inc r15
        mov rax, r15
        jmp kfar_LBB108_1
kfar_LBB108_9:
        lea rax, [r15 + 1]
        mov edx, r15d
        sub edx, ebx
        inc edx
        cmp edx, edi
        jb kfar_LBB108_1
        jmp kfar_LBB108_10
kfar_LBB108_6:
        inc r15
        mov rax, r15
        mov ebx, r15d
        jmp kfar_LBB108_1
kfar_LBB108_10:
        mov edi, eax
        call resize_names
        test eax, eax
        je kfar_LBB108_2
kfar_LBB108_11:
        mov eax, ebx
        shl ebx, 16
        add rbx, qword[name_base]
        mov ecx, r15d
        lea rdx, [r14 + 8*rax]
kfar_LBB108_12:
        cmp rax, rcx
        ja kfar_LBB108_3
        mov qword[rdx], rbx
        inc rax
        add rdx, 8
        jmp kfar_LBB108_12
kfar_LBB108_2:
        xor ebx, ebx
kfar_LBB108_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
gap_at:
        push rbp
        mov rbp, rsp
        mov eax, 524288
        sub eax, dword[ed+16]
kfar_LBB109_1:
        mov ecx, dword[ed+20]
        cmp ecx, edi
        jbe kfar_LBB109_3
        lea edx, [rcx - 1]
        mov dword[ed+20], edx
        mov rsi, qword[ed]
        mov dl, byte[rsi + rdx]
        add ecx, eax
        dec ecx
        mov byte[rsi + rcx], dl
        jmp kfar_LBB109_1
kfar_LBB109_4:
        mov rdx, qword[ed]
        lea esi, [rcx + rax]
        mov sil, byte[rdx + rsi]
        mov ecx, ecx
        mov byte[rdx + rcx], sil
        mov ecx, dword[ed+20]
        inc ecx
        mov dword[ed+20], ecx
kfar_LBB109_3:
        cmp ecx, edi
        jb kfar_LBB109_4
        pop rbp
        ret
        align 16
kfar_LCPI110_0:
        dd 0
        dd 4
        dd 0
        dd 0
scan_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        cmp dword[dialog], 20
        jne kfar_LBB110_9
        cmp ebx, 336
        je kfar_LBB110_22
        cmp ebx, 15
        je kfar_LBB110_22
        cmp ebx, 60
        je kfar_LBB110_35
        cmp ebx, 61
        je kfar_LBB110_26
        cmp ebx, 66
        je kfar_LBB110_27
        cmp ebx, 328
        je kfar_LBB110_22
        cmp ebx, 1
        jne kfar_LBB110_28
        and dword[dialog], 0
        jmp kfar_LBB110_52
kfar_LBB110_9:
        cmp ebx, 337
        je kfar_LBB110_38
        cmp ebx, 28
        je kfar_LBB110_23
        cmp ebx, 61
        je kfar_LBB110_23
        cmp ebx, 65
        je kfar_LBB110_37
        cmp ebx, 284
        je kfar_LBB110_23
        cmp ebx, 327
        je kfar_LBB110_25
        cmp ebx, 328
        je kfar_LBB110_24
        cmp ebx, 329
        je kfar_LBB110_36
        cmp ebx, 335
        je kfar_LBB110_25
        cmp ebx, 336
        je kfar_LBB110_24
        cmp ebx, 1
        jne kfar_LBB110_52
        cmp dword[scan+12304], 0
        je kfar_LBB110_47
        call scan_stop
        lea rax, [kfar_L_str_185]
        mov qword[status], rax
        jmp kfar_LBB110_52
kfar_LBB110_22:
        mov edi, dword[scan+12300]
        xor edi, 1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp scan_field
kfar_LBB110_23:
        xor edi, edi
        cmp ebx, 61
        sete dil
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp scan_goto
kfar_LBB110_24:
        xor eax, eax
        cmp ebx, 328
        setne al
        lea edi, [2*rax - 1]
        jmp kfar_LBB110_41
kfar_LBB110_25:
        mov eax, dword[scan+12324]
        mov edi, eax
        neg edi
        cmp ebx, 327
        cmovne edi, eax
        jmp kfar_LBB110_41
kfar_LBB110_26:
        xor byte[vf+4100], 2
        jmp kfar_LBB110_52
kfar_LBB110_27:
        mov eax, dword[scan+12296]
        inc eax
        and eax, 3
        mov dword[scan+12296], eax
        jmp kfar_LBB110_52
kfar_LBB110_28:
        mov eax, ebx
        and eax, -257
        cmp eax, 28
        jne kfar_LBB110_42
        push 1
        pop rdi
        call scan_field
        cmp byte[scan], 0
        je kfar_LBB110_48
        call valid_query
        test eax, eax
        je kfar_LBB110_49
        call ft_allocate
        test eax, eax
        je kfar_LBB110_50
        cmp byte[prompt], 0
        je kfar_LBB110_34
        call compile_query
kfar_LBB110_34:
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 1314872
        lea rdi, [rax + rcx]
        mov rax, qword[rax + rcx + 4116]
        mov qword[scan+12288], rax
        and dword[scan+12332], 0
        and qword[scan+12324], 0
        movaps xmm0, dqword[kfar_LCPI110_0]
        movups dqword[scan+12308], xmm0
        or qword[scan+12344], -1
        push 1
        pop rsi
        xor edx, edx
        call scan_add
        mov dword[scan+12304], 1
        mov dword[dialog], 21
        jmp kfar_LBB110_52
kfar_LBB110_35:
        xor byte[vf+4100], 1
        jmp kfar_LBB110_52
kfar_LBB110_36:
        push -16
        jmp kfar_LBB110_39
kfar_LBB110_37:
        call scan_stop
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp scan_query
kfar_LBB110_38:
        push 16
kfar_LBB110_39:
        pop rcx
        mov eax, dword[client_height]
        add eax, -80
        cdq
        idiv ecx
        mov edi, eax
kfar_LBB110_41:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp scan_move
kfar_LBB110_42:
        mov r15d, edx
        mov r14d, esi
        test r15b, 4
        je kfar_LBB110_44
        mov edi, ebx
        call name_shortcut
        test eax, eax
        jne kfar_LBB110_52
kfar_LBB110_44:
        test r15b, 3
        je kfar_LBB110_46
        push 1
        pop rsi
        mov edi, ebx
        call move_editor
        test eax, eax
        jne kfar_LBB110_52
kfar_LBB110_46:
        mov edi, ebx
        mov esi, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp edit_name
kfar_LBB110_47:
        and dword[dialog], 0
        and qword[status], 0
        jmp kfar_LBB110_52
kfar_LBB110_48:
        xor edi, edi
        call scan_field
        lea rax, [kfar_L_str_186]
        jmp kfar_LBB110_51
kfar_LBB110_49:
        lea rax, [kfar_L_str_187]
        jmp kfar_LBB110_51
kfar_LBB110_50:
        lea rax, [kfar_L_str_188]
kfar_LBB110_51:
        mov qword[edit_error], rax
kfar_LBB110_52:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
kfar_LCPI111_0:
        dd 0
        dd 1
        dd 0
        dd 0
zip_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, edi
        cmp dword[arc+32800], 0
        je kfar_LBB111_3
        cmp ebx, 1
        jne kfar_LBB111_6
        call zip_forget
        lea rax, [kfar_L_str_194]
kfar_LBB111_66:
        mov qword[status], rax
        jmp kfar_LBB111_6
kfar_LBB111_3:
        mov eax, esi
        and qword[status], 0
        mov ecx, dword[arc+32836]
        test ecx, ecx
        je kfar_LBB111_7
        cmp ebx, 1
        jne kfar_LBB111_10
kfar_LBB111_5:
        and dword[arc+32836], 0
kfar_LBB111_6:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB111_7:
        cmp dword[arc+32796], 0
        je kfar_LBB111_17
        cmp ebx, 1
        jne kfar_LBB111_30
        call zip_forget
        and dword[arc+32796], 0
        jmp kfar_LBB111_6
kfar_LBB111_10:
        mov esi, ebx
        and esi, -257
        cmp esi, 28
        jne kfar_LBB111_16
        mov r14d, dword[arc+32792]
        add r14, qword[arc]
        mov r15d, dword[arc+32780]
        xor r12d, r12d
        cmp ecx, 15
        sete r12b
        shl r15, 4
        xor r13d, r13d
        lea rbx, [arc]
kfar_LBB111_12:
        cmp r15, r13
        je kfar_LBB111_5
        mov rsi, qword[r13 + rbx + 8]
        mov eax, esi
        imul rax, rax, 8232
        lea rdi, [r14 + rax]
        add rdi, 4129
        shr rsi, 32
        lea rdx, [prompt]
        call match_mask_range
        test eax, eax
        je kfar_LBB111_15
        mov dword[r13 + rbx + 20], r12d
kfar_LBB111_15:
        add r13, 16
        jmp kfar_LBB111_12
kfar_LBB111_16:
        mov edi, ebx
        mov esi, edx
        mov edx, eax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_mask
kfar_LBB111_17:
        cmp ebx, 68
        je kfar_LBB111_42
        cmp ebx, 14
        je kfar_LBB111_38
        cmp ebx, 1
        je kfar_LBB111_42
        mov edi, dword[arc+32780]
        test rdi, rdi
        je kfar_LBB111_6
        mov ecx, dword[arc+32784]
        lea r14, [arc]
        shl rcx, 4
        cmp ebx, 28
        je kfar_LBB111_63
        cmp ebx, 284
        je kfar_LBB111_63
        cmp ebx, 327
        je kfar_LBB111_62
        cmp ebx, 328
        je kfar_LBB111_29
        cmp ebx, 329
        je kfar_LBB111_69
        cmp ebx, 335
        je kfar_LBB111_62
        cmp ebx, 337
        je kfar_LBB111_70
        cmp ebx, 336
        jne kfar_LBB111_67
kfar_LBB111_29:
        xor eax, eax
        cmp ebx, 328
        setne al
        lea edi, [2*rax - 1]
        jmp kfar_LBB111_73
kfar_LBB111_30:
        mov ecx, ebx
        and ecx, -257
        cmp ecx, 28
        jne kfar_LBB111_32
        movaps xmm0, dqword[kfar_LCPI111_0]
        movups dqword[arc+32796], xmm0
        mov eax, dword[arc+32816]
        mov dword[arc+32820], eax
        jmp kfar_LBB111_6
kfar_LBB111_32:
        mov ecx, dword[arc+32816]
        mov r14d, dword[arc+32828]
        cmp ebx, 14
        jne kfar_LBB111_43
        test ecx, ecx
        je kfar_LBB111_43
        test r14d, r14d
        je kfar_LBB111_43
        lea r15, [arc]
        lea rsi, [r14 + r15]
        add rsi, 32840
        lea rbx, [arc+32840]
        mov rdi, rbx
        call previous
        sub eax, ebx
kfar_LBB111_36:
        cmp r14, rax
        jbe kfar_LBB111_51
        dec r14
        mov dword[arc+32828], r14d
        mov ecx, r14d
        mov byte[rcx + r15 + 32840], 0
        jmp kfar_LBB111_36
kfar_LBB111_38:
        mov eax, dword[arc+32792]
        test eax, eax
        je kfar_LBB111_42
        lea ebx, [rax - 1]
        lea r14, [arc]
        mov rdx, rbx
        mov rcx, rbx
kfar_LBB111_40:
        sub rcx, 1
        jb kfar_LBB111_52
        dec eax
        cmp byte[rdx + r14 + 36943], 47
        mov rdx, rcx
        jne kfar_LBB111_40
        jmp kfar_LBB111_53
kfar_LBB111_42:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp zip_leave
kfar_LBB111_43:
        test ecx, ecx
        je kfar_LBB111_6
        lea ecx, [rdx - 57344]
        cmp ecx, -2049
        ja kfar_LBB111_6
        cmp edx, 1114111
        ja kfar_LBB111_6
        cmp edx, 127
        je kfar_LBB111_6
        and eax, 12
        jne kfar_LBB111_6
        cmp edx, 32
        jb kfar_LBB111_6
        lea rdi, [rbp - 68]
        mov esi, edx
        call encode_scalar
        mov ebx, eax
        lea eax, [rbx + r14]
        cmp eax, 4095
        ja kfar_LBB111_6
        lea r15, [arc]
        lea rdi, [r14 + r15]
        add rdi, 32840
        mov edx, ebx
        lea rsi, [rbp - 68]
        call memcpy
        mov eax, dword[arc+32828]
        add eax, ebx
        mov dword[arc+32828], eax
        mov byte[rax + r15 + 32840], 0
        inc dword[arc+32832]
        jmp kfar_LBB111_6
kfar_LBB111_51:
        dec dword[arc+32832]
        jmp kfar_LBB111_6
kfar_LBB111_52:
        xor eax, eax
kfar_LBB111_53:
        mov dword[arc+32792], eax
        call zip_list
        mov r13d, dword[arc+32780]
        mov eax, dword[arc+32792]
        sub ebx, eax
        mov r12, qword[arc]
        add r12, rax
        mov qword[rbp - 48], rax
        add rax, r14
        add rax, 36944
        mov qword[rbp - 56], rax
        lea r15, [arc+16]
        xor r14d, r14d
kfar_LBB111_54:
        cmp r13, r14
        je kfar_LBB111_59
        cmp dword[r15], 0
        je kfar_LBB111_58
        mov rax, qword[r15 - 8]
        mov rcx, rax
        shr rcx, 32
        cmp ebx, ecx
        jne kfar_LBB111_58
        mov eax, eax
        imul rax, rax, 8232
        lea rdi, [r12 + rax]
        add rdi, 4129
        mov rsi, qword[rbp - 56]
        mov edx, ebx
        call zip_prefix
        test eax, eax
        jne kfar_LBB111_60
kfar_LBB111_58:
        inc r14
        add r15, 16
        jmp kfar_LBB111_54
kfar_LBB111_59:
        mov rcx, qword[rbp - 48]
        jmp kfar_LBB111_61
kfar_LBB111_60:
        mov edi, r14d
        call zip_move
        mov ecx, dword[arc+32792]
kfar_LBB111_61:
        lea rax, [arc]
        mov byte[rcx + rax + 36944], 0
        jmp kfar_LBB111_6
kfar_LBB111_62:
        xor edi, edi
        cmp ebx, 327
        setne dil
        shl edi, 12
        add edi, -2048
        jmp kfar_LBB111_73
kfar_LBB111_63:
        cmp dword[rcx + r14 + 16], 0
        je kfar_LBB111_67
        mov eax, dword[arc+32792]
        mov edx, dword[rcx + r14 + 12]
        lea esi, [rax + rdx]
        add esi, -4095
        cmp esi, -4097
        ja kfar_LBB111_76
        lea rax, [kfar_L_str_195]
        jmp kfar_LBB111_66
kfar_LBB111_67:
        mov edx, ebx
        and edx, -257
        cmp edx, 82
        jne kfar_LBB111_74
        xor byte[rcx + r14 + 20], 1
        push 1
        pop rdi
        jmp kfar_LBB111_73
kfar_LBB111_69:
        push -16
        jmp kfar_LBB111_71
kfar_LBB111_70:
        push 16
kfar_LBB111_71:
        pop rcx
        mov eax, dword[client_height]
        add eax, -96
        cdq
        idiv ecx
        mov edi, eax
kfar_LBB111_73:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp zip_move
kfar_LBB111_74:
        mov ecx, ebx
        or ecx, 4
        cmp ecx, 78
        jne kfar_LBB111_77
        lea rdi, [kfar_L_str_40]
        xor esi, esi
        call begin_edit
        xor eax, eax
        cmp ebx, 78
        setne al
        add eax, 15
        mov dword[arc+32836], eax
        jmp kfar_LBB111_6
kfar_LBB111_76:
        lea rbx, [rcx + r14]
        add rbx, 8
        lea rdi, [rax + r14]
        add rdi, 36944
        mov ecx, dword[rbx]
        imul rcx, rcx, 8232
        add rcx, qword[arc]
        lea rsi, [rax + rcx]
        add rsi, 4129
        call memcpy
        mov eax, dword[rbx + 4]
        mov ecx, dword[arc+32792]
        lea edx, [rcx + rax]
        add eax, ecx
        inc eax
        mov dword[arc+32792], eax
        mov byte[rdx + r14 + 36944], 47
        mov byte[rax + r14 + 36944], 0
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp zip_list
kfar_LBB111_77:
        cmp edx, 55
        je kfar_LBB111_80
        cmp ebx, 30
        jne kfar_LBB111_85
        and eax, 4
        je kfar_LBB111_85
kfar_LBB111_80:
        movzx eax, bl
        shl rdi, 4
        xor ecx, ecx
        push 1
        pop rdx
kfar_LBB111_81:
        cmp rdi, rcx
        je kfar_LBB111_6
        mov esi, edx
        cmp eax, 55
        jne kfar_LBB111_84
        xor esi, esi
        cmp dword[rcx + r14 + 20], 0
        sete sil
kfar_LBB111_84:
        mov dword[rcx + r14 + 20], esi
        add rcx, 16
        jmp kfar_LBB111_81
kfar_LBB111_85:
        cmp ebx, 28
        je kfar_LBB111_88
        cmp ebx, 284
        je kfar_LBB111_88
        cmp ebx, 63
        jne kfar_LBB111_6
kfar_LBB111_88:
        mov qword[rbp - 48], rdi
        mov rax, rdi
        shl rax, 4
        xor ecx, ecx
        xor edx, edx
kfar_LBB111_89:
        cmp rax, rcx
        je kfar_LBB111_91
        add edx, dword[rcx + r14 + 20]
        add rcx, 16
        jmp kfar_LBB111_89
kfar_LBB111_91:
        mov dword[rbp - 64], edx
        mov ecx, dword[arc+32776]
        mov rax, qword[arc]
        mov qword[rbp - 104], rcx
        imul rdx, rcx, 8232
        xor ecx, ecx
kfar_LBB111_92:
        cmp rdx, rcx
        je kfar_LBB111_94
        mov byte[rax + rcx + 27], 0
        add rcx, 8232
        jmp kfar_LBB111_92
kfar_LBB111_94:
        mov qword[rbp - 88], rdx
        mov eax, dword[arc+32784]
        mov qword[rbp - 112], rax
        mov rax, qword[arc]
        mov ecx, dword[arc+32792]
        mov dword[rbp - 60], ecx
        mov qword[rbp - 80], rax
        add rax, 4129
        mov qword[rbp - 96], rax
        xor edi, edi
kfar_LBB111_95:
        cmp rdi, qword[rbp - 48]
        lea rsi, [arc]
        je kfar_LBB111_111
        mov rdx, rdi
        shl rdx, 4
        mov eax, dword[rdx + rsi + 8]
        mov ebx, dword[rdx + rsi + 12]
        mov ecx, dword[rdx + rsi + 16]
        cmp dword[rbp - 64], 0
        mov qword[rbp - 56], rdi
        je kfar_LBB111_98
        add rdx, rsi
        add rdx, 8
        cmp dword[rdx + 12], 0
        jne kfar_LBB111_99
        jmp kfar_LBB111_110
kfar_LBB111_98:
        cmp rdi, qword[rbp - 112]
        jne kfar_LBB111_110
kfar_LBB111_99:
        test ecx, ecx
        je kfar_LBB111_109
        add ebx, dword[rbp - 60]
        imul rax, rax, 8232
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + rax]
        add r14, 4129
        mov r12, qword[rbp - 104]
        mov r15, qword[rbp - 96]
kfar_LBB111_101:
        sub r12, 1
        jb kfar_LBB111_110
        movzx r13d, word[r15 - 4107]
        cmp ebx, r13d
        ja kfar_LBB111_108
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call zip_prefix
        test eax, eax
        je kfar_LBB111_108
        cmp byte[r15 + rbx], 47
        je kfar_LBB111_107
        cmp ebx, r13d
        jne kfar_LBB111_108
        cmp byte[r15 - 4103], 0
        je kfar_LBB111_108
kfar_LBB111_107:
        mov byte[r15 - 4102], 1
kfar_LBB111_108:
        add r15, 8232
        jmp kfar_LBB111_101
kfar_LBB111_109:
        imul rax, rax, 8232
        mov rcx, qword[rbp - 80]
        mov byte[rcx + rax + 27], 1
kfar_LBB111_110:
        mov rdi, qword[rbp - 56]
        inc rdi
        jmp kfar_LBB111_95
kfar_LBB111_111:
        and dword[arc+32824], 0
        and dword[arc+32816], 0
        mov rax, qword[arc]
        xor ecx, ecx
        mov rdx, qword[rbp - 88]
kfar_LBB111_112:
        cmp rdx, rcx
        je kfar_LBB111_117
        cmp byte[rax + rcx + 27], 0
        je kfar_LBB111_116
        test byte[rax + rcx + 16], 1
        je kfar_LBB111_116
        mov dword[arc+32816], 1
kfar_LBB111_116:
        add rcx, 8232
        jmp kfar_LBB111_112
kfar_LBB111_117:
        mov dword[arc+32796], 1
        jmp kfar_LBB111_6
edit_mask:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov ebx, esi
        mov r14d, edi
        test r15b, 4
        je kfar_LBB112_2
        mov edi, r14d
        call name_shortcut
        test eax, eax
        jne kfar_LBB112_4
kfar_LBB112_2:
        test r15b, 3
        je kfar_LBB112_5
        push 1
        pop rsi
        mov edi, r14d
        call move_editor
        test eax, eax
        je kfar_LBB112_5
kfar_LBB112_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB112_5:
        mov edi, r14d
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp edit_name
on_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14d, edx
        mov ebx, esi
        cmp edi, 284
        push 28
        pop r15
        cmovne r15d, edi
        mov eax, dword[dialog]
        test eax, -3
        sete cl
        mov edx, r15d
        and edx, -5
        cmp edx, 74
        je kfar_LBB113_4
        lea edx, [r15 - 71]
        cmp edx, 12
        ja kfar_LBB113_4
        test cl, cl
        je kfar_LBB113_4
        mov ecx, r15d
        or ecx, 256
        cmp eax, 2
        cmovne r15d, ecx
        lea edx, [rbx - 48]
        cmp edx, 10
        cmovae r15d, ecx
kfar_LBB113_4:
        test eax, eax
        je kfar_LBB113_12
        call name_dialog
        test r14b, 4
        je kfar_LBB113_8
        test eax, eax
        je kfar_LBB113_8
        mov edi, r15d
        call name_shortcut
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne kfar_LBB113_130
kfar_LBB113_8:
        call name_dialog
        test r14b, 3
        je kfar_LBB113_11
        test eax, eax
        je kfar_LBB113_11
        push 1
        pop rsi
        mov edi, r15d
        call move_editor
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne kfar_LBB113_130
kfar_LBB113_11:
        mov edi, r15d
        mov esi, ebx
        call dialog_key
        jmp kfar_LBB113_129
kfar_LBB113_12:
        mov r13, qword[panes]
        mov r12d, dword[active]
        imul rbx, r12, 1314872
        lea rdi, [rbx + r13]
        and qword[status], 0
        test r14b, 3
        je kfar_LBB113_16
        cmp r15d, 63
        jne kfar_LBB113_16
        mov rbx, rdi
        call current
        mov r14, rax
        mov rdi, rbx
        call marked_count
        test eax, eax
        je kfar_LBB113_24
        push 13
        pop rdi
        mov esi, r12d
        call begin_destination
        jmp kfar_LBB113_129
kfar_LBB113_16:
        test r14b, 3
        je kfar_LBB113_21
        cmp r15d, 64
        jne kfar_LBB113_21
        call current
        test rax, rax
        je kfar_LBB113_129
        test byte[rax + 23], 2
        jne kfar_LBB113_129
        mov rsi, qword[rax + 32]
        push 10
        jmp kfar_LBB113_27
kfar_LBB113_21:
        lea ecx, [r15 - 59]
        test r14b, 8
        je kfar_LBB113_28
        cmp ecx, 1
        ja kfar_LBB113_28
        xor edi, edi
        cmp r15d, 60
        sete dil
        call choose_disk
        jmp kfar_LBB113_129
kfar_LBB113_24:
        test r14, r14
        je kfar_LBB113_129
        test byte[r14 + 23], 2
        jne kfar_LBB113_129
        mov rsi, qword[r14 + 32]
        push 13
kfar_LBB113_27:
        pop rdi
        call begin_name
        jmp kfar_LBB113_129
kfar_LBB113_28:
        test r14b, 8
        je kfar_LBB113_33
        cmp r15d, 28
        jne kfar_LBB113_33
        mov r14, rdi
        call marked_count
        mov dword[info+4], eax
        test eax, eax
        je kfar_LBB113_43
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r14
        call copy_text
        xor eax, eax
kfar_LBB113_32:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        call advance_info
        jmp kfar_LBB113_129
kfar_LBB113_33:
        test r14b, 7
        je kfar_LBB113_40
        cmp r15d, 17
        jne kfar_LBB113_40
        mov rbx, rdi
        call current
        test rax, rax
        je kfar_LBB113_129
        test byte[rax + 23], 1
        jne kfar_LBB113_129
        mov rdi, rbx
        mov rsi, rax
        call item_path
        test eax, eax
        je kfar_LBB113_76
        mov byte[set_wallpaper.argument], 92
        and r14d, 4
        xor eax, eax
        cmp r14d, 1
        adc al, 115
        mov byte[set_wallpaper.argument+1], al
        mov byte[set_wallpaper.argument+2], 32
        lea rdi, [set_wallpaper.argument+3]
        lea rbx, [source_path]
        mov esi, 4093
        mov rdx, rbx
        call copy_text
        mov eax, eax
        lea r14, [kfar_L_str_233]
        cmp byte[rax + rbx], 0
        jne kfar_LBB113_77
        lea rdx, [kfar_L_str_232]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfar_LBB113_129
        jmp kfar_LBB113_77
kfar_LBB113_40:
        test r14b, 4
        je kfar_LBB113_46
        lea esi, [r15 - 61]
        cmp esi, 3
        ja kfar_LBB113_46
        call sort_pane
        jmp kfar_LBB113_129
kfar_LBB113_43:
        cmp dword[r13 + rbx + 4100], 0
        je kfar_LBB113_129
        mov eax, dword[r13 + rbx + 4104]
        imul rax, rax, 40
        test byte[rax + r14 + 4175], 2
        jne kfar_LBB113_129
        add rbx, r13
        add rbx, 4104
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r14
        call copy_text
        mov eax, dword[rbx]
        jmp kfar_LBB113_32
kfar_LBB113_46:
        test r14b, 15
        je kfar_LBB113_49
        xor eax, eax
        cmp ecx, 10
        jb kfar_LBB113_130
        lea ecx, [r15 - 87]
        cmp ecx, 2
        jb kfar_LBB113_130
kfar_LBB113_49:
        test r14b, 4
        je kfar_LBB113_60
        lea eax, [r15 - 45]
        cmp eax, 1
        ja kfar_LBB113_60
        xor r12d, r12d
        cmp r15d, 45
        setne r14b
        mov rax, qword[media_generation]
        mov qword[rbp - 48], rax
        mov r15, rdi
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea eax, [rsi - 4096]
        lea rcx, [kfar_L_str_234]
        cmp eax, -4095
        jb kfar_LBB113_128
        mov qword[rbp - 56], r15
        mov rdi, r15
        mov r15, rsi
        call ft_directory
        test eax, eax
        je kfar_LBB113_106
        call ft_allocate
        test eax, eax
        lea rcx, [kfar_L_str_234]
        je kfar_LBB113_128
        mov r12b, r14b
        add r12d, 3
        mov r9, qword[transfer]
        mov dword[r9], 826690635
        mov rax, qword[rbp - 48]
        mov qword[r9 + 8], rax
        mov dword[r9 + 4], r12d
        and dword[r9 + 16], 0
        mov r14, r15
        mov eax, r14d
        and r14d, 4088
        lea ecx, [r14 + 8]
        add r14d, 32
        mov dword[ft_used], r14d
        mov dword[r9 + 20], r14d
        xor edx, edx
        mov rdi, qword[rbp - 56]
kfar_LBB113_55:
        cmp rcx, rdx
        je kfar_LBB113_87
        cmp rdx, rax
        jae kfar_LBB113_58
        mov sil, byte[rdi + rdx]
        jmp kfar_LBB113_59
kfar_LBB113_58:
        xor esi, esi
kfar_LBB113_59:
        mov byte[r9 + rdx + 24], sil
        inc rdx
        jmp kfar_LBB113_55
kfar_LBB113_60:
        test r14b, 4
        je kfar_LBB113_78
        cmp r15d, 47
        jne kfar_LBB113_78
        mov r14, qword[media_generation]
        call ft_allocate
        test eax, eax
        je kfar_LBB113_104
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov rbx, rax
        add rax, -1048577
        lea r15, [kfar_L_str_242]
        cmp rax, -1048552
        jb kfar_LBB113_105
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        jne kfar_LBB113_105
        mov r12d, dword[r13 + 4]
        lea eax, [r12 - 3]
        cmp eax, 1
        ja kfar_LBB113_105
        mov eax, dword[r13 + 16]
        mov dword[rbp - 56], eax
        test eax, eax
        je kfar_LBB113_105
        cmp qword[r13 + 8], r14
        jne kfar_LBB113_147
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 64], rdi
        mov dword[rbp - 48], esi
        call ft_length
        lea r15, [kfar_L_str_244]
        test eax, eax
        je kfar_LBB113_105
        mov r14d, eax
        cmp eax, dword[rbp - 48]
        je kfar_LBB113_105
        cmp r14d, 4095
        ja kfar_LBB113_105
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je kfar_LBB113_105
        and r14d, -8
        add r14, 32
        mov eax, dword[r13 + 20]
        cmp r14, rax
        jne kfar_LBB113_105
        lea r15, [kfar_L_str_245]
        sub ebx, eax
        jb kfar_LBB113_105
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp dword[rbp - 56], eax
        ja kfar_LBB113_105
        cmp r12d, 3
        lea rax, [kfar_L_str_246]
        lea rsi, [kfar_L_str_247]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [kfar_L_str_248]
        lea rsi, [kfar_L_str_249]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        push 1
        pop rdi
        call paste_pass
        jmp kfar_LBB113_129
kfar_LBB113_76:
        lea r14, [kfar_L_str_231]
kfar_LBB113_77:
        mov qword[status], r14
        jmp kfar_LBB113_129
kfar_LBB113_78:
        test r14b, 4
        je kfar_LBB113_81
        cmp r15d, 19
        jne kfar_LBB113_81
        call refresh_pane
        jmp kfar_LBB113_129
kfar_LBB113_81:
        test r14b, 4
        je kfar_LBB113_107
        cmp r15d, 78
        je kfar_LBB113_85
        cmp r15d, 74
        je kfar_LBB113_122
        cmp r15d, 30
        jne kfar_LBB113_124
kfar_LBB113_85:
        push 1
kfar_LBB113_86:
        pop rsi
        jmp kfar_LBB113_123
kfar_LBB113_87:
        mov qword[rbp - 80], r9
        call marked_count
        mov rdi, qword[rbp - 80]
        lea r10, [rbx + r13]
        add r10, 4100
        lea rcx, [rdi + 24]
        mov qword[rbp - 104], rcx
        lea rcx, [rdi + 16]
        mov qword[rbp - 88], rcx
        xor r9d, r9d
        xor ebx, ebx
        mov dword[rbp - 68], eax
        mov qword[rbp - 96], r10
kfar_LBB113_88:
        mov ecx, dword[r10]
        cmp rbx, rcx
        jae kfar_LBB113_117
        imul rcx, rbx, 40
        mov r8, qword[rbp - 56]
        mov dl, byte[rcx + r8 + 4175]
        test dl, 2
        jne kfar_LBB113_103
        test eax, eax
        je kfar_LBB113_92
        test dl, 4
        jne kfar_LBB113_93
        jmp kfar_LBB113_103
kfar_LBB113_92:
        mov edx, dword[r10 + 4]
        cmp rbx, rdx
        jne kfar_LBB113_103
kfar_LBB113_93:
        lea rax, [rcx + r8]
        add rax, 4152
        mov r13, qword[rax + 32]
        mov rcx, qword[rax]
        mov qword[rbp - 48], rcx
        mov r15d, dword[rax + 8]
        movzx eax, byte[rax + 24]
        mov dword[rbp - 64], eax
        mov rdi, r13
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfar_LBB113_120
        mov r12d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 104]
        mov rdx, r13
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfar_LBB113_120
        mov eax, r12d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        sub edx, r14d
        cmp ecx, edx
        ja kfar_LBB113_127
        add eax, 8
        mov edx, r14d
        mov rdi, qword[rbp - 80]
        mov r8, qword[rbp - 48]
        mov qword[rdi + rdx], r8
        mov dword[rdi + rdx + 8], r15d
        mov r8d, dword[rbp - 64]
        mov dword[rdi + rdx + 12], r8d
        mov r9d, r12d
        add rdx, qword[rbp - 88]
        xor r10d, r10d
kfar_LBB113_97:
        cmp rax, r10
        je kfar_LBB113_102
        cmp r10, r9
        jae kfar_LBB113_100
        mov r8b, byte[r13 + r10]
        jmp kfar_LBB113_101
kfar_LBB113_100:
        xor r8d, r8d
kfar_LBB113_101:
        mov byte[rdx + r10], r8b
        inc r10
        jmp kfar_LBB113_97
kfar_LBB113_102:
        add r14d, ecx
        mov dword[ft_used], r14d
        mov r9d, dword[rdi + 16]
        inc r9d
        mov dword[rdi + 16], r9d
        mov eax, dword[rbp - 68]
        mov r10, qword[rbp - 96]
kfar_LBB113_103:
        inc rbx
        jmp kfar_LBB113_88
kfar_LBB113_104:
        lea r15, [kfar_L_str_241]
kfar_LBB113_105:
        mov qword[status], r15
        jmp kfar_LBB113_129
kfar_LBB113_106:
        lea rcx, [kfar_L_str_234]
        jmp kfar_LBB113_128
kfar_LBB113_107:
        mov eax, r15d
        and eax, -257
kfar_LBB113_108:
        cmp r15d, 14
        je kfar_LBB113_146
        cmp r15d, 15
        je kfar_LBB113_134
        cmp r15d, 327
        je kfar_LBB113_145
        cmp r15d, 337
        je kfar_LBB113_143
        cmp r15d, 329
        je kfar_LBB113_131
        cmp r15d, 335
        je kfar_LBB113_133
        cmp r15d, 336
        je kfar_LBB113_132
        mov rbx, rdi
        cmp r15d, 328
        jne kfar_LBB113_135
        push -1
        jmp kfar_LBB113_140
kfar_LBB113_117:
        test r9d, r9d
        je kfar_LBB113_121
        mov esi, r14d
        call ft_push
        test rax, rax
        je kfar_LBB113_126
        lea rcx, [kfar_L_str_238]
        jmp kfar_LBB113_128
kfar_LBB113_120:
        lea rcx, [kfar_L_str_235]
        jmp kfar_LBB113_128
kfar_LBB113_121:
        lea rcx, [kfar_L_str_237]
        jmp kfar_LBB113_128
kfar_LBB113_122:
        xor esi, esi
kfar_LBB113_123:
        call mark_items
        jmp kfar_LBB113_129
kfar_LBB113_124:
        mov eax, r15d
        and eax, -257
        cmp eax, 55
        jne kfar_LBB113_108
        push 2
        jmp kfar_LBB113_86
kfar_LBB113_126:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [kfar_L_str_239]
        lea rcx, [kfar_L_str_240]
        cmove rcx, rax
        jmp kfar_LBB113_128
kfar_LBB113_127:
        lea rcx, [kfar_L_str_236]
kfar_LBB113_128:
        mov qword[status], rcx
kfar_LBB113_129:
        xor eax, eax
kfar_LBB113_130:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB113_131:
        mov rbx, rdi
        call panel_capacity
        neg eax
        jmp kfar_LBB113_144
kfar_LBB113_132:
        push 1
        pop rsi
        jmp kfar_LBB113_142
kfar_LBB113_133:
        mov esi, 32768
        jmp kfar_LBB113_142
kfar_LBB113_134:
        xor r12d, 1
        mov dword[active], r12d
        jmp kfar_LBB113_129
kfar_LBB113_135:
        cmp eax, 82
        jne kfar_LBB113_148
        call current
        test rax, rax
        je kfar_LBB113_139
        mov cl, byte[rax + 23]
        test cl, 2
        jne kfar_LBB113_139
        xor cl, 4
        mov byte[rax + 23], cl
kfar_LBB113_139:
        push 1
kfar_LBB113_140:
        pop rsi
        mov rdi, rbx
        jmp kfar_LBB113_142
kfar_LBB113_143:
        mov rbx, rdi
        call panel_capacity
kfar_LBB113_144:
        mov rdi, rbx
        mov esi, eax
        jmp kfar_LBB113_142
kfar_LBB113_145:
        mov esi, -32768
kfar_LBB113_142:
        call move_selection
        jmp kfar_LBB113_129
kfar_LBB113_146:
        call go_parent
        jmp kfar_LBB113_129
kfar_LBB113_147:
        lea r15, [kfar_L_str_243]
        jmp kfar_LBB113_105
kfar_LBB113_148:
        cmp r15d, 28
        je kfar_LBB113_152
        cmp r15d, 59
        je kfar_LBB113_154
        cmp r15d, 62
        je kfar_LBB113_155
        cmp r15d, 61
        jne kfar_LBB113_156
kfar_LBB113_152:
        xor edi, edi
        jmp kfar_LBB113_153
kfar_LBB113_154:
        mov dword[dialog], 1
        jmp kfar_LBB113_129
kfar_LBB113_155:
        push 1
        pop rdi
kfar_LBB113_153:
        call open_item
        jmp kfar_LBB113_129
kfar_LBB113_156:
        cmp r15d, 63
        jne kfar_LBB113_158
        push 5
        jmp kfar_LBB113_168
kfar_LBB113_158:
        cmp r15d, 64
        jne kfar_LBB113_160
        push 6
        jmp kfar_LBB113_168
kfar_LBB113_160:
        push 1
        pop rax
        cmp r15d, 1
        je kfar_LBB113_130
        cmp r15d, 339
        je kfar_LBB113_167
        cmp r15d, 66
        je kfar_LBB113_167
        cmp r15d, 67
        je kfar_LBB113_170
        cmp r15d, 88
        je kfar_LBB113_130
        cmp r15d, 65
        jne kfar_LBB113_129
        push 3
        jmp kfar_LBB113_168
kfar_LBB113_167:
        push 7
kfar_LBB113_168:
        pop rdi
        call begin_action
        jmp kfar_LBB113_129
kfar_LBB113_170:
        xor eax, eax
        test r14b, 15
        jne kfar_LBB113_130
        push 4
        jmp kfar_LBB113_168
associated_action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edi
        call current
        xor ebx, ebx
        test rax, rax
        je kfar_LBB114_33
        test byte[rax + 23], 1
        jne kfar_LBB114_33
        mov r15, qword[prefs+24]
        test r15, r15
        je kfar_LBB114_33
        mov rdi, qword[rax + 32]
        call extension
        cmp byte[rax], 0
        je kfar_LBB114_33
        mov byte[dest_path], 0
        lea rdi, [settings_path]
        lea rsi, [kfar_L_str_253]
        lea rdx, [match_extension]
        call r15
        test eax, eax
        jne kfar_LBB114_33
        cmp byte[dest_path], 0
        je kfar_LBB114_33
        lea rax, [dest_path]
        lea rdi, [rbp - 48]
        mov qword[rdi], rax
        push 59
        pop rsi
        call part
        test r14d, r14d
        je kfar_LBB114_7
        mov r13, qword[rbp - 48]
        cmp byte[r13], 0
        je kfar_LBB114_9
        mov edi, 67104
        call scratch_blocks
        mov qword[actions], rax
        test rax, rax
        je kfar_LBB114_11
        and dword[rax + 24], 0
        and qword[rax + 16], 0
        lea rbx, [rbp - 48]
        push 44
        pop r14
        lea r12, [kfar_L_str_255]
kfar_LBB114_13:
        cmp byte[r13], 0
        mov eax, dword[rax + 16]
        je kfar_LBB114_29
        cmp eax, 63
        ja kfar_LBB114_31
        mov rdi, rbx
        mov esi, r14d
        call part
        mov rcx, qword[actions]
        mov edx, dword[rcx + 16]
        shl rdx, 10
        add rcx, rdx
        add rcx, 1568
        mov qword[rbp - 56], rcx
        cmp byte[rax], 0
        je kfar_LBB114_23
        lea rdi, [settings_path]
        mov rsi, r12
        mov rdx, rax
        mov r8d, 1024
        xor r9d, r9d
        call qword[prefs+16]
        test eax, eax
        je kfar_LBB114_17
kfar_LBB114_23:
        mov r13, qword[rbp - 48]
        mov rax, qword[actions]
        jmp kfar_LBB114_13
kfar_LBB114_17:
        mov r13, rbx
        mov rbx, r12
        lea r12, [rbp - 56]
        mov rdi, r12
        mov esi, r14d
        call part
        mov r15, rax
        mov rdi, r12
        mov r12, rbx
        mov rbx, r13
        xor esi, esi
        call part
        mov dil, byte[r15]
        test dil, dil
        je kfar_LBB114_23
        cmp byte[rax], 0
        je kfar_LBB114_23
        xor ecx, ecx
        mov rsi, r15
        mov rdx, r15
kfar_LBB114_20:
        cmp dil, 38
        je kfar_LBB114_24
        movzx edi, dil
        test edi, edi
        jne kfar_LBB114_28
        jmp kfar_LBB114_22
kfar_LBB114_24:
        movzx edi, byte[rsi + 1]
        test edi, edi
        je kfar_LBB114_28
        inc rsi
        cmp edi, 38
        je kfar_LBB114_28
        test ecx, ecx
        jne kfar_LBB114_28
        lea r8d, [rdi - 65]
        lea ecx, [rdi + 32]
        cmp r8d, 26
        cmovae ecx, edi
kfar_LBB114_28:
        mov dil, byte[rsi]
        mov byte[rdx], dil
        inc rdx
        mov dil, byte[rsi + 1]
        inc rsi
        jmp kfar_LBB114_20
kfar_LBB114_22:
        mov byte[rdx], 0
        mov rdx, qword[actions]
        mov esi, dword[rdx + 16]
        lea edi, [rsi + 1]
        mov dword[rdx + 16], edi
        imul rsi, rsi, 24
        mov qword[rdx + rsi + 32], r15
        mov qword[rdx + rsi + 40], rax
        mov dword[rdx + rsi + 48], ecx
        jmp kfar_LBB114_23
kfar_LBB114_7:
        mov rdi, rax
        call spawn_action
        mov ebx, eax
        jmp kfar_LBB114_33
kfar_LBB114_11:
        lea rax, [kfar_L_str_254]
        mov qword[status], rax
        jmp kfar_LBB114_32
kfar_LBB114_29:
        test eax, eax
        je kfar_LBB114_30
kfar_LBB114_31:
        mov dword[dialog], 22
kfar_LBB114_32:
        push 1
        pop rbx
        jmp kfar_LBB114_33
kfar_LBB114_30:
        call close_actions
kfar_LBB114_9:
        xor ebx, ebx
kfar_LBB114_33:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scan_query:
        push rbp
        mov rbp, rsp
        and dword[scan+12300], 0
        mov dword[dialog], 20
        cmp byte[scan], 0
        jne kfar_LBB115_2
        lea rdi, [scan]
        lea rdx, [kfar_L_str_40]
        mov esi, 4096
        call copy_text
kfar_LBB115_2:
        lea rdi, [scan]
        xor esi, esi
        call begin_edit
        mov eax, dword[vf+4096]
        mov dword[vf+4100], eax
        and qword[status], 0
        pop rbp
        ret
sort_pane:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[rdi + 4112], esi
        cmp dword[rdi + 4100], 0
        je kfar_LBB116_5
        mov rbx, rdi
        mov eax, dword[rdi + 4104]
        imul rax, rax, 40
        mov r14, qword[rdi + rax + 4184]
        call arrange
        mov eax, dword[rbx + 4100]
        lea rdx, [rbx + 4184]
        xor ecx, ecx
kfar_LBB116_2:
        cmp rax, rcx
        je kfar_LBB116_5
        cmp qword[rdx], r14
        je kfar_LBB116_6
        inc rcx
        add rdx, 40
        jmp kfar_LBB116_2
kfar_LBB116_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfar_LBB116_6:
        mov dword[rbx + 4104], ecx
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp move_selection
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
kfar_LBB117_1:
        cmp rax, rcx
        je kfar_LBB117_2
        mov sil, byte[r14 + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kfar_LBB117_1
kfar_LBB117_2:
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
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4100]
        imul rax, rax, 40
        xor ecx, ecx
kfar_LBB118_1:
        cmp rax, rcx
        je kfar_LBB118_5
        mov dl, byte[rdi + rcx + 4175]
        test dl, 2
        jne kfar_LBB118_4
        xor r8d, r8d
        test dl, 4
        sete r8b
        cmp esi, 2
        cmovne r8d, esi
        shl r8b, 2
        and r8b, 4
        and dl, -7
        or dl, r8b
        mov byte[rdi + rcx + 4175], dl
kfar_LBB118_4:
        add rcx, 40
        jmp kfar_LBB118_1
kfar_LBB118_5:
        pop rbp
        ret
choose_action:
        push rbp
        mov rbp, rsp
        mov rax, qword[actions]
        mov ecx, edi
        imul rcx, rcx, 24
        mov rdi, qword[rax + rcx + 40]
        call spawn_action
        test eax, eax
        jne kfar_LBB119_2
        lea rax, [kfar_L_str_181]
        mov qword[status], rax
kfar_LBB119_2:
        pop rbp
        jmp close_actions
spawn_action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        cmp byte[rdi], 0
        je kfar_LBB120_3
        mov r14, rdi
        mov eax, dword[active]
        imul r15, rax, 1314872
        add r15, qword[panes]
        call current
        mov rdi, r15
        mov rsi, rax
        call item_path
        test eax, eax
        je kfar_LBB120_3
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        xor ebx, ebx
        test rax, rax
        setns bl
kfar_LBB120_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
item_path:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rdx, qword[rsi + 32]
        lea rdi, [source_path]
        mov rsi, rax
        pop rbp
        jmp child_path
quick_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rdx, qword[panes]
        mov eax, dword[active]
        imul rsi, rax, 1314872
        lea rax, [rdx + rsi]
        mov qword[rbp - 80], rax
        mov eax, dword[dialog]
        mov dword[rbp - 48], eax
        cmp eax, 19
        lea rax, [rdx + rsi + 4100]
        lea rcx, [arc+32780]
        cmovne rcx, rax
        mov qword[rbp - 104], rdx
        mov qword[rbp - 96], rsi
        lea rdx, [rdx + rsi + 4104]
        lea rax, [arc+32784]
        mov qword[rbp - 88], rdx
        cmovne rax, rdx
        mov ecx, dword[rcx]
        mov dword[rbp - 44], ecx
        mov ecx, dword[arc+32792]
        add rcx, qword[arc]
        mov qword[rbp - 112], rcx
        mov ecx, dword[rax]
        mov eax, dword[caret]
        lea rdx, [prompt]
        add rax, rdx
        mov qword[rbp - 120], rax
        mov dword[rbp - 52], 0
        xor edx, edx
        mov dword[rbp - 56], ecx
        mov dword[rbp - 64], edi
kfar_LBB122_1:
        cmp edx, dword[rbp - 44]
        je kfar_LBB122_24
        mov eax, edx
        or eax, edi
        je kfar_LBB122_7
        test edi, edi
        js kfar_LBB122_4
        inc ecx
        cmp ecx, dword[rbp - 44]
        mov eax, 0
        cmove ecx, eax
        jmp kfar_LBB122_6
kfar_LBB122_4:
        test ecx, ecx
        cmove ecx, dword[rbp - 44]
        dec ecx
kfar_LBB122_6:
        cmp ecx, dword[rbp - 56]
        je kfar_LBB122_24
kfar_LBB122_7:
        mov eax, ecx
        cmp dword[rbp - 48], 19
        mov dword[rbp - 60], ecx
        mov dword[rbp - 68], edx
        jne kfar_LBB122_9
        shl rax, 4
        lea rcx, [arc]
        mov rax, qword[rax + rcx + 8]
        mov ecx, eax
        imul rcx, rcx, 8232
        mov rdx, qword[rbp - 112]
        lea r13, [rdx + rcx]
        add r13, 4129
        shr rax, 32
        jmp kfar_LBB122_10
kfar_LBB122_9:
        imul rax, rax, 40
        mov rcx, qword[rbp - 80]
        mov r13, qword[rax + rcx + 4184]
        mov rdi, r13
        mov esi, 256
        call ft_length
kfar_LBB122_10:
        mov ebx, eax
        add rbx, r13
        lea r14, [prompt]
kfar_LBB122_11:
        mov al, byte[r14]
        test al, al
        je kfar_LBB122_15
        cmp r13, rbx
        je kfar_LBB122_15
        mov rdi, r13
        mov rsi, rbx
        call quick_next
        mov r15, rax
        mov rdi, r14
        mov rsi, qword[rbp - 120]
        call quick_next
        mov r12, rax
        mov rdi, r13
        mov rsi, r15
        call scalar
        mov dword[rbp - 72], eax
        mov rdi, r14
        mov rsi, r12
        call scalar
        mov r14, r12
        mov r13, r15
        cmp dword[rbp - 72], eax
        je kfar_LBB122_11
        jmp kfar_LBB122_14
kfar_LBB122_15:
        test al, al
        je kfar_LBB122_16
kfar_LBB122_14:
        mov edx, dword[rbp - 68]
        inc edx
        mov ecx, dword[rbp - 60]
        mov edi, dword[rbp - 64]
        jmp kfar_LBB122_1
kfar_LBB122_16:
        push 1
        pop rax
        mov dword[rbp - 52], eax
        mov ebx, dword[rbp - 60]
        cmp ebx, dword[rbp - 56]
        je kfar_LBB122_24
        cmp dword[rbp - 48], 19
        jne kfar_LBB122_19
        mov eax, dword[client_height]
        add eax, -96
        push 16
        pop rcx
        cdq
        idiv ecx
        jmp kfar_LBB122_20
kfar_LBB122_19:
        mov rdi, qword[rbp - 80]
        call panel_capacity
kfar_LBB122_20:
        xor edx, edx
        mov esi, dword[rbp - 44]
        sub esi, eax
        cmovb esi, edx
        shr eax, 1
        mov ecx, ebx
        sub ecx, eax
        cmovb ecx, edx
        cmp ecx, esi
        cmovae ecx, esi
        cmp dword[rbp - 48], 19
        jne kfar_LBB122_22
        mov dword[arc+32784], ebx
        lea rax, [arc+32788]
        jmp kfar_LBB122_23
kfar_LBB122_22:
        mov rax, qword[rbp - 88]
        mov dword[rax], ebx
        mov rax, qword[rbp - 104]
        mov rdx, qword[rbp - 96]
        add rax, rdx
        add rax, 4108
kfar_LBB122_23:
        mov dword[rax], ecx
kfar_LBB122_24:
        mov eax, dword[rbp - 52]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        je kfar_LBB123_2
kfar_LBB123_1:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
kfar_LBB123_2:
        cmp r14d, 339
        je kfar_LBB123_4
        cmp r14d, 14
        jne kfar_LBB123_7
kfar_LBB123_4:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfar_LBB123_14
        cmp r14d, 14
        jne kfar_LBB123_12
        call prev_char
        jmp kfar_LBB123_13
kfar_LBB123_7:
        lea eax, [rbx - 32]
        cmp eax, 1114079
        ja kfar_LBB123_1
        lea eax, [rbx - 57344]
        cmp eax, -2049
        ja kfar_LBB123_1
        cmp ebx, 128
        jae kfar_LBB123_15
        push 1
        jmp kfar_LBB123_11
kfar_LBB123_12:
        call next_char
kfar_LBB123_13:
        mov dword[anchor], eax
kfar_LBB123_14:
        lea rdi, [kfar_L_str_37]
        xor esi, esi
        xor edx, edx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp replace_text
kfar_LBB123_15:
        cmp ebx, 2048
        jae kfar_LBB123_17
        push 2
kfar_LBB123_11:
        pop rax
        jmp kfar_LBB123_18
kfar_LBB123_17:
        cmp ebx, 65536
        push 4
        pop rax
        sbb eax, 0
kfar_LBB123_18:
        mov esi, eax
        mov rax, rsi
kfar_LBB123_19:
        cmp rax, 1
        jbe kfar_LBB123_21
        mov ecx, ebx
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 21], cl
        dec rax
        shr ebx, 6
        jmp kfar_LBB123_19
kfar_LBB123_21:
        cmp rsi, 1
        je kfar_LBB123_24
        cmp esi, 2
        jne kfar_LBB123_25
        mov eax, 192
        jmp kfar_LBB123_26
kfar_LBB123_24:
        xor eax, eax
        jmp kfar_LBB123_26
kfar_LBB123_25:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfar_LBB123_26:
        or eax, ebx
        lea rdi, [rbp - 20]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfar_LBB123_1
quick_next:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
kfar_LBB124_1:
        lea rax, [rdi + rcx]
        cmp rax, rsi
        jae kfar_LBB124_4
        cmp rcx, 3
        jg kfar_LBB124_4
        mov dl, byte[rax]
        and dl, -64
        inc rcx
        cmp dl, -128
        je kfar_LBB124_1
kfar_LBB124_4:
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
        je kfar_LBB125_13
        cmp edi, 331
        je kfar_LBB125_5
        cmp edi, 333
        je kfar_LBB125_9
        cmp edi, 335
        jne kfar_LBB125_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfar_LBB125_13
kfar_LBB125_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfar_LBB125_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfar_LBB125_7
kfar_LBB125_8:
        call prev_char
        jmp kfar_LBB125_13
kfar_LBB125_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfar_LBB125_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfar_LBB125_11
kfar_LBB125_12:
        call next_char
kfar_LBB125_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfar_LBB125_15
        mov dword[anchor], eax
kfar_LBB125_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfar_LBB125_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfar_LBB125_7:
        cmova eax, edi
        jmp kfar_LBB125_13
kfar_LBB125_11:
        cmovb eax, edi
        jmp kfar_LBB125_13
prev_char:
        push rbp
        mov rbp, rsp
        test edi, edi
        je kfar_LBB126_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfar_LBB126_3:
        test ecx, ecx
        je kfar_LBB126_1
        mov esi, ecx
        mov sil, byte[rsi + rdx]
        and sil, -64
        dec rcx
        dec eax
        cmp sil, -128
        je kfar_LBB126_3
        jmp kfar_LBB126_5
kfar_LBB126_1:
        xor eax, eax
kfar_LBB126_5:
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
        jbe kfar_LBB127_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
kfar_LBB127_3:
        cmp rsi, r11
        je kfar_LBB127_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfar_LBB127_9
        cmp r13b, 127
        je kfar_LBB127_9
        test r10b, r10b
        je kfar_LBB127_11
        add r13d, -47
        cmp r13d, 45
        ja kfar_LBB127_11
        bt r12, r13
        jb kfar_LBB127_9
kfar_LBB127_11:
        inc r11
        jmp kfar_LBB127_3
kfar_LBB127_1:
        lea rax, [kfar_L_str_182]
        jmp kfar_LBB127_10
kfar_LBB127_9:
        test r9d, r9d
        lea rcx, [kfar_L_str_184]
        lea rax, [kfar_L_str_183]
        cmove rax, rcx
        jmp kfar_LBB127_10
kfar_LBB127_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfar_LBB127_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfar_LBB127_14:
        cmp r10, r11
        jbe kfar_LBB127_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfar_LBB127_14
kfar_LBB127_16:
        jae kfar_LBB127_17
        mov r10d, r9d
kfar_LBB127_23:
        cmp r8d, eax
        ja kfar_LBB127_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfar_LBB127_23
kfar_LBB127_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfar_LBB127_18:
        cmp rsi, rax
        je kfar_LBB127_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfar_LBB127_18
kfar_LBB127_19:
        cmp dword[view_start], edx
        jbe kfar_LBB127_21
        mov dword[view_start], edx
kfar_LBB127_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfar_LBB127_10:
        mov qword[edit_error], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scan_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        lea r15, [scan]
        cmp dword[scan+12300], 0
        lea r14, [scan+4096]
        mov rdi, r14
        cmove rdi, r15
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
        mov dword[scan+12300], ebx
        test ebx, ebx
        cmove r14, r15
        mov rdi, r14
        xor esi, esi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp begin_edit
name_shortcut:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp edi, 30
        jne kfar_LBB129_2
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfar_LBB129_10:
        and qword[edit_error], 0
kfar_LBB129_11:
        push 1
        pop r14
kfar_LBB129_18:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB129_2:
        mov ebx, edi
        lea eax, [rbx - 45]
        cmp eax, 1
        ja kfar_LBB129_14
        mov eax, dword[caret]
        mov r14d, dword[anchor]
        cmp eax, r14d
        jne kfar_LBB129_5
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r14d, eax
        xor r15d, r15d
        jmp kfar_LBB129_6
kfar_LBB129_14:
        xor r14d, r14d
        cmp ebx, 47
        jne kfar_LBB129_18
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle kfar_LBB129_16
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop r14
        mov esi, eax
        mov edx, r14d
        call replace_text
        jmp kfar_LBB129_18
kfar_LBB129_5:
        mov r15d, r14d
        cmovb r15d, eax
        cmova r14d, eax
kfar_LBB129_6:
        mov esi, r14d
        sub esi, r15d
        jbe kfar_LBB129_8
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfar_LBB129_12
kfar_LBB129_8:
        cmp ebx, 45
        jne kfar_LBB129_10
        mov dword[anchor], r15d
        mov dword[caret], r14d
        lea rdi, [kfar_L_str_37]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfar_LBB129_10
kfar_LBB129_16:
        lea rax, [kfar_L_str_190]
        jmp kfar_LBB129_13
kfar_LBB129_12:
        lea rax, [kfar_L_str_189]
kfar_LBB129_13:
        mov qword[edit_error], rax
        jmp kfar_LBB129_11
scan_goto:
        cmp dword[scan+12324], 0
        je kfar_LBB130_18
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14d, edi
        call scan_stop
        mov eax, dword[scan+12328]
        mov r12, qword[transfer]
        lea eax, [4*rax + 4]
        mov rcx, r12
        sub rcx, rax
        mov r13d, dword[rcx + 1048576]
        lea rbx, [r12 + r13]
        add rbx, 4
        test r14d, r14d
        je kfar_LBB130_8
        lea rsi, [rbp - 128]
        mov rdi, rbx
        call ft_stat
        test rax, rax
        jne kfar_LBB130_4
        test byte[rbp - 120], 16
        jne kfar_LBB130_4
        lea rdi, [source_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        and qword[status], 0
        mov rdi, qword[rbp - 128]
        call view_path
        cmp dword[dialog], 17
        jne kfar_LBB130_17
        mov edi, dword[scan+12296]
        test edi, edi
        je kfar_LBB130_17
        dec edi
        call select_charset
        jmp kfar_LBB130_17
kfar_LBB130_4:
        lea rax, [kfar_L_str_191]
        jmp kfar_LBB130_16
kfar_LBB130_8:
        mov rcx, qword[panes]
        mov eax, dword[active]
        imul r14, rax, 1314872
        mov qword[rbp - 48], rcx
        lea rax, [rcx + r14]
        mov qword[rbp - 56], rax
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov r15d, eax
        mov eax, eax
        inc r15d
        lea rcx, [r12 + r13]
        add rcx, 3
        mov rdx, rax
kfar_LBB130_9:
        sub rdx, 1
        jb kfar_LBB130_10
        dec r15d
        cmp byte[rcx + rax], 47
        mov rax, rdx
        jne kfar_LBB130_9
        jmp kfar_LBB130_12
kfar_LBB130_10:
        xor r15d, r15d
kfar_LBB130_12:
        mov eax, dword[scan+12292]
        cmp r15d, eax
        jb kfar_LBB130_17
        mov ecx, dword[scan+12288]
        mov rdx, qword[rbp - 48]
        mov dword[rdx + r14 + 4116], ecx
        mov dword[rdx + r14 + 4120], eax
        cmp eax, r15d
        mov r12d, r15d
        sbb r12d, 0
        mov r14, qword[rbp - 56]
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov byte[r14 + r12], 0
        mov r15d, r15d
        add r15, rbx
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        call reload_at
        and dword[dialog], 0
        and qword[status], 0
        call current
        test rax, rax
        je kfar_LBB130_15
        mov rdi, qword[rax + 32]
        mov rsi, r15
        call compare_text
        test eax, eax
        je kfar_LBB130_17
kfar_LBB130_15:
        lea rax, [kfar_L_str_192]
kfar_LBB130_16:
        mov qword[status], rax
kfar_LBB130_17:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
kfar_LBB130_18:
        ret
valid_query:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r15, [prompt]
        push 1
        pop r12
kfar_LBB131_1:
        movzx ebx, byte[r15]
        test ebx, ebx
        je kfar_LBB131_8
        mov edi, ebx
        call view_utf8_size
        test eax, eax
        je kfar_LBB131_8
        mov r13d, eax
        mov r14, r12
kfar_LBB131_4:
        cmp r13, r14
        je kfar_LBB131_7
        movzx edx, byte[r15 + r14]
        mov edi, ebx
        mov esi, r14d
        call view_continuation
        inc r14
        test eax, eax
        jne kfar_LBB131_4
        jmp kfar_LBB131_6
kfar_LBB131_7:
        add r15, r13
        jmp kfar_LBB131_1
kfar_LBB131_6:
        xor eax, eax
kfar_LBB131_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB131_8:
        xor eax, eax
        test ebx, ebx
        sete al
        jmp kfar_LBB131_9
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfar_LBB132_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfar_LBB132_2
        mov qword[transfer], rax
        jmp kfar_LBB132_4
kfar_LBB132_2:
        xor ebx, ebx
kfar_LBB132_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
compile_query:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [vf]
        mov eax, dword[vf+4100]
        mov dword[vf+4096], eax
        lea rdx, [prompt]
        mov rdi, rbx
        mov esi, 4096
        call copy_text
        mov rcx, rbx
        mov dword[vf+4120], eax
        and dword[vf+4112], 0
        xor r13d, r13d
        mov eax, dword[vf+4096]
        mov dword[rbp - 44], eax
        xor r15d, r15d
kfar_LBB133_1:
        mov r12d, r15d
        lea rbx, [prompt]
        cmp byte[r12 + rbx], 0
        je kfar_LBB133_9
        mov r14, rcx
        add r12, rbx
        mov edi, r15d
        call next_char
        mov r15d, eax
        mov esi, eax
        add rsi, rbx
        test byte[rbp - 44], 1
        jne kfar_LBB133_3
        mov rdi, r12
        call raw_scalar
        jmp kfar_LBB133_5
kfar_LBB133_3:
        mov rdi, r12
        call scalar
kfar_LBB133_5:
        lea r12d, [r13 + 1]
        mov dword[vf+4112], r12d
        mov ebx, r13d
        mov dword[r14 + 4*rbx + 4128], eax
        test r13d, r13d
        je kfar_LBB133_6
        dec r13d
        mov edi, dword[r14 + 4*r13 + 20512]
        mov esi, eax
        call find_advance
        mov rcx, r14
        jmp kfar_LBB133_8
kfar_LBB133_6:
        mov rcx, r14
        xor eax, eax
kfar_LBB133_8:
        mov dword[rcx + 4*rbx + 20512], eax
        mov r13d, r12d
        jmp kfar_LBB133_1
kfar_LBB133_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
kfar_LCPI134_0:
        dd 0
        dd 0
        dd 1
        dd 0
view_path:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [source_path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB134_1
        mov qword[view], rax
        mov qword[view+8], rbx
        xor eax, eax
        cmp dword[dialog], 21
        sete al
        mov dword[view+48], eax
        xorps xmm0, xmm0
        movups dqword[view+16], xmm0
        movaps xmm0, dqword[kfar_LCPI134_0]
        movups dqword[view+80], xmm0
        and qword[view+40], 0
        and dword[view+60], 0
        mov dword[dialog], 17
        add rsp, 8
        pop rbx
        pop rbp
        jmp detect_charset
kfar_LBB134_1:
        lea rax, [kfar_L_str_193]
        mov qword[status], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
encode_scalar:
        push rbp
        mov rbp, rsp
        cmp esi, 128
        jae kfar_LBB135_3
        push 1
        jmp kfar_LBB135_2
kfar_LBB135_3:
        cmp esi, 2048
        jae kfar_LBB135_5
        push 2
kfar_LBB135_2:
        pop rax
        jmp kfar_LBB135_6
kfar_LBB135_5:
        cmp esi, 65536
        push 4
        pop rax
        sbb eax, 0
kfar_LBB135_6:
        mov eax, eax
        mov rcx, rax
kfar_LBB135_7:
        test ecx, -2
        je kfar_LBB135_9
        mov edx, esi
        and dl, 63
        or dl, -128
        mov byte[rdi + rcx - 1], dl
        shr esi, 6
        dec rcx
        jmp kfar_LBB135_7
kfar_LBB135_9:
        cmp rax, 1
        je kfar_LBB135_12
        cmp eax, 2
        jne kfar_LBB135_13
        mov ecx, 192
        jmp kfar_LBB135_14
kfar_LBB135_12:
        xor ecx, ecx
        jmp kfar_LBB135_14
kfar_LBB135_13:
        xor ecx, ecx
        cmp eax, 3
        setne cl
        or ecx, 14
        shl ecx, 4
kfar_LBB135_14:
        or ecx, esi
        mov byte[rdi], cl
        pop rbp
        ret
zip_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and qword[arc+32780], 0
        and dword[arc+32788], 0
        mov rcx, qword[arc]
        mov ebx, dword[arc+32776]
        lea rax, [rcx + 4129]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 56], rcx
kfar_LBB136_1:
        mov eax, ebx
        cmp rdx, rax
        jae kfar_LBB136_33
        imul r13, rdx, 8232
        movzx eax, word[rcx + r13 + 22]
        mov r15d, dword[arc+32792]
        cmp r15d, eax
        mov qword[rbp - 72], rdx
        jae kfar_LBB136_26
        lea r12, [rcx + r13]
        add r12, 4129
        mov rdi, r12
        lea rsi, [arc+36944]
        mov edx, r15d
        call zip_prefix
        test eax, eax
        je kfar_LBB136_26
        add r12, r15
        xor r14d, r14d
        lea rsi, [arc]
kfar_LBB136_5:
        mov r14d, r14d
        movzx eax, byte[r12 + r14]
        test eax, eax
        je kfar_LBB136_8
        cmp eax, 47
        je kfar_LBB136_8
        inc r14d
        jmp kfar_LBB136_5
kfar_LBB136_8:
        test r14, r14
        je kfar_LBB136_26
        cmp al, 47
        jne kfar_LBB136_11
        mov dword[rbp - 44], ebx
        mov r13d, dword[arc+32780]
        jmp kfar_LBB136_13
kfar_LBB136_11:
        mov rax, qword[rbp - 56]
        cmp byte[rax + r13 + 26], 0
        mov r13d, dword[arc+32780]
        je kfar_LBB136_34
        mov dword[rbp - 44], ebx
kfar_LBB136_13:
        add r15, qword[rbp - 56]
        mov qword[rbp - 80], r15
        mov ebx, r13d
        shl rbx, 4
        xor r15d, r15d
kfar_LBB136_14:
        cmp rbx, r15
        je kfar_LBB136_15
        cmp dword[r15 + rsi + 16], 0
        je kfar_LBB136_20
        cmp dword[r15 + rsi + 12], r14d
        jne kfar_LBB136_19
        mov eax, dword[r15 + rsi + 8]
        imul rax, rax, 8232
        mov rcx, qword[rbp - 80]
        lea rdi, [rcx + rax]
        add rdi, 4129
        mov rsi, r12
        mov edx, r14d
        call zip_prefix
        lea rsi, [arc]
        test eax, eax
        jne kfar_LBB136_20
kfar_LBB136_19:
        add r15, 16
        jmp kfar_LBB136_14
kfar_LBB136_20:
        cmp dword[r15 + rsi + 16], 0
        push 1
        pop rax
        mov ebx, dword[rbp - 44]
        jne kfar_LBB136_26
        jmp kfar_LBB136_21
kfar_LBB136_15:
        push 1
        pop rax
        jmp kfar_LBB136_21
kfar_LBB136_34:
        xor eax, eax
kfar_LBB136_21:
        lea ecx, [r13 + 1]
        mov dword[arc+32780], ecx
kfar_LBB136_22:
        mov ecx, r13d
        sub r13d, 1
        jb kfar_LBB136_25
        mov edx, r13d
        shl rdx, 4
        cmp eax, dword[rdx + rsi + 16]
        jne kfar_LBB136_24
        mov rsi, qword[rdx + rsi + 8]
        mov r8d, esi
        shr rsi, 32
        mov edi, dword[arc+32792]
        imul r8, r8, 8232
        add r8, qword[rbp - 56]
        add r8, rdi
        add r8, 4129
        add rdi, qword[rbp - 64]
        cmp rsi, r14
        mov r9, r14
        cmovb r9, rsi
        xor r10d, r10d
kfar_LBB136_28:
        cmp r9, r10
        je kfar_LBB136_29
        movzx r11d, byte[rdi + r10]
        lea ebx, [r11 - 65]
        lea r15d, [r11 + 32]
        cmp ebx, 26
        cmovae r15d, r11d
        movzx r11d, byte[r8 + r10]
        lea ebx, [r11 - 65]
        lea r12d, [r11 + 32]
        cmp ebx, 26
        cmovae r12d, r11d
        inc r10
        cmp r15d, r12d
        je kfar_LBB136_28
        lea rsi, [arc]
        jb kfar_LBB136_32
        jmp kfar_LBB136_25
kfar_LBB136_29:
        cmp rsi, r14
        lea rsi, [arc]
kfar_LBB136_24:
        jbe kfar_LBB136_25
kfar_LBB136_32:
        add rdx, rsi
        add rdx, 8
        shl rcx, 4
        movups xmm0, dqword[rdx]
        movups dqword[rcx + rsi + 8], xmm0
        jmp kfar_LBB136_22
kfar_LBB136_25:
        shl rcx, 4
        shl r14, 32
        or r14, qword[rbp - 72]
        mov qword[rcx + rsi + 8], r14
        mov qword[rcx + rsi + 16], rax
        mov ebx, dword[arc+32776]
kfar_LBB136_26:
        mov rdx, qword[rbp - 72]
        inc rdx
        add qword[rbp - 64], 8232
        mov rcx, qword[rbp - 56]
        jmp kfar_LBB136_1
kfar_LBB136_33:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
zip_prefix:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
kfar_LBB137_1:
        mov rdx, rax
        cmp rcx, rax
        je kfar_LBB137_3
        mov r8b, byte[rdi + rdx]
        lea rax, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        je kfar_LBB137_1
kfar_LBB137_3:
        xor eax, eax
        cmp rdx, rcx
        setae al
        pop rbp
        ret
leave_editor:
        push rbp
        mov rbp, rsp
        and dword[dialog], 0
        and qword[status], 0
        call update_media
        test eax, eax
        jne kfar_LBB138_2
        cmp dword[ed+56], 0
        je kfar_LBB138_2
        mov rdi, qword[panes]
        call refresh_pane
        mov edi, 1314872
        add rdi, qword[panes]
        pop rbp
        jmp refresh_pane
kfar_LBB138_2:
        pop rbp
        ret
editor_save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4120
        mov eax, dword[ed+52]
        or eax, edi
        je kfar_LBB139_1
        mov ebx, edi
        test edi, edi
        je kfar_LBB139_4
        push 5
        pop r15
        lea r14, [prompt]
kfar_LBB139_11:
        mov edi, dword[ed+16]
        call gap_at
        mov r12, qword[ed+80]
        mov r8, r12
        test ebx, ebx
        jne kfar_LBB139_13
        mov r8, qword[ed+72]
kfar_LBB139_13:
        mov rdx, qword[ed]
        mov ecx, dword[ed+16]
        mov edi, r15d
        mov rsi, r14
        call kfar_save
        test rax, rax
        je kfar_LBB139_22
        cmp rax, -4
        lea rax, [kfar_L_str_201]
        lea r12, [kfar_L_str_202]
        cmove r12, rax
kfar_LBB139_6:
        xor r15d, r15d
        jmp kfar_LBB139_25
kfar_LBB139_1:
        push 1
        pop r15
        jmp kfar_LBB139_26
kfar_LBB139_4:
        xor r15d, r15d
        lea r12, [kfar_L_str_200]
        cmp dword[ed+64], 0
        jne kfar_LBB139_25
        lea rsi, [source_path]
        xor eax, eax
        mov qword[rbp - 48], rax
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfar_LBB139_6
        mov rsi, rax
        push 5
        pop rdi
        lea rdx, [rbp - 4160]
kfar_LBB139_8:
        mov ecx, 4096
        mov r14, rsi
        mov r15, rdx
        xor r8d, r8d
        call native_call
        mov r13, rax
        test rax, rax
        jle kfar_LBB139_9
        mov eax, dword[ed+24]
        mov r8, qword[rbp - 48]
        sub eax, r8d
        cmp r13, rax
        mov rsi, r14
        ja kfar_LBB139_21
        mov rax, qword[ed+8]
        mov ecx, r8d
        add r8d, r13d
        xor edx, edx
kfar_LBB139_17:
        lea r9, [rcx + rdx]
        cmp r13, rdx
        je kfar_LBB139_18
        mov dil, byte[rbp + rdx - 4160]
        mov r9d, r9d
        cmp dil, byte[rax + r9]
        jne kfar_LBB139_21
        inc rdx
        jmp kfar_LBB139_17
kfar_LBB139_18:
        mov qword[rbp - 48], r8
        push 5
        pop rdi
        mov rdx, r15
        jmp kfar_LBB139_8
kfar_LBB139_22:
        test ebx, ebx
        je kfar_LBB139_24
        lea rdi, [source_path]
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
        mov qword[ed+72], r12
        and dword[ed+64], 0
kfar_LBB139_24:
        mov rdi, qword[ed+8]
        mov rsi, qword[ed]
        mov edx, dword[ed+16]
        call memcpy
        mov eax, dword[ed+16]
        mov dword[ed+24], eax
        mov rax, 4294967296
        mov qword[ed+52], rax
        push 1
        pop r15
        lea r12, [kfar_L_str_203]
        jmp kfar_LBB139_25
kfar_LBB139_21:
        xor r15d, r15d
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfar_LBB139_25:
        mov qword[status], r12
kfar_LBB139_26:
        mov eax, r15d
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB139_9:
        mov eax, dword[ed+24]
        mov dword[rbp - 52], eax
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13, r13
        jne kfar_LBB139_25
        mov eax, dword[rbp - 52]
        cmp dword[rbp - 48], eax
        lea r14, [source_path]
        je kfar_LBB139_11
        jmp kfar_LBB139_25
edit_replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        call edit_first
        mov r12d, eax
        call edit_selected
        test eax, eax
        je kfar_LBB140_2
        call edit_last
        mov r15d, eax
kfar_LBB140_2:
        mov eax, dword[ed+16]
        add eax, r12d
        mov ecx, r15d
        sub ecx, eax
        add ecx, 524288
        cmp ecx, ebx
        jae kfar_LBB140_4
        lea rax, [kfar_L_str_204]
        mov qword[status], rax
        jmp kfar_LBB140_7
kfar_LBB140_4:
        mov dword[ed+28], r12d
        and qword[ed+88], 0
        or dword[ed+40], -1
        mov edi, r12d
        call gap_at
        mov eax, dword[ed+28]
        sub eax, r15d
        add dword[ed+16], eax
        mov eax, ebx
        xor ecx, ecx
kfar_LBB140_5:
        cmp rax, rcx
        je kfar_LBB140_6
        mov dl, byte[r14 + rcx]
        mov rsi, qword[ed]
        mov edi, dword[ed+20]
        lea r8d, [rdi + 1]
        mov dword[ed+20], r8d
        mov byte[rsi + rdi], dl
        inc rcx
        jmp kfar_LBB140_5
kfar_LBB140_6:
        mov eax, dword[ed+20]
        mov dword[ed+28], eax
        add dword[ed+16], ebx
        mov dword[ed+52], 1
kfar_LBB140_7:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
edit_word:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, dword[ed+28]
        test edi, edi
        js kfar_LBB141_5
        mov r14d, dword[ed+16]
kfar_LBB141_2:
        cmp ebx, r14d
        jae kfar_LBB141_9
        mov edi, ebx
        call edit_separator
        test eax, eax
        jne kfar_LBB141_9
        mov edi, ebx
        call following
        mov ebx, eax
        jmp kfar_LBB141_2
kfar_LBB141_10:
        mov edi, ebx
        call edit_separator
        test eax, eax
        je kfar_LBB141_13
        mov edi, ebx
        call following
        mov ebx, eax
kfar_LBB141_9:
        cmp ebx, r14d
        jb kfar_LBB141_10
        jmp kfar_LBB141_13
kfar_LBB141_5:
        mov r14d, ebx
        test ebx, ebx
        je kfar_LBB141_7
        mov edi, r14d
        call preceding
        mov ebx, eax
        mov edi, eax
        call edit_separator
        test eax, eax
        jne kfar_LBB141_5
        jmp kfar_LBB141_7
kfar_LBB141_12:
        mov ebx, r14d
        mov edi, r14d
        call preceding
        mov r14d, eax
        mov edi, eax
        call edit_separator
        test eax, eax
        jne kfar_LBB141_13
kfar_LBB141_7:
        test r14d, r14d
        jne kfar_LBB141_12
        xor ebx, ebx
kfar_LBB141_13:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
edit_put:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, dword[ed+28]
        cmp edi, 10
        jne kfar_LBB142_4
        mov eax, dword[ed+60]
        xor edx, edx
        cmp eax, 1
        je kfar_LBB142_3
        mov byte[rbp - 20], 13
        push 1
        pop rdx
        cmp eax, 2
        je kfar_LBB142_8
kfar_LBB142_3:
        mov eax, edx
        inc edx
        mov byte[rbp + rax - 20], 10
        jmp kfar_LBB142_8
kfar_LBB142_4:
        mov r14d, edi
        cmp dword[ed+48], 0
        je kfar_LBB142_7
        mov edi, ebx
        call newline_at
        test eax, eax
        jne kfar_LBB142_7
        mov edi, ebx
        call following
        mov ebx, eax
kfar_LBB142_7:
        lea rdi, [rbp - 20]
        mov esi, r14d
        call encode_scalar
        mov edx, eax
kfar_LBB142_8:
        lea rsi, [rbp - 20]
        mov edi, ebx
        call edit_replace
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
set_column:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r15d, edi
        xor r14d, r14d
        mov r12d, dword[ed+16]
kfar_LBB143_1:
        mov dword[ed+28], r15d
        cmp r15d, r12d
        jae kfar_LBB143_5
        mov edi, r15d
        call newline_at
        test eax, eax
        jne kfar_LBB143_5
        mov edi, r15d
        mov esi, r14d
        call cells_at
        add r14d, eax
        cmp r14d, ebx
        ja kfar_LBB143_5
        mov edi, r15d
        call following
        mov r15d, eax
        jmp kfar_LBB143_1
kfar_LBB143_5:
        mov dword[ed+40], ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
edit_separator:
        push rbp
        mov rbp, rsp
        call byte_at
        mov ecx, eax
        xor eax, eax
        cmp ecx, 127
        ja kfar_LBB144_4
        lea edx, [rcx - 48]
        cmp edx, 10
        jb kfar_LBB144_4
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        add esi, -97
        cmp esi, 26
        jb kfar_LBB144_4
        xor eax, eax
        cmp ecx, 95
        setne al
kfar_LBB144_4:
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
        sub rsp, 88
        mov ebx, edi
        mov r15d, dword[dialog]
        cmp r15d, 14
        jne kfar_LBB145_3
        cmp ebx, 1
        jne kfar_LBB145_18
        lea rdi, [kfar_L_str_208]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfar_LBB145_3:
        cmp ebx, 1
        je kfar_LBB145_15
        cmp r15d, 1
        je kfar_LBB145_15
        mov r14d, esi
        cmp ebx, 28
        jne kfar_LBB145_7
        cmp r15d, 8
        je kfar_LBB145_16
kfar_LBB145_7:
        cmp r15d, 8
        je kfar_LBB145_18
        cmp r15d, 2
        jne kfar_LBB145_19
        cmp ebx, 328
        je kfar_LBB145_11
        cmp ebx, 336
        jne kfar_LBB145_37
kfar_LBB145_11:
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
kfar_LBB145_12:
        dec edx
        je kfar_LBB145_14
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfar_LBB145_12
kfar_LBB145_14:
        call reveal_disk
        jmp kfar_LBB145_38
kfar_LBB145_15:
        cmp r15d, 8
        jne kfar_LBB145_17
kfar_LBB145_16:
        call stop_info
kfar_LBB145_17:
        and dword[dialog], 0
kfar_LBB145_18:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB145_19:
        call name_dialog
        cmp ebx, 28
        je kfar_LBB145_22
        test eax, eax
        je kfar_LBB145_22
        mov edi, ebx
        mov esi, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_name
kfar_LBB145_22:
        cmp ebx, 28
        jne kfar_LBB145_18
        test eax, eax
        je kfar_LBB145_26
        cmp r15d, 13
        ja kfar_LBB145_86
        mov eax, 14432
        bt eax, r15d
        jae kfar_LBB145_86
kfar_LBB145_26:
        and dword[dialog], 0
        cmp r15d, 9
        je kfar_LBB145_65
        cmp r15d, 10
        jne kfar_LBB145_66
        mov r15, qword[panes]
        mov ebx, dword[active]
        call current
        test rax, rax
        je kfar_LBB145_88
        mov r14, rax
        test byte[rax + 23], 2
        jne kfar_LBB145_88
        imul r12, rbx, 1314872
        lea rbx, [r15 + r12]
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfar_LBB145_88
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfar_LBB145_88
        mov rdi, qword[r14 + 32]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfar_LBB145_18
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfar_LBB145_101
        lea rdi, [dest_path]
        lea rsi, [rbp - 128]
        call ft_stat
        cmp rax, -3
        jne kfar_LBB145_102
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfar_LBB145_132
        cmp rax, -4
        lea rax, [kfar_L_str_210]
        lea r12, [kfar_L_str_227]
        jmp kfar_LBB145_103
kfar_LBB145_37:
        mov r15, qword[disk_choices]
kfar_LBB145_38:
        test r15, r15
        je kfar_LBB145_46
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfar_LBB145_46
        push 51
        pop rcx
        bt ecx, eax
        jae kfar_LBB145_46
        cmp ebx, 329
        je kfar_LBB145_43
        cmp ebx, 327
        jne kfar_LBB145_44
kfar_LBB145_43:
        bsf rax, r15
        jmp kfar_LBB145_45
kfar_LBB145_44:
        bsr rax, r15
kfar_LBB145_45:
        mov dword[volume_choice], eax
        call reveal_disk
kfar_LBB145_46:
        add r14d, -48
        cmp r14d, 5
        ja kfar_LBB145_49
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfar_LBB145_49
        mov dword[volume_choice], r14d
        call reveal_disk
kfar_LBB145_49:
        cmp ebx, 28
        jne kfar_LBB145_59
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfar_LBB145_18
        cmp r14d, 48
        jb kfar_LBB145_57
        push 2
        pop r12
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [kfar_L_str_221]
kfar_LBB145_53:
        cmp r14, 6
        je kfar_LBB145_58
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfar_LBB145_56
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfar_LBB145_57
kfar_LBB145_56:
        inc r14
        jmp kfar_LBB145_53
kfar_LBB145_57:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 1314872
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor r12d, r12d
kfar_LBB145_58:
        mov qword[status], r13
        mov dword[dialog], r12d
kfar_LBB145_59:
        cmp ebx, 339
        je kfar_LBB145_62
        cmp ebx, 338
        jne kfar_LBB145_18
        push 2
        jmp kfar_LBB145_63
kfar_LBB145_62:
        push 1
kfar_LBB145_63:
        pop rdi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfar_LBB145_65:
        xor edi, edi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp paste_pass
kfar_LBB145_66:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja kfar_LBB145_69
        mov eax, dword[active]
        imul rbx, rax, 1314872
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfar_LBB145_89
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfar_LBB145_90
kfar_LBB145_69:
        xor eax, eax
        cmp r15d, 13
        sete al
        mov dword[copy_here], eax
        lea r12, [start_batch.selected_rows]
        mov qword[batch+16], r12
        mov rax, qword[panes]
        mov r13d, dword[active]
        imul rcx, r13, 1314872
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rcx
        lea r14, [rax + rcx]
        mov rdi, r14
        call marked_count
        and dword[batch+12], 0
        and qword[batch+4], 0
        mov ebx, eax
        mov byte[batch+32], 0
        cmp r15d, 13
        ja kfar_LBB145_96
        mov eax, 14432
        bt eax, r15d
        jae kfar_LBB145_94
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        lea r13, [kfar_L_str_209]
        test eax, -4097
        je kfar_LBB145_115
        cmp byte[prompt], 47
        mov qword[rbp - 64], r14
        je kfar_LBB145_76
        cmp eax, 3
        jb kfar_LBB145_98
        cmp byte[prompt+1], 58
        jne kfar_LBB145_98
        cmp byte[prompt+2], 47
        jne kfar_LBB145_98
kfar_LBB145_76:
        lea rdi, [target_directory]
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
kfar_LBB145_77:
        lea r14, [target_directory]
        mov rdi, r14
        mov esi, 4096
        call ft_length
        mov r12d, eax
        mov rdi, r14
        mov esi, eax
        call ft_directory
        test eax, eax
        je kfar_LBB145_115
        lea edx, [r15 - 5]
        cmp r15d, 13
        sete al
        cmp ebx, 2
        setae cl
        cmp edx, 2
        jb kfar_LBB145_100
        and al, cl
        lea rdx, [target_directory]
        mov r14, qword[rbp - 64]
        jne kfar_LBB145_107
        lea eax, [r12 - 1]
        cmp byte[rax + rdx], 47
        je kfar_LBB145_107
        lea r13, [target_directory]
        lea rsi, [rbp - 128]
        mov rdi, r13
        call ft_stat
        test rax, rax
        jne kfar_LBB145_83
        test byte[rbp - 120], 16
        jne kfar_LBB145_116
kfar_LBB145_83:
        mov eax, r12d
        inc r12d
        mov rcx, rax
kfar_LBB145_84:
        sub rcx, 1
        jb kfar_LBB145_105
        dec r12d
        cmp byte[rax + r13 - 1], 47
        mov rax, rcx
        jne kfar_LBB145_84
        jmp kfar_LBB145_106
kfar_LBB145_86:
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        jne kfar_LBB145_26
        and dword[dialog], 0
kfar_LBB145_88:
        lea rax, [kfar_L_str_209]
        mov qword[status], rax
        jmp kfar_LBB145_18
kfar_LBB145_89:
        push -1
        pop rax
kfar_LBB145_90:
        cmp r15d, 4
        jne kfar_LBB145_92
        test rax, rax
        lea rcx, [kfar_L_str_212]
        lea rdx, [kfar_L_str_211]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfar_L_str_210]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfar_LBB145_18
        jmp kfar_LBB145_93
kfar_LBB145_92:
        test rax, rax
        lea rax, [kfar_L_str_214]
        lea rcx, [kfar_L_str_213]
        cmove rcx, rax
        mov qword[status], rcx
kfar_LBB145_93:
        mov rdi, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfar_LBB145_94:
        cmp r15d, 7
        jne kfar_LBB145_96
        mov r14, qword[rbp - 56]
        jmp kfar_LBB145_97
kfar_LBB145_96:
        xor r13d, 1
        imul rdx, r13, 1314872
        mov r14, qword[rbp - 56]
        add rdx, r14
        lea rdi, [target_directory]
        mov esi, 4096
        call copy_text
kfar_LBB145_97:
        mov r13, qword[rbp - 48]
        jmp kfar_LBB145_122
kfar_LBB145_98:
        lea rdi, [target_directory]
        lea rdx, [prompt]
        mov rsi, r14
        mov ecx, eax
        call ft_join
        test eax, eax
        jne kfar_LBB145_77
        lea r13, [kfar_L_str_229]
        jmp kfar_LBB145_115
kfar_LBB145_100:
        lea rdx, [target_directory]
        mov r14, qword[rbp - 64]
        jmp kfar_LBB145_107
kfar_LBB145_101:
        lea r12, [kfar_L_str_225]
        jmp kfar_LBB145_104
kfar_LBB145_102:
        test rax, rax
        lea rax, [kfar_L_str_210]
        lea r12, [kfar_L_str_226]
kfar_LBB145_103:
        cmove r12, rax
kfar_LBB145_104:
        mov qword[status], r12
        jmp kfar_LBB145_18
kfar_LBB145_105:
        xor r12d, r12d
kfar_LBB145_106:
        mov eax, r12d
        add r13, rax
        lea rdi, [batch+32]
        mov esi, 4096
        mov rdx, r13
        call copy_text
        lea rdx, [target_directory]
kfar_LBB145_107:
        cmp r12d, 2
        jb kfar_LBB145_110
        lea eax, [r12 - 1]
        cmp byte[rax + rdx], 47
        jne kfar_LBB145_110
        cmp byte[target_directory+1], 58
        push 3
        pop rcx
        cmovne ecx, eax
        cmp r12d, 3
        cmovne ecx, eax
        mov r12d, ecx
kfar_LBB145_110:
        mov eax, r12d
        mov byte[rax + rdx], 0
        dec r12d
        cmp byte[r12 + rdx], 47
        je kfar_LBB145_116
        lea rsi, [target_directory]
        mov rdi, r14
        call compare_text
        test eax, eax
        je kfar_LBB145_116
        lea rdi, [target_directory]
        lea rsi, [rbp - 128]
        call ft_stat
        test rax, rax
        jne kfar_LBB145_114
        test byte[rbp - 120], 16
        jne kfar_LBB145_116
kfar_LBB145_114:
        lea r13, [kfar_L_str_230]
kfar_LBB145_115:
        mov qword[status], r13
        jmp kfar_LBB145_18
kfar_LBB145_116:
        cmp dword[copy_here], 0
        je kfar_LBB145_120
        cmp byte[batch+32], 0
        mov r14, qword[rbp - 56]
        mov r13, qword[rbp - 48]
        je kfar_LBB145_121
        call current
        test rax, rax
        je kfar_LBB145_121
        xor ecx, ecx
        test byte[rax + 23], 2
        cmove ebx, ecx
        jmp kfar_LBB145_121
kfar_LBB145_120:
        mov r14, qword[rbp - 56]
        mov r13, qword[rbp - 48]
kfar_LBB145_121:
        cmp r15d, 12
        sete al
        cmp r15d, 6
        sete cl
        or cl, al
        movzx r15d, cl
        add r15d, 5
        mov r12, qword[batch+16]
kfar_LBB145_122:
        mov dword[batch], r15d
        and qword[batch+4128], 0
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[media_generation]
        mov qword[batch+4176], rax
        lea rax, [r14 + r13]
        add rax, 4100
        lea rcx, [r14 + r13]
        add rcx, 4175
        xor edx, edx
kfar_LBB145_123:
        mov esi, dword[rax]
        cmp rdx, rsi
        jae kfar_LBB145_130
        mov sil, byte[rcx]
        test sil, 2
        jne kfar_LBB145_128
        test ebx, ebx
        je kfar_LBB145_129
        test sil, 4
        je kfar_LBB145_128
kfar_LBB145_127:
        mov esi, dword[batch+4]
        lea edi, [rsi + 1]
        mov dword[batch+4], edi
        mov dword[r12 + 4*rsi], edx
kfar_LBB145_128:
        inc rdx
        add rcx, 40
        jmp kfar_LBB145_123
kfar_LBB145_129:
        mov esi, dword[rax + 4]
        cmp rdx, rsi
        je kfar_LBB145_127
        jmp kfar_LBB145_128
kfar_LBB145_130:
        cmp dword[batch+4], 0
        je kfar_LBB145_18
        mov dword[dialog], 14
        call clock_ticks
        mov qword[batch+4184], rax
        jmp kfar_LBB145_18
kfar_LBB145_132:
        mov rdi, rbx
        call load_pane
        mov eax, dword[active]
        xor rax, 1
        imul r14, rax, 1314872
        add r14, qword[panes]
        mov rdi, rbx
        mov rsi, r14
        call compare_text
        test eax, eax
        jne kfar_LBB145_134
        mov rdi, r14
        call load_pane
kfar_LBB145_134:
        lea r13, [r15 + r12]
        add r13, 4184
        mov r15d, dword[r13 - 84]
        xor r14d, r14d
        lea r12, [kfar_L_str_228]
kfar_LBB145_135:
        cmp r15, r14
        je kfar_LBB145_104
        mov rdi, qword[r13]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfar_LBB145_138
        inc r14
        add r13, 40
        jmp kfar_LBB145_135
kfar_LBB145_138:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfar_LBB145_104
begin_destination:
        push rbp
        mov rbp, rsp
        mov eax, esi
        imul rsi, rax, 1314872
        add rsi, qword[panes]
        call begin_name
        mov eax, dword[caret]
        test rax, rax
        je kfar_LBB146_5
        lea edx, [rax - 1]
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 47
        je kfar_LBB146_5
        lea edx, [rax + 1]
        cmp edx, 4096
        jne kfar_LBB146_4
        and dword[dialog], 0
        lea rax, [kfar_L_str_229]
        mov qword[status], rax
        jmp kfar_LBB146_5
kfar_LBB146_4:
        mov dword[caret], edx
        mov byte[rax + rcx], 47
        mov eax, edx
        mov byte[rax + rcx], 0
kfar_LBB146_5:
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
        cmp ecx, -3
        setb cl
        lea edx, [rbx - 7]
        cmp edx, -2
        setb dl
        and dl, cl
        movzx esi, dl
        mov rdi, rax
        call begin_edit
        mov dword[dialog], ebx
        add rsp, 8
        pop rbx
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
        imul rcx, rcx, 1314872
        mov eax, dword[rax + rcx + 4116]
        mov dword[volume_choice], eax
        and dword[volume_scroll], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp reveal_disk
go_parent:
        mov eax, dword[rdi + 4120]
        cmp byte[rdi + rax], 0
        je kfar_LBB149_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfar_LBB149_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfar_LBB149_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfar_LBB149_4:
        cmp rcx, rax
        jbe kfar_LBB149_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfar_LBB149_4
        jmp kfar_LBB149_7
kfar_LBB149_8:
        ret
kfar_LBB149_5:
        mov r15d, edx
kfar_LBB149_7:
        mov edx, r15d
        add rdx, rbx
        lea r14, [source_path]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        cmp dword[rbx + 4120], r15d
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
        je kfar_LBB150_12
        mov r15, rax
        mov eax, dword[active]
        imul r14, rax, 1314872
        add r14, qword[panes]
        mov al, byte[r15 + 23]
        test ebx, ebx
        je kfar_LBB150_3
        mov ecx, eax
        and cl, 1
        je kfar_LBB150_3
kfar_LBB150_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB150_3:
        test al, 2
        jne kfar_LBB150_13
        mov rdi, r14
        mov rsi, r15
        call item_path
        test eax, eax
        je kfar_LBB150_5
        test byte[r15 + 23], 1
        jne kfar_LBB150_14
        test ebx, ebx
        je kfar_LBB150_8
kfar_LBB150_9:
        lea rdx, [kfar_L_str_250]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfar_LBB150_12
        lea rax, [kfar_L_str_251]
        jmp kfar_LBB150_11
kfar_LBB150_13:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfar_LBB150_5:
        lea rax, [kfar_L_str_231]
kfar_LBB150_11:
        mov qword[status], rax
        jmp kfar_LBB150_12
kfar_LBB150_14:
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
kfar_LBB150_8:
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfar_LBB150_12
        jmp kfar_LBB150_9
begin_action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        lea eax, [rbx - 3]
        cmp eax, 1
        ja kfar_LBB151_1
        lea rsi, [kfar_L_str_37]
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp begin_name
kfar_LBB151_1:
        call current
        mov r15, rax
        mov r14d, dword[active]
        imul rdi, r14, 1314872
        add rdi, qword[panes]
        call marked_count
        lea ecx, [rbx - 5]
        cmp ecx, 1
        ja kfar_LBB151_7
        test eax, eax
        je kfar_LBB151_3
kfar_LBB151_6:
        xor r14d, 1
        mov edi, ebx
        mov esi, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp begin_destination
kfar_LBB151_7:
        test eax, eax
        je kfar_LBB151_9
        mov dword[dialog], ebx
kfar_LBB151_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB151_3:
        test r15, r15
        je kfar_LBB151_12
        test byte[r15 + 23], 2
        jne kfar_LBB151_12
        xor eax, eax
        cmp ebx, 5
        setne al
        add eax, 11
        mov ebx, eax
        jmp kfar_LBB151_6
kfar_LBB151_9:
        test r15, r15
        je kfar_LBB151_12
        test byte[r15 + 23], 2
        jne kfar_LBB151_12
        mov dword[dialog], 7
        jmp kfar_LBB151_12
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
        je kfar_LBB152_2
        mov ebx, dword[batch+8]
kfar_LBB152_2:
        test r14, r14
        lea rsi, [kfar_L_str_215]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [kfar_L_str_41]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [kfar_L_str_117]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [kfar_L_str_216]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov ecx, dword[batch+4128]
        test r14, r14
        jne kfar_LBB152_8
        test ecx, ecx
        je kfar_LBB152_8
        cmp dword[batch], 6
        jne kfar_LBB152_5
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfar_L_str_217]
        lea rsi, [kfar_L_str_218]
        cmove rsi, rax
        jmp kfar_LBB152_7
kfar_LBB152_8:
        mov eax, dword[batch+4152]
        test ecx, ecx
        je kfar_LBB152_12
        test ebx, ebx
        jne kfar_LBB152_12
        test eax, eax
        jne kfar_LBB152_12
        mov qword[status], r14
        xor eax, eax
        jmp kfar_LBB152_12
kfar_LBB152_5:
        lea rsi, [kfar_L_str_218]
kfar_LBB152_7:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfar_L_str_219]
        lea rsi, [kfar_L_str_220]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfar_LBB152_12:
        or ebx, eax
        je kfar_LBB152_13
        mov rdi, qword[panes]
        call load_pane
        mov edi, 1314872
        add rdi, qword[panes]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfar_LBB152_13:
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
kfar_LBB153_1:
        cmp rcx, rsi
        je kfar_LBB153_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfar_LBB153_1
kfar_LBB153_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfar_LBB153_5
        add ecx, 5
        cmp eax, ecx
        jb kfar_LBB153_6
        add eax, -4
kfar_LBB153_5:
        mov dword[volume_scroll], eax
kfar_LBB153_6:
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
        js kfar_LBB154_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfar_LBB154_3
        lea rax, [kfar_L_str_224]
        jmp kfar_LBB154_4
kfar_LBB154_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfar_L_str_222]
        lea rax, [kfar_L_str_223]
        cmove rax, rcx
kfar_LBB154_4:
        mov qword[status], rax
kfar_LBB154_5:
        add rsp, 8
        pop rbx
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
        jne kfar_LBB157_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfar_LBB157_4
        movzx ecx, byte[rbx + 24]
        cmp qword[rbp - 72], rcx
        jne kfar_LBB157_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfar_LBB157_4:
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
        jb kfar_LBB158_9
        mov ecx, eax
        xor edx, edx
kfar_LBB158_2:
        cmp rcx, rdx
        je kfar_LBB158_3
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfar_LBB158_2
kfar_LBB158_3:
        cmp byte[r15 + rcx - 1], 47
        je kfar_LBB158_5
        inc eax
        mov byte[r15 + rcx], 47
kfar_LBB158_5:
        lea edx, [rax + rbx]
        xor ecx, ecx
        cmp edx, 4095
        jbe kfar_LBB158_6
kfar_LBB158_9:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfar_LBB158_6:
        inc ebx
        mov eax, eax
        xor edx, edx
        push 1
        pop rcx
kfar_LBB158_7:
        cmp rbx, rdx
        je kfar_LBB158_9
        mov sil, byte[r14 + rdx]
        lea edi, [rax + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfar_LBB158_7
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfar_LBB159_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfar_LBB159_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfar_LBB159_3:
        cmp ecx, esi
        jae kfar_LBB159_22
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfar_LBB159_22
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfar_LBB159_6:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfar_LBB159_7
        mov r11d, r10d
        mov rcx, r11
kfar_LBB159_9:
        cmp rdx, rcx
        je kfar_LBB159_15
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfar_LBB159_16
        cmp ebx, 58
        je kfar_LBB159_21
        cmp ebx, 92
        je kfar_LBB159_21
        cmp bl, 32
        jb kfar_LBB159_21
        inc rcx
        jmp kfar_LBB159_9
kfar_LBB159_15:
        mov ecx, edx
kfar_LBB159_16:
        mov ebx, ecx
        sub ebx, r10d
        je kfar_LBB159_21
        cmp byte[rdi + r11], 46
        jne kfar_LBB159_6
        cmp ebx, 2
        je kfar_LBB159_20
        cmp ebx, 1
        jne kfar_LBB159_6
        jmp kfar_LBB159_21
kfar_LBB159_20:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfar_LBB159_6
        jmp kfar_LBB159_21
kfar_LBB159_7:
        mov eax, r8d
kfar_LBB159_21:
        pop rbx
        pop rbp
kfar_LBB159_22:
        ret
match_extension:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rcx
        mov r14, rdx
        call current
        mov rdi, qword[rax + 32]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfar_LBB160_2
        push 1
        pop rax
        jmp kfar_LBB160_3
kfar_LBB160_2:
        lea rdi, [dest_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfar_LBB160_3:
        pop rbx
        pop r14
        pop rbp
        ret
part:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
kfar_LBB161_1:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je kfar_LBB161_11
        cmp ecx, 32
        jne kfar_LBB161_3
kfar_LBB161_11:
        inc rax
        jmp kfar_LBB161_1
kfar_LBB161_3:
        lea rcx, [rax - 1]
kfar_LBB161_4:
        mov dl, byte[rcx + 1]
        inc rcx
        test dl, dl
        je kfar_LBB161_6
        cmp dl, sil
        jne kfar_LBB161_4
kfar_LBB161_6:
        cmp dl, 1
        mov rdx, rcx
        sbb rdx, -1
        mov qword[rdi], rdx
kfar_LBB161_7:
        mov rdx, rcx
        cmp rcx, rax
        jbe kfar_LBB161_10
        lea rcx, [rdx - 1]
        movzx esi, byte[rdx - 1]
        cmp esi, 9
        je kfar_LBB161_7
        cmp esi, 32
        je kfar_LBB161_7
kfar_LBB161_10:
        mov byte[rdx], 0
        pop rbp
        ret
column_x:
        push rbp
        mov rbp, rsp
        test edi, edi
        je kfar_LBB162_1
        mov eax, dword[client_width]
        shr eax, 1
        cmp edi, 2
        je kfar_LBB162_5
        cmp edi, 1
        jne kfar_LBB162_6
        add eax, -168
        jmp kfar_LBB162_7
kfar_LBB162_5:
        add eax, -130
        jmp kfar_LBB162_7
kfar_LBB162_1:
        push 62
        pop rax
        jmp kfar_LBB162_7
kfar_LBB162_6:
        lea ecx, [rax - 22]
        add eax, -84
        cmp edi, 3
        cmovne eax, ecx
kfar_LBB162_7:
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
        jb kfar_LBB164_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfar_LBB164_2:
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
        jb kfar_LBB165_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfar_LBB165_2:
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
kfar_L_str:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
kfar_L_str_1:
        db 105,110,105,95,103,101,116,95,115,116,114,0
kfar_L_str_2:
        db 105,110,105,95,103,101,116,95,105,110,116,0
kfar_L_str_3:
        db 105,110,105,95,115,101,116,95,105,110,116,0
kfar_L_str_4:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
        align 16
settings_path:
        db 47,83,69,84,84,73,78,71,83,47,75,70,65,82,46,73,78,73,0
kfar_L_str_5:
        db 80,97,110,101,108,115,0
        align 16
panel_keys:
        dq kfar_L_str_11
        dq kfar_L_str_12
        dq kfar_L_str_13
        dq kfar_L_str_14
kfar_L_str_6:
        db 69,100,105,116,111,114,0
kfar_L_str_7:
        db 69,79,76,83,116,121,108,101,0
kfar_L_str_8:
        db 68,79,83,0
kfar_L_str_9:
        db 85,110,105,120,0
kfar_L_str_10:
        db 77,97,99,0
kfar_L_str_11:
        db 76,101,102,116,86,105,101,119,77,111,100,101,0
kfar_L_str_12:
        db 82,105,103,104,116,86,105,101,119,77,111,100,101,0
kfar_L_str_13:
        db 76,101,102,116,83,111,114,116,77,111,100,101,0
kfar_L_str_14:
        db 82,105,103,104,116,83,111,114,116,77,111,100,101,0
kfar_L_str_15:
        db 48,58,47,0
kfar_L_str_16:
        db 47,116,109,112,48,47,0
kfar_L_str_17:
        db 47,118,100,48,47,49,47,0
kfar_L_str_18:
        db 46,46,0
        align 16
keybar:
        dq kfar_L_str_74
        dq kfar_L_str_37
        dq kfar_L_str_75
        dq kfar_L_str_76
        dq kfar_L_str_77
        dq kfar_L_str_78
        dq kfar_L_str_79
        dq kfar_L_str_80
        dq kfar_L_str_81
        dq kfar_L_str_82
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_83
        dq kfar_L_str_84
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_20
        dq kfar_L_str_85
        dq kfar_L_str_67
        dq kfar_L_str_21
        dq kfar_L_str_86
        dq kfar_L_str_87
        dq kfar_L_str_88
        dq kfar_L_str_37
        dq kfar_L_str_89
        dq kfar_L_str_90
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_91
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        align 4
reltable.far_paint:
        dd kfar_L_str_92-reltable.far_paint
        dd kfar_L_str_93-reltable.far_paint
        dd kfar_L_str_94-reltable.far_paint
        dd kfar_L_str_95-reltable.far_paint
        dd kfar_L_str_96-reltable.far_paint
        dd kfar_L_str_97-reltable.far_paint
        dd kfar_L_str_98-reltable.far_paint
        dd kfar_L_str_99-reltable.far_paint
kfar_L_str_19:
        db 90,73,80,0
kfar_L_str_20:
        db 78,97,109,101,0
kfar_L_str_21:
        db 83,105,122,101,0
kfar_L_str_22:
        db 69,109,112,116,121,32,100,105,114,101,99,116,111,114,121,0
kfar_L_str_23:
        db 60,68,73,82,62,0
kfar_L_str_24:
        db 32,101,120,116,114,97,99,116,101,100,46,32,69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,109,101,109,98,101,114,46,0
kfar_L_str_25:
        db 67,104,101,99,107,105,110,103,32,101,110,99,114,121,112,116,101,100,32,101,110,116,114,105,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_26:
        db 69,110,116,101,114,32,79,112,101,110,32,32,66,97,99,107,115,112,97,99,101,32,80,97,114,101,110,116,32,32,73,110,115,32,77,97,114,107,32,32,43,47,45,32,77,97,115,107,32,32,67,116,114,108,43,65,32,65,108,108,0
kfar_L_str_27:
        db 70,53,32,69,120,116,114,97,99,116,32,116,111,32,111,116,104,101,114,32,112,97,110,101,108,0
kfar_L_str_28:
        db 69,115,99,32,67,108,111,115,101,32,90,73,80,0
kfar_L_str_29:
        db 69,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,112,97,116,104,115,44,32,107,101,101,112,105,110,103,32,90,73,80,32,115,117,98,100,105,114,101,99,116,111,114,105,101,115,63,0
kfar_L_str_30:
        db 80,97,115,115,119,111,114,100,0
kfar_L_str_31:
        db 87,114,111,110,103,32,112,97,115,115,119,111,114,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,90,73,80,32,101,110,116,114,121,46,0
kfar_L_str_32:
        db 69,120,105,115,116,105,110,103,32,102,105,108,101,115,32,97,114,101,32,107,101,112,116,46,32,69,110,116,101,114,32,101,120,116,114,97,99,116,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_33:
        db 98,75,77,71,84,80,69,0
kfar_L_str_34:
        db 83,101,97,114,99,104,0
kfar_L_str_35:
        db 70,111,117,110,100,32,0
kfar_L_str_36:
        db 32,40,112,97,114,116,105,97,108,41,0
kfar_L_str_37:
        db 1 dup 0
kfar_L_str_38:
        db 70,55,32,78,101,119,32,32,32,32,32,32,32,69,110,116,101,114,32,71,111,32,116,111,32,32,32,32,32,32,32,70,51,32,86,105,101,119,32,32,32,32,32,32,32,69,115,99,32,83,116,111,112,0
kfar_L_str_39:
        db 70,55,32,78,101,119,32,32,32,32,32,32,32,69,110,116,101,114,32,71,111,32,116,111,32,32,32,32,32,32,32,70,51,32,86,105,101,119,32,32,32,32,32,32,32,69,115,99,32,67,108,111,115,101,0
kfar_L_str_40:
        db 42,0
kfar_L_str_41:
        db 32,0
kfar_L_str_42:
        db 79,118,101,114,119,114,105,116,101,0
kfar_L_str_43:
        db 73,110,115,101,114,116,0
kfar_L_str_44:
        db 70,50,32,83,97,118,101,32,32,32,83,104,105,102,116,43,70,50,32,83,97,118,101,32,97,115,32,32,32,70,55,32,70,105,110,100,32,32,32,83,104,105,102,116,43,70,55,32,78,101,120,116,32,32,32,83,104,105,102,116,43,70,49,48,32,83,97,118,101,32,97,110,100,32,101,120,105,116,32,32,32,69,115,99,32,69,120,105,116,0
kfar_L_str_45:
        db 70,105,108,101,32,109,111,100,105,102,105,101,100,46,32,83,97,118,101,32,98,101,102,111,114,101,32,99,108,111,115,105,110,103,63,0
kfar_L_str_46:
        db 89,32,83,97,118,101,32,97,110,100,32,99,108,111,115,101,32,32,32,32,32,78,32,68,105,115,99,97,114,100,32,32,32,32,32,69,115,99,32,67,111,110,116,105,110,117,101,32,101,100,105,116,105,110,103,0
kfar_L_str_47:
        db 83,97,118,101,32,97,115,32,97,32,110,101,119,32,102,105,108,101,0
kfar_L_str_48:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 16
paint_view.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
kfar_L_str_49:
        db 85,84,70,45,49,54,66,69,0
        align 16
charset_names:
        dq kfar_L_str_53
        dq kfar_L_str_54
        dq kfar_L_str_55
        dq kfar_L_str_56
        dq kfar_L_str_57
        align 16
legacy_codepoints:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
        dw 1026
        dw 1027
        dw 8218
        dw 1107
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 8364
        dw 8240
        dw 1033
        dw 8249
        dw 1034
        dw 1036
        dw 1035
        dw 1039
        dw 1106
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 65533
        dw 8482
        dw 1113
        dw 8250
        dw 1114
        dw 1116
        dw 1115
        dw 1119
        dw 160
        dw 1038
        dw 1118
        dw 1032
        dw 164
        dw 1168
        dw 166
        dw 167
        dw 1025
        dw 169
        dw 1028
        dw 171
        dw 172
        dw 173
        dw 174
        dw 1031
        dw 176
        dw 177
        dw 1030
        dw 1110
        dw 1169
        dw 181
        dw 182
        dw 183
        dw 1105
        dw 8470
        dw 1108
        dw 187
        dw 1112
        dw 1029
        dw 1109
        dw 1111
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 9472
        dw 9474
        dw 9484
        dw 9488
        dw 9492
        dw 9496
        dw 9500
        dw 9508
        dw 9516
        dw 9524
        dw 9532
        dw 9600
        dw 9604
        dw 9608
        dw 9612
        dw 9616
        dw 9617
        dw 9618
        dw 9619
        dw 8992
        dw 9632
        dw 8729
        dw 8730
        dw 8776
        dw 8804
        dw 8805
        dw 160
        dw 8993
        dw 176
        dw 178
        dw 183
        dw 247
        dw 9552
        dw 9553
        dw 9554
        dw 1105
        dw 9555
        dw 9556
        dw 9557
        dw 9558
        dw 9559
        dw 9560
        dw 9561
        dw 9562
        dw 9563
        dw 9564
        dw 9565
        dw 9566
        dw 9567
        dw 9568
        dw 9569
        dw 1025
        dw 9570
        dw 9571
        dw 9572
        dw 9573
        dw 9574
        dw 9575
        dw 9576
        dw 9577
        dw 9578
        dw 9579
        dw 9580
        dw 169
        dw 1102
        dw 1072
        dw 1073
        dw 1094
        dw 1076
        dw 1077
        dw 1092
        dw 1075
        dw 1093
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1103
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1078
        dw 1074
        dw 1100
        dw 1099
        dw 1079
        dw 1096
        dw 1101
        dw 1097
        dw 1095
        dw 1098
        dw 1070
        dw 1040
        dw 1041
        dw 1062
        dw 1044
        dw 1045
        dw 1060
        dw 1043
        dw 1061
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1071
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1046
        dw 1042
        dw 1068
        dw 1067
        dw 1047
        dw 1064
        dw 1069
        dw 1065
        dw 1063
        dw 1066
kfar_L_str_50:
        db 70,52,32,84,101,120,116,32,32,76,101,102,116,47,82,105,103,104,116,32,66,121,116,101,32,32,80,103,85,112,47,80,103,68,110,32,80,97,103,101,32,32,70,55,32,70,105,110,100,32,32,83,104,105,102,116,43,70,55,32,78,101,120,116,32,32,70,56,32,67,111,100,101,32,32,83,104,105,102,116,43,70,56,32,76,105,115,116,32,32,69,115,99,0
kfar_L_str_51:
        db 70,50,32,85,110,119,114,97,112,32,32,32,32,70,52,32,72,101,120,32,32,32,32,80,103,85,112,47,80,103,68,110,32,80,97,103,101,32,32,32,32,70,55,32,70,105,110,100,32,32,32,83,104,105,102,116,43,70,55,32,78,101,120,116,32,32,32,70,56,32,67,111,100,101,32,32,83,104,105,102,116,43,70,56,32,76,105,115,116,32,32,69,115,99,0
kfar_L_str_52:
        db 70,50,32,87,114,97,112,32,32,32,32,70,52,32,72,101,120,32,32,32,32,76,101,102,116,47,82,105,103,104,116,32,67,111,108,117,109,110,32,32,32,32,70,55,32,70,105,110,100,32,32,32,83,104,105,102,116,43,70,55,32,78,101,120,116,32,32,32,70,56,32,67,111,100,101,32,32,83,104,105,102,116,43,70,56,32,76,105,115,116,32,32,69,115,99,0
kfar_L_str_53:
        db 67,80,56,54,54,0
kfar_L_str_54:
        db 67,80,49,50,53,49,0
kfar_L_str_55:
        db 75,79,73,56,45,82,0
kfar_L_str_56:
        db 85,84,70,45,49,54,76,69,0
kfar_L_str_57:
        db 85,84,70,45,56,0
kfar_L_str_58:
        db 70,105,108,101,32,99,104,97,110,103,101,100,32,111,114,32,114,101,97,100,32,102,97,105,108,101,100,46,0
        align 4
reltable.far_paint.297:
        dd kfar_L_str_59-reltable.far_paint.297
        dd kfar_L_str_60-reltable.far_paint.297
        dd kfar_L_str_61-reltable.far_paint.297
        dd kfar_L_str_62-reltable.far_paint.297
        dd kfar_L_str_63-reltable.far_paint.297
kfar_L_str_59:
        db 68,79,83,32,116,101,120,116,32,40,67,80,56,54,54,41,0
kfar_L_str_60:
        db 87,105,110,100,111,119,115,32,116,101,120,116,32,40,67,80,49,50,53,49,41,0
kfar_L_str_61:
        db 76,105,110,117,120,32,116,101,120,116,32,40,75,79,73,56,45,82,41,0
kfar_L_str_62:
        db 85,110,105,99,111,100,101,32,40,85,84,70,45,49,54,41,0
kfar_L_str_63:
        db 84,101,120,116,32,40,85,84,70,45,56,41,0
kfar_L_str_64:
        db 69,110,99,111,100,105,110,103,32,116,97,98,108,101,115,0
kfar_L_str_65:
        db 85,112,47,68,111,119,110,32,115,101,108,101,99,116,115,46,32,69,110,116,101,114,32,97,112,112,108,105,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_66:
        db 110,78,120,88,109,77,115,83,117,85,99,67,97,65,0
kfar_L_str_67:
        db 84,105,109,101,0
kfar_L_str_68:
        db 67,114,101,97,116,101,100,0
kfar_L_str_69:
        db 65,99,99,101,115,115,101,100,0
kfar_L_str_70:
        db 77,111,100,105,102,105,101,100,0
kfar_L_str_71:
        db 32,115,101,108,101,99,116,101,100,32,47,32,0
kfar_L_str_72:
        db 32,40,114,101,97,100,32,102,97,105,108,101,100,41,0
kfar_L_str_73:
        db 32,105,116,101,109,115,0
kfar_L_str_74:
        db 72,101,108,112,0
kfar_L_str_75:
        db 86,105,101,119,0
kfar_L_str_76:
        db 69,100,105,116,0
kfar_L_str_77:
        db 67,111,112,121,0
kfar_L_str_78:
        db 77,111,118,101,0
kfar_L_str_79:
        db 77,107,68,105,114,0
kfar_L_str_80:
        db 68,101,108,0
kfar_L_str_81:
        db 78,101,119,0
kfar_L_str_82:
        db 81,117,105,116,0
kfar_L_str_83:
        db 67,111,112,121,32,97,115,0
kfar_L_str_84:
        db 82,101,110,97,109,101,0
kfar_L_str_85:
        db 69,120,116,0
kfar_L_str_86:
        db 68,105,115,107,0
kfar_L_str_87:
        db 66,105,114,116,104,0
kfar_L_str_88:
        db 65,99,99,101,115,115,0
kfar_L_str_89:
        db 76,101,102,116,0
kfar_L_str_90:
        db 82,105,103,104,116,0
kfar_L_str_91:
        db 70,105,110,100,0
kfar_L_str_92:
        db 65,108,116,43,108,101,116,116,101,114,32,102,105,110,100,115,32,98,121,32,112,114,101,102,105,120,46,32,67,116,114,108,43,69,110,116,101,114,32,110,101,120,116,44,32,97,100,100,32,83,104,105,102,116,32,102,111,114,32,112,114,101,118,105,111,117,115,46,0
kfar_L_str_93:
        db 65,108,116,43,70,49,47,70,50,32,118,111,108,117,109,101,32,32,32,65,108,116,43,70,55,32,102,105,110,100,32,32,32,65,108,116,43,70,57,32,109,97,120,105,109,105,122,101,32,32,32,67,116,114,108,43,82,32,114,101,102,114,101,115,104,0
kfar_L_str_94:
        db 67,116,114,108,43,70,51,46,46,70,55,32,115,111,114,116,115,32,98,121,32,110,97,109,101,44,32,101,120,116,101,110,115,105,111,110,44,32,116,105,109,101,44,32,115,105,122,101,32,111,114,32,100,105,115,107,32,111,114,100,101,114,46,0
kfar_L_str_95:
        db 76,67,116,114,108,43,49,46,46,52,32,108,97,121,111,117,116,32,32,32,82,67,116,114,108,43,48,46,46,57,32,102,111,108,100,101,114,115,32,32,32,67,116,114,108,43,70,56,47,70,57,32,100,97,116,101,115,0
kfar_L_str_96:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,70,50,32,115,97,118,101,115,32,105,110,32,101,100,105,116,111,114,46,32,83,104,105,102,116,43,70,49,48,32,115,97,118,101,115,32,97,110,100,32,101,120,105,116,115,46,0
kfar_L_str_97:
        db 75,101,121,112,97,100,32,43,32,111,114,32,45,32,115,101,108,101,99,116,115,32,98,121,32,109,97,115,107,44,32,42,32,105,110,118,101,114,116,115,46,32,84,114,121,32,42,46,97,115,109,44,42,46,105,110,99,124,97,42,0
kfar_L_str_98:
        db 70,51,32,118,105,101,119,32,32,32,70,52,32,101,100,105,116,32,32,32,83,104,105,102,116,43,70,53,32,99,111,112,121,32,104,101,114,101,32,32,32,83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,0
kfar_L_str_99:
        db 70,55,32,109,107,100,105,114,32,32,32,70,56,32,100,101,108,101,116,101,32,32,32,70,57,32,110,101,119,32,102,105,108,101,32,32,32,70,49,48,32,113,117,105,116,32,32,32,70,49,50,32,115,99,114,101,101,110,115,0
kfar_L_str_100:
        db 83,101,108,101,99,116,32,98,121,32,109,97,115,107,0
kfar_L_str_101:
        db 68,101,115,101,108,101,99,116,32,98,121,32,109,97,115,107,0
kfar_L_str_102:
        db 69,120,97,109,112,108,101,58,32,42,46,97,115,109,44,42,46,105,110,99,124,116,101,109,112,108,97,116,101,46,97,115,109,59,116,101,115,116,91,48,45,57,93,46,105,110,99,0
kfar_L_str_103:
        db 70,105,108,101,32,109,97,115,107,115,0
kfar_L_str_104:
        db 67,111,110,116,97,105,110,105,110,103,32,116,101,120,116,32,40,111,112,116,105,111,110,97,108,41,0
kfar_L_str_105:
        db 70,50,32,91,32,93,32,67,97,115,101,32,115,101,110,115,105,116,105,118,101,0
kfar_L_str_106:
        db 70,50,32,91,120,93,32,67,97,115,101,32,115,101,110,115,105,116,105,118,101,0
kfar_L_str_107:
        db 70,51,32,91,120,93,32,87,104,111,108,101,32,119,111,114,100,115,0
kfar_L_str_108:
        db 70,51,32,91,32,93,32,87,104,111,108,101,32,119,111,114,100,115,0
kfar_L_str_109:
        db 70,56,0
kfar_L_str_110:
        db 65,117,116,111,0
kfar_L_str_111:
        db 84,97,98,32,115,119,105,116,99,104,101,115,32,102,105,101,108,100,115,46,32,83,101,112,97,114,97,116,101,32,109,97,115,107,115,32,119,105,116,104,32,99,111,109,109,97,115,46,0
kfar_L_str_112:
        db 91,32,69,110,116,101,114,32,83,101,97,114,99,104,32,93,32,32,32,32,32,91,32,69,115,99,32,67,97,110,99,101,108,32,93,0
kfar_L_str_113:
        db 67,104,101,99,107,105,110,103,0
kfar_L_str_114:
        db 67,111,112,121,105,110,103,0
kfar_L_str_115:
        db 77,111,118,105,110,103,0
kfar_L_str_116:
        db 68,101,108,101,116,105,110,103,0
kfar_L_str_117:
        db 32,111,102,32,0
kfar_L_str_118:
        db 84,111,0
kfar_L_str_119:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_120:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
kfar_L_str_121:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
kfar_L_str_122:
        db 32,47,32,0
kfar_L_str_123:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
kfar_L_str_124:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
kfar_L_str_125:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfar_L_str_126:
        db 68,101,115,116,105,110,97,116,105,111,110,0
        align 4
reltable.far_paint.298:
        dd kfar_L_str_135-reltable.far_paint.298
        dd kfar_L_str_136-reltable.far_paint.298
        dd kfar_L_str_137-reltable.far_paint.298
        dd kfar_L_str_138-reltable.far_paint.298
        dd kfar_L_str_139-reltable.far_paint.298
        dd kfar_L_str_140-reltable.far_paint.298
        dd kfar_L_str_141-reltable.far_paint.298
        dd kfar_L_str_142-reltable.far_paint.298
kfar_L_str_127:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfar_L_str_128:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfar_L_str_129:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfar_L_str_130:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfar_L_str_131:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfar_L_str_132:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfar_L_str_133:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfar_L_str_134:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
kfar_L_str_135:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfar_L_str_136:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfar_L_str_137:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfar_L_str_138:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfar_L_str_139:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,102,111,108,100,101,114,47,32,116,111,32,107,101,101,112,32,116,104,101,32,110,97,109,101,46,0
kfar_L_str_140:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
kfar_L_str_141:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfar_L_str_142:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
kfar_L_str_143:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfar_L_str_144:
        db 70,105,108,101,115,0
kfar_L_str_145:
        db 70,111,108,100,101,114,115,0
kfar_L_str_146:
        db 66,121,116,101,115,0
kfar_L_str_147:
        db 67,111,117,110,116,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_148:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfar_L_str_149:
        db 77,111,118,101,32,109,97,114,107,101,100,32,105,116,101,109,115,32,116,111,32,102,111,108,100,101,114,0
kfar_L_str_150:
        db 67,111,112,121,32,109,97,114,107,101,100,32,105,116,101,109,115,32,116,111,32,102,111,108,100,101,114,0
kfar_L_str_151:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfar_L_str_152:
        db 67,111,112,121,32,116,111,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,0
kfar_L_str_153:
        db 77,111,118,101,32,116,111,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,0
kfar_L_str_154:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfar_L_str_155:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfar_L_str_156:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfar_L_str_157:
        db 82,101,108,97,116,105,118,101,32,116,111,0
kfar_L_str_158:
        db 85,115,101,32,97,110,32,101,120,105,115,116,105,110,103,32,102,111,108,100,101,114,46,32,82,101,108,97,116,105,118,101,32,112,97,116,104,115,32,115,116,97,114,116,32,97,116,32,116,104,101,32,112,97,116,104,32,97,98,111,118,101,46,0
kfar_L_str_159:
        db 85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,101,110,100,32,119,105,116,104,32,47,32,116,111,32,107,101,101,112,32,116,104,101,32,111,114,105,103,105,110,97,108,32,110,97,109,101,46,0
kfar_L_str_160:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfar_L_str_161:
        db 79,75,0
kfar_L_str_162:
        db 67,97,110,99,101,108,0
kfar_L_str_163:
        db 70,105,110,100,32,116,101,120,116,0
kfar_L_str_164:
        db 69,110,116,101,114,32,115,101,97,114,99,104,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_165:
        db 83,99,114,101,101,110,115,0
kfar_L_str_166:
        db 86,105,101,119,101,114,0
kfar_L_str_167:
        db 69,100,105,116,111,114,32,42,0
kfar_L_str_168:
        db 69,110,116,101,114,32,115,101,108,101,99,116,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,32,67,116,114,108,43,84,97,98,32,99,121,99,108,101,115,32,115,99,114,101,101,110,115,46,0
kfar_L_str_169:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,90,73,80,32,99,108,111,115,101,100,46,0
kfar_L_str_170:
        db 69,120,116,114,97,99,116,101,100,32,116,111,32,111,116,104,101,114,32,112,97,110,101,108,46,0
kfar_L_str_171:
        db 83,116,111,112,112,101,100,46,32,67,104,101,99,107,32,112,97,116,104,44,32,99,111,109,112,114,101,115,115,105,111,110,44,32,67,82,67,32,111,114,32,101,120,105,115,116,105,110,103,32,102,105,108,101,46,0
kfar_L_str_172:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfar_L_str_173:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,83,104,105,102,116,43,70,50,32,115,97,118,101,115,32,97,32,110,101,119,32,102,105,108,101,46,0
kfar_L_str_174:
        db 83,101,97,114,99,104,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfar_L_str_175:
        db 84,101,120,116,32,110,111,116,32,102,111,117,110,100,46,0
kfar_L_str_176:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,82,101,116,117,114,110,32,116,111,32,112,97,110,101,108,115,32,102,105,114,115,116,46,0
kfar_L_str_177:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,116,111,32,115,119,105,116,99,104,32,115,99,114,101,101,110,115,46,0
kfar_L_str_178:
        db 67,97,110,110,111,116,32,99,104,97,110,103,101,32,119,105,110,100,111,119,32,115,105,122,101,46,0
kfar_L_str_179:
        db 122,105,112,0
kfar_L_str_180:
        db 78,111,32,109,101,110,117,32,102,111,114,32,116,104,105,115,32,102,105,108,101,46,0
kfar_L_str_181:
        db 67,111,117,108,100,32,110,111,116,32,108,97,117,110,99,104,32,116,104,105,115,32,97,99,116,105,111,110,46,0
kfar_L_str_182:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_183:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfar_L_str_184:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfar_L_str_185:
        db 83,116,111,112,112,101,100,0
kfar_L_str_186:
        db 69,110,116,101,114,32,97,32,102,105,108,101,32,109,97,115,107,46,0
kfar_L_str_187:
        db 73,110,118,97,108,105,100,32,85,84,70,45,56,32,116,101,120,116,46,0
kfar_L_str_188:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,115,101,97,114,99,104,32,119,111,114,107,115,112,97,99,101,46,0
kfar_L_str_189:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfar_L_str_190:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfar_L_str_191:
        db 67,97,110,110,111,116,32,112,114,101,118,105,101,119,32,116,104,105,115,32,114,101,115,117,108,116,46,0
kfar_L_str_192:
        db 82,101,115,117,108,116,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,46,0
kfar_L_str_193:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,46,0
kfar_L_str_194:
        db 69,120,116,114,97,99,116,105,111,110,32,115,116,111,112,112,101,100,46,32,67,111,109,112,108,101,116,101,100,32,102,105,108,101,115,32,119,101,114,101,32,107,101,112,116,46,0
kfar_L_str_195:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_196:
        db 83,101,97,114,99,104,32,99,97,110,99,101,108,108,101,100,46,0
kfar_L_str_197:
        db 69,110,116,101,114,32,116,101,120,116,32,116,111,32,102,105,110,100,46,0
kfar_L_str_198:
        db 83,101,108,101,99,116,32,116,101,120,116,32,102,105,114,115,116,46,0
kfar_L_str_199:
        db 67,97,110,110,111,116,32,99,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,46,0
kfar_L_str_200:
        db 70,105,108,101,32,111,114,32,109,101,100,105,97,32,99,104,97,110,103,101,100,46,32,83,104,105,102,116,43,70,50,32,115,97,118,101,115,32,97,32,110,101,119,32,102,105,108,101,46,0
kfar_L_str_201:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,67,104,111,111,115,101,32,97,32,110,101,119,32,112,97,116,104,46,0
kfar_L_str_202:
        db 83,97,118,101,32,102,97,105,108,101,100,46,32,67,104,97,110,103,101,115,32,107,101,112,116,46,32,70,50,32,114,101,116,114,105,101,115,46,0
kfar_L_str_203:
        db 83,97,118,101,100,46,0
kfar_L_str_204:
        db 69,100,105,116,111,114,32,102,117,108,108,46,32,76,105,109,105,116,32,105,115,32,53,49,50,32,75,105,66,46,0
kfar_L_str_205:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,116,111,32,112,97,115,116,101,46,0
kfar_L_str_206:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,46,0
kfar_L_str_207:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,98,105,110,97,114,121,32,100,97,116,97,46,0
kfar_L_str_208:
        db 67,97,110,99,101,108,108,101,100,46,0
kfar_L_str_209:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfar_L_str_210:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfar_L_str_211:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfar_L_str_212:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfar_L_str_213:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfar_L_str_214:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfar_L_str_215:
        db 68,111,110,101,46,0
kfar_L_str_216:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfar_L_str_217:
        db 77,111,118,101,100,32,0
kfar_L_str_218:
        db 67,111,112,105,101,100,32,0
kfar_L_str_219:
        db 32,105,116,101,109,46,0
kfar_L_str_220:
        db 32,105,116,101,109,115,46,0
kfar_L_str_221:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfar_L_str_222:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfar_L_str_223:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfar_L_str_224:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfar_L_str_225:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfar_L_str_226:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfar_L_str_227:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfar_L_str_228:
        db 82,101,110,97,109,101,100,46,0
kfar_L_str_229:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_230:
        db 68,101,115,116,105,110,97,116,105,111,110,32,102,111,108,100,101,114,32,110,111,116,32,102,111,117,110,100,46,0
kfar_L_str_231:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_232:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfar_L_str_233:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfar_L_str_234:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfar_L_str_235:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfar_L_str_236:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfar_L_str_237:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfar_L_str_238:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfar_L_str_239:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfar_L_str_240:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfar_L_str_241:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfar_L_str_242:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfar_L_str_243:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfar_L_str_244:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfar_L_str_245:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfar_L_str_246:
        db 77,111,118,101,32,0
kfar_L_str_247:
        db 67,111,112,121,32,0
kfar_L_str_248:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfar_L_str_249:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfar_L_str_250:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfar_L_str_251:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
kfar_L_str_252:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,105,115,32,90,73,80,32,97,114,99,104,105,118,101,46,0
kfar_L_str_253:
        db 65,115,115,111,99,105,97,116,105,111,110,115,0
kfar_L_str_254:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,116,104,101,32,109,101,110,117,46,0
kfar_L_str_255:
        db 77,101,110,117,0
kfar_L__const_folder_shortcut_key:
        db 83,104,111,114,116,99,117,116,48,0
kfar_L_str_256:
        db 70,111,108,100,101,114,83,104,111,114,116,99,117,116,115,0
kfar_L_str_257:
        db 70,111,108,100,101,114,32,115,104,111,114,116,99,117,116,32,105,115,32,110,111,116,32,99,111,110,102,105,103,117,114,101,100,46,0
kfar_L_str_258:
        db 47,0
kfar_L_str_259:
        db 83,104,111,114,116,99,117,116,32,110,101,101,100,115,32,97,110,32,97,98,115,111,108,117,116,101,32,112,97,116,104,46,0
kfar_L_str_260:
        db 83,104,111,114,116,99,117,116,32,102,111,108,100,101,114,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kfar_L_str_261:
        db 83,104,111,114,116,99,117,116,32,118,111,108,117,109,101,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kfar_L_str_262:
        db 67,97,110,110,111,116,32,114,101,97,100,32,115,104,111,114,116,99,117,116,32,102,111,108,100,101,114,46,0
kfar_L_str_263:
        db 80,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_264:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,101,100,105,116,111,114,32,98,117,102,102,101,114,46,0
kfar_L_str_265:
        db 69,100,105,116,111,114,32,108,105,109,105,116,32,53,49,50,32,75,105,66,46,32,85,115,101,32,70,51,32,116,111,32,118,105,101,119,46,0
kfar_L_str_266:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,108,101,46,0
kfar_L_str_267:
        db 66,105,110,97,114,121,32,102,105,108,101,46,32,85,115,101,32,70,51,32,116,111,32,118,105,101,119,46,0
        align 16
commands:
        dq kfar_L_str_74
        dq kfar_L_str_37
        dq kfar_L_str_75
        dq kfar_L_str_76
        dq kfar_L_str_77
        dq kfar_L_str_78
        dq kfar_L_str_268
        dq kfar_L_str_80
        dq kfar_L_str_269
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_270
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_271
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_20
        dq kfar_L_str_272
        dq kfar_L_str_21
        dq kfar_L_str_273
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_89
        dq kfar_L_str_90
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
        dq kfar_L_str_37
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
kfar_L_str_268:
        db 68,105,114,0
kfar_L_str_269:
        db 70,105,108,101,0
kfar_L_str_270:
        db 69,120,105,116,0
kfar_L_str_271:
        db 82,101,110,0
kfar_L_str_272:
        db 84,121,112,101,0
kfar_L_str_273:
        db 68,97,116,101,0
kfar_L_str_274:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfar_L_str_275:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfar_L_str_276:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfar_L_str_277:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfar_L_str_278:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfar_L_str_279:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfar_L_str_280:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfar_L_str_281:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfar_L_str_282:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfar_L_str_283:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfar_L_str_284:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfar_L_str_285:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
kfar_L_str_286:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfar_L_str_287:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfar_L_str_288:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfar_L_str_289:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfar_L_str_290:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfar_L_str_291:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfar_L_str_292:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfar_L_str_293:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfar_L_str_294:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfar_L_str_295:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfar_L_str_296:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
virtual at kfar_bss
        align 8
arc:
        rb 41040
        align 8
client_prefix:
        rb 8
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
prefs:
        rb 64
        align 8
panes:
        rb 8
        align 4
scroll_pane:
        rb 4
        align 8
view:
        rb 4192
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
vf:
        rb 45104
        align 8
scan:
        rb 12352
        align 8
last_click:
        rb 8
        align 4
modifier_row:
        rb 4
        align 4
scroll_grab:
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
far_paint.line:
        rb 4097
        align 8
status:
        rb 8
        align 4
active:
        rb 4
        align 4
menu_open:
        rb 1
        align 16
paint_archive.label:
        rb 4097
        align 16
paint_archive.leaf:
        rb 4097
        align 16
source_path:
        rb 4096
        align 4
quick_active:
        rb 1
        align 16
prompt:
        rb 4096
        align 4
caret:
        rb 4
        align 16
paint_results.line:
        rb 4097
        align 8
transfer:
        rb 8
        align 16
paint_editor.line:
        rb 4100
        align 8
ed:
        rb 104
        align 8
edit_error:
        rb 8
        align 4
view_start:
        rb 4
        align 4
anchor:
        rb 4
        align 16
paint_view.line:
        rb 4100
        align 16
panel.line:
        rb 4097
        align 16
panel.num:
        rb 32
        align 8
actions:
        rb 8
        align 16
ft_message:
        rb 96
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
        align 4
menu_top:
        rb 4
        align 4
menu_at:
        rb 4
        align 4
screen_number:
        rb 4
        align 4
parked_count:
        rb 4
        align 8
parked:
        rb 8
        align 16
reload_at.saved:
        rb 4096
        align 4
closing_screens:
        rb 1
        align 4
quick_chars:
        rb 4
        align 4
single_component:
        rb 4
        align 16
name_shortcut.edit_scratch:
        rb 8192
        align 16
dest_path:
        rb 4096
        align 16
batch_message:
        rb 128
        align 8
ft_seen:
        rb 8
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
