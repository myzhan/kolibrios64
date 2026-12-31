; Generated native x86-64 assembly.
generate_password_internal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 56], rdi
        mov byte[resulting_char_set], 0
        mov eax, ecx
        or eax, edx
        or eax, r8d
        or eax, r9d
        je passwordgen_LBB0_23
        mov ebx, r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12d, esi
        test edx, edx
        je passwordgen_LBB0_3
        lea rdi, [resulting_char_set]
        lea rsi, [char_set_az]
        call strcat
passwordgen_LBB0_3:
        test r15d, r15d
        je passwordgen_LBB0_5
        lea rdi, [resulting_char_set]
        lea rsi, [char_set_AZ]
        call strcat
passwordgen_LBB0_5:
        test r14d, r14d
        je passwordgen_LBB0_7
        lea rdi, [resulting_char_set]
        lea rsi, [char_set_09]
        call strcat
passwordgen_LBB0_7:
        test ebx, ebx
        je passwordgen_LBB0_9
        lea rdi, [resulting_char_set]
        lea rsi, [char_set_spec_char]
        call strcat
passwordgen_LBB0_9:
        lea rdi, [resulting_char_set]
        call strlen
        xor r15d, r15d
        test r12d, r12d
        mov ecx, 0
        mov dword[rbp - 44], r12d
        cmovg ecx, r12d
        mov qword[rbp - 72], rcx
        mov qword[rbp - 64], rax
        lea r13, [entropy]
        push 10
        pop r14
        push 91
        pop rbx
passwordgen_LBB0_10:
        cmp r15, qword[rbp - 72]
        je passwordgen_LBB0_22
        lea rdi, [resulting_char_set]
        call strlen
        mov rcx, rax
        mov eax, 65536
        xor edx, edx
        div ecx
        mov r12d, 65536
        sub r12d, edx
        mov cl, byte[failed]
passwordgen_LBB0_12:
        test cl, 1
        jne passwordgen_LBB0_13
        mov edx, dword[remaining]
        test edx, edx
        je passwordgen_LBB0_16
        xor ecx, ecx
        jmp passwordgen_LBB0_20
passwordgen_LBB0_16:
        mov eax, dword[refills]
        inc eax
        mov dword[refills], eax
        cmp eax, 4
        ja passwordgen_LBB0_18
        mov ecx, 256
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r13
        xor r8d, r8d
        call k64_call
        cmp rax, 256
        jne passwordgen_LBB0_18
        mov edx, 128
        mov cl, byte[failed]
passwordgen_LBB0_20:
        dec edx
        mov dword[remaining], edx
        movzx eax, word[r13 + 2*rdx]
        and word[r13 + 2*rdx], 0
        cmp r12d, eax
        jbe passwordgen_LBB0_12
        jmp passwordgen_LBB0_21
passwordgen_LBB0_18:
        mov byte[failed], 1
passwordgen_LBB0_13:
        xor eax, eax
passwordgen_LBB0_21:
        xor edx, edx
        idiv dword[rbp - 64]
        lea rax, [resulting_char_set]
        mov al, byte[rdx + rax]
        mov rcx, qword[rbp - 56]
        mov byte[rcx + r15], al
        inc r15
        jmp passwordgen_LBB0_10
passwordgen_LBB0_22:
        movsxd rax, dword[rbp - 44]
        mov rcx, qword[rbp - 56]
        mov byte[rcx + rax], 0
passwordgen_LBB0_23:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strcat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        call strlen
        add rax, rbx
        xor ecx, ecx
passwordgen_LBB1_1:
        mov dl, byte[r14 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        test dl, dl
        jne passwordgen_LBB1_1
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
passwordgen_LBB2_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne passwordgen_LBB2_1
        pop rbp
        ret
notify_show:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 1]
        cmp eax, 89
        je passwordgen_LBB3_5
        cmp eax, 73
        je passwordgen_LBB3_2
        cmp eax, 67
        jne passwordgen_LBB3_6
        cmp dword[copied], 0
        lea rcx, [passwordgen_L_str_15]
        lea rax, [passwordgen_L_str_14]
        cmove rax, rcx
        jmp passwordgen_LBB3_7
passwordgen_LBB3_2:
        lea rax, [passwordgen_L_str_16]
        jmp passwordgen_LBB3_7
passwordgen_LBB3_5:
        lea rax, [passwordgen_L_str_17]
        jmp passwordgen_LBB3_7
passwordgen_LBB3_6:
        lea rax, [passwordgen_L_str_18]
passwordgen_LBB3_7:
        mov qword[message], rax
        pop rbp
        ret
safe_malloc:
        push rbp
        mov rbp, rsp
        call malloc
        test rax, rax
        je passwordgen_LBB4_2
        pop rbp
        ret
passwordgen_LBB4_2:
        lea rdi, [passwordgen_L_str]
        call notify_show
        xor edi, edi
        call exit
malloc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[used]
        mov eax, 1024
        sub rax, rcx
        cmp rdi, rax
        jbe passwordgen_LBB5_2
        xor eax, eax
        jmp passwordgen_LBB5_3
passwordgen_LBB5_2:
        add rdi, 7
        and rdi, -8
        lea rax, [pool]
        add rax, rcx
        add rdi, rcx
        mov qword[used], rdi
passwordgen_LBB5_3:
        pop rbp
        ret
exit:
        push rbp
        mov rbp, rsp
        movsxd rsi, edi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
copy_to_clipboard:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rdi
        mov edi, 268
        call safe_malloc
        mov rbx, rax
        xor eax, eax
passwordgen_LBB7_1:
        cmp rax, 256
        je passwordgen_LBB7_3
        mov byte[rbx + rax], 0
        inc rax
        jmp passwordgen_LBB7_1
passwordgen_LBB7_3:
        mov byte[rbx + 4], 0
        mov byte[rbx + 8], 1
        lea r12, [rbx + 12]
        mov edx, 255
        mov rdi, r12
        mov rsi, r14
        call strncpy
        mov rdi, r14
        call strlen
        mov r14, rax
        lea edx, [rax + 12]
        mov dword[rbp - 48], edx
        add eax, -67108853
        cmp eax, -67108856
        setb al
        cmp rbx, 4096
        setb cl
        or cl, al
        mov r15b, 1
        jne passwordgen_LBB7_36
        push -13
        pop rax
        sub eax, r14d
        cdqe
        cmp rax, rbx
        jb passwordgen_LBB7_36
        mov dword[rbp - 44], edx
        lea rsi, [rbx + 4]
        lea rax, [rbx + 8]
        mov qword[rbp - 56], rax
        lea r13, [rbp - 108]
        push 4
        pop rdx
        mov rdi, r13
        mov qword[rbp - 104], rsi
        call memcpy
        mov r13d, dword[r13]
        test r13d, -5
        je passwordgen_LBB7_6
        mov eax, r13d
        and eax, -2
        cmp eax, 2
        jne passwordgen_LBB7_13
        cmp dword[rbp - 44], 8388616
        ja passwordgen_LBB7_36
        add r14d, 4
        push 13
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 56]
        mov rcx, r14
        mov r8, r13
        jmp passwordgen_LBB7_9
passwordgen_LBB7_6:
        lea eax, [r14 - 8388609]
        cmp eax, -8388608
        jb passwordgen_LBB7_36
        lea rdi, [rbp - 96]
        push 4
        pop rdx
        mov rsi, qword[rbp - 56]
        call memcpy
        lea rax, [rbp - 96]
        mov r8d, dword[rax]
        cmp r8, 3
        ja passwordgen_LBB7_36
        test r13, r13
        mov eax, 131
        mov esi, 206
        cmove rsi, rax
        mov ecx, r14d
        push 13
        pop rdi
        mov rdx, r12
passwordgen_LBB7_9:
        call k64_call
        test rax, rax
        setne r15b
        jmp passwordgen_LBB7_36
passwordgen_LBB7_13:
        cmp r13d, 1
        mov eax, dword[rbp - 44]
        jne passwordgen_LBB7_36
        cmp eax, 28
        jb passwordgen_LBB7_36
        lea r12, [rbp - 96]
        push 28
        pop rdx
        mov rdi, r12
        mov rsi, rbx
        call memcpy
        mov r10d, dword[rbp - 44]
        mov eax, dword[r12 + 8]
        cmp dword[r12 + 4], 1
        setne dl
        test eax, eax
        sete sil
        mov ecx, dword[r12 + 12]
        test ecx, ecx
        sete dil
        or dil, sil
        or dil, dl
        cmp eax, r10d
        seta dl
        cmp ecx, r10d
        seta sil
        or sil, dl
        or sil, dil
        je passwordgen_LBB7_16
passwordgen_LBB7_36:
        xor r15b, 1
        movzx eax, r15b
        mov dword[copied], eax
        lea rdi, [passwordgen_L_str_1]
        call notify_show
        mov rdi, rbx
        call free
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
passwordgen_LBB7_16:
        mov r13d, dword[rbp - 80]
        lea edx, [r13 - 8]
        rol edx, 29
        cmp edx, 7
        ja passwordgen_LBB7_36
        mov esi, 175
        bt esi, edx
        jae passwordgen_LBB7_36
        mov eax, eax
        mov ecx, ecx
        imul rcx, rax
        shr r13d, 3
        imul r13, rcx
        cmp dword[rbp - 76], 0
        jne passwordgen_LBB7_21
        cmp dword[rbp - 72], 0
        jne passwordgen_LBB7_21
        lea eax, [r14 - 16]
        cmp r13, rax
        jne passwordgen_LBB7_21
passwordgen_LBB7_31:
        lea r15, [rbp - 96]
        push 4
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        mov r13d, r10d
        call memcpy
        mov r12d, r13d
        cmp dword[r15], r13d
        jne passwordgen_LBB7_33
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rdx, rbx
        mov rcx, r12
        jmp passwordgen_LBB7_9
passwordgen_LBB7_21:
        cmp r10d, 36
        jb passwordgen_LBB7_36
        lea r12, [rbp - 68]
        mov rsi, rbx
        add rsi, 28
        push 8
        pop rdx
        mov rdi, r12
        call memcpy
        mov r10d, dword[rbp - 44]
        mov eax, dword[r12]
        cmp eax, 36
        setb cl
        mov edx, r10d
        sub edx, eax
        setb sil
        or sil, cl
        jne passwordgen_LBB7_36
        mov ecx, dword[rbp - 64]
        cmp ecx, edx
        ja passwordgen_LBB7_36
        cmp r13, rcx
        ja passwordgen_LBB7_36
        mov edx, dword[rbp - 76]
        mov esi, dword[rbp - 72]
        test esi, esi
        je passwordgen_LBB7_26
        cmp edx, 36
        jb passwordgen_LBB7_36
        mov edi, r10d
        sub edi, edx
        setb r8b
        cmp esi, 1025
        setae r9b
        or r9b, r8b
        cmp esi, edi
        seta dil
        or dil, r9b
        jne passwordgen_LBB7_36
        add esi, edx
        cmp esi, eax
        jbe passwordgen_LBB7_31
        add ecx, eax
        cmp ecx, edx
        ja passwordgen_LBB7_36
        jmp passwordgen_LBB7_31
passwordgen_LBB7_33:
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, rax
        jle passwordgen_LBB7_34
        mov r13, rax
        lea rsi, [rbp - 48]
        push 4
        pop rdx
        mov rdi, rax
        call memcpy
        mov rdi, r13
        add rdi, 4
        add r14d, 8
        mov rsi, qword[rbp - 104]
        mov rdx, r14
        call memcpy
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rdx, r13
        mov rcx, r12
        call k64_call
        test rax, rax
        setne r15b
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        jmp passwordgen_LBB7_36
passwordgen_LBB7_34:
        mov r15b, 1
        jmp passwordgen_LBB7_36
passwordgen_LBB7_26:
        test edx, edx
        jne passwordgen_LBB7_36
        jmp passwordgen_LBB7_31
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
passwordgen_LBB8_1:
        cmp rdx, rcx
        je passwordgen_LBB8_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp passwordgen_LBB8_1
passwordgen_LBB8_2:
        pop rbp
        ret
strncpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
passwordgen_LBB9_1:
        cmp rdx, rcx
        je passwordgen_LBB9_2
        mov dil, byte[rsi]
        mov byte[rax + rcx], dil
        cmp dil, 1
        sbb rsi, -1
        inc rcx
        jmp passwordgen_LBB9_1
passwordgen_LBB9_2:
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je passwordgen_LBB10_4
        lea rax, [pool]
        sub rdi, rax
        mov rcx, qword[used]
passwordgen_LBB10_2:
        cmp rcx, rdi
        jbe passwordgen_LBB10_4
        lea rdx, [rcx - 1]
        mov qword[used], rdx
        mov byte[rcx + rax - 1], 0
        mov rcx, rdx
        jmp passwordgen_LBB10_2
passwordgen_LBB10_4:
        pop rbp
        ret
create_edit_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12d, edx
        mov r13d, esi
        mov ebx, edi
        push 88
        pop rdi
        call safe_malloc
        xor ecx, ecx
passwordgen_LBB11_1:
        cmp rcx, 88
        je passwordgen_LBB11_3
        mov byte[rax + rcx], 0
        inc rcx
        jmp passwordgen_LBB11_1
passwordgen_LBB11_3:
        mov dword[rax], ebx
        mov dword[rax + 4], r13d
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r15d
        mov dword[rax + 16], r14d
        mov ecx, dword[rbp - 44]
        mov dword[rax + 20], ecx
        mov ecx, dword[rbp + 16]
        mov dword[rax + 24], ecx
        mov ecx, dword[rbp + 24]
        mov dword[rax + 28], ecx
        mov ecx, dword[rbp + 32]
        mov dword[rax + 32], ecx
        mov rcx, qword[rbp + 40]
        mov qword[rax + 40], rcx
        mov rcx, qword[rbp + 48]
        mov qword[rax + 48], rcx
        mov ecx, dword[rbp + 56]
        mov dword[rax + 56], ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
create_check_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12d, edx
        mov r13d, esi
        mov ebx, edi
        push 40
        pop rdi
        call safe_malloc
        xor ecx, ecx
passwordgen_LBB12_1:
        cmp rcx, 40
        je passwordgen_LBB12_3
        mov byte[rax + rcx], 0
        inc rcx
        jmp passwordgen_LBB12_1
passwordgen_LBB12_3:
        mov dword[rax], ebx
        mov dword[rax + 4], r13d
        mov dword[rax + 8], r12d
        mov dword[rax + 12], r15d
        mov dword[rax + 16], r14d
        mov ecx, dword[rbp - 44]
        mov dword[rax + 20], ecx
        mov rcx, qword[rbp + 16]
        mov qword[rax + 24], rcx
        mov ecx, dword[rbp + 24]
        mov dword[rax + 32], ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
redraw_window:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[count], 0
        mov ecx, dword[sys_color_table+20]
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov r8d, 180
        call fill_box
        mov rdi, qword[edit_box_password_len]
        call field_draw
        mov ebx, 16777215
        mov edx, dword[sys_color_table+32]
        and edx, ebx
        lea rcx, [passwordgen_L_str_2]
        push 15
        pop r14
        push 39
        pop rsi
        mov edi, r14d
        call draw_text
        mov edx, dword[sys_color_table+32]
        and edx, ebx
        lea rcx, [passwordgen_L_str_3]
        push 68
        pop rsi
        mov edi, r14d
        call draw_text
        mov edx, dword[sys_color_table+32]
        and edx, ebx
        lea rcx, [passwordgen_L_str_4]
        push 107
        pop rsi
        mov edi, r14d
        call draw_text
        mov rdi, qword[check_box_az]
        call check_draw
        mov rdi, qword[check_box_AZ]
        call check_draw
        mov rdi, qword[check_box_09]
        call check_draw
        mov rdi, qword[check_box_spec_char]
        call check_draw
        mov rdi, qword[edit_box_password_generated]
        call field_draw
        mov r9d, dword[sys_color_table+24]
        push 100
        pop rdx
        push 30
        pop r14
        push 10
        pop r8
        mov edi, 170
        mov esi, 136
        mov ecx, r14d
        call _ksys_define_button
        mov edx, dword[sys_color_table+28]
        and edx, ebx
        lea rcx, [passwordgen_L_str_5]
        mov edi, 182
        mov esi, 143
        call draw_text
        mov r9d, dword[sys_color_table+24]
        push 60
        pop rdx
        push 20
        pop r8
        mov edi, 310
        mov esi, 136
        mov ecx, r14d
        call _ksys_define_button
        and ebx, dword[sys_color_table+28]
        lea rcx, [passwordgen_L_str_6]
        mov edi, 325
        mov esi, 143
        mov edx, ebx
        call draw_text
        pop rbx
        pop r14
        pop rbp
        jmp _ksys_end_draw
_ksys_get_mouse_pos:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
_ksys_start_draw:
        push rbp
        mov rbp, rsp
        and dword[count], 0
        pop rbp
        ret
_ksys_create_window:
        push rbp
        mov rbp, rsp
        mov r8d, ecx
        xor edi, edi
        xor esi, esi
        mov ecx, r9d
        pop rbp
        jmp fill_box
field_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov r14d, dword[rdi]
        lea r15d, [r14 - 8]
        shr r15d, 3
        xor r13d, r13d
        cmp rdi, qword[focus]
        jne passwordgen_LBB17_3
        mov eax, dword[rbx + 64]
        sub eax, r15d
        jb passwordgen_LBB17_3
        inc eax
        mov r13d, eax
passwordgen_LBB17_3:
        mov esi, r13d
        add rsi, qword[rbx + 40]
        lea r12, [rbp - 80]
        mov rdi, r12
        mov rdx, r15
        call strncpy
        mov byte[rbp + r15 - 80], 0
        mov edi, dword[rbx + 4]
        mov esi, dword[rbx + 8]
        push 24
        pop r8
        mov edx, r14d
        mov ecx, 14212323
        call fill_box
        mov edi, dword[rbx + 4]
        mov esi, dword[rbx + 8]
        add edi, 4
        add esi, 5
        mov edx, 2105376
        mov rcx, r12
        call draw_text
        cmp rbx, qword[focus]
        jne passwordgen_LBB17_5
        mov eax, dword[rbx + 64]
        sub eax, r13d
        mov ecx, dword[rbx + 4]
        mov esi, dword[rbx + 8]
        lea edi, [rcx + 8*rax]
        add edi, 4
        add esi, 21
        push 7
        pop rdx
        push 2
        pop r8
        mov ecx, 3630227
        call fill_box
passwordgen_LBB17_5:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ksys_draw_text:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        and r8d, 16777215
        mov edi, esi
        mov esi, edx
        mov edx, r8d
        pop rbp
        jmp draw_text
check_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14d, dword[rdi]
        mov r15d, dword[rdi + 4]
        shr r14d, 16
        shr r15d, 16
        push 15
        pop rdx
        mov edi, r14d
        mov esi, r15d
        mov ecx, 3630227
        mov r8d, edx
        call fill_box
        lea edi, [r14 + 1]
        lea esi, [r15 + 1]
        push 13
        pop rdx
        mov ecx, 16777215
        mov r8d, edx
        call fill_box
        test byte[rbx + 32], 2
        je passwordgen_LBB19_2
        lea edi, [r14 + 3]
        lea esi, [r15 + 3]
        push 9
        pop rdx
        mov ecx, 3630227
        mov r8d, edx
        call fill_box
passwordgen_LBB19_2:
        add r14d, 21
        mov rcx, qword[rbx + 24]
        mov edi, r14d
        mov esi, r15d
        mov edx, 2105376
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
_ksys_define_button:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        mov ecx, dword[count]
        cmp rcx, 1
        ja passwordgen_LBB20_2
        lea r10d, [rcx + 1]
        mov dword[count], r10d
        imul rcx, rcx, 20
        lea r10, [buttons]
        mov dword[rcx + r10], edi
        mov dword[rcx + r10 + 4], esi
        mov dword[rcx + r10 + 8], edx
        mov dword[rcx + r10 + 12], eax
        mov dword[rcx + r10 + 16], r8d
passwordgen_LBB20_2:
        mov ecx, r9d
        mov r8d, eax
        pop rbp
        jmp fill_box
_ksys_end_draw:
        cmp qword[message], 0
        je present_canvas
        push rbp
        mov rbp, rsp
        push 16
        pop r8
        xor edi, edi
        mov esi, 164
        mov edx, 400
        mov ecx, 15790320
        call fill_box
        mov rcx, qword[message]
        push 15
        pop rdi
        mov esi, 164
        mov edx, 2105376
        call draw_text
        pop rbp
        jmp present_canvas
create_components:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8d, dword[sys_color_table+24]
        sub rsp, 48
        lea rax, [edit_box_password_len_buf]
        mov qword[rsp + 24], rax
        mov r15d, 268435456
        mov dword[rsp + 8], r15d
        mov r12d, 9539985
        mov dword[rsp], r12d
        and dword[rsp + 40], 0
        and qword[rsp + 32], 0
        mov dword[rsp + 16], 14
        push 70
        pop rdi
        push 34
        pop rdx
        mov esi, 150
        mov ecx, 16777215
        xor r9d, r9d
        call create_edit_box
        add rsp, 48
        mov qword[edit_box_password_len], rax
        lea rsi, [passwordgen_L_str_7]
        mov rdi, rax
        call field_set
        push 2
        pop r13
        lea rax, [passwordgen_L_str_8]
        push 10
        pop rbx
        mov edi, 7208975
        mov esi, 4456463
        mov edx, ebx
        mov ecx, 16777215
        mov r8d, 255
        mov r9d, 268435456
        push r13
        push rax
        call create_check_box
        pop rcx
        pop rdx
        mov r14, rax
        mov qword[check_box_az], rax
        mov rdi, qword[rax + 24]
        call strlen
        mov dword[r14 + 36], eax
        lea rax, [passwordgen_L_str_9]
        mov edi, 11141135
        mov esi, 4456463
        mov edx, ebx
        mov ecx, 16777215
        mov r8d, 255
        mov r9d, 268435456
        push r13
        push rax
        call create_check_box
        pop rcx
        pop rdx
        mov r14, rax
        mov qword[check_box_AZ], rax
        mov rdi, qword[rax + 24]
        call strlen
        mov dword[r14 + 36], eax
        lea rax, [passwordgen_L_str_10]
        mov edi, 15073295
        mov esi, 4456463
        mov edx, ebx
        mov ecx, 16777215
        mov r8d, 255
        mov r9d, 268435456
        push r13
        push rax
        call create_check_box
        pop rcx
        pop rdx
        mov r14, rax
        mov qword[check_box_09], rax
        mov rdi, qword[rax + 24]
        call strlen
        mov dword[r14 + 36], eax
        lea rax, [char_set_spec_char]
        mov edi, 19005455
        mov esi, 4456463
        mov edx, ebx
        mov ecx, 16777215
        mov r8d, 255
        mov r9d, 268435456
        push 0
        push rax
        call create_check_box
        pop rcx
        pop rdx
        mov rbx, rax
        mov qword[check_box_spec_char], rax
        mov rdi, qword[rax + 24]
        call strlen
        mov dword[rbx + 36], eax
        mov r8d, dword[sys_color_table+24]
        lea rax, [edit_box_password_generated_buf]
        push 102
        pop rdx
        mov edi, 200
        mov esi, 170
        mov ecx, 16777215
        xor r9d, r9d
        push 0
        push 0
        push rax
        push 254
        push r15
        push r12
        call create_edit_box
        add rsp, 48
        mov qword[edit_box_password_generated], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
field_set:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        lea rax, [password_generated]
        cmp rsi, rax
        je passwordgen_LBB23_1
passwordgen_LBB23_9:
        mov rdi, r14
        call strlen
        mov dword[rbx + 60], eax
        mov rdi, qword[rbx + 40]
        lea edx, [rax + 1]
        mov rsi, r14
        call memcpy
        and dword[rbx + 64], 0
        mov rax, qword[focus]
        test rax, rax
        je passwordgen_LBB23_10
        cmp rax, rbx
        je passwordgen_LBB23_12
        jmp passwordgen_LBB23_13
passwordgen_LBB23_1:
        cmp byte[failed], 1
        jne passwordgen_LBB23_6
        xor ecx, ecx
passwordgen_LBB23_3:
        cmp rcx, 256
        je passwordgen_LBB23_5
        mov byte[rcx + rax], 0
        inc rcx
        jmp passwordgen_LBB23_3
passwordgen_LBB23_10:
        mov qword[focus], rbx
        mov ecx, dword[rbx + 60]
        mov dword[rbx + 64], ecx
passwordgen_LBB23_12:
        test rax, rax
        sete byte[select_all]
passwordgen_LBB23_13:
        pop rbx
        pop r14
        pop rbp
        ret
passwordgen_LBB23_5:
        lea rax, [passwordgen_L_str_19]
        mov qword[message], rax
passwordgen_LBB23_6:
        and dword[remaining], 0
        xor eax, eax
        lea rcx, [entropy]
passwordgen_LBB23_7:
        cmp rax, 256
        je passwordgen_LBB23_9
        mov byte[rax + rcx], 0
        inc rax
        jmp passwordgen_LBB23_7
generate_and_show_password:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [edit_box_password_len_buf]
        call atoi
        test eax, eax
        setne cl
        cmp eax, 254
        setl dl
        test cl, dl
        jne passwordgen_LBB24_3
        lea rdi, [passwordgen_L_str_12]
        jmp passwordgen_LBB24_2
passwordgen_LBB24_3:
        mov rcx, qword[check_box_az]
        mov edx, dword[rcx + 32]
        and edx, 2
        mov rcx, qword[check_box_AZ]
        mov ecx, dword[rcx + 32]
        and ecx, 2
        mov rsi, qword[check_box_09]
        mov r8d, dword[rsi + 32]
        and r8d, 2
        mov rsi, qword[check_box_spec_char]
        mov r9d, dword[rsi + 32]
        and r9d, 2
        mov esi, edx
        or esi, ecx
        or esi, r8d
        or esi, r9d
        jne passwordgen_LBB24_5
        lea rdi, [passwordgen_L_str_13]
passwordgen_LBB24_2:
        add rsp, 8
        pop rbx
        pop rbp
        jmp notify_show
passwordgen_LBB24_5:
        lea rbx, [password_generated]
        mov rdi, rbx
        mov esi, eax
        call generate_password_internal
        mov rdi, qword[edit_box_password_generated]
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp field_set
atoi:
        push rbp
        mov rbp, rsp
        xor eax, eax
passwordgen_LBB25_1:
        movsx ecx, byte[rdi]
        cmp ecx, 48
        jl passwordgen_LBB25_5
        cmp cl, 57
        ja passwordgen_LBB25_5
        cmp eax, 999
        jg passwordgen_LBB25_5
        imul eax, eax, 10
        inc rdi
        add eax, ecx
        add eax, -48
        jmp passwordgen_LBB25_1
passwordgen_LBB25_5:
        pop rbp
        ret
        align 16
passwordgen_LCPI26_0:
        dd 15790320
        dd 14212323
        dd 2105376
        dd 2105376
main:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movaps xmm0, dqword[passwordgen_LCPI26_0]
        movups dqword[sys_color_table+20], xmm0
        mov byte[redraw], 1
        call create_components
        lea rbx, [edit_box_password_generated_buf]
passwordgen_LBB26_1:
        call _ksys_wait_event
        cmp eax, 6
        je passwordgen_LBB26_6
        cmp eax, 2
        je passwordgen_LBB26_7
        cmp eax, 3
        je passwordgen_LBB26_8
        cmp eax, 1
        jne passwordgen_LBB26_1
        jmp passwordgen_LBB26_5
passwordgen_LBB26_7:
        mov r14d, dword[key]
        mov rdi, qword[edit_box_password_len]
        mov esi, r14d
        call field_key
        mov rdi, qword[edit_box_password_generated]
        mov esi, r14d
        call field_key
        jmp passwordgen_LBB26_1
passwordgen_LBB26_8:
        mov eax, dword[button]
        cmp eax, 10
        je passwordgen_LBB26_12
        cmp eax, 20
        je passwordgen_LBB26_13
        cmp eax, 1
        jne passwordgen_LBB26_1
        jmp passwordgen_LBB26_11
passwordgen_LBB26_6:
        mov rdi, qword[edit_box_password_len]
        call field_mouse
        mov rdi, qword[check_box_az]
        call check_mouse
        mov rdi, qword[check_box_AZ]
        call check_mouse
        mov rdi, qword[check_box_09]
        call check_mouse
        mov rdi, qword[check_box_spec_char]
        call check_mouse
        mov rdi, qword[edit_box_password_generated]
        call field_mouse
        jmp passwordgen_LBB26_1
passwordgen_LBB26_13:
        mov rdi, rbx
        call copy_to_clipboard
        jmp passwordgen_LBB26_5
passwordgen_LBB26_12:
        and dword[refills], 0
        mov byte[failed], 0
        and qword[message], 0
        call generate_and_show_password
passwordgen_LBB26_5:
        call redraw_window
        jmp passwordgen_LBB26_1
passwordgen_LBB26_11:
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
passwordgen_LCPI27_0:
        dd 15790320
        dd 14212323
        dd 2105376
        dd 2105376
_ksys_get_system_colors:
        push rbp
        mov rbp, rsp
        movaps xmm0, dqword[passwordgen_LCPI27_0]
        movups dqword[rdi + 20], xmm0
        pop rbp
        ret
_ksys_set_event_mask:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov byte[redraw], 1
        pop rbp
        ret
_ksys_wait_event:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp byte[redraw], 0
        je passwordgen_LBB29_5
        mov byte[redraw], 0
passwordgen_LBB29_2:
        push 1
passwordgen_LBB29_3:
        pop r12
passwordgen_LBB29_4:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
passwordgen_LBB29_5:
        push 15
        pop rbx
        push 3
        pop r14
        push -1
        pop r15
passwordgen_LBB29_6:
        xor r12d, r12d
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, rax
        js passwordgen_LBB29_4
        test al, 1
        jne passwordgen_LBB29_9
        call click_event
        cmp eax, -1
        je passwordgen_LBB29_6
        jmp passwordgen_LBB29_16
passwordgen_LBB29_9:
        call key_event
        mov ecx, eax
        and ecx, 32512
        cmp ecx, 7424
        jne passwordgen_LBB29_11
        xor ecx, ecx
        test ax, ax
        setns cl
        mov dword[ctrl], ecx
        jmp passwordgen_LBB29_6
passwordgen_LBB29_11:
        mov ecx, eax
        shr ecx, 8
        mov edx, ecx
        and edx, 255
        sete sil
        test ax, ax
        sets dil
        or dil, sil
        jne passwordgen_LBB29_6
        cmp edx, 28
        je passwordgen_LBB29_23
        cmp edx, 1
        jne passwordgen_LBB29_24
        mov dword[button], 1
        jmp passwordgen_LBB29_15
passwordgen_LBB29_16:
        movzx ecx, ax
        mov dword[mx], ecx
        shr eax, 16
        mov dword[my], eax
        mov edx, dword[count]
        imul rsi, rdx, 20
        xor edx, edx
        lea rdi, [buttons]
passwordgen_LBB29_17:
        cmp rsi, rdx
        je passwordgen_LBB29_21
        mov r8d, ecx
        sub r8d, dword[rdx + rdi]
        cmp r8d, dword[rdx + rdi + 8]
        jae passwordgen_LBB29_20
        mov r8d, eax
        sub r8d, dword[rdx + rdi + 4]
        cmp r8d, dword[rdx + rdi + 12]
        jb passwordgen_LBB29_22
passwordgen_LBB29_20:
        add rdx, 20
        jmp passwordgen_LBB29_17
passwordgen_LBB29_21:
        mov byte[redraw], 1
        push 6
        jmp passwordgen_LBB29_3
passwordgen_LBB29_22:
        mov eax, dword[rdx + rdi + 16]
        mov dword[button], eax
        jmp passwordgen_LBB29_15
passwordgen_LBB29_23:
        mov dword[button], 10
        jmp passwordgen_LBB29_15
passwordgen_LBB29_24:
        mov esi, dword[ctrl]
        test esi, esi
        sete dil
        cmp edx, 46
        setne r8b
        or r8b, dil
        jne passwordgen_LBB29_26
        mov dword[button], 20
passwordgen_LBB29_15:
        push 3
        jmp passwordgen_LBB29_3
passwordgen_LBB29_26:
        cmp edx, 15
        jne passwordgen_LBB29_30
        mov rax, qword[edit_box_password_len]
        cmp qword[focus], rax
        jne passwordgen_LBB29_29
        mov rax, qword[edit_box_password_generated]
passwordgen_LBB29_29:
        mov qword[focus], rax
        mov ecx, dword[rax + 60]
        mov dword[rax + 64], ecx
        jmp passwordgen_LBB29_31
passwordgen_LBB29_30:
        test esi, esi
        sete dil
        cmp edx, 30
        setne dl
        or dl, dil
        jne passwordgen_LBB29_32
passwordgen_LBB29_31:
        mov byte[select_all], 1
        jmp passwordgen_LBB29_2
passwordgen_LBB29_32:
        test esi, esi
        jne passwordgen_LBB29_2
        mov byte[key+1], al
        mov byte[key+2], cl
        mov byte[redraw], 1
        push 2
        jmp passwordgen_LBB29_3
field_mouse:
        push rbp
        mov rbp, rsp
        mov eax, dword[mx]
        sub eax, dword[rdi + 4]
        cmp eax, dword[rdi]
        jae passwordgen_LBB30_3
        mov eax, dword[my]
        sub eax, dword[rdi + 8]
        cmp eax, 23
        ja passwordgen_LBB30_3
        mov qword[focus], rdi
        mov eax, dword[rdi + 60]
        mov dword[rdi + 64], eax
        mov byte[select_all], 1
passwordgen_LBB30_3:
        pop rbp
        ret
check_mouse:
        push rbp
        mov rbp, rsp
        mov eax, dword[mx]
        movzx ecx, word[rdi + 2]
        sub eax, ecx
        mov ecx, dword[rdi + 36]
        lea ecx, [8*rcx + 21]
        cmp eax, ecx
        jae passwordgen_LBB31_3
        mov eax, dword[my]
        movzx ecx, word[rdi + 6]
        sub eax, ecx
        cmp eax, 16
        ja passwordgen_LBB31_3
        xor byte[rdi + 32], 2
passwordgen_LBB31_3:
        pop rbp
        ret
_ksys_get_key:
        push rbp
        mov rbp, rsp
        mov eax, dword[key]
        pop rbp
        ret
field_key:
        push rbp
        mov rbp, rsp
        cmp qword[focus], rdi
        jne passwordgen_LBB33_30
        mov eax, esi
        shr eax, 16
        cmp al, 79
        je passwordgen_LBB33_27
        mov ecx, 255
        and eax, ecx
        cmp eax, 75
        je passwordgen_LBB33_6
        cmp eax, 77
        je passwordgen_LBB33_7
        cmp eax, 71
        jne passwordgen_LBB33_8
        and dword[rdi + 64], 0
        jmp passwordgen_LBB33_29
passwordgen_LBB33_6:
        mov eax, dword[rdi + 64]
        cmp eax, 1
        adc eax, -1
        jmp passwordgen_LBB33_28
passwordgen_LBB33_7:
        mov eax, dword[rdi + 64]
        cmp eax, dword[rdi + 60]
        adc eax, 0
        jmp passwordgen_LBB33_28
passwordgen_LBB33_27:
        mov eax, dword[rdi + 60]
passwordgen_LBB33_28:
        mov dword[rdi + 64], eax
passwordgen_LBB33_29:
        mov byte[select_all], 0
passwordgen_LBB33_30:
        pop rbp
        ret
passwordgen_LBB33_8:
        mov eax, esi
        shr eax, 8
        and ecx, eax
        cmp ecx, 8
        sete r8b
        and esi, 16711680
        cmp esi, 5439488
        sete dl
        or dl, r8b
        je passwordgen_LBB33_9
passwordgen_LBB33_11:
        cmp byte[select_all], 1
        jne passwordgen_LBB33_13
        and qword[rdi + 60], 0
        mov rsi, qword[rdi + 40]
        mov byte[rsi], 0
passwordgen_LBB33_13:
        test dl, dl
        je passwordgen_LBB33_22
        mov edx, dword[rdi + 64]
        cmp ecx, 8
        jne passwordgen_LBB33_17
        test edx, edx
        je passwordgen_LBB33_30
        dec edx
        mov dword[rdi + 64], edx
passwordgen_LBB33_17:
        mov eax, dword[rdi + 60]
        cmp edx, eax
        jae passwordgen_LBB33_29
        mov ecx, edx
passwordgen_LBB33_19:
        mov edx, eax
        cmp rcx, rdx
        jae passwordgen_LBB33_20
        mov rax, qword[rdi + 40]
        mov dl, byte[rcx + rax + 1]
        mov byte[rcx + rax], dl
        inc rcx
        mov eax, dword[rdi + 60]
        jmp passwordgen_LBB33_19
passwordgen_LBB33_9:
        lea esi, [rcx - 127]
        cmp esi, -95
        jb passwordgen_LBB33_30
        cmp rdi, qword[edit_box_password_len]
        sete sil
        lea r8d, [rcx - 58]
        cmp r8d, -10
        setb r8b
        test sil, r8b
        jne passwordgen_LBB33_30
        jmp passwordgen_LBB33_11
passwordgen_LBB33_22:
        mov ecx, dword[rdi + 60]
        cmp rdi, qword[edit_box_password_len]
        push 3
        pop rdx
        mov esi, 253
        cmove esi, edx
        cmp ecx, esi
        jae passwordgen_LBB33_29
        lea edx, [rcx + 1]
        mov dword[rdi + 60], edx
passwordgen_LBB33_24:
        lea esi, [rcx + 1]
        mov r8d, dword[rdi + 64]
        mov rdx, qword[rdi + 40]
        cmp esi, r8d
        jbe passwordgen_LBB33_25
        mov r8d, ecx
        mov r8b, byte[rdx + r8]
        mov esi, esi
        mov byte[rdx + rsi], r8b
        dec ecx
        jmp passwordgen_LBB33_24
passwordgen_LBB33_25:
        lea ecx, [r8 + 1]
        mov dword[rdi + 64], ecx
        mov byte[rdx + r8], al
        jmp passwordgen_LBB33_29
passwordgen_LBB33_20:
        dec eax
        mov dword[rdi + 60], eax
        jmp passwordgen_LBB33_29
_ksys_get_button:
        push rbp
        mov rbp, rsp
        mov eax, dword[button]
        cmp eax, 10
        jne passwordgen_LBB34_2
        and dword[refills], 0
        mov byte[failed], 0
        and qword[message], 0
passwordgen_LBB34_2:
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
passwordgen_LBB35_1:
        cmp rdx, rcx
        je passwordgen_LBB35_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp passwordgen_LBB35_1
passwordgen_LBB35_2:
        pop rbp
        ret
        align 16
WINDOW_TITLE:
        db 80,97,115,115,119,111,114,100,71,101,110,32,118,48,46,50,0
        align 4
DRAWTEXT_FLAG_DEFAULT:
        dd 2415919104
        align 16
char_set_az:
        db 97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,0
        align 16
char_set_AZ:
        db 65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,0
char_set_09:
        db 48,49,50,51,52,53,54,55,56,57,0
char_set_spec_char:
        db 33,64,35,36,37,94,38,42,95,0
passwordgen_L_str:
        db 39,77,101,109,111,114,121,32,97,108,108,111,99,97,116,105,111,110,32,101,114,114,111,114,33,39,32,45,69,0
passwordgen_L_str_1:
        db 39,67,111,112,105,101,100,32,116,111,32,99,108,105,112,98,111,97,114,100,33,39,32,45,73,0
passwordgen_L_str_2:
        db 80,97,115,115,119,111,114,100,32,108,101,110,103,116,104,58,32,0
passwordgen_L_str_3:
        db 67,104,97,114,97,99,116,101,114,115,58,32,0
passwordgen_L_str_4:
        db 71,101,110,101,114,97,116,101,100,32,112,97,115,115,119,111,114,100,58,32,0
passwordgen_L_str_5:
        db 71,101,110,101,114,97,116,101,33,0
passwordgen_L_str_6:
        db 67,111,112,121,0
passwordgen_L_str_7:
        db 49,48,0
passwordgen_L_str_8:
        db 97,45,122,0
passwordgen_L_str_9:
        db 65,45,90,0
passwordgen_L_str_10:
        db 48,45,57,0
passwordgen_L_str_12:
        db 39,73,110,99,111,114,114,101,99,116,32,112,97,115,115,119,111,114,100,32,108,101,110,103,116,104,39,32,45,69,0
passwordgen_L_str_13:
        db 39,89,111,117,32,109,117,115,116,32,99,104,111,111,115,101,32,97,116,32,108,101,97,115,116,32,111,110,101,32,99,104,97,114,97,99,116,101,114,32,115,101,116,39,32,45,69,0
passwordgen_L_str_14:
        db 67,111,112,105,101,100,32,116,111,32,99,108,105,112,98,111,97,114,100,46,0
passwordgen_L_str_15:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,111,32,99,108,105,112,98,111,97,114,100,46,0
passwordgen_L_str_16:
        db 69,110,116,101,114,32,97,32,108,101,110,103,116,104,32,102,114,111,109,32,49,32,116,111,32,50,53,51,46,0
passwordgen_L_str_17:
        db 67,104,111,111,115,101,32,97,116,32,108,101,97,115,116,32,111,110,101,32,99,104,97,114,97,99,116,101,114,32,115,101,116,46,0
passwordgen_L_str_18:
        db 77,101,109,111,114,121,32,97,108,108,111,99,97,116,105,111,110,32,101,114,114,111,114,33,0
passwordgen_L_str_19:
        db 67,80,85,32,114,97,110,100,111,109,32,115,111,117,114,99,101,32,117,110,97,118,97,105,108,97,98,108,101,46,0
virtual at passwordgen_bss
        align 16
resulting_char_set:
        rb 75
        align 4
sys_color_table:
        rb 40
        align 8
edit_box_password_len:
        dq 0
        align 8
check_box_az:
        dq 0
        align 8
check_box_AZ:
        dq 0
        align 8
check_box_09:
        dq 0
        align 8
check_box_spec_char:
        dq 0
        align 8
edit_box_password_generated:
        dq 0
        align 16
edit_box_password_len_buf:
        rb 16
        align 16
edit_box_password_generated_buf:
        rb 256
        align 16
password_generated:
        rb 256
        align 8
used:
        rb 8
        align 8
pool:
        rb 1024
        align 4
redraw:
        rb 1
        align 4
count:
        rb 4
        align 16
buttons:
        rb 40
        align 8
message:
        rb 8
        align 4
key:
        rb 4
        align 4
button:
        rb 4
        align 4
refills:
        rb 4
        align 4
failed:
        rb 1
        align 4
ctrl:
        rb 4
        align 8
focus:
        rb 8
        align 4
select_all:
        rb 1
        align 4
mx:
        rb 4
        align 4
my:
        rb 4
        align 4
remaining:
        rb 4
        align 16
entropy:
        rb 256
        align 4
copied:
        rb 4
end virtual
