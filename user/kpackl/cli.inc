; Generated native x86-64 assembly.
kpackl_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je kp_cli_LBB0_46
kp_cli_LBB0_1:
        movzx esi, byte[rdi]
        cmp esi, 32
        je kp_cli_LBB0_3
        cmp esi, 9
        jne kp_cli_LBB0_4
kp_cli_LBB0_3:
        inc rdi
        jmp kp_cli_LBB0_1
kp_cli_LBB0_4:
        xor edx, edx
        cmp sil, 34
        sete dl
        xor ecx, ecx
        lea rax, [path]
kp_cli_LBB0_5:
        lea r8, [rdx + rcx]
        movzx r8d, byte[rdi + r8]
        test r8d, r8d
        je kp_cli_LBB0_45
        cmp sil, 34
        jne kp_cli_LBB0_20
        cmp r8b, 34
        je kp_cli_LBB0_8
        jmp kp_cli_LBB0_22
kp_cli_LBB0_20:
        cmp r8d, 9
        je kp_cli_LBB0_45
        cmp r8d, 32
        je kp_cli_LBB0_45
kp_cli_LBB0_22:
        cmp rcx, 4095
        je kp_cli_LBB0_46
        mov byte[rcx + rax], r8b
        inc rcx
        jmp kp_cli_LBB0_5
kp_cli_LBB0_45:
        cmp sil, 34
        sete sil
        test rcx, rcx
        sete r8b
        or r8b, sil
        je kp_cli_LBB0_9
        jmp kp_cli_LBB0_46
kp_cli_LBB0_8:
        test rcx, rcx
        je kp_cli_LBB0_46
kp_cli_LBB0_9:
        lea rdx, [rdi + 2*rdx]
        add rdx, rcx
kp_cli_LBB0_10:
        movzx esi, byte[rdx]
        cmp esi, 9
        je kp_cli_LBB0_24
        cmp esi, 32
        jne kp_cli_LBB0_12
kp_cli_LBB0_24:
        inc rdx
        jmp kp_cli_LBB0_10
kp_cli_LBB0_12:
        test esi, esi
        jne kp_cli_LBB0_46
        mov byte[rcx + rax], 0
        lea rcx, [path+1]
kp_cli_LBB0_14:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je kp_cli_LBB0_25
        test edx, edx
        je kp_cli_LBB0_16
        jmp kp_cli_LBB0_26
kp_cli_LBB0_25:
        mov rax, rcx
kp_cli_LBB0_26:
        inc rcx
        jmp kp_cli_LBB0_14
kp_cli_LBB0_16:
        xor ecx, ecx
        lea rdx, [kp_cli_L_str_3]
kp_cli_LBB0_17:
        cmp rcx, 10
        je kp_cli_LBB0_27
        movsx esi, byte[rcx + rdx]
        movzx edi, byte[rax + rcx]
        lea r8d, [rdi - 65]
        mov r9d, edi
        or r9d, 32
        cmp r8b, 26
        cmovae r9d, edi
        cmp r9d, esi
        jne kp_cli_LBB0_29
        inc rcx
        jmp kp_cli_LBB0_17
kp_cli_LBB0_27:
        cmp byte[rax + 10], 0
        je kp_cli_LBB0_28
kp_cli_LBB0_29:
        lea r14, [pack_file]
kp_cli_LBB0_30:
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_cli_LBB0_46
        mov rbx, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r15, rax
        dec rax
        cmp rax, 268435455
        ja kp_cli_LBB0_44
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_cli_LBB0_33
kp_cli_LBB0_44:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
kp_cli_LBB0_28:
        lea r14, [pack_kernel]
        jmp kp_cli_LBB0_30
kp_cli_LBB0_33:
        xor r12d, r12d
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 56], rax
        test rax, rax
        jle kp_cli_LBB0_44
        mov qword[rbp - 64], r14
        mov r13d, 32768
kp_cli_LBB0_35:
        mov r14d, r12d
        cmp r15d, r12d
        jbe kp_cli_LBB0_37
        mov ecx, r15d
        sub ecx, r14d
        mov rax, qword[rbp - 56]
        lea rdx, [rax + r14]
        cmp ecx, r13d
        cmovae ecx, r13d
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        lea r12d, [rax + r14]
        test rax, rax
        jg kp_cli_LBB0_35
kp_cli_LBB0_37:
        cmp r15, r14
        jne kp_cli_LBB0_40
        push 5
        pop rdi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r12, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        jne kp_cli_LBB0_41
        lea rdx, [path]
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call qword[rbp - 64]
        jmp kp_cli_LBB0_41
kp_cli_LBB0_40:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_41:
        mov rdx, qword[scratch]
        test rdx, rdx
        je kp_cli_LBB0_43
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_43:
        and qword[scratch], 0
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_46:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pack_kernel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14d, esi
        lea eax, [r14 - 307201]
        cmp eax, -307189
        jae kp_cli_LBB1_2
        lea rax, [kp_cli_L_str_4]
kp_cli_LBB1_18:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_cli_LBB1_2:
        mov r12, rdi
        mov r15d, r14d
        cmp dword[rdi + r15 - 8], 1314014539
        jne kp_cli_LBB1_5
        cmp dword[r12 + r15 - 4], 1262698832
        jne kp_cli_LBB1_5
        lea rax, [kp_cli_L_str_5]
        jmp kp_cli_LBB1_18
kp_cli_LBB1_5:
        xor ebx, ebx
        lea rax, [kp_cli_L_str_6]
kp_cli_LBB1_6:
        lea r13, [rbx + 11]
        cmp r13, r15
        jae kp_cli_LBB1_18
        cmp dword[r12 + rbx], -393289586
        jne kp_cli_LBB1_9
        cmp dword[r12 + rbx + 4], 12374158
        je kp_cli_LBB1_10
kp_cli_LBB1_9:
        inc rbx
        jmp kp_cli_LBB1_6
kp_cli_LBB1_10:
        lea edi, [r14 - 11]
        sub rdi, rbx
        lea rcx, [kernel_loader]
        mov esi, dword[rcx]
        lea ecx, [rsi + 8]
        cmp edi, ecx
        jbe kp_cli_LBB1_18
        mov qword[rbp - 64], rdi
        mov qword[rbp - 104], rdx
        mov eax, r14d
        shr eax, 3
        add eax, r14d
        mov qword[rbp - 88], rsi
        add eax, esi
        add eax, 1047
        and eax, -16
        sub r15d, ebx
        add r15d, 4
        and r15d, 1048560
        mov qword[rbp - 56], rax
        lea edi, [r15 + rax]
        add edi, 7770112
        call workspace
        test rax, rax
        je kp_cli_LBB1_12
        mov esi, dword[rbp - 56]
        add rsi, rax
        mov ecx, r15d
        add rcx, rsi
        mov qword[rbp - 80], rcx
        lea r8, [rbp - 41]
        mov byte[r8], 0
        lea rdi, [rbx + r12]
        add rdi, 11
        mov qword[rbp - 72], rdi
        push 1
        pop rcx
        mov r15, rsi
        mov rdx, qword[rbp - 64]
        mov qword[rbp - 56], rax
        call filter
        mov dword[rbp - 48], eax
        push 18
        pop rdi
        call lzma_set_dict_size
        mov rax, qword[rbp - 56]
        add rax, rbx
        mov rcx, qword[rbp - 88]
        lea rsi, [rcx + rax]
        add rsi, 6
        cmp dword[rbp - 48], 0
        cmove r15, qword[rbp - 72]
        mov rdi, r15
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 80]
        call lzma_compress
        cmp eax, 5
        jae kp_cli_LBB1_15
        lea rax, [kp_cli_L_str_7]
        jmp kp_cli_LBB1_18
kp_cli_LBB1_12:
        lea rax, [kp_cli_L_str_2]
        jmp kp_cli_LBB1_18
kp_cli_LBB1_15:
        mov ecx, eax
        mov rdx, qword[rbp - 88]
        lea esi, [rcx + rdx]
        add esi, -5
        lea rax, [kp_cli_L_str_8]
        cmp esi, 262144
        ja kp_cli_LBB1_18
        add ecx, edx
        add rcx, rbx
        add rcx, 14
        cmp ecx, r14d
        jae kp_cli_LBB1_18
        mov r15, qword[rbp - 56]
        lea rax, [r15 + rbx]
        add rax, 11
        mov qword[rbp - 96], rax
        lea rax, [r15 + rdx]
        mov eax, dword[rbx + rax + 7]
        bswap eax
        mov dword[rbp - 80], eax
        mov rdi, r15
        mov dword[rbp - 72], esi
        mov rsi, r12
        mov rdx, r13
        mov qword[rbp - 64], rcx
        call memcpy
        lea r13, [kernel_loader]
        lea rsi, [r13 + 28]
        mov rdi, qword[rbp - 96]
        mov rdx, qword[rbp - 88]
        call memcpy
        mov eax, dword[r13 + 4]
        mov r12d, dword[r13 + 8]
        add rax, r15
        lea rdi, [rbx + rax]
        add rdi, 11
        lea esi, [rbx + 65547]
        call store32
        add r12, r15
        lea rdi, [rbx + r12]
        add rdi, 11
        mov esi, dword[rbp - 72]
        call store32
        mov eax, dword[r13 + 12]
        add rax, r15
        lea rdi, [rbx + rax]
        add rdi, 11
        mov esi, dword[rbp - 80]
        call store32
        mov eax, dword[r13 + 16]
        add rax, r15
        lea rdi, [rbx + rax]
        add rdi, 11
        add r14d, 65536
        mov esi, r14d
        call store32
        mov eax, dword[r13 + 20]
        add rax, r15
        lea rdi, [rbx + rax]
        add rdi, 11
        mov esi, dword[rbp - 48]
        call store32
        mov al, byte[rbp - 41]
        mov ecx, dword[r13 + 24]
        add rcx, r15
        mov byte[rbx + rcx + 11], al
        mov rbx, qword[rbp - 64]
        mov eax, ebx
        lea rdi, [r15 + rax]
        add rdi, -8
        lea rsi, [kp_cli_L_str_9]
        push 8
        pop rdx
        call memcpy
        mov rdi, qword[rbp - 104]
        mov rsi, r15
        mov edx, ebx
        call save
        test eax, eax
        lea rcx, [kp_cli_L_str_11]
        lea rax, [kp_cli_L_str_10]
        cmove rax, rcx
        jmp kp_cli_LBB1_18
pack_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 72], rdi
        lea rdi, [kp_cli_L_str_8]
        cmp esi, 17
        jb kp_cli_LBB2_24
        mov r12, rdx
        mov ecx, 1048576
        cmp esi, ecx
        cmovb ecx, esi
        mov eax, 4096
        push 12
        pop rbx
kp_cli_LBB2_2:
        cmp eax, ecx
        jae kp_cli_LBB2_4
        add eax, eax
        inc ebx
        jmp kp_cli_LBB2_2
kp_cli_LBB2_4:
        lea r14d, [rsi + 15]
        and r14d, -16
        mov ecx, esi
        shr ecx, 3
        mov r15, rsi
        lea r13d, [rsi + rcx]
        add r13d, 1039
        and r13d, -16
        mov eax, eax
        imul rax, rax, 19
        shr rax, 1
        lea rcx, [r14 + 2*r13]
        lea rdi, [rax + rcx]
        add rdi, 5279744
        call workspace
        test rax, rax
        je kp_cli_LBB2_5
        mov qword[rbp - 88], r12
        mov qword[rbp - 96], rax
        add r14, rax
        mov rax, r13
        add r13, r14
        add rax, r13
        mov qword[rbp - 104], rax
        mov edi, ebx
        call lzma_set_dict_size
        mov qword[rbp - 64], 0
        push 3
        pop rsi
        mov dword[rbp - 48], 0
        mov r12d, esi
        mov rbx, r14
        mov rdx, r15
        mov qword[rbp - 112], r15
kp_cli_LBB2_7:
        sub r12d, 1
        jb kp_cli_LBB2_8
        mov byte[rbp - 41], 0
        xor r14d, r14d
        mov rdi, qword[rbp - 72]
        cmp esi, 3
        mov dword[rbp - 52], esi
        je kp_cli_LBB2_14
        xor ecx, ecx
        cmp esi, 1
        sete cl
        mov rdi, qword[rbp - 72]
        mov r15, qword[rbp - 96]
        mov rsi, r15
        mov r14, rdx
        lea r8, [rbp - 41]
        call filter
        mov rdx, r14
        mov r14d, eax
        mov rdi, r15
        test eax, eax
        je kp_cli_LBB2_13
kp_cli_LBB2_14:
        mov qword[rbp - 80], rbx
        lea rsi, [r13 + 11]
        mov rcx, qword[rbp - 104]
        call lzma_compress
        mov r15d, eax
        lea ebx, [r15 + 11]
        lea rdi, [r13 + 12]
        mov esi, dword[r13 + 12]
        bswap esi
        call store32
        mov esi, dword[rbp - 52]
        cmp esi, 3
        je kp_cli_LBB2_16
        mov edi, ebx
        add rdi, r13
        mov esi, r14d
        call store32
        mov esi, dword[rbp - 52]
        mov al, byte[rbp - 41]
        lea ecx, [r15 + 15]
        mov byte[r13 + rcx], al
        add r15d, 16
        mov ebx, r15d
kp_cli_LBB2_16:
        mov rax, qword[rbp - 64]
        dec eax
        cmp eax, ebx
        mov rdx, qword[rbp - 112]
        jae kp_cli_LBB2_18
        mov rax, qword[rbp - 80]
        jmp kp_cli_LBB2_19
kp_cli_LBB2_18:
        xor eax, eax
        cmp esi, 1
        sete al
        shl eax, 7
        inc eax
        cmp esi, 2
        push 65
        pop rcx
        cmove eax, ecx
        mov dword[rbp - 48], eax
        mov rax, r13
        mov ecx, ebx
        mov qword[rbp - 64], rcx
        mov r13, qword[rbp - 80]
        jmp kp_cli_LBB2_19
kp_cli_LBB2_13:
        mov rax, rbx
kp_cli_LBB2_19:
        mov esi, r12d
        mov rbx, rax
        jmp kp_cli_LBB2_7
kp_cli_LBB2_8:
        mov r14, qword[rbp - 64]
        cmp r14d, edx
        lea rdi, [kp_cli_L_str_8]
        jae kp_cli_LBB2_24
        mov rdi, rbx
        mov esi, 1262702667
        mov r15, rdx
        call store32
        lea rdi, [rbx + 4]
        mov r12, r15
        mov esi, r15d
        call store32
        lea rdi, [rbx + 8]
        mov esi, dword[rbp - 48]
        call store32
        mov rdi, qword[rbp - 88]
        mov rsi, rbx
        mov edx, r14d
        call save
        test eax, eax
        je kp_cli_LBB2_10
        xor eax, eax
        lea rcx, [kp_cli_L_str_13]
        lea rdi, [ratio_message]
kp_cli_LBB2_21:
        cmp rax, 23
        je kp_cli_LBB2_23
        mov dl, byte[rax + rcx]
        mov byte[rax + rdi], dl
        inc rax
        jmp kp_cli_LBB2_21
kp_cli_LBB2_5:
        lea rdi, [kp_cli_L_str_2]
        jmp kp_cli_LBB2_24
kp_cli_LBB2_23:
        mov eax, r14d
        imul rax, rax, 100
        mov ecx, r12d
        xor edx, edx
        div rcx
        push 10
        pop rcx
        xor edx, edx
        div ecx
        add al, 48
        mov byte[ratio_message+23], al
        or dl, 48
        mov byte[ratio_message+24], dl
        mov word[ratio_message+25], 37
        jmp kp_cli_LBB2_24
kp_cli_LBB2_10:
        lea rdi, [kp_cli_L_str_12]
kp_cli_LBB2_24:
        mov rax, rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
workspace:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        mov qword[scratch], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
filter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r14d, ecx
        mov r15d, edx
        mov rbx, rsi
        mov r13, rdi
        mov qword[rbp - 48], 0
        push 64
        pop rcx
        lea rdi, [rbp - 320]
        xor eax, eax
        rep stosd
        mov r12d, edx
        xor r10d, r10d
        mov qword[rbp - 64], r8
kp_cli_LBB4_1:
        cmp r10d, 2
        je kp_cli_LBB4_2
        test r10d, r10d
        je kp_cli_LBB4_6
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r12
        mov dword[rbp - 52], r10d
        call memcpy
        mov r10d, dword[rbp - 52]
        mov r8, qword[rbp - 64]
kp_cli_LBB4_6:
        xor ecx, ecx
kp_cli_LBB4_7:
        mov eax, ecx
kp_cli_LBB4_8:
        cmp eax, r15d
        jae kp_cli_LBB4_24
kp_cli_LBB4_9:
        cmp eax, r15d
        jae kp_cli_LBB4_10
        mov edx, eax
        movzx ecx, byte[r13 + rdx]
        test r14d, r14d
        je kp_cli_LBB4_12
        inc rdx
        mov rax, rdx
kp_cli_LBB4_15:
        cmp ecx, 15
        jne kp_cli_LBB4_13
        cmp rax, r12
        jae kp_cli_LBB4_13
        movzx ecx, byte[r13 + rax]
        inc rax
        cmp cl, -112
        jge kp_cli_LBB4_15
        jmp kp_cli_LBB4_18
kp_cli_LBB4_12:
        inc eax
kp_cli_LBB4_13:
        and ecx, -2
        cmp ecx, 232
        jne kp_cli_LBB4_9
        jmp kp_cli_LBB4_18
kp_cli_LBB4_10:
        mov eax, r15d
kp_cli_LBB4_18:
        mov ecx, r15d
        sub ecx, eax
        cmp ecx, 4
        jb kp_cli_LBB4_24
        mov esi, eax
        mov ecx, dword[r13 + rsi]
        lea edx, [rax + rcx]
        add edx, 4
        cmp edx, r15d
        setb dil
        cmp edx, 16777216
        setb r9b
        test dil, r9b
        jne kp_cli_LBB4_21
        movzx ecx, cl
        mov byte[rbp + rcx - 320], 1
        jmp kp_cli_LBB4_8
kp_cli_LBB4_21:
        lea ecx, [rax + 4]
        test r10d, r10d
        je kp_cli_LBB4_23
        mov dil, byte[r8]
        mov byte[rbx + rsi], dil
        mov esi, edx
        shr esi, 16
        lea edi, [rax + 1]
        mov byte[rbx + rdi], sil
        lea esi, [rax + 2]
        mov byte[rbx + rsi], dh
        add eax, 3
        mov byte[rbx + rax], dl
        jmp kp_cli_LBB4_7
kp_cli_LBB4_23:
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        jmp kp_cli_LBB4_7
kp_cli_LBB4_24:
        test r10d, r10d
        jne kp_cli_LBB4_31
        xor ecx, ecx
kp_cli_LBB4_26:
        xor eax, eax
        cmp rcx, 256
        je kp_cli_LBB4_3
        cmp byte[rbp + rcx - 320], 0
        je kp_cli_LBB4_29
        inc rcx
        jmp kp_cli_LBB4_26
kp_cli_LBB4_29:
        cmp dword[rbp - 48], 0
        je kp_cli_LBB4_3
        mov byte[r8], cl
kp_cli_LBB4_31:
        inc r10d
        jmp kp_cli_LBB4_1
kp_cli_LBB4_2:
        mov rax, qword[rbp - 48]
kp_cli_LBB4_3:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
store32:
        push rbp
        mov rbp, rsp
        xor eax, eax
kp_cli_LBB5_1:
        cmp rax, 4
        je kp_cli_LBB5_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp kp_cli_LBB5_1
kp_cli_LBB5_2:
        pop rbp
        ret
save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov rdx, rdi
        xor r15d, r15d
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_cli_LBB6_7
        push 11
        pop r15
        push 7
        pop r12
kp_cli_LBB6_2:
        test ebx, ebx
        je kp_cli_LBB6_5
        mov eax, 32768
        cmp ebx, eax
        mov r13d, 32768
        cmovb r13d, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call native_call
        add r14, r13
        sub ebx, r13d
        test rax, rax
        jns kp_cli_LBB6_2
        jmp kp_cli_LBB6_4
kp_cli_LBB6_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_cli_LBB6_6
kp_cli_LBB6_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB6_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_cli_LBB6_6:
        push 1
        pop r15
        jmp kp_cli_LBB6_7
kp_cli_L_str_2:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,46,0
kp_cli_L_str_3:
        db 107,101,114,110,101,108,46,109,110,116,0
kp_cli_L_str_4:
        db 73,110,118,97,108,105,100,32,107,101,114,110,101,108,32,115,105,122,101,46,0
kp_cli_L_str_5:
        db 65,108,114,101,97,100,121,32,112,97,99,107,101,100,46,0
kp_cli_L_str_6:
        db 77,105,115,115,105,110,103,32,107,101,114,110,101,108,32,101,110,116,114,121,46,0
kp_cli_L_str_7:
        db 73,110,118,97,108,105,100,32,115,116,114,101,97,109,46,0
kp_cli_L_str_8:
        db 80,97,99,107,101,100,32,102,105,108,101,32,119,111,117,108,100,32,98,101,32,108,97,114,103,101,114,46,0
kp_cli_L_str_9:
        db 75,69,82,78,80,65,67,75,0
kp_cli_L_str_10:
        db 79,75,0
kp_cli_L_str_11:
        db 67,97,110,110,111,116,32,115,97,118,101,32,107,101,114,110,101,108,46,0
kp_cli_L_str_12:
        db 67,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,32,102,105,108,101,46,0
kp_cli_L_str_13:
        db 79,75,33,32,67,111,109,112,114,101,115,115,105,111,110,32,114,97,116,105,111,58,32,0
align 16
kp_cli_initial:
kp_cli_initial_end:
align 8
kp_cli_constructors:
kp_cli_constructors_end:
virtual at kp_encode_end
        align 16
path:
        rb 4096
        align 8
scratch:
        rb 8
        align 16
ratio_message:
        rb 38
align 16
kp_cli_rw:
        rb kp_cli_initial_end - kp_cli_initial
kp_cli_end = $
end virtual
