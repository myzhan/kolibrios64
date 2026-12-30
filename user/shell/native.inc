; Generated native x86-64 assembly.
shell_volume_zero:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test rdi, rdi
        je shell_LBB0_5
        mov r14, rdi
        cmp byte[rdi], 47
        jne shell_LBB0_5
        inc r14
        lea rsi, [shell_L_str]
        mov rdi, r14
        call path_name
        test eax, eax
        jne shell_LBB0_5
        lea rsi, [shell_L_str_1]
        mov rdi, r14
        call path_name
        test eax, eax
        jne shell_LBB0_5
        mov rdi, r14
        call path_device
        mov ebx, eax
        xor ebx, 1
shell_LBB0_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
path_name:
        push rbp
        mov rbp, rsp
        call path_prefix
        test rax, rax
        je shell_LBB1_1
        mov cl, byte[rax]
        test cl, cl
        je shell_LBB1_3
        xor eax, eax
        cmp cl, 47
        sete al
        jmp shell_LBB1_5
shell_LBB1_1:
        xor eax, eax
        jmp shell_LBB1_5
shell_LBB1_3:
        push 1
        pop rax
shell_LBB1_5:
        pop rbp
        ret
path_device:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [shell_L_str_77]
        call path_name
        mov cl, 1
        test eax, eax
        jne shell_LBB2_19
        lea rsi, [shell_L_str_78]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_5
        lea rsi, [shell_L_str_79]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_5
        lea rsi, [shell_L_str_80]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_5
        lea rsi, [shell_L_str_81]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        je shell_LBB2_8
shell_LBB2_5:
        mov cl, byte[rax]
        add cl, -48
        cmp cl, 9
        ja shell_LBB2_6
        mov al, byte[rax + 1]
        test al, al
        sete dl
        cmp al, 47
        sete cl
        or cl, dl
        jmp shell_LBB2_19
shell_LBB2_8:
        lea rsi, [shell_L_str_82]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_14
        lea rsi, [shell_L_str_83]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_14
        lea rsi, [shell_L_str_84]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_14
        lea rsi, [shell_L_str_85]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_14
        lea rsi, [shell_L_str_86]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        jne shell_LBB2_14
        lea rsi, [shell_L_str_87]
        mov rdi, rbx
        call path_prefix
        test rax, rax
        je shell_LBB2_6
shell_LBB2_14:
        mov dl, byte[rax]
        lea esi, [rdx - 58]
        xor ecx, ecx
        cmp sil, -10
        jb shell_LBB2_19
        inc rax
shell_LBB2_16:
        imul ecx, ecx, 10
        movzx edx, dl
        add ecx, edx
        add ecx, -48
        cmp ecx, 65535
        ja shell_LBB2_6
        mov dl, byte[rax]
        lea esi, [rdx - 48]
        inc rax
        cmp sil, 10
        jb shell_LBB2_16
        test dl, dl
        sete al
        cmp dl, 47
        sete cl
        or cl, al
        jmp shell_LBB2_19
shell_LBB2_6:
        xor ecx, ecx
shell_LBB2_19:
        movzx eax, cl
        add rsp, 8
        pop rbx
        pop rbp
        ret
shell_path:
        test rdi, rdi
        je shell_LBB3_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rsi
        call path_fits
        test eax, eax
        je shell_LBB3_26
        mov rdi, r12
        call path_fits
        test eax, eax
        je shell_LBB3_26
        cmp byte[r14 + 1], 58
        jne shell_LBB3_8
        cmp byte[r14 + 2], 47
        jne shell_LBB3_26
        mov r12, r14
        add r14, 3
        push 3
        pop r15
shell_LBB3_6:
        xor ecx, ecx
        jmp shell_LBB3_19
shell_LBB3_7:
        xor eax, eax
        ret
shell_LBB3_8:
        mov r13b, byte[r12 + 1]
        xor eax, eax
        cmp r13b, 58
        sete al
        cmp byte[r12 + 2*rax], 47
        jne shell_LBB3_26
        lea rcx, [r12 + 2*rax]
        inc rcx
        cmp byte[r14], 47
        push 3
        pop r15
        jne shell_LBB3_13
        mov al, 47
shell_LBB3_11:
        cmp al, 47
        jne shell_LBB3_16
        inc r14
        mov al, byte[r14]
        jmp shell_LBB3_11
shell_LBB3_13:
        mov rax, rcx
        cmp r13b, 58
        je shell_LBB3_19
shell_LBB3_14:
        mov r13, rax
        lea rsi, [shell_L_str_1]
        mov r12, rcx
        mov rdi, rcx
        call path_name
        test eax, eax
        je shell_LBB3_30
        mov rcx, r13
        lea rax, [r13 + 9]
        test r13, r13
        cmovne rcx, rax
        push 10
        pop r15
        lea r12, [shell_L_str_4]
        jmp shell_LBB3_19
shell_LBB3_16:
        mov qword[rbp - 48], rcx
        lea rsi, [shell_L_str]
        mov rdi, r14
        call path_name
        test eax, eax
        je shell_LBB3_28
        inc r14
        xor ecx, ecx
shell_LBB3_18:
        lea r12, [shell_L_str_3]
shell_LBB3_19:
        mov eax, r15d
        xor esi, esi
shell_LBB3_20:
        cmp rax, rsi
        je shell_LBB3_22
        mov dl, byte[r12 + rsi]
        mov byte[rbx + rsi], dl
        inc rsi
        jmp shell_LBB3_20
shell_LBB3_22:
        mov esi, r15d
        test rcx, rcx
        je shell_LBB3_24
        mov rdi, rbx
        mov esi, r15d
        mov edx, r15d
        call path_append
        mov esi, eax
        test eax, eax
        js shell_LBB3_26
shell_LBB3_24:
        mov rdi, rbx
        mov edx, r15d
        mov rcx, r14
        call path_append
        test eax, eax
        js shell_LBB3_26
        mov ecx, eax
        lea rax, [rbx + rcx]
        mov byte[rbx + rcx], 0
        jmp shell_LBB3_27
shell_LBB3_26:
        xor eax, eax
shell_LBB3_27:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB3_28:
        lea rsi, [shell_L_str_1]
        mov rdi, r14
        call path_name
        test eax, eax
        je shell_LBB3_32
        add r14, 9
        push 10
        pop r15
        lea r12, [shell_L_str_4]
        jmp shell_LBB3_6
shell_LBB3_30:
        lea rsi, [shell_L_str]
        mov rdi, r12
        call path_name
        test eax, eax
        je shell_LBB3_34
        mov rcx, r13
        lea rax, [r13 + 1]
        test r13, r13
        cmovne rcx, rax
        jmp shell_LBB3_18
shell_LBB3_32:
        mov rdi, r14
        call path_device
        test eax, eax
        je shell_LBB3_35
        lea r12, [shell_L_str_2]
        xor ecx, ecx
        push 1
        pop r15
        jmp shell_LBB3_19
shell_LBB3_34:
        lea r12, [shell_L_str_2]
        push 1
        pop r15
        mov rcx, r13
        jmp shell_LBB3_19
shell_LBB3_35:
        xor eax, eax
        cmp r13b, 58
        jne shell_LBB3_37
        cmp byte[r12], 48
        setne al
        lea rcx, [shell_L_str_2]
        cmove r12, rcx
        lea r15d, [2*rax + 1]
        jmp shell_LBB3_6
shell_LBB3_37:
        mov rcx, qword[rbp - 48]
        jmp shell_LBB3_14
path_fits:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rdi, rdi
        je shell_LBB4_6
        cmp byte[rdi], 0
        je shell_LBB4_6
        push 1
        pop rdx
        push 1
        pop rcx
shell_LBB4_3:
        cmp rdx, 4096
        je shell_LBB4_6
        cmp byte[rdi + rdx], 0
        lea rdx, [rdx + 1]
        jne shell_LBB4_3
        mov eax, ecx
shell_LBB4_6:
        pop rbp
        ret
path_append:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        movsxd rsi, edx
        push -1
        pop r8
shell_LBB5_1:
        mov r9, rcx
shell_LBB5_2:
        movzx ecx, byte[r9]
        cmp ecx, 47
        jne shell_LBB5_3
        inc r9
        jmp shell_LBB5_2
shell_LBB5_3:
        test ecx, ecx
        je shell_LBB5_19
        xor r10d, r10d
        mov r11d, ecx
shell_LBB5_5:
        test r11b, r11b
        je shell_LBB5_8
        movzx r11d, r11b
        cmp r11d, 47
        je shell_LBB5_8
        mov r11b, byte[r9 + r10 + 1]
        inc r10
        jmp shell_LBB5_5
shell_LBB5_8:
        cmp cl, 46
        jne shell_LBB5_17
        lea rcx, [r9 + r10]
        cmp r10d, 1
        je shell_LBB5_1
        cmp r10d, 2
        jne shell_LBB5_17
        cmp byte[r9 + 1], 46
        jne shell_LBB5_17
        movsxd rcx, eax
        cmp ecx, edx
        cmovge eax, edx
shell_LBB5_13:
        cmp rcx, rsi
        jle shell_LBB5_16
        cmp byte[rdi + rcx - 1], 47
        je shell_LBB5_15
        dec rcx
        jmp shell_LBB5_13
shell_LBB5_17:
        movsxd rcx, eax
        xor r11d, r11d
        cmp byte[rdi + rcx - 1], 47
        setne r11b
        lea ebx, [r10 + r11]
        mov r14d, 4096
        sub r14d, eax
        cmp ebx, r14d
        jge shell_LBB5_18
        test r11, r11
        je shell_LBB5_22
        inc eax
        mov byte[rdi + rcx], 47
        movsxd rcx, eax
shell_LBB5_22:
        lea rax, [r9 + r10]
        mov r11, r9
shell_LBB5_23:
        cmp r11, rax
        jae shell_LBB5_25
        mov bl, byte[r11]
        inc r11
        mov byte[rdi + rcx], bl
        inc rcx
        jmp shell_LBB5_23
shell_LBB5_25:
        mov eax, ecx
shell_LBB5_26:
        add r9, r10
        mov rcx, r9
        jmp shell_LBB5_1
shell_LBB5_15:
        mov eax, ecx
shell_LBB5_16:
        xor r11d, r11d
        cmp rcx, rsi
        setg r11b
        sub eax, r11d
        jmp shell_LBB5_26
shell_LBB5_18:
        mov eax, r8d
shell_LBB5_19:
        pop rbx
        pop r14
        pop rbp
        ret
shell_argument:
        push rbp
        mov rbp, rsp
shell_LBB6_1:
        movzx ecx, byte[rdi]
        cmp ecx, 9
        je shell_LBB6_19
        cmp ecx, 32
        jne shell_LBB6_3
shell_LBB6_19:
        inc rdi
        jmp shell_LBB6_1
shell_LBB6_3:
        test ecx, ecx
        jne shell_LBB6_4
        xor eax, eax
        jmp shell_LBB6_18
shell_LBB6_4:
        xor edx, edx
        cmp cl, 34
        sete dl
        lea rax, [rdi + rdx]
        add rdx, rdi
        inc rdx
        mov rdi, rax
shell_LBB6_5:
        movzx esi, byte[rdi]
        test esi, esi
        je shell_LBB6_16
        cmp cl, 34
        jne shell_LBB6_9
        cmp esi, 34
        jne shell_LBB6_8
        jmp shell_LBB6_11
shell_LBB6_9:
        cmp esi, 32
        je shell_LBB6_11
        cmp esi, 9
        je shell_LBB6_11
shell_LBB6_8:
        inc rdi
        inc rdx
        jmp shell_LBB6_5
shell_LBB6_11:
        mov byte[rdi], 0
shell_LBB6_12:
        movzx ecx, byte[rdx]
        cmp ecx, 32
        je shell_LBB6_15
        cmp ecx, 9
        jne shell_LBB6_14
shell_LBB6_15:
        inc rdx
        jmp shell_LBB6_12
shell_LBB6_14:
        mov rdi, rdx
        jmp shell_LBB6_18
shell_LBB6_16:
        xor edx, edx
        cmp cl, 34
        cmove rax, rdx
shell_LBB6_18:
        mov rdx, rdi
        pop rbp
        ret
shell_builtin:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        lea rbx, [commands]
shell_LBB7_1:
        mov rsi, qword[rbx]
        test rsi, rsi
        je shell_LBB7_2
        mov rdi, r14
        call equal
        test eax, eax
        jne shell_LBB7_3
        add rbx, 24
        jmp shell_LBB7_1
shell_LBB7_2:
        xor ebx, ebx
shell_LBB7_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
shell_LBB8_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je shell_LBB8_4
        cmp cl, dl
        jne shell_LBB8_4
        inc rax
        jmp shell_LBB8_1
shell_LBB8_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
shell_alias:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov al, byte[rdi]
        test al, al
        je shell_LBB9_5
        lea r14, [rdi + 1]
shell_LBB9_2:
        test al, al
        je shell_LBB9_8
        movzx eax, al
        cmp eax, 61
        je shell_LBB9_10
        mov al, byte[r14]
        inc r14
        jmp shell_LBB9_2
shell_LBB9_5:
        lea rbx, [shortcuts]
        xor r12d, r12d
        lea r14, [shell_L_str_5]
        lea r15, [shell_L_str_6]
shell_LBB9_6:
        mov eax, dword[shortcut_count]
        cmp r12, rax
        jae shell_LBB9_20
        mov rdi, rbx
        call print
        mov rdi, r14
        call print
        lea rdi, [rbx + 256]
        call print
        mov rdi, r15
        call print
        inc r12
        add rbx, 512
        jmp shell_LBB9_6
shell_LBB9_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB9_10:
        mov byte[r14 - 1], 0
        call trim
        mov rbx, rax
        mov rdi, r14
        call trim
        cmp byte[rbx], 0
        je shell_LBB9_8
        mov r14, rax
        cmp byte[rax], 0
        je shell_LBB9_8
        mov rdi, rbx
        call length
        cmp eax, 255
        ja shell_LBB9_8
        mov rdi, r14
        call length
        cmp eax, 256
        jb shell_LBB9_14
shell_LBB9_8:
        lea rdi, [usage]
shell_LBB9_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp print
shell_LBB9_14:
        mov rdi, rbx
        call shell_builtin
        test rax, rax
        jne shell_LBB9_16
        mov rdi, rbx
        call alias_search
        test rax, rax
        je shell_LBB9_17
shell_LBB9_16:
        lea rdi, [shell_L_str_7]
        jmp shell_LBB9_9
shell_LBB9_17:
        mov r15d, dword[shortcut_count]
        cmp r15, 256
        jne shell_LBB9_19
        lea rdi, [shell_L_str_8]
        jmp shell_LBB9_9
shell_LBB9_19:
        lea eax, [r15 + 1]
        mov dword[shortcut_count], eax
        shl r15, 9
        lea r12, [shortcuts]
        lea rdi, [r12 + r15]
        mov rsi, rbx
        call copy
        lea rdi, [r15 + r12]
        add rdi, 256
        mov rsi, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp copy
print:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_write
trim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
shell_LBB11_1:
        movzx eax, byte[rbx]
        cmp eax, 32
        je shell_LBB11_3
        cmp eax, 9
        jne shell_LBB11_4
shell_LBB11_3:
        inc rbx
        jmp shell_LBB11_1
shell_LBB11_4:
        mov rdi, rbx
        call length
        mov edx, eax
        mov rcx, rdx
shell_LBB11_5:
        sub rcx, 1
        jb shell_LBB11_9
        movzx edx, byte[rbx + rdx - 1]
        cmp edx, 32
        je shell_LBB11_8
        cmp edx, 9
        jne shell_LBB11_9
shell_LBB11_8:
        dec eax
        mov rdx, rcx
        jmp shell_LBB11_5
shell_LBB11_9:
        mov eax, eax
        mov byte[rbx + rax], 0
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
shell_LBB12_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne shell_LBB12_1
        pop rbp
        ret
alias_search:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov r15d, dword[shortcut_count]
        inc r15
        lea rsi, [shortcuts]
        xor ebx, ebx
shell_LBB13_1:
        dec r15
        je shell_LBB13_4
        lea r12, [rsi + 512]
        mov rdi, r14
        call equal
        mov rsi, r12
        test eax, eax
        je shell_LBB13_1
        add r12, -256
        mov rbx, r12
shell_LBB13_4:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
shell_LBB14_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne shell_LBB14_1
        pop rbp
        ret
shell_execute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, dword[shortcut_count]
        lea r14, [command]
        mov r13d, r15d
shell_LBB15_1:
        test r15d, r15d
        je shell_LBB15_3
        lea rdi, [saved_line]
        mov rsi, r14
        call copy
shell_LBB15_3:
        mov rdi, r14
        call shell_argument
        test rax, rax
        je shell_LBB15_21
        mov r12, rax
        movzx eax, byte[rax]
        test eax, eax
        je shell_LBB15_21
        cmp eax, 35
        je shell_LBB15_21
        mov rbx, rdx
        mov rdi, r12
        call shell_builtin
        test r15d, r15d
        je shell_LBB15_12
        test rax, rax
        jne shell_LBB15_12
        lea rdi, [saved_line]
        call trim
        mov rdi, rax
        call alias_search
        test rax, rax
        je shell_LBB15_9
        sub r13d, 1
        jb shell_LBB15_19
        mov rdi, r14
        mov rsi, rax
        call copy
        jmp shell_LBB15_1
shell_LBB15_12:
        test rax, rax
        je shell_LBB15_9
        mov rdi, qword[rax + 8]
        mov rsi, r12
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_invoke
shell_LBB15_9:
        mov rdi, r12
        xor esi, esi
        call shell_find_program
        test eax, eax
        je shell_LBB15_10
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        call run_script
        test eax, eax
        je shell_LBB15_15
shell_LBB15_21:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB15_19:
        lea rdi, [shell_L_str_9]
        jmp shell_LBB15_11
shell_LBB15_10:
        lea rdi, [shell_L_str_119]
shell_LBB15_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp print
shell_LBB15_15:
        lea rdi, [first_path]
        lea rsi, [ktcc_path]
        call compiler_name
        test eax, eax
        jne shell_LBB15_22
        lea rdi, [first_path]
        lea rsi, [ktcc_legacy]
        call compiler_name
        test eax, eax
        je shell_LBB15_17
shell_LBB15_22:
        lea rdi, [first_path]
        push 1
        pop rdx
        mov rsi, rbx
        xor ecx, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp run_child
shell_LBB15_17:
        lea rdi, [first_path]
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_proc_background
shell_history:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 10
        pop r14
        mov r15d, r14d
        sub r15d, dword[stored]
        lea r12, [history]
        lea rbx, [shell_L_str_6]
shell_LBB16_1:
        cmp r15d, 10
        je shell_LBB16_2
        mov ecx, dword[head]
        lea eax, [rcx + r15]
        xor edx, edx
        div r14d
        imul eax, eax, 10
        sub ecx, eax
        add ecx, r15d
        imul rdi, rcx, 8200
        add rdi, r12
        call print
        mov rdi, rbx
        call print
        inc r15d
        jmp shell_LBB16_1
shell_LBB16_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
shell_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, esi
        mov r14, rdi
        call shell_initial_directory
        mov dword[rbp - 72], ebx
        test ebx, ebx
        je shell_LBB17_1
        cmp byte[r14], 0
        je shell_LBB17_12
shell_LBB17_10:
        lea rbx, [command]
        mov rdi, rbx
        mov rsi, r14
        call copy
        lea rdi, [execute_line]
        xor esi, esi
        mov rdx, rbx
        call shell_invoke
        jmp shell_LBB17_25
shell_LBB17_1:
        lea rdi, [welcome]
        call print
        cmp byte[r14], 0
        je shell_LBB17_13
        lea rbx, [command]
        mov rdi, rbx
        mov rsi, r14
        call copy
        mov rdi, rbx
        call shell_argument
        mov rbx, rax
        mov rdi, rax
        call shell_volume_zero
        test eax, eax
        je shell_LBB17_10
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, rbx
        call shell_path
        test rax, rax
        je shell_LBB17_10
        mov r15, rax
        lea rbx, [first_path]
        mov rdi, rbx
        call program_exists
        test eax, eax
        je shell_LBB17_10
shell_LBB17_5:
        mov rax, r15
        cmp r15, rbx
        jbe shell_LBB17_7
        lea r15, [rax - 1]
        cmp byte[rax - 1], 47
        jne shell_LBB17_5
shell_LBB17_7:
        cmp rax, rbx
        je shell_LBB17_10
        mov byte[rax], 0
        lea rdi, [first_path]
        call shell_set_cwd
        test rax, rax
        jne shell_LBB17_10
        call shell_initial_directory
        jmp shell_LBB17_10
shell_LBB17_12:
        lea rdi, [shell_L_str_10]
        push 1
        pop rsi
shell_LBB17_24:
        call shell_script
        jmp shell_LBB17_25
shell_LBB17_13:
        lea rbx, [first_path]
        mov rdi, rbx
        call shell_exec_path
        lea rcx, [rax - 1]
        cmp rcx, 4094
        ja shell_LBB17_19
        lea rcx, [rax + rbx]
        inc rcx
        inc rax
shell_LBB17_15:
        cmp rax, 1
        je shell_LBB17_19
        lea rdi, [rcx - 1]
        dec rax
        cmp byte[rcx - 2], 47
        mov rcx, rdi
        jne shell_LBB17_15
        cmp rax, 4089
        jg shell_LBB17_19
        lea rsi, [shell_L_str_113]
        call copy
        lea rdi, [first_path]
        xor esi, esi
        call shell_script
        test eax, eax
        jne shell_LBB17_25
shell_LBB17_19:
        lea rdi, [shell_L_str_114]
        xor esi, esi
        call shell_script
        test eax, eax
        jne shell_LBB17_25
        lea rdi, [shell_L_str_115]
        xor esi, esi
        call shell_script
        test eax, eax
        jne shell_LBB17_25
        lea rdi, [shell_L_str_116]
        xor esi, esi
        call shell_script
        test eax, eax
        jne shell_LBB17_25
        lea rdi, [shell_L_str_117]
        xor esi, esi
        call shell_script
        test eax, eax
        je shell_LBB17_23
shell_LBB17_25:
        lea rbx, [shell_L_str_11]
        lea r14, [shell_L_str_12]
        lea r15, [current_path]
shell_LBB17_26:
        mov rdi, rbx
        call print
        mov rdi, r14
        cmp dword[rbp - 72], 0
        jne shell_LBB17_30
        mov rdi, r15
        call shell_volume_zero
        test eax, eax
        je shell_LBB17_29
        lea rdi, [shell_L_str_13]
        call print
shell_LBB17_29:
        mov rdi, r15
        call print
        lea rdi, [prompt_text]
shell_LBB17_30:
        call print
        mov byte[command], 0
        mov dword[rbp - 48], 0
        xor r12d, r12d
        mov dword[rbp - 60], 0
        xor eax, eax
        mov qword[rbp - 56], rax
        xor r13d, r13d
        xor edi, edi
        xor ecx, ecx
        push -1
        pop rax
        mov qword[rbp - 88], rax
shell_LBB17_31:
        mov r15d, ecx
        mov ebx, edi
        lea rdi, [rbp - 41]
        call shell_read
        cmp rax, 1
        jne shell_LBB17_110
        movzx eax, byte[rbp - 41]
        mov edx, eax
        and dl, -64
        xor ecx, ecx
        cmp dl, -128
        mov r14d, 0
        cmove r14d, r12d
        push 1
        pop rsi
        cmove esi, r13d
        test r12d, r12d
        cmove r14d, r12d
        cmove esi, r13d
        mov r12d, r14d
        mov r13d, esi
        cmp eax, 27
        sete dil
        je shell_LBB17_31
        cmp al, 91
        sete dl
        mov cl, 1
        mov r12d, r14d
        mov r13d, esi
        test bl, dl
        jne shell_LBB17_31
        test r15b, 1
        je shell_LBB17_45
        cmp eax, 65
        je shell_LBB17_36
        cmp eax, 72
        je shell_LBB17_60
        cmp eax, 67
        je shell_LBB17_39
        cmp eax, 68
        je shell_LBB17_59
        cmp eax, 70
        je shell_LBB17_61
        cmp eax, 66
        jne shell_LBB17_45
        mov al, 14
        jmp shell_LBB17_44
shell_LBB17_39:
        mov al, 6
        jmp shell_LBB17_44
shell_LBB17_61:
        mov byte[rbp - 41], 5
        mov rax, qword[rbp - 56]
        jmp shell_LBB17_80
shell_LBB17_59:
        mov al, 2
        jmp shell_LBB17_44
shell_LBB17_60:
        mov byte[rbp - 41], 1
        jmp shell_LBB17_74
shell_LBB17_36:
        mov al, 16
shell_LBB17_44:
        mov byte[rbp - 41], al
shell_LBB17_45:
        cmp al, 14
        je shell_LBB17_62
        movzx ecx, al
        cmp ecx, 16
        je shell_LBB17_62
        cmp ecx, 21
        je shell_LBB17_62
        cmp ecx, 10
        je shell_LBB17_49
        mov edx, eax
        and dl, -5
        dec dl
        cmp dl, 1
        ja shell_LBB17_82
        cmp al, 1
        je shell_LBB17_74
        mov rax, qword[rbp - 56]
        cmp ecx, 5
        je shell_LBB17_80
        mov r15d, edi
        mov ebx, esi
        cmp ecx, 2
        jne shell_LBB17_78
        mov edi, dword[rbp - 48]
        call edit_prev
        jmp shell_LBB17_79
shell_LBB17_62:
        xor ecx, ecx
        cmp al, 16
        sete cl
        mov rdx, qword[rbp - 88]
        lea r15d, [rdx + 2*rcx]
        dec r15d
        cmp al, 21
        je shell_LBB17_65
        xor ecx, ecx
        mov r12d, r14d
        mov r13d, esi
        test r15d, r15d
        js shell_LBB17_31
        mov r12d, r14d
        mov r13d, esi
        cmp r15d, dword[stored]
        jae shell_LBB17_31
shell_LBB17_65:
        mov dword[rbp - 68], edi
        xor edi, edi
        mov rsi, qword[rbp - 56]
        call edit_erase
        cmp byte[rbp - 41], 21
        push -1
        pop rax
        cmove r15d, eax
        test r15d, r15d
        js shell_LBB17_66
        mov eax, dword[head]
        sub eax, r15d
        add eax, 9
        xor edx, edx
        push 10
        pop rcx
        div ecx
        imul rsi, rdx, 8200
        lea rax, [history]
        add rsi, rax
        lea rbx, [command]
        mov rdi, rbx
        call copy
        jmp shell_LBB17_68
shell_LBB17_66:
        mov byte[command], 0
        lea rbx, [command]
shell_LBB17_68:
        mov rdi, rbx
        call length
        mov ebx, eax
        mov rdi, qword[rbp - 56]
        mov esi, eax
        call edit_prompt
        xor r13d, r13d
        xor edi, edi
        mov esi, ebx
        mov edx, ebx
        call edit_draw
        mov r12d, r14d
        mov dword[rbp - 48], ebx
        mov eax, ebx
        mov qword[rbp - 56], rax
        xor ecx, ecx
        mov eax, r15d
        mov qword[rbp - 88], rax
        mov edi, dword[rbp - 68]
        jmp shell_LBB17_31
shell_LBB17_82:
        cmp al, 127
        je shell_LBB17_85
        cmp ecx, 8
        jne shell_LBB17_88
        mov r15d, edi
        mov ebx, esi
        mov r12d, dword[rbp - 48]
        mov edi, r12d
        call edit_prev
        mov esi, r12d
        jmp shell_LBB17_86
shell_LBB17_74:
        xor eax, eax
        jmp shell_LBB17_80
shell_LBB17_85:
        mov r15d, edi
        mov ebx, esi
        mov r12d, dword[rbp - 48]
        mov edi, r12d
        call edit_next
        mov esi, eax
        mov eax, r12d
shell_LBB17_86:
        xor ecx, ecx
        mov edx, eax
        mov r12d, r14d
        mov r13d, ebx
        sub edx, esi
        mov edi, r15d
        je shell_LBB17_31
        mov dword[rbp - 68], edi
        mov edi, eax
        mov dword[rbp - 64], ebx
        mov rbx, qword[rbp - 56]
        mov r12d, eax
        mov r13d, esi
        mov esi, ebx
        mov r15d, edx
        call edit_erase
        mov edi, r12d
        lea rax, [command]
        add rdi, rax
        mov esi, r13d
        add rsi, rax
        call copy
        add r15d, ebx
        mov edi, ebx
        mov esi, r15d
        call edit_prompt
        mov edi, r12d
        mov esi, r12d
        mov edx, r15d
        call edit_draw
        mov edi, dword[rbp - 68]
        xor ecx, ecx
        mov dword[rbp - 48], r12d
        mov r12d, r14d
        mov eax, r15d
        mov qword[rbp - 56], rax
        mov r13d, dword[rbp - 64]
        jmp shell_LBB17_31
shell_LBB17_88:
        cmp al, 31
        ja shell_LBB17_90
        xor ecx, ecx
        mov r12d, r14d
        mov r13d, esi
        cmp al, 9
        jne shell_LBB17_31
shell_LBB17_90:
        test r14d, r14d
        je shell_LBB17_92
        mov edx, dword[rbp - 60]
shell_LBB17_97:
        mov r13d, edx
        mov ecx, r14d
        inc r14d
        mov byte[rbp + rcx - 76], al
        cmp r14d, edx
        jae shell_LBB17_99
        xor ecx, ecx
        mov r12d, r14d
        mov eax, r13d
        mov dword[rbp - 60], r13d
        mov r13d, esi
        jmp shell_LBB17_31
shell_LBB17_78:
        mov edi, dword[rbp - 48]
        call edit_next
shell_LBB17_79:
        mov esi, ebx
        mov edi, r15d
shell_LBB17_80:
        xor ecx, ecx
        mov r12d, r14d
        mov r13d, esi
        cmp dword[rbp - 48], eax
        je shell_LBB17_31
        mov r12d, dword[rbp - 48]
        cmova r12d, eax
        mov r13d, edi
        mov edi, r12d
        mov dword[rbp - 64], esi
        mov rbx, qword[rbp - 56]
        mov esi, ebx
        mov r15d, eax
        call edit_erase
        mov edi, r12d
        mov esi, r15d
        mov edx, ebx
        call edit_draw
        mov edi, r13d
        xor ecx, ecx
        mov dword[rbp - 48], r15d
        mov r12d, r14d
        mov r13d, dword[rbp - 64]
        jmp shell_LBB17_31
shell_LBB17_99:
        mov eax, 8199
        mov r14, qword[rbp - 56]
        sub eax, r14d
        cmp r13d, eax
        jbe shell_LBB17_101
        xor r12d, r12d
        mov eax, r13d
        mov dword[rbp - 60], r13d
        push 1
        pop r13
        xor ecx, ecx
        jmp shell_LBB17_31
shell_LBB17_92:
        test al, al
        jns shell_LBB17_94
        lea edx, [rax + 11]
        xor r12d, r12d
        push 1
        pop r13
        mov ecx, 0
        cmp dl, -51
        jb shell_LBB17_31
shell_LBB17_94:
        push 1
        pop rdx
        test al, al
        jns shell_LBB17_97
        push 2
        pop rdx
        cmp al, -32
        jb shell_LBB17_97
        cmp al, -16
        push 4
        pop rdx
        sbb edx, 0
        jmp shell_LBB17_97
shell_LBB17_101:
        mov r15d, edi
        mov ebx, esi
        mov edi, dword[rbp - 48]
        mov r12d, edi
        mov esi, r14d
        call edit_erase
        lea eax, [r14 + 1]
        lea ecx, [r14 + r13]
        lea rdi, [command]
shell_LBB17_102:
        cmp rax, r12
        jbe shell_LBB17_103
        dec rax
        mov edx, eax
        mov dl, byte[rdx + rdi]
        mov esi, ecx
        mov byte[rsi + rdi], dl
        dec ecx
        jmp shell_LBB17_102
shell_LBB17_103:
        xor eax, eax
shell_LBB17_104:
        cmp r13, rax
        je shell_LBB17_105
        mov cl, byte[rbp + rax - 76]
        lea edx, [r12 + rax]
        mov byte[rdx + rdi], cl
        inc rax
        jmp shell_LBB17_104
shell_LBB17_105:
        mov rdi, r14
        add r14d, r13d
        mov esi, r14d
        call edit_prompt
        mov esi, dword[rbp - 48]
        add esi, r13d
        mov edi, r12d
        mov dword[rbp - 48], esi
        mov edx, r14d
        call edit_draw
        xor r12d, r12d
        mov eax, r13d
        mov dword[rbp - 60], r13d
        mov eax, r14d
        mov qword[rbp - 56], rax
        mov r13d, ebx
        xor ecx, ecx
        mov edi, r15d
        jmp shell_LBB17_31
shell_LBB17_49:
        mov r12d, esi
        mov r14, qword[rbp - 56]
        mov r13d, dword[rbp - 48]
        cmp r13d, r14d
        lea r15, [current_path]
        lea rbx, [command]
        jae shell_LBB17_51
        mov edi, r13d
        mov esi, r14d
        call edit_erase
        mov edi, r13d
        mov esi, r14d
        mov edx, r14d
        call edit_draw
shell_LBB17_51:
        lea rdi, [shell_L_str_6]
        call print
        mov eax, r12d
        test r12d, r12d
        je shell_LBB17_52
        lea rdi, [long_command_error]
        call print
        jmp shell_LBB17_108
shell_LBB17_52:
        mov rax, rbx
shell_LBB17_53:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je shell_LBB17_69
        cmp ecx, 32
        jne shell_LBB17_55
shell_LBB17_69:
        inc rax
        jmp shell_LBB17_53
shell_LBB17_55:
        test ecx, ecx
        je shell_LBB17_108
        mov ebx, dword[stored]
        mov r14, rbx
        inc r14
        lea rsi, [history]
shell_LBB17_57:
        dec r14
        je shell_LBB17_70
        lea r15, [rsi + 8200]
        lea rdi, [command]
        call equal
        mov rsi, r15
        lea r15, [current_path]
        test eax, eax
        je shell_LBB17_57
        jmp shell_LBB17_108
shell_LBB17_70:
        mov r14d, dword[head]
        imul rdi, r14, 8200
        lea rax, [history]
        add rdi, rax
        lea rsi, [command]
        call copy
        lea eax, [r14 + 1]
        xor edx, edx
        push 10
        pop rcx
        div ecx
        mov dword[head], edx
        cmp ebx, 9
        ja shell_LBB17_108
        lea eax, [rbx + 1]
        mov dword[stored], eax
shell_LBB17_108:
        lea rdi, [shell_L_str_14]
        call print
        test r12d, r12d
        lea rbx, [shell_L_str_11]
        lea r14, [shell_L_str_12]
        jne shell_LBB17_26
        lea rdi, [execute_line]
        xor esi, esi
        lea rdx, [command]
        call shell_invoke
        jmp shell_LBB17_26
shell_LBB17_110:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB17_23:
        lea rdi, [shell_L_str_118]
        xor esi, esi
        jmp shell_LBB17_24
shell_initial_directory:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [current_path]
        mov esi, 4096
        mov rdi, rbx
        call shell_get_cwd
        lea rcx, [rax - 4097]
        cmp rcx, -4095
        jb shell_LBB18_3
        cmp byte[rax + rbx - 1], 0
        je shell_LBB18_2
shell_LBB18_3:
        lea rdi, [current_path]
        lea rsi, [shell_L_str_2]
        add rsp, 8
        pop rbx
        pop rbp
        jmp copy
shell_LBB18_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
shell_script:
        push rbp
        mov rbp, rsp
        xor edx, edx
        pop rbp
        jmp script_check
shell_echo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea r14, [rdi - 1]
        xor r15d, r15d
        xor eax, eax
shell_LBB20_1:
        movzx ecx, byte[rbx + r15]
        cmp ecx, 34
        je shell_LBB20_23
        test ecx, ecx
        je shell_LBB20_6
        cmp cl, 62
        jne shell_LBB20_5
        test eax, eax
        jne shell_LBB20_5
        jmp shell_LBB20_8
shell_LBB20_23:
        xor ecx, ecx
        test eax, eax
        sete cl
        mov eax, ecx
shell_LBB20_5:
        inc r15
        jmp shell_LBB20_1
shell_LBB20_6:
        test eax, eax
        jne shell_LBB20_24
        push -1
        pop r12
shell_LBB20_12:
        add r14, r15
shell_LBB20_13:
        lea rcx, [r14 + 1]
        cmp rcx, rbx
        jbe shell_LBB20_17
        movzx eax, byte[r14]
        cmp eax, 32
        je shell_LBB20_16
        cmp eax, 9
        jne shell_LBB20_17
shell_LBB20_16:
        dec r14
        dec r15
        jmp shell_LBB20_13
shell_LBB20_8:
        lea rax, [rbx + r15]
        xor ecx, ecx
        xor edx, edx
        cmp byte[rbx + r15 + 1], 62
        sete dl
        push 14
        pop r12
        cmovne r12d, ecx
        lea rdi, [rdx + rax]
        inc rdi
        call shell_argument
        test rax, rax
        je shell_LBB20_24
        cmp byte[rdx], 0
        jne shell_LBB20_24
        cmp byte[rax], 62
        je shell_LBB20_24
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, rax
        call shell_path
        test rax, rax
        jne shell_LBB20_12
shell_LBB20_24:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB20_17:
        cmp r15, 2
        jl shell_LBB20_20
        cmp byte[rbx], 34
        jne shell_LBB20_20
        xor eax, eax
        cmp byte[r14], 34
        sete al
        cmove rcx, r14
        add rbx, rax
shell_LBB20_20:
        cmp r12d, -1
        je shell_LBB20_25
        mov word[rcx], 3338
        mov edi, r12d
        sub rcx, rbx
        add rcx, 2
        lea rsi, [first_path]
        mov rdx, rbx
        call shell_mutate
        test rax, rax
        je shell_LBB20_22
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB20_25:
        sub ecx, ebx
        mov rdi, rbx
        mov esi, ecx
        call shell_write
        lea rdi, [shell_L_str_6]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp print
shell_LBB20_22:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
script_check:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1048
        mov r15d, edx
        mov ebx, esi
        call shell_open
        mov qword[rbp - 568], rax
        test rax, rax
        js shell_LBB21_7
        and qword[rbp - 560], 0
        push 1
        pop r12
        test ebx, ebx
        je shell_LBB21_8
        mov byte[classic_stop], 0
shell_LBB21_3:
        mov eax, dword[active_scripts]
        cmp eax, 6
        jb shell_LBB21_22
        lea rdi, [shell_L_str_92]
shell_LBB21_5:
        call print
shell_LBB21_6:
        mov r14d, r12d
        jmp shell_LBB21_38
shell_LBB21_7:
        xor r14d, r14d
        jmp shell_LBB21_39
shell_LBB21_8:
        lea rdi, [rbp - 568]
        call script_byte
        cmp eax, 239
        jne shell_LBB21_12
        lea rdi, [rbp - 568]
        call script_byte
        xor r14d, r14d
        cmp eax, 187
        jne shell_LBB21_38
        lea rdi, [rbp - 568]
        call script_byte
        cmp eax, 191
        jne shell_LBB21_38
        lea rdi, [rbp - 568]
        call script_byte
shell_LBB21_12:
        xor r14d, r14d
        cmp eax, 35
        jne shell_LBB21_38
        lea rdi, [rbp - 568]
        call script_byte
        test r15d, r15d
        je shell_LBB21_40
        cmp eax, 33
        jne shell_LBB21_40
        xor r15d, r15d
        lea rbx, [rbp - 568]
        mov r12d, 18433
        xor r14d, r14d
shell_LBB21_16:
        mov rdi, rbx
        call script_byte
        lea ecx, [rax + 1]
        cmp ecx, 14
        ja shell_LBB21_18
        bt r12d, ecx
        jb shell_LBB21_51
shell_LBB21_18:
        cmp eax, 32
        setl cl
        cmp eax, 9
        setne dl
        cmp eax, 127
        je shell_LBB21_38
        and cl, dl
        jne shell_LBB21_38
        cmp r15, 255
        je shell_LBB21_38
        mov byte[rbp + r15 - 1088], al
        inc r15
        jmp shell_LBB21_16
shell_LBB21_22:
        inc eax
        mov dword[active_scripts], eax
        xor r12d, r12d
        lea r14, [rbp - 568]
        lea r15, [command]
shell_LBB21_23:
        mov rdi, r14
        call script_byte
        mov r13d, eax
        lea eax, [r13 + 1]
        mov esi, r12d
        cmp eax, 14
        ja shell_LBB21_29
        mov ecx, 18433
        bt ecx, eax
        jae shell_LBB21_29
        mov byte[rsi + r15], 0
        mov rdi, r15
        call shell_utf8
        test eax, eax
        jne shell_LBB21_34
        lea rdi, [execute_line]
        xor esi, esi
        mov rdx, r15
        call shell_invoke
        cmp r13d, -1
        je shell_LBB21_33
        mov r12d, 0
        test ebx, ebx
        je shell_LBB21_23
        cmp byte[classic_stop], 0
        mov r12d, 0
        je shell_LBB21_23
        jmp shell_LBB21_33
shell_LBB21_29:
        cmp r13d, 32
        setl al
        cmp r13d, 9
        setne cl
        cmp r13d, 127
        je shell_LBB21_34
        and al, cl
        jne shell_LBB21_34
        cmp r12d, 8199
        je shell_LBB21_34
        inc r12d
        mov byte[rsi + r15], r13b
        jmp shell_LBB21_23
shell_LBB21_33:
        dec dword[active_scripts]
        jmp shell_LBB21_36
shell_LBB21_34:
        dec dword[active_scripts]
        lea rdi, [shell_L_str_93]
shell_LBB21_35:
        call print
shell_LBB21_36:
        push 1
shell_LBB21_37:
        pop r14
shell_LBB21_38:
        mov rdi, qword[rbp - 568]
        call shell_close
shell_LBB21_39:
        mov eax, r14d
        add rsp, 1048
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB21_40:
        cmp r15d, 2
        je shell_LBB21_38
        cmp eax, 83
        jne shell_LBB21_38
        lea rdi, [rbp - 568]
        call script_byte
        cmp eax, 72
        jne shell_LBB21_38
        lea rdi, [rbp - 568]
        call script_byte
        cmp eax, 83
        jne shell_LBB21_38
        lea r14, [rbp - 568]
shell_LBB21_45:
        mov rdi, r14
        call script_byte
        cmp eax, 9
        je shell_LBB21_45
        cmp eax, 32
        je shell_LBB21_45
        cmp eax, -1
        je shell_LBB21_6
        cmp eax, 10
        je shell_LBB21_3
        cmp eax, 13
        je shell_LBB21_3
        lea rdi, [shell_L_str_91]
        jmp shell_LBB21_5
shell_LBB21_51:
        mov byte[rbp + r15 - 1088], 0
        lea rdi, [rbp - 1088]
        call shell_argument
        xor r14d, r14d
        test rax, rax
        je shell_LBB21_38
        mov r15, rax
        mov rbx, rdx
        lea rsi, [shell_L_str_94]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB21_55
        mov rdi, rbx
        call shell_argument
        test rax, rax
        je shell_LBB21_38
        mov r15, rax
        mov rbx, rdx
shell_LBB21_55:
        lea rsi, [shell_L_str_23]
        mov rdi, r15
        call compiler_name
        test eax, eax
        jne shell_LBB21_60
        lea rsi, [shell_L_str_95]
        mov rdi, r15
        call equal
        test eax, eax
        jne shell_LBB21_60
        lea rsi, [shell_L_str_96]
        mov rdi, r15
        call equal
        test eax, eax
        jne shell_LBB21_60
        lea rsi, [ktcc_legacy]
        mov rdi, r15
        call compiler_name
        test eax, eax
        jne shell_LBB21_60
        lea rsi, [ktcc_path]
        mov rdi, r15
        call compiler_name
        test eax, eax
        je shell_LBB21_38
shell_LBB21_60:
        mov rdi, rbx
        call shell_argument
        test rax, rax
        je shell_LBB21_99
        mov r14, rdx
        lea rsi, [shell_L_str_97]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB21_99
        xor ecx, ecx
        lea r15, [rbp - 832]
        mov r12, 4398047036549
        mov rbx, r14
shell_LBB21_63:
        mov sil, byte[rbx]
        test sil, sil
        je shell_LBB21_98
        xor eax, eax
        xor edx, edx
shell_LBB21_65:
        mov edi, eax
        test sil, sil
        je shell_LBB21_74
        test edx, edx
        je shell_LBB21_68
        cmp sil, 34
        jne shell_LBB21_71
        jmp shell_LBB21_72
shell_LBB21_68:
        cmp sil, 34
        je shell_LBB21_72
        movzx r8d, sil
        cmp r8d, 9
        je shell_LBB21_74
        cmp r8d, 32
        je shell_LBB21_74
shell_LBB21_71:
        inc eax
        mov byte[rbp + rdi - 832], sil
        jmp shell_LBB21_73
shell_LBB21_72:
        xor edx, 1
shell_LBB21_73:
        mov sil, byte[rbx + 1]
        inc rbx
        jmp shell_LBB21_65
shell_LBB21_74:
        mov byte[rbp + rdi - 832], 0
shell_LBB21_75:
        movzx esi, byte[rbx]
        cmp esi, 32
        je shell_LBB21_77
        cmp esi, 9
        jne shell_LBB21_78
shell_LBB21_77:
        inc rbx
        jmp shell_LBB21_75
shell_LBB21_78:
        test edx, edx
        jne shell_LBB21_99
        test eax, eax
        je shell_LBB21_99
        mov al, byte[rbp - 832]
        cmp al, 64
        je shell_LBB21_99
        test ecx, ecx
        je shell_LBB21_83
shell_LBB21_82:
        xor ecx, ecx
        jmp shell_LBB21_63
shell_LBB21_83:
        cmp al, 45
        jne shell_LBB21_99
        mov r13b, byte[rbp - 831]
        test r13b, r13b
        je shell_LBB21_99
        movzx eax, r13b
        add eax, -66
        cmp eax, 42
        ja shell_LBB21_88
        bt r12, rax
        jae shell_LBB21_88
        xor ecx, ecx
        cmp byte[rbp - 830], 0
        sete cl
        jmp shell_LBB21_63
shell_LBB21_88:
        mov rdi, r15
        lea rsi, [shell_L_str_99]
        call equal
        push 1
        pop rcx
        test eax, eax
        jne shell_LBB21_63
        mov rdi, r15
        lea rsi, [shell_L_str_100]
        call equal
        push 1
        pop rcx
        test eax, eax
        jne shell_LBB21_63
        mov rdi, r15
        lea rsi, [shell_L_str_101]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_102]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_103]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_104]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_105]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_106]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov rdi, r15
        lea rsi, [shell_L_str_107]
        call equal
        test eax, eax
        jne shell_LBB21_82
        mov ecx, 0
        cmp r13b, 79
        je shell_LBB21_63
        jmp shell_LBB21_99
shell_LBB21_98:
        test ecx, ecx
        je shell_LBB21_100
shell_LBB21_99:
        lea rdi, [shell_L_str_98]
        jmp shell_LBB21_35
shell_LBB21_100:
        lea rdi, [compiler_flags]
        mov rsi, r14
        call copy
        push 2
        jmp shell_LBB21_37
shell_proc_background:
        push rbp
        mov rbp, rsp
        call shell_proc_spawn
        test rax, rax
        js shell_LBB22_1
        mov qword[proc_last_pid], rax
        lea rdi, [shell_L_str_15]
        mov rsi, rax
        pop rbp
        jmp proc_message
shell_LBB22_1:
        pop rbp
        jmp shell_error
proc_message:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        call print
        mov rdi, rbx
        call proc_decimal
        lea rdi, [shell_L_str_6]
        add rsp, 8
        pop rbx
        pop rbp
        jmp print
shell_proc_kill:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call shell_argument
        test rax, rax
        je shell_LBB24_7
        cmp byte[rdx], 0
        je shell_LBB24_2
shell_LBB24_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_usage
shell_LBB24_2:
        mov rbx, rax
        lea rsi, [shell_L_str_16]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB24_3
        xor edi, edi
        add rsp, 8
        pop rbx
        pop rbp
        jmp proc_terminate_matches
shell_LBB24_3:
        push -1
        pop rsi
        lea rdx, [rbp - 16]
        mov rdi, rbx
        call proc_number
        test eax, eax
        je shell_LBB24_7
        mov rdi, qword[rbp - 16]
        test rdi, rdi
        je shell_LBB24_7
        call shell_proc_terminate
        add rsp, 8
        test rax, rax
        js shell_LBB24_9
        pop rbx
        pop rbp
        ret
shell_LBB24_9:
        pop rbx
        pop rbp
        jmp shell_error
proc_terminate_matches:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rdi, [proc_rows]
        lea rsi, [rbp - 64]
        call proc_snapshot
        test eax, eax
        js shell_LBB25_1
        mov r15d, eax
        xor r14d, r14d
        test rbx, rbx
        je shell_LBB25_4
        xor eax, eax
        jmp shell_LBB25_5
shell_LBB25_1:
        call shell_error
        jmp shell_LBB25_10
shell_LBB25_4:
        call shell_proc_self
shell_LBB25_5:
        mov qword[rbp - 48], rax
        mov r13d, r15d
        lea r15, [proc_rows+8]
shell_LBB25_6:
        sub r13, 1
        jb shell_LBB25_7
        mov r12, qword[r15 - 8]
        test rbx, rbx
        je shell_LBB25_13
        mov rdi, rbx
        mov rsi, r15
        call proc_matches
        test eax, eax
        jne shell_LBB25_14
        jmp shell_LBB25_18
shell_LBB25_13:
        cmp r12, qword[rbp - 48]
        je shell_LBB25_18
shell_LBB25_14:
        mov rdi, r12
        call shell_proc_terminate
        push 1
        pop rcx
        mov r14d, ecx
        test rbx, rbx
        je shell_LBB25_18
        lea rdi, [shell_L_str_108]
        test rax, rax
        js shell_LBB25_17
        lea rdi, [shell_L_str_109]
shell_LBB25_17:
        mov rsi, r12
        call proc_message
        push 1
        pop rax
        mov r14d, eax
shell_LBB25_18:
        add r15, 64
        jmp shell_LBB25_6
shell_LBB25_7:
        test rbx, rbx
        je shell_LBB25_10
        test r14d, r14d
        jne shell_LBB25_10
        lea rdi, [shell_L_str_110]
        call print
shell_LBB25_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
proc_number:
        xor eax, eax
        test rdi, rdi
        je shell_LBB26_10
        mov r9b, byte[rdi]
        test r9b, r9b
        je shell_LBB26_10
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        push 10
        pop r8
        mov rax, rsi
        xor edx, edx
        div r8
        mov rsi, rax
        xor eax, eax
        inc rdi
        xor r8d, r8d
shell_LBB26_3:
        movsx r9d, r9b
        add r9d, -48
        cmp r9d, 9
        ja shell_LBB26_9
        cmp r8, rsi
        ja shell_LBB26_9
        mov r9d, r9d
        jne shell_LBB26_7
        cmp rdx, r9
        jb shell_LBB26_9
shell_LBB26_7:
        imul r8, r8, 10
        add r8, r9
        mov r9b, byte[rdi]
        inc rdi
        test r9b, r9b
        jne shell_LBB26_3
        mov qword[rcx], r8
        push 1
        pop rax
shell_LBB26_9:
        pop rbp
shell_LBB26_10:
        ret
shell_proc_pkill:
        push rbp
        mov rbp, rsp
        call shell_argument
        test rax, rax
        je shell_LBB27_3
        cmp byte[rax], 0
        je shell_LBB27_3
        cmp byte[rdx], 0
        je shell_LBB27_4
shell_LBB27_3:
        pop rbp
        jmp shell_usage
shell_LBB27_4:
        mov rdi, rax
        pop rbp
        jmp proc_terminate_matches
shell_proc_waitfor:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov rbx, qword[proc_last_pid]
        mov qword[rbp - 40], rbx
        cmp byte[rdi], 0
        je shell_LBB28_4
        call shell_argument
        cmp byte[rdx], 0
        jne shell_LBB28_17
        push -1
        pop rsi
        lea rdx, [rbp - 40]
        mov rdi, rax
        call proc_number
        test eax, eax
        je shell_LBB28_17
        mov rbx, qword[rbp - 40]
shell_LBB28_4:
        test rbx, rbx
        je shell_LBB28_17
        call shell_proc_self
        cmp rbx, rax
        jne shell_LBB28_6
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB28_17:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB28_6:
        lea rdi, [shell_L_str_17]
        mov rsi, rbx
        call proc_message
        lea r14, [proc_rows]
        lea r15, [rbp - 56]
        push 10
        pop r12
shell_LBB28_7:
        mov rdi, r14
        mov rsi, r15
        call proc_snapshot
        test eax, eax
        js shell_LBB28_14
        mov ecx, eax
        mov rax, r14
        mov rdx, rcx
shell_LBB28_9:
        sub rdx, 1
        jb shell_LBB28_15
        cmp qword[rax], rbx
        je shell_LBB28_12
        add rax, 64
        mov rcx, rdx
        jmp shell_LBB28_9
shell_LBB28_12:
        test ecx, ecx
        je shell_LBB28_15
        mov rdi, r12
        call shell_proc_pause
        test rax, rax
        jns shell_LBB28_7
shell_LBB28_14:
        call shell_error
        jmp shell_LBB28_16
shell_LBB28_15:
        mov rdi, rbx
        call shell_proc_reap
shell_LBB28_16:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
proc_snapshot:
        push rbp
        mov rbp, rsp
        mov rdx, rsi
        mov esi, 704
        call shell_proc_snapshot
        cmp rax, 12
        push -1
        pop rcx
        cmovae eax, ecx
        pop rbp
        ret
shell_proc_sleep:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call shell_argument
        cmp byte[rdx], 0
        je shell_LBB30_1
shell_LBB30_4:
        add rsp, 16
        pop rbp
        jmp shell_usage
shell_LBB30_1:
        lea rdx, [rbp - 8]
        mov esi, 2147483647
        mov rdi, rax
        call proc_number
        test eax, eax
        je shell_LBB30_4
        mov rdi, qword[rbp - 8]
        call shell_proc_pause
        add rsp, 16
        test rax, rax
        js shell_LBB30_5
        pop rbp
        ret
shell_LBB30_5:
        pop rbp
        jmp shell_error
shell_proc_ps:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rdi
        call shell_argument
        cmp byte[rdx], 0
        jne shell_LBB31_30
        mov r13, rax
        cmp byte[r14], 0
        je shell_LBB31_3
        test r13, r13
        jne shell_LBB31_3
shell_LBB31_30:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB31_3:
        test r13, r13
        je shell_LBB31_4
        lea rdi, [proc_before]
        lea rsi, [rbp - 112]
        call proc_snapshot
        test eax, eax
        js shell_LBB31_28
        mov r15d, eax
        push 10
        pop rdi
        call shell_proc_pause
        test rax, rax
        jns shell_LBB31_7
        jmp shell_LBB31_28
shell_LBB31_4:
        xor r15d, r15d
shell_LBB31_7:
        lea rdi, [proc_rows]
        lea rsi, [rbp - 96]
        call proc_snapshot
        test eax, eax
        js shell_LBB31_28
        mov r12d, eax
        test r13, r13
        je shell_LBB31_9
        mov rax, qword[rbp - 88]
        cmp rax, qword[rbp - 104]
        jne shell_LBB31_9
        mov rcx, qword[rbp - 96]
        sub rcx, qword[rbp - 112]
        jbe shell_LBB31_9
        imul rcx, rax
        mov qword[rbp - 48], rcx
        jmp shell_LBB31_13
shell_LBB31_28:
        call shell_error
shell_LBB31_29:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB31_9:
        xor eax, eax
        mov qword[rbp - 48], rax
shell_LBB31_13:
        lea rdi, [shell_L_str_18]
        call print
        mov eax, r15d
        mov ecx, r12d
        mov qword[rbp - 72], rcx
        mov r12, rax
        shl r12, 6
        add r12, 64
        xor ebx, ebx
        lea r15, [proc_rows]
        mov qword[rbp - 64], r13
        mov qword[rbp - 56], r12
shell_LBB31_14:
        cmp rbx, qword[rbp - 72]
        je shell_LBB31_29
        mov qword[rbp - 80], rbx
        shl rbx, 6
        test r13, r13
        je shell_LBB31_17
        lea rsi, [rbx + r15]
        add rsi, 8
        mov rdi, r13
        call proc_matches
        test eax, eax
        je shell_LBB31_27
shell_LBB31_17:
        lea r14, [r15 + rbx]
        mov rdi, qword[r14]
        call proc_decimal
        mov r12d, eax
        mov edi, eax
        push 10
        pop rsi
        call proc_pad
        lea r13, [rbx + r15]
        add r13, 8
        mov rdi, r13
        call print
        lea r15d, [r12 + 1]
        cmp r12d, 10
        mov r12, qword[rbp - 56]
        push 10
        pop rax
        cmovb r15d, eax
        mov rdi, r13
        call length
        add r15d, eax
        mov edi, r15d
        lea r15, [proc_rows]
        push 44
        pop rsi
        call proc_pad
        mov rdi, qword[r13 + 40]
        mov r13, qword[rbp - 64]
        call proc_decimal
        lea rdi, [shell_L_str_6]
        call print
        test r13, r13
        je shell_LBB31_27
        mov rax, qword[r14]
        mov qword[proc_last_pid], rax
        lea rdi, [shell_L_str_19]
        call print
        mov rsi, qword[rbp - 48]
        test rsi, rsi
        je shell_LBB31_19
        xor ecx, ecx
        lea rdi, [proc_before]
shell_LBB31_21:
        lea rax, [rcx + 64]
        cmp r12, rax
        je shell_LBB31_19
        mov rdx, qword[rcx + rdi]
        mov rcx, rax
        cmp rdx, qword[r14]
        jne shell_LBB31_21
        mov rcx, qword[rbx + r15 + 56]
        sub rcx, qword[rax + rdi - 8]
        jae shell_LBB31_24
shell_LBB31_19:
        xor eax, eax
shell_LBB31_26:
        add rbx, r15
        add rbx, 48
        mov edi, eax
        call proc_decimal
        lea rdi, [shell_L_str_20]
        call print
        mov rdi, qword[rbx]
        shl rdi, 10
        call proc_decimal
        lea rdi, [shell_L_str_6]
        call print
shell_LBB31_27:
        mov rbx, qword[rbp - 80]
        inc rbx
        jmp shell_LBB31_14
shell_LBB31_24:
        push 100
        pop rax
        cmp rcx, rsi
        jae shell_LBB31_26
        imul rax, rcx, 100
        xor edx, edx
        div rsi
        jmp shell_LBB31_26
proc_matches:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
shell_LBB32_1:
        mov r8b, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test r8b, r8b
        je shell_LBB32_6
        cmp r8b, dl
        je shell_LBB32_5
        or r8b, 32
        lea r9d, [r8 - 97]
        cmp r9b, 25
        ja shell_LBB32_7
        or dl, 32
        cmp r8b, dl
        jne shell_LBB32_7
shell_LBB32_5:
        inc rcx
        jmp shell_LBB32_1
shell_LBB32_6:
        xor eax, eax
        test dl, dl
        sete al
shell_LBB32_7:
        pop rbp
        ret
proc_decimal:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rcx, rdi
        lea rdi, [rbp - 12]
        xor esi, esi
        push 10
        pop r8
shell_LBB33_1:
        mov rax, rcx
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rsi - 13], dl
        dec rsi
        cmp rcx, 9
        mov rcx, rax
        ja shell_LBB33_1
        mov ebx, esi
        neg ebx
        add rdi, rsi
        mov esi, ebx
        call shell_write
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop rbp
        ret
proc_pad:
        push rbp
        mov rbp, rsp
        sub esi, edi
        push 1
        pop rax
        cmovbe esi, eax
        lea rdi, [proc_pad.spaces]
        pop rbp
        jmp shell_write
shell_list_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 48], esi
        call shell_open
        mov qword[rbp - 56], rax
        test rax, rax
        js shell_LBB35_46
        xorps xmm0, xmm0
        lea rax, [rbp - 96]
        movaps dqword[rax + 16], xmm0
        movaps dqword[rax], xmm0
        mov al, 1
        lea r13, [list_records]
shell_LBB35_2:
        test al, 1
        je shell_LBB35_45
        mov edx, 16384
        mov rdi, qword[rbp - 56]
        mov rsi, r13
        call shell_readdir
        test rax, rax
        je shell_LBB35_44
        mov r10, rax
        cmp rax, 16384
        ja shell_LBB35_45
        mov eax, r10d
        and eax, 1023
        jne shell_LBB35_45
        shr r10, 10
        lea r11, [list_records+24]
        lea r12, [list_records+16]
        lea r15, [list_records+32]
        xor r14d, r14d
        mov qword[rbp - 104], r10
shell_LBB35_7:
        cmp r14, r10
        sete al
        je shell_LBB35_2
        mov rcx, r14
        shl rcx, 10
        lea rdx, [rcx + r13]
        lea rbx, [rcx + r13]
        add rbx, 32
        cmp byte[rbx], 0
        je shell_LBB35_14
        xor ecx, ecx
shell_LBB35_10:
        cmp rcx, 984
        je shell_LBB35_11
        cmp byte[r15 + rcx], 0
        je shell_LBB35_27
        inc rcx
        jmp shell_LBB35_10
shell_LBB35_14:
        xor esi, esi
        xor ecx, ecx
shell_LBB35_15:
        mov edi, ecx
        cmp rsi, 8
        je shell_LBB35_18
        movzx r8d, byte[r12 + rsi]
        cmp r8d, 32
        je shell_LBB35_25
        test r8d, r8d
        je shell_LBB35_18
        inc ecx
        mov byte[rbx + rdi], r8b
shell_LBB35_25:
        inc rsi
        jmp shell_LBB35_15
shell_LBB35_18:
        test ecx, ecx
        je shell_LBB35_2
        movzx esi, byte[rdx + 24]
        test sil, -33
        je shell_LBB35_27
        mov byte[rbx + rdi], 46
        lea edi, [rcx + 1]
        xor esi, esi
shell_LBB35_21:
        cmp rsi, 3
        je shell_LBB35_26
        movzx r8d, byte[r11 + rsi]
        test r8b, -33
        je shell_LBB35_26
        lea r9, [rdi + rsi]
        mov r9d, r9d
        mov byte[rbx + r9], r8b
        inc rsi
        jmp shell_LBB35_21
shell_LBB35_26:
        add ecx, esi
        inc ecx
shell_LBB35_27:
        test byte[rdx], 24
        mov qword[rbp - 120], r14
        je shell_LBB35_29
        mov edx, ecx
        inc ecx
        mov byte[rbx + rdx], 47
shell_LBB35_29:
        mov r14d, ecx
        mov byte[rbx + r14], 0
        test ecx, ecx
        je shell_LBB35_2
        mov qword[rbp - 112], r11
        cmp dword[rbp - 48], 0
        jne shell_LBB35_41
        mov rdi, rbx
        mov esi, r14d
        call list_width
        lea ecx, [r14 - 1]
        xor edx, edx
        cmp byte[rbx + rcx], 47
        sete dl
        neg edx
        add eax, edx
        add eax, 2
        cmp eax, 37
        jbe shell_LBB35_32
shell_LBB35_40:
        lea rdi, [rbp - 96]
        push 1
        pop r13
        mov esi, r13d
        call list_drain
        mov dword[rbp - 48], r13d
shell_LBB35_41:
        lea r13, [rbp - 96]
        mov rdi, r13
        mov rsi, rbx
        mov edx, r14d
        call list_put
        mov rdi, r13
        lea rsi, [shell_L_str_6]
        push 1
        pop rdx
        call list_put
        mov r10, qword[rbp - 104]
        mov r11, qword[rbp - 112]
shell_LBB35_43:
        mov r14, qword[rbp - 120]
        inc r14
        mov eax, 1024
        add r15, rax
        add r12, rax
        add r11, rax
        lea r13, [list_records]
        jmp shell_LBB35_7
shell_LBB35_32:
        mov ecx, dword[rbp - 72]
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 72], ecx
        mov r13, qword[rbp - 88]
        mov rax, qword[rbp - 80]
        mov rcx, rax
        sub rcx, r13
        cmp rcx, r14
        jbe shell_LBB35_34
        mov rax, qword[rbp - 96]
        jmp shell_LBB35_37
shell_LBB35_34:
        lea rdx, [rax + rax]
        test rax, rax
        mov ecx, 4096
        cmove rdx, rcx
        cmp rdx, rax
        jbe shell_LBB35_40
        mov rdi, qword[rbp - 96]
        mov qword[rbp - 48], rdx
        mov rsi, qword[rbp - 48]
        call shell_list_resize
        mov rcx, qword[rbp - 48]
        test rax, rax
        jle shell_LBB35_40
        mov qword[rbp - 96], rax
        mov qword[rbp - 80], rcx
shell_LBB35_37:
        inc r14d
        xor ecx, ecx
        mov r10, qword[rbp - 104]
        mov r11, qword[rbp - 112]
shell_LBB35_38:
        cmp r14, rcx
        je shell_LBB35_42
        mov dl, byte[r15 + rcx]
        mov byte[rax + r13], dl
        inc r13
        inc rcx
        jmp shell_LBB35_38
shell_LBB35_42:
        mov qword[rbp - 88], r13
        mov dword[rbp - 48], 0
        jmp shell_LBB35_43
shell_LBB35_11:
        xor eax, eax
        jmp shell_LBB35_2
shell_LBB35_45:
        mov rdi, qword[rbp - 56]
        call shell_close
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        call list_drain
        mov rdi, rbx
        call list_flush
shell_LBB35_46:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB35_44:
        mov rdi, qword[rbp - 56]
        call shell_close
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        call list_drain
        mov rdi, rbx
        call list_flush
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
list_drain:
        cmp qword[rdi], 0
        je shell_LBB36_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        test esi, esi
        mov dword[rbp - 48], esi
        je shell_LBB36_3
        push 1
        pop rax
        jmp shell_LBB36_4
shell_LBB36_3:
        push 74
        pop rax
        xor edx, edx
        div dword[rbx + 24]
shell_LBB36_4:
        mov dword[rbp - 44], eax
        xor r14d, r14d
shell_LBB36_5:
        xor r15d, r15d
shell_LBB36_6:
        mov r12, qword[rbx]
        cmp r14, qword[rbx + 8]
        jae shell_LBB36_7
        add r12, r14
        mov rdi, r12
        call length
        mov r13d, eax
        cmp dword[rbp - 48], 0
        jne shell_LBB36_12
        lea eax, [r13 - 1]
        cmp byte[r12 + rax], 47
        jne shell_LBB36_12
        mov rdi, rbx
        lea rsi, [shell_L_str_111]
        push 7
        pop rdx
        call list_put
        mov rdi, rbx
        mov rsi, r12
        mov edx, r13d
        call list_put
        mov rdi, rbx
        lea rsi, [shell_L_str_112]
        push 4
        pop rdx
        jmp shell_LBB36_13
shell_LBB36_12:
        mov rdi, rbx
        mov rsi, r12
        mov edx, r13d
shell_LBB36_13:
        call list_put
        mov eax, r13d
        inc eax
        add r14, rax
        inc r15d
        cmp r15d, dword[rbp - 44]
        je shell_LBB36_15
        cmp r14, qword[rbx + 8]
        je shell_LBB36_15
        mov eax, dword[rbx + 24]
        mov rdi, r12
        mov esi, r13d
        mov r13d, eax
        call list_width
        mov r12d, eax
        mov eax, r13d
        sub eax, r12d
        add eax, dword[rbx + 28]
        cmp eax, 1025
        jb shell_LBB36_18
        mov rdi, rbx
        call list_flush
shell_LBB36_18:
        sub r12d, r13d
        lea rdx, [list_output]
shell_LBB36_19:
        test r12d, r12d
        je shell_LBB36_6
        mov eax, dword[rbx + 28]
        lea ecx, [rax + 1]
        mov dword[rbx + 28], ecx
        mov byte[rax + rdx], 32
        inc r12d
        jmp shell_LBB36_19
shell_LBB36_15:
        mov rdi, rbx
        lea rsi, [shell_L_str_6]
        push 1
        pop rdx
        call list_put
        jmp shell_LBB36_5
shell_LBB36_7:
        mov rdi, r12
        xor esi, esi
        call shell_list_resize
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
shell_LBB36_8:
        ret
list_put:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov rbx, rsi
        mov r14, rdi
        mov eax, dword[rdi + 28]
        add eax, edx
        cmp eax, 1025
        jb shell_LBB37_2
        mov rdi, r14
        call list_flush
shell_LBB37_2:
        mov eax, r15d
        xor ecx, ecx
        lea rdx, [list_output]
shell_LBB37_3:
        cmp rax, rcx
        je shell_LBB37_4
        mov sil, byte[rbx + rcx]
        mov edi, dword[r14 + 28]
        lea r8d, [rdi + 1]
        mov dword[r14 + 28], r8d
        mov byte[rdi + rdx], sil
        inc rcx
        jmp shell_LBB37_3
shell_LBB37_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
list_flush:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov esi, dword[rdi + 28]
        test esi, esi
        je shell_LBB38_2
        lea rdi, [list_output]
        call shell_write
shell_LBB38_2:
        and dword[rbx + 28], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
shell_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
shell_LBB39_1:
        movzx eax, byte[r14]
        cmp eax, 9
        je shell_LBB39_4
        cmp eax, 32
        jne shell_LBB39_3
shell_LBB39_4:
        inc r14
        jmp shell_LBB39_1
shell_LBB39_3:
        xor ebx, ebx
        mov r13b, 1
        lea r15, [shell_L_str_21]
shell_LBB39_6:
        test al, al
        je shell_LBB39_15
        mov rdi, r14
        call shell_argument
        test rax, rax
        je shell_LBB39_16
        mov r12, rax
        cmp byte[rax], 0
        je shell_LBB39_16
        mov r14, rdx
        test r13b, 1
        je shell_LBB39_11
        mov rdi, r12
        mov rsi, r15
        call equal
        test eax, eax
        je shell_LBB39_11
        mov al, byte[r14]
        xor r13d, r13d
        push 1
        pop rbx
        jmp shell_LBB39_6
shell_LBB39_11:
        cmp byte[r14], 0
        je shell_LBB39_12
shell_LBB39_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB39_15:
        lea rdi, [current_path]
        jmp shell_LBB39_14
shell_LBB39_12:
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, r12
        call shell_path
        test rax, rax
        je shell_LBB39_16
        lea rdi, [first_path]
shell_LBB39_14:
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_list_path
shell_find_program:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov r15, rdi
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, r15
        call shell_path
        test rax, rax
        je shell_LBB40_22
        lea rdi, [first_path]
        call program_exists
        push 1
        pop rbx
        test eax, eax
        jne shell_LBB40_23
        cmp byte[r15], 47
        je shell_LBB40_22
        cmp byte[r15 + 1], 58
        jne shell_LBB40_4
shell_LBB40_22:
        xor ebx, ebx
shell_LBB40_23:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB40_4:
        lea rdi, [first_path]
        lea rdx, [shell_L_str_22]
        mov rsi, r15
        call shell_path
        test rax, rax
        je shell_LBB40_6
        lea rdi, [first_path]
        call program_exists
        test eax, eax
        jne shell_LBB40_23
shell_LBB40_6:
        mov rax, r15
shell_LBB40_7:
        movzx ecx, byte[rax]
        test ecx, ecx
        je shell_LBB40_11
        cmp ecx, 47
        je shell_LBB40_22
        cmp ecx, 58
        je shell_LBB40_22
        inc rax
        jmp shell_LBB40_7
shell_LBB40_11:
        test r14d, r14d
        je shell_LBB40_12
shell_LBB40_15:
        lea rdi, [first_path]
        lea rdx, [shell_L_str_24]
        mov rsi, r15
        call shell_path
        test rax, rax
        je shell_LBB40_17
        lea rdi, [first_path]
        call program_exists
        test eax, eax
        jne shell_LBB40_23
shell_LBB40_17:
        lea rdi, [first_path]
        lea rdx, [shell_L_str_25]
        mov rsi, r15
        call shell_path
        test rax, rax
        je shell_LBB40_22
        mov r15, rax
        lea r12, [first_path]
        mov rdi, r12
        call program_exists
        test eax, eax
        jne shell_LBB40_23
        test r14d, r14d
        je shell_LBB40_22
        mov rax, r15
        sub rax, r12
        mov ebx, 0
        cmp rax, 4091
        jg shell_LBB40_23
        lea rsi, [shell_L_str_26]
        mov rdi, r15
        call copy
        lea rdi, [first_path]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp program_exists
shell_LBB40_12:
        lea rsi, [shell_L_str_23]
        mov rdi, r15
        call compiler_name
        test eax, eax
        je shell_LBB40_15
        call installed_compiler
        test rax, rax
        je shell_LBB40_15
        lea rdi, [first_path]
        mov rsi, rax
        call copy
        jmp shell_LBB40_23
program_exists:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        lea rbx, [rbp - 80]
        mov rsi, rbx
        call shell_stat
        mov rdx, qword[rbx + 8]
        and edx, 16
        xor ecx, ecx
        or rdx, rax
        sete cl
        mov eax, ecx
        add rsp, 72
        pop rbx
        pop rbp
        ret
compiler_name:
        push rbp
        mov rbp, rsp
        call path_prefix
        test rax, rax
        je shell_LBB42_1
        mov rcx, rax
        xor eax, eax
        cmp byte[rcx], 0
        sete al
        jmp shell_LBB42_3
shell_LBB42_1:
        xor eax, eax
shell_LBB42_3:
        pop rbp
        ret
installed_compiler:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rbx, [ktcc_path]
        mov rdi, rbx
        call program_exists
        test eax, eax
        jne shell_LBB43_2
        lea r14, [ktcc_legacy]
        mov rdi, r14
        call program_exists
        xor ebx, ebx
        test eax, eax
        cmovne rbx, r14
shell_LBB43_2:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
shell_run:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call shell_argument
        test rax, rax
        je shell_LBB44_10
        mov r12, rax
        mov rbx, rdx
        lea rsi, [shell_L_str_27]
        mov rdi, rax
        call equal
        mov r14d, eax
        lea rsi, [shell_L_str_28]
        mov rdi, r12
        call equal
        mov r15d, eax
        mov eax, r14d
        or eax, r15d
        je shell_LBB44_4
        mov rdi, rbx
        call shell_argument
        test rax, rax
        je shell_LBB44_10
        mov r12, rax
        mov rbx, rdx
shell_LBB44_4:
        cmp byte[r12], 0
        je shell_LBB44_10
        mov rdi, r12
        xor esi, esi
        call shell_find_program
        test eax, eax
        je shell_LBB44_11
        mov rdi, rbx
        mov esi, r14d
        mov edx, r15d
        call run_script
        test eax, eax
        je shell_LBB44_7
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB44_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB44_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB44_7:
        lea rdi, [first_path]
        mov rsi, rbx
        test r15d, r15d
        je shell_LBB44_8
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_proc_background
shell_LBB44_8:
        mov edx, r14d
        xor ecx, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp run_child
run_script:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edx
        mov r14, rdi
        xor edx, edx
        or esi, ebx
        setne dl
        inc edx
        lea rdi, [first_path]
        xor esi, esi
        call script_check
        mov r15d, eax
        cmp eax, 2
        jne shell_LBB45_7
        call installed_compiler
        test rax, rax
        je shell_LBB45_4
        mov qword[rbp - 48], rax
        lea r13, [first_path]
        mov rdi, r13
        call length
        mov r15d, eax
        lea rdi, [compiler_flags]
        call length
        mov r12d, eax
        lea eax, [r12 + 7]
        test r12d, r12d
        mov rdi, r14
        push 6
        pop r14
        cmovne r14d, eax
        mov qword[rbp - 56], rdi
        call length
        add eax, r15d
        add eax, r14d
        add eax, -4094
        cmp eax, -4097
        jae shell_LBB45_8
        lea rdi, [long_command_error]
        jmp shell_LBB45_5
shell_LBB45_4:
        lea rdi, [shell_L_str_120]
shell_LBB45_5:
        call print
shell_LBB45_6:
        push 1
        pop r15
shell_LBB45_7:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB45_8:
        mov r15d, r15d
        xor eax, eax
shell_LBB45_9:
        cmp r15, rax
        je shell_LBB45_12
        cmp byte[rax + r13], 34
        lea rax, [rax + 1]
        jne shell_LBB45_9
        call shell_usage
        jmp shell_LBB45_6
shell_LBB45_12:
        lea r13, [run_script.tail]
        lea rsi, [shell_L_str_121]
        mov rdi, r13
        call copy
        test r12d, r12d
        je shell_LBB45_14
        lea rdi, [run_script.tail+5]
        lea rsi, [compiler_flags]
        call copy
        add r12d, 5
        mov byte[r12 + r13], 32
shell_LBB45_14:
        lea eax, [r14 - 1]
        mov byte[rax + r13], 34
        mov r14d, r14d
        add r14, r13
        lea rsi, [first_path]
        mov rdi, r14
        call copy
        lea rdi, [r14 + r15]
        lea rsi, [shell_L_str_122]
        call copy
        lea rdi, [r15 + r14]
        add rdi, 2
        mov rsi, qword[rbp - 56]
        call copy
        lea rsi, [run_script.tail]
        test ebx, ebx
        je shell_LBB45_16
        mov rdi, qword[rbp - 48]
        call shell_proc_background
        jmp shell_LBB45_6
shell_LBB45_16:
        push 1
        pop r15
        mov rdi, qword[rbp - 48]
        mov edx, r15d
        xor ecx, ecx
        call run_child
        jmp shell_LBB45_7
run_child:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, ecx
        call shell_spawn_wait
        test rax, rax
        je shell_LBB46_1
        pop rbx
        pop r14
        pop rbp
        jmp shell_error
shell_LBB46_1:
        mov rbx, rdx
        lea rdi, [shell_L_str_123]
        lea rax, [shell_L_str_124]
        test rdx, rdx
        cmovle rdi, rax
        test r14d, r14d
        cmove rdi, rax
        call print
        test rbx, rbx
        jns shell_LBB46_3
        lea rdi, [shell_L_str_67]
        call print
        neg rbx
shell_LBB46_3:
        mov rdi, rbx
        call proc_decimal
        lea rdi, [shell_L_str_6]
        pop rbx
        pop r14
        pop rbp
        jmp print
shell_notify:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [notify_path]
        push 1
        pop rcx
        xor edx, edx
        pop rbp
        jmp run_child
shell_pwd:
        push rbp
        mov rbp, rsp
        lea rdi, [current_path]
        call print
        lea rdi, [shell_L_str_6]
        pop rbp
        jmp print
shell_clear:
        push rbp
        mov rbp, rsp
        lea rdi, [shell_L_str_29]
        pop rbp
        jmp print
shell_exit_command:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call shell_argument
        and qword[rbp - 16], 0
        cmp byte[rdx], 0
        jne shell_LBB50_8
        cmp byte[rbx], 0
        je shell_LBB50_3
        test rax, rax
        jne shell_LBB50_3
shell_LBB50_8:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_usage
shell_LBB50_3:
        test rax, rax
        je shell_LBB50_4
        lea rdx, [rbp - 16]
        mov esi, 255
        mov rdi, rax
        call proc_number
        test eax, eax
        je shell_LBB50_8
        mov rdi, qword[rbp - 16]
        jmp shell_LBB50_7
shell_LBB50_4:
        xor edi, edi
shell_LBB50_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_quit
shell_help:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        call shell_argument
        cmp byte[rdx], 0
        jne shell_LBB51_16
        mov rbx, rax
        cmp byte[r14], 0
        je shell_LBB51_3
        test rbx, rbx
        jne shell_LBB51_3
shell_LBB51_16:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB51_3:
        test rbx, rbx
        je shell_LBB51_8
        mov rdi, rbx
        call shell_builtin
        test rax, rax
        je shell_LBB51_7
        mov rdi, qword[rax + 16]
        jmp shell_LBB51_6
shell_LBB51_8:
        mov ebx, dword[shell_visible_count]
        mov rdi, rbx
        call proc_decimal
        lea rdi, [shell_L_str_32]
        call print
        imul rax, rbx, 24
        mov qword[rbp - 56], rax
        add rax, -24
        mov qword[rbp - 48], rax
        push 2
        pop r15
        xor ebx, ebx
        xor r14d, r14d
shell_LBB51_9:
        mov eax, ebx
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp qword[rbp - 56], r14
        je shell_LBB51_15
        mov r13d, eax
        lea rax, [commands]
        mov r12, qword[r14 + rax]
        mov rdi, r12
        call print
        cmp qword[rbp - 48], r14
        je shell_LBB51_12
        lea eax, [r13 + 2*r13]
        add eax, r15d
        je shell_LBB51_12
        mov rdi, r12
        call length
        mov edi, eax
        push 16
        pop rsi
        call proc_pad
        jmp shell_LBB51_13
shell_LBB51_12:
        lea rdi, [shell_L_str_6]
        call print
shell_LBB51_13:
        add r14, 24
        dec r15d
        inc ebx
        jmp shell_LBB51_9
shell_LBB51_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB51_7:
        lea rdi, [shell_L_str_30]
        call print
        mov rdi, rbx
        call print
        lea rdi, [shell_L_str_31]
shell_LBB51_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp print
shell_cd:
        push rbp
        mov rbp, rsp
        call file_single_path
        test eax, eax
        je shell_LBB52_3
        lea rdi, [first_path]
        call shell_set_cwd
        test rax, rax
        je shell_LBB52_2
        pop rbp
        jmp shell_error
shell_LBB52_3:
        pop rbp
        ret
shell_LBB52_2:
        lea rdi, [current_path]
        lea rsi, [first_path]
        pop rbp
        jmp copy
file_single_path:
        push rbp
        mov rbp, rsp
        call file_last_arg
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, rax
        call shell_path
        test rax, rax
        je shell_LBB53_2
        push 1
        pop rax
        jmp shell_LBB53_3
shell_LBB53_2:
        call shell_usage
        xor eax, eax
shell_LBB53_3:
        pop rbp
        ret
shell_cat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call file_single_path
        test eax, eax
        je shell_LBB54_7
        lea rdi, [first_path]
        call shell_open
        test rax, rax
        js shell_LBB54_8
        mov rbx, rax
        lea r14, [second_path]
shell_LBB54_3:
        mov edx, 4096
        mov rdi, rbx
        mov rsi, r14
        call shell_read_file
        mov r15, rax
        add rax, -4097
        cmp rax, -4096
        jb shell_LBB54_5
        mov rdi, r14
        mov esi, r15d
        call shell_write
        jmp shell_LBB54_3
shell_LBB54_5:
        mov rdi, rbx
        call shell_close
        test r15, r15
        je shell_LBB54_6
shell_LBB54_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB54_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB54_6:
        lea rdi, [shell_L_str_6]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp print
shell_readlink:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call file_single_path
        test eax, eax
        je shell_LBB55_6
        lea rdi, [first_path]
        lea rbx, [second_path]
        mov edx, 4096
        mov rsi, rbx
        call shell_read_symlink
        test rax, rax
        jne shell_LBB55_7
        test rdx, rdx
        je shell_LBB55_7
        cmp rdx, 4096
        ja shell_LBB55_7
        cmp byte[rdx + rbx - 1], 0
        je shell_LBB55_5
shell_LBB55_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_error
shell_LBB55_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
shell_LBB55_5:
        dec rdx
        lea rdi, [second_path]
        mov esi, edx
        call shell_write
        lea rdi, [shell_L_str_6]
        add rsp, 8
        pop rbx
        pop rbp
        jmp print
shell_ln:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call shell_argument
        mov r14, rdx
        test rax, rax
        je shell_LBB56_1
        mov rbx, rax
        lea rsi, [shell_L_str_33]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB56_3
        mov rdi, r14
        call shell_argument
        mov rbx, rax
        mov r14, rdx
        mov r15b, 1
        jmp shell_LBB56_5
shell_LBB56_1:
        xor r15d, r15d
        xor ebx, ebx
        jmp shell_LBB56_5
shell_LBB56_3:
        xor r15d, r15d
shell_LBB56_5:
        mov rdi, r14
        call file_last_arg
        test rbx, rbx
        je shell_LBB56_16
        cmp byte[rbx], 0
        je shell_LBB56_16
        mov r14, rax
        test rax, rax
        je shell_LBB56_16
        test r15b, r15b
        je shell_LBB56_13
        mov rdi, rbx
        call path_fits
        test eax, eax
        je shell_LBB56_16
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, r14
        call shell_path
        test rax, rax
        je shell_LBB56_16
        push 20
        pop rdi
        mov rsi, rbx
        jmp shell_LBB56_12
shell_LBB56_13:
        lea rdi, [first_path]
        lea rdx, [current_path]
        mov rsi, rbx
        call shell_path
        test rax, rax
        je shell_LBB56_16
        lea rdi, [second_path]
        lea rdx, [current_path]
        mov rsi, r14
        call shell_path
        test rax, rax
        je shell_LBB56_16
        lea rsi, [second_path]
        push 21
        pop rdi
shell_LBB56_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp file_apply
shell_LBB56_16:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
file_last_arg:
        push rbp
        mov rbp, rsp
        call shell_argument
        test rax, rax
        je shell_LBB57_1
        mov rcx, rax
        cmp byte[rax], 0
        je shell_LBB57_1
        xor eax, eax
        cmp byte[rdx], 0
        cmove rax, rcx
        jmp shell_LBB57_4
shell_LBB57_1:
        xor eax, eax
shell_LBB57_4:
        pop rbp
        ret
file_apply:
        push rbp
        mov rbp, rsp
        mov rdx, rsi
        lea rsi, [first_path]
        xor ecx, ecx
        call shell_mutate
        test rax, rax
        je shell_LBB58_1
        pop rbp
        jmp shell_error
shell_LBB58_1:
        pop rbp
        ret
shell_rm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call shell_argument
        mov r15, rdx
        push 2
        pop rbx
        test rax, rax
        je shell_LBB59_1
        mov r14, rax
        lea rsi, [shell_L_str_34]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB59_4
        mov rdi, r15
        call shell_argument
        mov r14, rax
        mov r15, rdx
        push 10
        pop rbx
        jmp shell_LBB59_4
shell_LBB59_1:
        xor r14d, r14d
shell_LBB59_4:
        cmp byte[r15], 0
        je shell_LBB59_5
shell_LBB59_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB59_5:
        mov rdi, r14
        call file_entry
        test eax, eax
        je shell_LBB59_6
        mov rdi, rbx
        xor esi, esi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp file_apply
file_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        test rdi, rdi
        je shell_LBB60_1
        mov rbx, rdi
        call length
        mov ecx, eax
        add rcx, rbx
shell_LBB60_3:
        mov rax, rcx
        cmp rcx, rbx
        jbe shell_LBB60_5
        lea rcx, [rax - 1]
        cmp byte[rax - 1], 47
        je shell_LBB60_3
shell_LBB60_5:
        xor edx, edx
shell_LBB60_6:
        mov rcx, rdx
        add rdx, rax
        cmp rdx, rbx
        jbe shell_LBB60_8
        lea rdx, [rcx - 1]
        cmp byte[rax + rcx - 1], 47
        jne shell_LBB60_6
shell_LBB60_8:
        xor r14d, r14d
        test rcx, rcx
        je shell_LBB60_15
        cmp byte[rax + rcx], 46
        jne shell_LBB60_13
        mov rdx, rcx
        neg rdx
        cmp rdx, 1
        je shell_LBB60_15
        cmp rdx, 2
        jne shell_LBB60_13
        cmp byte[rax + rcx + 1], 46
        je shell_LBB60_15
shell_LBB60_13:
        lea r15, [first_path]
        lea rdx, [current_path]
        mov rdi, r15
        mov rsi, rbx
        call shell_path
        test rax, rax
        je shell_LBB60_15
        xor ecx, ecx
        cmp byte[first_path+1], 58
        sete cl
        lea rcx, [r15 + 2*rcx]
        inc rcx
        xor r14d, r14d
        cmp rax, rcx
        setne r14b
        jmp shell_LBB60_15
shell_LBB60_1:
        xor r14d, r14d
shell_LBB60_15:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
shell_transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, rsi
        call shell_argument
        mov r12, rax
        mov rdi, rdx
        call file_last_arg
        mov r15, rax
        lea r14, [first_path]
        lea rdx, [current_path]
        mov rdi, r14
        mov rsi, r12
        call shell_path
        test rax, rax
        je shell_LBB61_16
        lea rdi, [second_path]
        lea rdx, [current_path]
        mov rsi, r15
        call shell_path
        test rax, rax
        je shell_LBB61_16
        mov r15, rax
        lea r12, [second_path]
        lea rsi, [file_info]
        mov rdi, r12
        call shell_stat
        cmp rax, -3
        je shell_LBB61_13
        test rax, rax
        jne shell_LBB61_17
        test byte[file_info+8], 16
        je shell_LBB61_13
        lea rax, [first_path+1]
shell_LBB61_6:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je shell_LBB61_14
        test ecx, ecx
        jne shell_LBB61_15
        jmp shell_LBB61_8
shell_LBB61_14:
        mov r14, rax
shell_LBB61_15:
        inc rax
        jmp shell_LBB61_6
shell_LBB61_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB61_8:
        cmp byte[r14], 0
        je shell_LBB61_17
        mov al, byte[r15 - 1]
        xor r13d, r13d
        mov byte[rbp - 41], al
        cmp al, 47
        setne r13b
        mov rdi, r14
        call length
        add eax, r13d
        sub r12, r15
        add r12, 4096
        cmp r12, rax
        jle shell_LBB61_17
        cmp byte[rbp - 41], 47
        je shell_LBB61_12
        mov byte[r15], 47
        inc r15
shell_LBB61_12:
        mov rdi, r15
        mov rsi, r14
        call copy
shell_LBB61_13:
        lea rsi, [second_path]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp file_apply
shell_LBB61_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_mkdir:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call file_last_arg
        test rax, rax
        je shell_LBB62_5
        mov rcx, rax
shell_LBB62_2:
        movzx edx, byte[rcx]
        cmp edx, 92
        je shell_LBB62_6
        test edx, edx
        jne shell_LBB62_7
        jmp shell_LBB62_4
shell_LBB62_6:
        mov byte[rcx], 47
shell_LBB62_7:
        inc rcx
        jmp shell_LBB62_2
shell_LBB62_4:
        lea rbx, [first_path]
        lea rdx, [current_path]
        mov rdi, rbx
        mov rsi, rax
        call shell_path
        test rax, rax
        je shell_LBB62_5
        xor eax, eax
        cmp byte[first_path+1], 58
        sete al
        lea r12, [rbx + 2*rax]
        inc r12
        lea r14, [file_info]
        push 1
        pop r15
shell_LBB62_9:
        mov r13b, byte[r12]
        test r13b, r13b
        je shell_LBB62_21
shell_LBB62_10:
        inc r12
        test r13b, r13b
        je shell_LBB62_13
        movzx eax, r13b
        cmp eax, 47
        je shell_LBB62_13
        mov r13b, byte[r12]
        jmp shell_LBB62_10
shell_LBB62_13:
        mov byte[r12 - 1], 0
        mov rdi, rbx
        mov rsi, r14
        call shell_stat
        cmp rax, -3
        jne shell_LBB62_18
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        call shell_mutate
        cmp rax, -4
        je shell_LBB62_17
        mov rcx, rax
        mov rax, r15
        test rcx, rcx
        jne shell_LBB62_18
        mov byte[r12 - 1], r13b
        jmp shell_LBB62_20
shell_LBB62_17:
        mov rdi, rbx
        mov rsi, r14
        call shell_stat
shell_LBB62_18:
        mov cl, byte[file_info+8]
        mov byte[r12 - 1], r13b
        test rax, rax
        jne shell_LBB62_22
        and cl, 16
        je shell_LBB62_22
shell_LBB62_20:
        test r13b, r13b
        jne shell_LBB62_9
shell_LBB62_21:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_LBB62_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB62_22:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_touch:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call file_last_arg
        mov rdi, rax
        call file_entry
        test eax, eax
        je shell_LBB63_4
        xor edi, edi
        call shell_file_clock
        mov rbx, rax
        add rax, -138149888
        cmp rax, -8388609
        jbe shell_LBB63_5
        push 3
        pop rdi
        call shell_file_clock
        test rax, rax
        js shell_LBB63_5
        mov ecx, ebx
        shr ecx, 7
        and ecx, 65024
        add ecx, -1013760
        mov edx, ebx
        shr edx, 3
        mov edi, 8160
        and edx, edi
        movzx esi, bl
        or esi, edx
        or esi, ecx
        mov rcx, rax
        shr rcx, 5
        and ecx, -2048
        mov edx, eax
        shr edx, 3
        and edx, edi
        shr eax, 1
        and eax, 127
        or rax, rcx
        shl esi, 16
        or esi, edx
        or rsi, rax
        push 16
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp file_apply
shell_LBB63_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_error
shell_LBB63_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_usage
shell_rmdir:
        push rbp
        mov rbp, rsp
        call file_last_arg
        mov rdi, rax
        call file_entry
        test eax, eax
        je shell_LBB64_1
        push 15
        pop rdi
        xor esi, esi
        pop rbp
        jmp file_apply
shell_LBB64_1:
        pop rbp
        jmp shell_usage
shell_ren:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call shell_argument
        mov r14, rax
        mov rdi, rdx
        call file_last_arg
        mov rbx, rax
        mov rdi, r14
        call file_entry
        test eax, eax
        je shell_LBB65_9
        test rbx, rbx
        je shell_LBB65_9
        lea rsi, [shell_L_str_35]
        mov rdi, rbx
        call equal
        test eax, eax
        jne shell_LBB65_9
        lea rsi, [shell_L_str_36]
        mov rdi, rbx
        call equal
        test eax, eax
        je shell_LBB65_4
shell_LBB65_9:
        pop rbx
        pop r14
        pop rbp
        jmp shell_usage
shell_LBB65_4:
        mov rax, 35184372090881
        mov rcx, rbx
shell_LBB65_5:
        movzx edx, byte[rcx]
        lea esi, [rdx - 47]
        cmp esi, 45
        ja shell_LBB65_6
        bt rax, rsi
        jb shell_LBB65_9
shell_LBB65_6:
        test edx, edx
        je shell_LBB65_10
        inc rcx
        jmp shell_LBB65_5
shell_LBB65_10:
        push 37
        pop rdi
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp file_apply
shell_date:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call shell_system_query
        mov r14, rax
        push 3
        pop rdi
        xor esi, esi
        xor edx, edx
        call shell_system_query
        test r14, r14
        jle shell_LBB66_2
        mov rbx, rax
        test rax, rax
        js shell_LBB66_2
        lea rdi, [shell_L_str_37]
        call print
        mov r12d, 255
        mov edi, r14d
        and edi, r12d
        call sys_pair
        lea r15, [shell_L_str_35]
        mov rdi, r15
        call print
        mov edi, r14d
        shr edi, 8
        and edi, r12d
        call sys_pair
        mov rdi, r15
        call print
        shr r14d, 16
        mov rdi, r14
        call proc_decimal
        lea rdi, [shell_L_str_38]
        call print
        mov edi, ebx
        shr edi, 16
        and edi, r12d
        mov esi, ebx
        shr esi, 8
        and esi, r12d
        and ebx, r12d
        mov edx, ebx
        call sys_hms
        lea rdi, [shell_L_str_6]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp print
shell_LBB66_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_error
sys_pair:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, edi
        push 10
        pop rcx
        xor edx, edx
        div ecx
        add al, 48
        lea rdi, [rbp - 2]
        mov byte[rdi], al
        or dl, 48
        mov byte[rdi + 1], dl
        push 2
        pop rsi
        call shell_write
        add rsp, 16
        pop rbp
        ret
sys_hms:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        call sys_pair
        lea r15, [shell_L_str_125]
        mov rdi, r15
        call print
        mov edi, r14d
        call sys_pair
        mov rdi, r15
        call print
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp sys_pair
shell_uptime:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call shell_clock_sample
        test rax, rax
        js shell_LBB69_1
        mov rbx, rdx
        lea rdi, [shell_L_str_39]
        call print
        mov rdi, rbx
        call sys_uptime
        lea rdi, [shell_L_str_6]
        add rsp, 8
        pop rbx
        pop rbp
        jmp print
shell_LBB69_1:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_error
sys_uptime:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov ecx, 8640000
        mov rax, rdi
        xor edx, edx
        div rcx
        mov rdi, rax
        call proc_decimal
        lea rdi, [shell_L_str_126]
        call print
        mov ecx, 360000
        mov rax, rbx
        xor edx, edx
        div rcx
        push 24
        pop rcx
        xor edx, edx
        div rcx
        mov rdi, rdx
        mov ecx, 6000
        mov rax, rbx
        xor edx, edx
        div rcx
        push 60
        pop rcx
        xor edx, edx
        div rcx
        mov rsi, rdx
        push 100
        pop r8
        mov rax, rbx
        xor edx, edx
        div r8
        mov rbx, rdx
        xor edx, edx
        div rcx
        call sys_hms
        lea rdi, [shell_L_str_35]
        call print
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp sys_pair
shell_lsmod:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[rdi], 0
        je shell_LBB71_1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB71_1:
        lea rbx, [shell_lsmod.drivers]
        push 104
        pop rdi
        mov edx, 1600
        mov rsi, rbx
        call shell_system_query
        cmp rax, 41
        jb shell_LBB71_2
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp shell_error
shell_LBB71_2:
        mov r14, rax
        lea rdi, [shell_L_str_48]
        call print
        lea r13, [shell_L_str_6]
shell_LBB71_3:
        sub r14, 1
        jb shell_LBB71_7
        mov eax, dword[rbx]
        lea r15, [shell_L_str_49]
        cmp rax, 7
        ja shell_LBB71_6
        lea rcx, [reltable.shell_lsmod]
        movsxd r15, dword[rcx + 4*rax]
        add r15, rcx
shell_LBB71_6:
        lea r12, [rbx + 8]
        mov byte[rbx + 39], 0
        mov rdi, r12
        call print
        mov rdi, r12
        call length
        mov edi, eax
        push 33
        pop rsi
        call proc_pad
        mov rdi, r15
        call print
        mov rdi, r15
        call length
        mov edi, eax
        push 12
        pop rsi
        call proc_pad
        mov edi, dword[rbx + 4]
        call proc_decimal
        mov rdi, r13
        call print
        add rbx, 40
        jmp shell_LBB71_3
shell_LBB71_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shell_free:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 88
        cmp byte[rdi], 0
        je shell_LBB72_1
        call shell_argument
        test rax, rax
        je shell_LBB72_16
        cmp byte[rdx], 0
        je shell_LBB72_5
shell_LBB72_16:
        add rsp, 88
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp shell_usage
shell_LBB72_1:
        lea rdi, [rbp - 112]
        lea rsi, [rbp - 32]
        call sys_memory
        test eax, eax
        je shell_LBB72_14
        mov rdi, qword[rbp - 112]
        mov rsi, qword[rbp - 32]
        call sys_memory_summary
        jmp shell_LBB72_15
shell_LBB72_5:
        lea rsi, [shell_L_str_50]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB72_16
        lea rsi, [rbp - 112]
        push 72
        pop rdx
        mov edi, 142
        call shell_system_query
        test rax, rax
        jle shell_LBB72_14
        cmp qword[rbp - 112], rax
        jne shell_LBB72_14
        mov rcx, rax
        shr rcx, 52
        jne shell_LBB72_14
        cmp qword[rbp - 104], rax
        ja shell_LBB72_14
        mov edi, 143
        xor esi, esi
        xor edx, edx
        call shell_system_query
        test rax, rax
        js shell_LBB72_14
        mov qword[rbp - 40], rax
        mov rdi, qword[rbp - 112]
        mov rsi, qword[rbp - 104]
        shl rdi, 2
        shl rsi, 2
        call sys_memory_summary
        xor r14d, r14d
        lea r15, [reltable.shell_free]
        lea rbx, [shell_L_str_6]
shell_LBB72_12:
        cmp r14, 40
        je shell_LBB72_15
        movsxd rdi, dword[r14 + r15]
        add rdi, r15
        call print
        mov rdi, qword[rbp + 2*r14 - 112]
        call proc_decimal
        mov rdi, rbx
        call print
        add r14, 4
        jmp shell_LBB72_12
shell_LBB72_14:
        call shell_error
shell_LBB72_15:
        add rsp, 88
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sys_memory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r15, rdi
        xor r14d, r14d
        push 85
        pop rdi
        xor esi, esi
        xor edx, edx
        call shell_system_query
        cmp rax, 1024
        jl shell_LBB73_3
        cmp rdx, rax
        ja shell_LBB73_3
        shr rax, 10
        mov qword[r15], rax
        shr rdx, 10
        mov qword[rbx], rdx
        push 1
        pop r14
shell_LBB73_3:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sys_memory_summary:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        imul rax, rsi, 100
        xor edx, edx
        div rdi
        mov r15, rax
        lea rdi, [shell_L_str_127]
        push 100
        pop r12
        mov rsi, rbx
        mov edx, r12d
        call sys_memory_row
        lea rdi, [shell_L_str_128]
        mov rsi, r14
        mov edx, r15d
        call sys_memory_row
        sub rbx, r14
        sub r12d, r15d
        lea rdi, [shell_L_str_129]
        mov rsi, rbx
        mov edx, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp sys_memory_row
shell_about:
        push rbp
        mov rbp, rsp
        lea rdi, [shell_L_str_61]
        pop rbp
        jmp print
format_os:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        lea rdi, [shell_L_str_62]
        call print
        lea rsi, [rbp - 32]
        push 16
        pop rdx
        mov edi, 173
        call shell_system_query
        test rax, rax
        js shell_LBB76_15
        cmp dword[rbp - 32], 0
        je shell_LBB76_7
        lea rdi, [shell_L_str_63]
        call print
        xor r14d, r14d
        lea rbx, [shell_L_str_35]
shell_LBB76_3:
        test r14, r14
        je shell_LBB76_6
        cmp r14, 4
        je shell_LBB76_7
        mov rdi, rbx
        call print
shell_LBB76_6:
        movzx edi, byte[rbp + r14 - 32]
        call proc_decimal
        inc r14
        jmp shell_LBB76_3
shell_LBB76_7:
        cmp word[rbp - 18], 0
        je shell_LBB76_9
        lea rdi, [shell_L_str_64]
        call print
        movzx edi, word[rbp - 18]
        call proc_decimal
shell_LBB76_9:
        mov eax, dword[rbp - 24]
        test eax, eax
        je shell_LBB76_13
        push 28
        pop rcx
        xor edx, edx
        lea rsi, [shell_L_str_65]
shell_LBB76_11:
        cmp rdx, 8
        je shell_LBB76_12
        mov edi, eax
        shr edi, cl
        and edi, 15
        mov dil, byte[rdi + rsi]
        mov byte[rbp + rdx - 40], dil
        inc rdx
        add ecx, -4
        jmp shell_LBB76_11
shell_LBB76_12:
        lea rdi, [shell_L_str_66]
        call print
        lea rdi, [rbp - 40]
        push 8
        pop rsi
        call shell_write
shell_LBB76_13:
        cmp byte[rbp - 28], 0
        je shell_LBB76_15
        lea rbx, [rbp - 28]
        lea rdi, [shell_L_str_67]
        call print
        push 1
        pop rsi
        mov rdi, rbx
        call shell_write
shell_LBB76_15:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
format_native_abi:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rsi, [rbp - 40]
        push 16
        pop rdx
        mov edi, 173
        call shell_system_query
        mov qword[rbp - 24], rax
        mov qword[rbp - 16], rdx
        test rax, rax
        js shell_LBB77_1
        lea rdi, [rbp - 16]
        push 8
        pop rsi
        call shell_write
        lea rdi, [shell_L_str_63]
        call print
        movzx edi, word[rbp - 34]
        call proc_decimal
        lea rdi, [shell_L_str_35]
        call print
        movzx edi, byte[rbp - 35]
        call proc_decimal
        jmp shell_LBB77_5
shell_LBB77_1:
        push 103
        pop rdi
        xor esi, esi
        xor edx, edx
        call shell_system_query
        mov qword[rbp - 8], rax
        test rax, rax
        js shell_LBB77_2
        lea rdi, [rbp - 8]
        push 8
        pop rsi
        call shell_write
        jmp shell_LBB77_5
shell_LBB77_2:
        lea rdi, [shell_L_str_49]
        call print
shell_LBB77_5:
        add rsp, 48
        pop rbp
        ret
format_fetch_uptime:
        push rbp
        mov rbp, rsp
        call shell_clock_sample
        test rax, rax
        js shell_LBB78_1
        mov rdi, rdx
        pop rbp
        jmp sys_uptime
shell_LBB78_1:
        lea rdi, [shell_L_str_49]
        pop rbp
        jmp print
format_resolution:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push 1
        pop rsi
        mov edi, 175
        xor edx, edx
        call shell_system_query
        test rax, rax
        js shell_LBB79_1
        mov rbx, rdx
        mov ecx, eax
        shr ecx, 16
        movzx r14d, ax
        jmp shell_LBB79_5
shell_LBB79_1:
        xor ebx, ebx
        push 94
        pop rdi
        xor esi, esi
        xor edx, edx
        call shell_system_query
        test rax, rax
        jle shell_LBB79_2
        mov r14, rax
        movzx ecx, r14w
        shr r14d, 16
shell_LBB79_5:
        mov edi, ecx
        call proc_decimal
        lea rdi, [shell_L_str_68]
        call print
        mov edi, r14d
        call proc_decimal
        test ebx, ebx
        je shell_LBB79_8
        lea rdi, [shell_L_str_69]
        call print
        mov edi, ebx
        call proc_decimal
        lea rdi, [shell_L_str_70]
        jmp shell_LBB79_7
shell_LBB79_8:
        pop rbx
        pop r14
        pop rbp
        ret
shell_LBB79_2:
        lea rdi, [shell_L_str_49]
shell_LBB79_7:
        pop rbx
        pop r14
        pop rbp
        jmp print
format_cpu_vendor:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 20]
        mov rdi, rbx
        call shell_cpuid_vendor
        push 12
        pop rsi
        mov rdi, rbx
        call shell_write
        add rsp, 24
        pop rbx
        pop rbp
        ret
format_fetch_memory:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rdi, [rbp - 24]
        lea rsi, [rbp - 16]
        call sys_memory
        test eax, eax
        je shell_LBB81_1
        mov rbx, qword[rbp - 24]
        mov rdi, rbx
        sub rdi, qword[rbp - 16]
        shr rdi, 10
        call proc_decimal
        lea rdi, [shell_L_str_71]
        call print
        shr rbx, 10
        mov rdi, rbx
        call proc_decimal
        lea rdi, [shell_L_str_72]
        jmp shell_LBB81_3
shell_LBB81_1:
        lea rdi, [shell_L_str_49]
shell_LBB81_3:
        add rsp, 24
        pop rbx
        pop rbp
        jmp print
shell_ver:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[rdi], 0
        je shell_LBB82_1
        call shell_argument
        test rax, rax
        je shell_LBB82_10
        cmp byte[rdx], 0
        je shell_LBB82_5
shell_LBB82_10:
        add rsp, 8
        pop rbx
        pop rbp
        jmp shell_usage
shell_LBB82_1:
        lea rdi, [welcome]
        jmp shell_LBB82_2
shell_LBB82_5:
        mov rbx, rax
        lea rsi, [shell_L_str_73]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB82_7
        call format_cpu_vendor
        jmp shell_LBB82_9
shell_LBB82_7:
        lea rsi, [shell_L_str_74]
        mov rdi, rbx
        call equal
        test eax, eax
        je shell_LBB82_10
        call format_os
        lea rdi, [shell_L_str_75]
        call print
        call format_native_abi
shell_LBB82_9:
        lea rdi, [shell_L_str_6]
shell_LBB82_2:
        add rsp, 8
        pop rbx
        pop rbp
        jmp print
shell_kfetch:
        cmp byte[rdi], 0
        jne shell_usage
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 8
        pop r14
        lea r15, [fetch_rows]
        lea rbx, [shell_L_str_6]
shell_LBB83_2:
        cmp r14, 344
        je shell_LBB83_6
        mov rdi, qword[r14 + r15 - 8]
        mov r12, qword[r14 + r15]
        call print
        test r12, r12
        je shell_LBB83_5
        call r12
        mov rdi, rbx
        call print
shell_LBB83_5:
        add r14, 16
        jmp shell_LBB83_2
shell_LBB83_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
shell_shutdown:
        cmp byte[rdi], 0
        jne shell_usage
        push rbp
        mov rbp, rsp
        push 43
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        call shell_system_query
        test rax, rax
        pop rbp
        js shell_error
        ret
shell_reboot:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 0
        je shell_LBB85_5
        call shell_argument
        test rax, rax
        je shell_LBB85_7
        cmp byte[rdx], 0
        je shell_LBB85_3
shell_LBB85_7:
        pop rbp
        jmp shell_usage
shell_LBB85_5:
        push 43
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        call shell_system_query
        test rax, rax
        js shell_LBB85_8
        pop rbp
        ret
shell_LBB85_3:
        lea rsi, [shell_L_str_74]
        mov rdi, rax
        call equal
        test eax, eax
        je shell_LBB85_7
        lea rdi, [shell_L_str_76]
        pop rbp
        jmp print
shell_LBB85_8:
        pop rbp
        jmp shell_error
path_prefix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
shell_LBB86_1:
        mov cl, byte[rsi]
        test cl, cl
        je shell_LBB86_4
        movzx edx, byte[rax]
        inc rax
        lea edi, [rdx - 65]
        mov r8d, edx
        or r8b, 32
        cmp dil, 26
        movzx edi, r8b
        cmovae edi, edx
        inc rsi
        cmp dil, cl
        je shell_LBB86_1
        xor eax, eax
shell_LBB86_4:
        pop rbp
        ret
edit_erase:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 128
        mov r14d, edi
        mov r15d, esi
        xor esi, esi
        lea r12, [command]
        lea rbx, [rbp - 160]
shell_LBB87_1:
        cmp r14, r15
        jae shell_LBB87_2
        mov al, byte[r14 + r12]
        and al, -64
        cmp al, -128
        je shell_LBB87_8
        mov eax, esi
        inc esi
        mov byte[rbp + rax - 160], 8
        cmp esi, 128
        jne shell_LBB87_8
        mov rdi, rbx
        mov esi, 128
        call shell_write
        xor esi, esi
shell_LBB87_8:
        inc r14
        jmp shell_LBB87_1
shell_LBB87_2:
        test esi, esi
        je shell_LBB87_4
        lea rdi, [rbp - 160]
        call shell_write
shell_LBB87_4:
        add rsp, 128
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
edit_prompt:
        push rbp
        mov rbp, rsp
        test edi, edi
        jne shell_LBB88_3
        test esi, esi
        je shell_LBB88_3
        lea rdi, [shell_L_str_88]
        jmp shell_LBB88_6
shell_LBB88_3:
        test edi, edi
        je shell_LBB88_7
        test esi, esi
        jne shell_LBB88_7
        lea rdi, [shell_L_str_11]
shell_LBB88_6:
        pop rbp
        jmp print
shell_LBB88_7:
        pop rbp
        ret
edit_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r15d, esi
        lea r14, [command]
        sub esi, edi
        jbe shell_LBB89_2
        mov edi, edi
        add rdi, r14
        call shell_write
shell_LBB89_2:
        cmp r15d, ebx
        je shell_LBB89_4
        mov edi, r15d
        call edit_next
        mov r12d, eax
        lea rdi, [shell_L_str_89]
        call print
        mov edi, r15d
        add rdi, r14
        mov esi, r12d
        sub esi, r15d
        call shell_write
        lea rdi, [shell_L_str_90]
        call print
        sub ebx, r12d
        jbe shell_LBB89_4
        mov eax, r12d
        add r14, rax
        mov rdi, r14
        mov esi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp shell_write
shell_LBB89_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
edit_prev:
        push rbp
        mov rbp, rsp
        test edi, edi
        je shell_LBB90_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [command]
shell_LBB90_3:
        test ecx, ecx
        je shell_LBB90_1
        mov esi, ecx
        mov sil, byte[rsi + rdx]
        and sil, -64
        dec rcx
        dec eax
        cmp sil, -128
        je shell_LBB90_3
        jmp shell_LBB90_5
shell_LBB90_1:
        xor eax, eax
shell_LBB90_5:
        pop rbp
        ret
edit_next:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [command]
        cmp byte[rdx + rcx], 0
        je shell_LBB91_2
shell_LBB91_1:
        inc eax
        mov dl, byte[rax + rcx]
        and dl, -64
        cmp dl, -128
        je shell_LBB91_1
shell_LBB91_2:
        pop rbp
        ret
script_byte:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 8]
        cmp eax, dword[rdi + 12]
        jne shell_LBB92_7
        mov rdi, qword[rbx]
        lea rsi, [rbx + 16]
        mov edx, 512
        call shell_read_file
        test rax, rax
        je shell_LBB92_4
        cmp rax, 512
        jbe shell_LBB92_6
        push -2
        jmp shell_LBB92_5
shell_LBB92_4:
        push -1
shell_LBB92_5:
        pop rax
        jmp shell_LBB92_8
shell_LBB92_6:
        mov dword[rbx + 12], eax
        xor eax, eax
shell_LBB92_7:
        lea ecx, [rax + 1]
        mov dword[rbx + 8], ecx
        mov eax, eax
        movzx eax, byte[rbx + rax + 16]
shell_LBB92_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
list_width:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor edx, edx
        xor eax, eax
shell_LBB93_1:
        cmp rcx, rdx
        je shell_LBB93_2
        mov sil, byte[rdi + rdx]
        and sil, -64
        xor r8d, r8d
        cmp sil, -128
        setne r8b
        add eax, r8d
        inc rdx
        jmp shell_LBB93_1
shell_LBB93_2:
        pop rbp
        ret
sys_memory_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        call print
        mov rdi, r14
        call proc_decimal
        lea r15, [shell_L_str_130]
        mov rdi, r15
        call print
        shr r14, 10
        mov rdi, r14
        call proc_decimal
        mov rdi, r15
        call print
        mov edi, ebx
        call proc_decimal
        lea rdi, [shell_L_str_6]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp print
shell_L_str:
        db 107,0
shell_L_str_1:
        db 107,111,108,105,98,114,105,111,115,0
shell_L_str_2:
        db 47,0
shell_L_str_3:
        db 107,58,47,0
shell_L_str_4:
        db 47,107,111,108,105,98,114,105,111,115,0
shell_L_str_5:
        db 61,0
shell_L_str_6:
        db 10,0
shell_L_str_7:
        db 65,108,105,97,115,32,110,97,109,101,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,46,10,0
shell_L_str_8:
        db 65,108,105,97,115,32,116,97,98,108,101,32,105,115,32,102,117,108,108,46,10,0
shell_L_str_9:
        db 65,108,105,97,115,32,101,120,112,97,110,115,105,111,110,32,108,111,111,112,46,10,0
shell_L_str_10:
        db 47,65,85,84,79,69,88,69,67,46,67,77,68,0
shell_L_str_11:
        db 27,91,52,59,49,122,0
shell_L_str_12:
        db 67,77,68,62,62,0
shell_L_str_13:
        db 48,58,0
shell_L_str_14:
        db 27,91,52,59,48,122,0
shell_L_str_15:
        db 83,116,97,114,116,101,100,32,80,73,68,58,32,0
shell_L_str_16:
        db 97,108,108,0
shell_L_str_17:
        db 87,97,105,116,105,110,103,32,102,111,114,32,80,73,68,58,32,0
shell_L_str_18:
        db 80,73,68,32,32,32,32,32,32,32,78,65,77,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,82,65,77,32,75,105,66,10,0
shell_L_str_19:
        db 32,32,67,80,85,32,0
shell_L_str_20:
        db 37,32,82,65,77,32,0
shell_L_str_21:
        db 45,49,0
shell_L_str_22:
        db 47,115,121,115,0
shell_L_str_23:
        db 116,99,99,0
shell_L_str_24:
        db 107,58,47,80,82,79,71,82,65,77,83,0
shell_L_str_25:
        db 47,80,82,79,71,82,65,77,83,0
shell_L_str_26:
        db 46,98,105,110,0
shell_L_str_27:
        db 45,99,0
shell_L_str_28:
        db 45,98,0
shell_L_str_29:
        db 12,0
shell_L_str_30:
        db 67,111,109,109,97,110,100,32,39,0
shell_L_str_31:
        db 39,32,110,111,116,32,102,111,117,110,100,46,10,0
shell_L_str_32:
        db 32,99,111,109,109,97,110,100,115,32,97,118,97,105,108,97,98,108,101,58,10,0
shell_L_str_33:
        db 45,115,0
shell_L_str_34:
        db 45,114,0
shell_L_str_35:
        db 46,0
shell_L_str_36:
        db 46,46,0
shell_L_str_37:
        db 68,97,116,101,32,91,100,100,46,109,109,46,121,121,121,121,93,58,32,0
shell_L_str_38:
        db 10,84,105,109,101,32,91,104,104,58,109,109,58,115,115,93,58,32,0
shell_L_str_39:
        db 85,112,116,105,109,101,58,32,0
        align 4
reltable.shell_lsmod:
        dd shell_L_str_40-reltable.shell_lsmod
        dd shell_L_str_41-reltable.shell_lsmod
        dd shell_L_str_42-reltable.shell_lsmod
        dd shell_L_str_43-reltable.shell_lsmod
        dd shell_L_str_44-reltable.shell_lsmod
        dd shell_L_str_45-reltable.shell_lsmod
        dd shell_L_str_46-reltable.shell_lsmod
        dd shell_L_str_47-reltable.shell_lsmod
shell_L_str_40:
        db 80,108,97,116,102,111,114,109,0
shell_L_str_41:
        db 68,105,115,112,108,97,121,0
shell_L_str_42:
        db 73,110,112,117,116,0
shell_L_str_43:
        db 83,116,111,114,97,103,101,0
shell_L_str_44:
        db 78,101,116,119,111,114,107,0
shell_L_str_45:
        db 65,117,100,105,111,0
shell_L_str_46:
        db 85,83,66,0
shell_L_str_47:
        db 83,101,114,105,97,108,0
shell_L_str_48:
        db 78,97,109,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,108,97,115,115,32,32,32,32,32,32,32,73,110,115,116,97,110,99,101,115,10,0
shell_L_str_49:
        db 63,0
shell_L_str_50:
        db 45,118,0
        align 4
reltable.shell_free:
        dd shell_L_str_51-reltable.shell_free
        dd shell_L_str_52-reltable.shell_free
        dd shell_L_str_53-reltable.shell_free
        dd shell_L_str_54-reltable.shell_free
        dd shell_L_str_55-reltable.shell_free
        dd shell_L_str_56-reltable.shell_free
        dd shell_L_str_57-reltable.shell_free
        dd shell_L_str_58-reltable.shell_free
        dd shell_L_str_59-reltable.shell_free
        dd shell_L_str_60-reltable.shell_free
shell_L_str_51:
        db 84,111,116,97,108,32,112,97,103,101,115,58,32,0
shell_L_str_52:
        db 70,114,101,101,32,112,97,103,101,115,58,32,0
shell_L_str_53:
        db 85,115,101,114,32,112,97,103,101,32,102,97,117,108,116,115,58,32,0
shell_L_str_54:
        db 75,101,114,110,101,108,32,104,101,97,112,32,98,121,116,101,115,58,32,0
shell_L_str_55:
        db 70,114,101,101,32,104,101,97,112,32,98,121,116,101,115,58,32,0
shell_L_str_56:
        db 72,101,97,112,32,98,108,111,99,107,115,58,32,0
shell_L_str_57:
        db 70,114,101,101,32,104,101,97,112,32,98,108,111,99,107,115,58,32,0
shell_L_str_58:
        db 76,97,114,103,101,115,116,32,102,114,101,101,32,98,108,111,99,107,32,40,98,121,116,101,115,41,58,32,0
shell_L_str_59:
        db 76,97,114,103,101,115,116,32,97,108,108,111,99,97,116,105,111,110,32,40,98,121,116,101,115,41,58,32,0
shell_L_str_60:
        db 84,97,115,107,32,115,119,105,116,99,104,101,115,58,32,0
shell_L_str_61:
        db 75,111,108,105,98,114,105,79,83,54,52,32,83,104,101,108,108,10,0
shell_L_str_62:
        db 75,111,108,105,98,114,105,79,83,54,52,0
shell_L_str_63:
        db 32,118,0
shell_L_str_64:
        db 43,0
shell_L_str_65:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
shell_L_str_66:
        db 45,103,0
shell_L_str_67:
        db 45,0
shell_L_str_68:
        db 120,0
shell_L_str_69:
        db 32,0
shell_L_str_70:
        db 98,112,112,0
shell_L_str_71:
        db 32,77,105,66,32,47,32,0
shell_L_str_72:
        db 32,77,105,66,0
shell_L_str_73:
        db 99,112,117,0
shell_L_str_74:
        db 107,101,114,110,101,108,0
shell_L_str_75:
        db 44,32,110,97,116,105,118,101,32,65,66,73,32,0
shell_L_str_76:
        db 75,101,114,110,101,108,45,111,110,108,121,32,114,101,115,116,97,114,116,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,10,0
shell_L_str_77:
        db 114,100,0
shell_L_str_78:
        db 118,100,0
shell_L_str_79:
        db 99,100,0
shell_L_str_80:
        db 115,114,0
shell_L_str_81:
        db 116,109,112,0
shell_L_str_82:
        db 104,100,0
shell_L_str_83:
        db 115,100,0
shell_L_str_84:
        db 117,115,98,104,100,0
shell_L_str_85:
        db 110,118,109,101,0
shell_L_str_86:
        db 118,98,108,107,0
shell_L_str_87:
        db 109,109,99,0
shell_L_str_88:
        db 27,91,52,59,50,122,0
shell_L_str_89:
        db 27,91,55,109,0
shell_L_str_90:
        db 27,91,50,55,109,0
shell_L_str_91:
        db 73,110,118,97,108,105,100,32,35,83,72,83,32,104,101,97,100,101,114,46,10,0
shell_L_str_92:
        db 83,104,101,108,108,32,115,99,114,105,112,116,32,110,101,115,116,105,110,103,32,108,105,109,105,116,32,114,101,97,99,104,101,100,46,10,0
shell_L_str_93:
        db 67,97,110,110,111,116,32,114,101,97,100,32,115,99,114,105,112,116,32,108,105,110,101,46,32,67,104,101,99,107,32,105,116,115,32,108,101,110,103,116,104,32,97,110,100,32,85,84,70,45,56,32,101,110,99,111,100,105,110,103,46,10,0
shell_L_str_94:
        db 47,117,115,114,47,98,105,110,47,101,110,118,0
shell_L_str_95:
        db 47,117,115,114,47,108,111,99,97,108,47,98,105,110,47,116,99,99,0
shell_L_str_96:
        db 47,117,115,114,47,98,105,110,47,116,99,99,0
        align 16
ktcc_legacy:
        db 47,112,114,111,103,114,97,109,115,47,116,99,99,46,98,105,110,0
        align 16
ktcc_path:
        db 47,107,111,108,105,98,114,105,111,115,47,100,101,118,101,108,111,112,47,116,99,99,47,116,99,99,0
shell_L_str_97:
        db 45,114,117,110,0
shell_L_str_98:
        db 69,120,112,101,99,116,101,100,32,116,99,99,32,45,114,117,110,32,105,110,32,115,99,114,105,112,116,32,104,101,97,100,101,114,46,10,0
shell_L_str_99:
        db 45,105,115,121,115,116,101,109,0
shell_L_str_100:
        db 45,105,119,105,116,104,112,114,101,102,105,120,0
shell_L_str_101:
        db 45,115,116,100,61,99,57,57,0
shell_L_str_102:
        db 45,115,116,100,61,103,110,117,57,57,0
shell_L_str_103:
        db 45,87,101,114,114,111,114,0
shell_L_str_104:
        db 45,87,97,108,108,0
shell_L_str_105:
        db 45,119,0
shell_L_str_106:
        db 45,110,111,115,116,100,105,110,99,0
shell_L_str_107:
        db 45,115,116,97,116,105,99,0
shell_L_str_108:
        db 67,97,110,110,111,116,32,116,101,114,109,105,110,97,116,101,32,80,73,68,58,32,0
shell_L_str_109:
        db 84,101,114,109,105,110,97,116,105,111,110,32,114,101,113,117,101,115,116,101,100,32,102,111,114,32,80,73,68,58,32,0
shell_L_str_110:
        db 78,111,32,109,97,116,99,104,105,110,103,32,112,114,111,99,101,115,115,46,10,0
        align 16
proc_pad.spaces:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
shell_L_str_111:
        db 27,91,48,59,51,54,109,0
shell_L_str_112:
        db 27,91,48,109,0
shell_L_str_113:
        db 46,115,104,101,108,108,0
shell_L_str_114:
        db 47,115,121,115,47,115,101,116,116,105,110,103,115,47,46,115,104,101,108,108,0
shell_L_str_115:
        db 47,107,47,80,82,79,71,82,65,77,83,47,46,115,104,101,108,108,0
shell_L_str_116:
        db 47,80,82,79,71,82,65,77,83,47,46,115,104,101,108,108,0
shell_L_str_117:
        db 47,107,47,83,69,84,84,73,78,71,83,47,46,115,104,101,108,108,0
shell_L_str_118:
        db 47,83,69,84,84,73,78,71,83,47,46,115,104,101,108,108,0
shell_L_str_119:
        db 85,110,107,110,111,119,110,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,46,10,0
shell_L_str_120:
        db 67,97,110,110,111,116,32,102,105,110,100,32,116,104,101,32,84,67,67,32,99,111,109,112,105,108,101,114,46,10,0
shell_L_str_121:
        db 45,114,117,110,32,0
shell_L_str_122:
        db 34,32,0
shell_L_str_123:
        db 78,111,116,105,102,105,99,97,116,105,111,110,32,73,68,58,32,0
shell_L_str_124:
        db 69,120,105,116,32,115,116,97,116,117,115,58,32,0
shell_L_str_125:
        db 58,0
shell_L_str_126:
        db 32,100,97,121,40,115,41,44,32,0
shell_L_str_127:
        db 84,111,116,97,108,32,91,75,105,66,32,47,32,77,105,66,32,47,32,37,93,58,32,0
shell_L_str_128:
        db 70,114,101,101,32,32,91,75,105,66,32,47,32,77,105,66,32,47,32,37,93,58,32,0
shell_L_str_129:
        db 85,115,101,100,32,32,91,75,105,66,32,47,32,77,105,66,32,47,32,37,93,58,32,0
shell_L_str_130:
        db 32,47,32,0
virtual at (shell_common_end + 16) and -16
        align 4
shortcut_count:
        rb 4
        align 16
shortcuts:
        rb 131072
        align 16
saved_line:
        rb 8200
        align 4
stored:
        rb 4
        align 8
proc_last_pid:
        rb 8
        align 16
proc_rows:
        rb 704
        align 16
proc_before:
        rb 704
        align 16
list_records:
        rb 16384
        align 16
shell_lsmod.drivers:
        rb 1600
        align 4
active_scripts:
        dd 0
classic_stop:
        db 0
        align 16
history:
        rb 82000
        align 4
head:
        rb 4
        align 16
compiler_flags:
        rb 256
        align 16
list_output:
        rb 1024
        align 16
run_script.tail:
        rb 4096
assert $ <= 0x1007fc000
end virtual
