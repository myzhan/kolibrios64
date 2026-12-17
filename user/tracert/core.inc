; Generated native x86-64 assembly.
tracert_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne tracert_LBB0_1
        cmp byte[rbx], 0
        je tracert_LBB0_4
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trace
tracert_LBB0_1:
        lea r15, [launch]
        lea rsi, [tracert_L_str]
        mov rdi, r15
        call text
        mov r14, rax
        mov rdi, rbx
        call length
        cdqe
        sub r15, r14
        add r15, 4096
        cmp r15, rax
        jle tracert_LBB0_2
        mov rdi, r14
        mov rsi, rbx
        call text
        lea rdx, [tracert_L_str_1]
        lea rcx, [launch]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov rbx, rax
        shr rbx, 63
        jmp tracert_LBB0_22
tracert_LBB0_2:
        push 1
        pop rbx
        jmp tracert_LBB0_22
tracert_LBB0_4:
        lea rdi, [tracert_L_str_2]
        call write
        lea rdi, [tracert_L_str_17]
        xor ebx, ebx
        lea r12, [rbp - 42]
        push 1
        pop r13
        lea r15, [name]
tracert_LBB0_5:
        call write
        test eax, eax
        je tracert_LBB0_22
tracert_LBB0_6:
        xor r14d, r14d
tracert_LBB0_7:
        and word[rbp - 42], 0
        push 14
        pop rdi
        xor esi, esi
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne tracert_LBB0_19
        mov al, byte[rbp - 42]
        movzx edx, al
        cmp edx, 8
        je tracert_LBB0_15
        cmp edx, 4
        je tracert_LBB0_19
        movsxd rcx, r14d
        cmp edx, 10
        je tracert_LBB0_18
        cmp edx, 13
        je tracert_LBB0_18
        cmp edx, 27
        je tracert_LBB0_19
        lea edx, [rax - 32]
        cmp dl, 95
        setb dl
        cmp r14d, 253
        setl sil
        and sil, dl
        cmp sil, 1
        jne tracert_LBB0_7
        inc r14d
        mov byte[rcx + r15], al
        mov rdi, r12
        jmp tracert_LBB0_17
tracert_LBB0_15:
        test r14d, r14d
        je tracert_LBB0_6
        dec r14d
        lea rdi, [tracert_L_str_18]
tracert_LBB0_17:
        call write
        jmp tracert_LBB0_7
tracert_LBB0_18:
        mov byte[rcx + r15], 0
        lea rdi, [tracert_L_str_13]
        call write
        test r14d, r14d
        je tracert_LBB0_19
        mov rdi, r15
        call trace
        lea rdi, [tracert_L_str_17]
        jmp tracert_LBB0_5
tracert_LBB0_19:
        xor ebx, ebx
tracert_LBB0_22:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov rax, rdi
tracert_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je tracert_LBB1_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp tracert_LBB1_1
tracert_LBB1_3:
        mov byte[rax], 0
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
tracert_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne tracert_LBB2_1
        pop rbp
        ret
trace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rdi
        call length
        test eax, eax
        sete cl
        cmp eax, 254
        setge dl
        or dl, cl
        push 1
        pop r15
        jne tracert_LBB3_11
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
tracert_LBB3_2:
        cmp rax, rcx
        je tracert_LBB3_6
        mov dl, byte[rbx + rcx]
        mov esi, edx
        or sil, 32
        add sil, -123
        cmp sil, -27
        ja tracert_LBB3_5
        lea esi, [rdx - 58]
        cmp sil, -10
        setb sil
        add dl, -47
        cmp dl, -2
        setb dl
        test sil, dl
        jne tracert_LBB3_11
tracert_LBB3_5:
        inc rcx
        jmp tracert_LBB3_2
tracert_LBB3_6:
        mov rdi, rbx
        call resolve_start
        mov r15, rax
        call clock_ticks
        mov r14, rax
        add r14, 300
        push 4
        pop r13
        push 2
        pop r12
tracert_LBB3_7:
        test r15, r15
        jne tracert_LBB3_10
        call clock_ticks
        cmp rax, r14
        jge tracert_LBB3_10
        push 10
        pop rdi
        mov rsi, r13
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call resolve_poll
        mov r15, rax
        jmp tracert_LBB3_7
tracert_LBB3_10:
        xor r14d, r14d
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15, r15
        cmovg r14, r15
        test r14d, r14d
        push 1
        pop r15
        je tracert_LBB3_11
        lea rdi, [tracert_L_str_4]
        call write
        test eax, eax
        je tracert_LBB3_84
        mov rdi, rbx
        call write
        test eax, eax
        je tracert_LBB3_84
        lea rbx, [line]
        lea rsi, [tracert_L_str_5]
        mov rdi, rbx
        call text
        mov rdi, rax
        mov esi, r14d
        call ipv4
        lea rsi, [tracert_L_str_6]
        mov rdi, rax
        call text
        mov rdi, rbx
        call write
        test eax, eax
        je tracert_LBB3_84
        mov r13d, r14d
        push 1
        pop rbx
        push 10
        pop r12
        push 4
        pop r14
        push 2
        pop r15
        mov qword[rbp - 56], r13
tracert_LBB3_16:
        cmp rbx, 31
        je tracert_LBB3_81
        push 13
        pop rdi
        push 111
        pop rsi
        mov rdx, r13
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js tracert_LBB3_18
        mov qword[rbp - 80], rbx
tracert_LBB3_20:
        lea rdi, [rbp - 160]
        call trace_result
        cmp rax, 1
        jne tracert_LBB3_22
        mov rdi, r12
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp tracert_LBB3_20
tracert_LBB3_22:
        mov rbx, rax
        lea rdi, [line]
        mov rsi, qword[rbp - 80]
        call number
        mov rdi, rax
        lea rsi, [tracert_L_str_8]
        call text
        lea rcx, [rbx - 4]
        cmp rcx, 2
        jb tracert_LBB3_26
        cmp rbx, 2
        je tracert_LBB3_26
        cmp rbx, 3
        jne tracert_LBB3_80
        mov rdi, rax
        lea rsi, [tracert_L_str_9]
        call text
        jmp tracert_LBB3_75
tracert_LBB3_26:
        imul rsi, qword[rbp - 160], 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [tracert_L_str_10]
        call text
        mov esi, dword[rbp - 152]
        mov rdi, rax
        call ipv4
        mov rdi, rax
        lea rsi, [tracert_L_str_11]
        call text
        cmp rbx, 5
        jne tracert_LBB3_28
        mov rdi, rax
        lea rsi, [tracert_L_str_12]
        call text
        mov rsi, qword[rbp - 144]
        mov rdi, rax
        call number
tracert_LBB3_28:
        mov qword[rbp - 128], rax
        mov rdi, rax
        lea rsi, [tracert_L_str_13]
        call text
        cmp rbx, 3
        je tracert_LBB3_75
        mov eax, dword[rbp - 152]
        mov dword[rbp - 64], eax
        push 13
        pop rdi
        push 25
        pop rsi
        lea rdx, [rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js tracert_LBB3_74
        cmp dword[rbp - 100], 0
        je tracert_LBB3_74
        push 13
        pop rdi
        push 21
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js tracert_LBB3_74
        mov r13, rax
        call clock_ticks
        xor rax, r13
        mov byte[ptr_query], ah
        mov byte[ptr_query+1], al
        mov al, 1
        mov byte[ptr_query+2], al
        mov byte[ptr_query+5], al
        mov esi, dword[rbp - 64]
        bswap esi
        lea r13, [reversed_host]
        mov rdi, r13
        call ipv4
        mov rdi, rax
        lea rsi, [tracert_L_str_16]
        call text
        mov rax, r13
        push 12
        pop r8
        lea rdi, [ptr_query]
tracert_LBB3_33:
        mov sil, byte[rax]
        movsxd rcx, r8d
        test sil, sil
        je tracert_LBB3_72
        lea r9, [rcx + rdi]
        inc r9
        xor edx, edx
tracert_LBB3_35:
        test sil, sil
        je tracert_LBB3_38
        movzx r8d, sil
        cmp r8d, 46
        je tracert_LBB3_38
        mov byte[r9 + rdx], sil
        mov sil, byte[rax + rdx + 1]
        inc rdx
        jmp tracert_LBB3_35
tracert_LBB3_38:
        lea r8d, [rcx + rdx]
        inc r8d
        mov byte[rcx + rdi], dl
        cmp byte[rax + rdx], 1
        lea rax, [rax + rdx]
        sbb rax, -1
        jmp tracert_LBB3_33
tracert_LBB3_72:
        mov dword[rcx + rdi], 786432
        lea esi, [rcx + 5]
        mov byte[rcx + rdi + 4], 1
        mov edx, dword[rbp - 100]
        mov dword[rbp - 48], esi
        call ptr_send
        test rax, rax
        js tracert_LBB3_73
        call clock_ticks
        add rax, 100
        mov qword[rbp - 64], rax
        movsxd rax, dword[rbp - 48]
        mov qword[rbp - 120], rax
tracert_LBB3_40:
        call clock_ticks
        cmp rax, qword[rbp - 64]
        jge tracert_LBB3_73
        lea rdi, [ptr_answer]
        mov esi, 1472
        lea rdx, [rbp - 88]
        call ptr_recv
        mov r13, rax
        test rax, rax
        js tracert_LBB3_66
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 100]
        jne tracert_LBB3_67
        cmp dword[rbp - 84], 53
        jne tracert_LBB3_67
        cmp dword[rbp - 48], r13d
        jg tracert_LBB3_67
        movzx eax, word[ptr_answer]
        rol ax, 8
        movzx eax, ax
        movzx ecx, word[ptr_query]
        rol cx, 8
        movzx ecx, cx
        cmp eax, ecx
        jne tracert_LBB3_67
        movzx eax, byte[ptr_answer+2]
        shl eax, 8
        movzx ecx, byte[ptr_answer+3]
        or ecx, eax
        and ecx, 64015
        cmp ecx, 32768
        jne tracert_LBB3_67
        movzx eax, word[ptr_answer+4]
        rol ax, 8
        cmp ax, 1
        jne tracert_LBB3_67
        push 12
        pop rax
tracert_LBB3_49:
        cmp rax, qword[rbp - 120]
        jge tracert_LBB3_51
        lea rcx, [ptr_answer]
        mov cl, byte[rax + rcx]
        lea rdx, [ptr_query]
        cmp cl, byte[rax + rdx]
        lea rax, [rax + 1]
        je tracert_LBB3_49
tracert_LBB3_66:
        test r13, r13
        sets al
        cmp r13, -12
        setne cl
        test al, cl
        jne tracert_LBB3_73
tracert_LBB3_67:
        mov rdi, r12
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp tracert_LBB3_40
tracert_LBB3_51:
        movzx eax, word[ptr_answer+6]
        rol ax, 8
        movzx eax, ax
        mov r9d, dword[rbp - 48]
tracert_LBB3_52:
        sub eax, 1
        mov dword[rbp - 44], eax
        jb tracert_LBB3_66
        mov edi, r13d
        mov esi, r9d
        call dns_name
        test eax, eax
        js tracert_LBB3_66
        mov r8d, eax
        mov eax, r13d
        sub eax, r8d
        cmp eax, 10
        jl tracert_LBB3_66
        xor eax, eax
tracert_LBB3_56:
        lea rcx, [reversed_host]
        mov dl, byte[rax + rcx]
        test dl, dl
        je tracert_LBB3_59
        lea rcx, [ptr_name]
        cmp dl, byte[rax + rcx]
        jne tracert_LBB3_59
        inc rax
        jmp tracert_LBB3_56
tracert_LBB3_59:
        mov ecx, r8d
        lea rsi, [ptr_answer]
        movzx esi, word[rcx + rsi + 8]
        rol si, 8
        movzx r9d, si
        add r8d, 10
        mov esi, r13d
        sub esi, r8d
        cmp r9d, esi
        jg tracert_LBB3_66
        lea rsi, [ptr_name]
        cmp dl, byte[rax + rsi]
        jne tracert_LBB3_63
        lea rax, [ptr_answer]
        movzx eax, word[rcx + rax]
        rol ax, 8
        movzx eax, ax
        cmp eax, 12
        jne tracert_LBB3_63
        lea rax, [ptr_answer]
        movzx eax, word[rcx + rax + 2]
        rol ax, 8
        movzx eax, ax
        cmp eax, 1
        je tracert_LBB3_64
tracert_LBB3_63:
        add r9d, r8d
        mov eax, dword[rbp - 44]
        jmp tracert_LBB3_52
tracert_LBB3_64:
        mov edi, r13d
        mov esi, r8d
        mov dword[rbp - 44], r8d
        mov dword[rbp - 68], r9d
        call dns_name
        mov ecx, dword[rbp - 68]
        add ecx, dword[rbp - 44]
        cmp eax, ecx
        jne tracert_LBB3_66
        cmp byte[ptr_name], 0
        je tracert_LBB3_66
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, qword[rbp - 128]
        mov byte[rax], 0
        lea rdi, [line]
        call write
        test eax, eax
        je tracert_LBB3_83
        lea rdi, [tracert_L_str_8]
        call write
        test eax, eax
        je tracert_LBB3_83
        lea rdi, [ptr_name]
        call write
        test eax, eax
        je tracert_LBB3_83
        lea rdi, [tracert_L_str_13]
        call write
        test eax, eax
        mov r13, qword[rbp - 56]
        je tracert_LBB3_83
        jmp tracert_LBB3_76
tracert_LBB3_73:
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
tracert_LBB3_74:
        mov r13, qword[rbp - 56]
tracert_LBB3_75:
        lea rdi, [line]
        call write
        test eax, eax
        je tracert_LBB3_83
tracert_LBB3_76:
        cmp rbx, 2
        je tracert_LBB3_77
        cmp rbx, 5
        je tracert_LBB3_83
        mov rbx, qword[rbp - 80]
        inc rbx
        jmp tracert_LBB3_16
tracert_LBB3_11:
        lea rdi, [tracert_L_str_3]
        call write
tracert_LBB3_84:
        mov eax, r15d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tracert_LBB3_81:
        lea rdi, [tracert_L_str_15]
        jmp tracert_LBB3_82
tracert_LBB3_18:
        lea rdi, [tracert_L_str_7]
tracert_LBB3_82:
        call write
tracert_LBB3_83:
        push 1
        pop r15
        jmp tracert_LBB3_84
tracert_LBB3_77:
        xor r15d, r15d
        jmp tracert_LBB3_84
tracert_LBB3_80:
        lea rdi, [tracert_L_str_14]
        jmp tracert_LBB3_82
write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
tracert_LBB4_1:
        test r14d, r14d
        je tracert_LBB4_2
        movsxd rcx, r14d
        xor r13d, r13d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        sub r14d, eax
        add rbx, rax
        test rax, rax
        jg tracert_LBB4_1
        jmp tracert_LBB4_4
tracert_LBB4_2:
        push 1
        pop rax
        mov r13d, eax
tracert_LBB4_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ipv4:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov rax, rdi
        xor r14d, r14d
tracert_LBB5_1:
        test r14d, r14d
        je tracert_LBB5_4
        cmp r14d, 4
        je tracert_LBB5_5
        mov byte[rax], 46
        inc rax
tracert_LBB5_4:
        movzx esi, bl
        mov rdi, rax
        call number
        shr ebx, 8
        inc r14d
        jmp tracert_LBB5_1
tracert_LBB5_5:
        pop rbx
        pop r14
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
tracert_LBB6_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja tracert_LBB6_1
        movsxd rcx, ecx
        mov rax, rcx
tracert_LBB6_3:
        sub rax, 1
        jb tracert_LBB6_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp tracert_LBB6_3
tracert_LBB6_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
dns_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push -1
        pop rax
        xor r9d, r9d
        lea r8, [ptr_answer]
        lea rdx, [ptr_name]
        mov ecx, eax
tracert_LBB7_1:
        cmp esi, edi
        jge tracert_LBB7_4
        movsxd r10, esi
        movzx r11d, byte[r10 + r8]
        inc r10
        movsxd rbx, r9d
        test r11d, r11d
        je tracert_LBB7_3
        cmp r11b, -64
        jb tracert_LBB7_10
        cmp edi, r10d
        jle tracert_LBB7_4
        and r11d, 63
        shl r11d, 8
        movzx r10d, byte[r10 + r8]
        or r10d, r11d
        cmp r10d, 12
        jb tracert_LBB7_4
        cmp r10d, esi
        jge tracert_LBB7_4
        add esi, 2
        test ecx, ecx
        cmovs ecx, esi
        mov esi, r10d
        jmp tracert_LBB7_1
tracert_LBB7_10:
        cmp r11b, 63
        ja tracert_LBB7_4
        mov r14d, edi
        sub r14d, r10d
        cmp r14d, r11d
        jl tracert_LBB7_4
        cmp r9d, 1
        mov r14d, r9d
        sbb r14d, -1
        add r14d, r11d
        cmp r14d, 253
        jg tracert_LBB7_4
        test r9d, r9d
        je tracert_LBB7_14
        inc r9d
        mov byte[rbx + rdx], 46
        movsxd r9, r9d
        jmp tracert_LBB7_16
tracert_LBB7_14:
        xor r9d, r9d
tracert_LBB7_16:
        mov ebx, r11d
        xor r11d, r11d
tracert_LBB7_17:
        cmp ebx, r11d
        je tracert_LBB7_21
        lea r14, [r10 + r11]
        mov r14b, byte[r8 + r14]
        cmp r14b, 46
        je tracert_LBB7_4
        lea r15d, [r14 - 33]
        cmp r15b, 93
        ja tracert_LBB7_4
        lea r15d, [r14 - 65]
        lea r12d, [r14 + 32]
        cmp r15b, 26
        movzx r14d, r14b
        movzx r15d, r12b
        cmovae r15d, r14d
        lea r14, [r9 + r11]
        mov byte[rdx + r14], r15b
        inc r11
        jmp tracert_LBB7_17
tracert_LBB7_21:
        add esi, r11d
        inc esi
        add r9d, r11d
        jmp tracert_LBB7_1
tracert_LBB7_3:
        mov byte[rbx + rdx], 0
        test ecx, ecx
        cmovns r10d, ecx
        mov eax, r10d
tracert_LBB7_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tracert_L_str:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,84,82,65,67,69,82,84,46,66,73,78,32,0
tracert_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
tracert_L_str_2:
        db 69,110,116,101,114,32,97,32,104,111,115,116,110,97,109,101,32,111,114,32,73,80,118,52,32,97,100,100,114,101,115,115,46,32,69,110,116,101,114,32,97,108,111,110,101,32,101,120,105,116,115,46,10,0
tracert_L_str_3:
        db 78,97,109,101,32,114,101,115,111,108,117,116,105,111,110,32,102,97,105,108,101,100,46,10,0
tracert_L_str_4:
        db 84,114,97,99,105,110,103,32,114,111,117,116,101,32,116,111,32,0
tracert_L_str_5:
        db 32,91,0
tracert_L_str_6:
        db 93,10,0
tracert_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,112,114,111,98,101,46,10,0
tracert_L_str_8:
        db 32,32,0
tracert_L_str_9:
        db 42,32,32,84,105,109,101,111,117,116,10,0
tracert_L_str_10:
        db 32,109,115,32,32,91,0
tracert_L_str_11:
        db 93,0
tracert_L_str_12:
        db 32,32,85,110,114,101,97,99,104,97,98,108,101,32,0
tracert_L_str_13:
        db 10,0
tracert_L_str_14:
        db 80,114,111,98,101,32,119,97,115,32,99,97,110,99,101,108,108,101,100,46,10,0
tracert_L_str_15:
        db 77,97,120,105,109,117,109,32,104,111,112,32,99,111,117,110,116,32,114,101,97,99,104,101,100,46,10,0
tracert_L_str_16:
        db 46,105,110,45,97,100,100,114,46,97,114,112,97,0
tracert_L_str_17:
        db 62,32,0
tracert_L_str_18:
        db 8,32,8,0
virtual at trace_bss
        align 16
launch:
        rb 4096
        align 16
name:
        rb 254
        align 16
line:
        rb 80
        align 16
ptr_name:
        rb 254
        align 16
ptr_query:
        rb 48
        align 16
reversed_host:
        rb 32
        align 16
ptr_answer:
        rb 1472
end virtual
