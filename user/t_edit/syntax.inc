; Generated native x86-64 assembly.
te_index:
        mov rcx, rdx
        mov eax, esi
        lea edx, [rax - 410001]
        xor esi, esi
        cmp edx, -409969
        jb tesyn_LBB0_9
        mov r8d, dword[rdi]
        lea edx, [r8 - 257]
        cmp edx, -256
        jb tesyn_LBB0_9
        lea edx, [4*r8 + 32]
        cmp edx, eax
        ja tesyn_LBB0_9
        lea edx, [4*r8]
        mov r9d, dword[rdi + 4]
        sub eax, edx
        add eax, -32
        xor esi, esi
        push 48
        pop r10
        xor edx, edx
        div r10d
        cmp r9d, eax
        ja tesyn_LBB0_9
        xor eax, eax
tesyn_LBB0_5:
        cmp rax, 256
        je tesyn_LBB0_6
        and dword[rcx + 4*rax], 0
        inc rax
        jmp tesyn_LBB0_5
tesyn_LBB0_6:
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi + 4]
        imul rax, rdx, 48
        lea rax, [rax + 4*r8]
        add rax, rdi
        add rax, -16
        push 1
        pop rsi
        mov r8, rdx
tesyn_LBB0_7:
        sub r8, 1
        jb tesyn_LBB0_8
        movzx r9d, byte[rax + 47]
        cmp dword[rdi], r9d
        jbe tesyn_LBB0_11
        movzx r9d, byte[rax]
        test r9, r9
        je tesyn_LBB0_11
        mov r9d, dword[rcx + 4*r9]
        lea r10d, [rdx + 255]
        mov dword[rcx + 4*r10], r9d
        movzx r9d, byte[rax]
        mov dword[rcx + 4*r9], edx
tesyn_LBB0_11:
        add rax, -48
        mov rdx, r8
        jmp tesyn_LBB0_7
tesyn_LBB0_8:
        pop rbp
tesyn_LBB0_9:
        mov eax, esi
        ret
te_color:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 88], r8
        mov qword[rbp - 152], rsi
        mov eax, dword[rdi]
        lea r10, [rdi + 4*rax]
        add r10, 32
        mov esi, ecx
        mov qword[rbp - 128], rsi
        lea rax, [rdi + 4*rax]
        add rax, 33
        mov qword[rbp - 136], rax
        xor r11d, r11d
        mov dword[rbp - 60], ecx
        mov qword[rbp - 112], r10
        mov qword[rbp - 72], rdx
tesyn_LBB1_1:
        cmp r11d, ecx
        jae tesyn_LBB1_46
        test r11d, r11d
        je tesyn_LBB1_3
        mov qword[rbp - 56], 0
        lea eax, [r11 - 1]
        mov sil, byte[rdx + rax]
        jmp tesyn_LBB1_5
tesyn_LBB1_3:
        mov qword[rbp - 56], 0
        xor esi, esi
tesyn_LBB1_5:
        mov eax, r11d
        mov qword[rbp - 80], rax
        movzx r12d, byte[rdx + rax]
        mov eax, esi
        or al, 32
        add al, -123
        cmp al, -26
        setb al
        mov qword[rbp - 144], rsi
        cmp sil, 95
        setne sil
        and sil, al
        mov byte[rbp - 41], sil
        mov qword[rbp - 104], r11
        lea r13d, [r11 + 1]
        lea rsi, [rdx + r13]
        mov qword[rbp - 96], 0
        mov qword[rbp - 120], rsi
tesyn_LBB1_6:
        mov rax, qword[rbp - 152]
        mov r12d, dword[rax + 4*r12]
        test r12d, r12d
        je tesyn_LBB1_7
        lea eax, [r12 - 1]
        imul rbx, rax, 48
        movzx r15d, byte[r10 + rbx + 44]
        test r15b, 1
        je tesyn_LBB1_11
        movzx edi, byte[rbp - 144]
        call ident
        mov rsi, qword[rbp - 120]
        mov r10, qword[rbp - 112]
        mov ecx, dword[rbp - 60]
        test eax, eax
        jne tesyn_LBB1_26
tesyn_LBB1_11:
        test r15b, 8
        sete al
        or al, byte[rbp - 41]
        test al, 1
        je tesyn_LBB1_26
        lea rdi, [r10 + rbx]
        add rbx, qword[rbp - 136]
        xor r14d, r14d
tesyn_LBB1_13:
        cmp r14, 39
        je tesyn_LBB1_19
        mov al, byte[rbx + r14]
        test al, al
        je tesyn_LBB1_18
        lea edx, [r14 + r13]
        cmp edx, ecx
        jae tesyn_LBB1_26
        cmp byte[rsi + r14], al
        jne tesyn_LBB1_26
        inc r14
        jmp tesyn_LBB1_13
tesyn_LBB1_19:
        push 40
        pop rax
        mov r14d, eax
        cmp dword[rbp - 56], 39
        jbe tesyn_LBB1_20
        jmp tesyn_LBB1_26
tesyn_LBB1_18:
        inc r14
        cmp dword[rbp - 56], r14d
        jae tesyn_LBB1_26
tesyn_LBB1_20:
        mov rax, qword[rbp - 104]
        add eax, r14d
        cmp eax, ecx
        jae tesyn_LBB1_21
        mov eax, eax
        mov rdx, qword[rbp - 72]
        mov al, byte[rdx + rax]
        jmp tesyn_LBB1_23
tesyn_LBB1_21:
        xor eax, eax
tesyn_LBB1_23:
        test r15b, 2
        je tesyn_LBB1_25
        mov rbx, rdi
        movzx edi, al
        call ident
        mov rdi, rbx
        mov rsi, qword[rbp - 120]
        mov r10, qword[rbp - 112]
        mov ecx, dword[rbp - 60]
        test eax, eax
        jne tesyn_LBB1_26
tesyn_LBB1_25:
        mov qword[rbp - 96], rdi
        mov qword[rbp - 56], r14
tesyn_LBB1_26:
        add r12d, 255
        jmp tesyn_LBB1_6
tesyn_LBB1_7:
        mov r14, qword[rbp - 96]
        test r14, r14
        je tesyn_LBB1_8
        mov rbx, qword[rbp - 56]
        add ebx, dword[rbp - 104]
        movzx eax, byte[r14 + 44]
        test al, 4
        mov rdi, qword[rbp - 88]
        jne tesyn_LBB1_28
        test al, 16
        mov rdx, qword[rbp - 72]
        mov r8, qword[rbp - 128]
        mov r11, qword[rbp - 80]
        je tesyn_LBB1_42
        mov eax, ebx
        cmp ecx, ebx
        cmova ebx, ecx
tesyn_LBB1_38:
        cmp rax, r8
        jae tesyn_LBB1_42
        mov sil, byte[rdx + rax]
        add sil, -48
        cmp sil, 9
        ja tesyn_LBB1_41
        inc rax
        jmp tesyn_LBB1_38
tesyn_LBB1_8:
        mov rax, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        mov byte[rax + rdx], 0
        mov r11d, r13d
        mov rdx, qword[rbp - 72]
        jmp tesyn_LBB1_1
tesyn_LBB1_28:
        movzx eax, byte[r14 + 45]
        cmp al, 13
        push 10
        pop rdx
        cmove eax, edx
        mov rdx, qword[rbp - 72]
        mov r11, qword[rbp - 80]
tesyn_LBB1_29:
        cmp ebx, ecx
        jae tesyn_LBB1_42
        lea r8d, [rbx + 1]
        mov esi, ebx
        mov sil, byte[rdx + rsi]
        cmp al, sil
        je tesyn_LBB1_31
        mov r9b, byte[r14 + 46]
        cmp sil, r9b
        je tesyn_LBB1_33
        mov ebx, r8d
        jmp tesyn_LBB1_35
tesyn_LBB1_33:
        add ebx, 2
tesyn_LBB1_35:
        test r9b, r9b
        cmove ebx, r8d
        cmp r8d, ecx
        cmovae ebx, r8d
        jmp tesyn_LBB1_29
tesyn_LBB1_31:
        mov ebx, r8d
        jmp tesyn_LBB1_42
tesyn_LBB1_41:
        mov ebx, eax
tesyn_LBB1_42:
        mov eax, ebx
tesyn_LBB1_43:
        cmp r11, rax
        jae tesyn_LBB1_45
        mov sil, byte[r14 + 47]
        mov byte[rdi + r11], sil
        inc r11
        jmp tesyn_LBB1_43
tesyn_LBB1_45:
        jmp tesyn_LBB1_1
tesyn_LBB1_46:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ident:
        push rbp
        mov rbp, rsp
        mov eax, edi
        or al, 32
        add al, -97
        cmp al, 26
        setb al
        cmp edi, 95
        sete cl
        lea edx, [rdi - 48]
        cmp dl, 10
        setb dl
        or dl, cl
        or dl, al
        movzx eax, dl
        pop rbp
        ret
te_filter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        mov qword[rbp - 72], rcx
        mov byte[r9], 0
        mov eax, dword[rdi]
        lea rcx, [rdi + 4*rax]
        add rcx, 32
        mov dword[rbp - 48], edx
        and edx, -8
        mov dword[rbp - 52], edx
        lea eax, [4*rax]
        sub r8d, eax
        add r8d, -32
        mov dword[rbp - 44], r8d
        xor r15d, r15d
        push 40
        pop r12
        push 46
        pop r13
        mov rbx, rcx
        xor eax, eax
        mov qword[rbp - 64], rdi
tesyn_LBB3_1:
        mov edx, dword[rdi + 4]
        cmp r15, rdx
        jae tesyn_LBB3_39
        imul rdx, r15, 48
        add rdx, rcx
        xor r8d, r8d
tesyn_LBB3_3:
        cmp r8, 40
        je tesyn_LBB3_4
        mov r10b, byte[rbx + r8]
        add r10b, -32
        cmp r10b, 94
        ja tesyn_LBB3_7
        inc r8
        jmp tesyn_LBB3_3
tesyn_LBB3_4:
        mov r8d, r12d
tesyn_LBB3_11:
        mov r11d, r8d
        xor r8d, r8d
tesyn_LBB3_12:
        cmp r11, r8
        je tesyn_LBB3_18
        mov r14b, byte[rsi + r8]
        test r14b, r14b
        je tesyn_LBB3_19
        mov r10b, byte[rbx + r8]
        cmp r14b, r10b
        je tesyn_LBB3_17
        xor r14b, r10b
        cmp r14b, 32
        jne tesyn_LBB3_19
        or r10b, 32
        add r10b, -97
        cmp r10b, 25
        ja tesyn_LBB3_19
tesyn_LBB3_17:
        inc r8
        jmp tesyn_LBB3_12
tesyn_LBB3_7:
        test r8, r8
        je tesyn_LBB3_8
        cmp byte[rbx + r8], 0
        je tesyn_LBB3_11
        jmp tesyn_LBB3_8
tesyn_LBB3_18:
        mov r8d, r11d
tesyn_LBB3_19:
        mov r8d, r8d
        cmp byte[rsi + r8], 0
        je tesyn_LBB3_20
tesyn_LBB3_8:
        mov r10d, eax
tesyn_LBB3_9:
        inc r15
        add rbx, 48
        mov eax, r10d
        jmp tesyn_LBB3_1
tesyn_LBB3_20:
        lea r10d, [rax + 1]
        mov r8d, eax
        sub r8d, dword[rbp - 52]
        cmp r8d, 7
        ja tesyn_LBB3_9
        mov r8d, r8d
        imul r8, r8, 41
        add r8, qword[rbp - 72]
        xor r14d, r14d
tesyn_LBB3_22:
        cmp r11, r14
        je tesyn_LBB3_23
        mov r12b, byte[rbx + r14]
        mov byte[r8 + r14], r12b
        inc r14
        jmp tesyn_LBB3_22
tesyn_LBB3_23:
        mov byte[r11 + r8], 0
        cmp eax, dword[rbp - 48]
        jne tesyn_LBB3_24
        mov r12d, dword[rdx + 40]
        test r12, r12
        je tesyn_LBB3_24
        mov eax, dword[rdi + 4]
        imul rdi, rax, 48
        add rdi, rcx
        imul r14d, eax, -48
        add r14d, dword[rbp - 44]
        xor r11d, r11d
tesyn_LBB3_28:
        mov eax, r11d
        cmp r12, r14
        jae tesyn_LBB3_34
        cmp r11d, 183
        ja tesyn_LBB3_34
        movzx edx, byte[rdi + r12]
        cmp edx, 10
        je tesyn_LBB3_37
        cmp edx, 13
        je tesyn_LBB3_38
        test edx, edx
        je tesyn_LBB3_35
        movzx edx, dl
        cmp dl, 33
        mov r8, rcx
        push 32
        pop rcx
        cmovb edx, ecx
        mov rcx, r8
        inc r11d
        mov byte[r9 + rax], dl
        jmp tesyn_LBB3_38
tesyn_LBB3_37:
        mov eax, r11d
        inc r11d
        mov byte[r9 + rax], 32
        mov eax, r11d
        xor edx, edx
        div r13d
        imul eax, eax, 46
        cmp eax, r11d
        jne tesyn_LBB3_37
tesyn_LBB3_38:
        inc r12
        jmp tesyn_LBB3_28
tesyn_LBB3_24:
        push 40
        pop r12
        jmp tesyn_LBB3_9
tesyn_LBB3_34:
        cmp r11d, 184
        jae tesyn_LBB3_36
tesyn_LBB3_35:
        mov byte[r9 + rax], 0
tesyn_LBB3_36:
        push 40
        pop r12
        mov rdi, qword[rbp - 64]
        jmp tesyn_LBB3_9
tesyn_LBB3_39:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
virtual at 0

end virtual
