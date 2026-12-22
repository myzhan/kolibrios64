; Generated native x86-64 assembly.
find_lower:
        push rbp
        mov rbp, rsp
        mov ax, 32
        cmp edi, 160
        je wvfind_LBB0_7
        lea eax, [rdi - 65]
        cmp ax, 25
        ja wvfind_LBB0_4
        or edi, 32
        jmp wvfind_LBB0_3
wvfind_LBB0_4:
        lea eax, [rdi - 1040]
        cmp ax, 31
        ja wvfind_LBB0_6
        add edi, 32
wvfind_LBB0_3:
        mov eax, edi
        jmp wvfind_LBB0_7
wvfind_LBB0_6:
        cmp di, 1025
        mov eax, 1105
        cmovne eax, edi
wvfind_LBB0_7:
        pop rbp
        ret
find_run:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov dword[rbp - 48], r9d
        mov qword[rbp - 88], r8
        mov qword[rbp - 72], rcx
        mov r14, rdx
        mov ebx, esi
        mov r12, rdi
        lea rax, [rdi + 17]
        mov ecx, esi
wvfind_LBB1_1:
        sub ecx, 1
        jb wvfind_LBB1_3
        and byte[rax], -2
        add rax, 20
        jmp wvfind_LBB1_1
wvfind_LBB1_3:
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, 127
        setae al
        cmp dword[rbp - 48], 0
        sete cl
        mov qword[rbp - 56], 0
        or cl, al
        jne wvfind_LBB1_31
        mov eax, dword[rbp - 72]
        mov qword[rbp - 96], rax
        lea r15, [rax + rax]
        xor r13d, r13d
wvfind_LBB1_5:
        cmp r15, r13
        je wvfind_LBB1_6
        movzx edi, word[r14 + r13]
        call find_lower
        mov word[rbp + r13 - 352], ax
        add r13, 2
        jmp wvfind_LBB1_5
wvfind_LBB1_6:
        movzx r14d, word[rbp - 352]
        mov r9d, ebx
        xor r15d, r15d
        xor r13d, r13d
        mov qword[rbp - 56], 0
        mov word[rbp - 42], r14w
        mov qword[rbp - 64], r9
wvfind_LBB1_7:
        cmp r13, r9
        je wvfind_LBB1_31
        imul ebx, r13d, 20
        cmp word[r12 + rbx], -1
        je wvfind_LBB1_30
        movzx eax, word[r12 + rbx + 2]
        cmp ax, -3840
        sete cl
        mov edx, eax
        add edx, 4096
        cmp dx, 75
        setb dl
        or dl, cl
        jne wvfind_LBB1_30
        movzx edi, ax
        call find_lower
        cmp ax, r14w
        jne wvfind_LBB1_11
        mov qword[rbp - 80], r15
        mov ebx, dword[r12 + rbx + 4]
        lea r15, [r13 + 1]
        push 1
        pop r14
wvfind_LBB1_13:
        mov r9, qword[rbp - 64]
        mov r15d, r15d
        imul rax, r15, 20
wvfind_LBB1_14:
        cmp r14, qword[rbp - 96]
        jae wvfind_LBB1_22
        cmp r15, r9
        jae wvfind_LBB1_22
        mov ecx, eax
        and ecx, -4
        cmp dword[r12 + rcx + 4], ebx
        jne wvfind_LBB1_22
        cmp word[r12 + rcx], -1
        je wvfind_LBB1_22
        movzx ecx, word[r12 + rcx + 2]
        cmp cx, -3840
        je wvfind_LBB1_22
        inc r15
        lea edx, [rcx + 4096]
        add rax, 20
        cmp dx, 75
        jb wvfind_LBB1_14
        movzx edi, cx
        call find_lower
        cmp ax, word[rbp + 2*r14 - 352]
        jne wvfind_LBB1_21
        inc r14
        jmp wvfind_LBB1_13
wvfind_LBB1_11:
        mov r9, qword[rbp - 64]
        jmp wvfind_LBB1_30
wvfind_LBB1_21:
        mov r9, qword[rbp - 64]
wvfind_LBB1_22:
        cmp dword[rbp - 72], r14d
        jne wvfind_LBB1_23
        mov r8, qword[rbp - 56]
        lea eax, [8*r8]
        mov rcx, qword[rbp - 88]
        mov dword[rcx + rax], r13d
        mov dword[rcx + rax + 4], r15d
        mov eax, r15d
        mov r15, qword[rbp - 80]
        mov rcx, r15
        mov rdx, r13
        movzx r14d, word[rbp - 42]
wvfind_LBB1_25:
        cmp rdx, rax
        jae wvfind_LBB1_29
        mov esi, ecx
        and esi, -4
        movzx edi, word[r12 + rsi + 2]
        add edi, 4096
        cmp di, 75
        jb wvfind_LBB1_28
        or byte[r12 + rsi + 17], 1
wvfind_LBB1_28:
        inc rdx
        add rcx, 20
        jmp wvfind_LBB1_25
wvfind_LBB1_23:
        movzx r14d, word[rbp - 42]
        mov r15, qword[rbp - 80]
        jmp wvfind_LBB1_30
wvfind_LBB1_29:
        inc r8d
        mov qword[rbp - 56], r8
        cmp r8d, dword[rbp - 48]
        jae wvfind_LBB1_31
wvfind_LBB1_30:
        inc r13
        add r15, 20
        jmp wvfind_LBB1_7
wvfind_LBB1_31:
        mov rax, qword[rbp - 56]
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
virtual at 0

end virtual
