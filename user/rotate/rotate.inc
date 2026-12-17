; Generated native x86-64 assembly.
START:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rot_LBB0_1
        mov r12d, esi
        mov rbx, rdi
        lea eax, [r12 - 5]
        push 1
        pop r14
        cmp eax, -4
        jb rot_LBB0_12
        push -1
        pop rcx
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        call visit
        test eax, eax
        je rot_LBB0_12
        mov r15d, eax
        mov esi, eax
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle rot_LBB0_5
        mov r13, rax
        mov rdi, rbx
        mov esi, r12d
        mov rdx, rax
        mov ecx, r15d
        call visit
        cmp eax, r15d
        jne rot_LBB0_7
        cmp r15d, dword[rbx + 20]
        jbe rot_LBB0_10
        mov qword[rbx + 8], r13
        jmp rot_LBB0_11
rot_LBB0_1:
        push 1
        pop r14
        jmp rot_LBB0_13
rot_LBB0_5:
        push 2
        pop r14
        jmp rot_LBB0_12
rot_LBB0_7:
        push 49
        pop rdi
        mov rsi, r13
        call process_call
        jmp rot_LBB0_12
rot_LBB0_10:
        mov rdi, qword[rbx + 8]
        mov rsi, r13
        mov edx, r15d
        call copy
        push 49
        pop rdi
        mov rsi, r13
        call process_call
rot_LBB0_11:
        mov dword[rbx + 20], r15d
        xor r14d, r14d
rot_LBB0_12:
        mov dword[rbx + 16], r14d
rot_LBB0_13:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
visit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r14d, ecx
        mov dword[rbp - 44], esi
        mov rsi, qword[rdi + 8]
        mov r11d, dword[rdi + 20]
        test rsi, rsi
        sete al
        cmp r11d, 44
        setb cl
        or cl, al
        test sil, 3
        setne al
        xor r13d, r13d
        or al, cl
        jne rot_LBB1_76
        mov r15, rdx
        mov r8d, dword[rsi]
        cmp r8d, 827801938
        jne rot_LBB1_2
        mov ebx, dword[rsi + 4]
        test ebx, ebx
        je rot_LBB1_76
        lea eax, [r11 - 16]
        shr eax, 4
        cmp ebx, eax
        ja rot_LBB1_76
        cmp dword[rsi + 8], 0
        je rot_LBB1_76
        cmp dword[rsi + 12], 0
        jne rot_LBB1_7
        jmp rot_LBB1_76
rot_LBB1_2:
        push 1
        pop rbx
rot_LBB1_7:
        mov edx, ebx
        shl edx, 4
        add edx, 16
        xor r13d, r13d
        cmp r8d, 827801938
        mov r12d, 0
        cmove r12d, edx
        setne al
        test r15, r15
        sete cl
        or cl, al
        mov dword[rbp - 60], r8d
        mov qword[rbp - 96], rsi
        jne rot_LBB1_11
        cmp edx, r14d
        ja rot_LBB1_76
        mov rdi, r15
        mov r13, r11
        call copy
        mov r8d, dword[rbp - 60]
        mov r11, r13
        mov rsi, qword[rbp - 96]
        cmp dword[rbp - 44], 2
        ja rot_LBB1_11
        movq xmm0, qword[r15 + 8]
        pshufd xmm0, xmm0, 225
        movq qword[r15 + 8], xmm0
rot_LBB1_11:
        lea rax, [rsi + 16]
        mov qword[rbp - 192], rax
        lea eax, [r11 - 44]
        mov dword[rbp - 108], eax
        mov r9d, r14d
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        and eax, 6
        mov dword[rbp - 80], eax
        cmp ecx, 1
        sete al
        cmp ecx, 4
        sete cl
        or cl, al
        mov byte[rbp - 45], cl
        lea rax, [r15 + 16]
        mov qword[rbp - 168], rax
        mov eax, ebx
        mov qword[rbp - 200], rax
        xor edx, edx
        mov r10, r12
        mov qword[rbp - 104], r9
        mov qword[rbp - 136], r15
        mov qword[rbp - 128], r11
rot_LBB1_12:
        cmp rdx, qword[rbp - 200]
        je rot_LBB1_75
        mov rdi, rdx
        shl rdi, 4
        mov rax, qword[rbp - 192]
        add rax, rdi
        mov qword[rbp - 72], rax
        xor r13d, r13d
        mov ebx, 0
        cmp r8d, 827801938
        jne rot_LBB1_15
        mov rax, qword[rbp - 72]
        mov ebx, dword[rax]
rot_LBB1_15:
        test bl, 3
        jne rot_LBB1_76
        cmp ebx, r12d
        jb rot_LBB1_76
        cmp ebx, dword[rbp - 108]
        ja rot_LBB1_76
        mov ecx, ebx
        cmp dword[rsi + rcx], 542589266
        jne rot_LBB1_76
        add rcx, rsi
        mov eax, dword[rcx + 4]
        test rax, rax
        je rot_LBB1_76
        mov qword[rbp - 184], rdi
        mov qword[rbp - 56], rcx
        mov edi, dword[rcx + 8]
        test rdi, rdi
        je rot_LBB1_76
        cmp r8d, 827801938
        jne rot_LBB1_26
        mov ecx, dword[rsi + 8]
        mov r14, qword[rbp - 72]
        sub ecx, dword[r14 + 4]
        jb rot_LBB1_76
        cmp eax, ecx
        ja rot_LBB1_76
        mov ecx, dword[rsi + 12]
        mov r14, qword[rbp - 72]
        sub ecx, dword[r14 + 8]
        jb rot_LBB1_76
        cmp edi, ecx
        ja rot_LBB1_76
rot_LBB1_26:
        mov dword[rbp - 76], ebx
        mov qword[rbp - 208], rdx
        mov rdx, qword[rbp - 56]
        mov ebx, dword[rdx + 28]
        cmp rbx, 44
        jb rot_LBB1_76
        mov ecx, r11d
        sub ecx, dword[rbp - 76]
        cmp ecx, ebx
        jb rot_LBB1_76
        mov r14d, dword[rdx + 32]
        sub ecx, ebx
        mov qword[rbp - 88], r14
        cmp r14d, ecx
        ja rot_LBB1_76
        cmp dword[rdx + 40], 0
        jne rot_LBB1_76
        mov ecx, dword[rdx + 24]
        test ecx, ecx
        je rot_LBB1_34
        mov r9d, dword[rdx + 20]
        mov edx, ebx
        sub edx, r9d
        setb r8b
        cmp r9d, 44
        jb rot_LBB1_76
        test r8b, r8b
        jne rot_LBB1_76
        cmp ecx, edx
        mov r8d, dword[rbp - 60]
        mov r9, qword[rbp - 104]
        mov rdx, qword[rbp - 56]
        ja rot_LBB1_76
rot_LBB1_34:
        mov qword[rbp - 160], rbx
        mov ebx, dword[rdx + 12]
        lea ecx, [rbx - 8]
        cmp ecx, 56
        ja rot_LBB1_37
        mov rdx, 72058693566398721
        bt rdx, rcx
        jae rot_LBB1_36
        shr ebx, 3
        mov r12d, ebx
rot_LBB1_45:
        imul rdi, rax
        xor r13d, r13d
        mov rbx, qword[rbp - 88]
        mov eax, ebx
        xor edx, edx
        div r12d
        mov ecx, eax
        mov eax, ebx
        xor edx, edx
        div r12d
        cmp rdi, rcx
        jne rot_LBB1_76
        test edx, edx
        jne rot_LBB1_76
rot_LBB1_48:
        lea rdi, [r10 + 3]
        and rdi, -4
        mov rax, qword[rbp - 160]
        lea rcx, [rdi + rax]
        add rcx, rbx
        cmp rcx, r9
        mov rax, r10
        cmovbe rax, rcx
        test r15, r15
        je rot_LBB1_73
        cmp rcx, r9
        jbe rot_LBB1_50
        jmp rot_LBB1_73
rot_LBB1_51:
        mov byte[r15 + r10], 0
        inc r10
rot_LBB1_50:
        cmp r10, rdi
        jb rot_LBB1_51
        mov qword[rbp - 144], rcx
        lea r14, [r15 + rdi]
        mov rax, qword[rbp - 56]
        mov edx, dword[rax + 28]
        mov qword[rbp - 152], rdi
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call copy
        mov rcx, qword[rbp - 56]
        mov rax, qword[rbp - 152]
        mov dword[r15 + rax + 32], ebx
        mov esi, dword[rcx + 28]
        lea rdx, [rcx + rsi]
        mov qword[rbp - 176], r14
        add rsi, r14
        test r13b, r13b
        je rot_LBB1_62
        xor eax, eax
rot_LBB1_54:
        mov eax, eax
        cmp rbx, rax
        jbe rot_LBB1_55
        mov byte[rsi + rax], 0
        inc eax
        jmp rot_LBB1_54
rot_LBB1_62:
        mov rdi, rdx
        mov edx, dword[rcx + 4]
        mov ecx, dword[rcx + 8]
        mov r8d, r12d
        mov r9d, dword[rbp - 44]
        call transform
rot_LBB1_63:
        mov r8d, dword[rbp - 60]
        cmp r8d, 827801938
        jne rot_LBB1_71
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rbp - 184]
        lea rax, [rcx + rdx]
        mov rsi, qword[rbp - 152]
        mov dword[rcx + rdx], esi
        cmp dword[rbp - 44], 4
        mov rsi, qword[rbp - 96]
        mov r11, qword[rbp - 128]
        mov r9, qword[rbp - 104]
        je rot_LBB1_66
        cmp dword[rbp - 44], 1
        jne rot_LBB1_67
rot_LBB1_66:
        mov ecx, dword[rsi + 12]
        mov rdx, qword[rbp - 72]
        mov edx, dword[rdx + 8]
        mov rdi, qword[rbp - 56]
        add edx, dword[rdi + 8]
        sub ecx, edx
        mov dword[rax + 8], ecx
rot_LBB1_67:
        cmp dword[rbp - 80], 2
        mov r15, qword[rbp - 136]
        jne rot_LBB1_69
        mov ecx, dword[rsi + 8]
        mov rdx, qword[rbp - 72]
        mov edx, dword[rdx + 4]
        mov rdi, qword[rbp - 56]
        add edx, dword[rdi + 4]
        sub ecx, edx
        mov dword[rax + 4], ecx
rot_LBB1_69:
        cmp dword[rbp - 44], 2
        mov rcx, qword[rbp - 144]
        ja rot_LBB1_74
        movq xmm0, qword[rax + 4]
        pshufd xmm0, xmm0, 225
        movq qword[rax + 4], xmm0
        jmp rot_LBB1_72
rot_LBB1_55:
        mov qword[rbp - 232], rsi
        mov edi, dword[rcx + 4]
        mov esi, dword[rcx + 8]
        mov eax, dword[rcx + 12]
        push -1
        pop r9
        mov ecx, eax
        shl r9d, cl
        mov rcx, rax
        imul rcx, rdi
        add rcx, 7
        shr rcx, 3
        mov r11, rax
        imul r11, rsi
        add r11, 7
        shr r11, 3
        cmp dword[rbp - 44], 3
        not r9d
        mov dword[rbp - 120], r9d
        mov qword[rbp - 216], rcx
        cmovae r11, rcx
        push 8
        pop rbx
        sub ebx, eax
        mov r9, rdi
        lea ecx, [rdi - 1]
        mov dword[rbp - 112], ecx
        xor ecx, ecx
        mov qword[rbp - 224], rsi
rot_LBB1_56:
        cmp ecx, esi
        je rot_LBB1_63
        mov r12d, ecx
        not r12d
        add r12d, esi
        cmp byte[rbp - 45], 0
        mov dword[rbp - 116], ecx
        cmove r12d, ecx
        xor r13d, r13d
        mov r8d, dword[rbp - 112]
        xor r10d, r10d
rot_LBB1_58:
        cmp r9, r10
        je rot_LBB1_59
        mov rcx, r13
        shr rcx, 3
        movzx r15d, byte[rdx + rcx]
        mov r14d, r13d
        and r14d, 7
        mov ecx, ebx
        sub ecx, r14d
        shr r15d, cl
        and r15d, dword[rbp - 120]
        cmp dword[rbp - 80], 2
        mov r14d, r10d
        cmove r14d, r8d
        cmp dword[rbp - 44], 3
        mov rdi, rdx
        mov edx, r14d
        cmovb edx, r12d
        cmovae r14d, r12d
        imul rdx, rax
        mov esi, edx
        and esi, 7
        mov ecx, ebx
        sub ecx, esi
        shl r15d, cl
        imul r14, r11
        shr rdx, 3
        add r14, qword[rbp - 232]
        or byte[rdx + r14], r15b
        mov rdx, rdi
        inc r10
        dec r8d
        add r13, rax
        jmp rot_LBB1_58
rot_LBB1_59:
        add rdx, qword[rbp - 216]
        mov ecx, dword[rbp - 116]
        inc ecx
        mov rsi, qword[rbp - 224]
        jmp rot_LBB1_56
rot_LBB1_71:
        mov rcx, qword[rbp - 144]
        mov rax, rcx
        cmp dword[rbp - 44], 2
        mov r15, qword[rbp - 136]
        mov rsi, qword[rbp - 96]
        mov r11, qword[rbp - 128]
        mov r9, qword[rbp - 104]
        ja rot_LBB1_73
rot_LBB1_72:
        mov rax, qword[rbp - 176]
        movq xmm0, qword[rax + 4]
        pshufd xmm0, xmm0, 225
        movq qword[rax + 4], xmm0
        jmp rot_LBB1_74
rot_LBB1_73:
        mov r13d, 0
        cmp rcx, r9
        mov rcx, rax
        ja rot_LBB1_76
rot_LBB1_74:
        mov r12, qword[rbp - 160]
        add r12d, dword[rbp - 76]
        add r12d, dword[rbp - 88]
        mov rdx, qword[rbp - 208]
        inc rdx
        mov r10, rcx
        jmp rot_LBB1_12
rot_LBB1_36:
        push 2
        pop r12
        cmp rcx, 7
        je rot_LBB1_45
rot_LBB1_37:
        cmp ebx, 4
        ja rot_LBB1_76
        push 22
        pop rcx
        bt ecx, ebx
        jae rot_LBB1_76
        mov rcx, qword[rbp - 56]
        cmp word[rcx + 18], 1
        jne rot_LBB1_76
        movzx ecx, word[rcx + 16]
        cmp ebx, ecx
        jne rot_LBB1_76
        mov rcx, rbx
        imul rcx, rax
        add rcx, 7
        shr rcx, 3
        imul rcx, rdi
        cmp rcx, qword[rbp - 88]
        jne rot_LBB1_76
        xor r12d, r12d
        mov r13b, 1
        cmp dword[rbp - 44], 2
        ja rot_LBB1_43
        imul rbx, rdi
        add rbx, 7
        shr rbx, 3
        imul rbx, rax
        jmp rot_LBB1_48
rot_LBB1_43:
        mov rbx, qword[rbp - 88]
        jmp rot_LBB1_48
rot_LBB1_75:
        mov r13d, r10d
rot_LBB1_76:
        mov eax, r13d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
rot_LBB2_1:
        cmp rax, rcx
        je rot_LBB2_2
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp rot_LBB2_1
rot_LBB2_2:
        pop rbp
        ret
