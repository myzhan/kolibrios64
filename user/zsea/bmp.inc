; Generated native x86-64 assembly.
zsea_bmp_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r13d, r9d
        mov dword[rbp - 64], r8d
        mov r15, rcx
        mov rbx, rdx
        mov r14, rsi
        mov r12d, edi
        lea rsi, [zsea_bmp_L_str]
        push 23
        pop rdi
        xor edx, edx
        call zsea_process
        test rax, rax
        jle zsea_bmp_LBB0_3
        mov dword[rbp - 44], r13d
        mov qword[rbp - 56], r15
        mov qword[rbp - 72], rbx
        lea rdx, [zsea_bmp_L_str_1]
        push 29
        pop r13
        mov rdi, r13
        mov r15, rax
        mov rsi, rax
        call zsea_process
        mov rbx, rax
        lea rdx, [zsea_bmp_L_str_2]
        mov rdi, r13
        mov qword[rbp - 112], r15
        mov rsi, r15
        call zsea_process
        mov r13, rax
        test rbx, rbx
        setle al
        test r13, r13
        setle cl
        or cl, al
        push -1
        pop rax
        je zsea_bmp_LBB0_4
        mov ebx, eax
        jmp zsea_bmp_LBB0_13
zsea_bmp_LBB0_3:
        push -1
        pop rbx
        jmp zsea_bmp_LBB0_14
zsea_bmp_LBB0_4:
        mov edi, r12d
        mov rsi, r14
        mov r15, qword[rbp - 72]
        mov rdx, r15
        call k64_read_image_file
        test rax, rax
        je zsea_bmp_LBB0_12
        add rax, r15
        lea rdi, [rbp - 136]
        mov qword[rdi], rax
        and qword[rdi + 8], 0
        and dword[rdi + 16], 0
        mov dword[rdi + 20], r14d
        call rbx
        test eax, eax
        je zsea_bmp_LBB0_15
zsea_bmp_LBB0_6:
        xor r15d, r15d
zsea_bmp_LBB0_7:
        mov rsi, qword[rbp - 128]
zsea_bmp_LBB0_8:
        test rsi, rsi
        je zsea_bmp_LBB0_10
        push 49
        pop rdi
        xor edx, edx
        call zsea_process
zsea_bmp_LBB0_10:
        xor ebx, ebx
        test r15b, r15b
        jne zsea_bmp_LBB0_13
        mov rdi, qword[rbp - 72]
        call k64_image_resize
zsea_bmp_LBB0_12:
        push -1
        pop rbx
zsea_bmp_LBB0_13:
        push 25
        pop rdi
        mov rsi, qword[rbp - 112]
        xor edx, edx
        call zsea_process
zsea_bmp_LBB0_14:
        mov eax, ebx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
zsea_bmp_LBB0_15:
        lea rbx, [rbp - 136]
        mov rdi, rbx
        call r13
        or eax, dword[rbx + 16]
        sete al
        mov rsi, qword[rbx + 8]
        test rsi, rsi
        setne cl
        and cl, al
        cmp cl, 1
        jne zsea_bmp_LBB0_38
        mov ebx, dword[rsi + 4]
        cmp dword[rsi], 542589266
        mov r14d, dword[rsi + 8]
        setne al
        test ebx, ebx
        sete cl
        test r14d, r14d
        sete dl
        or dl, cl
        or dl, al
        mov ecx, dword[rbp - 64]
        cmp ebx, ecx
        seta al
        cmp r14d, ecx
        seta cl
        or cl, al
        or cl, dl
        jne zsea_bmp_LBB0_6
        mov eax, ebx
        mov edx, r14d
        imul rax, rdx
        mov ecx, dword[rbp - 44]
        cmp rax, rcx
        ja zsea_bmp_LBB0_6
        mov r9d, dword[rsi + 28]
        cmp r9d, 44
        jb zsea_bmp_LBB0_6
        mov ecx, dword[rsi + 12]
        xor r15d, r15d
        cmp ecx, 32
        ja zsea_bmp_LBB0_7
        mov edi, ecx
        mov r8, 4295065872
        bt r8, rdi
        jae zsea_bmp_LBB0_7
        mov rdi, qword[rbp - 136]
        movzx r12d, byte[rdi + 28]
        cmp ecx, 8
        mov r15, qword[rbp - 72]
        ja zsea_bmp_LBB0_24
        cmp dword[rsi + 20], 44
        jne zsea_bmp_LBB0_6
        mov edi, dword[rsi + 24]
        push 4
        pop r8
        shl r8d, cl
        xor r8d, edi
        add edi, 44
        xor r9d, edi
        or r9d, r8d
        jne zsea_bmp_LBB0_6
zsea_bmp_LBB0_24:
        cmp ecx, 15
        push 16
        pop rdi
        mov r13, rdi
        cmove ecx, edi
        imul ecx, ebx
        add ecx, 7
        shr ecx, 3
        mov edi, dword[rsi + 32]
        imul rcx, rdx
        cmp rcx, rdi
        jne zsea_bmp_LBB0_6
        mov qword[rbp - 88], rsi
        lea rdi, [r15 + 4*rax]
        call k64_image_resize
        mov rsi, rax
        mov rax, r15
        xor r15d, r15d
        test rsi, rsi
        js zsea_bmp_LBB0_7
        mov rcx, qword[rbp - 56]
        mov qword[rcx], rsi
        add rsi, rax
        mov qword[rcx + 8], rsi
        mov dword[rcx + 16], ebx
        mov dword[rcx + 20], r14d
        mov dword[rcx + 24], r12d
        mov rax, qword[rbp - 88]
        mov r9d, dword[rax + 28]
        add r9, rax
        mov r10d, dword[rax + 20]
        add r10, rax
        mov r11d, dword[rax + 4]
        mov edi, dword[rax + 12]
        cmp edi, 15
        cmovne r13d, edi
        imul r13d, r11d
        add r13d, 7
        shr r13d, 3
        mov qword[rbp - 96], r13
        xor eax, eax
        cmp edi, 16
        sete al
        shl eax, 5
        or eax, 31
        lea ecx, [rdi - 5]
        mov dword[rbp - 56], ecx
        mov dword[rbp - 44], eax
        shr eax, 1
        mov dword[rbp - 80], eax
        push -1
        pop r14
        mov ecx, edi
        shl r14d, cl
        not r14d
        shl r11, 2
        xor ecx, ecx
        mov qword[rbp - 104], r11
        mov r12d, dword[rbp - 44]
zsea_bmp_LBB0_27:
        mov rax, qword[rbp - 88]
        cmp ecx, dword[rax + 8]
        jae zsea_bmp_LBB0_39
        mov dword[rbp - 76], ecx
        xor ebx, ebx
        push 1
        pop rax
        mov r8d, eax
        xor r15d, r15d
        mov qword[rbp - 64], rsi
zsea_bmp_LBB0_29:
        cmp r11, rbx
        je zsea_bmp_LBB0_37
        cmp edi, 8
        ja zsea_bmp_LBB0_32
        mov eax, r15d
        shr eax, 3
        movzx eax, byte[r9 + rax]
        mov edx, r15d
        and edx, 7
        add edx, edi
        mov cl, 8
        sub cl, dl
        shr eax, cl
        and eax, r14d
        mov eax, dword[r10 + 4*rax]
        jmp zsea_bmp_LBB0_36
zsea_bmp_LBB0_32:
        cmp edi, 16
        ja zsea_bmp_LBB0_34
        lea eax, [r8 - 1]
        movzx r13d, byte[r9 + rax]
        mov eax, r8d
        mov esi, r14d
        mov r14, r10
        movzx r10d, byte[r9 + rax]
        shl r10d, 8
        or r10d, r13d
        mov eax, r10d
        mov ecx, dword[rbp - 56]
        shr eax, cl
        and eax, 31
        imul eax, eax, 255
        add eax, 15
        xor edx, edx
        mov r11w, 31
        div r11w
        mov ecx, eax
        shl ecx, 16
        shr r10d, 5
        and r10d, r12d
        imul eax, r10d, 255
        add eax, dword[rbp - 80]
        xor edx, edx
        div r12w
        movzx r10d, ax
        shl r10d, 8
        and r13d, 31
        imul eax, r13d, 255
        add eax, 15
        xor edx, edx
        div r11w
        movzx eax, ax
        or eax, r10d
        mov r10, r14
        mov r14d, esi
        mov rsi, qword[rbp - 64]
        mov r11, qword[rbp - 104]
        jmp zsea_bmp_LBB0_35
zsea_bmp_LBB0_34:
        mov eax, ebx
        and eax, -4
        movzx ecx, word[r9 + rax]
        movzx eax, byte[r9 + rax + 2]
        shl eax, 16
zsea_bmp_LBB0_35:
        or eax, ecx
zsea_bmp_LBB0_36:
        and eax, 16777215
        mov dword[rsi + rbx], eax
        add r15d, edi
        add r8d, 2
        add rbx, 4
        jmp zsea_bmp_LBB0_29
zsea_bmp_LBB0_37:
        mov ecx, dword[rbp - 76]
        inc ecx
        add r9, qword[rbp - 96]
        add rsi, rbx
        jmp zsea_bmp_LBB0_27
zsea_bmp_LBB0_38:
        xor r15d, r15d
        jmp zsea_bmp_LBB0_8
zsea_bmp_LBB0_39:
        mov r15b, 1
        jmp zsea_bmp_LBB0_7
zsea_bmp_L_str:
        db 47,76,73,66,47,67,78,86,95,66,77,80,46,75,54,52,0
zsea_bmp_L_str_1:
        db 67,104,101,99,107,95,72,101,97,100,101,114,0
zsea_bmp_L_str_2:
        db 83,84,65,82,84,0
