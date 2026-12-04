; Generated native x86-64 assembly.
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kol_table_LBB0_1:
        cmp rdx, rcx
        je kol_table_LBB0_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp kol_table_LBB0_1
kol_table_LBB0_2:
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kol_table_LBB1_1:
        cmp rdx, rcx
        je kol_table_LBB1_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp kol_table_LBB1_1
kol_table_LBB1_2:
        pop rbp
        ret
table_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 7841600
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kol_table_LBB2_128
        mov qword[storage], rax
        mov rdi, rax
        call empty_sheet
        call reset_view
        cmp byte[rbx], 0
        je kol_table_LBB2_3
        mov rdi, rbx
        call set_path
        push 1
        pop rdi
        call perform
        jmp kol_table_LBB2_4
kol_table_LBB2_3:
        lea rdi, [kol_table_L_str]
        call set_path
kol_table_LBB2_4:
        push 1
        pop r12
        lea r14, [col_edge]
kol_table_LBB2_5:
        cmp byte[finished], 0
        jne kol_table_LBB2_128
        test r12d, r12d
        je kol_table_LBB2_44
        mov rbx, qword[storage]
        lea rdi, [rbx + 2665872]
        mov esi, dword[left_col]
        push 30
        pop rdx
        mov ecx, 701
        mov r8, r14
        lea r9, [visible_cols]
        call fill_edges
        mov qword[rbp - 128], rbx
        lea rdi, [rbx + 2666070]
        mov esi, dword[top_row]
        push 21
        pop rdx
        mov ecx, 430
        lea r8, [row_edge]
        lea r9, [visible_rows]
        call fill_edges
        xor edi, edi
        xor esi, esi
        mov edx, 718
        mov ecx, 490
        mov r8d, 15329251
        call box
        xor edi, edi
        xor esi, esi
        mov edx, 701
        mov ecx, 430
        mov r8d, 10526880
        call box
        push 1
        pop rdi
        mov esi, edi
        push 28
        pop rdx
        push 19
        pop rcx
        mov r8d, 15329251
        call box
        mov eax, dword[current_row]
        mov ecx, dword[anchor_row]
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        mov dword[rbp - 108], edx
        cmovg ecx, eax
        mov dword[rbp - 112], ecx
        mov ecx, dword[current_col]
        mov edx, dword[anchor_col]
        cmp ecx, edx
        mov esi, edx
        cmovl esi, ecx
        mov dword[rbp - 104], esi
        cmovg edx, ecx
        mov dword[rbp - 48], edx
        cmp dword[drag], 4
        jne kol_table_LBB2_9
        mov edx, dword[fill_row]
        cmp eax, edx
        mov esi, edx
        cmovl esi, eax
        mov dword[rbp - 108], esi
        cmovg edx, eax
        mov dword[rbp - 112], edx
        mov eax, dword[fill_col]
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        mov dword[rbp - 104], edx
        cmovg eax, ecx
        mov dword[rbp - 48], eax
kol_table_LBB2_9:
        xor r13d, r13d
kol_table_LBB2_10:
        mov eax, dword[visible_cols]
        cmp r13, rax
        jae kol_table_LBB2_16
        mov r15d, dword[left_col]
        add r15d, r13d
        mov eax, 12895674
        mov r8d, 15329251
        cmp r15d, dword[rbp - 48]
        jbe kol_table_LBB2_13
        mov eax, 15329251
kol_table_LBB2_13:
        mov rcx, r14
        mov r14d, dword[r14 + 4*r13]
        mov ebx, dword[rcx + 4*r13 + 4]
        mov r12d, ebx
        sub r12d, r14d
        lea edx, [r12 - 1]
        cmp r15d, dword[rbp - 104]
        cmovae r8d, eax
        mov edi, r14d
        xor esi, esi
        push 20
        pop rcx
        call box
        lea rdi, [rbp - 140]
        mov esi, r15d
        call column_text
        shl eax, 3
        sub r12d, eax
        mov eax, r12d
        cdq
        push 2
        pop rsi
        idiv esi
        cmp eax, 3
        jge kol_table_LBB2_15
        mov eax, esi
kol_table_LBB2_15:
        inc r13
        add eax, r14d
        dec ebx
        mov edi, eax
        mov edx, ebx
        push 21
        pop rcx
        lea r8, [rbp - 140]
        call text
        lea r14, [col_edge]
        jmp kol_table_LBB2_10
kol_table_LBB2_16:
        xor edx, edx
kol_table_LBB2_17:
        mov eax, dword[visible_rows]
        cmp rdx, rax
        jae kol_table_LBB2_34
        mov eax, dword[top_row]
        lea r12d, [rdx + rax]
        lea rcx, [row_edge]
        mov esi, dword[rcx + 4*rdx]
        mov qword[rbp - 56], rsi
        mov ebx, dword[rcx + 4*rdx + 4]
        mov r13d, ebx
        sub r13d, esi
        mov ecx, edx
        inc rdx
        mov qword[rbp - 152], rdx
        lea esi, [rax + rcx]
        inc esi
        lea rdi, [rbp - 140]
        call uint_text
        mov r15d, eax
        mov qword[rbp - 120], r13
        lea ecx, [r13 - 1]
        cmp r12d, dword[rbp - 108]
        setae al
        mov qword[rbp - 64], r12
        cmp r12d, dword[rbp - 112]
        setbe dl
        and dl, al
        mov byte[rbp - 92], dl
        mov r8d, 15329251
        mov eax, 12895674
        cmovne r8d, eax
        xor edi, edi
        mov r13, qword[rbp - 56]
        mov esi, r13d
        push 29
        pop r12
        mov edx, r12d
        mov dword[rbp - 80], ecx
        call box
        shl r15d, 3
        push 30
        pop rdi
        sub edi, r15d
        sar edi, 1
        cmp edi, 3
        push 2
        pop rax
        cmovl edi, eax
        lea esi, [r13 + 2]
        lea ecx, [rbx - 1]
        mov dword[rbp - 68], esi
        mov edx, r12d
        mov dword[rbp - 88], ecx
        lea r8, [rbp - 140]
        call text
        lea eax, [rbx - 2]
        mov dword[rbp - 84], eax
        add ebx, -5
        mov qword[rbp - 160], rbx
        xor r12d, r12d
kol_table_LBB2_19:
        mov eax, dword[visible_cols]
        cmp r12, rax
        jae kol_table_LBB2_33
        mov r13d, dword[left_col]
        add r13, r12
        mov r15d, dword[r14 + 4*r12]
        mov r14d, dword[r14 + 4*r12 + 4]
        mov ebx, r14d
        sub ebx, r15d
        cmp r13d, dword[rbp - 48]
        mov r8d, 14737663
        mov eax, 16777215
        cmova r8d, eax
        cmp r13d, dword[rbp - 104]
        cmovb r8d, eax
        cmp byte[rbp - 92], 0
        cmove r8d, eax
        lea edx, [rbx - 1]
        mov edi, r15d
        mov rsi, qword[rbp - 56]
        mov dword[rbp - 44], edx
        mov ecx, dword[rbp - 80]
        call box
        mov rax, qword[rbp - 64]
        cmp eax, dword[current_row]
        jne kol_table_LBB2_29
        cmp ebx, 4
        jl kol_table_LBB2_29
        cmp r13d, dword[current_col]
        jne kol_table_LBB2_29
        cmp dword[rbp - 120], 4
        jl kol_table_LBB2_29
        mov edi, r15d
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 44]
        push 1
        pop rcx
        mov r8d, 3166086
        call box
        mov edi, r15d
        mov rsi, qword[rbp - 56]
        push 1
        pop rdx
        mov ecx, dword[rbp - 80]
        mov r8d, 3166086
        call box
        lea edi, [r14 - 2]
        mov rsi, qword[rbp - 56]
        push 1
        pop rdx
        mov ecx, dword[rbp - 80]
        mov r8d, 3166086
        call box
        mov edi, r15d
        mov esi, dword[rbp - 84]
        mov edx, dword[rbp - 44]
        push 1
        pop rcx
        mov r8d, 3166086
        call box
        mov rax, qword[rbp - 64]
        cmp eax, dword[anchor_row]
        jne kol_table_LBB2_29
        cmp r13d, dword[anchor_col]
        jne kol_table_LBB2_29
        cmp ebx, 6
        jb kol_table_LBB2_29
        cmp dword[rbp - 120], 6
        jb kol_table_LBB2_29
        lea edi, [r14 - 5]
        mov rsi, qword[rbp - 160]
        push 4
        pop rcx
        mov edx, ecx
        mov r8d, 3166086
        call box
kol_table_LBB2_29:
        cmp dword[show_formulas], 0
        je kol_table_LBB2_31
        mov eax, r13d
        imul rcx, qword[rbp - 64], 26928
        add rcx, qword[rbp - 128]
        imul r8, rax, 272
        add r8, rcx
        jmp kol_table_LBB2_32
kol_table_LBB2_31:
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        lea rcx, [rbp - 192]
        call formatted_cell
        mov r8, rax
kol_table_LBB2_32:
        add r15d, 4
        add r14d, -2
        mov edi, r15d
        mov esi, dword[rbp - 68]
        mov edx, r14d
        mov ecx, dword[rbp - 88]
        call text
        inc r12
        lea r14, [col_edge]
        jmp kol_table_LBB2_19
kol_table_LBB2_33:
        mov rdx, qword[rbp - 152]
        jmp kol_table_LBB2_17
kol_table_LBB2_34:
        mov edi, 704
        push 21
        pop rsi
        push 10
        pop rbx
        mov edx, ebx
        mov ecx, 409
        mov r8d, 16777215
        call box
        imul eax, dword[top_row], 396
        xor edx, edx
        push 99
        pop r14
        div r14d
        lea esi, [rax + 21]
        mov edi, 704
        mov edx, ebx
        push 12
        pop r15
        mov ecx, r15d
        mov r8d, 12895674
        call box
        push 30
        pop rdi
        mov esi, 433
        mov edx, 671
        mov ecx, ebx
        mov r8d, 16777215
        call box
        imul eax, dword[left_col], 659
        xor edx, edx
        div r14d
        lea edi, [rax + 30]
        mov esi, 433
        mov edx, r15d
        mov ecx, ebx
        mov r8d, 12895674
        call box
        push 5
        pop rdi
        mov esi, 455
        push 82
        pop rdx
        mov ecx, 490
        lea r15, [kol_table_L_str_35]
        mov r8, r15
        call text
        push 80
        pop rdi
        mov esi, 452
        mov edx, 464
        push 23
        pop r12
        mov ecx, r12d
        mov r8d, 16777215
        call box
        push 84
        pop rdi
        mov esi, 455
        mov edx, 542
        mov ecx, 490
        lea r8, [path]
        call text
        mov edi, 550
        lea rsi, [kol_table_L_str_36]
        call button
        mov edi, 605
        lea rsi, [kol_table_L_str_37]
        call button
        mov edi, 660
        lea rsi, [kol_table_L_str_38]
        call button
        mov r14d, dword[mode]
        lea eax, [r14 - 1]
        cmp eax, 2
        jae kol_table_LBB2_38
        mov ebx, dword[cursor]
        sub ebx, 74
        mov eax, 0
        cmovb ebx, eax
        push 3
        pop rdi
        mov esi, 407
        mov edx, 711
        push 25
        pop rcx
        mov r8d, 3166086
        call box
        push 4
        pop rdi
        mov esi, 408
        mov edx, 709
        mov ecx, r12d
        mov r8d, 16777215
        call box
        cmp r14d, 1
        lea rax, [kol_table_L_str_39]
        cmove r15, rax
        push 8
        pop rdi
        mov esi, 410
        push 106
        pop rdx
        mov ecx, 431
        mov r8, r15
        call text
        cmp byte[edit_selected], 1
        jne kol_table_LBB2_37
        mov edx, dword[edit_length]
        sub edx, ebx
        shl edx, 3
        mov eax, 592
        cmp edx, eax
        cmovge edx, eax
        push 111
        pop rdi
        mov esi, 409
        push 18
        pop rcx
        mov r8d, 14737663
        call box
kol_table_LBB2_37:
        mov r8d, ebx
        lea rax, [edit]
        add r8, rax
        push 111
        pop rdi
        mov esi, 410
        mov edx, 712
        mov ecx, 431
        call text
        mov eax, dword[cursor]
        sub eax, ebx
        lea edi, [8*rax + 111]
        mov esi, 426
        push 7
        pop rdx
        push 1
        pop rcx
        mov r8d, 3166086
        call box
        jmp kol_table_LBB2_43
kol_table_LBB2_38:
        cmp r14d, 3
        jne kol_table_LBB2_40
        mov edi, 130
        mov esi, 196
        mov edx, 458
        push 66
        pop rcx
        mov r8d, 3166086
        call box
        mov edi, 132
        mov esi, 198
        mov edx, 454
        push 62
        pop rcx
        mov r8d, 15329251
        call box
        mov edi, 140
        mov esi, 207
        mov edx, 585
        mov ecx, 250
        lea r8, [kol_table_L_str_40]
        call text
        mov edi, 140
        mov esi, 231
        mov edx, 585
        mov ecx, 255
        lea r8, [kol_table_L_str_41]
        jmp kol_table_LBB2_42
kol_table_LBB2_40:
        mov r8, qword[message]
        test r8, r8
        je kol_table_LBB2_43
        push 5
        pop rdi
        mov esi, 475
        mov edx, 710
        mov ecx, 490
kol_table_LBB2_42:
        call text
kol_table_LBB2_43:
        mov edi, 718
        mov esi, 490
        call present
kol_table_LBB2_44:
        xor eax, eax
        cmp dword[drag], 1
        setae al
        lea rdx, [rax + rax - 1]
        push 15
        pop rdi
        push 27
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kol_table_LBB2_128
        mov r15, rax
        setne r12b
        test r15b, 16
        jne kol_table_LBB2_48
        test r15b, 1
        je kol_table_LBB2_49
        call key_event
        mov ebx, eax
        call table_modifiers
        mov edi, ebx
        mov esi, eax
        call keyboard
        jmp kol_table_LBB2_49
kol_table_LBB2_48:
        and dword[drag], 0
        push 4
        pop rdi
        call request
kol_table_LBB2_49:
        test r15b, 2
        jne kol_table_LBB2_63
kol_table_LBB2_50:
        test r15b, 8
        je kol_table_LBB2_53
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[mode], 0
        jne kol_table_LBB2_53
        mov ecx, dword[top_row]
        sub ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        cmp ecx, 98
        push 98
        pop rax
        cmovge ecx, eax
        mov dword[top_row], ecx
kol_table_LBB2_53:
        movzx r12d, r12b
        cmp dword[drag], 0
        lea r14, [col_edge]
        je kol_table_LBB2_5
        call table_pointer
        bt rax, 32
        jb kol_table_LBB2_69
        cmp dword[drag], 4
        jne kol_table_LBB2_89
        mov edx, dword[fill_row]
        mov edi, dword[current_row]
        mov eax, edx
        xor eax, edi
        mov ebx, dword[fill_col]
        mov r8d, dword[current_col]
        mov ecx, ebx
        xor ecx, r8d
        or ecx, eax
        je kol_table_LBB2_89
        mov dword[rbp - 68], r12d
        cmp edx, edi
        mov r12d, edi
        cmovl r12d, edx
        mov eax, r8d
        mov r9d, edi
        mov dword[rbp - 128], edx
        cmovg r9d, edx
        cmp ebx, r8d
        mov ecx, r8d
        cmovl ecx, ebx
        mov dword[rbp - 44], ecx
        mov dword[rbp - 120], ebx
        cmovle ebx, r8d
        mov rdx, qword[storage]
        mov qword[rbp - 104], rdi
        imul rcx, rdi, 26928
        add rcx, rdx
        imul rax, rax, 272
        add rax, rcx
        mov qword[rbp - 56], rax
        mov qword[rbp - 64], rdx
        lea r13, [rdx + 2666272]
        mov dword[rbp - 84], r8d
        mov eax, r8d
        neg eax
        mov qword[rbp - 80], rax
        mov ecx, r12d
        mov dword[rbp - 48], r9d
        mov dword[rbp - 88], r12d
kol_table_LBB2_58:
        cmp ecx, r9d
        ja kol_table_LBB2_78
        mov eax, ecx
        mov dword[rbp - 92], ecx
        mov r12d, ecx
        sub r12d, dword[rbp - 104]
        imul r15, rax, 26928
        add r15, r13
        mov eax, dword[rbp - 44]
        mov r14d, eax
kol_table_LBB2_60:
        cmp r14d, ebx
        ja kol_table_LBB2_62
        mov eax, r14d
        imul rdi, rax, 272
        add rdi, r15
        mov rax, qword[rbp - 80]
        lea edx, [rax + r14]
        mov rsi, qword[rbp - 56]
        mov ecx, r12d
        call translated
        inc r14d
        test eax, eax
        jne kol_table_LBB2_60
        jmp kol_table_LBB2_87
kol_table_LBB2_62:
        mov ecx, dword[rbp - 92]
        inc ecx
        lea r14, [col_edge]
        mov r12d, dword[rbp - 88]
        mov r9d, dword[rbp - 48]
        jmp kol_table_LBB2_58
kol_table_LBB2_63:
        call click_event
        test eax, eax
        js kol_table_LBB2_50
        cmp dword[mode], 0
        jne kol_table_LBB2_50
        mov r14d, eax
        movzx ebx, r14w
        lea eax, [r14 - 29622272]
        cmp eax, 1572863
        ja kol_table_LBB2_80
        lea eax, [rbx - 550]
        cmp eax, 49
        ja kol_table_LBB2_92
        push 2
        jmp kol_table_LBB2_68
kol_table_LBB2_69:
        movzx r14d, ax
        shr eax, 16
        mov r15d, dword[drag]
        mov ecx, r15d
        and ecx, -2
        cmp ecx, 2
        jne kol_table_LBB2_72
        cmp r15d, 2
        cmove eax, r14d
        mov ecx, 204
        mov edx, 335
        cmove ecx, edx
        mov edx, 2666070
        mov esi, 2665872
        cmove rdx, rsi
        add eax, dword[drag_size]
        sub eax, dword[drag_origin]
        cmp eax, 16
        push 15
        pop rsi
        cmovl eax, esi
        cmp ecx, eax
        cmovb eax, ecx
        add rdx, qword[storage]
        mov esi, dword[drag_index]
        movzx edi, word[rdx + 2*rsi]
        xor ecx, ecx
        cmp eax, edi
        lea r14, [col_edge]
        je kol_table_LBB2_91
        mov word[rdx + 2*rsi], ax
        mov byte[dirty], 1
        and qword[message], 0
        jmp kol_table_LBB2_90
kol_table_LBB2_72:
        mov esi, dword[visible_rows]
        lea rdi, [row_edge]
        mov edx, eax
        call hit_index
        mov ebx, eax
        mov esi, dword[visible_cols]
        lea rdi, [col_edge]
        mov edx, r14d
        call hit_index
        xor ecx, ecx
        mov edx, ebx
        or edx, eax
        jns kol_table_LBB2_83
        lea r14, [col_edge]
        jmp kol_table_LBB2_91
kol_table_LBB2_74:
        mov eax, r12d
        imul r14, rax, 26928
        mov r15d, dword[rbp - 44]
kol_table_LBB2_75:
        cmp r15d, ebx
        ja kol_table_LBB2_77
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        lea rdi, [rcx + r14]
        imul rax, rax, 272
        add rdi, rax
        lea rsi, [r14 + r13]
        add rsi, rax
        mov edx, 256
        call copy_string
        inc r15d
        jmp kol_table_LBB2_75
kol_table_LBB2_77:
        inc r12d
        lea r14, [col_edge]
        mov r9d, dword[rbp - 48]
kol_table_LBB2_78:
        cmp r12d, r9d
        jbe kol_table_LBB2_74
        mov rax, qword[rbp - 104]
        mov dword[anchor_row], eax
        mov eax, dword[rbp - 84]
        mov dword[anchor_col], eax
        mov edi, dword[rbp - 128]
        mov esi, dword[rbp - 120]
        push 1
        pop rdx
        call select_cell
        call refresh
        jmp kol_table_LBB2_88
kol_table_LBB2_80:
        mov byte[rbp - 64], r12b
        mov edx, r14d
        shr edx, 16
        mov r13d, dword[visible_rows]
        lea rdi, [row_edge]
        mov esi, r13d
        mov dword[rbp - 56], edx
        call hit_index
        mov dword[rbp - 80], eax
        mov r12d, dword[visible_cols]
        lea rdi, [col_edge]
        mov esi, r12d
        mov edx, ebx
        call hit_index
        mov dword[rbp - 44], eax
        cmp r14d, 1376255
        ja kol_table_LBB2_94
        lea rdi, [col_edge]
        mov esi, r12d
        mov edx, ebx
        mov ecx, 701
        call divider
        test eax, eax
        js kol_table_LBB2_98
        mov dword[drag], 2
        mov dword[drag_origin], ebx
        add eax, dword[left_col]
        mov dword[drag_index], eax
        mov rcx, qword[storage]
        movzx eax, word[rcx + 2*rax + 2665872]
        jmp kol_table_LBB2_97
kol_table_LBB2_83:
        add ebx, dword[top_row]
        add eax, dword[left_col]
        cmp r15d, 4
        jne kol_table_LBB2_100
        cmp ebx, dword[fill_row]
        lea r14, [col_edge]
        jne kol_table_LBB2_86
        cmp eax, dword[fill_col]
        je kol_table_LBB2_91
kol_table_LBB2_86:
        mov dword[fill_row], ebx
        mov dword[fill_col], eax
        jmp kol_table_LBB2_90
kol_table_LBB2_87:
        lea rax, [kol_table_L_str_44]
        mov qword[message], rax
        lea r14, [col_edge]
kol_table_LBB2_88:
        mov r12d, dword[rbp - 68]
kol_table_LBB2_89:
        and dword[drag], 0
kol_table_LBB2_90:
        push 1
        pop rcx
kol_table_LBB2_91:
        or r12d, ecx
        jmp kol_table_LBB2_5
kol_table_LBB2_92:
        lea eax, [rbx - 605]
        cmp eax, 49
        ja kol_table_LBB2_105
        push 1
        jmp kol_table_LBB2_68
kol_table_LBB2_94:
        cmp ebx, 29
        ja kol_table_LBB2_98
        lea rdi, [row_edge]
        mov esi, r13d
        mov edx, dword[rbp - 56]
        mov ecx, 430
        call divider
        test eax, eax
        js kol_table_LBB2_98
        mov dword[drag], 3
        mov ecx, dword[rbp - 56]
        mov dword[drag_origin], ecx
        add eax, dword[top_row]
        mov dword[drag_index], eax
        mov rcx, qword[storage]
        movzx eax, word[rcx + 2*rax + 2666070]
kol_table_LBB2_97:
        mov dword[drag_size], eax
        mov r12b, byte[rbp - 64]
        jmp kol_table_LBB2_50
kol_table_LBB2_98:
        cmp ebx, 701
        setae al
        lea ecx, [r14 - 1376256]
        cmp ecx, 26804224
        setb cl
        and cl, al
        cmp cl, 1
        mov r12b, byte[rbp - 64]
        jne kol_table_LBB2_103
        imul eax, dword[rbp - 56], 99
        add eax, -2079
        xor edx, edx
        mov ecx, 409
        div ecx
        cmp eax, 98
        push 98
        pop rcx
        cmovae eax, ecx
        mov dword[top_row], eax
        jmp kol_table_LBB2_50
kol_table_LBB2_100:
        cmp ebx, dword[current_row]
        lea r14, [col_edge]
        jne kol_table_LBB2_102
        cmp eax, dword[current_col]
        je kol_table_LBB2_91
kol_table_LBB2_102:
        mov edi, ebx
        mov esi, eax
        push 1
        pop rbx
        mov edx, ebx
        call select_cell
        or dword[last_hit], -1
        mov ecx, ebx
        jmp kol_table_LBB2_91
kol_table_LBB2_103:
        lea eax, [r14 - 28180480]
        cmp eax, 1048576
        setb al
        lea ecx, [rbx - 30]
        cmp ecx, 671
        setb cl
        and cl, al
        cmp cl, 1
        jne kol_table_LBB2_107
        imul eax, ebx, 99
        add eax, -2970
        xor edx, edx
        mov ecx, 671
        div ecx
        mov dword[left_col], eax
        jmp kol_table_LBB2_50
kol_table_LBB2_105:
        lea eax, [rbx - 660]
        cmp eax, 49
        ja kol_table_LBB2_110
        push 3
kol_table_LBB2_68:
        pop rdi
        call request
        jmp kol_table_LBB2_50
kol_table_LBB2_107:
        mov edx, dword[rbp - 80]
        mov eax, edx
        mov esi, dword[rbp - 44]
        or eax, esi
        jns kol_table_LBB2_112
        cmp r14d, 1376256
        setae al
        cmp ebx, 30
        setae cl
        or cl, al
        jne kol_table_LBB2_123
        mov edi, 7680
        push 4
        pop rsi
        call keyboard
        jmp kol_table_LBB2_50
kol_table_LBB2_110:
        add ebx, -80
        cmp ebx, 463
        ja kol_table_LBB2_50
        push 2
        pop rdi
        xor esi, esi
        lea rdx, [path]
        call begin_edit
        jmp kol_table_LBB2_50
kol_table_LBB2_112:
        mov r14d, dword[top_row]
        add r14d, edx
        mov r13d, dword[left_col]
        add r13d, esi
        cmp r14d, dword[current_row]
        jne kol_table_LBB2_118
        mov eax, dword[current_col]
        cmp r13d, eax
        jne kol_table_LBB2_118
        cmp r14d, dword[anchor_row]
        jne kol_table_LBB2_118
        cmp eax, dword[anchor_col]
        jne kol_table_LBB2_118
        add ebx, 5
        mov eax, esi
        lea rcx, [col_edge]
        cmp ebx, dword[rcx + 4*rax + 4]
        jb kol_table_LBB2_118
        mov esi, dword[rbp - 56]
        add esi, 5
        mov eax, edx
        lea rcx, [row_edge]
        cmp esi, dword[rcx + 4*rax + 4]
        jae kol_table_LBB2_127
kol_table_LBB2_118:
        call table_modifiers
        and eax, 3
        mov edi, r14d
        mov esi, r13d
        mov edx, eax
        call select_cell
        imul r14d, dword[current_row], 99
        add r14d, dword[current_col]
        call clock_ticks
        mov rbx, rax
        cmp r14d, dword[last_hit]
        jne kol_table_LBB2_121
        mov rax, rbx
        sub rax, qword[last_tick]
        cmp rax, 40
        ja kol_table_LBB2_121
        mov eax, dword[current_row]
        mov ecx, dword[current_col]
        imul rcx, rcx, 272
        imul rdx, rax, 26928
        add rdx, qword[storage]
        add rdx, rcx
        push 1
        pop rdi
        xor esi, esi
        call begin_edit
        jmp kol_table_LBB2_122
kol_table_LBB2_121:
        mov dword[drag], 1
kol_table_LBB2_122:
        mov dword[last_hit], r14d
        mov qword[last_tick], rbx
        jmp kol_table_LBB2_50
kol_table_LBB2_123:
        cmp ebx, 30
        setae al
        test edx, edx
        sets cl
        or cl, al
        jne kol_table_LBB2_125
        mov eax, dword[top_row]
        add eax, edx
        mov dword[anchor_row], eax
        mov dword[current_row], eax
        mov dword[current_col], 98
        and dword[anchor_col], 0
        jmp kol_table_LBB2_50
kol_table_LBB2_125:
        cmp r14d, 1376256
        setae al
        test esi, esi
        sets cl
        or cl, al
        jne kol_table_LBB2_50
        mov eax, dword[left_col]
        add eax, esi
        mov dword[anchor_col], eax
        mov dword[current_col], eax
        mov dword[current_row], 98
        and dword[anchor_row], 0
        jmp kol_table_LBB2_50
kol_table_LBB2_127:
        mov dword[drag], 4
        mov dword[fill_row], r14d
        mov dword[fill_col], r13d
        jmp kol_table_LBB2_50
kol_table_LBB2_128:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
empty_sheet:
        push rbp
        mov rbp, rsp
        xor eax, eax
kol_table_LBB3_1:
        cmp rax, 2666272
        je kol_table_LBB3_2
        mov byte[rdi + rax], 0
        inc rax
        jmp kol_table_LBB3_1
kol_table_LBB3_2:
        mov rax, -198
kol_table_LBB3_3:
        test rax, rax
        je kol_table_LBB3_6
        mov word[rdi + rax + 2666070], 82
        mov word[rdi + rax + 2666268], 21
        add rax, 2
        jmp kol_table_LBB3_3
kol_table_LBB3_6:
        pop rbp
        ret
reset_view:
        push rbp
        mov rbp, rsp
        and dword[left_col], 0
        and dword[top_row], 0
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call select_cell
        mov byte[dirty], 0
        or dword[last_hit], -1
        pop rbp
        ret
set_path:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        mov al, byte[rdi]
        mov edx, 128
        cmp al, 47
        jne kol_table_LBB5_2
kol_table_LBB5_1:
        xor eax, eax
        jmp kol_table_LBB5_7
kol_table_LBB5_2:
        lea ecx, [rax - 58]
        cmp cl, -10
        jae kol_table_LBB5_3
        test al, al
        je kol_table_LBB5_1
        jmp kol_table_LBB5_6
kol_table_LBB5_3:
        cmp byte[rsi + 1], 58
        jne kol_table_LBB5_6
        cmp byte[rsi + 2], 47
        je kol_table_LBB5_1
kol_table_LBB5_6:
        mov byte[path], 47
        push 127
        pop rdx
        push 1
        pop rax
kol_table_LBB5_7:
        lea rdi, [path]
        add rdi, rax
        pop rbp
        jmp copy_string
perform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        cmp edi, 1
        je kol_table_LBB6_6
        cmp edi, 2
        je kol_table_LBB6_76
        cmp edi, 3
        je kol_table_LBB6_5
        cmp edi, 4
        jne kol_table_LBB6_116
        mov byte[finished], 1
        jmp kol_table_LBB6_116
kol_table_LBB6_76:
        lea rdx, [path]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne kol_table_LBB6_111
        and dword[write_size], 0
        and dword[write_failed], 0
        call csv_name
        mov rbx, qword[storage]
        test eax, eax
        je kol_table_LBB6_100
        push -1
        pop r14
        push 99
        pop r15
        xor eax, eax
        mov rcx, rbx
        mov edi, r15d
        mov r8d, r14d
kol_table_LBB6_79:
        cmp rax, 99
        je kol_table_LBB6_80
        mov rdx, rcx
        xor esi, esi
kol_table_LBB6_85:
        cmp rsi, 99
        je kol_table_LBB6_86
        cmp byte[rdx], 0
        je kol_table_LBB6_89
        cmp r15d, esi
        cmovge r15d, esi
        cmp r14d, esi
        cmovle r14d, esi
        cmp edi, eax
        cmovge edi, eax
        cmp r8d, eax
        cmovle r8d, eax
kol_table_LBB6_89:
        inc rsi
        add rdx, 272
        jmp kol_table_LBB6_85
kol_table_LBB6_86:
        inc rax
        add rcx, 26928
        jmp kol_table_LBB6_79
kol_table_LBB6_5:
        mov rdi, qword[storage]
        call empty_sheet
        call reset_view
        lea rax, [kol_table_L_str_1]
        jmp kol_table_LBB6_115
kol_table_LBB6_6:
        lea rsi, [path]
        push 8
        pop rdi
        lea rbx, [rbp - 144]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        setne al
        mov rdx, qword[rbx]
        cmp rdx, 6291457
        setae cl
        or cl, al
        jne kol_table_LBB6_55
        add rdx, 7841601
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kol_table_LBB6_55
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kol_table_LBB6_54
        mov rbx, rax
        xor ecx, ecx
        push 5
        pop r14
kol_table_LBB6_10:
        mov r12, rcx
        mov rcx, qword[rbp - 144]
        sub rcx, r12
        jbe kol_table_LBB6_12
        mov rax, qword[storage]
        lea rdx, [rax + r12]
        add rdx, 7841600
        mov rdi, r14
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        lea rcx, [rax + r12]
        test rax, rax
        jg kol_table_LBB6_10
kol_table_LBB6_12:
        push 5
        pop rdi
        lea rdx, [rbp - 48]
        push 1
        pop rcx
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        jne kol_table_LBB6_54
        cmp r12, qword[rbp - 144]
        jne kol_table_LBB6_54
        mov rbx, qword[storage]
        lea r15, [rbx + 7841600]
        mov byte[rbx + r12 + 7841600], 0
        mov rdi, r15
        call length
        mov eax, eax
        cmp r12, rax
        jne kol_table_LBB6_54
        lea r14, [rbx + 2666272]
        mov rdi, r14
        call empty_sheet
        call csv_name
        test eax, eax
        je kol_table_LBB6_51
        xor eax, eax
        xor ecx, ecx
        xor edx, edx
        xor esi, esi
        mov rdi, r15
kol_table_LBB6_17:
        mov r8b, byte[rdi]
        test r8b, r8b
        je kol_table_LBB6_21
        cmp edx, 512
        je kol_table_LBB6_21
        inc edx
        inc rdi
        xor r9d, r9d
        cmp r8b, 34
        sete r9b
        xor esi, r9d
        jne kol_table_LBB6_17
        xor r9d, r9d
        cmp r8b, 44
        sete r9b
        add eax, r9d
        xor r9d, r9d
        cmp r8b, 59
        sete r9b
        add ecx, r9d
        jmp kol_table_LBB6_17
kol_table_LBB6_80:
        mov dword[rbp - 68], r8d
        push 34
        pop r13
        mov dword[rbp - 52], r15d
kol_table_LBB6_81:
        mov dword[rbp - 64], edi
        cmp edi, dword[rbp - 68]
        jg kol_table_LBB6_108
kol_table_LBB6_82:
        cmp r15d, r14d
        jg kol_table_LBB6_83
        cmp r15d, dword[rbp - 52]
        je kol_table_LBB6_92
        push 44
        pop rdi
        call emit_char
kol_table_LBB6_92:
        mov r12, rbx
        mov rdi, rbx
        mov esi, dword[rbp - 64]
        mov edx, r15d
        lea rcx, [rbp - 144]
        call formatted_cell
        cmp byte[rax], 0
        je kol_table_LBB6_97
        mov rbx, rax
        mov al, 34
        jmp kol_table_LBB6_94
kol_table_LBB6_98:
        mov edi, r13d
        call emit_char
        mov al, byte[rbx]
kol_table_LBB6_99:
        inc rbx
kol_table_LBB6_94:
        movsx edi, al
        call emit_char
        movzx eax, byte[rbx]
        cmp eax, 34
        je kol_table_LBB6_98
        test eax, eax
        jne kol_table_LBB6_99
        mov edi, r13d
        call emit_char
kol_table_LBB6_97:
        inc r15d
        mov rbx, r12
        jmp kol_table_LBB6_82
kol_table_LBB6_83:
        push 10
        pop rdi
        call emit_char
        mov edi, dword[rbp - 64]
        inc edi
        mov r15d, dword[rbp - 52]
        jmp kol_table_LBB6_81
kol_table_LBB6_100:
        lea rdi, [signature]
        call emit_text
        push 10
        pop rdi
        call emit_char
        lea rdi, [rbx + 2665872]
        call emit_sizes
        lea rdi, [rbx + 2666070]
        call emit_sizes
        xor r15d, r15d
        push 32
        pop r12
        push 58
        pop r13
kol_table_LBB6_102:
        cmp r15, 99
        je kol_table_LBB6_108
        inc r15
        mov qword[rbp - 64], rbx
        push -99
        pop r14
kol_table_LBB6_104:
        test r14, r14
        je kol_table_LBB6_101
        cmp byte[rbx], 0
        je kol_table_LBB6_107
        lea edi, [r14 + 100]
        call emit_number
        mov edi, r12d
        call emit_char
        mov edi, r15d
        call emit_number
        mov edi, r13d
        call emit_char
        mov rdi, rbx
        call emit_text
        push 10
        pop rdi
        call emit_char
kol_table_LBB6_107:
        inc r14
        add rbx, 272
        jmp kol_table_LBB6_104
kol_table_LBB6_101:
        mov rbx, qword[rbp - 64]
        add rbx, 26928
        jmp kol_table_LBB6_102
kol_table_LBB6_108:
        call flush_output
        cmp dword[write_failed], 0
        jne kol_table_LBB6_110
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kol_table_LBB6_112
kol_table_LBB6_110:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kol_table_LBB6_111:
        lea rax, [kol_table_L_str_6]
        jmp kol_table_LBB6_115
kol_table_LBB6_112:
        call csv_name
        test eax, eax
        je kol_table_LBB6_114
        lea rax, [kol_table_L_str_4]
        jmp kol_table_LBB6_115
kol_table_LBB6_21:
        cmp ecx, eax
        push 59
        pop rcx
        push 44
        pop rax
        cmova eax, ecx
        xor ecx, ecx
        mov edx, 9217
        mov rsi, r14
kol_table_LBB6_22:
        cmp byte[r15], 0
        je kol_table_LBB6_75
        cmp rcx, 99
        je kol_table_LBB6_54
        imul rdi, rcx, 26928
        add rdi, r14
        mov r8, rsi
        xor r9d, r9d
kol_table_LBB6_25:
        cmp r9, 99
        je kol_table_LBB6_26
        mov r11b, byte[r15]
        cmp r11b, 34
        jne kol_table_LBB6_33
        inc r15
        xor r10d, r10d
        mov r11, r15
kol_table_LBB6_40:
        movzx r12d, byte[r11]
        cmp r12d, 13
        ja kol_table_LBB6_42
        bt edx, r12d
        jb kol_table_LBB6_54
kol_table_LBB6_42:
        lea r15, [r11 + 1]
        cmp r12b, 34
        jne kol_table_LBB6_43
        cmp byte[r15], 34
        jne kol_table_LBB6_49
        add r11, 2
        jmp kol_table_LBB6_46
kol_table_LBB6_43:
        mov r11, r15
kol_table_LBB6_46:
        cmp r10, 255
        je kol_table_LBB6_54
        mov byte[r8 + r10], r12b
        inc r10
        jmp kol_table_LBB6_40
kol_table_LBB6_33:
        xor r10d, r10d
kol_table_LBB6_34:
        cmp r11b, al
        je kol_table_LBB6_48
        cmp r11b, 13
        ja kol_table_LBB6_37
        movzx r12d, r11b
        bt edx, r12d
        jb kol_table_LBB6_48
kol_table_LBB6_37:
        cmp r10, 255
        je kol_table_LBB6_54
        mov byte[r8 + r10], r11b
        mov r11b, byte[r15 + r10 + 1]
        inc r10
        jmp kol_table_LBB6_34
kol_table_LBB6_48:
        add r15, r10
kol_table_LBB6_49:
        imul r11, r9, 272
        add r11, rdi
        mov r10d, r10d
        mov byte[r11 + r10], 0
        mov r10b, byte[r15]
        cmp r10b, al
        jne kol_table_LBB6_28
        inc r15
        inc r9
        add r8, 272
        jmp kol_table_LBB6_25
kol_table_LBB6_26:
        movzx r10d, byte[r15]
        cmp r10d, 13
        ja kol_table_LBB6_54
        bt edx, r10d
        jae kol_table_LBB6_54
kol_table_LBB6_28:
        test r10b, r10b
        je kol_table_LBB6_31
        xor edi, edi
        cmp r10b, 13
        sete dil
        cmp byte[r15 + rdi], 10
        jne kol_table_LBB6_54
        add r15, rdi
        inc r15
kol_table_LBB6_31:
        inc rcx
        add rsi, 26928
        jmp kol_table_LBB6_22
kol_table_LBB6_114:
        mov byte[dirty], 0
        lea rax, [kol_table_L_str_5]
        jmp kol_table_LBB6_115
kol_table_LBB6_51:
        lea rax, [rbx + 7841617]
        xor ecx, ecx
        lea rdx, [signature]
kol_table_LBB6_52:
        cmp rcx, 17
        je kol_table_LBB6_56
        mov sil, byte[r15 + rcx]
        cmp sil, byte[rcx + rdx]
        lea rcx, [rcx + 1]
        je kol_table_LBB6_52
        jmp kol_table_LBB6_54
kol_table_LBB6_56:
        xor ecx, ecx
        cmp byte[rax], 13
        sete cl
        cmp byte[rax + rcx], 10
        jne kol_table_LBB6_54
        add rax, rcx
        inc rax
        lea rdi, [rbp - 48]
        mov qword[rdi], rax
        lea rsi, [rbx + 5332144]
        call sizes
        test eax, eax
        je kol_table_LBB6_54
        lea rsi, [rbx + 5332342]
        lea rdi, [rbp - 48]
        call sizes
        test eax, eax
        je kol_table_LBB6_54
        lea r15, [rbp - 48]
        mov rsi, qword[r15]
        mov r12d, 9217
kol_table_LBB6_60:
        cmp byte[rsi], 0
        je kol_table_LBB6_75
        mov rdi, r15
        lea rsi, [rbp - 76]
        push 99
        pop rdx
        call bounded_integer
        test eax, eax
        je kol_table_LBB6_54
        mov r13d, dword[rbp - 76]
        test r13d, r13d
        je kol_table_LBB6_54
        mov rax, qword[rbp - 48]
        lea rcx, [rax + 1]
        mov qword[rbp - 48], rcx
        cmp byte[rax], 32
        jne kol_table_LBB6_54
        mov rdi, r15
        lea rsi, [rbp - 72]
        push 99
        pop rdx
        call bounded_integer
        test eax, eax
        je kol_table_LBB6_54
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        je kol_table_LBB6_54
        mov rax, qword[rbp - 48]
        cmp byte[rax], 58
        jne kol_table_LBB6_54
        dec ecx
        dec r13d
        imul rcx, rcx, 26928
        add rcx, r14
        imul rdx, r13, 272
        add rdx, rcx
        xor ecx, ecx
kol_table_LBB6_68:
        movzx esi, byte[rax + rcx + 1]
        cmp esi, 13
        ja kol_table_LBB6_70
        bt r12d, esi
        jb kol_table_LBB6_72
kol_table_LBB6_70:
        cmp rcx, 255
        je kol_table_LBB6_54
        mov byte[rdx + rcx], sil
        inc rcx
        jmp kol_table_LBB6_68
kol_table_LBB6_72:
        lea rsi, [rax + rcx]
        inc rsi
        mov qword[rbp - 48], rsi
        mov byte[rdx + rcx], 0
        mov dl, byte[rsi]
        test dl, dl
        je kol_table_LBB6_60
        xor esi, esi
        cmp dl, 13
        sete sil
        add rax, rsi
        cmp byte[rcx + rax + 1], 10
        jne kol_table_LBB6_54
        lea rsi, [rcx + rax]
        add rsi, 2
        mov qword[rbp - 48], rsi
        jmp kol_table_LBB6_60
kol_table_LBB6_54:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 7841600
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kol_table_LBB6_55:
        lea rax, [kol_table_L_str_3]
kol_table_LBB6_115:
        mov qword[message], rax
kol_table_LBB6_116:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kol_table_LBB6_75:
        mov edx, 2666272
        mov rdi, rbx
        mov rsi, r14
        call memcpy
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 7841600
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call reset_view
        lea rax, [kol_table_L_str_2]
        jmp kol_table_LBB6_115
request:
        push rbp
        mov rbp, rsp
        cmp byte[dirty], 1
        jne kol_table_LBB7_4
        cmp edi, 4
        ja kol_table_LBB7_4
        push 26
        pop rax
        bt eax, edi
        jae kol_table_LBB7_4
        mov dword[mode], 3
        mov dword[action], edi
        pop rbp
        ret
kol_table_LBB7_4:
        pop rbp
        jmp perform
keyboard:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp edi, 256
        setb al
        test di, di
        sets cl
        or cl, al
        jne kol_table_LBB8_25
        mov eax, edi
        shr eax, 8
        movzx ecx, dil
        mov edx, dword[mode]
        test edx, edx
        je kol_table_LBB8_5
        cmp edx, 3
        jne kol_table_LBB8_22
        cmp eax, 28
        je kol_table_LBB8_51
        cmp eax, 1
        je kol_table_LBB8_24
        jmp kol_table_LBB8_25
kol_table_LBB8_5:
        mov ebx, dword[current_row]
        mov r14d, dword[current_col]
        push 98
        pop rdx
        test sil, 4
        jne kol_table_LBB8_26
        cmp eax, 339
        je kol_table_LBB8_84
        cmp eax, 15
        je kol_table_LBB8_70
        cmp eax, 28
        je kol_table_LBB8_71
        cmp eax, 60
        je kol_table_LBB8_71
        cmp eax, 61
        je kol_table_LBB8_73
        cmp eax, 62
        je kol_table_LBB8_72
        cmp eax, 63
        je kol_table_LBB8_25
        cmp eax, 327
        je kol_table_LBB8_103
        cmp eax, 328
        je kol_table_LBB8_78
        cmp eax, 329
        je kol_table_LBB8_80
        cmp eax, 331
        je kol_table_LBB8_83
        cmp eax, 333
        je kol_table_LBB8_70
        cmp eax, 335
        je kol_table_LBB8_94
        cmp eax, 336
        je kol_table_LBB8_79
        cmp eax, 337
        je kol_table_LBB8_81
        cmp eax, 1
        jne kol_table_LBB8_90
        jmp kol_table_LBB8_82
kol_table_LBB8_22:
        cmp eax, 28
        je kol_table_LBB8_52
        cmp eax, 1
        jne kol_table_LBB8_56
kol_table_LBB8_24:
        and dword[mode], 0
kol_table_LBB8_25:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kol_table_LBB8_26:
        cmp eax, 1
        je kol_table_LBB8_82
        cmp eax, 15
        je kol_table_LBB8_70
        cmp eax, 24
        je kol_table_LBB8_73
        cmp eax, 28
        je kol_table_LBB8_71
        cmp eax, 339
        je kol_table_LBB8_84
        cmp eax, 31
        je kol_table_LBB8_72
        cmp eax, 33
        je kol_table_LBB8_110
        cmp eax, 45
        je kol_table_LBB8_108
        cmp eax, 46
        je kol_table_LBB8_98
        cmp eax, 47
        je kol_table_LBB8_105
        cmp eax, 49
        je kol_table_LBB8_99
        cmp eax, 60
        je kol_table_LBB8_71
        cmp eax, 61
        je kol_table_LBB8_73
        cmp eax, 62
        je kol_table_LBB8_72
        cmp eax, 63
        je kol_table_LBB8_25
        cmp eax, 327
        je kol_table_LBB8_102
        cmp eax, 328
        je kol_table_LBB8_78
        cmp eax, 329
        je kol_table_LBB8_80
        cmp eax, 331
        je kol_table_LBB8_83
        cmp eax, 333
        je kol_table_LBB8_70
        mov r8d, edx
        cmp eax, 335
        je kol_table_LBB8_95
        cmp eax, 336
        je kol_table_LBB8_79
        cmp eax, 337
        je kol_table_LBB8_81
        cmp eax, 30
        jne kol_table_LBB8_90
        and dword[anchor_col], 0
        and dword[anchor_row], 0
        push 98
        pop rax
        mov dword[current_col], eax
        mov dword[current_row], eax
        jmp kol_table_LBB8_25
kol_table_LBB8_51:
        and dword[mode], 0
        mov edi, dword[action]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp perform
kol_table_LBB8_52:
        and dword[mode], 0
        cmp edx, 2
        jne kol_table_LBB8_65
        cmp byte[edit], 0
        je kol_table_LBB8_55
        lea rdi, [edit]
        call set_path
kol_table_LBB8_55:
        mov edi, dword[action]
        test edi, edi
        je kol_table_LBB8_25
        jmp kol_table_LBB8_101
kol_table_LBB8_56:
        test sil, 4
        jne kol_table_LBB8_67
        cmp byte[edit_selected], 1
        jne kol_table_LBB8_62
        mov byte[edit_selected], 0
        cmp eax, 14
        je kol_table_LBB8_61
        cmp eax, 339
        je kol_table_LBB8_61
        cmp ecx, 32
        setb sil
        cmp ecx, 127
        sete r8b
        or r8b, sil
        jne kol_table_LBB8_62
kol_table_LBB8_61:
        and dword[edit_length], 0
        mov byte[edit], 0
        and dword[cursor], 0
kol_table_LBB8_62:
        cmp eax, 335
        je kol_table_LBB8_69
        cmp eax, 327
        jne kol_table_LBB8_75
        and dword[cursor], 0
        jmp kol_table_LBB8_25
kol_table_LBB8_65:
        mov eax, dword[current_row]
        mov ecx, dword[current_col]
        imul rcx, rcx, 272
        imul rdi, rax, 26928
        add rdi, qword[storage]
        add rdi, rcx
        lea rsi, [edit]
        mov edx, 256
        call copy_string
kol_table_LBB8_66:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp refresh
kol_table_LBB8_67:
        cmp eax, 30
        jne kol_table_LBB8_25
        mov byte[edit_selected], 1
kol_table_LBB8_69:
        mov eax, dword[edit_length]
        mov dword[cursor], eax
        jmp kol_table_LBB8_25
kol_table_LBB8_70:
        cmp eax, 15
        sete cl
        test sil, 3
        setne dl
        and dl, cl
        movzx ecx, dl
        neg ecx
        or ecx, 1
        add r14d, ecx
        jmp kol_table_LBB8_104
kol_table_LBB8_71:
        movsxd rax, ebx
        movsxd rcx, r14d
        imul rcx, rcx, 272
        imul rdx, rax, 26928
        add rdx, qword[storage]
        add rdx, rcx
        push 1
        pop rdi
        xor esi, esi
        jmp kol_table_LBB8_74
kol_table_LBB8_72:
        lea rdx, [path]
        push 2
        pop rdi
        mov esi, edi
        jmp kol_table_LBB8_74
kol_table_LBB8_73:
        lea rdx, [path]
        push 2
        pop rdi
        push 1
        pop rsi
kol_table_LBB8_74:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp begin_edit
kol_table_LBB8_75:
        cmp eax, 331
        sete r8b
        mov esi, dword[cursor]
        test esi, esi
        setne r9b
        and r9b, r8b
        cmp r9b, 1
        jne kol_table_LBB8_96
        dec esi
        jmp kol_table_LBB8_77
kol_table_LBB8_78:
        dec ebx
        jmp kol_table_LBB8_104
kol_table_LBB8_79:
        inc ebx
        jmp kol_table_LBB8_104
kol_table_LBB8_80:
        mov ecx, dword[visible_rows]
        dec ecx
        cmp ecx, 2
        push 1
        pop rdx
        cmovge edx, ecx
        sub ebx, edx
        jmp kol_table_LBB8_104
kol_table_LBB8_81:
        mov ecx, dword[visible_rows]
        dec ecx
        cmp ecx, 2
        push 1
        pop rdx
        cmovge edx, ecx
        add edx, ebx
        mov ebx, edx
        jmp kol_table_LBB8_104
kol_table_LBB8_82:
        push 4
        jmp kol_table_LBB8_100
kol_table_LBB8_83:
        dec r14d
        jmp kol_table_LBB8_104
kol_table_LBB8_84:
        mov ecx, dword[anchor_row]
        cmp ecx, ebx
        mov eax, ebx
        cmovl eax, ecx
        cmovg ebx, ecx
        mov edx, dword[anchor_col]
        cmp edx, r14d
        mov ecx, r14d
        cmovl ecx, edx
        cmovg r14d, edx
        mov rdx, qword[storage]
kol_table_LBB8_85:
        cmp eax, ebx
        ja kol_table_LBB8_66
        mov esi, eax
        imul rsi, rsi, 26928
        add rsi, rdx
        mov edi, ecx
kol_table_LBB8_87:
        cmp edi, r14d
        ja kol_table_LBB8_89
        mov r8d, edi
        imul r8, r8, 272
        mov byte[r8 + rsi], 0
        inc edi
        jmp kol_table_LBB8_87
kol_table_LBB8_89:
        inc eax
        jmp kol_table_LBB8_85
kol_table_LBB8_90:
        cmp ecx, 127
        je kol_table_LBB8_25
        and esi, 4
        jne kol_table_LBB8_25
        cmp ecx, 32
        jb kol_table_LBB8_25
        lea rdx, [rbp - 62]
        mov byte[rdx], dil
        mov byte[rdx + 1], 0
        push 1
        pop rdi
        xor esi, esi
        call begin_edit
        jmp kol_table_LBB8_25
kol_table_LBB8_94:
        mov r8d, ebx
kol_table_LBB8_95:
        mov ebx, r8d
        mov r14d, edx
        jmp kol_table_LBB8_104
kol_table_LBB8_96:
        cmp eax, 333
        sete r9b
        mov r8d, dword[edit_length]
        cmp esi, r8d
        setb r10b
        and r10b, r9b
        cmp r10b, 1
        jne kol_table_LBB8_111
        inc esi
kol_table_LBB8_77:
        mov dword[cursor], esi
        jmp kol_table_LBB8_25
kol_table_LBB8_98:
        xor edi, edi
        jmp kol_table_LBB8_109
kol_table_LBB8_99:
        push 3
kol_table_LBB8_100:
        pop rdi
kol_table_LBB8_101:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp request
kol_table_LBB8_102:
        xor ebx, ebx
kol_table_LBB8_103:
        xor r14d, r14d
kol_table_LBB8_104:
        test sil, 3
        setne cl
        cmp eax, 15
        setne al
        and al, cl
        movzx edx, al
        mov edi, ebx
        mov esi, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp select_cell
kol_table_LBB8_105:
        mov esi, dword[clip_rows]
        test rsi, rsi
        setne cl
        mov eax, dword[clip_cols]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne kol_table_LBB8_25
        mov ecx, dword[anchor_row]
        cmp ecx, ebx
        cmovl ebx, ecx
        mov ecx, dword[anchor_col]
        cmp ecx, r14d
        cmovl r14d, ecx
        mov edx, eax
        lea eax, [rbx + rsi]
        cmp eax, 100
        setae al
        lea ecx, [r14 + rdx]
        cmp ecx, 100
        setae cl
        or cl, al
        je kol_table_LBB8_119
        lea rax, [kol_table_L_str_42]
        jmp kol_table_LBB8_125
kol_table_LBB8_108:
        push 1
        pop rdi
kol_table_LBB8_109:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp copy_cells
kol_table_LBB8_110:
        xor eax, eax
        cmp dword[show_formulas], 0
        sete al
        mov dword[show_formulas], eax
        jmp kol_table_LBB8_25
kol_table_LBB8_111:
        mov r8d, r8d
        test esi, esi
        setne r9b
        cmp eax, 14
        sete r10b
        test r10b, r9b
        je kol_table_LBB8_113
        dec esi
        mov dword[cursor], esi
        jmp kol_table_LBB8_114
kol_table_LBB8_113:
        cmp esi, r8d
        setb r9b
        cmp eax, 339
        sete al
        test al, r9b
        je kol_table_LBB8_126
kol_table_LBB8_114:
        mov eax, esi
        lea rcx, [edit]
kol_table_LBB8_115:
        cmp rax, r8
        jae kol_table_LBB8_117
        mov dl, byte[rax + rcx + 1]
        mov byte[rax + rcx], dl
        inc rax
        jmp kol_table_LBB8_115
kol_table_LBB8_117:
        dec r8d
kol_table_LBB8_118:
        mov dword[edit_length], r8d
        jmp kol_table_LBB8_25
kol_table_LBB8_119:
        mov qword[rbp - 80], rsi
        mov rax, qword[storage]
        mov ecx, r14d
        sub ecx, dword[clip_origin_col]
        mov dword[rbp - 48], ecx
        lea rdi, [rax + 2666272]
        mov esi, ebx
        sub esi, dword[clip_origin_row]
        mov dword[rbp - 60], esi
        mov qword[rbp - 96], rax
        lea rsi, [rax + 5332544]
        mov qword[rbp - 120], rdx
        lea r13, [rdx + 1]
        xor r15d, r15d
        mov qword[rbp - 72], rdi
        mov qword[rbp - 88], r13
kol_table_LBB8_120:
        mov qword[rbp - 104], rdi
        mov qword[rbp - 112], rsi
        cmp r15, qword[rbp - 80]
        je kol_table_LBB8_132
kol_table_LBB8_121:
        dec r13
        je kol_table_LBB8_123
        lea rcx, [rsi + 256]
        mov qword[rbp - 56], rcx
        lea r12, [rdi + 272]
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 60]
        call translated
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        test eax, eax
        jne kol_table_LBB8_121
        jmp kol_table_LBB8_124
kol_table_LBB8_123:
        inc r15
        mov rsi, qword[rbp - 112]
        add rsi, 25344
        mov rdi, qword[rbp - 104]
        add rdi, 26928
        mov r13, qword[rbp - 88]
        jmp kol_table_LBB8_120
kol_table_LBB8_124:
        lea rax, [kol_table_L_str_43]
kol_table_LBB8_125:
        mov qword[message], rax
        jmp kol_table_LBB8_25
kol_table_LBB8_126:
        cmp ecx, 32
        setb al
        cmp ecx, 127
        sete cl
        or cl, al
        jne kol_table_LBB8_25
        inc r8d
        xor eax, eax
        cmp edx, 2
        setne al
        shl eax, 7
        sub eax, -128
        cmp r8d, eax
        jae kol_table_LBB8_25
        mov eax, esi
        mov edx, r8d
        lea rcx, [edit]
kol_table_LBB8_129:
        cmp rdx, rax
        jbe kol_table_LBB8_131
        lea r9, [rdx - 1]
        mov r10d, r9d
        mov r10b, byte[r10 + rcx]
        mov byte[rdx + rcx], r10b
        mov rdx, r9
        jmp kol_table_LBB8_129
kol_table_LBB8_131:
        inc esi
        mov dword[cursor], esi
        mov byte[rax + rcx], dil
        jmp kol_table_LBB8_118
kol_table_LBB8_132:
        xor eax, eax
kol_table_LBB8_133:
        cmp rax, qword[rbp - 80]
        mov r12, qword[rbp - 120]
        je kol_table_LBB8_66
        mov qword[rbp - 48], rax
        add eax, ebx
        imul rax, rax, 26928
        add rax, qword[rbp - 96]
        mov qword[rbp - 56], rax
        mov r13d, r14d
        mov r15, qword[rbp - 72]
kol_table_LBB8_135:
        sub r12, 1
        jb kol_table_LBB8_137
        mov eax, r13d
        imul rdi, rax, 272
        add rdi, qword[rbp - 56]
        mov rsi, r15
        mov edx, 256
        call copy_string
        add r15, 272
        inc r13d
        jmp kol_table_LBB8_135
kol_table_LBB8_137:
        mov rax, qword[rbp - 48]
        inc rax
        add qword[rbp - 72], 26928
        jmp kol_table_LBB8_133
select_cell:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edx
        mov ebx, edi
        xor edx, edx
        test edi, edi
        cmovle ebx, edx
        push 98
        pop rcx
        cmp ebx, ecx
        cmovge ebx, ecx
        mov dword[current_row], ebx
        test esi, esi
        cmovg edx, esi
        cmp edx, ecx
        cmovge edx, ecx
        mov dword[current_col], edx
        test eax, eax
        jne kol_table_LBB9_2
        mov dword[anchor_row], ebx
        mov dword[anchor_col], edx
kol_table_LBB9_2:
        mov r14, qword[storage]
        lea rdi, [r14 + 2665872]
        mov esi, dword[left_col]
        mov ecx, 671
        call scroll_to
        mov dword[left_col], eax
        add r14, 2666070
        mov esi, dword[top_row]
        mov rdi, r14
        mov edx, ebx
        mov ecx, 404
        call scroll_to
        mov dword[top_row], eax
        pop rbx
        pop r14
        pop rbp
        ret
scroll_to:
        push rbp
        mov rbp, rsp
        mov eax, edx
        cmp edx, esi
        jae kol_table_LBB10_1
kol_table_LBB10_7:
        pop rbp
        ret
kol_table_LBB10_1:
        xor edx, edx
        mov r8d, esi
kol_table_LBB10_2:
        cmp r8d, eax
        ja kol_table_LBB10_3
        mov r9d, r8d
        movzx r9d, word[rdi + 2*r9]
        add edx, r9d
        inc r8d
        jmp kol_table_LBB10_2
kol_table_LBB10_3:
        mov r8d, eax
        mov eax, esi
kol_table_LBB10_4:
        cmp edx, ecx
        jbe kol_table_LBB10_7
        cmp rax, r8
        jae kol_table_LBB10_7
        movzx esi, word[rdi + 2*rax]
        inc rax
        sub edx, esi
        jmp kol_table_LBB10_4
copy_string:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        dec edx
        dec rcx
        xor eax, eax
kol_table_LBB11_1:
        cmp ecx, eax
        je kol_table_LBB11_2
        mov r8b, byte[rsi + rax]
        test r8b, r8b
        je kol_table_LBB11_3
        mov byte[rdi + rax], r8b
        inc rax
        jmp kol_table_LBB11_1
kol_table_LBB11_2:
        mov eax, edx
kol_table_LBB11_3:
        mov byte[rdi + rax], 0
        pop rbp
        ret
csv_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [path]
        mov rdi, rbx
        call length
        mov ecx, eax
        xor eax, eax
        cmp ecx, 4
        jb kol_table_LBB12_5
        lea edx, [rcx - 4]
        cmp byte[rdx + rbx], 46
        jne kol_table_LBB12_5
        lea edx, [rcx - 3]
        movzx edx, byte[rdx + rbx]
        lea esi, [rdx - 97]
        lea edi, [rdx - 32]
        cmp sil, 26
        movzx esi, dil
        cmovae esi, edx
        cmp sil, 67
        jne kol_table_LBB12_5
        lea edx, [rcx - 2]
        movzx edx, byte[rdx + rbx]
        lea esi, [rdx - 97]
        lea edi, [rdx - 32]
        cmp sil, 26
        movzx esi, dil
        cmovae esi, edx
        cmp sil, 83
        jne kol_table_LBB12_5
        dec ecx
        movzx eax, byte[rcx + rbx]
        lea ecx, [rax - 97]
        lea edx, [rax - 32]
        cmp cl, 26
        movzx ecx, dl
        cmovae ecx, eax
        xor eax, eax
        cmp cl, 86
        sete al
kol_table_LBB12_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kol_table_LBB13_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne kol_table_LBB13_1
        pop rbp
        ret
sizes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov rbx, rdi
        mov rax, qword[rdi]
        lea r15, [rbp - 48]
        mov qword[r15], rax
        push -99
        pop r13
        lea r12, [rbp - 52]
kol_table_LBB14_1:
        test r13, r13
        je kol_table_LBB14_8
        mov rdi, r15
        mov rsi, r12
        mov edx, 4096
        call bounded_integer
        test eax, eax
        je kol_table_LBB14_7
        mov eax, dword[rbp - 52]
        cmp eax, 15
        jb kol_table_LBB14_7
        mov word[r14 + 2*r13 + 198], ax
        inc r13
        je kol_table_LBB14_1
        mov rax, qword[rbp - 48]
        cmp byte[rax], 44
        jne kol_table_LBB14_7
        inc rax
        mov qword[rbp - 48], rax
        jmp kol_table_LBB14_1
kol_table_LBB14_7:
        xor eax, eax
        jmp kol_table_LBB14_10
kol_table_LBB14_8:
        mov rcx, qword[rbp - 48]
        xor edx, edx
        cmp byte[rcx], 13
        sete dl
        xor eax, eax
        cmp byte[rcx + rdx], 10
        jne kol_table_LBB14_10
        add rcx, rdx
        inc rcx
        mov qword[rbx], rcx
        push 1
        pop rax
kol_table_LBB14_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bounded_integer:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov r8b, byte[rcx]
        lea r9d, [r8 - 58]
        xor eax, eax
        cmp r9b, -10
        jb kol_table_LBB15_5
        xor eax, eax
        xor r9d, r9d
kol_table_LBB15_2:
        imul r9d, r9d, 10
        movzx r8d, r8b
        add r9d, r8d
        add r9d, -48
        cmp r9d, edx
        ja kol_table_LBB15_5
        mov r8b, byte[rcx + 1]
        inc rcx
        lea r10d, [r8 - 58]
        cmp r10b, -11
        ja kol_table_LBB15_2
        mov dword[rsi], r9d
        mov qword[rdi], rcx
        push 1
        pop rax
kol_table_LBB15_5:
        pop rbp
        ret
flush_output:
        mov ecx, dword[write_size]
        test rcx, rcx
        je kol_table_LBB16_3
        cmp dword[write_failed], 0
        jne kol_table_LBB16_3
        push rbp
        mov rbp, rsp
        lea rdx, [write_buffer]
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[write_failed], ecx
        pop rbp
kol_table_LBB16_3:
        and dword[write_size], 0
        ret
emit_char:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov eax, dword[write_size]
        cmp eax, 4096
        jne kol_table_LBB17_2
        call flush_output
        mov eax, dword[write_size]
kol_table_LBB17_2:
        lea ecx, [rax + 1]
        mov dword[write_size], ecx
        mov eax, eax
        lea rcx, [write_buffer]
        mov byte[rax + rcx], bl
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16
kol_table_LCPI18_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
kol_table_LCPI18_1:
        dq 0x41cdcd6500000000
kol_table_LCPI18_2:
        dq 0x3eb0c6f7a0b5ed8d
kol_table_LCPI18_3:
        dq 0x4024000000000000
kol_table_LCPI18_4:
        dq 0x3ff0000000000000
kol_table_LCPI18_5:
        dq 0x412e848000000000
kol_table_LCPI18_6:
        dq 0x3fe0000000000000
formatted_cell:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rcx
        mov eax, esi
        mov esi, edx
        imul rcx, rax, 26928
        add rcx, rdi
        imul rdx, rsi, 272
        cmp byte[rdx + rcx], 61
        jne kol_table_LBB18_1
        shl rsi, 32
        or rsi, rax
        lea r14, [rbp - 64]
        and qword[r14], 0
        mov qword[r14 + 8], rdi
        and qword[r14 + 16], 0
        mov rdi, r14
        call cell_value
        cmp dword[r14 + 20], 0
        je kol_table_LBB18_4
        lea rbx, [kol_table_L_str_7]
        jmp kol_table_LBB18_26
kol_table_LBB18_1:
        add rcx, rdx
        mov rbx, rcx
        jmp kol_table_LBB18_26
kol_table_LBB18_4:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe kol_table_LBB18_5
        lea r14, [rbx + 1]
        mov byte[rbx], 45
        movapd xmm1, dqword[kol_table_LCPI18_0]
        xorpd xmm0, xmm1
        jmp kol_table_LBB18_7
kol_table_LBB18_5:
        mov r14, rbx
kol_table_LBB18_7:
        ucomisd xmm0, qword[kol_table_LCPI18_1]
        jae kol_table_LBB18_10
        xor r12d, r12d
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne kol_table_LBB18_9
        jnp kol_table_LBB18_15
kol_table_LBB18_9:
        movsd xmm1, qword[kol_table_LCPI18_2]
        ucomisd xmm1, xmm0
        jbe kol_table_LBB18_15
kol_table_LBB18_10:
        xor r12d, r12d
        movsd xmm1, qword[kol_table_LCPI18_3]
kol_table_LBB18_11:
        ucomisd xmm0, xmm1
        jb kol_table_LBB18_12
        divsd xmm0, xmm1
        inc r12d
        jmp kol_table_LBB18_11
kol_table_LBB18_12:
        movsd xmm2, qword[kol_table_LCPI18_4]
kol_table_LBB18_13:
        ucomisd xmm2, xmm0
        jbe kol_table_LBB18_15
        mulsd xmm0, xmm1
        dec r12d
        jmp kol_table_LBB18_13
kol_table_LBB18_15:
        cvttsd2si rsi, xmm0
        mov eax, esi
        cvtsi2sd xmm1, rax
        subsd xmm0, xmm1
        mulsd xmm0, qword[kol_table_LCPI18_5]
        addsd xmm0, qword[kol_table_LCPI18_6]
        cvttsd2si r15, xmm0
        cmp r15d, 1000000
        sbb esi, -1
        mov rdi, r14
        call uint_text
        mov r13d, eax
        add r13, r14
        lea eax, [r15 - 1000000]
        cmp eax, -999999
        jb kol_table_LBB18_23
        mov byte[r13], 46
        mov ecx, 100000
        push 1
        pop rsi
        push 10
        pop rdi
kol_table_LBB18_17:
        cmp rsi, 7
        je kol_table_LBB18_18
        mov eax, r15d
        xor edx, edx
        div ecx
        add al, 48
        mov byte[r13 + rsi], al
        inc rsi
        mov r15d, edx
        mov eax, ecx
        xor edx, edx
        div edi
        mov ecx, eax
        jmp kol_table_LBB18_17
kol_table_LBB18_18:
        push 8
        pop rcx
        push 1
        pop rax
kol_table_LBB18_19:
        lea rdx, [rcx - 1]
        cmp rdx, 2
        jb kol_table_LBB18_20
        cmp byte[r13 + rcx - 2], 48
        mov rcx, rdx
        je kol_table_LBB18_19
        jmp kol_table_LBB18_22
kol_table_LBB18_20:
        mov rdx, rax
kol_table_LBB18_22:
        add r13, rdx
kol_table_LBB18_23:
        test r12d, r12d
        je kol_table_LBB18_25
        mov byte[r13], 69
        mov eax, r12d
        shr eax, 31
        add al, al
        add al, 43
        lea rdi, [r13 + 2]
        mov byte[r13 + 1], al
        mov esi, r12d
        neg esi
        cmovs esi, r12d
        call uint_text
        mov eax, eax
        add r13, rax
        add r13, 2
kol_table_LBB18_25:
        mov byte[r13], 0
kol_table_LBB18_26:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
kol_table_LCPI19_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
kol_table_LCPI19_1:
        dq 0x54b249ad2594c37d
cell_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        mov ecx, esi
        shr rsi, 32
        mov rax, qword[rdi + 8]
        imul r14, rcx, 26928
        add r14, rax
        imul rdx, rsi, 272
        movzx ecx, byte[rdx + r14]
        xorpd xmm0, xmm0
        test ecx, ecx
        je kol_table_LBB19_17
        mov rbx, rdi
        add r14, rdx
        cmp ecx, 61
        jne kol_table_LBB19_2
        movzx ecx, byte[r14 + 264]
        cmp ecx, 1
        je kol_table_LBB19_11
        cmp ecx, 3
        je kol_table_LBB19_11
        cmp ecx, 2
        jne kol_table_LBB19_10
        movsd xmm0, qword[r14 + 256]
        jmp kol_table_LBB19_17
kol_table_LBB19_2:
        mov rdi, r14
        call spaces
        lea rdi, [rbp - 56]
        mov qword[rdi], rax
        lea rsi, [rbp - 32]
        and qword[rsi], 0
        call number
        test eax, eax
        je kol_table_LBB19_4
        mov rdi, qword[rbp - 56]
        call spaces
        cmp byte[rax], 0
        je kol_table_LBB19_5
kol_table_LBB19_4:
        mov dword[rbx + 20], 1
kol_table_LBB19_5:
        movsd xmm0, qword[rbp - 32]
        jmp kol_table_LBB19_17
kol_table_LBB19_10:
        mov ecx, dword[rbx + 16]
        cmp ecx, 20
        jb kol_table_LBB19_12
kol_table_LBB19_11:
        mov dword[rbx + 20], 1
kol_table_LBB19_17:
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kol_table_LBB19_12:
        mov byte[r14 + 264], 1
        lea rdx, [r14 + 1]
        lea r15, [rbp - 56]
        mov qword[r15], rdx
        mov qword[r15 + 8], rax
        inc ecx
        mov dword[r15 + 16], ecx
        and dword[r15 + 20], 0
        push 1
        pop rsi
        mov rdi, r15
        xor edx, edx
        call expression
        cmp dword[r15 + 20], 0
        je kol_table_LBB19_13
kol_table_LBB19_15:
        mov dword[rbx + 20], 1
        mov byte[r14 + 264], 3
        xorpd xmm0, xmm0
        jmp kol_table_LBB19_17
kol_table_LBB19_13:
        mov rdi, qword[rbp - 56]
        movapd dqword[rbp - 80], xmm0
        call spaces
        movapd xmm0, dqword[rbp - 80]
        cmp byte[rax], 0
        jne kol_table_LBB19_15
        movapd xmm2, dqword[kol_table_LCPI19_0]
        andpd xmm2, xmm0
        movsd xmm1, qword[kol_table_LCPI19_1]
        ucomisd xmm1, xmm2
        jb kol_table_LBB19_15
        mov byte[r14 + 264], 2
        movsd qword[r14 + 256], xmm0
        jmp kol_table_LBB19_17
uint_text:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
kol_table_LBB20_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja kol_table_LBB20_1
        mov eax, ecx
        lea edx, [rcx - 1]
        xor esi, esi
kol_table_LBB20_3:
        cmp rax, rsi
        je kol_table_LBB20_4
        mov r8d, edx
        mov r8b, byte[rbp + r8 - 10]
        mov byte[rdi + rsi], r8b
        inc rsi
        dec edx
        jmp kol_table_LBB20_3
kol_table_LBB20_4:
        mov byte[rdi + rax], 0
        mov eax, ecx
        add rsp, 10
        pop rbp
        ret
spaces:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kol_table_LBB21_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je kol_table_LBB21_3
        cmp ecx, 9
        jne kol_table_LBB21_4
kol_table_LBB21_3:
        inc rax
        jmp kol_table_LBB21_1
kol_table_LBB21_4:
        pop rbp
        ret
        align 8
kol_table_LCPI22_0:
        dq 0x4024000000000000
kol_table_LCPI22_1:
        dq 0x3fb999999999999a
        align 16
kol_table_LCPI22_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
number:
        mov rcx, qword[rdi]
        movzx edx, byte[rcx]
        cmp edx, 45
        je kol_table_LBB22_3
        cmp edx, 43
        jne kol_table_LBB22_2
kol_table_LBB22_3:
        mov r8b, byte[rcx + 1]
        inc rcx
        jmp kol_table_LBB22_4
kol_table_LBB22_2:
        mov r8d, edx
kol_table_LBB22_4:
        push rbp
        mov rbp, rsp
        lea eax, [r8 - 58]
        cmp al, -11
        ja kol_table_LBB22_7
        xor eax, eax
        cmp r8b, 46
        jne kol_table_LBB22_32
        mov r9b, byte[rcx + 1]
        add r9b, -58
        cmp r9b, -10
        jb kol_table_LBB22_32
kol_table_LBB22_7:
        inc rcx
        xorpd xmm0, xmm0
        movsd xmm1, qword[kol_table_LCPI22_0]
kol_table_LBB22_8:
        lea eax, [r8 - 58]
        cmp al, -10
        jb kol_table_LBB22_10
        movzx eax, r8b
        add eax, -48
        cvtsi2sd xmm2, eax
        mulsd xmm0, xmm1
        addsd xmm0, xmm2
        mov r8b, byte[rcx]
        inc rcx
        jmp kol_table_LBB22_8
kol_table_LBB22_10:
        cmp r8b, 46
        jne kol_table_LBB22_11
        movsd xmm2, qword[kol_table_LCPI22_1]
        movapd xmm3, xmm2
kol_table_LBB22_17:
        mov r8b, byte[rcx]
        lea eax, [r8 - 58]
        cmp al, -10
        jb kol_table_LBB22_12
        movzx eax, r8b
        add eax, -48
        cvtsi2sd xmm4, eax
        mulsd xmm4, xmm3
        addsd xmm0, xmm4
        mulsd xmm3, xmm2
        inc rcx
        jmp kol_table_LBB22_17
kol_table_LBB22_11:
        dec rcx
kol_table_LBB22_12:
        lea eax, [r8 - 97]
        lea r9d, [r8 - 32]
        cmp al, 26
        movzx eax, r8b
        movzx r8d, r9b
        cmovae r8d, eax
        cmp r8b, 69
        jne kol_table_LBB22_29
        movzx eax, byte[rcx + 1]
        cmp eax, 45
        je kol_table_LBB22_19
        cmp eax, 43
        jne kol_table_LBB22_15
kol_table_LBB22_19:
        mov r8b, byte[rcx + 2]
        add rcx, 2
        jmp kol_table_LBB22_20
kol_table_LBB22_15:
        inc rcx
        mov r8d, eax
kol_table_LBB22_20:
        add r8b, -58
        cmp r8b, -10
        jb kol_table_LBB22_21
        xor r8d, r8d
kol_table_LBB22_23:
        movzx r9d, byte[rcx]
        lea r10d, [r9 - 58]
        cmp r10b, -11
        jbe kol_table_LBB22_26
        imul r8d, r8d, 10
        inc rcx
        add r8d, r9d
        add r8d, -48
        cmp r8d, 308
        jbe kol_table_LBB22_23
kol_table_LBB22_21:
        xor eax, eax
        jmp kol_table_LBB22_32
kol_table_LBB22_27:
        cmp al, 45
        je kol_table_LBB22_28
        mulsd xmm0, xmm1
        jmp kol_table_LBB22_26
kol_table_LBB22_28:
        divsd xmm0, xmm1
kol_table_LBB22_26:
        sub r8d, 1
        jae kol_table_LBB22_27
kol_table_LBB22_29:
        cmp dl, 45
        jne kol_table_LBB22_31
        xorpd xmm0, dqword[kol_table_LCPI22_2]
kol_table_LBB22_31:
        movsd qword[rsi], xmm0
        mov qword[rdi], rcx
        push 1
        pop rax
kol_table_LBB22_32:
        pop rbp
        ret
        align 16
kol_table_LCPI23_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
kol_table_LCPI23_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
kol_table_LCPI23_8:
        dq 0x3fe0000000000000
        dq 0xbfe0000000000000
        align 8
kol_table_LCPI23_1:
        dq 0x400921fb54442d18
kol_table_LCPI23_2:
        dq 0x3eb0c6f7a0b5ed8d
kol_table_LCPI23_4:
        dq 0x430c6bf526340000
kol_table_LCPI23_5:
        dq 0x3ff0000000000000
kol_table_LCPI23_6:
        dq 0x40f0000000000000
kol_table_LCPI23_7:
        dq 0x4341c37937e08000
kol_table_LCPI23_9:
        dq 0xbeb0c6f7a0b5ed8d
expression:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov ebx, edx
        mov dword[rbp - 140], esi
        mov r14, rdi
        mov rdi, qword[rdi]
        call spaces
        cmp dword[r14 + 20], 0
        jne kol_table_LBB23_2
        mov r13, rax
        mov eax, dword[r14 + 16]
        add eax, ebx
        cmp eax, 20
        jb kol_table_LBB23_4
kol_table_LBB23_2:
        mov dword[r14 + 20], 1
        xorpd xmm0, xmm0
kol_table_LBB23_3:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kol_table_LBB23_4:
        mov qword[r14], r13
        and qword[rbp - 80], 0
        movzx eax, byte[r13]
        cmp eax, 40
        je kol_table_LBB23_9
        cmp eax, 45
        je kol_table_LBB23_7
        cmp eax, 43
        jne kol_table_LBB23_11
kol_table_LBB23_7:
        mov rax, r13
        inc rax
        mov qword[r14], rax
        inc ebx
        push 4
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call expression
        movsd qword[rbp - 80], xmm0
        cmp byte[r13], 45
        jne kol_table_LBB23_68
        movapd xmm1, dqword[kol_table_LCPI23_0]
        xorpd xmm0, xmm1
        movlpd qword[rbp - 80], xmm0
        jmp kol_table_LBB23_68
kol_table_LBB23_9:
        inc r13
        mov qword[r14], r13
        inc ebx
        push 1
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call expression
        movaps dqword[rbp - 64], xmm0
        movsd qword[rbp - 80], xmm0
        mov rdi, qword[r14]
        call spaces
        mov qword[r14], rax
        cmp byte[rax], 41
        jne kol_table_LBB23_13
        inc rax
        mov qword[r14], rax
        jmp kol_table_LBB23_14
kol_table_LBB23_11:
        lea r12, [rbp - 168]
        mov qword[r12], r13
        lea rsi, [rbp - 200]
        mov rdi, r12
        call reference
        mov rcx, qword[r12]
        test eax, eax
        je kol_table_LBB23_15
        mov qword[r14], rcx
        mov rsi, qword[rbp - 200]
        mov rdi, r14
        call cell_value
        movsd qword[rbp - 80], xmm0
        jmp kol_table_LBB23_67
kol_table_LBB23_13:
        mov dword[r14 + 20], 1
kol_table_LBB23_14:
        movapd xmm0, dqword[rbp - 64]
        jmp kol_table_LBB23_68
kol_table_LBB23_15:
        movzx eax, byte[rcx]
        lea edx, [rax - 97]
        lea esi, [rax - 32]
        cmp dl, 26
        movzx edx, sil
        cmovae edx, eax
        add dl, -91
        cmp dl, -26
        jae kol_table_LBB23_18
        lea rsi, [rbp - 80]
        mov rdi, r14
        call number
        test eax, eax
        jne kol_table_LBB23_67
        mov dword[r14 + 20], 1
        jmp kol_table_LBB23_67
kol_table_LBB23_18:
        dec rcx
        mov rax, rcx
        sub rax, r13
kol_table_LBB23_19:
        movzx edx, byte[rcx + 1]
        inc rcx
        lea esi, [rdx - 97]
        lea edi, [rdx - 32]
        cmp sil, 26
        movzx esi, dil
        cmovae esi, edx
        add sil, -91
        inc rax
        cmp sil, -27
        ja kol_table_LBB23_19
        mov qword[rbp - 168], rcx
        mov ecx, eax
        mov edx, eax
        xor r12d, r12d
        lea rsi, [names]
        mov qword[rbp - 64], rbx
kol_table_LBB23_21:
        cmp r12, 27
        je kol_table_LBB23_64
        mov rdi, qword[rsi + 8*r12]
        mov r8d, eax
        xor r9d, r9d
kol_table_LBB23_23:
        cmp rdx, r9
        je kol_table_LBB23_28
        mov r10b, byte[rdi + r9]
        test r10b, r10b
        je kol_table_LBB23_27
        movzx r11d, byte[r13 + r9]
        lea ebx, [r11 - 97]
        lea r15d, [r11 - 32]
        cmp bl, 26
        movzx ebx, r15b
        cmovae ebx, r11d
        cmp bl, r10b
        mov rbx, qword[rbp - 64]
        jne kol_table_LBB23_27
        inc r9
        dec r8d
        jmp kol_table_LBB23_23
kol_table_LBB23_27:
        test r8d, r8d
        jne kol_table_LBB23_29
kol_table_LBB23_28:
        cmp byte[rdi + rcx], 0
        je kol_table_LBB23_30
kol_table_LBB23_29:
        inc r12
        jmp kol_table_LBB23_21
kol_table_LBB23_30:
        add r13, rcx
        mov rdi, r13
        call spaces
        cmp byte[rax], 40
        jne kol_table_LBB23_64
        inc rax
        mov rdi, rax
        call spaces
        mov r13, rax
        mov qword[r14], rax
        cmp r12, 25
        jne kol_table_LBB23_36
        lea rdi, [rbp - 160]
        mov qword[rdi], r13
        lea rsi, [rbp - 112]
        call reference
        test eax, eax
        je kol_table_LBB23_64
        mov rdi, qword[rbp - 160]
        call spaces
        cmp byte[rax], 41
        jne kol_table_LBB23_64
        inc rax
        mov qword[r14], rax
        mov eax, dword[rbp - 112]
        imul rax, rax, 26928
        add rax, qword[r14 + 8]
        mov ecx, dword[rbp - 108]
        imul rcx, rcx, 272
        cmp byte[rcx + rax], 0
        jne kol_table_LBB23_65
        movsd xmm1, qword[kol_table_LCPI23_5]
        jmp kol_table_LBB23_66
kol_table_LBB23_36:
        xorpd xmm0, xmm0
        movapd dqword[rbp - 112], xmm0
        and qword[rbp - 96], 0
        lea rax, [rbp - 120]
        and qword[rax], 0
        lea rax, [rbp - 68]
        and dword[rax], 0
        lea r15d, [rbx + 1]
        mov dword[rbp - 124], r15d
kol_table_LBB23_37:
        cmp byte[r13], 41
        je kol_table_LBB23_59
        cmp dword[r14 + 20], 0
        jne kol_table_LBB23_64
        mov qword[rbp - 88], r13
        cmp r12, 3
        ja kol_table_LBB23_49
        lea rdi, [rbp - 88]
        lea rsi, [rbp - 160]
        call reference
        test eax, eax
        je kol_table_LBB23_49
        mov rdi, qword[rbp - 88]
        call spaces
        cmp byte[rax], 58
        jne kol_table_LBB23_49
        inc rax
        mov rdi, rax
        call spaces
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 88]
        lea rsi, [rbp - 184]
        call reference
        test eax, eax
        je kol_table_LBB23_58
        mov eax, dword[rbp - 160]
        mov ecx, dword[rbp - 156]
        mov edx, dword[rbp - 184]
        mov r15d, dword[rbp - 180]
        cmp eax, edx
        mov esi, edx
        cmovl esi, eax
        cmovg edx, eax
        mov dword[rbp - 132], edx
        cmp ecx, r15d
        mov eax, r15d
        cmovl eax, ecx
        mov dword[rbp - 128], eax
        cmovg r15d, ecx
kol_table_LBB23_44:
        cmp esi, dword[rbp - 132]
        jg kol_table_LBB23_56
        mov dword[rbp - 136], esi
        mov r13d, esi
        mov eax, dword[rbp - 128]
        mov ebx, eax
kol_table_LBB23_46:
        cmp ebx, r15d
        jg kol_table_LBB23_48
        mov rsi, rbx
        shl rsi, 32
        or rsi, r13
        mov rdi, r14
        call cell_value
        mov edi, r12d
        lea rsi, [rbp - 120]
        lea rdx, [rbp - 68]
        call accumulate
        inc ebx
        jmp kol_table_LBB23_46
kol_table_LBB23_48:
        mov esi, dword[rbp - 136]
        inc esi
        mov rbx, qword[rbp - 64]
        jmp kol_table_LBB23_44
kol_table_LBB23_49:
        mov rdi, r14
        push 1
        pop rsi
        mov edx, r15d
        call expression
        mov eax, dword[rbp - 68]
        cmp rax, 2
        ja kol_table_LBB23_51
        movsd qword[rbp + 8*rax - 112], xmm0
kol_table_LBB23_51:
        mov edi, r12d
        lea rsi, [rbp - 120]
        lea rdx, [rbp - 68]
        call accumulate
        mov rdi, qword[r14]
kol_table_LBB23_52:
        call spaces
        mov r13, rax
        mov qword[r14], rax
        movzx eax, byte[rax]
        cmp eax, 44
        je kol_table_LBB23_54
        cmp eax, 59
        jne kol_table_LBB23_57
kol_table_LBB23_54:
        inc r13
        mov rdi, r13
        call spaces
        mov r13, rax
        mov qword[r14], rax
        cmp byte[rax], 41
        jne kol_table_LBB23_37
        mov dword[r14 + 20], 1
        jmp kol_table_LBB23_37
kol_table_LBB23_56:
        mov rdi, qword[rbp - 88]
        mov qword[r14], rdi
        mov r15d, dword[rbp - 124]
        jmp kol_table_LBB23_52
kol_table_LBB23_57:
        cmp eax, 41
        je kol_table_LBB23_59
kol_table_LBB23_58:
        mov dword[r14 + 20], 1
kol_table_LBB23_59:
        cmp dword[r14 + 20], 0
        jne kol_table_LBB23_64
        cmp byte[r13], 41
        jne kol_table_LBB23_64
        cmp r12, 4
        setb cl
        inc r13
        mov qword[r14], r13
        mov eax, dword[rbp - 68]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne kol_table_LBB23_121
        movsd xmm1, qword[rbp - 120]
        cmp r12, 1
        jne kol_table_LBB23_161
        mov eax, eax
        cvtsi2sd xmm0, rax
        divsd xmm1, xmm0
        jmp kol_table_LBB23_161
kol_table_LBB23_64:
        mov dword[r14 + 20], 1
kol_table_LBB23_65:
        xorpd xmm1, xmm1
kol_table_LBB23_66:
        movsd qword[rbp - 80], xmm1
kol_table_LBB23_67:
        movsd xmm0, qword[rbp - 80]
        inc ebx
kol_table_LBB23_68:
        push 1
        pop r13
kol_table_LBB23_69:
        cmp dword[r14 + 20], 0
        jne kol_table_LBB23_3
        movapd dqword[rbp - 64], xmm0
        mov rdi, qword[r14]
        call spaces
        mov r12, rax
        movzx eax, byte[rax]
        lea ecx, [rax - 60]
        mov esi, r13d
        cmp ecx, 3
        jb kol_table_LBB23_84
        mov esi, r13d
        cmp eax, 33
        je kol_table_LBB23_84
        mov esi, r13d
        cmp eax, 35
        je kol_table_LBB23_84
        cmp eax, 37
        je kol_table_LBB23_81
        cmp eax, 42
        je kol_table_LBB23_81
        cmp eax, 43
        je kol_table_LBB23_79
        cmp eax, 94
        je kol_table_LBB23_82
        cmp eax, 47
        je kol_table_LBB23_81
        cmp eax, 45
        jne kol_table_LBB23_83
kol_table_LBB23_79:
        push 2
        jmp kol_table_LBB23_80
kol_table_LBB23_81:
        push 3
        jmp kol_table_LBB23_80
kol_table_LBB23_82:
        push 4
kol_table_LBB23_80:
        pop rsi
kol_table_LBB23_84:
        cmp esi, dword[rbp - 140]
        movapd xmm0, dqword[rbp - 64]
        jb kol_table_LBB23_3
        xor r15d, r15d
        cmp eax, 62
        ja kol_table_LBB23_88
        mov eax, eax
        mov rcx, 5764607531624169472
        bt rcx, rax
        jae kol_table_LBB23_88
        xor r15d, r15d
        cmp byte[r12 + 1], 61
        sete r15b
kol_table_LBB23_88:
        mov eax, r15d
        add rax, r12
        inc rax
        mov qword[r14], rax
        xor eax, eax
        cmp byte[r12], 94
        setne al
        add esi, eax
        mov rdi, r14
        mov edx, ebx
        call expression
        movapd xmm1, xmm0
        movzx eax, byte[r12]
        cmp eax, 33
        je kol_table_LBB23_108
        movapd xmm2, xmm1
        movapd xmm4, dqword[rbp - 64]
        subsd xmm2, xmm4
        cmp eax, 35
        je kol_table_LBB23_101
        cmp eax, 37
        je kol_table_LBB23_116
        cmp eax, 42
        je kol_table_LBB23_107
        cmp eax, 94
        je kol_table_LBB23_106
        movapd xmm0, xmm4
        subsd xmm0, xmm1
        cmp eax, 45
        je kol_table_LBB23_120
        cmp eax, 47
        je kol_table_LBB23_102
        cmp eax, 60
        je kol_table_LBB23_105
        cmp eax, 61
        je kol_table_LBB23_111
        cmp eax, 62
        je kol_table_LBB23_114
        cmp eax, 43
        jne kol_table_LBB23_119
        addsd xmm1, xmm4
        jmp kol_table_LBB23_100
kol_table_LBB23_83:
        xor esi, esi
        jmp kol_table_LBB23_84
kol_table_LBB23_101:
        subsd xmm4, xmm1
        movsd xmm1, qword[kol_table_LCPI23_2]
        movapd xmm0, xmm1
        cmpltsd xmm0, xmm2
        cmpltsd xmm1, xmm4
        orpd xmm1, xmm0
        jmp kol_table_LBB23_110
kol_table_LBB23_102:
        movapd xmm0, xmm1
        andpd xmm0, dqword[kol_table_LCPI23_3]
        ucomisd xmm0, qword[kol_table_LCPI23_2]
        jb kol_table_LBB23_119
        divsd xmm4, xmm1
        jmp kol_table_LBB23_104
kol_table_LBB23_105:
        movapd xmm0, xmm1
        addsd xmm0, qword[kol_table_LCPI23_2]
        xor eax, eax
        ucomisd xmm0, xmm4
        setae al
        addsd xmm1, qword[kol_table_LCPI23_9]
        xor ecx, ecx
        ucomisd xmm1, xmm4
        jmp kol_table_LBB23_115
kol_table_LBB23_106:
        mov rdi, r14
        movapd xmm0, xmm4
        call power
        jmp kol_table_LBB23_120
kol_table_LBB23_107:
        mulsd xmm1, xmm4
kol_table_LBB23_100:
        movapd xmm0, xmm1
        jmp kol_table_LBB23_120
kol_table_LBB23_108:
        test r15d, r15d
        movapd xmm2, dqword[rbp - 64]
        je kol_table_LBB23_119
        movapd xmm0, xmm2
        subsd xmm0, xmm1
        subsd xmm1, xmm2
        movsd xmm3, qword[kol_table_LCPI23_2]
        movapd xmm2, xmm3
        cmpltsd xmm2, xmm1
        movapd xmm1, xmm3
        cmpltsd xmm1, xmm0
        orpd xmm1, xmm2
kol_table_LBB23_110:
        movd eax, xmm1
        jmp kol_table_LBB23_112
kol_table_LBB23_111:
        movsd xmm1, qword[kol_table_LCPI23_2]
        cmplesd xmm2, xmm1
        cmplesd xmm0, xmm1
        andpd xmm0, xmm2
        movd eax, xmm0
kol_table_LBB23_112:
        and eax, 1
        jmp kol_table_LBB23_113
kol_table_LBB23_114:
        movapd xmm0, xmm1
        addsd xmm0, qword[kol_table_LCPI23_9]
        xor eax, eax
        ucomisd xmm4, xmm0
        setae al
        addsd xmm1, qword[kol_table_LCPI23_2]
        xor ecx, ecx
        ucomisd xmm4, xmm1
kol_table_LBB23_115:
        seta cl
        test r15d, r15d
        cmove eax, ecx
        movzx eax, al
kol_table_LBB23_113:
        cvtsi2sd xmm0, eax
        jmp kol_table_LBB23_120
kol_table_LBB23_116:
        movapd xmm0, xmm1
        andpd xmm0, dqword[kol_table_LCPI23_3]
        ucomisd xmm0, qword[kol_table_LCPI23_2]
        jb kol_table_LBB23_119
        movapd xmm0, xmm4
        divsd xmm0, xmm1
        movapd xmm2, xmm0
        andpd xmm2, dqword[kol_table_LCPI23_3]
        movsd xmm3, qword[kol_table_LCPI23_7]
        ucomisd xmm3, xmm2
        jbe kol_table_LBB23_119
        cvttsd2si rax, xmm0
        cvtsi2sd xmm2, rax
        xor ecx, ecx
        ucomisd xmm2, xmm0
        seta cl
        sub rax, rcx
        cvtsi2sd xmm0, rax
        mulsd xmm1, xmm0
        subsd xmm4, xmm1
kol_table_LBB23_104:
        movapd xmm0, xmm4
        jmp kol_table_LBB23_120
kol_table_LBB23_119:
        mov dword[r14 + 20], 1
        xorpd xmm0, xmm0
kol_table_LBB23_120:
        movsd qword[rbp - 80], xmm0
        jmp kol_table_LBB23_69
kol_table_LBB23_121:
        test eax, eax
        sete cl
        cmp r12, 13
        sete dl
        test dl, cl
        je kol_table_LBB23_123
        movsd xmm1, qword[kol_table_LCPI23_1]
        jmp kol_table_LBB23_161
kol_table_LBB23_123:
        test eax, eax
        sete cl
        cmp r12, 14
        sete dl
        test dl, cl
        je kol_table_LBB23_125
        movsd xmm1, qword[kol_table_LCPI23_2]
        jmp kol_table_LBB23_161
kol_table_LBB23_125:
        cmp eax, 3
        setne cl
        cmp r12, 9
        setne dl
        or dl, cl
        jne kol_table_LBB23_127
        xorpd xmm0, xmm0
        cmpeqsd xmm0, qword[rbp - 112]
        movq rax, xmm0
        and eax, 1
        movsd xmm1, qword[rbp + 8*rax - 104]
        jmp kol_table_LBB23_161
kol_table_LBB23_127:
        cmp eax, 2
        jne kol_table_LBB23_133
        cmp r12d, 8
        je kol_table_LBB23_153
        cmp r12d, 12
        je kol_table_LBB23_150
        cmp r12d, 11
        je kol_table_LBB23_151
        cmp r12d, 10
        jne kol_table_LBB23_160
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 104]
        cmpneqsd xmm1, xmm0
        cmpneqsd xmm0, qword[rbp - 112]
        andpd xmm0, xmm1
        jmp kol_table_LBB23_152
kol_table_LBB23_133:
        cmp eax, 1
        jne kol_table_LBB23_160
        movsd xmm0, qword[rbp - 112]
        cmp r12, 4
        jne kol_table_LBB23_136
        movapd xmm1, dqword[kol_table_LCPI23_0]
        xorpd xmm1, xmm0
        maxsd xmm1, xmm0
        jmp kol_table_LBB23_161
kol_table_LBB23_136:
        lea edi, [r12 - 15]
        cmp edi, 9
        ja kol_table_LBB23_146
        ucomisd xmm0, xmm0
        jp kol_table_LBB23_146
        movapd xmm1, dqword[kol_table_LCPI23_3]
        andpd xmm1, xmm0
        cmp r12, 18
        ja kol_table_LBB23_140
        ucomisd xmm1, qword[kol_table_LCPI23_4]
        ja kol_table_LBB23_146
kol_table_LBB23_140:
        lea eax, [r12 - 19]
        cmp eax, 1
        ja kol_table_LBB23_142
        ucomisd xmm1, qword[kol_table_LCPI23_5]
        ja kol_table_LBB23_146
kol_table_LBB23_142:
        cmp r12, 22
        jne kol_table_LBB23_144
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jae kol_table_LBB23_146
kol_table_LBB23_144:
        cmp r12, 24
        jne kol_table_LBB23_165
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe kol_table_LBB23_165
kol_table_LBB23_146:
        cmp r12, 26
        jne kol_table_LBB23_155
        ucomisd xmm0, qword[kol_table_LCPI23_5]
        jb kol_table_LBB23_155
        movsd xmm1, qword[kol_table_LCPI23_6]
        ucomisd xmm1, xmm0
        jb kol_table_LBB23_155
        imul eax, dword[random_seed], 257
        add eax, 739
        movzx ecx, ax
        mov dword[random_seed], ecx
        cvttsd2si rcx, xmm0
        xor edx, edx
        div ecx
        cvtsi2sd xmm1, edx
        jmp kol_table_LBB23_161
kol_table_LBB23_150:
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 104]
        cmpneqsd xmm1, xmm0
        cmpneqsd xmm0, qword[rbp - 112]
        xorpd xmm0, xmm1
        jmp kol_table_LBB23_152
kol_table_LBB23_151:
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 104]
        cmpneqsd xmm1, xmm0
        cmpneqsd xmm0, qword[rbp - 112]
        orpd xmm0, xmm1
kol_table_LBB23_152:
        movd eax, xmm0
        and eax, 1
        cvtsi2sd xmm1, eax
        jmp kol_table_LBB23_161
kol_table_LBB23_153:
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 104]
        mov rdi, r14
        call power
kol_table_LBB23_154:
        movapd xmm1, xmm0
        jmp kol_table_LBB23_161
kol_table_LBB23_155:
        lea eax, [r12 - 5]
        cmp eax, 2
        ja kol_table_LBB23_160
        movapd xmm1, dqword[kol_table_LCPI23_3]
        andpd xmm1, xmm0
        movsd xmm2, qword[kol_table_LCPI23_7]
        ucomisd xmm2, xmm1
        jbe kol_table_LBB23_160
        cvttsd2si rax, xmm0
        cvtsi2sd xmm1, rax
        cmp r12d, 6
        je kol_table_LBB23_162
        cmp r12d, 5
        jne kol_table_LBB23_163
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        sub rax, rcx
        jmp kol_table_LBB23_164
kol_table_LBB23_160:
        mov dword[r14 + 20], 1
        xorpd xmm1, xmm1
kol_table_LBB23_161:
        mov rbx, qword[rbp - 64]
        jmp kol_table_LBB23_66
kol_table_LBB23_162:
        xor ecx, ecx
        ucomisd xmm0, xmm1
        seta cl
        add rax, rcx
        jmp kol_table_LBB23_164
kol_table_LBB23_163:
        xorpd xmm1, xmm1
        xor eax, eax
        ucomisd xmm1, xmm0
        seta al
        lea rcx, [kol_table_LCPI23_8]
        addsd xmm0, qword[rcx + 8*rax]
        cvttsd2si rax, xmm0
kol_table_LBB23_164:
        cvtsi2sd xmm1, rax
        jmp kol_table_LBB23_161
kol_table_LBB23_165:
        call table_math
        jmp kol_table_LBB23_154
reference:
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, qword[rdi]
        xor eax, eax
        cmp byte[rcx], 36
        sete al
        mov dword[rsi + 12], eax
        movzx edx, byte[rcx + rax]
        lea r8d, [rdx - 97]
        lea r9d, [rdx - 32]
        cmp r8b, 26
        movzx r8d, r9b
        cmovae r8d, edx
        add r8b, -91
        cmp r8b, -26
        jb kol_table_LBB24_1
        add rcx, rax
        xor edx, edx
kol_table_LBB24_3:
        movzx eax, byte[rcx]
        lea r8d, [rax - 97]
        lea r9d, [rax - 32]
        cmp r8b, 26
        movzx r8d, r9b
        cmovae r8d, eax
        lea r9d, [r8 - 91]
        cmp r9b, -26
        jb kol_table_LBB24_5
        imul eax, edx, 26
        inc rcx
        movzx edx, r8b
        add edx, eax
        add edx, -64
        cmp edx, 99
        ja kol_table_LBB24_1
        jmp kol_table_LBB24_3
kol_table_LBB24_5:
        xor r8d, r8d
        cmp al, 36
        sete r8b
        mov dword[rsi + 8], r8d
        mov al, byte[rcx + r8]
        lea r9d, [rax - 58]
        cmp r9b, -10
        jae kol_table_LBB24_6
kol_table_LBB24_1:
        xor eax, eax
kol_table_LBB24_14:
        pop rbx
        pop rbp
        ret
kol_table_LBB24_6:
        xor r9d, r9d
kol_table_LBB24_8:
        lea r11d, [rax - 58]
        movzx r10d, al
        cmp r11b, -10
        jb kol_table_LBB24_10
        imul eax, r9d, 10
        lea r9d, [r10 + rax]
        add r9d, -48
        cmp r9d, 99
        ja kol_table_LBB24_1
        mov al, byte[rcx + r8 + 1]
        inc r8
        jmp kol_table_LBB24_8
kol_table_LBB24_10:
        xor eax, eax
        test r9d, r9d
        je kol_table_LBB24_14
        lea r11d, [r10 - 97]
        lea ebx, [r10 - 32]
        cmp r11b, 26
        movzx r11d, bl
        cmovae r11d, r10d
        cmp r10b, 36
        je kol_table_LBB24_14
        add r11b, -65
        cmp r11b, 26
        jb kol_table_LBB24_14
        add rcx, r8
        dec r9d
        mov dword[rsi], r9d
        dec edx
        mov dword[rsi + 4], edx
        mov qword[rdi], rcx
        push 1
        pop rax
        jmp kol_table_LBB24_14
accumulate:
        push rbp
        mov rbp, rsp
        cmp edi, 3
        je kol_table_LBB25_5
        cmp edi, 2
        jne kol_table_LBB25_7
        mov eax, dword[rdx]
        test eax, eax
        je kol_table_LBB25_4
        movsd xmm1, qword[rsi]
        ucomisd xmm1, xmm0
        ja kol_table_LBB25_4
        jmp kol_table_LBB25_8
kol_table_LBB25_5:
        mov eax, dword[rdx]
        test eax, eax
        je kol_table_LBB25_4
        ucomisd xmm0, qword[rsi]
        jbe kol_table_LBB25_8
kol_table_LBB25_4:
        movsd qword[rsi], xmm0
        jmp kol_table_LBB25_8
kol_table_LBB25_7:
        addsd xmm0, qword[rsi]
        movsd qword[rsi], xmm0
        mov eax, dword[rdx]
kol_table_LBB25_8:
        inc eax
        mov dword[rdx], eax
        pop rbp
        ret
        align 16
kol_table_LCPI26_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
kol_table_LCPI26_1:
        dq 0x4090000000000000
kol_table_LCPI26_2:
        dq 0x3ff0000000000000
power:
        movapd xmm5, xmm0
        movapd xmm2, dqword[kol_table_LCPI26_0]
        andpd xmm2, xmm1
        movsd xmm0, qword[kol_table_LCPI26_1]
        ucomisd xmm0, xmm2
        jb kol_table_LBB26_3
        xorpd xmm0, xmm0
        ucomisd xmm5, xmm0
        jne kol_table_LBB26_4
        jp kol_table_LBB26_4
        ucomisd xmm0, xmm1
        jbe kol_table_LBB26_4
kol_table_LBB26_3:
        mov dword[rdi + 20], 1
        xorpd xmm0, xmm0
        ret
kol_table_LBB26_4:
        cvttpd2dq xmm0, xmm1
        cvtdq2pd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne kol_table_LBB26_5
        jnp kol_table_LBB26_9
kol_table_LBB26_5:
        xorpd xmm0, xmm0
        ucomisd xmm5, xmm0
        jbe kol_table_LBB26_6
        push rbp
        mov rbp, rsp
        sub rsp, 16
        push 7
        pop rdi
        movapd xmm0, xmm5
        movapd dqword[rbp - 16], xmm1
        call table_math
        mulsd xmm0, qword[rbp - 16]
        push 8
        pop rdi
        add rsp, 16
        pop rbp
        jmp table_math
kol_table_LBB26_9:
        movsd xmm0, qword[kol_table_LCPI26_2]
        movapd xmm3, xmm0
        divsd xmm3, xmm5
        xorpd xmm4, xmm4
        cmpltsd xmm1, xmm4
        andpd xmm3, xmm1
        andnpd xmm1, xmm5
        orpd xmm1, xmm3
        cvttsd2si rax, xmm2
kol_table_LBB26_10:
        test eax, eax
        je kol_table_LBB26_8
        test al, 1
        je kol_table_LBB26_13
        mulsd xmm0, xmm1
kol_table_LBB26_13:
        mulsd xmm1, xmm1
        shr eax, 1
        jmp kol_table_LBB26_10
kol_table_LBB26_6:
        ucomisd xmm0, xmm5
        jbe kol_table_LBB26_8
        mov dword[rdi + 20], 1
kol_table_LBB26_8:
        ret
emit_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
kol_table_LBB27_1:
        mov al, byte[rbx]
        test al, al
        je kol_table_LBB27_3
        inc rbx
        movsx edi, al
        call emit_char
        jmp kol_table_LBB27_1
kol_table_LBB27_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
emit_sizes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
        push 44
        pop r14
kol_table_LBB28_1:
        test r15, r15
        je kol_table_LBB28_4
        cmp r15, 99
        je kol_table_LBB28_5
        mov edi, r14d
        call emit_char
kol_table_LBB28_4:
        movzx edi, word[rbx + 2*r15]
        call emit_number
        inc r15
        jmp kol_table_LBB28_1
kol_table_LBB28_5:
        push 10
        pop rdi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp emit_char
emit_number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov esi, edi
        lea rbx, [rbp - 20]
        mov rdi, rbx
        call uint_text
        mov rdi, rbx
        call emit_text
        add rsp, 24
        pop rbx
        pop rbp
        ret
fill_edges:
        push rbp
        mov rbp, rsp
        mov dword[r8], edx
        mov eax, esi
        lea rdi, [rdi + 2*rax]
        xor esi, esi
kol_table_LBB30_1:
        lea r10d, [rax + rsi]
        cmp r10d, 98
        ja kol_table_LBB30_4
        cmp edx, ecx
        jae kol_table_LBB30_4
        movzx r10d, word[rdi + 2*rsi]
        add edx, r10d
        cmp edx, ecx
        cmovge edx, ecx
        mov dword[r8 + 4*rsi + 4], edx
        inc rsi
        jmp kol_table_LBB30_1
kol_table_LBB30_4:
        mov dword[r9], esi
        pop rbp
        ret
box:
        cmp esi, 489
        jg kol_table_LBB31_10
        cmp edi, 717
        jg kol_table_LBB31_10
        mov eax, esi
        or eax, edi
        js kol_table_LBB31_10
        push rbp
        mov rbp, rsp
        mov eax, 718
        sub eax, edi
        cmp edx, eax
        cmovl eax, edx
        mov edx, 490
        sub edx, esi
        cmp ecx, edx
        cmovl edx, ecx
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        movsxd rsi, esi
        movsxd rdi, edi
        test edx, edx
        cmovle edx, ecx
        imul rsi, rsi, 2872
        lea rdi, [rsi + 4*rdi]
        lea rsi, [frame]
        add rsi, rdi
kol_table_LBB31_4:
        cmp rcx, rdx
        je kol_table_LBB31_9
        xor edi, edi
kol_table_LBB31_6:
        cmp rax, rdi
        je kol_table_LBB31_7
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp kol_table_LBB31_6
kol_table_LBB31_7:
        inc rcx
        add rsi, 2872
        jmp kol_table_LBB31_4
kol_table_LBB31_9:
        pop rbp
kol_table_LBB31_10:
        ret
column_text:
        push rbp
        mov rbp, rsp
        xor r8d, r8d
        push 26
        pop rcx
        cmp esi, 26
        jb kol_table_LBB32_2
        mov eax, esi
        xor edx, edx
        div ecx
        add al, 64
        mov byte[rdi], al
        push 1
        pop r8
kol_table_LBB32_2:
        mov eax, esi
        xor edx, edx
        div ecx
        add dl, 65
        mov ecx, r8d
        lea rax, [rcx + 1]
        mov byte[rdi + rcx], dl
        mov byte[rdi + rcx + 1], 0
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rcx, r12d
        movsxd rdx, r14d
        movsxd rsi, r13d
        movsxd rdi, r15d
        add rdi, -7
        imul r8, rcx, 2872
        lea r9, [r8 + 4*rsi]
        lea r8, [frame]
        add r8, r9
kol_table_LBB33_1:
        movzx r9d, byte[rbx]
        test r9, r9
        je kol_table_LBB33_12
        cmp rsi, rdi
        jge kol_table_LBB33_12
        shl r9d, 4
        add r9, rax
        mov r10, r8
        xor r11d, r11d
kol_table_LBB33_4:
        cmp r11, 16
        je kol_table_LBB33_13
        lea r14, [r11 + rcx]
        cmp r14, rdx
        jge kol_table_LBB33_13
        xor r14d, r14d
kol_table_LBB33_7:
        cmp r14, 8
        je kol_table_LBB33_8
        movzx r15d, byte[r9 + r11]
        bt r15d, r14d
        jae kol_table_LBB33_11
        and dword[r10 + 4*r14], 0
kol_table_LBB33_11:
        inc r14
        jmp kol_table_LBB33_7
kol_table_LBB33_8:
        inc r11
        add r10, 2872
        jmp kol_table_LBB33_4
kol_table_LBB33_13:
        inc rbx
        add rsi, 8
        add r8, 32
        jmp kol_table_LBB33_1
kol_table_LBB33_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        push 50
        pop r15
        push 23
        pop rcx
        mov esi, 452
        mov edx, r15d
        mov r8d, 10526880
        call box
        lea edi, [r14 + 1]
        push 48
        pop rdx
        push 21
        pop rcx
        mov esi, 453
        mov r8d, 15329251
        call box
        mov rdi, rbx
        call length
        shl eax, 3
        sub r15d, eax
        sar r15d, 1
        add r15d, r14d
        add r14d, 50
        mov edi, r15d
        mov esi, 456
        mov edx, r14d
        mov ecx, 475
        mov r8, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp text
copy_cells:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 48], edi
        mov eax, dword[anchor_row]
        mov edi, dword[current_row]
        mov ecx, eax
        sub ecx, edi
        mov edx, edi
        cmovl edx, eax
        mov qword[rbp - 56], rdx
        mov edx, dword[anchor_col]
        mov r9d, dword[current_col]
        mov esi, edx
        sub esi, r9d
        mov r8d, r9d
        cmovl r8d, edx
        mov dword[rbp - 44], r8d
        sub edi, eax
        cmovl edi, ecx
        inc edi
        mov qword[rbp - 80], rdi
        mov dword[clip_rows], edi
        sub r9d, edx
        cmovl r9d, esi
        inc r9d
        mov qword[rbp - 72], r9
        mov dword[clip_cols], r9d
        mov rax, qword[storage]
        mov qword[rbp - 64], rax
        lea r14, [rax + 5332544]
        xor ecx, ecx
kol_table_LBB35_1:
        cmp rcx, qword[rbp - 80]
        je kol_table_LBB35_8
        mov rax, qword[rbp - 56]
        mov qword[rbp - 88], rcx
        add eax, ecx
        imul r12, rax, 26928
        add r12, qword[rbp - 64]
        mov qword[rbp - 96], r14
        mov r13d, dword[rbp - 44]
        mov rbx, qword[rbp - 72]
kol_table_LBB35_3:
        sub rbx, 1
        jb kol_table_LBB35_4
        mov eax, r13d
        imul r15, rax, 272
        add r15, r12
        mov rdi, r14
        mov rsi, r15
        mov edx, 256
        call copy_string
        cmp dword[rbp - 48], 0
        je kol_table_LBB35_7
        mov byte[r15], 0
kol_table_LBB35_7:
        inc r13d
        add r14, 256
        jmp kol_table_LBB35_3
kol_table_LBB35_4:
        mov rcx, qword[rbp - 88]
        inc rcx
        mov r14, qword[rbp - 96]
        add r14, 25344
        jmp kol_table_LBB35_1
kol_table_LBB35_8:
        mov rax, qword[rbp - 56]
        mov dword[clip_origin_row], eax
        mov eax, dword[rbp - 44]
        mov dword[clip_origin_col], eax
        cmp dword[rbp - 48], 0
        je kol_table_LBB35_9
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp refresh
kol_table_LBB35_9:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
begin_edit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[mode], edi
        mov dword[action], esi
        xor eax, eax
        cmp edi, 2
        setne al
        shl eax, 7
        sub eax, -128
        lea rbx, [edit]
        mov rdi, rbx
        mov rsi, rdx
        mov edx, eax
        call copy_string
        mov rdi, rbx
        call length
        mov dword[edit_length], eax
        mov dword[cursor], eax
        mov byte[edit_selected], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
refresh:
        push rbp
        mov rbp, rsp
        and qword[message], 0
        mov byte[dirty], 1
        mov rax, qword[storage]
        xor ecx, ecx
kol_table_LBB37_1:
        cmp rcx, 99
        je kol_table_LBB37_6
        mov edx, 264
kol_table_LBB37_3:
        cmp rdx, 27192
        je kol_table_LBB37_4
        mov byte[rax + rdx], 0
        add rdx, 272
        jmp kol_table_LBB37_3
kol_table_LBB37_4:
        inc rcx
        add rax, 26928
        jmp kol_table_LBB37_1
kol_table_LBB37_6:
        pop rbp
        ret
translated:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], edx
        mov r13, rsi
        mov rbx, rdi
        cmp byte[rsi], 61
        jne kol_table_LBB38_2
        xor r14d, r14d
        mov al, 61
        lea r12, [rbp - 48]
kol_table_LBB38_5:
        mov r15d, r14d
        test al, al
        je kol_table_LBB38_26
        mov qword[rbp - 48], r13
        mov al, byte[r13]
        lea ecx, [rax - 48]
        cmp cl, 10
        setae cl
        cmp al, 46
        setne al
        test al, cl
        jne kol_table_LBB38_12
        mov rdi, r12
        lea rsi, [rbp - 104]
        call number
        test eax, eax
        je kol_table_LBB38_12
        mov rax, qword[rbp - 48]
        mov ecx, eax
        sub ecx, r13d
        add ecx, r14d
        cmp ecx, 255
        ja kol_table_LBB38_9
kol_table_LBB38_10:
        cmp r13, rax
        jae kol_table_LBB38_4
        mov cl, byte[r13]
        inc r13
        mov edx, r14d
        inc r14d
        mov byte[rbx + rdx], cl
        jmp kol_table_LBB38_10
kol_table_LBB38_12:
        mov rdi, r12
        lea rsi, [rbp - 88]
        call reference
        test eax, eax
        je kol_table_LBB38_21
        mov ecx, dword[rbp - 80]
        test ecx, ecx
        mov r13d, 0
        cmove r13d, dword[rbp - 56]
        mov eax, dword[rbp - 76]
        add r13d, dword[rbp - 88]
        test eax, eax
        mov esi, 0
        cmove esi, dword[rbp - 52]
        cmp r13d, 98
        ja kol_table_LBB38_9
        add esi, dword[rbp - 84]
        cmp esi, 98
        ja kol_table_LBB38_9
        test eax, eax
        mov dword[rbp - 60], ecx
        je kol_table_LBB38_16
        mov byte[rbp - 72], 36
        push 1
        pop rax
        jmp kol_table_LBB38_18
kol_table_LBB38_21:
        mov al, byte[r13]
        inc r13
        mov byte[rbp - 72], al
        push 1
        pop rax
        jmp kol_table_LBB38_22
kol_table_LBB38_16:
        xor eax, eax
kol_table_LBB38_18:
        mov eax, eax
        mov qword[rbp - 96], rax
        lea rdi, [rax + rbp]
        add rdi, -72
        call column_text
        mov r12d, eax
        add r12, qword[rbp - 96]
        cmp dword[rbp - 60], 0
        je kol_table_LBB38_20
        mov byte[rbp + r12 - 72], 36
        lea eax, [r12 + 1]
        mov r12d, eax
kol_table_LBB38_20:
        mov eax, r12d
        lea rdi, [rax + rbp]
        add rdi, -72
        inc r13d
        mov esi, r13d
        call uint_text
        add eax, r12d
        mov r13, qword[rbp - 48]
        lea r12, [rbp - 48]
kol_table_LBB38_22:
        lea ecx, [rax + r14]
        cmp ecx, 255
        ja kol_table_LBB38_9
        mov eax, eax
        xor ecx, ecx
kol_table_LBB38_24:
        cmp rax, rcx
        je kol_table_LBB38_3
        lea rdx, [r15 + rcx]
        mov sil, byte[rbp + rcx - 72]
        mov edx, edx
        mov byte[rbx + rdx], sil
        inc rcx
        jmp kol_table_LBB38_24
kol_table_LBB38_3:
        add r14d, ecx
kol_table_LBB38_4:
        mov al, byte[r13]
        jmp kol_table_LBB38_5
kol_table_LBB38_2:
        mov rdi, rbx
        mov rsi, r13
        mov edx, 256
        call copy_string
        jmp kol_table_LBB38_27
kol_table_LBB38_9:
        xor eax, eax
        jmp kol_table_LBB38_28
kol_table_LBB38_26:
        mov byte[rbx + r15], 0
kol_table_LBB38_27:
        push 1
        pop rax
kol_table_LBB38_28:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hit_index:
        push rbp
        mov rbp, rsp
        mov esi, esi
        xor ecx, ecx
        push -1
        pop rax
kol_table_LBB39_1:
        cmp rsi, rcx
        je kol_table_LBB39_6
        cmp edx, dword[rdi + 4*rcx]
        jb kol_table_LBB39_3
        cmp edx, dword[rdi + 4*rcx + 4]
        jb kol_table_LBB39_5
kol_table_LBB39_3:
        inc rcx
        jmp kol_table_LBB39_1
kol_table_LBB39_5:
        mov eax, ecx
kol_table_LBB39_6:
        pop rbp
        ret
divider:
        push rbp
        mov rbp, rsp
        push rbx
        lea r9d, [rdx + 3]
        push -1
        pop r8
        mov eax, r8d
kol_table_LBB40_1:
        lea r10d, [rax + 2]
        cmp r10d, esi
        ja kol_table_LBB40_2
        mov r10d, r10d
        mov r10d, dword[rdi + 4*r10]
        cmp r10d, ecx
        setae r11b
        cmp r10d, edx
        setb bl
        or bl, r11b
        cmp r10d, r9d
        seta r10b
        or r10b, bl
        inc eax
        test r10b, r10b
        jne kol_table_LBB40_1
        jmp kol_table_LBB40_4
kol_table_LBB40_2:
        mov eax, r8d
kol_table_LBB40_4:
        pop rbx
        pop rbp
        ret
kol_table_L_str:
        db 47,84,65,66,76,69,46,84,66,76,0
kol_table_L_str_1:
        db 78,101,119,32,116,97,98,108,101,46,0
kol_table_L_str_2:
        db 70,105,108,101,32,108,111,97,100,101,100,46,0
kol_table_L_str_3:
        db 67,111,117,108,100,32,110,111,116,32,108,111,97,100,32,116,104,101,32,116,97,98,108,101,46,0
kol_table_L_str_4:
        db 67,83,86,32,101,120,112,111,114,116,101,100,46,0
kol_table_L_str_5:
        db 70,105,108,101,32,115,97,118,101,100,46,0
kol_table_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,116,104,101,32,116,97,98,108,101,46,0
        align 16
signature:
        db 75,111,108,105,98,114,105,84,97,98,108,101,32,70,105,108,101,0
kol_table_L_str_7:
        db 35,0
        align 16
names:
        dq kol_table_L_str_8
        dq kol_table_L_str_9
        dq kol_table_L_str_10
        dq kol_table_L_str_11
        dq kol_table_L_str_12
        dq kol_table_L_str_13
        dq kol_table_L_str_14
        dq kol_table_L_str_15
        dq kol_table_L_str_16
        dq kol_table_L_str_17
        dq kol_table_L_str_18
        dq kol_table_L_str_19
        dq kol_table_L_str_20
        dq kol_table_L_str_21
        dq kol_table_L_str_22
        dq kol_table_L_str_23
        dq kol_table_L_str_24
        dq kol_table_L_str_25
        dq kol_table_L_str_26
        dq kol_table_L_str_27
        dq kol_table_L_str_28
        dq kol_table_L_str_29
        dq kol_table_L_str_30
        dq kol_table_L_str_31
        dq kol_table_L_str_32
        dq kol_table_L_str_33
        dq kol_table_L_str_34
kol_table_L_str_8:
        db 83,85,77,0
kol_table_L_str_9:
        db 65,86,71,0
kol_table_L_str_10:
        db 77,73,78,0
kol_table_L_str_11:
        db 77,65,88,0
kol_table_L_str_12:
        db 65,66,83,0
kol_table_L_str_13:
        db 70,76,79,79,82,0
kol_table_L_str_14:
        db 67,69,73,76,0
kol_table_L_str_15:
        db 82,79,85,78,68,0
kol_table_L_str_16:
        db 80,79,87,0
kol_table_L_str_17:
        db 73,70,0
kol_table_L_str_18:
        db 65,78,68,0
kol_table_L_str_19:
        db 79,82,0
kol_table_L_str_20:
        db 88,79,82,0
kol_table_L_str_21:
        db 80,73,0
kol_table_L_str_22:
        db 69,80,83,0
kol_table_L_str_23:
        db 83,73,78,0
kol_table_L_str_24:
        db 67,79,83,0
kol_table_L_str_25:
        db 84,71,0
kol_table_L_str_26:
        db 67,84,71,0
kol_table_L_str_27:
        db 65,82,67,83,73,78,0
kol_table_L_str_28:
        db 65,82,67,67,79,83,0
kol_table_L_str_29:
        db 65,82,67,84,71,0
kol_table_L_str_30:
        db 76,79,71,0
kol_table_L_str_31:
        db 69,88,80,0
kol_table_L_str_32:
        db 83,81,82,84,0
kol_table_L_str_33:
        db 73,83,78,85,76,76,0
kol_table_L_str_34:
        db 82,65,78,68,0
kol_table_L_str_35:
        db 70,105,108,101,110,97,109,101,58,0
kol_table_L_str_36:
        db 83,97,118,101,0
kol_table_L_str_37:
        db 76,111,97,100,0
kol_table_L_str_38:
        db 78,101,119,0
kol_table_L_str_39:
        db 67,101,108,108,58,0
kol_table_L_str_40:
        db 68,105,115,99,97,114,100,32,117,110,115,97,118,101,100,32,99,104,97,110,103,101,115,63,0
kol_table_L_str_41:
        db 69,110,116,101,114,32,68,105,115,99,97,114,100,32,32,32,32,32,69,115,99,32,67,97,110,99,101,108,0
kol_table_L_str_42:
        db 83,101,108,101,99,116,105,111,110,32,100,111,101,115,32,110,111,116,32,102,105,116,46,0
kol_table_L_str_43:
        db 65,32,112,97,115,116,101,100,32,102,111,114,109,117,108,97,32,119,111,117,108,100,32,108,101,97,118,101,32,116,104,101,32,116,97,98,108,101,46,0
kol_table_L_str_44:
        db 65,32,102,105,108,108,101,100,32,102,111,114,109,117,108,97,32,119,111,117,108,100,32,108,101,97,118,101,32,116,104,101,32,116,97,98,108,101,46,0
virtual at table_bss
        align 8
storage:
        rb 8
        align 4
finished:
        rb 1
        align 4
drag:
        rb 4
        align 4
mode:
        rb 4
        align 4
top_row:
        rb 4
        align 16
frame:
        rb 1407280
        align 4
left_col:
        rb 4
        align 4
dirty:
        rb 1
        align 4
last_hit:
        rb 4
        align 4
current_row:
        rb 4
        align 4
current_col:
        rb 4
        align 4
anchor_row:
        rb 4
        align 4
anchor_col:
        rb 4
        align 16
path:
        rb 128
        align 8
message:
        rb 8
        align 4
write_size:
        rb 4
        align 4
write_failed:
        rb 4
        align 16
write_buffer:
        rb 4096
        align 4
random_seed:
        rb 4
        align 16
col_edge:
        rb 400
        align 4
visible_cols:
        rb 4
        align 16
row_edge:
        rb 400
        align 4
visible_rows:
        rb 4
        align 4
fill_row:
        rb 4
        align 4
fill_col:
        rb 4
        align 4
show_formulas:
        rb 4
        align 4
cursor:
        rb 4
        align 4
edit_selected:
        rb 1
        align 4
edit_length:
        rb 4
        align 16
edit:
        rb 256
        align 4
action:
        rb 4
        align 4
clip_rows:
        rb 4
        align 4
clip_cols:
        rb 4
        align 4
clip_origin_row:
        rb 4
        align 4
clip_origin_col:
        rb 4
        align 4
drag_origin:
        rb 4
        align 4
drag_index:
        rb 4
        align 4
drag_size:
        rb 4
        align 8
last_tick:
        rb 8
end virtual
