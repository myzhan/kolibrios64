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
        mov r8d, edx
        xor r9d, r9d
        push 10
        pop r10
cmm_LBB2_1:
        mov al, byte[rdi]
        test al, al
        je cmm_LBB2_4
        lea edx, [rax - 58]
        cmp dl, -10
        jb cmm_LBB2_5
        inc rdi
        add al, -48
        movzx r11d, al
        mov eax, r8d
        sub eax, r11d
        cdq
        idiv r10d
        imul edx, r9d, 10
        add edx, r11d
        cmp r9d, eax
        mov r9d, edx
        jle cmm_LBB2_1
        jmp cmm_LBB2_5
cmm_LBB2_4:
        cmp r9d, esi
        cmovge ecx, r9d
cmm_LBB2_5:
        mov eax, ecx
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
        imul r12, rcx, 40
        lea r13, [rows]
        imul edx, dword[item_w]
        add edx, 6
        mov dword[r12 + r13], edx
        imul eax, dword[item_h]
        add eax, dword[list_pos]
        mov dword[r12 + r13 + 4], eax
        shl rcx, 5
        lea rdx, [labels]
        lea rax, [rdx + rcx]
        mov qword[r12 + r13 + 16], rax
        add rcx, rdx
        add rcx, 16
        mov qword[r12 + r13 + 24], rcx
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
        mov ecx, dword[default_icon]
        xor esi, esi
        call number
cmm_LBB5_19:
        cdqe
        lea rcx, [game_offsets]
        mov eax, dword[rcx + 4*rax]
        mov dword[r12 + r13 + 8], eax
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
        mov dword[r12 + r13 + 12], eax
        jmp cmm_LBB5_25
cmm_LBB5_24:
        xor r14d, r14d
cmm_LBB5_25:
        movzx eax, byte[rbx]
        test eax, eax
        je cmm_LBB5_37
        cmp eax, 47
        jne cmm_LBB5_29
        mov al, 1
        mov dword[rbp - 44], eax
        cmp dword[extra_mode], 0
        mov r15, rbx
        je cmm_LBB5_39
cmm_LBB5_28:
        mov rdi, r15
        call native_target
        test rax, rax
        jne cmm_LBB5_52
        jmp cmm_LBB5_39
cmm_LBB5_29:
        cmp byte[rbx + 1], 58
        jne cmm_LBB5_32
        mov al, byte[rbx + 2]
        cmp al, 47
        sete cl
        mov dword[rbp - 44], ecx
        cmp dword[extra_mode], 0
        je cmm_LBB5_39
        mov cl, 1
        mov dword[rbp - 44], ecx
        mov r15, rbx
        cmp al, 47
        je cmm_LBB5_28
        jmp cmm_LBB5_33
cmm_LBB5_32:
        cmp dword[extra_mode], 0
        je cmm_LBB5_38
cmm_LBB5_33:
        push 1
        pop rcx
        push -5
        pop rax
        mov esi, 66013
        mov rdx, rbx
cmm_LBB5_34:
        dec rcx
        dec eax
        dec esi
        cmp byte[rdx], 0
        lea rdx, [rdx + 1]
        jne cmm_LBB5_34
        neg rcx
        cmp ecx, 4090
        ja cmm_LBB5_37
        movsxd rdx, dword[sys_used]
        mov edi, edx
        sub edi, esi
        cmp edi, -66018
        jae cmm_LBB5_53
cmm_LBB5_37:
        xor r15d, r15d
        jmp cmm_LBB5_52
cmm_LBB5_38:
        mov dword[rbp - 44], 0
cmm_LBB5_39:
        lea r13, [game_targets+8]
cmm_LBB5_40:
        mov rdi, qword[r13 - 8]
        test rdi, rdi
        je cmm_LBB5_43
        mov rsi, rbx
        call same
        test eax, eax
        jne cmm_LBB5_45
        add r13, 16
        jmp cmm_LBB5_40
cmm_LBB5_43:
        cmp dword[extra_mode], 0
        sete al
        mov ecx, dword[rbp - 44]
        and cl, al
        cmp cl, 1
        jne cmm_LBB5_50
        mov rdi, rbx
        call native_target
        mov r15, rax
        jmp cmm_LBB5_51
cmm_LBB5_45:
        test r14, r14
        je cmm_LBB5_49
        cmp dword[extra_mode], 0
        je cmm_LBB5_49
        cmp byte[r14], 47
        jne cmm_LBB5_49
        xor r15d, r15d
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB5_51
cmm_LBB5_49:
        mov r15, qword[r13]
        jmp cmm_LBB5_51
cmm_LBB5_50:
        xor r15d, r15d
cmm_LBB5_51:
        lea r13, [rows]
cmm_LBB5_52:
        mov qword[r12 + r13 + 32], r15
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
cmm_LBB5_53:
        lea r15, [sys_paths]
        add r15, rdx
        xor esi, esi
        lea rdi, [cmm_L_str_13]
cmm_LBB5_54:
        cmp rsi, 5
        je cmm_LBB5_56
        mov r8b, byte[rsi + rdi]
        mov byte[r15 + rsi], r8b
        inc rsi
        jmp cmm_LBB5_54
cmm_LBB5_56:
        push -1
        pop rsi
cmm_LBB5_57:
        cmp rcx, rsi
        je cmm_LBB5_59
        mov dil, byte[rbx + rsi + 1]
        mov byte[r15 + rsi + 6], dil
        inc rsi
        jmp cmm_LBB5_57
cmm_LBB5_59:
        sub edx, eax
        mov dword[sys_used], edx
        mov dword[rbp - 44], 0
        jmp cmm_LBB5_28
load_catalog:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [game_ini]
        mov edx, 65536
        mov rsi, rbx
        call load_bounded
        test rax, rax
        jle cmm_LBB6_1
        mov byte[rax + rbx], 0
        mov dword[list_pos], 32
        mov dword[default_icon], 35
        mov cl, byte[game_ini]
        xor cl, -17
        mov dl, byte[game_ini+1]
        xor dl, -69
        mov sil, byte[game_ini+2]
        xor sil, -65
        or sil, dl
        lea r15, [game_ini+3]
        or sil, cl
        cmovne r15, rbx
        cmp rax, 3
        cmovb r15, rbx
        push 1
        pop r12
cmm_LBB6_3:
        lea rsi, [r15 + 1]
        mov rax, r15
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
        mov r15, rsi
        mov edx, ecx
cmm_LBB6_7:
        test dl, dl
        je cmm_LBB6_12
        movzx edx, dl
        cmp edx, 10
        je cmm_LBB6_11
        cmp edx, 13
        je cmm_LBB6_11
        mov dl, byte[r15]
        inc r15
        jmp cmm_LBB6_7
cmm_LBB6_11:
        mov byte[r15 - 1], 0
        mov cl, byte[rax]
        jmp cmm_LBB6_13
cmm_LBB6_12:
        dec r15
cmm_LBB6_13:
        cmp cl, 35
        je cmm_LBB6_3
        movzx edx, cl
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
        mov r13d, dword[group_count]
        mov rdi, rax
        mov esi, ecx
        call process_sections
        xor r12d, r12d
        cmp r13d, dword[group_count]
        sete r12b
cmm_LBB6_28:
        test al, al
        jne cmm_LBB6_3
        jmp cmm_LBB6_31
cmm_LBB6_25:
        mov byte[rsi - 1], 0
        test r12d, r12d
        je cmm_LBB6_27
        mov rdi, rax
        call load_ini_config
        jmp cmm_LBB6_3
cmm_LBB6_27:
        mov rdi, rsi
        mov rsi, rax
        call draw_icons_from_section
        xor r12d, r12d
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
        mov qword[argument_base], rbx
        push 1
        pop r14
        jmp cmm_LBB6_31
cmm_LBB6_1:
        xor r14d, r14d
cmm_LBB6_31:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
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
        mov esi, 320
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
        js cmm_LBB10_11
        cmp dword[count], edi
        jle cmm_LBB10_11
        mov rax, qword[items]
        mov ecx, edi
        imul rsi, rcx, 40
        mov rdx, qword[rax + rsi + 32]
        test rdx, rdx
        je cmm_LBB10_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[rax + rsi + 12]
        mov rcx, qword[argument_base]
        add rcx, rdi
        test rdi, rdi
        cmove rcx, rdi
        lea rdi, [autorun_argument]
        cmp rcx, rdi
        jne cmm_LBB10_6
        lea rbx, [rax + rsi]
        add rbx, 32
        call autorun_path
        mov rcx, rax
        mov rdx, qword[rbx]
cmm_LBB10_6:
        push 10
        pop rdi
        xor esi, esi
        xor r8d, r8d
        call cmm_call
        and qword[status], 0
        cmp rax, -2
        lea rsp, [rsp + 8]
        pop rbx
        pop rbp
        jne cmm_LBB10_8
        lea rax, [cmm_L_str_7]
        jmp cmm_LBB10_10
cmm_LBB10_3:
        lea rax, [cmm_L_str_6]
        jmp cmm_LBB10_10
cmm_LBB10_8:
        test rax, rax
        js cmm_LBB10_9
cmm_LBB10_11:
        ret
cmm_LBB10_9:
        lea rax, [cmm_L_str_8]
cmm_LBB10_10:
        mov qword[status], rax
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
        sub rsp, 136
        mov rbx, rdi
        test rdi, rdi
        je cmm_LBB15_34
        lea rdi, [rbx - 4]
        push -1
        pop rax
cmm_LBB15_2:
        inc eax
        cmp byte[rdi + 4], 0
        lea rdi, [rdi + 1]
        jne cmm_LBB15_2
        cmp eax, 3
        jb cmm_LBB15_30
        lea rsi, [cmm_L_str_9]
        call same
        test eax, eax
        je cmm_LBB15_30
        mov rdi, rbx
        call panel_load_font
        test rax, rax
        jle cmm_LBB15_8
        mov rcx, rdx
        shr rcx, 32
        jne cmm_LBB15_8
        mov qword[font_data], rax
        mov dword[font_bytes], edx
cmm_LBB15_8:
        lea rsi, [cmm_L__const_main_kfont_title]
        push 16
        pop rcx
        lea rdi, [rbp - 176]
        rep movsq
        push 14
        pop rcx
cmm_LBB15_9:
        mov al, byte[rbx + rcx - 14]
        test al, al
        je cmm_LBB15_12
        cmp rcx, 126
        ja cmm_LBB15_12
        mov byte[rbp + rcx - 176], al
        inc rcx
        jmp cmm_LBB15_9
cmm_LBB15_30:
        lea rsi, [cmm_L_str_10]
        mov rdi, rbx
        call same
        test eax, eax
        je cmm_LBB15_31
        mov dword[extra_mode], 1
        jmp cmm_LBB15_32
cmm_LBB15_34:
        and dword[extra_mode], 0
        lea rcx, [system_view+44]
        lea rax, [system_view+24]
        xor r15d, r15d
        jmp cmm_LBB15_36
cmm_LBB15_12:
        mov byte[rbp + rcx - 176], 0
        push 13
        pop rbx
        push 35
        pop rsi
        lea rdx, [rbp - 176]
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 20644368
        mov ecx, 6553815
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 15
        pop rbx
        push -1
        pop r14
cmm_LBB15_13:
        call draw_preview
cmm_LBB15_14:
        mov esi, 2051
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB15_52
        mov r15, rax
        test r15b, 1
        jne cmm_LBB15_16
        test r15b, 2
        je cmm_LBB15_13
        call read_click
        cmp eax, 1835007
        ja cmm_LBB15_14
        movzx eax, ax
        cmp eax, 69
        jbe cmm_LBB15_23
        lea ecx, [rax - 80]
        cmp ecx, 69
        jbe cmm_LBB15_25
        lea ecx, [rax - 168]
        cmp ecx, 69
        jbe cmm_LBB15_27
        lea ecx, [rax - 330]
        cmp ecx, 139
        ja cmm_LBB15_14
        jmp cmm_LBB15_29
cmm_LBB15_16:
        call read_scan
        cmp eax, 1
        je cmm_LBB15_52
        cmp eax, 15
        je cmm_LBB15_18
        bt r15d, 11
        jae cmm_LBB15_14
        jmp cmm_LBB15_13
cmm_LBB15_18:
        xor byte[active_tab], 1
        jmp cmm_LBB15_13
cmm_LBB15_23:
        xor byte[bold], 1
        jmp cmm_LBB15_13
cmm_LBB15_25:
        xor byte[smooth], 1
        jmp cmm_LBB15_13
cmm_LBB15_27:
        xor byte[colored], 1
        jmp cmm_LBB15_13
cmm_LBB15_29:
        xor ecx, ecx
        cmp eax, 400
        setae cl
        mov dword[active_tab], ecx
        jmp cmm_LBB15_13
cmm_LBB15_31:
        lea rsi, [cmm_L_str_11]
        mov rdi, rbx
        call same
        mov dword[extra_mode], eax
        test eax, eax
        je cmm_LBB15_35
cmm_LBB15_32:
        lea rcx, [games_view+44]
        mov r15b, 1
        lea rax, [games_view+24]
cmm_LBB15_36:
        movsxd r14, dword[rcx]
        mov rdi, qword[rax]
        lea rsi, [icons]
        mov rdx, r14
        call load_bounded
        xor ecx, ecx
        cmp rax, r14
        sete cl
        mov dword[have_icons], ecx
        mov eax, 750
        mov r14d, 700
        push 84
        pop r12
        mov dword[item_h], r12d
        mov dword[item_w], r12d
        mov dword[column_max], 8
        test r15b, r15b
        cmovne r14d, eax
        mov dword[window_width], r14d
        je cmm_LBB15_37
        mov r13, qword[games_view+16]
        mov qword[window_title], r13
        or dword[selection], -1
        mov rdi, rbx
        call load_catalog
        test eax, eax
        je cmm_LBB15_38
        mov eax, dword[list_pos]
        mov r14d, dword[window_width]
        jmp cmm_LBB15_42
cmm_LBB15_37:
        mov r13, qword[system_view+16]
        mov qword[window_title], r13
        or dword[selection], -1
cmm_LBB15_38:
        cmp dword[extra_mode], 0
        je cmm_LBB15_39
cmm_LBB15_52:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB15_39:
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
cmm_LBB15_42:
        lea ecx, [rax - 300]
        xor edx, edx
        cmp eax, 301
        cmovl ecx, edx
        mov dword[scroll_range], ecx
        add ecx, 268
        mov eax, 71824
        xor edx, edx
        idiv ecx
        mov dword[thumb_height], eax
        lea eax, [r14 - 28]
        mov dword[bar_x], eax
        mov dword[heading_x], 262
        mov ecx, 13107362
        test r15b, r15b
        je cmm_LBB15_46
        push 8
        pop rbx
        push -1
        pop rcx
        mov rdx, qword[window_title]
cmm_LBB15_44:
        add ebx, -8
        cmp byte[rdx + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB15_44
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
cmm_LBB15_46:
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
cmm_LBB15_47:
        call DrawList
cmm_LBB15_48:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        jne cmm_LBB15_49
        call read_click
        mov edi, eax
        call EventButton
        jmp cmm_LBB15_50
cmm_LBB15_49:
        call read_scan
        mov edi, eax
        call ProcessKey
cmm_LBB15_50:
        test eax, eax
        je cmm_LBB15_48
        jmp cmm_LBB15_47
cmm_LBB15_35:
        lea rsi, [cmm_L_str_12]
        mov rdi, rbx
        call same
        test eax, eax
        setne r15b
        lea rcx, [games_view+24]
        lea rax, [system_view+24]
        cmovne rax, rcx
        lea rdx, [games_view+44]
        lea rcx, [system_view+44]
        cmovne rcx, rdx
        jmp cmm_LBB15_36
native_target:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14, rdi
        xor ebx, ebx
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB16_6
        mov r15, rax
        xor ebx, ebx
        push 5
        pop rdi
        lea rdx, [rbp - 40]
        push 8
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r12, 8
        jne cmm_LBB16_6
        xor ebx, ebx
        lea rax, [cmm_L_str_14]
        xor ecx, ecx
cmm_LBB16_3:
        cmp rcx, 8
        je cmm_LBB16_4
        mov dl, byte[rbp + rcx - 40]
        lea rsi, [rcx + 1]
        cmp dl, byte[rcx + rax]
        mov rcx, rsi
        je cmm_LBB16_3
        jmp cmm_LBB16_6
cmm_LBB16_4:
        mov rbx, r14
cmm_LBB16_6:
        mov rax, rbx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
draw_preview:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        push 27
        pop rbx
        xor edi, edi
        xor esi, esi
        mov edx, 528
        mov ecx, ebx
        mov r8d, 14475495
        call panel_box
        push 1
        pop rcx
        xor edi, edi
        mov esi, ebx
        mov edx, 528
        mov r8d, 10660020
        call panel_box
        push 28
        pop rbx
        xor edi, edi
        mov esi, ebx
        mov edx, 528
        mov ecx, 287
        mov r8d, 16777215
        call panel_box
        mov esi, dword[bold]
        push 9
        pop rdi
        call draw_checkbox
        mov esi, dword[smooth]
        push 81
        pop rdi
        call draw_checkbox
        mov esi, dword[colored]
        mov edi, 169
        call draw_checkbox
        lea rcx, [cmm_L_str_15]
        push 30
        pop rdi
        push 6
        pop rsi
        mov edx, 1184274
        call draw_text
        imul edi, dword[active_tab], 70
        add edi, 335
        push 24
        pop rsi
        push 60
        pop rdx
        push 4
        pop rcx
        mov r8d, 14961820
        call panel_box
        cmp dword[active_tab], 0
        je cmm_LBB17_6
        push 16
        pop rdi
        call change_size
        test eax, eax
        je cmm_LBB17_20
        xor r15d, r15d
        push 20
        pop r12
        mov r14d, r12d
        xor r13d, r13d
cmm_LBB17_3:
        cmp r13d, 255
        ja cmm_LBB17_22
        cmp ebx, 314
        jg cmm_LBB17_22
        movzx edx, r13b
        mov edi, r14d
        mov esi, ebx
        xor ecx, ecx
        call symbol
        mov eax, dword[glyph_height]
        add r14d, eax
        add r14d, 2
        add eax, 2
        cmp r14d, 498
        cmovge r14d, r12d
        cmovl eax, r15d
        add ebx, eax
        inc r13d
        jmp cmm_LBB17_3
cmm_LBB17_6:
        lea rsi, [cmm_L__const_DrawPreviewPhrase_line]
        push 43
        pop rcx
        lea rdi, [rbp - 96]
        rep movsb
        push 40
        pop r14
        push 10
        pop r15
cmm_LBB17_7:
        cmp r15, 21
        ja cmm_LBB17_19
        cmp r14d, 314
        jg cmm_LBB17_19
        mov edi, r15d
        call change_size
        test eax, eax
        je cmm_LBB17_14
        movzx ecx, r15b
        mov eax, ecx
        mov dl, 10
        div dl
        movzx edx, ah
        add al, 48
        mov byte[rbp - 69], al
        or dl, 48
        mov byte[rbp - 68], dl
        add cl, 16
        movzx eax, cl
        mov cl, 17
        div cl
        movzx r13d, al
        lea rbx, [rbp - 96]
        push 14
        pop r12
cmm_LBB17_11:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB17_13
        cmp r12d, 528
        jge cmm_LBB17_13
        cmp dword[colored], 0
        je cmm_LBB17_16
        lea rcx, [DrawPreviewPhrase.pal]
        mov ecx, dword[rcx + 4*r15 - 40]
        jmp cmm_LBB17_18
cmm_LBB17_16:
        xor ecx, ecx
cmm_LBB17_18:
        movzx edx, al
        mov edi, r12d
        mov esi, r14d
        call symbol
        add eax, r12d
        mov r12d, dword[bold]
        test r12d, r12d
        cmovne r12d, r13d
        add r12d, eax
        inc rbx
        jmp cmm_LBB17_11
cmm_LBB17_13:
        mov eax, dword[glyph_height]
        add r14d, eax
        add r14d, 3
cmm_LBB17_14:
        inc r15
        jmp cmm_LBB17_7
cmm_LBB17_19:
        cmp r14d, 40
        jg cmm_LBB17_22
cmm_LBB17_20:
        lea rcx, [cmm_L_str_16]
        push 10
        pop rdi
        push 50
        pop rsi
        mov edx, 16711935
        call draw_text
        jmp cmm_LBB17_21
cmm_LBB17_22:
        cmp dword[smooth], 0
        je cmm_LBB17_21
        push 28
        pop rbx
        lea r14, [frame+87004]
cmm_LBB17_24:
        cmp rbx, 314
        je cmm_LBB17_21
        xor r15d, r15d
cmm_LBB17_26:
        cmp r15, 527
        je cmm_LBB17_27
        mov eax, dword[r14 + 4*r15 - 3004]
        mov edi, dword[r14 + 4*r15 - 3000]
        cmp eax, 16777215
        jne cmm_LBB17_29
        cmp edi, 16777215
        je cmm_LBB17_37
        cmp dword[r14 + 4*r15 - 4], 16777215
        je cmm_LBB17_37
        cmp dword[r14 + 4*r15], 16777215
        jne cmm_LBB17_37
        call mix_white
        mov dword[r14 + 4*r15], eax
        mov dword[r14 + 4*r15 - 3004], eax
        jmp cmm_LBB17_37
cmm_LBB17_29:
        cmp edi, 16777215
        jne cmm_LBB17_37
        cmp dword[r14 + 4*r15 - 4], 16777215
        jne cmm_LBB17_37
        cmp dword[r14 + 4*r15], 16777215
        je cmm_LBB17_37
        mov edi, eax
        call mix_white
        mov dword[r14 + 4*r15 - 4], eax
        mov dword[r14 + 4*r15 - 3000], eax
cmm_LBB17_37:
        inc r15
        jmp cmm_LBB17_26
cmm_LBB17_27:
        inc rbx
        add r14, 3000
        jmp cmm_LBB17_24
cmm_LBB17_21:
        mov edi, 528
        mov esi, 315
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp panel_present
draw_checkbox:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        push 7
        pop rsi
        push 14
        pop rcx
        mov edx, ecx
        mov r8d, 10660020
        call panel_box
        lea edi, [rbx + 1]
        push 8
        pop rsi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call panel_box
        test r14d, r14d
        je cmm_LBB18_1
        add ebx, 3
        push 10
        pop rsi
        push 8
        pop rcx
        mov edi, ebx
        mov edx, ecx
        mov r8d, 1184274
        pop rbx
        pop r14
        pop rbp
        jmp panel_box
cmm_LBB18_1:
        pop rbx
        pop r14
        pop rbp
        ret
change_size:
        xor eax, eax
        cmp edi, 10
        jl cmm_LBB19_11
        mov edx, dword[font_bytes]
        cmp edx, 162
        jb cmm_LBB19_11
        push rbp
        mov rbp, rsp
        mov rcx, qword[font_data]
        lea esi, [4*rdi - 32]
        mov edi, dword[rcx + rsi]
        lea esi, [rdx - 162]
        cmp edi, esi
        ja cmm_LBB19_10
        mov esi, dword[rcx + rdi + 156]
        cmp esi, 6
        jb cmm_LBB19_10
        sub edx, edi
        add edx, -156
        cmp esi, edx
        ja cmm_LBB19_10
        lea edx, [rsi - 6]
        test dl, dl
        je cmm_LBB19_6
cmm_LBB19_10:
        pop rbp
cmm_LBB19_11:
        ret
cmm_LBB19_6:
        add rcx, rdi
        add rcx, 156
        lea edi, [rsi - 2]
        movzx edi, byte[rcx + rdi]
        dec esi
        mov r9d, edx
        shr r9d, 8
        mov dword[glyph_width], edi
        mov r8b, byte[rcx + rsi]
        movzx esi, r8b
        mov dword[glyph_height], esi
        mov dword[glyph_stride], r9d
        test edi, edi
        je cmm_LBB19_10
        test r8b, r8b
        je cmm_LBB19_10
        shr edx, 5
        imul esi, edi
        cmp edx, esi
        jb cmm_LBB19_10
        add rcx, 4
        mov qword[glyphs], rcx
        push 1
        pop rax
        jmp cmm_LBB19_10
symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp edx, 9
        je cmm_LBB20_31
        cmp edx, 32
        jne cmm_LBB20_3
        mov eax, dword[glyph_width]
        shr eax, 2
        inc eax
        jmp cmm_LBB20_32
cmm_LBB20_31:
        mov eax, dword[glyph_width]
        jmp cmm_LBB20_32
cmm_LBB20_3:
        mov r8, qword[glyphs]
        mov eax, dword[glyph_stride]
        cmp dl, -81
        jg cmm_LBB20_5
        or dl, 64
        jmp cmm_LBB20_19
cmm_LBB20_5:
        mov r9d, edx
        and r9b, -16
        cmp r9b, -32
        jne cmm_LBB20_7
        or dl, 16
cmm_LBB20_19:
        movzx edx, dl
        imul rax, rdx
        add r8, rax
        mov eax, dword[glyph_height]
        mov qword[rbp - 48], rax
        mov r9d, dword[glyph_width]
        mov r10d, dword[bold]
        mov edi, edi
        mov edx, esi
        mov rax, rdx
        mov qword[rbp - 56], rdx
        imul r11, rdx, 750
        lea rbx, [r11 + rdi]
        inc rbx
        add r11, rdi
        xor r14d, r14d
        lea r15, [frame]
        xor esi, esi
        xor eax, eax
cmm_LBB20_20:
        mov rdx, qword[rbp - 56]
        add edx, esi
        cmp edx, 314
        ja cmm_LBB20_33
        cmp rsi, qword[rbp - 48]
        jae cmm_LBB20_33
        mov qword[rbp - 64], rsi
        xor edx, edx
cmm_LBB20_23:
        lea r12, [rdi + rdx]
        cmp r12, 527
        ja cmm_LBB20_25
        cmp rdx, r9
        jae cmm_LBB20_25
        lea esi, [r14 + rdx]
        mov r13d, esi
        shr r13d, 3
        movzx r13d, byte[r8 + r13]
        and esi, 7
        bt r13d, esi
        jae cmm_LBB20_30
        cmp edx, eax
        cmovg eax, edx
        lea esi, [r11 + rdx]
        mov dword[r15 + 4*rsi], ecx
        cmp r12, 526
        ja cmm_LBB20_30
        test r10d, r10d
        je cmm_LBB20_30
        lea esi, [rbx + rdx]
        mov dword[r15 + 4*rsi], ecx
cmm_LBB20_30:
        inc rdx
        jmp cmm_LBB20_23
cmm_LBB20_25:
        mov rsi, qword[rbp - 64]
        inc rsi
        add r14, r9
        mov edx, 750
        add rbx, rdx
        add r11, rdx
        jmp cmm_LBB20_20
cmm_LBB20_33:
        cmp eax, 1
        adc eax, 0
cmm_LBB20_32:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB20_7:
        cmp dl, -16
        je cmm_LBB20_8
        movzx r9d, dl
        cmp r9d, 245
        je cmm_LBB20_18
        cmp r9d, 242
        je cmm_LBB20_15
        cmp r9d, 243
        je cmm_LBB20_16
        cmp r9d, 244
        je cmm_LBB20_17
        cmp r9d, 241
        jne cmm_LBB20_19
        mov dl, -72
        jmp cmm_LBB20_19
cmm_LBB20_15:
        mov dl, 69
        jmp cmm_LBB20_19
cmm_LBB20_17:
        mov dl, 73
        jmp cmm_LBB20_19
cmm_LBB20_16:
        mov dl, -70
        jmp cmm_LBB20_19
cmm_LBB20_18:
        mov dl, -65
        jmp cmm_LBB20_19
cmm_LBB20_8:
        mov dl, -88
        jmp cmm_LBB20_19
mix_white:
        push rbp
        mov rbp, rsp
        mov r8w, 255
        xor esi, esi
        xor ecx, ecx
cmm_LBB21_1:
        cmp ecx, 24
        jae cmm_LBB21_2
        mov eax, edi
        shr eax, cl
        movzx eax, al
        imul eax, eax, 55
        xor edx, edx
        div r8w
        add eax, 200
        movzx eax, ax
        shl eax, cl
        or esi, eax
        add ecx, 8
        jmp cmm_LBB21_1
cmm_LBB21_2:
        mov eax, esi
        pop rbp
        ret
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
        db 46,107,102,0
cmm_L_str_10:
        db 47,115,121,115,47,115,101,116,116,105,110,103,115,47,97,112,112,95,112,108,117,115,46,105,110,105,0
cmm_L_str_11:
        db 47,115,101,116,116,105,110,103,115,47,97,112,112,95,112,108,117,115,46,105,110,105,0
cmm_L_str_12:
        db 47,115,101,116,116,105,110,103,115,47,103,97,109,101,115,46,105,110,105,0
cmm_L_str_13:
        db 47,83,89,83,47,0
cmm_L_str_14:
        db 75,54,52,65,80,80,48,49,0
        align 16
cmm_L__const_main_kfont_title:
        db 70,111,110,116,32,112,114,101,118,105,101,119,58,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
cmm_L_str_15:
        db 66,111,108,100,32,32,32,32,32,83,109,111,111,116,104,32,32,32,32,32,67,111,108,111,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,80,104,114,97,115,101,32,32,32,67,104,97,114,115,0
cmm_L_str_16:
        db 70,111,110,116,32,105,115,32,110,111,116,32,108,111,97,100,101,100,46,0
        align 16
DrawPreviewPhrase.pal:
        dd 5128531
        dd 5718396
        dd 9003835
        dd 8491350
        dd 52428
        dd 2806374
        dd 14680268
        dd 301305
        dd 12823029
        dd 16761344
        dd 16734262
        dd 10520250
        align 16
cmm_L__const_DrawPreviewPhrase_line:
        db 144,160,167,172,165,224,32,232,224,168,228,226,160,47,102,111,110,116,32,115,105,122,101,32,105,115,32,48,48,32,175,168,170,225,165,171,165,169,47,112,120,46,0
align 16
cmm_initial:
        align 4
        smooth = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        colored = cmm_rw + ($ - cmm_initial)
        dd 1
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
        rb 65537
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
        align 8
font_data:
        rb 8
        align 4
font_bytes:
        rb 4
        align 4
extra_mode:
        rb 4
        align 4
sys_used:
        rb 4
        align 16
sys_paths:
        rb 66017
        align 4
active_tab:
        rb 4
        align 4
bold:
        rb 4
        align 4
glyph_height:
        rb 4
        align 4
glyph_width:
        rb 4
        align 4
glyph_stride:
        rb 4
        align 8
glyphs:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
