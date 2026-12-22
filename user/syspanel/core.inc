; Generated native x86-64 assembly.
fold_ascii:
        push rbp
        mov rbp, rsp
        lea ecx, [rdi - 65]
        mov eax, edi
        or eax, 32
        cmp ecx, 26
        cmovae eax, edi
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB1_1:
        movsx ecx, byte[rdi + rax]
        movsx edx, byte[rsi + rax]
        test ecx, ecx
        je cmm_LBB1_4
        lea r8d, [rcx - 65]
        mov r9d, ecx
        or r9d, 32
        cmp r8d, 26
        cmovae r9d, ecx
        lea r8d, [rdx - 65]
        mov r10d, edx
        or r10d, 32
        cmp r8d, 26
        cmovae r10d, edx
        cmp r9d, r10d
        jne cmm_LBB1_4
        inc rax
        jmp cmm_LBB1_1
cmm_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        xor ecx, ecx
cmm_LBB2_1:
        movzx r8d, byte[rdi]
        test r8d, r8d
        je cmm_LBB2_4
        lea r9d, [r8 - 58]
        cmp r9b, -10
        jb cmm_LBB2_5
        imul ecx, ecx, 10
        inc rdi
        add ecx, r8d
        add ecx, -48
        cmp ecx, edx
        jle cmm_LBB2_1
        jmp cmm_LBB2_5
cmm_LBB2_4:
        cmp ecx, esi
        cmovge eax, ecx
cmm_LBB2_5:
        pop rbp
        ret
load_ini_config:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        lea rsi, [cmm_L_str]
        call same
        test eax, eax
        je cmm_LBB3_2
        mov qword[window_title], rbx
        jmp cmm_LBB3_12
cmm_LBB3_2:
        lea rsi, [cmm_L_str_1]
        mov rdi, r14
        call same
        test eax, eax
        je cmm_LBB3_4
        mov edx, dword[game_icon_count]
        dec edx
        mov ecx, dword[default_icon]
        mov rdi, rbx
        xor esi, esi
        call number
        mov dword[default_icon], eax
        jmp cmm_LBB3_12
cmm_LBB3_4:
        cmp dword[count], 0
        jne cmm_LBB3_12
        lea rsi, [cmm_L_str_2]
        mov rdi, r14
        call same
        test eax, eax
        je cmm_LBB3_7
        mov ecx, dword[window_width]
        mov rdi, rbx
        mov esi, 360
        mov edx, 750
        call number
        mov dword[window_width], eax
cmm_LBB3_7:
        lea rsi, [cmm_L_str_3]
        mov rdi, r14
        call same
        test eax, eax
        je cmm_LBB3_9
        mov ecx, dword[item_w]
        push 72
        pop rsi
        push 120
        pop rdx
        mov rdi, rbx
        call number
        mov dword[item_w], eax
cmm_LBB3_9:
        lea rsi, [cmm_L_str_4]
        mov rdi, r14
        call same
        test eax, eax
        je cmm_LBB3_11
        mov ecx, dword[item_h]
        push 68
        pop rsi
        mov rdi, rbx
        mov edx, 128
        call number
        mov dword[item_h], eax
cmm_LBB3_11:
        mov eax, dword[window_width]
        add eax, -16
        cdq
        idiv dword[item_w]
        mov dword[column_max], eax
cmm_LBB3_12:
        pop rbx
        pop r14
        pop rbp
        ret
process_sections:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r15d, dword[row]
        cmp dword[col], 1
        sbb r15d, -1
        imul r15d, dword[item_h]
        add r15d, dword[list_pos]
        mov r14, rdi
        and dword[col], 0
        mov dword[list_pos], r15d
        and dword[row], 0
        lea rsi, [cmm_L_str_5]
        call same
        mov ecx, eax
        mov al, 1
        test ecx, ecx
        jne cmm_LBB4_4
        movsxd rcx, dword[group_count]
        cmp rcx, 16
        jne cmm_LBB4_3
        xor eax, eax
        jmp cmm_LBB4_4
cmm_LBB4_3:
        lea edx, [rcx + 1]
        mov dword[group_count], edx
        shl rcx, 4
        lea rdx, [groups]
        mov qword[rcx + rdx + 8], r14
        mov dword[rcx + rdx + 4], ebx
        mov dword[rcx + rdx], r15d
        add r15d, 29
        mov dword[list_pos], r15d
cmm_LBB4_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
draw_icons_from_section:
        movsxd rcx, dword[count]
        cmp rcx, 96
        jne cmm_LBB5_3
        xor eax, eax
        ret
cmm_LBB5_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        mov edx, dword[col]
        mov eax, dword[row]
        cmp edx, dword[column_max]
        jne cmm_LBB5_5
        inc eax
        mov dword[row], eax
        and dword[col], 0
        xor edx, edx
cmm_LBB5_5:
        imul rdi, rcx, 40
        lea r8, [rows]
        lea r12, [r8 + rdi]
        imul edx, dword[item_w]
        add edx, 6
        mov dword[rdi + r8], edx
        imul eax, dword[item_h]
        add eax, dword[list_pos]
        mov dword[rdi + r8 + 4], eax
        shl rcx, 5
        lea rdx, [labels]
        lea rax, [rdx + rcx]
        mov qword[rdi + r8 + 16], rax
        add rcx, rdx
        add rcx, 16
        mov qword[rdi + r8 + 24], rcx
        xor ecx, ecx
cmm_LBB5_6:
        cmp rcx, 2
        je cmm_LBB5_12
        xor edx, edx
cmm_LBB5_8:
        cmp edx, 14
        je cmm_LBB5_11
        mov dil, byte[rsi + rdx]
        test dil, dil
        je cmm_LBB5_11
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB5_8
cmm_LBB5_11:
        mov byte[rax + rdx], 0
        inc rcx
        add rsi, rdx
        add rax, 16
        jmp cmm_LBB5_6
cmm_LBB5_12:
        mov eax, dword[default_icon]
        xor edi, edi
        mov rcx, rbx
cmm_LBB5_13:
        movzx edx, byte[rcx]
        cmp edx, 44
        je cmm_LBB5_15
        test edx, edx
        jne cmm_LBB5_16
        jmp cmm_LBB5_17
cmm_LBB5_15:
        mov rdi, rcx
cmm_LBB5_16:
        inc rcx
        jmp cmm_LBB5_13
cmm_LBB5_17:
        test rdi, rdi
        je cmm_LBB5_19
        mov byte[rdi], 0
        inc rdi
        mov edx, dword[game_icon_count]
        dec edx
        xor esi, esi
        mov ecx, eax
        call number
cmm_LBB5_19:
        cdqe
        lea rcx, [game_offsets]
        mov eax, dword[rcx + 4*rax]
        mov dword[r12 + 8], eax
        lea r14, [rbx + 1]
        lea rcx, [game_ini]
        mov eax, ebx
        sub eax, ecx
cmm_LBB5_20:
        inc eax
        movzx ecx, byte[r14 - 1]
        test ecx, ecx
        je cmm_LBB5_24
        cmp ecx, 124
        je cmm_LBB5_23
        inc r14
        jmp cmm_LBB5_20
cmm_LBB5_23:
        mov byte[r14 - 1], 0
        mov dword[r12 + 12], eax
        jmp cmm_LBB5_25
cmm_LBB5_24:
        xor r14d, r14d
cmm_LBB5_25:
        lea r15, [game_targets+8]
cmm_LBB5_26:
        mov rdi, qword[r15 - 8]
        test rdi, rdi
        je cmm_LBB5_29
        mov rsi, rbx
        call same
        test eax, eax
        jne cmm_LBB5_36
        add r15, 16
        jmp cmm_LBB5_26
cmm_LBB5_29:
        movzx eax, byte[rbx]
        test eax, eax
        je cmm_LBB5_43
        cmp eax, 47
        jne cmm_LBB5_41
cmm_LBB5_31:
        xor r13d, r13d
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_44
        mov r14, rax
        xor r13d, r13d
        push 5
        pop rdi
        lea rdx, [rbp - 112]
        push 8
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call cmm_call
        mov r15, rax
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r15, 8
        jne cmm_LBB5_44
        xor r13d, r13d
        lea rax, [cmm_L_str_11]
        xor ecx, ecx
cmm_LBB5_34:
        cmp rcx, 8
        je cmm_LBB5_45
        mov dl, byte[rbp + rcx - 112]
        cmp dl, byte[rcx + rax]
        lea rcx, [rcx + 1]
        je cmm_LBB5_34
        jmp cmm_LBB5_44
cmm_LBB5_36:
        test r14, r14
        je cmm_LBB5_40
        cmp dword[extra_mode], 0
        je cmm_LBB5_40
        cmp byte[r14], 47
        jne cmm_LBB5_40
        xor r13d, r13d
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB5_44
cmm_LBB5_40:
        mov r13, qword[r15]
        jmp cmm_LBB5_44
cmm_LBB5_41:
        cmp byte[rbx + 1], 58
        jne cmm_LBB5_43
        cmp byte[rbx + 2], 47
        je cmm_LBB5_31
cmm_LBB5_43:
        xor r13d, r13d
cmm_LBB5_44:
        mov qword[r12 + 32], r13
        inc dword[count]
        inc dword[col]
        mov al, 1
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB5_45:
        mov r13, rbx
        jmp cmm_LBB5_44
load_catalog:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rbx, [game_ini]
        mov edx, 8192
        mov rsi, rbx
        call load_bounded
        test rax, rax
        jle cmm_LBB6_1
        mov byte[rax + rbx], 0
        mov dword[list_pos], 32
        mov dword[default_icon], 35
        push 1
        pop r15
cmm_LBB6_3:
        lea rsi, [rbx + 1]
        mov rax, rbx
cmm_LBB6_4:
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB6_29
        cmp cl, 33
        jae cmm_LBB6_6
        inc rax
        inc rsi
        jmp cmm_LBB6_4
cmm_LBB6_6:
        mov rbx, rsi
        mov edx, ecx
cmm_LBB6_7:
        test dl, dl
        je cmm_LBB6_12
        movzx edx, dl
        cmp edx, 10
        je cmm_LBB6_11
        cmp edx, 13
        je cmm_LBB6_11
        mov dl, byte[rbx]
        inc rbx
        jmp cmm_LBB6_7
cmm_LBB6_11:
        mov byte[rbx - 1], 0
        mov cl, byte[rax]
        jmp cmm_LBB6_13
cmm_LBB6_12:
        dec rbx
cmm_LBB6_13:
        movzx edx, cl
        cmp dl, 35
        je cmm_LBB6_3
        cmp edx, 59
        je cmm_LBB6_3
        cmp edx, 91
        jne cmm_LBB6_22
        xor ecx, ecx
cmm_LBB6_17:
        movzx edx, byte[rsi + rcx]
        test edx, edx
        je cmm_LBB6_3
        cmp edx, 93
        je cmm_LBB6_20
        inc rcx
        jmp cmm_LBB6_17
cmm_LBB6_22:
        movzx ecx, cl
        test cl, cl
        je cmm_LBB6_3
        cmp ecx, 61
        je cmm_LBB6_25
        mov cl, byte[rsi]
        inc rsi
        jmp cmm_LBB6_22
cmm_LBB6_20:
        mov byte[rsi + rcx], 0
        xor r14d, r14d
        cmp ecx, 60
        jg cmm_LBB6_31
        inc rax
        mov r12d, dword[group_count]
        mov rdi, rax
        mov esi, ecx
        call process_sections
        xor r15d, r15d
        cmp r12d, dword[group_count]
        sete r15b
cmm_LBB6_28:
        test al, al
        jne cmm_LBB6_3
        jmp cmm_LBB6_31
cmm_LBB6_25:
        mov byte[rsi - 1], 0
        test r15d, r15d
        je cmm_LBB6_27
        mov rdi, rax
        call load_ini_config
        jmp cmm_LBB6_3
cmm_LBB6_27:
        mov rdi, rsi
        mov rsi, rax
        call draw_icons_from_section
        xor r15d, r15d
        mov r14d, 0
        jmp cmm_LBB6_28
cmm_LBB6_29:
        cmp dword[count], 0
        je cmm_LBB6_1
        mov eax, dword[row]
        cmp dword[col], 1
        sbb eax, -1
        imul eax, dword[item_h]
        add dword[list_pos], eax
        lea rax, [rows]
        mov qword[items], rax
        lea rax, [groups]
        mov qword[visible_groups], rax
        lea rax, [game_ini]
        mov qword[argument_base], rax
        push 1
        pop r14
        jmp cmm_LBB6_31
cmm_LBB6_1:
        xor r14d, r14d
cmm_LBB6_31:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
DrawTopBar:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 31
        pop rbx
        xor edi, edi
        xor esi, esi
        mov edx, 750
        mov ecx, ebx
        mov r8d, 14475495
        call panel_box
        push 1
        pop rcx
        xor edi, edi
        mov esi, ebx
        mov edx, 750
        mov r8d, 10660020
        call panel_box
        mov edi, dword[heading_x]
        mov rcx, qword[window_title]
        push 5
        pop rsi
        mov edx, 1184274
        add rsp, 8
        pop rbx
        pop rbp
        jmp draw_text
DrawSelection:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r15d, edi
        push 36
        pop r14
        push 2
        pop r12
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 33023
        call panel_box
        lea esi, [rbx + 34]
        mov edi, r15d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 33023
        call panel_box
        mov edi, r15d
        mov esi, ebx
        mov edx, r12d
        mov ecx, r14d
        mov r8d, 33023
        call panel_box
        add r15d, 34
        mov edi, r15d
        mov esi, ebx
        mov edx, r12d
        mov ecx, r14d
        mov r8d, 33023
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp panel_box
DrawList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, 750
        mov ecx, 320
        mov r8d, 15790320
        call panel_box
        call DrawTopBar
        push 8
        pop r12
        push 10
        pop r14
cmm_LBB9_1:
        movsxd rax, dword[group_count]
        cmp rbx, rax
        jge cmm_LBB9_2
        mov r13, qword[visible_groups]
        mov r15d, dword[r13 + r12 - 8]
        sub r15d, dword[scroll]
        lea eax, [r15 - 277]
        cmp eax, -253
        jb cmm_LBB9_15
        lea esi, [r15 + 8]
        mov rcx, qword[r13 + r12]
        mov edi, r14d
        mov edx, 1184274
        call draw_text
        mov eax, dword[r13 + r12 - 4]
        lea edi, [8*rax + 20]
        mov edx, dword[bar_x]
        add edx, -8
        sub edx, edi
        jle cmm_LBB9_15
        add r15d, 18
        mov esi, r15d
        push 2
        pop rcx
        mov r8d, 10660020
        call panel_box
cmm_LBB9_15:
        inc rbx
        add r12, 16
        jmp cmm_LBB9_1
cmm_LBB9_2:
        mov eax, dword[count]
        xor r12d, r12d
        xor r13d, r13d
cmm_LBB9_3:
        movsxd rcx, eax
        cmp r13, rcx
        jge cmm_LBB9_16
        mov rbx, qword[items]
        mov r14d, dword[rbx + r12 + 4]
        sub r14d, dword[scroll]
        cmp r14d, 299
        jg cmm_LBB9_16
        cmp r14d, -51
        jl cmm_LBB9_11
        cmp dword[have_icons], 0
        je cmm_LBB9_10
        mov eax, dword[item_w]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r15d, eax
        mov eax, dword[rbx + r12]
        mov edx, dword[rbx + r12 + 8]
        mov qword[rbp - 48], rax
        lea edi, [r15 + rax]
        add edi, -17
        lea esi, [r14 + 5]
        lea rax, [icons]
        add rdx, rax
        call draw_tile
        lea eax, [r14 - 32]
        cmp eax, 229
        ja cmm_LBB9_10
        mov eax, dword[selection]
        cmp r13, rax
        jne cmm_LBB9_10
        add r15d, dword[rbp - 48]
        add r15d, -19
        lea esi, [r14 + 3]
        mov edi, r15d
        call DrawSelection
cmm_LBB9_10:
        cmp qword[rbx + r12 + 32], 0
        mov r15d, 1184274
        mov eax, 6710886
        cmove r15d, eax
        mov edi, dword[rbx + r12]
        lea esi, [r14 + 45]
        mov rcx, qword[rbx + r12 + 16]
        mov r8d, dword[item_w]
        mov edx, r15d
        call panel_label
        mov edi, dword[rbx + r12]
        add r14d, 56
        mov rcx, qword[rbx + r12 + 24]
        mov r8d, dword[item_w]
        mov esi, r14d
        mov edx, r15d
        call panel_label
        mov eax, dword[count]
cmm_LBB9_11:
        inc r13
        add r12, 40
        jmp cmm_LBB9_3
cmm_LBB9_16:
        mov ecx, dword[scroll_range]
        test ecx, ecx
        je cmm_LBB9_17
        mov eax, 268
        sub eax, dword[thumb_height]
        imul eax, dword[scroll]
        cdq
        idiv ecx
        mov ebx, eax
        add ebx, 32
        jmp cmm_LBB9_19
cmm_LBB9_17:
        push 32
        pop rbx
cmm_LBB9_19:
        mov edi, dword[bar_x]
        push 32
        pop rsi
        push 12
        pop rdx
        mov ecx, 268
        mov r8d, 14475495
        call panel_box
        mov edi, dword[bar_x]
        add edi, 2
        mov ecx, dword[thumb_height]
        push 8
        pop rdx
        mov esi, ebx
        mov r8d, 10660020
        call panel_box
        mov rcx, qword[status]
        test rcx, rcx
        je cmm_LBB9_21
        push 10
        pop rdi
        mov esi, 302
        mov edx, 1184274
        call draw_text
cmm_LBB9_21:
        mov edi, dword[window_width]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp panel_present
EventIconClick:
        test edi, edi
        js cmm_LBB10_12
        cmp edi, dword[count]
        jge cmm_LBB10_12
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[items]
        mov eax, edi
        imul rax, rax, 40
        mov rdx, qword[rbx + rax + 32]
        test rdx, rdx
        je cmm_LBB10_3
        add rbx, rax
        mov eax, dword[rbx + 12]
        mov rcx, qword[argument_base]
        add rcx, rax
        test rax, rax
        cmove rcx, rax
        lea rax, [autorun_argument]
        cmp rcx, rax
        jne cmm_LBB10_6
        call autorun_path
        mov rcx, rax
        mov rdx, qword[rbx + 32]
cmm_LBB10_6:
        push 10
        pop rdi
        xor esi, esi
        xor r8d, r8d
        call cmm_call
        and qword[status], 0
        cmp rax, -2
        jne cmm_LBB10_8
        lea rax, [cmm_L_str_7]
        jmp cmm_LBB10_10
cmm_LBB10_3:
        lea rax, [cmm_L_str_6]
        jmp cmm_LBB10_10
cmm_LBB10_8:
        test rax, rax
        jns cmm_LBB10_11
        lea rax, [cmm_L_str_8]
cmm_LBB10_10:
        mov qword[status], rax
cmm_LBB10_11:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB10_12:
        ret
SetScroll:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        mov ecx, dword[scroll_range]
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[scroll], eax
        pop rbp
        ret
ProcessKey:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test dil, dil
        js cmm_LBB12_24
        cmp edi, 28
        je cmm_LBB12_8
        cmp edi, 1
        je cmm_LBB12_27
        mov edx, edi
        add edx, -327
        je cmm_LBB12_17
        ror edx, 1
        cmp edx, 5
        je cmm_LBB12_7
        push -1
        pop rcx
        cmp edx, 4
        je cmm_LBB12_10
        cmp edx, 1
        jne cmm_LBB12_11
cmm_LBB12_7:
        mov eax, 268
        sub eax, dword[item_h]
        mov ecx, eax
        neg ecx
        cmp edi, 329
        cmovne ecx, eax
        add ecx, dword[scroll]
        xor eax, eax
        test ecx, ecx
        cmovg eax, ecx
        jmp cmm_LBB12_22
cmm_LBB12_8:
        mov edi, dword[selection]
        test edi, edi
        js cmm_LBB12_24
        call EventIconClick
        jmp cmm_LBB12_23
cmm_LBB12_10:
        lea rdx, [count]
        jmp cmm_LBB12_16
cmm_LBB12_11:
        lea rdx, [selection]
        cmp edi, 328
        je cmm_LBB12_16
        cmp edi, 331
        je cmm_LBB12_16
        cmp edi, 336
        je cmm_LBB12_15
        cmp edi, 333
        jne cmm_LBB12_24
cmm_LBB12_15:
        push 1
        pop rcx
cmm_LBB12_16:
        add ecx, dword[rdx]
        jns cmm_LBB12_18
cmm_LBB12_17:
        xor ecx, ecx
cmm_LBB12_18:
        mov dword[selection], ecx
        mov eax, dword[count]
        cmp ecx, eax
        jl cmm_LBB12_20
        dec eax
        mov dword[selection], eax
        mov ecx, eax
cmm_LBB12_20:
        mov rax, qword[items]
        movsxd rcx, ecx
        imul rcx, rcx, 40
        mov ecx, dword[rax + rcx + 4]
        mov esi, ecx
        sub esi, dword[scroll]
        cmp esi, 31
        jg cmm_LBB12_25
        cmp ecx, 33
        push 32
        pop rax
        cmovge eax, ecx
        add eax, -32
cmm_LBB12_22:
        mov ecx, dword[scroll_range]
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[scroll], eax
cmm_LBB12_23:
        push 1
        pop rax
cmm_LBB12_24:
        pop rbp
        ret
cmm_LBB12_25:
        mov edx, dword[item_h]
        add esi, edx
        push 1
        pop rax
        cmp esi, 301
        jl cmm_LBB12_24
        add edx, ecx
        cmp edx, 301
        mov ecx, 300
        cmovge ecx, edx
        add ecx, -300
        mov edx, dword[scroll_range]
        cmp ecx, edx
        cmovge ecx, edx
        mov dword[scroll], ecx
        jmp cmm_LBB12_24
cmm_LBB12_27:
        call ExitProcess
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
EventButton:
        lea ecx, [rdi - 19660800]
        xor eax, eax
        cmp ecx, -17563648
        jb cmm_LBB14_3
        movzx eax, di
        shr edi, 16
        cmp eax, dword[bar_x]
        jge cmm_LBB14_2
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        add edi, dword[scroll]
        movsxd r14, dword[count]
        mov rcx, qword[items]
        mov edx, dword[item_w]
        mov esi, dword[item_h]
        xor ebx, ebx
        test r14d, r14d
        mov r8d, 0
        cmovg r8d, r14d
        add rcx, 4
cmm_LBB14_5:
        cmp r8, rbx
        je cmm_LBB14_11
        mov r9d, dword[rcx - 4]
        cmp eax, r9d
        jl cmm_LBB14_12
        add r9d, edx
        cmp eax, r9d
        jge cmm_LBB14_12
        mov r9d, dword[rcx]
        cmp edi, r9d
        jl cmm_LBB14_12
        add r9d, esi
        cmp edi, r9d
        jl cmm_LBB14_10
cmm_LBB14_12:
        inc rbx
        add rcx, 40
        jmp cmm_LBB14_5
cmm_LBB14_2:
        add edi, -32
        mov ecx, dword[scroll_range]
        imul edi, ecx
        mov esi, 267
        mov eax, edi
        cdq
        idiv esi
        xor edx, edx
        test eax, eax
        cmovg edx, eax
        cmp edx, ecx
        cmovge edx, ecx
        mov dword[scroll], edx
        push 1
        pop rax
cmm_LBB14_3:
        ret
cmm_LBB14_10:
        mov dword[selection], ebx
        mov edi, ebx
        call EventIconClick
cmm_LBB14_11:
        xor eax, eax
        cmp rbx, r14
        setl al
        pop rbx
        pop r14
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        test rdi, rdi
        je cmm_LBB15_19
        lea rsi, [cmm_L_str_9]
        mov rdi, rbx
        call same
        mov dword[extra_mode], eax
        lea r14, [games_view+44]
        mov r15b, 1
        lea r12, [games_view+24]
        test eax, eax
        jne cmm_LBB15_4
        lea rsi, [cmm_L_str_10]
        mov rdi, rbx
        call same
        test eax, eax
        je cmm_LBB15_3
        jmp cmm_LBB15_4
cmm_LBB15_19:
        and dword[extra_mode], 0
cmm_LBB15_3:
        lea r14, [system_view+44]
        lea r12, [system_view+24]
        xor r15d, r15d
cmm_LBB15_4:
        movsxd r14, dword[r14]
        mov rdi, qword[r12]
        lea rsi, [icons]
        mov rdx, r14
        call load_bounded
        xor ecx, ecx
        cmp rax, r14
        sete cl
        mov dword[have_icons], ecx
        or dword[selection], -1
        push 84
        pop r12
        mov dword[item_h], r12d
        mov dword[item_w], r12d
        mov dword[column_max], 8
        test r15b, r15b
        mov eax, 750
        mov r14d, 700
        cmovne r14d, eax
        mov dword[window_width], r14d
        lea rax, [games_view+16]
        lea rcx, [system_view+16]
        cmovne rcx, rax
        mov r13, qword[rcx]
        mov qword[window_title], r13
        je cmm_LBB15_7
        mov rdi, rbx
        call load_catalog
        test eax, eax
        je cmm_LBB15_7
        mov eax, dword[list_pos]
        mov r14d, dword[window_width]
        jmp cmm_LBB15_9
cmm_LBB15_7:
        cmp dword[extra_mode], 0
        je cmm_LBB15_8
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB15_8:
        mov dword[item_h], r12d
        mov dword[item_w], r12d
        mov qword[window_title], r13
        lea rcx, [games_view]
        lea rax, [system_view]
        test r15b, r15b
        cmovne rax, rcx
        lea rcx, [games_view+8]
        lea rdx, [system_view+8]
        cmovne rdx, rcx
        mov rcx, qword[rdx]
        mov qword[visible_groups], rcx
        lea rcx, [games_view+32]
        lea rdx, [system_view+32]
        cmovne rdx, rcx
        mov ecx, dword[rdx]
        mov dword[count], ecx
        lea rcx, [games_view+36]
        lea rdx, [system_view+36]
        cmovne rdx, rcx
        lea rcx, [games_view+40]
        lea rsi, [system_view+40]
        cmovne rsi, rcx
        mov dword[window_width], r14d
        mov rcx, qword[rax]
        mov qword[items], rcx
        mov eax, dword[rdx]
        mov dword[group_count], eax
        mov eax, dword[rsi]
        mov dword[list_pos], eax
        mov qword[argument_base], rcx
cmm_LBB15_9:
        cmp eax, 301
        mov ecx, 300
        cmovge ecx, eax
        lea eax, [rcx - 300]
        mov dword[scroll_range], eax
        add ecx, -32
        mov eax, 71824
        xor edx, edx
        div ecx
        mov dword[thumb_height], eax
        lea eax, [r14 - 28]
        mov dword[bar_x], eax
        mov dword[heading_x], 262
        mov ecx, 13107362
        test r15b, r15b
        je cmm_LBB15_13
        push -1
        pop rcx
        push 8
        pop rbx
        mov rdx, qword[window_title]
cmm_LBB15_11:
        add ebx, -8
        cmp byte[rdx + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB15_11
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        call cmm_call
        mov r14d, dword[window_width]
        add ebx, r14d
        push 2
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        test eax, eax
        cmovg r15d, eax
        mov dword[heading_x], r15d
        mov ecx, 12583049
cmm_LBB15_13:
        or r14d, 20971520
        movsxd rdx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        push 15
        pop rbx
        push 3
        pop r14
        push -1
        pop r15
cmm_LBB15_14:
        call DrawList
cmm_LBB15_15:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        jne cmm_LBB15_16
        call read_click
        mov edi, eax
        call EventButton
        jmp cmm_LBB15_17
cmm_LBB15_16:
        call read_scan
        mov edi, eax
        call ProcessKey
cmm_LBB15_17:
        test eax, eax
        jne cmm_LBB15_14
        jmp cmm_LBB15_15
cmm_L_str:
        db 116,105,116,108,101,0
cmm_L_str_1:
        db 100,101,102,97,117,108,116,95,105,99,111,110,0
cmm_L_str_2:
        db 119,105,110,95,119,105,100,116,104,0
cmm_L_str_3:
        db 99,101,108,108,95,119,0
cmm_L_str_4:
        db 99,101,108,108,95,104,0
cmm_L_str_5:
        db 67,111,110,102,105,103,0
cmm_L_str_6:
        db 84,104,105,115,32,116,111,111,108,32,104,97,115,32,110,111,116,32,98,101,101,110,32,112,111,114,116,101,100,32,121,101,116,46,0
cmm_L_str_7:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,111,114,32,110,111,32,102,114,101,101,32,112,114,111,99,101,115,115,32,115,108,111,116,46,0
cmm_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,116,104,105,115,32,116,111,111,108,46,0
cmm_L_str_9:
        db 47,115,101,116,116,105,110,103,115,47,97,112,112,95,112,108,117,115,46,105,110,105,0
cmm_L_str_10:
        db 47,115,101,116,116,105,110,103,115,47,103,97,109,101,115,46,105,110,105,0
cmm_L_str_11:
        db 75,54,52,65,80,80,48,49,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
window_title:
        rb 8
        align 4
default_icon:
        rb 4
        align 4
count:
        rb 4
        align 4
window_width:
        rb 4
        align 4
item_w:
        rb 4
        align 4
item_h:
        rb 4
        align 4
column_max:
        rb 4
        align 4
row:
        rb 4
        align 4
col:
        rb 4
        align 4
list_pos:
        rb 4
        align 4
group_count:
        rb 4
        align 16
groups:
        rb 256
        align 16
rows:
        rb 3840
        align 16
labels:
        rb 3072
        align 16
game_ini:
        rb 8193
        align 8
items:
        rb 8
        align 8
visible_groups:
        rb 8
        align 8
argument_base:
        rb 8
        align 4
heading_x:
        rb 4
        align 4
scroll:
        rb 4
        align 4
bar_x:
        rb 4
        align 4
have_icons:
        rb 4
        align 4
selection:
        rb 4
        align 4
scroll_range:
        rb 4
        align 4
thumb_height:
        rb 4
        align 8
status:
        rb 8
        align 4
extra_mode:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
