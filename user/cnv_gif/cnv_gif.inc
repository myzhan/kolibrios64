; Generated native x86-64 assembly.
Check_Header:
        test rdi, rdi
        je gif_LBB0_1
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        and qword[rdi + 8], 0
        push 1
        pop rax
        test rcx, rcx
        je gif_LBB0_12
        cmp dword[rdi + 20], 6
        jb gif_LBB0_12
        cmp byte[rcx], 71
        jne gif_LBB0_12
        cmp byte[rcx + 1], 73
        jne gif_LBB0_12
        cmp byte[rcx + 2], 70
        jne gif_LBB0_12
        cmp byte[rcx + 3], 56
        jne gif_LBB0_12
        movzx edx, byte[rcx + 4]
        cmp edx, 57
        je gif_LBB0_11
        cmp edx, 55
        jne gif_LBB0_12
gif_LBB0_11:
        xor eax, eax
        cmp byte[rcx + 5], 97
        setne al
gif_LBB0_12:
        mov dword[rdi + 16], eax
        pop rbp
        ret
gif_LBB0_1:
        push 1
        pop rax
        ret
START:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rdi
        call Check_Header
        test eax, eax
        je gif_LBB1_4
gif_LBB1_1:
        push 1
gif_LBB1_2:
        pop rax
gif_LBB1_3:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
gif_LBB1_4:
        lea rsi, [rbp - 56]
        and dword[rsi + 24], 0
        mov rdi, rbx
        xor edx, edx
        call decode
        test eax, eax
        je gif_LBB1_9
        mov esi, 16640
        add esi, dword[rbp - 32]
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle gif_LBB1_10
        mov r14, rax
        mov qword[rbp - 56], rax
        add rax, 16640
        mov qword[rbp - 48], rax
        mov esi, dword[rbp - 40]
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle gif_LBB1_11
        mov r15, rax
        lea rsi, [rbp - 56]
        mov rdi, rbx
        mov rdx, rax
        call decode
        test eax, eax
        je gif_LBB1_12
        mov qword[rbx + 8], r15
        jmp gif_LBB1_13
gif_LBB1_9:
        mov dword[rbx + 16], 1
        jmp gif_LBB1_1
gif_LBB1_10:
        mov dword[rbx + 16], 2
        push 2
        jmp gif_LBB1_2
gif_LBB1_11:
        mov dword[rbx + 16], 2
        jmp gif_LBB1_13
gif_LBB1_12:
        push 49
        pop rdi
        mov rsi, r15
        call process_call
        mov dword[rbx + 16], 1
gif_LBB1_13:
        push 49
        pop rdi
        mov rsi, r14
        call process_call
        mov eax, dword[rbx + 16]
        jmp gif_LBB1_3
decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov qword[rbp - 96], rdx
        mov qword[rbp - 64], rsi
        mov eax, dword[rdi + 20]
        xor r12d, r12d
        cmp rax, 13
        jb gif_LBB2_74
        mov r15, qword[rdi]
        movzx edi, word[r15 + 6]
        test edi, edi
        setne sil
        movzx edx, word[r15 + 8]
        mov r8b, byte[r15 + 10]
        mov ecx, r8d
        and cl, 7
        push 2
        pop r9
        mov ebx, r9d
        shl ebx, cl
        xor r12d, r12d
        test r8b, r8b
        cmovns ebx, r12d
        test dx, dx
        setne cl
        and cl, sil
        cmp cl, 1
        jne gif_LBB2_74
        mov byte[rbp - 41], r8b
        mov dword[rbp - 100], edi
        lea rcx, [rax - 13]
        lea r14d, [rbx + 2*rbx]
        cmp rcx, r14
        jge gif_LBB2_3
gif_LBB2_74:
        mov eax, r12d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gif_LBB2_3:
        movzx edi, dx
        lea r8, [r15 + 13]
        mov rdx, qword[rbp - 96]
        test rdx, rdx
        mov dword[rbp - 132], edi
        je gif_LBB2_4
        mov dword[rdx], 827801938
        mov rcx, qword[rbp - 64]
        mov esi, dword[rcx + 20]
        mov dword[rdx + 4], esi
        mov ecx, dword[rbp - 100]
        mov dword[rdx + 8], ecx
        mov dword[rdx + 12], edi
        shl rsi, 4
        add rsi, 16
        mov qword[rbp - 56], rsi
        jmp gif_LBB2_6
gif_LBB2_4:
        push 16
        pop rcx
        mov qword[rbp - 56], rcx
gif_LBB2_6:
        add r15, rax
        mov qword[rbp - 200], r8
        add r14, r8
        lea rax, [rdx + 16]
        mov qword[rbp - 192], rax
        lea rax, [rdx + 1068]
        mov qword[rbp - 184], rax
        mov qword[rbp - 72], 0
gif_LBB2_7:
        mov dword[rbp - 76], 0
        mov dword[rbp - 80], 0
        mov dword[rbp - 88], 0
gif_LBB2_8:
        xor r12d, r12d
        cmp r14, r15
        jae gif_LBB2_74
        lea rax, [r14 + 1]
        movzx ecx, byte[r14]
        cmp ecx, 33
        jne gif_LBB2_10
        cmp rax, r15
        je gif_LBB2_74
        lea rdi, [r14 + 2]
        mov r13b, byte[r14 + 1]
        cmp r13b, -7
        je gif_LBB2_18
        mov rsi, r15
        call skip
        test rax, rax
        je gif_LBB2_74
        mov r14, rax
        cmp r13b, 1
        je gif_LBB2_7
        jmp gif_LBB2_8
gif_LBB2_18:
        mov rax, r15
        sub rax, rdi
        cmp rax, 6
        jl gif_LBB2_74
        cmp byte[rdi], 4
        jne gif_LBB2_74
        cmp byte[r14 + 7], 0
        jne gif_LBB2_74
        movzx eax, byte[r14 + 3]
        mov dword[rbp - 80], eax
        movzx eax, word[r14 + 4]
        mov dword[rbp - 88], eax
        movzx eax, byte[r14 + 6]
        mov dword[rbp - 76], eax
        add r14, 8
        jmp gif_LBB2_8
gif_LBB2_10:
        cmp ecx, 44
        jne gif_LBB2_11
        mov rcx, r15
        sub rcx, rax
        cmp rcx, 9
        jl gif_LBB2_74
        movzx esi, word[r14 + 5]
        movzx edi, word[r14 + 7]
        mov r8d, edi
        imul r8d, esi
        lea eax, [r8 - 67108864]
        cmp eax, -67108863
        jb gif_LBB2_74
        movzx r11d, word[r14 + 1]
        lea eax, [rsi + r11]
        cmp eax, dword[rbp - 100]
        ja gif_LBB2_74
        movzx edx, word[r14 + 3]
        lea eax, [rdi + rdx]
        cmp eax, dword[rbp - 132]
        ja gif_LBB2_74
        movzx r9d, byte[r14 + 9]
        mov ecx, r9d
        and ecx, 7
        push 2
        pop r10
        shl r10d, cl
        add r14, 10
        test r9b, r9b
        cmovns r10d, ebx
        mov r13, r14
        cmovns r13, qword[rbp - 200]
        mov eax, r9d
        or al, byte[rbp - 41]
        jns gif_LBB2_74
        mov qword[rbp - 168], rdx
        push 6
        pop rdx
        shl rdx, cl
        mov rcx, r15
        sub rcx, r14
        xor r12d, r12d
        test r9b, r9b
        mov eax, 0
        cmovs rax, rdx
        cmp rcx, rax
        jl gif_LBB2_74
        test byte[rbp - 80], 1
        je gif_LBB2_32
        cmp dword[rbp - 76], r10d
        jae gif_LBB2_74
gif_LBB2_32:
        add r14, rax
        cmp r14, r15
        je gif_LBB2_74
        mov al, byte[r14]
        add al, -9
        cmp al, -7
        jb gif_LBB2_74
        mov qword[rbp - 160], r11
        mov dword[rbp - 84], r10d
        mov qword[rbp - 128], r9
        mov qword[rbp - 176], r8
        mov qword[rbp - 144], rdi
        mov qword[rbp - 152], rsi
        lea rdi, [r14 + 1]
        mov rsi, r15
        call skip
        mov qword[rbp - 120], rax
        test rax, rax
        je gif_LBB2_74
        mov rax, qword[rbp - 56]
        add rax, 3
        mov rcx, rax
        and rcx, -4
        mov r8, qword[rbp - 176]
        mov eax, r8d
        mov qword[rbp - 112], rcx
        add rax, rcx
        add rax, 1068
        mov qword[rbp - 56], rax
        cmp qword[rbp - 96], 0
        je gif_LBB2_36
        mov rcx, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        cmp eax, dword[rcx + 20]
        mov r11, qword[rbp - 128]
        jae gif_LBB2_74
        mov eax, dword[rcx + 16]
        cmp qword[rbp - 56], rax
        ja gif_LBB2_74
        test r11b, 64
        je gif_LBB2_45
        cmp r8d, dword[rcx + 24]
        ja gif_LBB2_74
gif_LBB2_45:
        mov eax, dword[rbp - 72]
        shl rax, 4
        mov rcx, qword[rbp - 192]
        mov rsi, qword[rbp - 112]
        mov dword[rcx + rax], esi
        mov rdx, qword[rbp - 160]
        mov dword[rcx + rax + 4], edx
        mov rdx, qword[rbp - 168]
        mov dword[rcx + rax + 8], edx
        mov edx, dword[rbp - 88]
        mov word[rcx + rax + 12], dx
        mov edx, dword[rbp - 80]
        mov byte[rcx + rax + 14], dl
        mov edx, dword[rbp - 76]
        mov byte[rcx + rax + 15], dl
        mov rcx, qword[rbp - 96]
        lea rax, [rcx + rsi + 44]
        mov dword[rax - 44], 542589266
        mov rdx, qword[rbp - 152]
        mov dword[rax - 40], edx
        mov rdx, qword[rbp - 144]
        mov dword[rax - 36], edx
        mov rdx, 281509336449032
        mov qword[rax - 32], rdx
        mov rdx, 4398046511148
        mov qword[rax - 24], rdx
        mov dword[rax - 16], 1068
        mov dword[rax - 12], r8d
        and qword[rax - 8], 0
        add rcx, rsi
        mov edx, dword[rbp - 84]
        xor esi, esi
gif_LBB2_46:
        cmp rsi, 256
        je gif_LBB2_50
        push 3
        pop r9
        mov rdi, rax
        mov r10, r9
gif_LBB2_48:
        sub r10, 1
        jb gif_LBB2_49
        cmp rsi, rdx
        jae gif_LBB2_53
        mov r9b, byte[r13 + r9 - 1]
        jmp gif_LBB2_55
gif_LBB2_53:
        xor r9d, r9d
gif_LBB2_55:
        mov byte[rdi], r9b
        inc rdi
        mov r9, r10
        jmp gif_LBB2_48
gif_LBB2_49:
        mov byte[rcx + 4*rsi + 47], 0
        inc rsi
        add rax, 4
        add r13, 3
        jmp gif_LBB2_46
gif_LBB2_50:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax]
        test r11b, 64
        jne gif_LBB2_56
        add rcx, 1068
        jmp gif_LBB2_57
gif_LBB2_36:
        test byte[rbp - 128], 64
        mov rax, qword[rbp - 64]
        je gif_LBB2_39
        cmp r8d, dword[rax + 24]
        jbe gif_LBB2_39
        mov dword[rax + 24], r8d
gif_LBB2_39:
        mov rcx, qword[rbp - 56]
        add rcx, 16
        mov rax, rcx
        mov qword[rbp - 56], rcx
        shr rax, 32
        mov r14, qword[rbp - 120]
        jne gif_LBB2_74
        mov rax, qword[rbp - 72]
        inc eax
        mov qword[rbp - 72], rax
        jmp gif_LBB2_7
gif_LBB2_56:
        mov rcx, qword[rax + 8]
gif_LBB2_57:
        push 16
        pop r13
        mov r9d, dword[rbp - 84]
        mov rsi, r14
        mov rdx, qword[rbp - 120]
        call unpack
        test eax, eax
        jne gif_LBB2_74
        test byte[rbp - 128], 64
        jne gif_LBB2_59
gif_LBB2_67:
        mov rcx, qword[rbp - 72]
        inc ecx
        mov rax, qword[rbp - 64]
        mov qword[rbp - 72], rcx
        cmp ecx, dword[rax + 20]
        mov r14, qword[rbp - 120]
        jae gif_LBB2_7
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 96]
        mov rsi, qword[rbp - 56]
gif_LBB2_69:
        test sil, 3
        je gif_LBB2_70
        mov eax, dword[rcx + 16]
        cmp rsi, rax
        jae gif_LBB2_74
        mov byte[rdx + rsi], 0
        inc rsi
        jmp gif_LBB2_69
gif_LBB2_59:
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 8]
        mov edx, dword[rbp - 144]
        mov esi, dword[rbp - 152]
        mov rcx, qword[rbp - 112]
        add rcx, qword[rbp - 184]
        mov qword[rbp - 112], rcx
        xor ecx, ecx
gif_LBB2_60:
        cmp ecx, 4
        je gif_LBB2_67
        mov edi, r13d
        shr edi, cl
        push 8
        pop r9
        mov r8d, r9d
        shr r8d, cl
        test ecx, ecx
        cmove edi, r9d
        cmove r8d, ecx
        mov r9, rsi
        imul r9, r8
        add r9, qword[rbp - 112]
        mov r10, rsi
        imul r10, rdi
gif_LBB2_62:
        cmp r8, rdx
        jae gif_LBB2_75
        xor r11d, r11d
gif_LBB2_64:
        cmp rsi, r11
        je gif_LBB2_65
        mov r14b, byte[rax + r11]
        mov byte[r9 + r11], r14b
        inc r11
        jmp gif_LBB2_64
gif_LBB2_65:
        add r8, rdi
        add r9, r10
        add rax, r11
        jmp gif_LBB2_62
gif_LBB2_75:
        inc ecx
        jmp gif_LBB2_60
gif_LBB2_70:
        mov qword[rbp - 56], rsi
        jmp gif_LBB2_7
gif_LBB2_11:
        cmp ecx, 59
        jne gif_LBB2_74
        cmp dword[rbp - 72], 0
        je gif_LBB2_74
        cmp qword[rbp - 96], 0
        je gif_LBB2_73
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        cmp ecx, dword[rax + 20]
        jne gif_LBB2_74
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 16]
        xor r12d, r12d
        cmp qword[rbp - 56], rax
        sete r12b
        jmp gif_LBB2_74
gif_LBB2_73:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 20], ecx
        mov rcx, qword[rbp - 56]
        mov dword[rax + 16], ecx
        push 1
        pop r12
        jmp gif_LBB2_74
skip:
        push rbp
        mov rbp, rsp
        mov rax, rdi
gif_LBB3_1:
        cmp rax, rsi
        jae gif_LBB3_2
        movzx ecx, byte[rax]
        inc rax
        test rcx, rcx
        je gif_LBB3_3
        mov rdx, rsi
        sub rdx, rax
        cmp rdx, rcx
        jl gif_LBB3_2
        add rax, rcx
        jmp gif_LBB3_1
gif_LBB3_2:
        xor eax, eax
gif_LBB3_3:
        pop rbp
        ret
