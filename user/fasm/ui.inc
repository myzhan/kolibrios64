; Generated native x86-64 assembly.
fasm_guard:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rsi, rdi
        lea rdi, [fasm_guard.resolved]
        call canonical
        xor ebx, ebx
        test eax, eax
        je fasm_ui_LBB0_8
        lea rdi, [protected_source]
        lea rsi, [fasm_guard.resolved]
        call same_path
        test eax, eax
        je fasm_ui_LBB0_2
fasm_ui_LBB0_8:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
fasm_ui_LBB0_2:
        test r14d, r14d
        jne fasm_ui_LBB0_5
        cmp dword[emit_symbols], 0
        je fasm_ui_LBB0_5
        lea rdi, [protected_map]
        lea rsi, [fasm_guard.resolved]
        call same_path
        test eax, eax
        jne fasm_ui_LBB0_8
fasm_ui_LBB0_5:
        cmp byte[have_output], 1
        jne fasm_ui_LBB0_7
        lea rdi, [actual_output]
        lea rsi, [fasm_guard.resolved]
        call same_path
        xor ebx, ebx
        test eax, eax
        sete bl
        jmp fasm_ui_LBB0_8
fasm_ui_LBB0_7:
        lea rdi, [actual_output]
        lea rsi, [fasm_guard.resolved]
        mov edx, 4096
        call copy
        mov byte[have_output], 1
        push 1
        pop rbx
        jmp fasm_ui_LBB0_8
canonical:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movzx edx, byte[rsi]
        test edx, edx
        je fasm_ui_LBB1_1
        mov r15, rsi
        mov rbx, rdi
        lea eax, [rdx - 48]
        cmp al, 9
        ja fasm_ui_LBB1_7
        cmp byte[r15 + 1], 58
        jne fasm_ui_LBB1_7
        xor ecx, ecx
        cmp dl, 48
        je fasm_ui_LBB1_6
        mov byte[rbx], dl
        mov byte[rbx + 1], 58
        push 2
        pop rcx
fasm_ui_LBB1_6:
        add r15, 2
fasm_ui_LBB1_13:
        cmp ecx, 2
        jb fasm_ui_LBB1_45
        mov r14d, ecx
        jmp fasm_ui_LBB1_15
fasm_ui_LBB1_7:
        push 1
        pop rax
        xor r14d, r14d
        cmp edx, 47
        je fasm_ui_LBB1_17
        cmp edx, 92
        je fasm_ui_LBB1_17
        xor r12d, r12d
        push 10
        pop rdi
        push 75
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle fasm_ui_LBB1_44
        mov rdi, rbx
        call length
        mov r14d, eax
        cmp eax, 2
        jb fasm_ui_LBB1_11
        mov ecx, r14d
        dec ecx
        cmp byte[rbx + rcx], 47
        je fasm_ui_LBB1_13
fasm_ui_LBB1_15:
        xor eax, eax
        cmp byte[rbx + 1], 58
        sete al
        lea eax, [2*rax + 1]
        jmp fasm_ui_LBB1_16
fasm_ui_LBB1_45:
        push 1
        pop rax
        mov r14d, ecx
        jmp fasm_ui_LBB1_16
fasm_ui_LBB1_11:
        push 1
        pop rax
fasm_ui_LBB1_16:
        cmp r14d, eax
        jae fasm_ui_LBB1_18
fasm_ui_LBB1_17:
        mov ecx, r14d
        inc r14d
        mov byte[rbx + rcx], 47
fasm_ui_LBB1_18:
        mov esi, eax
fasm_ui_LBB1_19:
        mov r12, r15
fasm_ui_LBB1_20:
        movzx ecx, byte[r12]
        cmp ecx, 47
        je fasm_ui_LBB1_46
        cmp ecx, 92
        jne fasm_ui_LBB1_22
fasm_ui_LBB1_46:
        inc r12
        jmp fasm_ui_LBB1_20
fasm_ui_LBB1_22:
        mov eax, r14d
        test ecx, ecx
        je fasm_ui_LBB1_43
        xor r13d, r13d
        mov edx, ecx
fasm_ui_LBB1_24:
        test dl, dl
        je fasm_ui_LBB1_28
        movzx edx, dl
        cmp edx, 47
        je fasm_ui_LBB1_28
        cmp edx, 92
        je fasm_ui_LBB1_28
        mov dl, byte[r12 + r13 + 1]
        inc r13
        jmp fasm_ui_LBB1_24
fasm_ui_LBB1_28:
        cmp r13d, 1
        jne fasm_ui_LBB1_29
        lea r15, [r12 + r13]
        cmp cl, 46
        je fasm_ui_LBB1_19
        jmp fasm_ui_LBB1_39
fasm_ui_LBB1_29:
        cmp r13d, 2
        jne fasm_ui_LBB1_39
        cmp cl, 46
        jne fasm_ui_LBB1_39
        cmp byte[r12 + 1], 46
        jne fasm_ui_LBB1_39
        cmp r14d, esi
        mov ecx, esi
        cmovb ecx, r14d
        inc r14d
fasm_ui_LBB1_33:
        mov rdx, rax
        cmp rax, rsi
        jbe fasm_ui_LBB1_34
        lea rax, [rdx - 1]
        dec r14d
        cmp byte[rbx + rdx - 1], 47
        jne fasm_ui_LBB1_33
        jmp fasm_ui_LBB1_36
fasm_ui_LBB1_39:
        cmp r14d, esi
        jbe fasm_ui_LBB1_41
        inc r14d
        mov byte[rbx + rax], 47
fasm_ui_LBB1_41:
        mov edi, r14d
        lea r14, [rdi + r13]
        cmp r14d, 4095
        ja fasm_ui_LBB1_1
        add rdi, rbx
        mov edx, r13d
        mov r15, rsi
        mov rsi, r12
        call memcpy
        mov rsi, r15
fasm_ui_LBB1_37:
        add r12, r13
        mov r15, r12
        jmp fasm_ui_LBB1_19
fasm_ui_LBB1_34:
        mov r14d, ecx
fasm_ui_LBB1_36:
        cmp rsi, rdx
        sbb r14d, 0
        jmp fasm_ui_LBB1_37
fasm_ui_LBB1_43:
        mov byte[rbx + rax], 0
        xor r12d, r12d
        cmp r14d, esi
        seta r12b
        jmp fasm_ui_LBB1_44
fasm_ui_LBB1_1:
        xor r12d, r12d
fasm_ui_LBB1_44:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
same_path:
        push rbp
        mov rbp, rsp
        xor eax, eax
fasm_ui_LBB2_1:
        mov dl, byte[rdi + rax]
        mov cl, byte[rsi + rax]
        test dl, dl
        je fasm_ui_LBB2_5
        test cl, cl
        je fasm_ui_LBB2_5
        lea r8d, [rdx - 65]
        movzx r9d, dl
        or dl, 32
        cmp r8b, 26
        movzx edx, dl
        cmovae edx, r9d
        lea r8d, [rcx - 65]
        movzx r9d, cl
        or cl, 32
        cmp r8b, 26
        movzx ecx, cl
        cmovae ecx, r9d
        inc rax
        cmp dl, cl
        je fasm_ui_LBB2_1
        xor eax, eax
        jmp fasm_ui_LBB2_6
fasm_ui_LBB2_5:
        xor eax, eax
        cmp dl, cl
        sete al
fasm_ui_LBB2_6:
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        mov rdi, rsi
        call length
        lea r12d, [rbx - 1]
        cmp eax, ebx
        cmovb r12d, eax
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call memcpy
        mov byte[r15 + r12], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        xor edi, edi
        call reset_options
        lea rdi, [fields+8192]
        lea rsi, [fasm_ui_L_str]
        mov edx, 4096
        call copy
        test rbx, rbx
        je fasm_ui_LBB4_2
        mov al, byte[rbx]
        test al, al
        jne fasm_ui_LBB4_4
fasm_ui_LBB4_2:
        lea rdi, [fasm_ui_L_str_5]
        call path_fields
        call reset_edits
fasm_ui_LBB4_26:
        lea rbx, [edits]
fasm_ui_LBB4_27:
        call draw
fasm_ui_LBB4_28:
        call picker_pid
        test rax, rax
        je fasm_ui_LBB4_33
        call pick_result
        test rax, rax
        je fasm_ui_LBB4_33
        mov r14, rax
        mov byte[ran], 0
        lea rdi, [fasm_ui_L_str_6]
        call status
        mov rdi, r14
        call path_fields
        test eax, eax
        je fasm_ui_LBB4_32
        call reset_edits
fasm_ui_LBB4_32:
        call draw
fasm_ui_LBB4_33:
        call picker_pid
        mov ecx, dword[editing]
        imul rcx, rcx, 88
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 3
        movzx r14d, word[rcx + rbx + 56]
        xor ecx, ecx
        test r14w, 256
        setne cl
        lea rdx, [rcx + 2*rcx]
        dec rdx
        push 15
        pop rdi
        xor ecx, ecx
        mov r8, rax
        call native_call
        mov r15, rax
        test r14w, 256
        jne fasm_ui_LBB4_35
        mov eax, r15d
        and eax, 2
        je fasm_ui_LBB4_52
fasm_ui_LBB4_35:
        call field_pointer
        mov r13, rax
        shr r13, 32
        movzx r9d, ax
        mov ecx, eax
        shr ecx, 16
        mov edx, dword[editing]
        bt r13d, 8
        jb fasm_ui_LBB4_37
        imul r12, rdx, 88
        lea rdi, [rbx + r12]
        mov r14d, dword[r12 + rbx + 64]
        lea rsi, [canvas]
        mov edx, r9d
        mov r8d, r13d
        call edit_box_mouse
        cmp r14d, dword[r12 + rbx + 64]
        jne fasm_ui_LBB4_51
        jmp fasm_ui_LBB4_52
fasm_ui_LBB4_37:
        imul rdx, rdx, 88
        and byte[rdx + rbx + 57], -2
        lea edx, [rax - 5111808]
        lea edi, [r9 - 5]
        cmp edx, 983039
        ja fasm_ui_LBB4_40
        cmp edi, 175
        ja fasm_ui_LBB4_40
        xor eax, eax
        cmp dword[emit_symbols], 0
        sete al
        mov dword[emit_symbols], eax
        jmp fasm_ui_LBB4_51
fasm_ui_LBB4_40:
        add eax, -196608
        cmp eax, 4653055
        ja fasm_ui_LBB4_51
        lea esi, [rcx - 3]
        mov eax, esi
        xor edx, edx
        push 25
        pop r8
        div r8d
        cmp edx, 20
        ja fasm_ui_LBB4_51
        mov r12d, eax
        lea eax, [r9 - 72]
        cmp eax, 289
        ja fasm_ui_LBB4_44
        mov edi, r12d
        mov r14, r9
        call focus_field
        mov eax, r12d
        imul rax, rax, 88
        lea rdi, [rbx + rax]
        mov edx, dword[rax + rbx + 4]
        cmp r14d, edx
        cmovle r14d, edx
        add edx, dword[rax + rbx]
        mov ecx, dword[rax + rbx + 8]
        cmp r14d, edx
        cmovl edx, r14d
        lea rsi, [canvas]
        mov r8d, r13d
        call edit_box_mouse
fasm_ui_LBB4_51:
        call draw
fasm_ui_LBB4_52:
        test r15b, 1
        je fasm_ui_LBB4_28
        call field_key
        mov rdx, rax
        shr rdx, 32
        test dl, dl
        js fasm_ui_LBB4_28
        jmp fasm_ui_LBB4_54
fasm_ui_LBB4_44:
        cmp r9d, 369
        jb fasm_ui_LBB4_48
        cmp esi, 24
        ja fasm_ui_LBB4_47
        call compile
        jmp fasm_ui_LBB4_51
fasm_ui_LBB4_48:
        add ecx, -53
        cmp ecx, 24
        ja fasm_ui_LBB4_51
        cmp edi, 61
        ja fasm_ui_LBB4_51
        call open_file_dialog
        jmp fasm_ui_LBB4_51
fasm_ui_LBB4_47:
        add ecx, -53
        xor edi, edi
        cmp ecx, 25
        setb dil
        call execute
        jmp fasm_ui_LBB4_51
fasm_ui_LBB4_54:
        mov r8, rax
        shr r8, 48
        cmp dx, 15
        je fasm_ui_LBB4_60
        mov ecx, edx
        mov esi, 65535
        and ecx, esi
        cmp ecx, 28
        je fasm_ui_LBB4_61
        cmp ecx, 63
        je fasm_ui_LBB4_61
        cmp ecx, 1
        je fasm_ui_LBB4_85
        mov r14d, edx
        mov ecx, 65535
        and r14d, ecx
        mov ecx, edx
        and ecx, 65406
        cmp ecx, 64
        jne fasm_ui_LBB4_62
        xor edi, edi
        cmp r14d, 65
        sete dil
        call execute
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_61:
        call compile
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_60:
        mov eax, dword[editing]
        and r8d, 3
        cmp r8d, 1
        sbb eax, 0
        add eax, 2
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov edi, edx
        call focus_field
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_62:
        cmp r14d, 329
        jne fasm_ui_LBB4_64
        mov eax, dword[scroll]
        lea ecx, [rax - 10]
        cmp eax, 10
        mov eax, 0
        cmovl ecx, eax
        mov dword[scroll], ecx
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_64:
        cmp r14d, 337
        jne fasm_ui_LBB4_73
        test byte[ran], 1
        je fasm_ui_LBB4_73
        xor r14d, r14d
        call log_text
fasm_ui_LBB4_67:
        movzx ecx, byte[rax]
        cmp ecx, 10
        je fasm_ui_LBB4_71
        test ecx, ecx
        jne fasm_ui_LBB4_72
        jmp fasm_ui_LBB4_69
fasm_ui_LBB4_71:
        inc r14d
fasm_ui_LBB4_72:
        inc rax
        jmp fasm_ui_LBB4_67
fasm_ui_LBB4_73:
        mov ecx, dword[editing]
        imul rsi, rcx, 88
        lea r15, [rbx + rsi]
        mov edi, r8d
        and edi, 12
        cmp edi, 4
        jne fasm_ui_LBB4_84
        lea edi, [r14 - 45]
        cmp edi, 1
        ja fasm_ui_LBB4_80
        test byte[rsi + rbx + 56], 4
        je fasm_ui_LBB4_27
        mov eax, dword[rsi + rbx + 64]
        movzx edx, word[rsi + rbx + 76]
        cmp eax, edx
        mov edi, edx
        cmovb edi, eax
        shl rcx, 12
        lea rsi, [fields]
        add rcx, rsi
        add rdi, rcx
        sub rax, rdx
        mov rcx, rax
        neg rcx
        cmovs rcx, rax
        mov esi, ecx
        call text_clip_push
        test rax, rax
        js fasm_ui_LBB4_77
        cmp r14d, 45
        jne fasm_ui_LBB4_27
        mov rdi, r15
        lea rsi, [canvas]
        lea rdx, [fasm_ui_L_str_6]
        xor ecx, ecx
        call edit_box_replace
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_69:
        mov eax, dword[scroll]
        lea ecx, [rax + 15]
        cmp ecx, r14d
        jge fasm_ui_LBB4_27
        add eax, 10
        mov dword[scroll], eax
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_80:
        cmp r14d, 47
        jne fasm_ui_LBB4_84
        mov esi, 4096
        lea rdi, [edit_key.scratch]
        call text_clip_read
        test rax, rax
        jle fasm_ui_LBB4_83
        mov rdi, r15
        lea rsi, [canvas]
        lea rdx, [edit_key.scratch]
        mov ecx, eax
        call edit_box_replace
        test eax, eax
        jne fasm_ui_LBB4_27
fasm_ui_LBB4_83:
        lea rdi, [fasm_ui_L_str_51]
        call status
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_84:
        add r14d, -71
        and edx, 127
        cmp r14d, 13
        mov ecx, edx
        mov esi, 0
        cmovb ecx, esi
        cmp eax, 32
        cmovb ecx, edx
        mov rdi, r15
        lea rsi, [canvas]
        mov edx, eax
        call edit_box_key
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_77:
        lea rdi, [fasm_ui_L_str_50]
        call status
        jmp fasm_ui_LBB4_27
fasm_ui_LBB4_3:
        mov al, byte[rbx + 1]
        inc rbx
fasm_ui_LBB4_4:
        cmp al, 32
        je fasm_ui_LBB4_3
        lea rdi, [rbp - 48]
        mov qword[rdi], rbx
        lea rsi, [fasm_ui_L_str_1]
        call consume_option
        mov dword[emit_symbols], eax
        test eax, eax
        je fasm_ui_LBB4_9
        mov rax, qword[rbp - 48]
        dec rax
fasm_ui_LBB4_7:
        cmp byte[rax + 1], 32
        lea rax, [rax + 1]
        je fasm_ui_LBB4_7
        mov qword[rbp - 48], rax
fasm_ui_LBB4_9:
        lea rsi, [fasm_ui_L_str_2]
        lea rdi, [rbp - 48]
        call consume_option
        mov ebx, eax
        mov dword[rbp - 56], eax
        test eax, eax
        je fasm_ui_LBB4_11
        xor ecx, ecx
        jmp fasm_ui_LBB4_12
fasm_ui_LBB4_85:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB4_11:
        lea rsi, [fasm_ui_L_str_3]
        lea rdi, [rbp - 48]
        call consume_option
        test eax, eax
        setne cl
fasm_ui_LBB4_12:
        movzx eax, cl
        mov dword[rbp - 52], eax
        mov al, 1
        test ebx, ebx
        jne fasm_ui_LBB4_15
        test cl, cl
        jne fasm_ui_LBB4_15
        lea rsi, [fasm_ui_L_str_4]
        lea rdi, [rbp - 48]
        call consume_option
        test eax, eax
        setne al
fasm_ui_LBB4_15:
        mov rdi, qword[rbp - 48]
        mov rcx, rdi
fasm_ui_LBB4_16:
        movzx edx, byte[rcx]
        test edx, edx
        je fasm_ui_LBB4_19
        cmp edx, 44
        je fasm_ui_LBB4_19
        inc rcx
        jmp fasm_ui_LBB4_16
fasm_ui_LBB4_19:
        test dl, dl
        setne cl
        not al
        test al, cl
        jne fasm_ui_LBB4_21
        call path_fields
        jmp fasm_ui_LBB4_22
fasm_ui_LBB4_21:
        lea rsi, [rbp - 56]
        lea rdx, [rbp - 52]
        call classic_fields
fasm_ui_LBB4_22:
        mov ebx, eax
        call reset_edits
        test ebx, ebx
        je fasm_ui_LBB4_26
        call compile
        test eax, eax
        je fasm_ui_LBB4_26
        mov edi, dword[rbp - 52]
        mov eax, dword[rbp - 56]
        or eax, edi
        je fasm_ui_LBB4_26
        call execute
        jmp fasm_ui_LBB4_26
reset_options:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 100
        pop rax
        mov dword[settings], eax
        xor ecx, ecx
        test edi, edi
        sete cl
        push 8
        pop rdx
        cmovne edx, eax
        mov dword[settings+4], edx
        mov eax, 2000
        mov edx, 10000
        cmove edx, eax
        mov dword[settings+8], edx
        lea eax, [rcx + 2*rcx]
        mov dword[settings+12], eax
        mov dword[settings+16], 1073741824
        mov dword[settings+40], edi
        lea rbx, [initial]
        mov qword[settings+24], rbx
        lea rax, [includes]
        mov qword[settings+32], rax
        call predefinition_rules
        mov rdi, rbx
        mov rsi, rax
        mov edx, 32768
        call copy
        mov rdi, rbx
        call length
        mov dword[ninitial], eax
        and dword[ndirs], 0
        mov byte[token_definitions], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
consume_option:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
fasm_ui_LBB6_1:
        mov cl, byte[rsi]
        test cl, cl
        je fasm_ui_LBB6_4
        lea rdx, [rax + 1]
        inc rsi
        cmp byte[rax], cl
        mov rax, rdx
        je fasm_ui_LBB6_1
        xor eax, eax
        jmp fasm_ui_LBB6_5
fasm_ui_LBB6_4:
        mov qword[rdi], rax
        push 1
        pop rax
fasm_ui_LBB6_5:
        pop rbp
        ret
path_fields:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rax, [rdi + 1]
        mov rbx, rdi
fasm_ui_LBB7_1:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je fasm_ui_LBB7_7
        test ecx, ecx
        jne fasm_ui_LBB7_8
        jmp fasm_ui_LBB7_3
fasm_ui_LBB7_7:
        mov rbx, rax
fasm_ui_LBB7_8:
        inc rax
        jmp fasm_ui_LBB7_1
fasm_ui_LBB7_3:
        cmp byte[rbx], 0
        je fasm_ui_LBB7_6
        mov r15, rbx
        sub r15, r14
        cmp r15, 4095
        jg fasm_ui_LBB7_6
        mov rdi, rbx
        call length
        cmp eax, 4096
        jb fasm_ui_LBB7_9
fasm_ui_LBB7_6:
        lea rdi, [fasm_ui_L_str_15]
        call status
        xor eax, eax
fasm_ui_LBB7_21:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB7_9:
        cmp rbx, r14
        jbe fasm_ui_LBB7_11
        mov r15d, r15d
        lea rdi, [fields+8192]
        mov rsi, r14
        mov rdx, r15
        call memcpy
        lea rax, [fields]
        mov byte[r15 + rax + 8192], 0
fasm_ui_LBB7_11:
        lea r14, [fields]
        mov rdi, r14
        mov rsi, rbx
        mov edx, 4096
        call copy
        lea r15, [fields+4096]
        mov rdi, r15
        mov rsi, rbx
        mov edx, 4096
        call copy
        mov rdi, r15
        call length
        mov edx, eax
        add eax, -4095
        mov rcx, rdx
fasm_ui_LBB7_12:
        sub rcx, 1
        jb fasm_ui_LBB7_16
        dec eax
        cmp byte[rdx + r14 + 4095], 46
        mov rdx, rcx
        jne fasm_ui_LBB7_12
        lea edx, [rax + 4099]
        cmp edx, 4095
        ja fasm_ui_LBB7_16
        inc rcx
        mov ecx, ecx
        lea rdi, [rcx + r14]
        add rdi, 4096
        neg eax
        lea rsi, [fasm_ui_L_str_16]
        mov edx, eax
        jmp fasm_ui_LBB7_18
fasm_ui_LBB7_16:
        mov rdi, rbx
        call length
        lea ecx, [rax + 4]
        cmp ecx, 4095
        ja fasm_ui_LBB7_19
        mov ecx, eax
        lea rdi, [rcx + r14]
        add rdi, 4096
        mov edx, 4096
        sub edx, eax
        lea rsi, [fasm_ui_L_str_17]
fasm_ui_LBB7_18:
        call copy
        jmp fasm_ui_LBB7_20
fasm_ui_LBB7_19:
        mov byte[fields+4096], 0
fasm_ui_LBB7_20:
        push 1
        pop rax
        jmp fasm_ui_LBB7_21
classic_fields:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], rsi
        mov r14, rdi
        xor r12d, r12d
fasm_ui_LBB8_1:
        cmp r12, 3
        je fasm_ui_LBB8_16
        lea r13, [r14 + 1]
        xor eax, eax
fasm_ui_LBB8_3:
        movzx ecx, byte[r13 - 1]
        test ecx, ecx
        je fasm_ui_LBB8_6
        cmp ecx, 44
        je fasm_ui_LBB8_6
        inc r13
        inc rax
        jmp fasm_ui_LBB8_3
fasm_ui_LBB8_6:
        cmp eax, 4096
        jae fasm_ui_LBB8_7
        cmp r12, 2
        jne fasm_ui_LBB8_10
        test eax, eax
        jne fasm_ui_LBB8_10
        lea rdi, [fields+8192]
        lea rsi, [fasm_ui_L_str]
        mov edx, 4096
        call copy
        cmp byte[r13 - 1], 0
        jne fasm_ui_LBB8_15
        jmp fasm_ui_LBB8_14
fasm_ui_LBB8_10:
        mov r15, r12
        shl r15, 12
        lea rcx, [fields]
        add r15, rcx
        mov ebx, eax
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call memcpy
        mov byte[rbx + r15], 0
        cmp byte[r13 - 1], 0
        je fasm_ui_LBB8_11
fasm_ui_LBB8_15:
        inc r12
        mov r14, r13
        jmp fasm_ui_LBB8_1
fasm_ui_LBB8_16:
        cmp byte[r14], 0
        je fasm_ui_LBB8_14
        lea rsi, [fasm_ui_L_str_20]
        mov rdi, r14
        call same_path
        test eax, eax
        je fasm_ui_LBB8_20
        mov rax, qword[rbp - 56]
        jmp fasm_ui_LBB8_19
fasm_ui_LBB8_7:
        lea rdi, [fasm_ui_L_str_18]
fasm_ui_LBB8_23:
        call status
        xor eax, eax
        jmp fasm_ui_LBB8_24
fasm_ui_LBB8_11:
        test r12d, r12d
        push 1
        pop rax
        jne fasm_ui_LBB8_24
        lea rdi, [fasm_ui_L_str_19]
        jmp fasm_ui_LBB8_23
fasm_ui_LBB8_20:
        lea rsi, [fasm_ui_L_str_21]
        mov rdi, r14
        call same_path
        test eax, eax
        je fasm_ui_LBB8_22
        mov rax, qword[rbp - 48]
fasm_ui_LBB8_19:
        mov dword[rax], 1
fasm_ui_LBB8_14:
        push 1
        pop rax
fasm_ui_LBB8_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB8_22:
        lea rdi, [fasm_ui_L_str_22]
        jmp fasm_ui_LBB8_23
        align 16
fasm_ui_LCPI9_0:
        dd 16777215
        dd 10798308
        dd 16777215
        dd 16777215
reset_edits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[editing]
        imul rax, rax, 88
        mov qword[rbp - 48], rax
        push 7
        pop r15
        lea r12, [fields]
        xor r13d, r13d
        lea r14, [edits]
        mov rbx, r12
fasm_ui_LBB9_1:
        cmp r13, 264
        je fasm_ui_LBB9_2
        mov dword[r13 + r14 + 8], r15d
        mov rax, 322122547481
        mov qword[r13 + r14], rax
        movaps xmm0, dqword[fasm_ui_LCPI9_0]
        movups dqword[r13 + r14 + 12], xmm0
        mov dword[r13 + r14 + 32], 4095
        mov qword[r13 + r14 + 40], r12
        mov rdi, rbx
        call length
        mov dword[r13 + r14 + 60], eax
        mov dword[r13 + r14 + 64], eax
        and dword[r13 + r14 + 68], 0
        xor eax, eax
        cmp qword[rbp - 48], r13
        sete al
        lea eax, [2*rax + 65536]
        mov dword[r13 + r14 + 56], eax
        add r15d, 25
        add r13, 88
        mov eax, 4096
        add rbx, rax
        add r12, rax
        jmp fasm_ui_LBB9_1
fasm_ui_LBB9_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
compile:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov byte[ran], 0
        and dword[scroll], 0
        lea rdi, [source]
        lea rsi, [fields]
        call join
        test eax, eax
        je fasm_ui_LBB10_2
        lea rdi, [output]
        lea rsi, [fields+4096]
        call join
        test eax, eax
        je fasm_ui_LBB10_2
        lea rdi, [source]
        lea rsi, [output]
        call same_path
        test eax, eax
        je fasm_ui_LBB10_6
        lea rdi, [fasm_ui_L_str_24]
        jmp fasm_ui_LBB10_3
fasm_ui_LBB10_2:
        lea rdi, [fasm_ui_L_str_23]
fasm_ui_LBB10_3:
        call status
fasm_ui_LBB10_8:
        xor eax, eax
fasm_ui_LBB10_16:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
fasm_ui_LBB10_6:
        cmp dword[emit_symbols], 0
        je fasm_ui_LBB10_9
        call symbol_path
        test eax, eax
        je fasm_ui_LBB10_8
fasm_ui_LBB10_9:
        lea rdi, [fasm_ui_L_str_25]
        call status
        call draw
        call assemble
        mov byte[ran], 1
        cmp rax, -2
        jne fasm_ui_LBB10_11
        lea rdi, [fasm_ui_L_str_26]
        jmp fasm_ui_LBB10_3
fasm_ui_LBB10_11:
        mov rbx, rax
        test rax, rax
        js fasm_ui_LBB10_12
        lea rdi, [fasm_ui_L_str_28]
        call status
        lea rsi, [output]
        push 8
        pop rdi
        lea rdx, [rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne fasm_ui_LBB10_15
        lea r14, [summary]
        mov rdi, r14
        call length
        mov eax, eax
        lea rdi, [rax + r14]
        inc rdi
        mov byte[rdi - 1], 32
        mov rsi, rbx
        call decimal
        mov rbx, rax
        lea rsi, [fasm_ui_L_str_29]
        push 9
        pop rdx
        mov rdi, rax
        call memcpy
        add rbx, 9
        mov rsi, qword[rbp - 80]
        mov rdi, rbx
        call decimal
        lea rsi, [fasm_ui_L_str_30]
        push 8
        pop rdx
        mov rdi, rax
        call memcpy
fasm_ui_LBB10_15:
        push 1
        pop rax
        jmp fasm_ui_LBB10_16
fasm_ui_LBB10_12:
        lea rdi, [fasm_ui_L_str_27]
        jmp fasm_ui_LBB10_3
execute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edi
        mov rdx, qword[child]
        test rdx, rdx
        jle fasm_ui_LBB11_4
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        jne fasm_ui_LBB11_4
        lea rdi, [fasm_ui_L_str_31]
        jmp fasm_ui_LBB11_3
fasm_ui_LBB11_4:
        and qword[child], 0
        lea rdi, [output]
        lea rsi, [fields+4096]
        call join
        test eax, eax
        je fasm_ui_LBB11_5
        lea rbx, [output]
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js fasm_ui_LBB11_7
        and r15d, 2147483647
        xor r13d, r13d
        push 5
        pop rdi
        lea rdx, [rbp - 48]
        push 8
        pop rcx
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov r12, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r12, 8
        sete cl
        lea rax, [fasm_ui_L_str_34]
fasm_ui_LBB11_9:
        test cl, 1
        je fasm_ui_LBB11_11
        cmp r13, 8
        jae fasm_ui_LBB11_11
        mov cl, byte[rbp + r13 - 48]
        cmp cl, byte[r13 + rax]
        sete cl
        inc r13
        jmp fasm_ui_LBB11_9
fasm_ui_LBB11_5:
        lea rdi, [fasm_ui_L_str_32]
        jmp fasm_ui_LBB11_3
fasm_ui_LBB11_11:
        test cl, 1
        je fasm_ui_LBB11_12
        test r14d, r14d
        je fasm_ui_LBB11_26
        mov rdi, rbx
        call length
        mov r14d, eax
        xor eax, eax
        push 1
        pop rcx
        xor edx, edx
fasm_ui_LBB11_15:
        cmp r14, rax
        je fasm_ui_LBB11_21
        movzx esi, byte[rax + rbx]
        cmp esi, 32
        je fasm_ui_LBB11_19
        cmp esi, 34
        jne fasm_ui_LBB11_20
        jmp fasm_ui_LBB11_18
fasm_ui_LBB11_19:
        mov edx, ecx
fasm_ui_LBB11_20:
        inc rax
        jmp fasm_ui_LBB11_15
fasm_ui_LBB11_7:
        lea rdi, [fasm_ui_L_str_33]
fasm_ui_LBB11_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp status
fasm_ui_LBB11_12:
        lea rdi, [fasm_ui_L_str_35]
        jmp fasm_ui_LBB11_28
fasm_ui_LBB11_21:
        test edx, edx
        je fasm_ui_LBB11_25
        lea eax, [r14 - 4094]
        cmp eax, -4098
        ja fasm_ui_LBB11_24
        lea rdi, [fasm_ui_L_str_37]
        jmp fasm_ui_LBB11_28
fasm_ui_LBB11_26:
        lea rdx, [output]
        push 10
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[child], rax
        test rax, rax
        lea rax, [fasm_ui_L_str_41]
        lea rdi, [fasm_ui_L_str_42]
        jmp fasm_ui_LBB11_27
fasm_ui_LBB11_18:
        lea rdi, [fasm_ui_L_str_36]
        jmp fasm_ui_LBB11_28
fasm_ui_LBB11_24:
        mov r15b, 34
        mov byte[execute.quoted], r15b
        lea rbx, [execute.quoted]
        lea rdi, [execute.quoted+1]
        lea rsi, [output]
        mov rdx, r14
        call memcpy
        lea eax, [r14 + 1]
        mov byte[rax + rbx], r15b
        lea eax, [r14 + 2]
        mov byte[rax + rbx], 0
fasm_ui_LBB11_25:
        lea rdx, [fasm_ui_L_str_38]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        mov qword[child], rax
        test rax, rax
        lea rax, [fasm_ui_L_str_39]
        lea rdi, [fasm_ui_L_str_40]
fasm_ui_LBB11_27:
        cmovg rdi, rax
fasm_ui_LBB11_28:
        call status
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, 450
        mov ecx, 326
        mov r8d, 15132390
        call box
        lea r12, [reltable.draw]
        push -75
        pop r13
        lea rbx, [edits]
        push 72
        pop r14
fasm_ui_LBB12_1:
        test r13, r13
        je fasm_ui_LBB12_2
        cmp r13, -25
        jne fasm_ui_LBB12_8
        push 5
        pop rdi
        mov qword[rbp - 48], rbx
        mov rbx, r15
        mov r15, r12
        mov r12d, r14d
        push 53
        pop r14
        mov esi, r14d
        push 62
        pop rdx
        lea rcx, [fasm_ui_L_str_45]
        call button
        mov esi, r14d
        mov r14d, r12d
        mov r12, r15
        mov r15, rbx
        mov rbx, qword[rbp - 48]
        jmp fasm_ui_LBB12_9
fasm_ui_LBB12_8:
        movsxd rdx, dword[r12]
        lea rax, [reltable.draw]
        add rdx, rax
        lea esi, [r13 + 81]
        push 6
        pop rdi
        push 8
        pop rcx
        mov r8d, 3355443
        call text
        lea esi, [r13 + 78]
fasm_ui_LBB12_9:
        mov eax, dword[editing]
        mov r8d, 3372970
        cmp r15, rax
        je fasm_ui_LBB12_11
        mov r8d, 10798308
fasm_ui_LBB12_11:
        mov edi, r14d
        mov edx, 290
        push 21
        pop rcx
        call box
        lea esi, [r13 + 79]
        push 73
        pop rdi
        mov edx, 288
        push 19
        pop rcx
        mov r8d, 16777215
        call box
        mov rdi, rbx
        lea rsi, [canvas]
        call edit_box_draw
        mov eax, dword[editing]
        cmp r15, rax
        jne fasm_ui_LBB12_14
        test byte[rbx + 56], -128
        je fasm_ui_LBB12_14
        movzx edi, word[rbx + 72]
        lea esi, [r13 + 94]
        push 6
        pop rdx
        push 2
        pop rcx
        mov r8d, 3372970
        call box
fasm_ui_LBB12_14:
        inc r15
        add r12, 4
        add r13, 25
        add rbx, 88
        jmp fasm_ui_LBB12_1
fasm_ui_LBB12_2:
        lea rcx, [fasm_ui_L_str_46]
        push 3
        pop rsi
        push 80
        pop rbx
        mov edi, 369
        mov edx, ebx
        call button
        lea rcx, [fasm_ui_L_str_47]
        push 28
        pop rsi
        mov edi, 369
        mov edx, ebx
        call button
        lea rcx, [fasm_ui_L_str_48]
        push 53
        pop rsi
        mov edi, 369
        mov edx, ebx
        call button
        push 5
        pop rdi
        push 78
        pop rsi
        push 15
        pop rcx
        mov edx, ecx
        mov r8d, 11184810
        call box
        push 6
        pop rdi
        push 79
        pop rsi
        push 13
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call box
        cmp dword[emit_symbols], 0
        je fasm_ui_LBB12_4
        push 9
        pop rdi
        push 82
        pop rsi
        push 7
        pop rcx
        mov edx, ecx
        xor r8d, r8d
        call box
fasm_ui_LBB12_4:
        lea rdx, [fasm_ui_L_str_49]
        push 25
        pop rdi
        push 81
        pop rsi
        push 29
        pop rcx
        mov r8d, 2105376
        call text
        push 4
        pop rdi
        push 99
        pop rsi
        mov edx, 442
        mov ecx, 222
        mov r8d, 8947848
        call box
        push 5
        pop rdi
        push 100
        pop rsi
        mov edx, 440
        mov ecx, 220
        mov r8d, 16777215
        call box
        call engine_version
        push 8
        pop rbx
        push 104
        pop rsi
        push 62
        pop rcx
        xor r14d, r14d
        mov edi, ebx
        mov rdx, rax
        xor r8d, r8d
        call text
        lea rdx, [summary]
        push 119
        pop rsi
        push 96
        pop rcx
        mov edi, ebx
        xor r8d, r8d
        call text
        cmp byte[ran], 1
        jne fasm_ui_LBB12_5
        call log_text
        mov rdx, rax
        jmp fasm_ui_LBB12_16
fasm_ui_LBB12_5:
        lea rdx, [fasm_ui_L_str_6]
fasm_ui_LBB12_16:
        mov eax, dword[scroll]
fasm_ui_LBB12_17:
        mov cl, byte[rdx]
        test cl, cl
        je fasm_ui_LBB12_28
        lea esi, [rax + 15]
        cmp r14d, esi
        jge fasm_ui_LBB12_28
        lea r15, [rdx + 71]
        xor esi, esi
fasm_ui_LBB12_20:
        test cl, cl
        je fasm_ui_LBB12_24
        movzx ecx, cl
        cmp ecx, 10
        je fasm_ui_LBB12_24
        cmp rsi, 70
        jg fasm_ui_LBB12_25
        mov cl, byte[rdx + rsi + 1]
        inc rsi
        jmp fasm_ui_LBB12_20
fasm_ui_LBB12_24:
        add rsi, rdx
        mov r15, rsi
fasm_ui_LBB12_25:
        mov ecx, r14d
        sub ecx, eax
        jl fasm_ui_LBB12_27
        imul esi, ecx, 12
        add esi, 136
        mov ecx, r15d
        sub ecx, edx
        mov edi, ebx
        xor r8d, r8d
        call text
        mov eax, dword[scroll]
fasm_ui_LBB12_27:
        inc r14d
        xor edx, edx
        cmp byte[r15], 10
        sete dl
        add rdx, r15
        jmp fasm_ui_LBB12_17
fasm_ui_LBB12_28:
        mov edi, 450
        mov esi, 326
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
status:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [summary]
        push 96
        pop rdx
        pop rbp
        jmp copy
focus_field:
        push rbp
        mov rbp, rsp
        mov eax, dword[editing]
        imul rax, rax, 88
        lea rcx, [edits]
        and dword[rax + rcx + 56], -263
        mov dword[editing], edi
        mov eax, edi
        imul rax, rax, 88
        or byte[rax + rcx + 56], 2
        pop rbp
        ret
fasm_start:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        test rdi, rdi
        lea r14, [fasm_ui_L_str_6]
        cmove rdi, r14
fasm_ui_LBB15_1:
        movzx eax, byte[rdi]
        cmp eax, 32
        je fasm_ui_LBB15_3
        cmp eax, 9
        jne fasm_ui_LBB15_4
fasm_ui_LBB15_3:
        inc rdi
        jmp fasm_ui_LBB15_1
fasm_ui_LBB15_4:
        lea rax, [rbp - 72]
        mov qword[rax], rdi
        lea rsi, [fasm_ui_L_str_7]
        mov rdi, rax
        call consume_option
        test eax, eax
        je fasm_ui_LBB15_6
        xor r15d, r15d
        jmp fasm_ui_LBB15_7
fasm_ui_LBB15_6:
        mov rbx, qword[rbp - 72]
        lea rsi, [fasm_ui_L_str_8]
        mov rdi, rbx
        call same_path
        test eax, eax
        sete r15b
        cmove r14, rbx
        mov qword[rbp - 72], r14
fasm_ui_LBB15_7:
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne fasm_ui_LBB15_13
        push 1
        pop r12
        mov edi, r12d
        call reset_options
        and dword[rbp - 64], 0
        and dword[rbp - 60], 0
        mov rbx, qword[rbp - 72]
        test r15b, r15b
        je fasm_ui_LBB15_23
        lea r14, [rbp - 144]
        mov qword[r14], rbx
        lea rsi, [fasm_ui_L_str_1]
        mov rdi, r14
        call consume_option
        mov r14, qword[r14]
        test eax, eax
        je fasm_ui_LBB15_19
        dec r14
fasm_ui_LBB15_11:
        mov r15b, byte[r14 + 1]
        inc r14
        cmp r15b, 32
        je fasm_ui_LBB15_11
        mov qword[rbp - 144], r14
        jmp fasm_ui_LBB15_20
fasm_ui_LBB15_13:
        test r15b, r15b
        je fasm_ui_LBB15_16
        push -1
fasm_ui_LBB15_15:
        pop r14
        jmp fasm_ui_LBB15_116
fasm_ui_LBB15_16:
        push 1
        pop r14
        lea rdx, [source]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        xor r8d, r8d
        call native_call
        mov r15, rax
        add rax, -4096
        cmp rax, -4095
        jb fasm_ui_LBB15_116
        lea rdi, [fasm_ui_L_str_9]
        call length
        mov ebx, eax
        lea rdi, [fasm_ui_L_str_10]
        call length
        mov r13d, ebx
        lea rbx, [r15 + r13]
        mov eax, eax
        mov qword[rbp - 56], rax
        lea r12, [rbx + rax]
        mov rdi, qword[rbp - 72]
        mov qword[rbp - 48], rdi
        call length
        mov eax, eax
        add rax, r12
        cmp rax, 4095
        ja fasm_ui_LBB15_116
        lea r14, [fasm_start.launch]
        lea rsi, [fasm_ui_L_str_9]
        mov rdi, r14
        mov rdx, r13
        call memcpy
        add r13, r14
        lea rsi, [source]
        mov rdi, r13
        mov rdx, r15
        call memcpy
        mov edi, ebx
        add rdi, r14
        lea rsi, [fasm_ui_L_str_10]
        mov r15, qword[rbp - 56]
        mov rdx, r15
        call memcpy
        add ebx, r15d
        lea rdi, [rbx + r14]
        mov edx, 4096
        sub edx, ebx
        mov rsi, qword[rbp - 48]
        call copy
        lea rdx, [fasm_ui_L_str_11]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        xor r14d, r14d
        test rax, rax
        setle r14b
        jmp fasm_ui_LBB15_116
fasm_ui_LBB15_19:
        mov r15b, byte[r14]
fasm_ui_LBB15_20:
        cmp r15b, 45
        je fasm_ui_LBB15_23
        cmp r14, rbx
        je fasm_ui_LBB15_100
        mov rdi, r14
        call definition_name
        test eax, eax
        je fasm_ui_LBB15_100
fasm_ui_LBB15_23:
        lea r14, [rbp - 144]
        mov qword[r14], rbx
        xor ecx, ecx
        lea r12, [source]
        lea r15, [cli_options.word]
        xor ebx, ebx
fasm_ui_LBB15_24:
        mov dword[rbp - 48], ecx
fasm_ui_LBB15_25:
        mov rdi, r14
        call argument
        test eax, eax
        jle fasm_ui_LBB15_80
        cmp byte[cli_options.word], 45
        setne al
        or al, bl
        test al, 1
        je fasm_ui_LBB15_30
        cmp byte[source], 0
        mov rdi, r12
        je fasm_ui_LBB15_29
        cmp byte[output], 0
        lea rdi, [output]
        jne fasm_ui_LBB15_83
fasm_ui_LBB15_29:
        mov rsi, r15
        mov edx, 4096
        call copy
        jmp fasm_ui_LBB15_25
fasm_ui_LBB15_30:
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_53]
        call same_path
        mov ecx, dword[rbp - 48]
        test eax, eax
        setne bl
        jne fasm_ui_LBB15_24
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_54]
        call same_path
        test eax, eax
        jne fasm_ui_LBB15_118
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_55]
        call same_path
        test eax, eax
        jne fasm_ui_LBB15_118
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_56]
        call same_path
        test eax, eax
        jne fasm_ui_LBB15_119
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_57]
        call same_path
        push 1
        pop rcx
        test eax, eax
        jne fasm_ui_LBB15_24
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_58]
        call same_path
        test eax, eax
        je fasm_ui_LBB15_40
        mov rax, qword[rbp - 144]
        mov qword[rbp - 80], rax
        lea rdi, [rbp - 80]
        call argument
        cmp eax, 1
        jne fasm_ui_LBB15_55
        mov rdi, r15
        call definition_name
        test eax, eax
        je fasm_ui_LBB15_55
        mov rdi, r15
        call predefine
        test eax, eax
        je fasm_ui_LBB15_83
        mov rax, qword[rbp - 80]
        mov qword[rbp - 144], rax
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_40:
        mov rdi, r15
        lea rsi, [fasm_ui_L_str_59]
        call same_path
        test eax, eax
        je fasm_ui_LBB15_46
        mov rdi, r14
        call argument
        xor r13d, r13d
        cmp eax, 1
        jne fasm_ui_LBB15_84
        lea rdi, [includes]
        lea rsi, [ndirs]
        mov edx, 4106
        mov rcx, r15
        push 59
fasm_ui_LBB15_43:
        pop r8
        call add_option
fasm_ui_LBB15_45:
        mov ecx, dword[rbp - 48]
        test eax, eax
        jne fasm_ui_LBB15_24
        jmp fasm_ui_LBB15_84
fasm_ui_LBB15_46:
        movzx edx, byte[cli_options.word+1]
        xor r13d, r13d
        test edx, edx
        je fasm_ui_LBB15_84
        cmp byte[cli_options.word+2], 0
        lea rcx, [cli_options.word+2]
        jne fasm_ui_LBB15_49
        mov rdi, r14
        mov dword[rbp - 56], edx
        call argument
        mov edx, dword[rbp - 56]
        mov rcx, r15
        cmp eax, 1
        jne fasm_ui_LBB15_84
fasm_ui_LBB15_49:
        or edx, 32
        cmp edx, 115
        je fasm_ui_LBB15_54
        cmp edx, 105
        je fasm_ui_LBB15_53
        cmp edx, 100
        jne fasm_ui_LBB15_56
        mov rdi, rcx
        call predefine
        jmp fasm_ui_LBB15_45
fasm_ui_LBB15_53:
        lea rdi, [initial]
        lea rsi, [ninitial]
        mov edx, 32768
        push 10
        jmp fasm_ui_LBB15_43
fasm_ui_LBB15_54:
        lea rdi, [debug_path]
        mov rsi, rcx
        mov edx, 4096
        call copy
fasm_ui_LBB15_55:
        mov dword[emit_symbols], 1
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_56:
        movzx esi, dl
        push 2
        pop r8
        cmp dl, 118
        je fasm_ui_LBB15_62
        cmp dl, 112
        je fasm_ui_LBB15_60
        cmp esi, 114
        jne fasm_ui_LBB15_61
        mov r8d, 10000
        jmp fasm_ui_LBB15_62
fasm_ui_LBB15_60:
        mov r8d, 65536
        jmp fasm_ui_LBB15_62
fasm_ui_LBB15_61:
        cmp dl, 109
        mov r8d, 2147483647
        mov eax, 1048576
        cmove r8d, eax
fasm_ui_LBB15_62:
        mov dword[rbp - 56], esi
        mov al, byte[rcx]
        test al, al
        je fasm_ui_LBB15_84
        mov esi, edx
        cmp r8d, 9
        push 9
        pop r9
        cmovb r9d, r8d
        inc rcx
        xor edi, edi
fasm_ui_LBB15_64:
        test al, al
        je fasm_ui_LBB15_68
        movsx r10d, al
        add r10d, -48
        cmp r10d, r9d
        ja fasm_ui_LBB15_83
        mov eax, r8d
        sub eax, r10d
        xor r13d, r13d
        xor edx, edx
        push 10
        pop r11
        div r11d
        cmp edi, eax
        ja fasm_ui_LBB15_84
        imul edi, edi, 10
        add edi, r10d
        mov al, byte[rcx]
        inc rcx
        jmp fasm_ui_LBB15_64
fasm_ui_LBB15_68:
        xor r13d, r13d
        cmp sil, 118
        je fasm_ui_LBB15_70
        test edi, edi
        je fasm_ui_LBB15_84
fasm_ui_LBB15_70:
        cmp sil, 101
        mov eax, dword[rbp - 56]
        je fasm_ui_LBB15_75
        cmp eax, 114
        je fasm_ui_LBB15_74
        cmp eax, 112
        jne fasm_ui_LBB15_76
        mov dword[settings], edi
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_74:
        mov dword[settings+8], edi
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_75:
        mov dword[settings+4], edi
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_76:
        cmp sil, 118
        jne fasm_ui_LBB15_78
        test edi, edi
        lea eax, [rdi + rdi - 1]
        cmove eax, edi
        mov dword[settings+12], eax
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_78:
        cmp sil, 109
        jne fasm_ui_LBB15_84
        shl edi, 10
        mov dword[settings+16], edi
        mov ecx, dword[rbp - 48]
        jmp fasm_ui_LBB15_24
fasm_ui_LBB15_80:
        mov r13d, eax
        cmp byte[token_definitions], 1
        jne fasm_ui_LBB15_82
        lea r14, [fasm_ui_L_str_60]
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call initial_text
        test eax, eax
        je fasm_ui_LBB15_83
fasm_ui_LBB15_82:
        test r13d, r13d
        sete al
        cmp byte[source], 0
        setne cl
        and cl, al
        movzx r13d, cl
        jmp fasm_ui_LBB15_84
fasm_ui_LBB15_83:
        xor r13d, r13d
fasm_ui_LBB15_84:
        xor ebx, ebx
        cmp dword[rbp - 48], 0
        jne fasm_ui_LBB15_87
        mov r15b, 1
fasm_ui_LBB15_86:
        call engine_version
        mov rdi, rax
        call print_cli
        lea rdi, [fasm_ui_L_str_12]
        call print_cli
        xor r14d, r14d
        test bl, bl
        mov ebx, r15d
        jne fasm_ui_LBB15_116
fasm_ui_LBB15_87:
        cmp r13d, 1
        jne fasm_ui_LBB15_98
        cmp dword[emit_symbols], 0
        je fasm_ui_LBB15_91
        cmp byte[debug_path], 0
        jne fasm_ui_LBB15_91
        call symbol_path
        test eax, eax
        je fasm_ui_LBB15_106
fasm_ui_LBB15_91:
        call clock_ticks
        mov r14, rax
        call assemble
        mov r15, rax
        test rax, rax
        js fasm_ui_LBB15_105
        test bl, bl
        je fasm_ui_LBB15_114
        call clock_ticks
        cmp byte[have_output], 1
        jne fasm_ui_LBB15_114
        mov rbx, rax
        lea rsi, [actual_output]
        push 8
        pop rdi
        lea rdx, [rbp - 144]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne fasm_ui_LBB15_114
        sub rbx, r14
        mov r14d, r15d
        lea rdi, [summary]
        mov rsi, r14
        call decimal
        mov rdi, rax
        cmp r14, 1
        lea rcx, [fasm_ui_L_str_70]
        lea rax, [fasm_ui_L_str_29]
        cmove rax, rcx
fasm_ui_LBB15_96:
        mov cl, byte[rax]
        test cl, cl
        je fasm_ui_LBB15_113
        inc rax
        mov byte[rdi], cl
        inc rdi
        jmp fasm_ui_LBB15_96
fasm_ui_LBB15_98:
        xor r14d, r14d
        cmp r13d, 2
        setne r14b
        lea rdi, [fasm_ui_L_str_52]
fasm_ui_LBB15_99:
        call print_cli
        jmp fasm_ui_LBB15_116
fasm_ui_LBB15_100:
        lea rax, [r14 + 1]
fasm_ui_LBB15_101:
        test r15b, r15b
        je fasm_ui_LBB15_23
        movzx ecx, r15b
        cmp ecx, 34
        je fasm_ui_LBB15_23
        cmp ecx, 44
        je fasm_ui_LBB15_107
        mov r15b, byte[rax]
        inc rax
        jmp fasm_ui_LBB15_101
fasm_ui_LBB15_105:
        cmp r15, -2
        lea rax, [fasm_ui_L_str_14]
        lea rcx, [fasm_ui_L_str_12]
        cmove rcx, rax
        cmp r15, -4
        lea rdi, [fasm_ui_L_str_13]
        cmovne rdi, rcx
        call print_cli
        xor r14d, r14d
        cmp r15, -1
        sete r14b
        xor r14d, 3
        jmp fasm_ui_LBB15_116
fasm_ui_LBB15_106:
        lea rdi, [summary]
        call print_cli
        push 1
        jmp fasm_ui_LBB15_15
fasm_ui_LBB15_107:
        xor eax, eax
        cmp r14, rbx
        setne al
        mov dword[emit_symbols], eax
        lea rdx, [fields+8192]
        push 10
        pop rdi
        push 75
        pop rsi
        mov ecx, 4096
        xor r8d, r8d
        call native_call
        test rax, rax
        jle fasm_ui_LBB15_112
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 60]
        mov rdi, r14
        call classic_fields
        test eax, eax
        je fasm_ui_LBB15_112
        lea rdi, [source]
        lea rsi, [fields]
        call join
        test eax, eax
        je fasm_ui_LBB15_112
        lea rdi, [output]
        lea rsi, [fields+4096]
        call join
        test eax, eax
        je fasm_ui_LBB15_112
        push 1
        pop r13
        mov r15b, 1
        xor ebx, ebx
        jmp fasm_ui_LBB15_86
fasm_ui_LBB15_112:
        lea rdi, [fasm_ui_L_str_52]
        call print_cli
        mov r14d, r12d
        jmp fasm_ui_LBB15_116
fasm_ui_LBB15_113:
        push 100
        pop rcx
        mov rax, rbx
        cqo
        idiv rcx
        mov rsi, rax
        call decimal
        mov r14, rax
        mov byte[rax], 46
        push 10
        pop rcx
        mov rax, rbx
        cqo
        idiv rcx
        mov rsi, rdx
        cqo
        idiv rcx
        add dl, 48
        mov byte[r14 + 1], dl
        add sil, 48
        lea rdi, [r14 + 3]
        mov byte[r14 + 2], sil
        lea rsi, [fasm_ui_L_str_71]
        mov rdx, rcx
        call memcpy
        add r14, 13
        mov rsi, qword[rbp - 144]
        mov rdi, r14
        call decimal
        cmp qword[rbp - 144], 1
        lea rcx, [fasm_ui_L_str_72]
        lea rsi, [fasm_ui_L_str_73]
        cmove rsi, rcx
        push 16
        pop rdx
        mov rdi, rax
        call copy
        lea rdi, [summary]
        call print_cli
fasm_ui_LBB15_114:
        mov edi, dword[rbp - 60]
        xor r14d, r14d
        mov eax, dword[rbp - 64]
        or eax, edi
        je fasm_ui_LBB15_116
        call execute
        cmp qword[child], 0
        jle fasm_ui_LBB15_117
fasm_ui_LBB15_116:
        mov eax, r14d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB15_117:
        push 3
        pop r14
        lea rdi, [summary]
        jmp fasm_ui_LBB15_99
fasm_ui_LBB15_118:
        push 2
        pop r13
        jmp fasm_ui_LBB15_84
fasm_ui_LBB15_119:
        cmp dword[rbp - 48], 0
        sete r15b
        push 3
        pop r13
        mov bl, 1
        jmp fasm_ui_LBB15_86
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
fasm_ui_LBB16_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne fasm_ui_LBB16_1
        pop rbp
        ret
print_cli:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
fasm_ui_LBB17_1:
        test r14d, r14d
        je fasm_ui_LBB17_3
        mov ecx, r14d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        add rbx, rax
        sub r14d, eax
        test rax, rax
        jg fasm_ui_LBB17_1
fasm_ui_LBB17_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
symbol_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp byte[output], 0
        lea rax, [output]
        lea rbx, [source]
        cmovne rbx, rax
        mov rdi, rbx
        call length
        mov eax, eax
        lea rdx, [rbx - 1]
        xor ecx, ecx
fasm_ui_LBB18_1:
        cmp rax, rcx
        je fasm_ui_LBB18_4
        mov sil, byte[rdx + rax]
        mov edi, esi
        and dil, -2
        inc rcx
        dec rdx
        cmp dil, 46
        jne fasm_ui_LBB18_1
        mov edx, eax
        sub edx, ecx
        cmp sil, 46
        cmovne edx, eax
        jmp fasm_ui_LBB18_5
fasm_ui_LBB18_4:
        mov edx, eax
fasm_ui_LBB18_5:
        lea eax, [rdx - 4092]
        cmp eax, -4097
        jae fasm_ui_LBB18_8
        lea rbx, [fasm_ui_L_str_66]
        jmp fasm_ui_LBB18_7
fasm_ui_LBB18_8:
        mov r14d, edx
        lea r15, [debug_path]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        add r14, r15
        lea rsi, [fasm_ui_L_str_67]
        push 5
        pop rdx
        mov rdi, r14
        call memcpy
        lea rsi, [source]
        mov rdi, r15
        call same_path
        lea rbx, [fasm_ui_L_str_68]
        test eax, eax
        jne fasm_ui_LBB18_7
        lea rdi, [debug_path]
        lea rsi, [output]
        call same_path
        test eax, eax
        je fasm_ui_LBB18_10
fasm_ui_LBB18_7:
        mov rdi, rbx
        call status
        xor eax, eax
fasm_ui_LBB18_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB18_10:
        push 1
        pop rax
        jmp fasm_ui_LBB18_11
assemble:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov byte[have_output], 0
        lea rdi, [protected_source]
        lea rsi, [source]
        call canonical
        test eax, eax
        je fasm_ui_LBB19_12
        cmp dword[emit_symbols], 0
        je fasm_ui_LBB19_4
        lea rdi, [protected_map]
        lea rsi, [debug_path]
        call canonical
        test eax, eax
        je fasm_ui_LBB19_12
        lea rdi, [protected_source]
        lea rsi, [protected_map]
        call same_path
        test eax, eax
        jne fasm_ui_LBB19_12
fasm_ui_LBB19_4:
        cmp byte[output], 0
        je fasm_ui_LBB19_6
        lea rdi, [output]
        xor esi, esi
        call fasm_guard
        test eax, eax
        je fasm_ui_LBB19_12
fasm_ui_LBB19_6:
        mov byte[have_output], 0
        mov eax, dword[ndirs]
        lea rdi, [includes]
        add rdi, rax
        mov edx, 4112
        sub edx, eax
        lea rsi, [fasm_ui_L_str_69]
        call copy
        mov eax, dword[ndirs]
        add eax, 6
        mov dword[settings+20], eax
        lea rbx, [output]
        xor r14d, r14d
        cmp byte[output], 0
        cmove rbx, r14
        push 13
        pop r12
        mov rdi, r12
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 3
        pop rsi
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15, r15
        jle fasm_ui_LBB19_11
        mov rcx, rax
        test rax, rax
        js fasm_ui_LBB19_11
        mov rsi, r15
        shr rsi, 16
        mov eax, r15d
        shr eax, 8
        mov r8d, 255
        and eax, r8d
        cmp eax, 3
        sbb esi, 0
        lea edx, [rax - 3]
        lea r10d, [rax + 9]
        cmp eax, 3
        cmovae r10d, edx
        and r8d, r15d
        mov edi, 400
        mov eax, esi
        cdq
        idiv edi
        imul edi, eax, -400
        add edi, esi
        imul r9d, eax, 146097
        imul r11d, edi, 365
        push 4
        pop rsi
        mov eax, edi
        cdq
        idiv esi
        mov esi, eax
        push -100
        pop r14
        mov eax, edi
        cdq
        idiv r14d
        mov edi, eax
        imul eax, r10d, 153
        add eax, 2
        push 5
        pop r10
        cdq
        idiv r10d
        add r9d, r8d
        add r9d, eax
        add r9d, r11d
        add r9d, esi
        add r9d, edi
        cmp r9d, 719469
        jge fasm_ui_LBB19_10
        xor r14d, r14d
        jmp fasm_ui_LBB19_11
fasm_ui_LBB19_12:
        push -4
        pop rax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB19_10:
        add r9d, -719469
        imul rax, r9, 86400
        mov rdx, rcx
        shr rdx, 16
        imul rdx, rdx, 3600
        movzx esi, ch
        imul rsi, rsi, 60
        movzx r14d, cl
        add r14, rdx
        add r14, rsi
        add r14, rax
fasm_ui_LBB19_11:
        xor ecx, ecx
        cmp dword[emit_symbols], 0
        lea rax, [debug_path]
        cmovne rcx, rax
        lea rdi, [source]
        lea r8, [settings]
        mov rsi, rbx
        mov rdx, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp compile_source
join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp byte[rsi], 0
        je fasm_ui_LBB20_1
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call absolute
        xor r15d, r15d
        mov r12d, 0
        test eax, eax
        je fasm_ui_LBB20_3
fasm_ui_LBB20_6:
        mov rdi, rbx
        call length
        add eax, r12d
        cmp eax, 4095
        ja fasm_ui_LBB20_8
        mov eax, r12d
        add r14, rax
        mov edx, 4096
        sub edx, r12d
        mov rdi, r14
        mov rsi, rbx
        call copy
        push 1
        pop r15
        jmp fasm_ui_LBB20_8
fasm_ui_LBB20_1:
        xor r15d, r15d
fasm_ui_LBB20_8:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB20_3:
        lea rdi, [fields+8192]
        call absolute
        test eax, eax
        je fasm_ui_LBB20_8
        lea rsi, [fields+8192]
        mov rdi, r14
        mov edx, 4096
        call copy
        mov rdi, r14
        call length
        mov r12d, eax
        lea eax, [r12 - 1]
        cmp byte[r14 + rax], 47
        je fasm_ui_LBB20_6
        mov eax, r12d
        inc r12d
        mov byte[r14 + rax], 47
        jmp fasm_ui_LBB20_6
decimal:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
fasm_ui_LBB21_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja fasm_ui_LBB21_1
        mov ecx, ecx
        mov rax, rcx
fasm_ui_LBB21_3:
        sub rax, 1
        jb fasm_ui_LBB21_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp fasm_ui_LBB21_3
fasm_ui_LBB21_5:
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
absolute:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        cmp cl, 47
        jne fasm_ui_LBB22_2
        push 1
        pop rax
        jmp fasm_ui_LBB22_5
fasm_ui_LBB22_2:
        add cl, -48
        xor eax, eax
        cmp cl, 9
        ja fasm_ui_LBB22_5
        cmp byte[rdi + 1], 58
        jne fasm_ui_LBB22_5
        xor eax, eax
        cmp byte[rdi + 2], 47
        sete al
fasm_ui_LBB22_5:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movsxd rsi, esi
        movsxd rdi, edi
        test ecx, ecx
        cmovle ecx, eax
        imul rsi, rsi, 1800
        lea rdi, [rsi + 4*rdi]
        mov rsi, 4301258752
        add rsi, rdi
fasm_ui_LBB23_1:
        cmp rax, rcx
        je fasm_ui_LBB23_6
        xor edi, edi
fasm_ui_LBB23_3:
        cmp rdx, rdi
        je fasm_ui_LBB23_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp fasm_ui_LBB23_3
fasm_ui_LBB23_4:
        inc rax
        add rsi, 1800
        jmp fasm_ui_LBB23_1
fasm_ui_LBB23_6:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 21
        pop rcx
        mov r8d, 8947848
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r12d, -2
        push 19
        pop rcx
        mov edx, r12d
        mov r8d, 13421772
        call box
        add r15d, 5
        add r14d, 6
        push 12
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        mov r8d, 2105376
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
text:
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
        mov r15, rdx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rdx, r12d
        movsxd rcx, r13d
        imul rdx, rdx, 1800
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
fasm_ui_LBB25_1:
        sub r14d, 1
        jb fasm_ui_LBB25_12
        movzx esi, byte[r15]
        test rsi, rsi
        je fasm_ui_LBB25_12
        cmp rcx, 444
        jg fasm_ui_LBB25_12
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
fasm_ui_LBB25_5:
        cmp r8, 9
        je fasm_ui_LBB25_13
        xor r9d, r9d
fasm_ui_LBB25_7:
        cmp r9, 6
        je fasm_ui_LBB25_8
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae fasm_ui_LBB25_11
        mov dword[rdi + 4*r9], ebx
fasm_ui_LBB25_11:
        inc r9
        jmp fasm_ui_LBB25_7
fasm_ui_LBB25_8:
        inc r8
        add rdi, 1800
        jmp fasm_ui_LBB25_5
fasm_ui_LBB25_13:
        inc r15
        add rcx, 6
        add rdx, 24
        jmp fasm_ui_LBB25_1
fasm_ui_LBB25_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
field_glyph:
        mov rdx, r8
        mov r8d, ecx
        movzx ecx, byte[rdx]
        test cl, cl
        js fasm_ui_LBB26_1
        push 1
        pop rcx
        jmp text
fasm_ui_LBB26_1:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xor eax, eax
        cmp cl, -16
        setb al
        cmp cl, -32
        lea r9d, [8*rax + 7]
        push 31
        pop rax
        cmovae eax, r9d
        and eax, ecx
fasm_ui_LBB26_2:
        inc rdx
        movzx ecx, byte[rdx]
        test ecx, ecx
        je fasm_ui_LBB26_4
        shl eax, 6
        and ecx, 63
        or eax, ecx
        jmp fasm_ui_LBB26_2
fasm_ui_LBB26_4:
        mov byte[rbp - 1], 63
        push -128
        pop rcx
        lea rdx, [clip_cp866_map]
fasm_ui_LBB26_5:
        test rcx, rcx
        je fasm_ui_LBB26_8
        movzx r9d, word[rdx + 2*rcx + 256]
        cmp eax, r9d
        je fasm_ui_LBB26_7
        inc rcx
        jmp fasm_ui_LBB26_5
fasm_ui_LBB26_7:
        mov byte[rbp - 1], cl
fasm_ui_LBB26_8:
        lea rdx, [rbp - 1]
        push 1
        pop rcx
        call text
        add rsp, 16
        pop rbp
        ret
definition_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
fasm_ui_LBB27_1:
        mov eax, ebx
        movzx eax, byte[rdi + rax]
        test eax, eax
        je fasm_ui_LBB27_5
        cmp eax, 61
        je fasm_ui_LBB27_4
        inc ebx
        jmp fasm_ui_LBB27_1
fasm_ui_LBB27_4:
        mov esi, ebx
        call identifier
        test eax, eax
        cmove ebx, eax
        jmp fasm_ui_LBB27_6
fasm_ui_LBB27_5:
        xor ebx, ebx
fasm_ui_LBB27_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
identifier:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb fasm_ui_LBB28_10
        mov ecx, esi
        xor edx, edx
fasm_ui_LBB28_2:
        cmp rcx, rdx
        je fasm_ui_LBB28_9
        mov al, byte[rdi + rdx]
        lea esi, [rax - 97]
        cmp sil, 26
        jb fasm_ui_LBB28_8
        cmp al, 95
        je fasm_ui_LBB28_8
        lea esi, [rax - 65]
        cmp sil, 26
        jb fasm_ui_LBB28_8
        test rdx, rdx
        je fasm_ui_LBB28_9
        add al, -48
        cmp al, 9
        ja fasm_ui_LBB28_9
fasm_ui_LBB28_8:
        inc rdx
        jmp fasm_ui_LBB28_2
fasm_ui_LBB28_9:
        xor eax, eax
        cmp rdx, rcx
        setae al
fasm_ui_LBB28_10:
        pop rbp
        ret
argument:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
fasm_ui_LBB29_1:
        movzx r9d, byte[rcx]
        cmp r9d, 9
        je fasm_ui_LBB29_5
        cmp r9d, 32
        jne fasm_ui_LBB29_3
fasm_ui_LBB29_5:
        inc rcx
        jmp fasm_ui_LBB29_1
fasm_ui_LBB29_3:
        test r9d, r9d
        jne fasm_ui_LBB29_4
        xor eax, eax
        jmp fasm_ui_LBB29_24
fasm_ui_LBB29_4:
        xor esi, esi
        push -1
        pop rax
        lea rdx, [cli_options.word]
        xor r8d, r8d
fasm_ui_LBB29_7:
        mov r10d, r8d
        test r9b, r9b
        je fasm_ui_LBB29_20
        test esi, esi
        je fasm_ui_LBB29_9
        cmp r9b, 34
        jne fasm_ui_LBB29_12
        cmp byte[rcx + 1], 34
        jne fasm_ui_LBB29_16
        cmp r8d, 4095
        je fasm_ui_LBB29_24
        inc rcx
        jmp fasm_ui_LBB29_19
fasm_ui_LBB29_9:
        cmp r9b, 34
        je fasm_ui_LBB29_16
        movzx r11d, r9b
        cmp r11d, 9
        je fasm_ui_LBB29_20
        cmp r11d, 32
        je fasm_ui_LBB29_20
fasm_ui_LBB29_12:
        cmp r8d, 4095
        je fasm_ui_LBB29_24
        cmp r9b, 32
        jb fasm_ui_LBB29_24
fasm_ui_LBB29_19:
        inc r8d
        mov byte[r10 + rdx], r9b
        jmp fasm_ui_LBB29_6
fasm_ui_LBB29_16:
        xor esi, 1
fasm_ui_LBB29_6:
        mov r9b, byte[rcx + 1]
        inc rcx
        jmp fasm_ui_LBB29_7
fasm_ui_LBB29_20:
        test esi, esi
        jne fasm_ui_LBB29_24
        test r8d, r8d
        je fasm_ui_LBB29_24
        mov byte[r10 + rdx], 0
        mov qword[rdi], rcx
        push 1
        pop rax
fasm_ui_LBB29_24:
        pop rbp
        ret
predefine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call definition_name
        test eax, eax
        je fasm_ui_LBB30_1
        mov r14d, eax
        mov eax, eax
        lea r15, [rbx + rax]
        inc r15
        mov rdi, r15
        call length
        mov r12d, eax
        lea rdi, [fasm_ui_L_str_61]
        push 7
        pop rsi
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        mov rdi, rbx
        mov esi, r14d
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        lea rdi, [fasm_ui_L_str_62]
        push 1
        pop rsi
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        mov rdi, r15
        mov esi, r12d
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        lea rdi, [fasm_ui_L_str_63]
        push 1
        pop r13
        mov esi, r13d
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        mov rdi, r15
        mov esi, r12d
        call identifier
        test eax, eax
        je fasm_ui_LBB30_10
        mov byte[token_definitions], 1
        lea r15, [fasm_ui_L_str_64]
        mov rdi, r15
        call length
        mov rdi, r15
        mov esi, eax
        call initial_text
        test eax, eax
        je fasm_ui_LBB30_1
        mov rdi, rbx
        mov esi, r14d
        call initial_text
        mov r13d, 0
        test eax, eax
        je fasm_ui_LBB30_10
        lea rdi, [fasm_ui_L_str_65]
        push 3
        pop rsi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp initial_text
fasm_ui_LBB30_1:
        xor r13d, r13d
fasm_ui_LBB30_10:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
add_option:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r8d
        mov r13, rcx
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        mov rdi, rcx
        call length
        mov r12d, eax
        xor eax, eax
        test r12d, r12d
        je fasm_ui_LBB31_3
        mov edi, dword[r15]
        lea ecx, [r12 + rdi]
        add ecx, 2
        cmp ecx, ebx
        ja fasm_ui_LBB31_3
        add rdi, r14
        mov edx, r12d
        mov rsi, r13
        call memcpy
        mov eax, dword[r15]
        lea ecx, [rax + r12]
        add eax, r12d
        inc eax
        mov dword[r15], eax
        mov eax, dword[rbp - 44]
        mov byte[r14 + rcx], al
        mov eax, dword[r15]
        mov byte[r14 + rax], 0
        push 1
        pop rax
fasm_ui_LBB31_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
initial_text:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov rsi, rdi
        mov edx, ebx
        mov edi, dword[ninitial]
        mov ecx, 32768
        sub rcx, rdi
        xor eax, eax
        cmp rcx, rdx
        jbe fasm_ui_LBB32_2
        lea r14, [initial]
        add rdi, r14
        call memcpy
        add ebx, dword[ninitial]
        mov dword[ninitial], ebx
        mov byte[rbx + r14], 0
        push 1
        pop rax
fasm_ui_LBB32_2:
        pop rbx
        pop r14
        pop rbp
        ret
fasm_ui_L_str:
        db 47,0
fasm_ui_L_str_1:
        db 45,100,32,0
fasm_ui_L_str_2:
        db 45,45,114,117,110,32,0
fasm_ui_L_str_3:
        db 45,45,100,101,98,117,103,32,0
fasm_ui_L_str_4:
        db 45,45,98,117,105,108,100,32,0
fasm_ui_L_str_5:
        db 47,69,88,65,77,80,76,69,46,65,83,77,0
fasm_ui_L_str_6:
        db 1 dup 0
fasm_ui_L_str_7:
        db 45,45,99,108,105,32,0
fasm_ui_L_str_8:
        db 45,45,99,108,105,0
fasm_ui_L_str_9:
        db 45,45,101,120,101,99,32,34,0
fasm_ui_L_str_10:
        db 34,32,45,45,99,108,105,32,0
fasm_ui_L_str_11:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
fasm_ui_L_str_12:
        db 13,10,0
fasm_ui_L_str_13:
        db 73,110,118,97,108,105,100,32,111,114,32,99,111,110,102,108,105,99,116,105,110,103,32,115,111,117,114,99,101,44,32,111,117,116,112,117,116,32,111,114,32,100,101,98,117,103,32,112,97,116,104,115,46,13,10,0
fasm_ui_L_str_14:
        db 79,117,116,112,117,116,32,119,114,105,116,116,101,110,44,32,99,97,110,110,111,116,32,119,114,105,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,46,13,10,0
fasm_ui_L_str_15:
        db 83,111,117,114,99,101,32,112,97,116,104,32,100,111,101,115,32,110,111,116,32,102,105,116,32,116,104,101,32,105,110,112,117,116,32,102,105,101,108,100,115,0
fasm_ui_L_str_16:
        db 66,73,78,0
fasm_ui_L_str_17:
        db 46,66,73,78,0
fasm_ui_L_str_18:
        db 65,115,115,101,109,98,108,121,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
fasm_ui_L_str_19:
        db 69,120,112,101,99,116,101,100,32,105,110,112,117,116,44,111,117,116,112,117,116,44,112,97,116,104,0
fasm_ui_L_str_20:
        db 114,117,110,0
fasm_ui_L_str_21:
        db 100,98,103,0
fasm_ui_L_str_22:
        db 69,120,112,101,99,116,101,100,32,114,117,110,32,111,114,32,100,98,103,32,97,102,116,101,114,32,116,104,101,32,100,105,114,101,99,116,111,114,121,0
fasm_ui_L_str_23:
        db 69,110,116,101,114,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,112,97,116,104,115,0
fasm_ui_L_str_24:
        db 67,104,111,111,115,101,32,97,110,32,111,117,116,112,117,116,32,100,105,102,102,101,114,101,110,116,32,102,114,111,109,32,116,104,101,32,115,111,117,114,99,101,0
fasm_ui_L_str_25:
        db 65,115,115,101,109,98,108,105,110,103,46,46,46,0
fasm_ui_L_str_26:
        db 79,117,116,112,117,116,32,119,114,105,116,116,101,110,44,32,99,97,110,110,111,116,32,119,114,105,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,0
fasm_ui_L_str_27:
        db 65,115,115,101,109,98,108,121,32,102,97,105,108,101,100,0
fasm_ui_L_str_28:
        db 65,115,115,101,109,98,108,121,32,115,117,99,99,101,115,115,102,117,108,0
fasm_ui_L_str_29:
        db 32,112,97,115,115,101,115,44,32,0
fasm_ui_L_str_30:
        db 32,98,121,116,101,115,46,0
fasm_ui_L_str_31:
        db 80,114,111,103,114,97,109,32,105,115,32,114,117,110,110,105,110,103,0
fasm_ui_L_str_32:
        db 69,110,116,101,114,32,97,110,32,111,117,116,112,117,116,32,112,97,116,104,0
fasm_ui_L_str_33:
        db 67,97,110,110,111,116,32,111,112,101,110,32,111,117,116,112,117,116,32,102,105,108,101,0
fasm_ui_L_str_34:
        db 75,54,52,65,80,80,48,49,0
fasm_ui_L_str_35:
        db 82,117,110,32,97,110,100,32,68,101,98,117,103,32,114,101,113,117,105,114,101,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,101,120,101,99,117,116,97,98,108,101,0
fasm_ui_L_str_36:
        db 73,110,118,97,108,105,100,32,100,101,98,117,103,103,101,114,32,112,97,116,104,0
fasm_ui_L_str_37:
        db 68,101,98,117,103,103,101,114,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
fasm_ui_L_str_38:
        db 47,80,82,79,71,82,65,77,83,47,75,79,76,68,66,71,46,66,73,78,0
fasm_ui_L_str_39:
        db 68,101,98,117,103,103,101,114,32,115,116,97,114,116,101,100,0
fasm_ui_L_str_40:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,75,111,108,68,98,103,0
fasm_ui_L_str_41:
        db 80,114,111,103,114,97,109,32,115,116,97,114,116,101,100,0
fasm_ui_L_str_42:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,112,114,111,103,114,97,109,0
        align 4
reltable.draw:
        dd fasm_ui_L_str_43-reltable.draw
        dd fasm_ui_L_str_44-reltable.draw
        dd fasm_ui_L_str_45-reltable.draw
fasm_ui_L_str_43:
        db 32,73,110,70,105,108,101,58,0
fasm_ui_L_str_44:
        db 79,117,116,70,105,108,101,58,0
fasm_ui_L_str_45:
        db 32,32,32,80,97,116,104,58,0
        align 8
canvas:
        dq box
        dq field_glyph
fasm_ui_L_str_46:
        db 67,79,77,80,73,76,69,0
fasm_ui_L_str_47:
        db 32,32,82,85,78,0
fasm_ui_L_str_48:
        db 32,68,69,66,85,71,0
fasm_ui_L_str_49:
        db 71,101,110,101,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,0
fasm_ui_L_str_50:
        db 67,97,110,110,111,116,32,99,111,112,121,32,115,101,108,101,99,116,105,111,110,0
fasm_ui_L_str_51:
        db 67,97,110,110,111,116,32,112,97,115,116,101,58,32,101,120,112,101,99,116,101,100,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,116,104,97,116,32,102,105,116,115,0
fasm_ui_L_str_52:
        db 85,115,97,103,101,58,32,102,97,115,109,32,91,111,112,116,105,111,110,115,93,32,115,111,117,114,99,101,32,91,111,117,116,112,117,116,93,13,10,32,32,45,105,32,99,111,109,109,97,110,100,32,32,73,110,115,101,114,116,32,97,110,32,105,110,105,116,105,97,108,32,97,115,115,101,109,98,108,121,32,99,111,109,109,97,110,100,32,40,114,101,112,101,97,116,97,98,108,101,41,13,10,32,32,45,45,105,110,99,108,117,100,101,32,100,105,114,101,99,116,111,114,121,32,32,65,100,100,32,97,110,32,73,78,67,76,85,68,69,32,100,105,114,101,99,116,111,114,121,32,40,114,101,112,101,97,116,97,98,108,101,41,13,10,32,32,45,112,32,112,97,115,115,101,115,32,32,32,45,101,32,101,114,114,111,114,115,32,32,32,45,114,32,115,116,97,99,107,32,100,101,112,116,104,32,32,32,45,109,32,75,105,66,13,10,32,32,45,118,32,48,124,49,124,50,32,32,32,32,68,105,97,103,110,111,115,116,105,99,32,116,114,97,99,101,32,108,101,118,101,108,32,32,32,32,45,110,32,32,78,111,32,108,111,103,111,32,111,114,32,115,117,109,109,97,114,121,13,10,32,32,45,100,78,65,77,69,61,86,65,76,85,69,32,32,68,101,102,105,110,101,32,97,32,116,101,120,116,32,115,121,109,98,111,108,32,40,114,101,112,101,97,116,97,98,108,101,41,13,10,32,32,45,100,32,32,32,32,32,32,32,32,32,32,69,109,105,116,32,75,111,108,68,98,103,32,108,97,98,101,108,115,32,32,32,32,32,32,32,45,115,32,112,97,116,104,32,32,83,101,116,32,108,97,98,101,108,32,102,105,108,101,13,10,32,32,45,45,32,32,32,32,32,32,32,32,32,32,69,110,100,32,111,112,116,105,111,110,115,13,10,0
fasm_ui_L_str_53:
        db 45,45,0
fasm_ui_L_str_54:
        db 45,45,104,101,108,112,0
fasm_ui_L_str_55:
        db 45,104,0
fasm_ui_L_str_56:
        db 45,45,118,101,114,115,105,111,110,0
fasm_ui_L_str_57:
        db 45,110,0
fasm_ui_L_str_58:
        db 45,100,0
fasm_ui_L_str_59:
        db 45,45,105,110,99,108,117,100,101,0
fasm_ui_L_str_60:
        db 95,95,107,54,52,95,112,114,101,100,101,102,115,46,101,110,97,98,108,101,10,0
fasm_ui_L_str_61:
        db 100,101,102,105,110,101,32,0
fasm_ui_L_str_62:
        db 32,0
fasm_ui_L_str_63:
        db 10,0
fasm_ui_L_str_64:
        db 100,101,102,105,110,101,32,95,95,107,54,52,95,112,114,101,100,101,102,115,46,0
fasm_ui_L_str_65:
        db 32,49,10,0
fasm_ui_L_str_66:
        db 68,101,98,117,103,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
fasm_ui_L_str_67:
        db 46,100,98,103,0
fasm_ui_L_str_68:
        db 67,104,111,111,115,101,32,97,32,100,101,98,117,103,32,112,97,116,104,32,100,105,102,102,101,114,101,110,116,32,102,114,111,109,32,116,104,101,32,115,111,117,114,99,101,32,97,110,100,32,111,117,116,112,117,116,0
fasm_ui_L_str_69:
        db 47,70,65,83,77,0
fasm_ui_L_str_70:
        db 32,112,97,115,115,44,32,0
fasm_ui_L_str_71:
        db 32,115,101,99,111,110,100,115,44,32,0
fasm_ui_L_str_72:
        db 32,98,121,116,101,46,13,10,0
fasm_ui_L_str_73:
        db 32,98,121,116,101,115,46,13,10,0
virtual at ui_bss
        align 16
fasm_guard.resolved:
        rb 4096
        align 16
protected_source:
        rb 4096
        align 4
emit_symbols:
        rb 4
        align 16
protected_map:
        rb 4096
        align 4
have_output:
        rb 1
        align 16
actual_output:
        rb 4096
        align 16
fields:
        rb 12288
        align 4
ran:
        rb 1
        align 16
edits:
        rb 264
        align 4
editing:
        rb 4
        align 4
scroll:
        rb 4
        align 16
fasm_start.launch:
        rb 4096
        align 16
source:
        rb 4096
        align 16
debug_path:
        rb 4096
        align 16
summary:
        rb 96
        align 8
child:
        rb 8
        align 8
settings:
        rb 48
        align 16
initial:
        rb 32768
        align 16
includes:
        rb 4112
        align 4
ninitial:
        rb 4
        align 4
ndirs:
        rb 4
        align 4
token_definitions:
        rb 1
        align 16
output:
        rb 4096
        align 16
execute.quoted:
        rb 4096
        align 16
edit_key.scratch:
        rb 8192
        align 16
cli_options.word:
        rb 4096
assert $ <= 0x1006B8000
end virtual
