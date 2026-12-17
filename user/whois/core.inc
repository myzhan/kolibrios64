; Generated native x86-64 assembly.
whois_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        mov r14, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        cmp rax, 1
        jne whois_LBB0_1
        lea rdi, [rbp - 368]
        mov qword[rdi], r14
        lea rsi, [launch]
        mov edx, 4096
        call token
        test eax, eax
        je whois_LBB0_31
        lea r14, [launch]
        lea rsi, [whois_L_str_6]
        mov rdi, r14
        call starts
        test eax, eax
        je whois_LBB0_11
        lea r15, [launch+7]
        jmp whois_LBB0_12
whois_LBB0_1:
        lea r12, [whois_L_str_4]
        mov rdi, r12
        call length
        mov r15d, eax
        mov rdi, r14
        call length
        mov ecx, 4096
        sub ecx, r15d
        cmp eax, ecx
        jge whois_LBB0_111
        xor edx, edx
        test r15d, r15d
        mov esi, 0
        cmovg esi, r15d
        lea rcx, [launch]
whois_LBB0_3:
        cmp rsi, rdx
        je whois_LBB0_4
        mov dil, byte[rdx + r12]
        mov byte[rdx + rcx], dil
        inc rdx
        jmp whois_LBB0_3
whois_LBB0_4:
        test eax, eax
        push -1
        pop rdx
        cmovns edx, eax
        movsxd rax, r15d
        movsxd rdx, edx
        inc rdx
        xor esi, esi
whois_LBB0_5:
        cmp rdx, rsi
        je whois_LBB0_6
        mov dil, byte[r14 + rsi]
        lea r8, [rax + rsi]
        mov byte[rcx + r8], dil
        inc rsi
        jmp whois_LBB0_5
whois_LBB0_6:
        lea rdx, [whois_L_str_5]
        lea rcx, [launch]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov rbx, rax
        shr rbx, 63
        jmp whois_LBB0_111
whois_LBB0_11:
        lea rsi, [whois_L_str_7]
        mov rdi, r14
        call starts
        test eax, eax
        lea r15, [launch+8]
        cmove r15, r14
whois_LBB0_12:
        lea rsi, [whois_L_str_8]
        mov rdi, r15
        call starts
        mov eax, eax
        lea r15, [r15 + 4*rax]
        mov rdi, r15
        call length
        lea r14, [domain]
        mov rdi, r14
        mov rsi, r15
        mov edx, eax
        call name
        test eax, eax
        je whois_LBB0_31
        mov rax, qword[rbp - 368]
whois_LBB0_14:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je whois_LBB0_113
        cmp ecx, 32
        jne whois_LBB0_16
whois_LBB0_113:
        inc rax
        jmp whois_LBB0_14
whois_LBB0_16:
        test ecx, ecx
        jne whois_LBB0_17
        cmp byte[path], 0
        je whois_LBB0_34
whois_LBB0_25:
        cmp byte[path+1], 47
        je whois_LBB0_28
        lea rdx, [path]
        cmp byte[path+2], 58
        jne whois_LBB0_29
        cmp byte[path+3], 47
        jne whois_LBB0_29
whois_LBB0_28:
        lea rdx, [path+1]
whois_LBB0_29:
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je whois_LBB0_30
        lea r14, [whois_L_str_1]
        jmp whois_LBB0_32
whois_LBB0_17:
        lea rdi, [rbp - 368]
        mov qword[rdi], rax
        lea rsi, [rbp - 96]
        push 3
        pop rdx
        call token
        test eax, eax
        je whois_LBB0_31
        lea rsi, [whois_L_str_9]
        lea rdi, [rbp - 96]
        call equal
        test eax, eax
        je whois_LBB0_31
        lea rsi, [path+1]
        lea rdi, [rbp - 368]
        mov edx, 4095
        call token
        test eax, eax
        je whois_LBB0_31
        mov rax, qword[rbp - 368]
whois_LBB0_21:
        movzx ecx, byte[rax]
        cmp ecx, 9
        je whois_LBB0_114
        cmp ecx, 32
        jne whois_LBB0_23
whois_LBB0_114:
        inc rax
        jmp whois_LBB0_21
whois_LBB0_30:
        mov byte[staged], 1
whois_LBB0_34:
        lea rax, [domain+1]
whois_LBB0_35:
        movzx ecx, byte[rax - 1]
        cmp ecx, 46
        je whois_LBB0_47
        test ecx, ecx
        je whois_LBB0_37
        jmp whois_LBB0_48
whois_LBB0_47:
        mov r14, rax
whois_LBB0_48:
        inc rax
        jmp whois_LBB0_35
whois_LBB0_37:
        lea rdi, [peers]
        lea rsi, [whois_L__const_whois_main_iana]
        push 14
        pop rdx
        call name
        xor r12d, r12d
whois_LBB0_38:
        cmp r12, 3
        je whois_LBB0_105
        imul r13, r12, 254
        lea rax, [peers]
        cmp byte[r13 + rax], 0
        je whois_LBB0_105
        lea rbx, [peers]
        add r13, rbx
        xor r15d, r15d
        mov qword[rbp - 48], r12
whois_LBB0_41:
        sub r12, 1
        jb whois_LBB0_42
        mov rdi, r13
        mov rsi, rbx
        call equal
        test eax, eax
        push 1
        pop rax
        cmovne r15d, eax
        add rbx, 254
        jmp whois_LBB0_41
whois_LBB0_42:
        test r15d, r15d
        push 10
        pop r12
        jne whois_LBB0_105
        call clock_ticks
        mov rbx, rax
        add rbx, 300
        mov rdi, r13
        call resolve_start
whois_LBB0_44:
        mov r15, rax
        test rax, rax
        jne whois_LBB0_50
        call clock_ticks
        cmp rax, rbx
        jge whois_LBB0_50
        mov rdi, r12
        push 4
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call resolve_poll
        jmp whois_LBB0_44
whois_LBB0_50:
        push 13
        pop rbx
        mov rdi, rbx
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15, r15
        jle whois_LBB0_51
        mov rdi, rbx
        push 52
        pop rsi
        mov rdx, r15
        push 43
        pop rcx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 56], rax
        test rax, rax
        jle whois_LBB0_51
        lea rax, [whois_L_str_10]
        mov qword[rbp - 96], rax
        mov qword[rbp - 88], r13
        lea rax, [whois_L_str_11]
        mov qword[rbp - 80], rax
        xor r15d, r15d
        lea r12, [rbp - 368]
        push 11
        pop r13
whois_LBB0_54:
        cmp r15, 3
        je whois_LBB0_55
        mov rbx, qword[rbp + 8*r15 - 96]
        mov rdi, rbx
        call length
        cmp byte[staged], 1
        jne whois_LBB0_62
        movsxd rcx, eax
        mov rdi, r13
        push 7
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne whois_LBB0_104
        jmp whois_LBB0_63
whois_LBB0_62:
        mov rdi, rbx
        mov esi, eax
        call console
        test eax, eax
        je whois_LBB0_104
whois_LBB0_63:
        inc r15
        jmp whois_LBB0_54
whois_LBB0_55:
        mov r15, qword[rbp - 48]
        test r15, r15
        lea rbx, [domain]
        cmove rbx, r14
        mov rdi, rbx
        call length
        test eax, eax
        mov r8d, 0
        mov edi, eax
        cmovg r8d, eax
        xor ecx, ecx
        lea rsi, [request]
whois_LBB0_56:
        cmp r8, rcx
        je whois_LBB0_57
        mov dl, byte[rbx + rcx]
        mov byte[rcx + rsi], dl
        inc rcx
        jmp whois_LBB0_56
whois_LBB0_57:
        lea rax, [r15 + 1]
        mov qword[rbp - 104], rax
        imul rcx, rax, 254
        lea rax, [peers]
        add rcx, rax
        cmp r15, 2
        cmove rcx, r12
        mov qword[rbp - 64], rcx
        movsxd rax, edi
        mov word[rax + rsi], 2573
        add edi, 2
        mov dword[rbp - 48], edi
        call clock_ticks
        mov r15, rax
        add r15, 1500
        push 13
        pop rbx
whois_LBB0_58:
        call clock_ticks
        cmp rax, r15
        jge whois_LBB0_59
        mov rdi, rbx
        push 56
        pop rsi
        xor edx, edx
        xor ecx, ecx
        mov r8, qword[rbp - 56]
        call native_call
        test rax, rax
        js whois_LBB0_104
        push 13
        pop rbx
        jne whois_LBB0_59
        push 10
        pop rdi
        push 4
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp whois_LBB0_58
whois_LBB0_59:
        xor r13d, r13d
whois_LBB0_72:
        movsxd rax, r13d
        lea rcx, [request]
        lea r12, [rcx + rax]
        mov ecx, dword[rbp - 48]
        sub ecx, eax
        movsxd rbx, ecx
whois_LBB0_68:
        cmp dword[rbp - 48], r13d
        jle whois_LBB0_75
        call clock_ticks
        cmp rax, r15
        jge whois_LBB0_75
        push 13
        pop rdi
        push 53
        pop rsi
        mov rdx, r12
        mov rcx, rbx
        mov r8, qword[rbp - 56]
        call native_call
        test rax, rax
        jg whois_LBB0_71
        cmp rax, -12
        jne whois_LBB0_104
        push 10
        pop rdi
        push 4
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp whois_LBB0_68
whois_LBB0_71:
        add r13d, eax
        jmp whois_LBB0_72
whois_LBB0_75:
        cmp dword[rbp - 48], r13d
        jne whois_LBB0_104
        and dword[referral_rank], 0
        and dword[line_used], 0
whois_LBB0_77:
        call clock_ticks
        mov r15, rax
        add r15, 1500
whois_LBB0_78:
        call clock_ticks
        cmp rax, r15
        jge whois_LBB0_104
        mov ecx, 1024
        push 13
        pop rbx
        mov rdi, rbx
        push 54
        pop rsi
        lea rdx, [buffer]
        mov r8, qword[rbp - 56]
        call native_call
        cmp rax, -12
        jne whois_LBB0_80
        push 10
        pop rdi
        push 4
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp whois_LBB0_78
whois_LBB0_80:
        mov r13, rax
        test rax, rax
        je whois_LBB0_81
        js whois_LBB0_104
        mov eax, dword[line_used]
        test r13d, r13d
        mov ebx, 0
        cmovg ebx, r13d
        xor r15d, r15d
        lea r12, [buffer]
whois_LBB0_87:
        cmp rbx, r15
        je whois_LBB0_95
        mov cl, byte[r15 + r12]
        cmp cl, 10
        jne whois_LBB0_90
        mov rdi, qword[rbp - 64]
        call referral
        and dword[line_used], 0
        xor eax, eax
        jmp whois_LBB0_94
whois_LBB0_90:
        cmp eax, 319
        jg whois_LBB0_94
        test cl, cl
        je whois_LBB0_92
        mov edx, eax
        inc eax
        mov dword[line_used], eax
        lea rsi, [line]
        mov byte[rdx + rsi], cl
        jmp whois_LBB0_94
whois_LBB0_92:
        mov dword[line_used], 320
        mov eax, 320
whois_LBB0_94:
        inc r15
        jmp whois_LBB0_87
whois_LBB0_95:
        cmp byte[staged], 0
        je whois_LBB0_96
        movsxd rcx, r13d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        je whois_LBB0_77
        jmp whois_LBB0_104
whois_LBB0_96:
        xor eax, eax
whois_LBB0_97:
        cmp rbx, rax
        je whois_LBB0_102
        mov dil, byte[rax + r12]
        cmp dil, 32
        setb cl
        cmp dil, 13
        setne dl
        lea esi, [rdi - 11]
        cmp sil, -2
        setb sil
        cmp dil, 127
        je whois_LBB0_100
        and cl, dl
        and cl, sil
        je whois_LBB0_101
whois_LBB0_100:
        mov byte[rax + r12], 46
whois_LBB0_101:
        inc rax
        jmp whois_LBB0_97
whois_LBB0_102:
        mov rdi, r12
        mov esi, r13d
        call console
        test eax, eax
        jne whois_LBB0_77
        jmp whois_LBB0_104
whois_LBB0_81:
        cmp dword[line_used], 0
        je whois_LBB0_83
        mov rdi, qword[rbp - 64]
        call referral
whois_LBB0_83:
        mov rdi, rbx
        push 55
        pop rsi
        xor edx, edx
        xor ecx, ecx
        mov r8, qword[rbp - 56]
        call native_call
        mov r12, qword[rbp - 104]
        jmp whois_LBB0_38
whois_LBB0_104:
        push 13
        pop rdi
        push 55
        pop rsi
        xor edx, edx
        xor ecx, ecx
        mov r8, qword[rbp - 56]
        call native_call
whois_LBB0_51:
        lea rbx, [whois_L_str_2]
whois_LBB0_108:
        cmp byte[staged], 1
        jne whois_LBB0_110
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
whois_LBB0_110:
        mov rdi, rbx
        call length
        mov rdi, rbx
        mov esi, eax
        call console
        push 1
        pop rax
        mov ebx, eax
        jmp whois_LBB0_111
whois_LBB0_23:
        test ecx, ecx
        jne whois_LBB0_31
        mov byte[path], 47
        jmp whois_LBB0_25
whois_LBB0_31:
        lea r14, [whois_L_str]
whois_LBB0_32:
        mov rdi, r14
        call length
        mov rdi, r14
        mov esi, eax
        call console
whois_LBB0_111:
        mov eax, ebx
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
whois_LBB0_105:
        xor ebx, ebx
        cmp byte[staged], 1
        jne whois_LBB0_111
        xor ebx, ebx
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je whois_LBB0_111
        lea rbx, [whois_L_str_3]
        jmp whois_LBB0_108
console:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        push 14
        pop r15
        push 1
        pop r12
whois_LBB1_1:
        test ebx, ebx
        je whois_LBB1_2
        movsxd rcx, ebx
        xor r13d, r13d
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call native_call
        add r14, rax
        sub ebx, eax
        test rax, rax
        jg whois_LBB1_1
        jmp whois_LBB1_4
whois_LBB1_2:
        push 1
        pop rax
        mov r13d, eax
whois_LBB1_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
whois_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne whois_LBB2_1
        pop rbp
        ret
name:
        push rbp
        mov rbp, rsp
        test edx, edx
        jle whois_LBB3_2
        mov eax, edx
        xor ecx, ecx
        cmp byte[rsi + rax - 1], 46
        sete cl
        sub edx, ecx
whois_LBB3_2:
        lea eax, [rdx - 254]
        cmp eax, -253
        jae whois_LBB3_4
whois_LBB3_3:
        xor eax, eax
whois_LBB3_21:
        pop rbp
        ret
whois_LBB3_4:
        mov ecx, edx
        xor edx, edx
        xor r8d, r8d
whois_LBB3_5:
        cmp rcx, rdx
        je whois_LBB3_16
        movzx eax, byte[rsi + rdx]
        lea r9d, [rax - 65]
        lea r10d, [rax + 32]
        cmp r9b, 26
        movzx r9d, r10b
        cmovae r9d, eax
        cmp r9b, 46
        jne whois_LBB3_10
        test r8d, r8d
        je whois_LBB3_3
        xor r8d, r8d
        cmp byte[rsi + rdx - 1], 45
        mov eax, 0
        je whois_LBB3_21
        jmp whois_LBB3_9
whois_LBB3_10:
        lea eax, [r9 - 97]
        cmp al, 26
        setb al
        lea r10d, [r9 - 48]
        cmp r10b, 10
        setb r10b
        or r10b, al
        je whois_LBB3_11
        cmp r8d, 62
        jg whois_LBB3_3
        jmp whois_LBB3_14
whois_LBB3_11:
        xor eax, eax
        cmp r9b, 45
        jne whois_LBB3_21
        test r8d, r8d
        je whois_LBB3_21
        cmp r8d, 62
        jg whois_LBB3_21
whois_LBB3_14:
        inc r8d
whois_LBB3_9:
        inc rdx
        jmp whois_LBB3_5
whois_LBB3_16:
        xor eax, eax
        test r8d, r8d
        je whois_LBB3_21
        cmp byte[rsi + rcx - 1], 45
        je whois_LBB3_21
        xor eax, eax
whois_LBB3_19:
        cmp rcx, rax
        je whois_LBB3_20
        movzx edx, byte[rsi + rax]
        lea r8d, [rdx - 65]
        lea r9d, [rdx + 32]
        cmp r8b, 26
        movzx r8d, r9b
        cmovae r8d, edx
        mov byte[rdi + rax], r8b
        inc rax
        jmp whois_LBB3_19
whois_LBB3_20:
        mov byte[rdi + rcx], 0
        push 1
        pop rax
        jmp whois_LBB3_21
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
whois_LBB4_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je whois_LBB4_4
        cmp cl, dl
        jne whois_LBB4_4
        inc rax
        jmp whois_LBB4_1
whois_LBB4_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
token:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
whois_LBB5_1:
        movzx eax, byte[rcx]
        cmp eax, 32
        je whois_LBB5_3
        cmp eax, 9
        jne whois_LBB5_4
whois_LBB5_3:
        inc rcx
        jmp whois_LBB5_1
whois_LBB5_4:
        xor r9d, r9d
        cmp al, 34
        sete r9b
        dec edx
        xor r8d, r8d
whois_LBB5_5:
        lea r10, [r9 + r8]
        movzx r11d, byte[rcx + r10]
        test r11d, r11d
        je whois_LBB5_16
        cmp al, 34
        jne whois_LBB5_11
        cmp r11b, 34
        je whois_LBB5_8
        jmp whois_LBB5_13
whois_LBB5_11:
        cmp r11d, 9
        je whois_LBB5_17
        cmp r11d, 32
        je whois_LBB5_17
whois_LBB5_13:
        cmp rdx, r8
        je whois_LBB5_14
        mov byte[rsi + r8], r11b
        inc r8
        jmp whois_LBB5_5
whois_LBB5_16:
        cmp al, 34
        jne whois_LBB5_17
whois_LBB5_14:
        xor eax, eax
        jmp whois_LBB5_19
whois_LBB5_17:
        add rcx, r9
        add rcx, r8
        jmp whois_LBB5_18
whois_LBB5_8:
        movzx edx, byte[rcx + r10 + 1]
        xor eax, eax
        cmp rdx, 32
        ja whois_LBB5_19
        mov r9, 4294967809
        bt r9, rdx
        jae whois_LBB5_19
        add rcx, r10
        inc rcx
whois_LBB5_18:
        mov byte[rsi + r8], 0
        mov qword[rdi], rcx
        xor eax, eax
        test r8, r8
        setne al
whois_LBB5_19:
        pop rbp
        ret
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
whois_LBB6_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je whois_LBB6_4
        movzx edx, byte[rdi + rax]
        lea r8d, [rdx - 65]
        lea r9d, [rdx + 32]
        cmp r8b, 26
        movzx r8d, r9b
        cmovae r8d, edx
        cmp r8b, cl
        jne whois_LBB6_4
        inc rax
        jmp whois_LBB6_1
whois_LBB6_4:
        xor eax, eax
        test cl, cl
        sete al
        pop rbp
        ret
referral:
        movsxd rax, dword[line_used]
        cmp rax, 319
        jg whois_LBB7_26
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea r14, [line]
        mov byte[rax + r14], 0
whois_LBB7_2:
        movzx eax, byte[r14]
        cmp eax, 32
        je whois_LBB7_4
        cmp eax, 9
        jne whois_LBB7_5
whois_LBB7_4:
        inc r14
        jmp whois_LBB7_2
whois_LBB7_5:
        lea rsi, [whois_L_str_12]
        mov rdi, r14
        call starts
        test eax, eax
        je whois_LBB7_7
        push 3
        pop r15
        push 23
        jmp whois_LBB7_9
whois_LBB7_7:
        lea rsi, [whois_L_str_13]
        mov rdi, r14
        call starts
        push 2
        pop r15
        test eax, eax
        je whois_LBB7_10
        push 13
whois_LBB7_9:
        pop r12
whois_LBB7_13:
        cmp r15d, dword[referral_rank]
        jle whois_LBB7_25
        add r14, r12
whois_LBB7_15:
        movzx eax, byte[r14]
        cmp eax, 32
        je whois_LBB7_17
        cmp eax, 9
        jne whois_LBB7_18
whois_LBB7_17:
        inc r14
        jmp whois_LBB7_15
whois_LBB7_18:
        mov rdi, r14
        call length
        cdqe
        mov rcx, 4294976000
whois_LBB7_19:
        mov rdx, rax
        sub rax, 1
        jb whois_LBB7_22
        movzx esi, byte[r14 + rdx - 1]
        cmp rsi, 32
        ja whois_LBB7_23
        bt rcx, rsi
        jb whois_LBB7_19
        jmp whois_LBB7_23
whois_LBB7_22:
        xor edx, edx
whois_LBB7_23:
        mov rdi, rbx
        mov rsi, r14
        call name
        test eax, eax
        je whois_LBB7_25
        mov dword[referral_rank], r15d
whois_LBB7_25:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
whois_LBB7_26:
        ret
whois_LBB7_10:
        lea rsi, [whois_L_str_14]
        mov rdi, r14
        call starts
        push 6
        pop r12
        test eax, eax
        jne whois_LBB7_13
        lea rsi, [whois_L_str_15]
        mov rdi, r14
        call starts
        test eax, eax
        je whois_LBB7_25
        push 1
        pop r15
        jmp whois_LBB7_13
whois_L_str:
        db 85,115,97,103,101,58,32,119,104,111,105,115,32,100,111,109,97,105,110,32,91,45,102,32,102,105,108,101,93,10,0
whois_L_str_1:
        db 87,72,79,73,83,58,32,99,111,117,108,100,32,110,111,116,32,111,112,101,110,32,111,117,116,112,117,116,32,102,105,108,101,46,10,0
whois_L__const_whois_main_iana:
        db 119,104,111,105,115,46,105,97,110,97,46,111,114,103,0
whois_L_str_2:
        db 87,72,79,73,83,58,32,68,78,83,32,108,111,111,107,117,112,32,111,114,32,84,67,80,32,113,117,101,114,121,32,102,97,105,108,101,100,46,10,0
whois_L_str_3:
        db 87,72,79,73,83,58,32,99,111,117,108,100,32,110,111,116,32,99,111,109,109,105,116,32,111,117,116,112,117,116,32,102,105,108,101,46,10,0
whois_L_str_4:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,87,72,79,73,83,46,66,73,78,32,0
whois_L_str_5:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
whois_L_str_6:
        db 104,116,116,112,58,47,47,0
whois_L_str_7:
        db 104,116,116,112,115,58,47,47,0
whois_L_str_8:
        db 119,119,119,46,0
whois_L_str_9:
        db 45,102,0
whois_L_str_10:
        db 10,82,101,115,112,111,110,115,101,32,102,114,111,109,32,0
whois_L_str_11:
        db 58,10,0
whois_L_str_12:
        db 114,101,103,105,115,116,114,97,114,32,119,104,111,105,115,32,115,101,114,118,101,114,58,0
whois_L_str_13:
        db 119,104,111,105,115,32,115,101,114,118,101,114,58,0
whois_L_str_14:
        db 119,104,111,105,115,58,0
whois_L_str_15:
        db 114,101,102,101,114,58,0
virtual at whois_bss
        align 16
path:
        rb 4096
        align 4
staged:
        rb 1
        align 16
domain:
        rb 254
        align 16
peers:
        rb 762
        align 16
launch:
        rb 4096
        align 16
request:
        rb 256
        align 4
referral_rank:
        rb 4
        align 4
line_used:
        rb 4
        align 16
buffer:
        rb 1024
        align 16
line:
        rb 320
end virtual
