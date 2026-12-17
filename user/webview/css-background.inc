; Generated native x86-64 assembly.
wv_css_color:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, edx
        mov r12, rdi
        mov r15d, esi
        add r15, rdi
        mov r14, rdi
wvb_LBB0_1:
        cmp r14, r15
        jae wvb_LBB0_5
        mov al, byte[r14]
        cmp al, 40
        je wvb_LBB0_5
        cmp al, 33
        jb wvb_LBB0_5
        inc r14
        jmp wvb_LBB0_1
wvb_LBB0_5:
        mov rdi, r12
        mov rsi, r14
        call bg_is_gradient
        test eax, eax
        je wvb_LBB0_10
        lea rdi, [rbp - 48]
        mov qword[rdi], r14
        mov qword[rdi + 8], r15
        call bg_function
        test eax, eax
        je wvb_LBB0_7
        inc r14
        mov rsi, qword[rbp - 48]
        dec rsi
        mov rdi, r14
        mov edx, ebx
        call bg_gradient
        mov ecx, eax
        cmp eax, -2
        push -1
        pop rax
        cmovne eax, ecx
        jmp wvb_LBB0_9
wvb_LBB0_10:
        push 1
        pop rcx
        mov rdi, r12
        mov rsi, r15
        mov edx, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp bg_color_word
wvb_LBB0_7:
        push -1
        pop rax
wvb_LBB0_9:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bg_is_gradient:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        sub rax, rdi
        cmp rax, 8
        jl wvb_LBB1_1
        lea rdi, [rsi - 8]
        lea rdx, [wvb_L_str_12]
        push 8
        pop rcx
        pop rbp
        jmp bg_eq
wvb_LBB1_1:
        xor eax, eax
        pop rbp
        ret
bg_function:
        mov rsi, qword[rdi]
        mov rcx, qword[rdi + 8]
        xor eax, eax
        cmp rsi, rcx
        jae wvb_LBB2_8
        push rbp
        mov rbp, rsp
        cmp byte[rsi], 40
        jne wvb_LBB2_7
        inc rsi
        mov qword[rdi], rsi
        push 1
        pop rdx
        mov r10d, edx
wvb_LBB2_3:
        cmp rsi, rcx
        jae wvb_LBB2_7
        mov r8d, r10d
        lea r9, [rsi + 1]
        mov qword[rdi], r9
        mov r11b, byte[rsi]
        xor r10d, r10d
        cmp r11b, 40
        sete r10b
        add r10d, r8d
        mov rsi, r9
        cmp r11b, 41
        jne wvb_LBB2_3
        mov rsi, r9
        dec r8d
        mov r10d, r8d
        jne wvb_LBB2_3
        mov eax, edx
wvb_LBB2_7:
        pop rbp
wvb_LBB2_8:
        ret
bg_gradient:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 68], edx
        mov r12, rdi
        lea rax, [rbp - 64]
        mov qword[rax], rdi
        mov qword[rax + 8], rsi
        push -1
        pop rax
        mov dword[rbp - 44], 0
        push 3
        pop rcx
        xor r13d, r13d
        mov ebx, eax
        mov dword[rbp - 48], eax
wvb_LBB3_1:
        mov r14, r12
        lea r12, [rbp - 64]
wvb_LBB3_2:
        cmp r14, rsi
        jae wvb_LBB3_34
        mov rdi, r12
        mov r15d, ecx
        call bg_skip
        mov r14, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        cmp r14, rsi
        je wvb_LBB3_34
        jae wvb_LBB3_7
        cmp byte[r14], 44
        jne wvb_LBB3_7
        mov ecx, r15d
        inc r14
        mov qword[rbp - 64], r14
        jmp wvb_LBB3_2
wvb_LBB3_7:
        mov r12, r14
wvb_LBB3_8:
        cmp r12, rsi
        jae wvb_LBB3_13
        mov al, byte[r12]
        cmp al, 33
        jb wvb_LBB3_13
        cmp al, 40
        je wvb_LBB3_14
        movzx eax, al
        cmp eax, 44
        je wvb_LBB3_13
        inc r12
        jmp wvb_LBB3_8
wvb_LBB3_13:
        mov qword[rbp - 64], r12
        jmp wvb_LBB3_16
wvb_LBB3_14:
        mov qword[rbp - 64], r12
        lea rdi, [rbp - 64]
        call bg_function
        test eax, eax
        je wvb_LBB3_37
        mov r12, qword[rbp - 64]
wvb_LBB3_16:
        mov rdi, r14
        mov rsi, r12
        mov edx, dword[rbp - 68]
        xor ecx, ecx
        call bg_color_word
        cmp eax, -2
        je wvb_LBB3_36
        mov r14d, eax
        test eax, eax
        js wvb_LBB3_24
        test r13d, r13d
        mov eax, dword[rbp - 48]
        cmove eax, r14d
        mov dword[rbp - 48], eax
        inc r13d
        cmp r13d, 2
        jne wvb_LBB3_24
        lea rdi, [rbp - 64]
        call bg_skip
        mov r12, qword[rbp - 64]
        mov rax, qword[rbp - 56]
        mov r13, r12
        push 1
        pop rbx
wvb_LBB3_20:
        cmp r13, rax
        jae wvb_LBB3_25
        mov cl, byte[r13]
        cmp cl, 33
        jb wvb_LBB3_25
        cmp cl, 44
        je wvb_LBB3_25
        inc r13
        jmp wvb_LBB3_20
wvb_LBB3_24:
        mov r14d, ebx
        jmp wvb_LBB3_32
wvb_LBB3_25:
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvb_L_str_13]
        mov ecx, ebx
        call bg_eq
        test eax, eax
        je wvb_LBB3_27
        mov dword[rbp - 44], ebx
        jmp wvb_LBB3_31
wvb_LBB3_27:
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvb_L_str_14]
        mov ecx, r15d
        call bg_eq
        test eax, eax
        jne wvb_LBB3_29
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvb_L_str_15]
        mov ecx, r15d
        call bg_eq
        test eax, eax
        je wvb_LBB3_33
wvb_LBB3_29:
        push 1
        pop rax
wvb_LBB3_30:
        mov dword[rbp - 44], eax
wvb_LBB3_31:
        push 2
        pop r13
wvb_LBB3_32:
        mov ecx, r15d
        mov rsi, qword[rbp - 56]
        mov ebx, r14d
        jmp wvb_LBB3_1
wvb_LBB3_33:
        mov rdi, r12
        mov rsi, r13
        lea rdx, [wvb_L_str_16]
        mov ecx, r15d
        call bg_eq
        jmp wvb_LBB3_30
wvb_LBB3_34:
        cmp dword[rbp - 44], 0
        cmove ebx, dword[rbp - 48]
        mov eax, ebx
wvb_LBB3_35:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvb_LBB3_36:
        push -2
wvb_LBB3_38:
        pop rax
        jmp wvb_LBB3_35
wvb_LBB3_37:
        push -1
        jmp wvb_LBB3_38
bg_color_word:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, ecx
        mov ebx, edx
        mov r15, rsi
        mov r12, rdi
        lea rdx, [wvb_L_str_17]
        push 11
        pop rcx
        call bg_eq
        test eax, eax
        je wvb_LBB4_4
        push -2
wvb_LBB4_2:
        pop r14
wvb_LBB4_3:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvb_LBB4_4:
        mov dword[rbp - 44], ebx
        cmp r12, r15
        jae wvb_LBB4_7
        cmp byte[r12], 35
        jne wvb_LBB4_7
        inc r12
        mov rsi, r15
        sub rsi, r12
        jmp wvb_LBB4_24
wvb_LBB4_7:
        mov rbx, r15
        sub rbx, r12
        cmp rbx, 4
        jle wvb_LBB4_13
        cmp byte[r15 - 1], 41
        jne wvb_LBB4_13
        lea r13, [r12 + 3]
        lea rdx, [wvb_L_str_18]
        push 3
        pop rcx
        mov rdi, r12
        mov rsi, r13
        call bg_eq
        test eax, eax
        je wvb_LBB4_13
        cmp r13, r15
        jae wvb_LBB4_37
        mov al, byte[r13]
        cmp al, 97
        push 3
        pop rcx
        jne wvb_LBB4_38
        add r12, 4
        mov r13, r12
        jmp wvb_LBB4_39
wvb_LBB4_13:
        mov dword[rbp - 68], r14d
        mov qword[rbp - 80], rbx
        push -1
        pop r14
        xor r13d, r13d
        lea rdx, [bg_named.names]
wvb_LBB4_14:
        cmp r13d, 34
        je wvb_LBB4_20
        mov ebx, r14d
        mov ecx, r14d
        mov r14, rdx
wvb_LBB4_16:
        inc ecx
        cmp byte[r14], 124
        lea r14, [r14 + 1]
        jne wvb_LBB4_16
        mov rdi, r12
        mov rsi, r15
        call bg_eq
        test eax, eax
        jne wvb_LBB4_19
        inc r13d
        mov rdx, r14
        mov r14d, ebx
        jmp wvb_LBB4_14
wvb_LBB4_19:
        mov eax, r13d
        lea rcx, [bg_named.colors]
        mov r14d, dword[rcx + 4*rax]
wvb_LBB4_20:
        cmp dword[rbp - 68], 0
        mov rsi, qword[rbp - 80]
        je wvb_LBB4_3
        test r14d, r14d
        jns wvb_LBB4_3
        cmp rsi, 6
        je wvb_LBB4_24
        cmp rsi, 3
        jne wvb_LBB4_3
wvb_LBB4_24:
        push -1
        pop r14
        cmp esi, 8
        ja wvb_LBB4_3
        mov eax, 344
        bt eax, esi
        jae wvb_LBB4_3
        xor eax, eax
wvb_LBB4_27:
        cmp r12, r15
        jae wvb_LBB4_34
        movzx edx, byte[r12]
        lea ecx, [rdx - 48]
        cmp ecx, 10
        jb wvb_LBB4_31
        or edx, 32
        lea ecx, [rdx - 103]
        cmp ecx, -6
        jb wvb_LBB4_3
        add edx, -87
        mov ecx, edx
wvb_LBB4_31:
        inc r12
        cmp esi, 4
        ja wvb_LBB4_33
        shl eax, 8
        imul ecx, ecx, 17
        or eax, ecx
        jmp wvb_LBB4_27
wvb_LBB4_33:
        shl eax, 4
        or eax, ecx
        jmp wvb_LBB4_27
wvb_LBB4_34:
        cmp esi, 8
        je wvb_LBB4_36
        cmp esi, 4
        jne wvb_LBB4_58
wvb_LBB4_36:
        mov edi, eax
        shr edi, 8
        movzx esi, al
        mov edx, dword[rbp - 44]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp bg_blend
wvb_LBB4_37:
        push 3
        pop rcx
        jmp wvb_LBB4_39
wvb_LBB4_38:
        add r12, 4
        cmp al, 65
        cmove r13, r12
wvb_LBB4_39:
        push -1
        pop r14
        cmp r13, r15
        jae wvb_LBB4_3
        cmp byte[r13], 40
        jne wvb_LBB4_3
        dec r15
        inc r13
        lea r12, [rbp - 64]
        mov qword[r12], r13
        mov qword[r12 + 8], r15
        xor r15d, r15d
wvb_LBB4_42:
        mov ebx, ecx
        sub ebx, 1
        jb wvb_LBB4_50
        mov r13d, ecx
        mov rdi, r12
        xor esi, esi
        call bg_component
        test eax, eax
        js wvb_LBB4_49
        mov ecx, r15d
        shl ecx, 8
        mov r15d, eax
        or r15d, ecx
        mov r14, qword[rbp - 64]
        mov rdi, r12
        call bg_skip
        cmp r13d, 1
        mov ecx, ebx
        je wvb_LBB4_42
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jae wvb_LBB4_48
        cmp byte[rax], 44
        jne wvb_LBB4_48
        inc rax
        mov qword[rbp - 64], rax
        mov ecx, ebx
        jmp wvb_LBB4_42
wvb_LBB4_48:
        mov ecx, ebx
        cmp rax, r14
        jne wvb_LBB4_42
wvb_LBB4_49:
        push -1
        jmp wvb_LBB4_2
wvb_LBB4_50:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov ebx, 255
        cmp rax, rcx
        jae wvb_LBB4_55
        movzx edx, byte[rax]
        cmp edx, 47
        je wvb_LBB4_53
        cmp edx, 44
        jne wvb_LBB4_55
wvb_LBB4_53:
        inc rax
        lea rdi, [rbp - 64]
        mov qword[rdi], rax
        push 1
        pop rsi
        call bg_component
        test eax, eax
        push -1
        pop r14
        js wvb_LBB4_3
        mov ebx, eax
        lea r12, [rbp - 64]
        mov rdi, r12
        call bg_skip
        mov rax, qword[r12]
        mov rcx, qword[r12 + 8]
        jmp wvb_LBB4_56
wvb_LBB4_55:
        push -1
        pop r14
wvb_LBB4_56:
        cmp rax, rcx
        jne wvb_LBB4_3
        mov edi, r15d
        mov esi, ebx
        mov edx, dword[rbp - 44]
        call bg_blend
wvb_LBB4_58:
        mov r14d, eax
        jmp wvb_LBB4_3
wv_bg_property:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov qword[rbp - 80], rsi
        mov ebx, edx
        add rbx, rsi
        mov qword[rbp - 72], rbx
        cmp edx, 65535
        jbe wvb_LBB5_2
wvb_LBB5_1:
        push -1
        pop rax
        jmp wvb_LBB5_90
wvb_LBB5_2:
        mov r15, rsi
        mov dword[rbp - 60], ecx
        test ecx, ecx
        mov dword[rbp - 148], r8d
        mov dword[rbp - 108], r9d
        je wvb_LBB5_4
        mov eax, dword[rdi + 20]
        mov dword[rbp - 100], eax
        mov eax, dword[rdi + 16]
        mov dword[rbp - 88], eax
        mov eax, dword[rdi + 12]
        mov dword[rbp - 52], eax
        mov eax, dword[rdi + 8]
        mov dword[rbp - 56], eax
        mov eax, dword[rdi]
        mov dword[rbp - 112], eax
        mov eax, dword[rdi + 4]
        mov dword[rbp - 48], eax
        jmp wvb_LBB5_5
wvb_LBB5_4:
        mov dword[rbp - 112], 0
        push 3
        pop rax
        mov dword[rbp - 48], eax
        mov dword[rbp - 56], 0
        mov dword[rbp - 52], 0
        mov dword[rbp - 88], 0
        mov dword[rbp - 100], 0
wvb_LBB5_5:
        mov qword[rbp - 168], rdi
        mov ecx, dword[rbp - 60]
        test ecx, ecx
        sete al
        xor edx, edx
        cmp ecx, 4
        sete dl
        cmp ecx, 3
        sete cl
        or cl, al
        mov byte[rbp - 41], cl
        mov qword[rbp - 128], 0
        push -1
        pop rax
        push 8
        pop rcx
        mov dword[rbp - 96], eax
        mov dword[rbp - 116], eax
        mov dword[rbp - 84], 0
        mov dword[rbp - 92], 0
        mov qword[rbp - 136], 0
        mov qword[rbp - 160], 0
        mov qword[rbp - 144], 0
wvb_LBB5_6:
        mov r13, r15
        mov r15d, dword[rbp - 60]
wvb_LBB5_7:
        cmp r13, rbx
        jae wvb_LBB5_83
        lea rdi, [rbp - 80]
        mov r14d, edx
        mov r12d, ecx
        call bg_skip
        mov r13, qword[rbp - 80]
        mov rbx, qword[rbp - 72]
        cmp r13, rbx
        je wvb_LBB5_83
        mov edx, r14d
        test r15d, r15d
        jne wvb_LBB5_13
        cmp r13, rbx
        jae wvb_LBB5_13
        cmp byte[r13], 47
        jne wvb_LBB5_13
        mov ecx, r12d
        inc r13
        mov qword[rbp - 80], r13
        push 1
        pop rdx
        jmp wvb_LBB5_7
wvb_LBB5_13:
        xor eax, eax
        mov r15, r13
wvb_LBB5_14:
        cmp r15, rbx
        jae wvb_LBB5_19
        mov cl, byte[r15]
        cmp cl, 33
        jb wvb_LBB5_19
        cmp cl, 40
        je wvb_LBB5_19
        movzx ecx, cl
        cmp ecx, 47
        je wvb_LBB5_19
        inc r15
        dec rax
        jmp wvb_LBB5_14
wvb_LBB5_19:
        mov qword[rbp - 80], r15
        test rax, rax
        je wvb_LBB5_1
        mov eax, dword[rbp - 60]
        cmp eax, 1
        ja wvb_LBB5_33
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str]
        push 3
        pop rcx
        call bg_eq
        cmp r15, rbx
        jae wvb_LBB5_28
        test eax, eax
        je wvb_LBB5_28
        cmp byte[r15], 40
        jne wvb_LBB5_28
        inc r15
        mov qword[rbp - 80], r15
        lea rdi, [rbp - 80]
        call bg_skip
        mov rbx, qword[rbp - 80]
        mov rax, qword[rbp - 72]
        cmp rbx, rax
        jae wvb_LBB5_40
        movzx ecx, byte[rbx]
        cmp ecx, 39
        je wvb_LBB5_27
        cmp ecx, 34
        jne wvb_LBB5_40
wvb_LBB5_27:
        inc rbx
        jmp wvb_LBB5_41
wvb_LBB5_28:
        mov rdi, r13
        mov rsi, r15
        call bg_is_gradient
        test eax, eax
        je wvb_LBB5_31
        lea rdi, [rbp - 80]
        call bg_function
        test eax, eax
        je wvb_LBB5_1
        inc r15
        mov rbx, qword[rbp - 80]
        lea rsi, [rbx - 1]
        mov rdi, r15
        mov edx, dword[rbp - 108]
        call bg_gradient
        mov r15, rbx
        push 1
        pop rcx
        mov qword[rbp - 128], rcx
        mov dword[rbp - 116], eax
        cmp eax, -1
        mov edx, r14d
        je wvb_LBB5_1
        jmp wvb_LBB5_82
wvb_LBB5_31:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_1]
        push 4
        pop rcx
        call bg_eq
        test eax, eax
        mov eax, dword[rbp - 60]
        mov edx, r14d
        je wvb_LBB5_33
        push 1
        pop rax
        mov qword[rbp - 128], rax
        mov qword[rbp - 144], 0
        jmp wvb_LBB5_82
wvb_LBB5_33:
        test eax, -3
        jne wvb_LBB5_57
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_2]
        push 6
        pop rcx
        call bg_eq
        test eax, eax
        je wvb_LBB5_38
        push 3
wvb_LBB5_36:
        pop rax
        mov dword[rbp - 48], eax
        jmp wvb_LBB5_81
wvb_LBB5_38:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_3]
        push 9
        pop rcx
        call bg_eq
        test eax, eax
        je wvb_LBB5_53
        mov dword[rbp - 48], 0
        jmp wvb_LBB5_81
wvb_LBB5_40:
        xor ecx, ecx
wvb_LBB5_41:
        test ecx, ecx
        mov esi, ecx
        push 41
        pop rdx
        cmove esi, edx
        mov rdx, rbx
wvb_LBB5_42:
        cmp rdx, rax
        jae wvb_LBB5_45
        movzx edi, byte[rdx]
        cmp esi, edi
        je wvb_LBB5_46
        inc rdx
        jmp wvb_LBB5_42
wvb_LBB5_45:
        mov qword[rbp - 80], rdx
        test ecx, ecx
        jne wvb_LBB5_1
        jmp wvb_LBB5_48
wvb_LBB5_46:
        mov qword[rbp - 80], rdx
        test ecx, ecx
        je wvb_LBB5_48
        lea rax, [rdx + 1]
        mov qword[rbp - 80], rax
        mov r13, rdx
        jmp wvb_LBB5_50
wvb_LBB5_48:
        mov r13, rdx
        cmp rdx, rbx
        jbe wvb_LBB5_50
        lea rdx, [r13 - 1]
        cmp byte[r13 - 1], 33
        jb wvb_LBB5_48
wvb_LBB5_50:
        lea rdi, [rbp - 80]
        call bg_skip
        mov r15, qword[rbp - 80]
        cmp r15, qword[rbp - 72]
        jae wvb_LBB5_1
        cmp byte[r15], 41
        jne wvb_LBB5_1
        inc r15
        mov qword[rbp - 80], r15
        mov rax, r13
        mov qword[rbp - 160], r13
        mov qword[rbp - 144], rbx
        sub rax, rbx
        push 1
        pop rcx
        mov qword[rbp - 128], rcx
        cmp rax, 4095
        mov edx, r14d
        jg wvb_LBB5_1
        jmp wvb_LBB5_82
wvb_LBB5_53:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_4]
        mov ecx, r12d
        call bg_eq
        test eax, eax
        je wvb_LBB5_55
        push 1
        jmp wvb_LBB5_36
wvb_LBB5_55:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_5]
        push 8
        pop rcx
        call bg_eq
        test eax, eax
        mov edx, r14d
        je wvb_LBB5_57
        push 2
        pop rax
        mov dword[rbp - 48], eax
        jmp wvb_LBB5_82
wvb_LBB5_57:
        test edx, edx
        setne al
        mov rsi, qword[rbp - 136]
        cmp esi, 2
        setl cl
        and cl, al
        cmp cl, 1
        jne wvb_LBB5_61
        test esi, esi
        je wvb_LBB5_73
wvb_LBB5_59:
        mov rdi, r13
        mov rsi, r15
        push 1
        pop rdx
        lea rcx, [rbp - 104]
        call bg_measure
        test eax, eax
        je wvb_LBB5_67
        mov rax, qword[rbp - 136]
        test eax, eax
        mov esi, dword[rbp - 104]
        mov ecx, dword[rbp - 88]
        cmove ecx, esi
        lea edx, [rax + 1]
        cmove esi, eax
        jmp wvb_LBB5_76
wvb_LBB5_61:
        test edx, edx
        sete al
        cmp dword[rbp - 84], 2
        setl cl
        and al, byte[rbp - 41]
        and al, cl
        cmp al, 1
        jne wvb_LBB5_67
        mov rdi, r13
        mov rsi, r15
        xor edx, edx
        lea rcx, [rbp - 104]
        call bg_measure
        test eax, eax
        je wvb_LBB5_67
        cmp dword[rbp - 84], 0
        je wvb_LBB5_77
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_10]
        push 4
        pop rcx
        call bg_eq
        test eax, eax
        jne wvb_LBB5_66
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_11]
        push 5
        pop rcx
        call bg_eq
        test eax, eax
        je wvb_LBB5_79
wvb_LBB5_66:
        cmp dword[rbp - 92], 0
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 52]
        cmove edx, ecx
        push 1
        pop rdi
        jmp wvb_LBB5_80
wvb_LBB5_67:
        cmp dword[rbp - 60], 0
        jne wvb_LBB5_1
        cmp r15, rbx
        jae wvb_LBB5_72
        cmp byte[r15], 40
        jne wvb_LBB5_72
        lea rdi, [rbp - 80]
        call bg_function
        test eax, eax
        je wvb_LBB5_1
        mov r15, qword[rbp - 80]
wvb_LBB5_72:
        mov rdi, r13
        mov rsi, r15
        mov edx, dword[rbp - 108]
        xor ecx, ecx
        call bg_color_word
        cmp eax, -1
        mov ecx, dword[rbp - 96]
        cmovne ecx, eax
        mov dword[rbp - 96], ecx
        jmp wvb_LBB5_81
wvb_LBB5_73:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_6]
        push 7
        pop rcx
        call bg_eq
        xor esi, esi
        mov ecx, -2001
        test eax, eax
        je wvb_LBB5_75
        push 2
        pop rdx
        jmp wvb_LBB5_76
wvb_LBB5_75:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_7]
        push 5
        pop rcx
        call bg_eq
        xor esi, esi
        mov ecx, -2002
        push 2
        pop rdx
        test eax, eax
        je wvb_LBB5_59
wvb_LBB5_76:
        mov eax, edx
        mov qword[rbp - 136], rax
        mov dword[rbp - 88], ecx
        mov dword[rbp - 100], esi
        jmp wvb_LBB5_81
wvb_LBB5_77:
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_8]
        push 3
        pop rcx
        call bg_eq
        push -51
        pop rsi
        mov ecx, esi
        push 1
        pop rdi
        mov edx, esi
        test eax, eax
        jne wvb_LBB5_80
        mov rdi, r13
        mov rsi, r15
        lea rdx, [wvb_L_str_9]
        push 6
        pop rcx
        call bg_eq
        mov edi, eax
        push -51
        pop rdx
        mov ecx, edx
        jmp wvb_LBB5_80
wvb_LBB5_79:
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 52]
        mov edi, dword[rbp - 92]
wvb_LBB5_80:
        mov esi, dword[rbp - 84]
        mov dword[rbp - 92], edi
        cmp edi, esi
        mov eax, dword[rbp - 104]
        cmove ecx, eax
        mov dword[rbp - 56], ecx
        cmovne edx, eax
        mov dword[rbp - 52], edx
        inc esi
        mov dword[rbp - 84], esi
wvb_LBB5_81:
        mov edx, r14d
wvb_LBB5_82:
        mov rbx, qword[rbp - 72]
        mov ecx, r12d
        jmp wvb_LBB5_6
wvb_LBB5_83:
        test r15d, r15d
        setne al
        cmp dword[rbp - 128], 0
        sete cl
        test al, cl
        mov edx, dword[rbp - 56]
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 168]
        jne wvb_LBB5_88
        mov r8, qword[rbp - 144]
        mov r9, qword[rbp - 160]
        sub r9d, r8d
        test r8, r8
        cmove r9, r8
        xor eax, eax
wvb_LBB5_85:
        cmp r9, rax
        je wvb_LBB5_87
        mov cl, byte[r8 + rax]
        mov byte[rdi + rax + 28], cl
        inc rax
        jmp wvb_LBB5_85
wvb_LBB5_87:
        mov byte[rdi + r9 + 28], 0
        mov eax, dword[rbp - 148]
        mov dword[rdi + 24], eax
wvb_LBB5_88:
        mov eax, dword[rbp - 112]
        mov dword[rdi], eax
        mov eax, dword[rbp - 48]
        mov dword[rdi + 4], eax
        mov dword[rdi + 8], edx
        mov dword[rdi + 12], esi
        mov eax, dword[rbp - 88]
        mov dword[rdi + 16], eax
        mov eax, dword[rbp - 100]
        mov dword[rdi + 20], eax
        mov eax, dword[rbp - 116]
        test eax, eax
        jns wvb_LBB5_90
        mov ecx, dword[rbp - 96]
        mov eax, ecx
        not eax
        or r15d, eax
        push -2
        pop rax
        cmovne eax, ecx
wvb_LBB5_90:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bg_skip:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 8]
wvb_LBB6_1:
        cmp rax, rcx
        jae wvb_LBB6_4
        cmp byte[rax], 32
        ja wvb_LBB6_4
        inc rax
        mov qword[rdi], rax
        jmp wvb_LBB6_1
wvb_LBB6_4:
        pop rbp
        ret
bg_eq:
        push rbp
        mov rbp, rsp
        sub rsi, rdi
        movsxd rax, ecx
        cmp rsi, rax
        jne wvb_LBB7_4
        mov ecx, ecx
        xor esi, esi
        push 1
        pop rax
wvb_LBB7_2:
        cmp ecx, esi
        je wvb_LBB7_5
        movzx r8d, byte[rdi + rsi]
        or r8d, 32
        movsx r9d, byte[rdx + rsi]
        inc rsi
        cmp r8d, r9d
        je wvb_LBB7_2
wvb_LBB7_4:
        xor eax, eax
wvb_LBB7_5:
        pop rbp
        ret
bg_measure:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13, rcx
        mov r15d, edx
        mov r14, rsi
        mov r12, rdi
        test edx, edx
        je wvb_LBB8_3
        lea rdx, [wvb_L_str_19]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        xor ebx, ebx
        test eax, eax
        jne wvb_LBB8_28
wvb_LBB8_2:
        xor esi, esi
wvb_LBB8_11:
        mov qword[rbp - 48], r13
        xor ecx, ecx
        xor ebx, ebx
wvb_LBB8_12:
        lea r13, [r12 + rcx]
        cmp r13, r14
        jae wvb_LBB8_17
        movzx eax, byte[r13]
        lea edx, [rax - 48]
        cmp dl, 9
        ja wvb_LBB8_17
        imul edx, ebx, 10
        lea ebx, [rdx + rax]
        add ebx, -48
        cmp ebx, 32768
        jg wvb_LBB8_15
        inc rcx
        jmp wvb_LBB8_12
wvb_LBB8_3:
        lea rdx, [wvb_L_str_10]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        push -1
        pop rbx
        test eax, eax
        jne wvb_LBB8_28
        lea rdx, [wvb_L_str_8]
        push 3
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        test eax, eax
        jne wvb_LBB8_28
        lea rdx, [wvb_L_str_20]
        push 6
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        test eax, eax
        je wvb_LBB8_7
        push -51
        pop rbx
        jmp wvb_LBB8_28
wvb_LBB8_17:
        xor eax, eax
        test ecx, ecx
        je wvb_LBB8_29
        test r15d, r15d
        je wvb_LBB8_20
        test ebx, ebx
        je wvb_LBB8_29
wvb_LBB8_20:
        lea rdx, [wvb_L_str_21]
        push 1
        pop rcx
        mov rdi, r13
        mov r12, rsi
        mov rsi, r14
        call bg_eq
        test eax, eax
        sete al
        test r15d, r15d
        push 100
        pop rcx
        mov edx, 1000
        cmove edx, ecx
        cmp ebx, edx
        jg wvb_LBB8_23
        mov rsi, r12
        or al, sil
        test al, 1
        jne wvb_LBB8_23
        not ebx
        mov eax, ebx
        jmp wvb_LBB8_27
wvb_LBB8_15:
        xor eax, eax
        jmp wvb_LBB8_29
wvb_LBB8_23:
        lea rdx, [wvb_L_str_22]
        push 2
        pop rcx
        mov rdi, r13
        mov rsi, r14
        call bg_eq
        test eax, eax
        je wvb_LBB8_25
        mov eax, ebx
        mov rsi, r12
        jmp wvb_LBB8_27
wvb_LBB8_7:
        lea rdx, [wvb_L_str_11]
        push 5
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        push -101
        pop rbx
        test eax, eax
        jne wvb_LBB8_28
        lea rdx, [wvb_L_str_9]
        push 6
        pop rcx
        mov rdi, r12
        mov rsi, r14
        call bg_eq
        test eax, eax
        jne wvb_LBB8_28
        cmp r12, r14
        jae wvb_LBB8_2
        xor esi, esi
        cmp byte[r12], 45
        sete sil
        add r12, rsi
        jmp wvb_LBB8_11
wvb_LBB8_25:
        xor eax, eax
        cmp r13, r14
        jne wvb_LBB8_29
        test ebx, ebx
        mov rsi, r12
        jne wvb_LBB8_29
wvb_LBB8_27:
        mov ebx, -4096
        sub ebx, eax
        test sil, sil
        cmove ebx, eax
        mov r13, qword[rbp - 48]
wvb_LBB8_28:
        mov dword[r13], ebx
        push 1
        pop rax
wvb_LBB8_29:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wv_bg_paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r10d, ecx
        mov qword[rbp - 112], rdx
        mov rbx, rdi
        movzx r11d, byte[rdi + 23]
        add r11d, dword[rdi]
        mov edi, dword[rdi + 4]
        mov r14d, dword[rbx + 8]
        movzx eax, byte[rbx + 20]
        sub r14d, r9d
        add r14d, eax
        movzx eax, byte[rbx + 21]
        sub edi, eax
        mov r12d, dword[rbx + 12]
        movzx eax, byte[rbx + 22]
        add eax, r9d
        sub r12d, eax
        mov ecx, r12d
        sub ecx, r14d
        mov r15d, edi
        sub r15d, r11d
        mov r13d, dword[rsi + 36]
        setle al
        mov dword[rbp - 48], ecx
        test ecx, ecx
        setle cl
        test r13d, r13d
        setle dl
        or dl, al
        mov qword[rbp - 80], rsi
        mov eax, dword[rsi + 40]
        test eax, eax
        setle sil
        or sil, dl
        or sil, cl
        jne wvb_LBB9_25
        mov rcx, qword[rbp - 80]
        cmp dword[rcx + 16], 0
        jle wvb_LBB9_25
        mov rcx, qword[rbp - 80]
        cmp dword[rcx + 20], 0
        jle wvb_LBB9_25
        mov dword[rbp - 88], r12d
        mov dword[rbp - 60], r14d
        mov dword[rbp - 56], edi
        mov edx, r13d
        mov r12d, eax
        mov edi, dword[rbx + 40]
        mov eax, edi
        and eax, -2
        cmp eax, -2002
        mov dword[rbp - 96], r10d
        mov dword[rbp - 104], r11d
        jne wvb_LBB9_7
        mov eax, r15d
        imul rax, r12
        mov r9d, dword[rbp - 48]
        mov ecx, r9d
        imul rcx, rdx
        cmp rax, rcx
        mov r13, rdx
        setae dl
        cmp edi, -2002
        setne sil
        cmp dl, sil
        je wvb_LBB9_9
        xor edx, edx
        div r13
        mov r9, rax
        cmp rax, 1
        adc r9, 0
        mov eax, 1073741823
        cmp r9, rax
        cmovae r9, rax
        mov esi, r15d
        jmp wvb_LBB9_6
wvb_LBB9_7:
        mov qword[rbp - 120], rdx
        mov dword[rbp - 72], r8d
        mov esi, r15d
        call bg_axis
        mov r14d, eax
        mov edi, dword[rbx + 44]
        mov esi, dword[rbp - 48]
        call bg_axis
        mov rsi, r14
        mov r9d, eax
        test esi, esi
        je wvb_LBB9_10
        test r9d, r9d
        mov r8d, dword[rbp - 72]
        mov r14d, dword[rbp - 56]
        je wvb_LBB9_13
        jmp wvb_LBB9_14
wvb_LBB9_9:
        mov rax, rcx
        xor edx, edx
        div r12
        mov rsi, rax
        cmp rax, 1
        adc rsi, 0
        mov eax, 1073741823
        cmp rsi, rax
        cmovae rsi, rax
wvb_LBB9_6:
        mov r14d, dword[rbp - 56]
        jmp wvb_LBB9_14
wvb_LBB9_10:
        test r9d, r9d
        mov r14d, dword[rbp - 56]
        je wvb_LBB9_12
        movsxd rax, r9d
        imul rax, qword[rbp - 120]
        cqo
        idiv r12
        cmp rax, 2
        push 1
        pop rsi
        cmovge rsi, rax
        mov eax, 1073741823
        cmp rsi, rax
        cmovge rsi, rax
        mov r8d, dword[rbp - 72]
        jmp wvb_LBB9_14
wvb_LBB9_12:
        mov esi, r13d
        mov r8d, dword[rbp - 72]
wvb_LBB9_13:
        movsxd rax, esi
        imul rax, r12
        cqo
        idiv qword[rbp - 120]
        cmp rax, 2
        push 1
        pop r9
        cmovge r9, rax
        mov eax, 1073741823
        cmp r9, rax
        cmovge r9, rax
wvb_LBB9_14:
        mov qword[rbp - 56], rsi
        test esi, esi
        jle wvb_LBB9_25
        test r9d, r9d
        jle wvb_LBB9_25
        mov edi, dword[rbx + 32]
        sub r15d, dword[rbp - 56]
        mov esi, r15d
        mov r15d, r8d
        mov r13, r9
        call bg_axis
        mov r12d, eax
        mov edi, dword[rbx + 36]
        mov qword[rbp - 72], r13
        mov esi, dword[rbp - 48]
        sub esi, r13d
        call bg_axis
        mov esi, dword[rbp - 96]
        cmp r14d, esi
        cmovge r14d, esi
        mov ecx, dword[rbp - 88]
        cmp ecx, r15d
        cmovl r15d, ecx
        xor ecx, ecx
        mov edi, dword[rbp - 60]
        test edi, edi
        mov edx, 0
        cmovg edx, edi
        add eax, edi
        mov dword[rbp - 60], eax
        mov eax, dword[rbp - 104]
        test eax, eax
        cmovg ecx, eax
        mov qword[rbp - 88], rcx
        add r12d, eax
        movsxd r13, r14d
        movsxd rax, r15d
        mov qword[rbp - 104], rax
        movsxd rsi, esi
        mov rax, rsi
        imul rax, rdx
        mov rcx, qword[rbp - 112]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 48], rax
        shl rsi, 2
        mov qword[rbp - 96], rsi
        neg r12d
wvb_LBB9_17:
        cmp rdx, qword[rbp - 104]
        mov rsi, qword[rbp - 72]
        jge wvb_LBB9_25
        mov qword[rbp - 112], rdx
        mov edi, edx
        sub edi, dword[rbp - 60]
        mov r14, rbx
        mov edx, dword[rbx + 28]
        and edx, 2
        mov rax, qword[rbp - 80]
        mov ecx, dword[rax + 20]
        call bg_sample
        test eax, eax
        js wvb_LBB9_24
        mov rdx, qword[rbp - 80]
        movsxd rcx, dword[rdx + 16]
        movsxd rbx, eax
        imul rbx, rcx
        shl rbx, 2
        add rbx, qword[rdx]
        mov r15, qword[rbp - 88]
wvb_LBB9_20:
        cmp r15, r13
        jge wvb_LBB9_24
        lea edi, [r12 + r15]
        mov edx, dword[r14 + 28]
        and edx, 1
        mov rax, qword[rbp - 80]
        mov ecx, dword[rax + 16]
        mov rsi, qword[rbp - 56]
        call bg_sample
        test eax, eax
        js wvb_LBB9_23
        mov eax, eax
        mov eax, dword[rbx + 4*rax]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4*r15], eax
wvb_LBB9_23:
        inc r15
        jmp wvb_LBB9_20
wvb_LBB9_24:
        mov rdx, qword[rbp - 112]
        inc rdx
        mov rax, qword[rbp - 48]
        add rax, qword[rbp - 96]
        mov qword[rbp - 48], rax
        mov rbx, r14
        jmp wvb_LBB9_17
wvb_LBB9_25:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bg_axis:
        push rbp
        mov rbp, rsp
        cmp edi, -4096
        jg wvb_LBB10_2
        add edi, 4096
        jmp wvb_LBB10_4
wvb_LBB10_2:
        test edi, edi
        jns wvb_LBB10_4
        movsxd rax, esi
        not edi
        imul rdi, rax
        push 100
        pop rcx
        mov rax, rdi
        cqo
        idiv rcx
        mov rcx, 107374182399
        cmp rdi, rcx
        mov edi, 1073741823
        cmovle edi, eax
wvb_LBB10_4:
        mov eax, edi
        pop rbp
        ret
bg_sample:
        push rbp
        mov rbp, rsp
        cmp edi, esi
        jb wvb_LBB11_4
        test edx, edx
        je wvb_LBB11_2
        mov eax, edi
        cdq
        idiv esi
        mov edi, edx
        sar edi, 31
        and edi, esi
        add edi, edx
wvb_LBB11_4:
        movsxd rdx, edi
        movsxd rax, ecx
        imul rax, rdx
        mov ecx, esi
        cqo
        idiv rcx
wvb_LBB11_5:
        pop rbp
        ret
wvb_LBB11_2:
        push -1
        pop rax
        jmp wvb_LBB11_5
bg_blend:
        push rbp
        mov rbp, rsp
        test esi, esi
        je wvb_LBB12_1
        cmp esi, 255
        je wvb_LBB12_6
        mov r8d, edx
        mov r9d, 255
        mov r10d, 255
        sub r10d, esi
        xor ecx, ecx
        xor r11d, r11d
wvb_LBB12_4:
        cmp ecx, 23
        ja wvb_LBB12_5
        mov eax, edi
        shr eax, cl
        and eax, r9d
        mov edx, r8d
        shr edx, cl
        and edx, r9d
        imul edx, r10d
        imul eax, esi
        add eax, edx
        xor edx, edx
        div r9d
        shl eax, cl
        or r11d, eax
        add ecx, 8
        jmp wvb_LBB12_4
wvb_LBB12_1:
        push -2
        pop rdi
        jmp wvb_LBB12_6
wvb_LBB12_5:
        mov edi, r11d
wvb_LBB12_6:
        mov eax, edi
        pop rbp
        ret
bg_component:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call bg_skip
        mov rdx, qword[rbx]
        mov rcx, qword[rbx + 8]
        xor eax, eax
        xor esi, esi
wvb_LBB13_1:
        cmp rdx, rcx
        jae wvb_LBB13_9
        movzx r8d, byte[rdx]
        lea edi, [r8 - 48]
        cmp edi, 9
        ja wvb_LBB13_4
        imul r8d, eax, 10
        add edi, r8d
        cmp eax, 1000
        cmovl eax, edi
        inc rdx
        mov qword[rbx], rdx
        inc esi
        jmp wvb_LBB13_1
wvb_LBB13_9:
        imul edi, eax, 100
        jmp wvb_LBB13_10
wvb_LBB13_4:
        imul edi, eax, 100
        cmp r8b, 46
        jne wvb_LBB13_10
        inc rdx
        mov qword[rbx], rdx
        push 10
        pop r8
        mov eax, r8d
wvb_LBB13_6:
        cmp rdx, rcx
        jae wvb_LBB13_10
        mov r9b, byte[rdx]
        add r9b, -48
        cmp r9b, 9
        ja wvb_LBB13_10
        lea r9, [rdx + 1]
        mov qword[rbx], r9
        movzx edx, byte[rdx]
        add edx, -48
        imul edx, eax
        add edi, edx
        xor edx, edx
        div r8d
        inc esi
        mov rdx, r9
        jmp wvb_LBB13_6
wvb_LBB13_10:
        test esi, esi
        je wvb_LBB13_16
        cmp rdx, rcx
        jae wvb_LBB13_14
        cmp byte[rdx], 37
        jne wvb_LBB13_14
        inc rdx
        mov qword[rbx], rdx
        imul eax, edi, 255
        mov ecx, 10000
        jmp wvb_LBB13_15
wvb_LBB13_14:
        imul eax, edi, 255
        test r14d, r14d
        cmove eax, edi
        push 100
        pop rcx
wvb_LBB13_15:
        cdq
        idiv ecx
        mov ecx, 255
        cmp eax, ecx
        cmovl ecx, eax
        mov eax, ecx
        jmp wvb_LBB13_17
wvb_LBB13_16:
        push -1
        pop rax
wvb_LBB13_17:
        pop rbx
        pop r14
        pop rbp
        ret
wvb_L_str:
        db 117,114,108,0
wvb_L_str_1:
        db 110,111,110,101,0
wvb_L_str_2:
        db 114,101,112,101,97,116,0
wvb_L_str_3:
        db 110,111,45,114,101,112,101,97,116,0
wvb_L_str_4:
        db 114,101,112,101,97,116,45,120,0
wvb_L_str_5:
        db 114,101,112,101,97,116,45,121,0
wvb_L_str_6:
        db 99,111,110,116,97,105,110,0
wvb_L_str_7:
        db 99,111,118,101,114,0
wvb_L_str_8:
        db 116,111,112,0
wvb_L_str_9:
        db 98,111,116,116,111,109,0
wvb_L_str_10:
        db 108,101,102,116,0
wvb_L_str_11:
        db 114,105,103,104,116,0
wvb_L_str_12:
        db 103,114,97,100,105,101,110,116,0
wvb_L_str_13:
        db 48,0
wvb_L_str_14:
        db 48,112,120,0
wvb_L_str_15:
        db 49,112,120,0
wvb_L_str_16:
        db 50,112,120,0
wvb_L_str_17:
        db 116,114,97,110,115,112,97,114,101,110,116,0
wvb_L_str_18:
        db 114,103,98,0
        align 16
bg_named.names:
        db 119,104,105,116,101,124,98,108,97,99,107,124,114,101,100,124,103,114,97,121,124,103,114,101,121,124,115,105,108,118,101,114,124,98,108,117,101,124,103,114,101,101,110,124,111,114,97,110,103,101,124,121,101,108,108,111,119,124,110,97,118,121,124,112,117,114,112,108,101,124,97,113,117,97,124,98,114,111,119,110,124,99,121,97,110,124,100,97,114,107,98,108,117,101,124,100,97,114,107,103,114,97,121,124,100,97,114,107,103,114,101,101,110,124,100,97,114,107,103,114,101,121,124,100,97,114,107,111,114,97,110,103,101,124,100,97,114,107,114,101,100,124,102,117,99,104,115,105,97,124,105,118,111,114,121,124,108,105,103,104,116,98,108,117,101,124,108,105,103,104,116,103,114,97,121,124,108,105,103,104,116,103,114,101,101,110,124,108,105,103,104,116,103,114,101,121,124,108,105,103,104,116,121,101,108,108,111,119,124,108,105,109,101,124,109,97,114,111,111,110,124,111,108,105,118,101,124,112,105,110,107,124,116,101,97,108,124,118,105,111,108,101,116,124,0
        align 16
bg_named.colors:
        dd 16777215
        dd 0
        dd 16711680
        dd 8421504
        dd 8421504
        dd 12632256
        dd 255
        dd 32768
        dd 16753920
        dd 16776960
        dd 128
        dd 8388736
        dd 65535
        dd 10824234
        dd 65535
        dd 139
        dd 11119017
        dd 25600
        dd 11119017
        dd 16747520
        dd 9109504
        dd 16711935
        dd 16777200
        dd 11393254
        dd 13882323
        dd 9498256
        dd 13882323
        dd 16777184
        dd 65280
        dd 8388608
        dd 8421376
        dd 16761035
        dd 32896
        dd 15631086
wvb_L_str_19:
        db 97,117,116,111,0
wvb_L_str_20:
        db 99,101,110,116,101,114,0
wvb_L_str_21:
        db 37,0
wvb_L_str_22:
        db 112,120,0
virtual at 0

end virtual
