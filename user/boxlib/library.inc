; Generated native x86-64 assembly.
edit_box_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 72], rsi
        cmp qword[rdi + 40], 0
        je boxlib_LBB0_8
        mov rbx, rdi
        mov eax, -65536
        add eax, dword[rdi]
        cmp eax, -65532
        jb boxlib_LBB0_8
        mov rdi, rbx
        call geometry
        mov rcx, qword[rbx + 40]
        mov eax, dword[rbx + 60]
        mov qword[rbp - 88], rcx
        mov byte[rcx + rax], 0
        mov esi, dword[rbx + 56]
        mov eax, 16777215
        and eax, dword[rbx + 28]
        mov dword[rbp - 60], eax
        mov r15d, dword[rbx]
        mov r13d, dword[rbx + 4]
        mov qword[rbp - 80], r13
        mov r12d, dword[rbx + 8]
        mov eax, dword[rbx + 80]
        mov qword[rbp - 56], rax
        lea edx, [r15 + 1]
        lea ecx, [rax + 1]
        xor eax, eax
        mov dword[rbp - 64], esi
        test sil, 2
        sete al
        mov r8d, dword[rbx + 4*rax + 20]
        mov edi, r13d
        mov esi, r12d
        mov r14, qword[rbp - 72]
        call qword[r14]
        lea edi, [r13 + 1]
        lea esi, [r12 + 1]
        dec r15d
        mov rax, qword[rbp - 56]
        lea ecx, [rax - 1]
        mov r8d, dword[rbx + 12]
        mov edx, r15d
        call qword[r14]
        movzx eax, word[rbx + 76]
        mov ecx, dword[rbx + 64]
        cmp eax, ecx
        mov edx, ecx
        cmovb edx, eax
        mov qword[rbp - 104], rdx
        mov r13d, dword[rbx + 68]
        cmova ecx, eax
        mov qword[rbp - 96], rcx
        mov r14, qword[rbp - 80]
        add r14d, 2
        add r12d, 2
        mov rax, qword[rbp - 56]
        add eax, -3
        mov qword[rbp - 56], rax
boxlib_LBB0_3:
        mov eax, dword[rbx + 60]
        cmp r13, rax
        jae boxlib_LBB0_5
        xor r15d, r15d
        sub r15d, dword[rbx + 68]
        add r15, r13
        movzx eax, word[rbx + 78]
        cmp r15d, eax
        jae boxlib_LBB0_5
        mov edx, dword[rbx + 84]
        imul r15d, edx
        add r15d, r14d
        test byte[rbp - 64], 2
        je boxlib_LBB0_13
        cmp r13, qword[rbp - 104]
        jb boxlib_LBB0_13
        cmp r13, qword[rbp - 96]
        jae boxlib_LBB0_13
        mov r8d, dword[rbx + 16]
        mov edi, r15d
        mov esi, r12d
        mov rcx, qword[rbp - 56]
        mov rax, qword[rbp - 72]
        call qword[rax]
boxlib_LBB0_13:
        mov al, 42
        test byte[rbx + 56], 1
        jne boxlib_LBB0_15
        mov rax, qword[rbp - 88]
        mov al, byte[rax + r13]
boxlib_LBB0_15:
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        movzx edx, byte[rbx + 31]
        and edx, 23
        mov edi, r15d
        mov esi, r12d
        mov ecx, dword[rbp - 60]
        lea r8, [rbp - 42]
        mov rax, qword[rbp - 72]
        call qword[rax + 8]
        inc r13
        jmp boxlib_LBB0_3
boxlib_LBB0_5:
        mov edx, dword[rbp - 64]
        shr dl, 1
        mov eax, dword[rbx + 56]
        bt eax, 11
        setae cl
        test dl, cl
        je boxlib_LBB0_7
        movzx edi, word[rbx + 72]
        movzx esi, word[rbx + 74]
        push 1
        pop rdx
        mov rcx, qword[rbp - 56]
        mov r8d, dword[rbp - 60]
        mov rax, qword[rbp - 72]
        call qword[rax]
        mov eax, dword[rbx + 56]
boxlib_LBB0_7:
        or eax, 16
        mov dword[rbx + 56], eax
boxlib_LBB0_8:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
geometry:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi]
        mov esi, dword[rdi + 28]
        mov eax, esi
        shr eax, 24
        and eax, 7
        inc eax
        and esi, 268435456
        push 9
        pop rdx
        push 16
        pop r8
        cmove r8d, edx
        imul r8d, eax
        add r8d, 4
        mov dword[rdi + 80], r8d
        shr esi, 27
        add esi, 6
        imul esi, eax
        mov dword[rdi + 84], esi
        xor eax, eax
        cmp ecx, 5
        jb boxlib_LBB1_2
        add ecx, -4
        mov eax, ecx
        xor edx, edx
        div esi
boxlib_LBB1_2:
        mov edx, 65535
        cmp eax, edx
        mov ecx, 65535
        cmovb ecx, eax
        mov word[rdi + 78], cx
        mov ecx, dword[rdi + 60]
        mov r9d, dword[rdi + 32]
        mov r8d, dword[rdi + 56]
        cmp r9d, ecx
        cmovb ecx, r9d
        cmp ecx, edx
        cmovae ecx, edx
        mov dword[rdi + 60], ecx
        mov edx, dword[rdi + 64]
        cmp edx, ecx
        cmovae edx, ecx
        mov dword[rdi + 64], edx
        movzx r9d, word[rdi + 76]
        cmp r9d, ecx
        cmovae r9d, ecx
        mov word[rdi + 76], r9w
        test r8b, 4
        jne boxlib_LBB1_4
        mov word[rdi + 76], dx
        mov r9d, edx
boxlib_LBB1_4:
        cmp edx, r9d
        jne boxlib_LBB1_6
        and r8d, -5
        mov dword[rdi + 56], r8d
boxlib_LBB1_6:
        xor r8d, r8d
        sub ecx, eax
        cmovb ecx, r8d
        mov r8d, dword[rdi + 68]
        cmp edx, ecx
        cmovb ecx, edx
        cmp r8d, ecx
        cmovb ecx, r8d
        mov r8d, edx
        sub r8d, ecx
        mov r9d, edx
        sub r9d, eax
        cmp r8d, eax
        cmovbe r9d, ecx
        mov dword[rdi + 68], r9d
        sub edx, r9d
        imul edx, esi
        mov eax, dword[rdi + 4]
        mov ecx, dword[rdi + 8]
        add eax, edx
        inc eax
        mov word[rdi + 72], ax
        add ecx, 2
        mov word[rdi + 74], cx
        pop rbp
        ret
edit_box_set_text:
        push rbp
        mov rbp, rsp
        test rdx, rdx
        je boxlib_LBB2_7
        mov rax, qword[rdi + 40]
        test rax, rax
        je boxlib_LBB2_7
        xor ecx, ecx
        mov r8d, 65535
boxlib_LBB2_3:
        mov r9d, dword[rdi + 32]
        cmp r9d, r8d
        cmovae r9d, r8d
        cmp rcx, r9
        jae boxlib_LBB2_6
        mov r9b, byte[rdx + rcx]
        test r9b, r9b
        je boxlib_LBB2_6
        mov byte[rax + rcx], r9b
        inc rcx
        jmp boxlib_LBB2_3
boxlib_LBB2_7:
        pop rbp
        ret
boxlib_LBB2_6:
        mov byte[rax + rcx], 0
        mov dword[rdi + 60], ecx
        mov dword[rdi + 64], ecx
        and dword[rdi + 56], -261
        pop rbp
        jmp edit_box_draw
edit_box_mouse:
        test byte[rdi + 57], 8
        jne boxlib_LBB3_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r8d
        mov r13d, ecx
        mov r12d, edx
        mov rbx, rsi
        mov r14, rdi
        call geometry
        sub r12d, dword[r14 + 4]
        mov ecx, r15d
        and ecx, 256
        jne boxlib_LBB3_3
        mov eax, dword[r14 + 56]
        jmp boxlib_LBB3_9
boxlib_LBB3_16:
        ret
boxlib_LBB3_3:
        cmp r12d, dword[r14]
        ja boxlib_LBB3_5
        sub r13d, dword[r14 + 8]
        cmp r13d, dword[r14 + 80]
        jbe boxlib_LBB3_7
boxlib_LBB3_5:
        mov eax, dword[r14 + 56]
        bt eax, 14
        jb boxlib_LBB3_9
        and eax, -16647
        jmp boxlib_LBB3_8
boxlib_LBB3_7:
        mov eax, -263
        and eax, dword[r14 + 56]
        or eax, 258
boxlib_LBB3_8:
        mov dword[r14 + 56], eax
boxlib_LBB3_9:
        bt eax, 8
        jae boxlib_LBB3_13
        xor esi, esi
        cmp r12d, 2
        jl boxlib_LBB3_12
        mov esi, dword[r14 + 84]
        mov eax, esi
        shr eax, 1
        add eax, r12d
        add eax, -2
        xor edx, edx
        div esi
        mov esi, eax
boxlib_LBB3_12:
        add esi, dword[r14 + 68]
        test r12d, r12d
        sets al
        test esi, esi
        setne dl
        and dl, al
        movzx eax, dl
        sub esi, eax
        mov eax, dword[r14 + 60]
        cmp esi, eax
        cmovae esi, eax
        shr ecx, 8
        xor ecx, 1
        mov rdi, r14
        mov edx, ecx
        call select_to
boxlib_LBB3_13:
        test r15b, 1
        jne boxlib_LBB3_15
        and byte[r14 + 57], -2
boxlib_LBB3_15:
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_box_draw
select_to:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 56]
        test al, 4
        jne boxlib_LBB4_2
        movzx ecx, word[rdi + 64]
        mov word[rdi + 76], cx
boxlib_LBB4_2:
        mov dword[rdi + 64], esi
        test edx, edx
        je boxlib_LBB4_5
        movzx ecx, word[rdi + 76]
        cmp esi, ecx
        jne boxlib_LBB4_4
boxlib_LBB4_5:
        and eax, -5
        jmp boxlib_LBB4_6
boxlib_LBB4_4:
        or eax, 4
boxlib_LBB4_6:
        mov dword[rdi + 56], eax
        pop rbp
        ret
edit_box_replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r13d, r13d
        cmp qword[rdi + 40], 0
        je boxlib_LBB5_10
        mov r14, rdi
        mov eax, 2050
        and eax, dword[rdi + 56]
        cmp eax, 2
        jne boxlib_LBB5_10
        mov r15d, ecx
        mov r12, rdx
        mov qword[rbp - 56], rsi
        mov rdi, r14
        call geometry
        movzx eax, word[r14 + 76]
        mov edx, dword[r14 + 64]
        mov ecx, eax
        sub ecx, edx
        mov r11d, edx
        mov r8d, edx
        cmova r8d, eax
        cmovb r11d, eax
        mov esi, dword[r14 + 32]
        mov edi, dword[r14 + 60]
        mov r9d, edx
        sub r9d, eax
        cmovb r9d, ecx
        mov ecx, edi
        sub ecx, r9d
        mov r9d, 65535
        cmp esi, r9d
        cmovb r9d, esi
        sub r9d, ecx
        cmp r15d, r9d
        ja boxlib_LBB5_10
        test r15d, r15d
        setne sil
        test r12, r12
        sete r9b
        test r9b, sil
        jne boxlib_LBB5_10
        mov esi, r15d
        xor r9d, r9d
        mov ebx, 32768
boxlib_LBB5_5:
        cmp rsi, r9
        je boxlib_LBB5_11
        mov r10b, byte[r12 + r9]
        xor r13d, r13d
        cmp r10b, 32
        jb boxlib_LBB5_10
        cmp r10b, 127
        je boxlib_LBB5_10
        add r10b, -58
        inc r9
        cmp r10b, -11
        ja boxlib_LBB5_5
        mov r10d, dword[r14 + 56]
        and r10d, ebx
        je boxlib_LBB5_5
        jmp boxlib_LBB5_10
boxlib_LBB5_11:
        mov r10, qword[r14 + 40]
        lea r9d, [r11 + r15]
        mov dword[rbp - 44], r9d
        mov r13d, r9d
        sub r13d, r8d
        jbe boxlib_LBB5_15
        mov r13d, r8d
        mov r9d, edi
        add r9d, r15d
        add r9d, r11d
        not r8d
        add r8d, r9d
boxlib_LBB5_13:
        cmp rdi, r13
        jbe boxlib_LBB5_16
        dec rdi
        mov r9d, edi
        mov r9b, byte[r10 + r9]
        mov r11d, r8d
        mov byte[r10 + r11], r9b
        dec r8d
        jmp boxlib_LBB5_13
boxlib_LBB5_15:
        jae boxlib_LBB5_16
        cmp rdx, rax
        mov r8, rax
        cmova r8, rdx
boxlib_LBB5_20:
        mov edi, edi
        cmp r8, rdi
        jae boxlib_LBB5_16
        mov dil, byte[r10 + r8]
        lea r9d, [r8 + r13]
        mov byte[r10 + r9], dil
        inc r8
        mov edi, dword[r14 + 60]
        jmp boxlib_LBB5_20
boxlib_LBB5_16:
        cmp rdx, rax
        cmovb rax, rdx
        xor edx, edx
boxlib_LBB5_17:
        cmp rsi, rdx
        je boxlib_LBB5_18
        mov dil, byte[r12 + rdx]
        lea r8d, [rax + rdx]
        mov byte[r10 + r8], dil
        inc rdx
        jmp boxlib_LBB5_17
boxlib_LBB5_18:
        add ecx, r15d
        mov dword[r14 + 60], ecx
        mov eax, dword[rbp - 44]
        mov dword[r14 + 64], eax
        and byte[r14 + 56], -5
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call edit_box_draw
        push 1
        pop r13
boxlib_LBB5_10:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
edit_box_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp qword[rdi + 40], 0
        je boxlib_LBB6_8
        mov r12d, ecx
        test r12b, r12b
        js boxlib_LBB6_8
        mov r14, rdi
        mov eax, 2050
        and eax, dword[rdi + 56]
        cmp eax, 2
        jne boxlib_LBB6_8
        mov r13d, r8d
        mov r15d, edx
        mov rbx, rsi
        mov rdi, r14
        call geometry
        mov edi, dword[r14 + 64]
        mov esi, dword[r14 + 60]
        movzx r8d, word[r14 + 76]
        cmp r8d, edi
        mov eax, edi
        cmovb eax, r8d
        mov ecx, edi
        cmova ecx, r8d
        test r13b, 4
        sete dl
        cmp r12d, 30
        setne r9b
        or r9b, dl
        jne boxlib_LBB6_7
        and byte[r14 + 56], -5
        and dword[r14 + 64], 0
        push 1
        pop rdx
        mov rdi, r14
boxlib_LBB6_5:
        call select_to
boxlib_LBB6_6:
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_box_draw
boxlib_LBB6_7:
        test r13b, 12
        je boxlib_LBB6_9
boxlib_LBB6_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB6_9:
        and r13d, 3
        cmp r12d, 71
        je boxlib_LBB6_23
        cmp r12d, 75
        je boxlib_LBB6_15
        cmp r12d, 77
        je boxlib_LBB6_17
        cmp r12d, 79
        je boxlib_LBB6_16
        cmp r12d, 82
        jne boxlib_LBB6_18
        xor byte[r14 + 56], -128
        jmp boxlib_LBB6_6
boxlib_LBB6_15:
        xor ecx, ecx
        mov edx, edi
        sub edx, 1
        cmovb edx, ecx
        cmp edi, r8d
        cmove eax, edx
        test r13d, r13d
        cmovne eax, edx
        mov rdi, r14
        mov esi, eax
        jmp boxlib_LBB6_24
boxlib_LBB6_16:
        mov rdi, r14
        jmp boxlib_LBB6_24
boxlib_LBB6_17:
        lea eax, [rdi + 1]
        cmp eax, esi
        cmovb esi, eax
        cmp edi, r8d
        cmove ecx, esi
        test r13d, r13d
        cmovne ecx, esi
        mov rdi, r14
        mov esi, ecx
        jmp boxlib_LBB6_24
boxlib_LBB6_18:
        mov rdx, qword[r14 + 40]
        cmp r12d, 14
        je boxlib_LBB6_20
        cmp r12d, 83
        jne boxlib_LBB6_25
boxlib_LBB6_20:
        cmp edi, r8d
        jne boxlib_LBB6_32
        cmp r12d, 14
        setne dil
        test eax, eax
        sete r8b
        or r8b, dil
        jne boxlib_LBB6_27
        dec eax
        jmp boxlib_LBB6_32
boxlib_LBB6_23:
        mov rdi, r14
        xor esi, esi
boxlib_LBB6_24:
        mov edx, r13d
        jmp boxlib_LBB6_5
boxlib_LBB6_25:
        cmp r15d, 127
        sete r9b
        lea r10d, [r15 - 256]
        cmp r10d, -224
        setb r10b
        or r10b, r9b
        jne boxlib_LBB6_8
        mov r9b, byte[r14 + 57]
        shr r9b, 7
        lea r10d, [r15 - 58]
        cmp r10d, -10
        setb r10b
        test r9b, r10b
        je boxlib_LBB6_20
        jmp boxlib_LBB6_8
boxlib_LBB6_27:
        cmp r12d, 14
        je boxlib_LBB6_32
        cmp r12d, 83
        je boxlib_LBB6_30
        test byte[r14 + 56], -128
        je boxlib_LBB6_32
boxlib_LBB6_30:
        cmp ecx, esi
        jae boxlib_LBB6_32
        inc ecx
boxlib_LBB6_32:
        cmp eax, ecx
        je boxlib_LBB6_37
        mov edi, eax
        mov r8d, ecx
boxlib_LBB6_34:
        cmp r8d, esi
        ja boxlib_LBB6_36
        mov r9d, r8d
        mov r9b, byte[rdx + r9]
        mov r10d, edi
        mov byte[rdx + r10], r9b
        inc r8d
        inc edi
        jmp boxlib_LBB6_34
boxlib_LBB6_36:
        sub esi, ecx
        add esi, eax
boxlib_LBB6_37:
        cmp r12d, 14
        je boxlib_LBB6_44
        cmp r12d, 83
        je boxlib_LBB6_44
        mov ecx, dword[r14 + 32]
        mov edi, 65535
        cmp ecx, edi
        cmovb edi, ecx
        cmp esi, edi
        jae boxlib_LBB6_44
        mov edi, esi
        mov ecx, eax
boxlib_LBB6_41:
        cmp rdi, rcx
        jbe boxlib_LBB6_43
        lea r8, [rdi - 1]
        mov r9d, r8d
        mov r9b, byte[rdx + r9]
        mov byte[rdx + rdi], r9b
        mov rdi, r8
        jmp boxlib_LBB6_41
boxlib_LBB6_43:
        inc eax
        mov byte[rdx + rcx], r15b
        inc esi
boxlib_LBB6_44:
        and byte[r14 + 56], -5
        mov dword[r14 + 60], esi
        mov dword[r14 + 64], eax
        jmp boxlib_LBB6_6
progressbar_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, dword[rdi + 12]
        mov ebx, dword[rdi + 16]
        mov eax, -65536
        lea ecx, [r14 + rax]
        mov edx, -65534
        cmp ecx, edx
        setb cl
        add eax, ebx
        cmp eax, edx
        setb al
        or al, cl
        je boxlib_LBB7_1
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB7_1:
        mov r9, rsi
        mov r15, rdi
        mov edi, dword[rdi + 4]
        mov r12d, dword[r15 + 8]
        mov r8d, dword[r15 + 40]
        mov qword[rbp - 56], rdi
        mov esi, r12d
        mov edx, r14d
        mov ecx, ebx
        mov qword[rbp - 64], r9
        call qword[r9]
        add r14d, -2
        add ebx, -2
        mov r8d, dword[r15 + 24]
        mov eax, dword[r15 + 28]
        xor edx, edx
        mov ecx, eax
        sub ecx, r8d
        jbe boxlib_LBB7_4
        mov esi, dword[r15]
        cmp esi, r8d
        jbe boxlib_LBB7_4
        mov edi, r14d
        cmp esi, eax
        cmovb eax, esi
        sub eax, r8d
        imul rax, rdi
        xor edx, edx
        div rcx
        mov rdx, rax
boxlib_LBB7_4:
        mov rax, qword[rbp - 56]
        lea edi, [rax + 1]
        inc r12d
        mov dword[rbp - 44], r12d
        mov r8d, dword[r15 + 36]
        mov esi, r12d
        mov ecx, ebx
        mov r13, qword[rbp - 64]
        mov r12, rdx
        call qword[r13]
        mov rax, qword[r13]
        mov rcx, qword[rbp - 56]
        lea edi, [r12 + rcx]
        inc edi
        sub r14d, r12d
        mov r8d, dword[r15 + 32]
        mov esi, dword[rbp - 44]
        mov edx, r14d
        mov ecx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
progressbar_progress:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, dword[rdi + 28]
        jae boxlib_LBB8_2
        inc eax
        mov dword[rdi], eax
boxlib_LBB8_2:
        pop rbp
        jmp progressbar_draw
scrollbar_v_draw:
        push rbp
        mov rbp, rsp
        xor edx, edx
        pop rbp
        jmp draw_scroll
draw_scroll:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, edx
        mov qword[rbp - 56], rsi
        mov r12, rdi
        mov esi, edx
        call layout_scroll
        mov r13d, eax
        xor eax, eax
        xor ecx, ecx
        mov dword[rbp - 48], ebx
        test ebx, ebx
        setne al
        sete cl
        movzx eax, word[r12 + 4*rax]
        movzx r14d, word[r12 + 4*rcx]
        test r14d, r14d
        setne cl
        mov edx, dword[r12 + 72]
        add edx, r13d
        mov qword[rbp - 96], rdx
        and dword[r12 + 80], 0
        test ax, ax
        setne dl
        and dl, cl
        cmp dl, 1
        jne boxlib_LBB10_23
        movzx ebx, ax
        mov eax, dword[r12 + 28]
        mov dword[rbp - 60], 0
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        mov r9d, r14d
        push rax
        push rbx
        call scroll_fill
        pop rax
        pop rcx
        cmp r13d, 7
        setb byte[rbp - 41]
        mov qword[rbp - 72], rbx
        cmp bx, 7
        setb al
        mov ecx, r13d
        sub ecx, 1
        mov dword[rbp - 112], ecx
        mov qword[rbp - 88], r12
        jae boxlib_LBB10_2
boxlib_LBB10_4:
        mov r9d, dword[r12 + 68]
        test r9d, r9d
        je boxlib_LBB10_23
        mov r14, r12
        mov eax, dword[r12 + 36]
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov rcx, qword[rbp - 96]
        xor r8d, r8d
        push rax
        mov rbx, qword[rbp - 72]
        push rbx
        call scroll_fill
        pop rax
        pop rcx
        cmp bx, 3
        jb boxlib_LBB10_23
        mov r9d, dword[r14 + 68]
        cmp r9d, 3
        jb boxlib_LBB10_23
        mov rax, qword[rbp - 96]
        lea r12d, [rax + 1]
        add r9d, -2
        mov rax, qword[rbp - 72]
        lea ebx, [rax - 2]
        mov eax, dword[r14 + 32]
        push 1
        pop r8
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov ecx, r12d
        push rax
        push rbx
        call scroll_fill
        pop rax
        pop rcx
        mov eax, dword[r14 + 12]
        cmp eax, 1
        jne boxlib_LBB10_9
        mov r14, qword[rbp - 88]
        mov eax, dword[r14 + 28]
        push 1
        pop r8
        mov rdi, r14
        mov r13, qword[rbp - 56]
        mov rsi, r13
        mov r15d, dword[rbp - 48]
        mov edx, r15d
        mov ecx, r12d
        mov r9d, r8d
        push rax
        push rbx
        call scroll_fill
        pop rax
        pop rcx
        mov eax, dword[r14 + 28]
        mov r9d, dword[r14 + 68]
        add r9d, -2
        mov rdi, r14
        mov rsi, r13
        mov edx, r15d
        mov ecx, r12d
        push 1
        pop r8
        push rax
        push 1
        call scroll_fill
        pop rax
        pop rcx
        mov eax, dword[r14 + 12]
boxlib_LBB10_9:
        cmp eax, 2
        mov rax, qword[rbp - 88]
        je boxlib_LBB10_23
        cmp word[rbp - 72], 7
        jb boxlib_LBB10_23
        cmp dword[rax + 68], 10
        jb boxlib_LBB10_23
        mov rax, qword[rbp - 72]
        add eax, -4
        mov qword[rbp - 72], rax
        push -2
        pop rbx
        push 2
        pop r14
        push 1
        pop r12
boxlib_LBB10_13:
        cmp ebx, 2
        mov rdi, qword[rbp - 88]
        jg boxlib_LBB10_23
        mov eax, dword[rdi + 36]
        mov ecx, dword[rdi + 68]
        shr ecx, 1
        mov rdx, qword[rbp - 96]
        add edx, ebx
        add ecx, edx
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov r8d, r14d
        mov r9d, r12d
        push rax
        push qword[rbp - 72]
        call scroll_fill
        pop rax
        pop rcx
        add ebx, 2
        jmp boxlib_LBB10_13
boxlib_LBB10_23:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB10_2:
        sub r14d, r13d
        or byte[rbp - 41], al
        mov eax, r13d
        shr eax, 1
        mov dword[rbp - 100], eax
        mov rax, qword[rbp - 72]
        shr eax, 1
        mov dword[rbp - 108], r13d
        mov dword[rbp - 104], r14d
        mov qword[rbp - 128], rax
boxlib_LBB10_3:
        cmp dword[rbp - 60], 2
        je boxlib_LBB10_4
        mov eax, dword[r12 + 32]
        mov edx, dword[rbp - 60]
        test edx, edx
        mov ecx, r14d
        cmove ecx, edx
        cmove r14d, dword[rbp - 112]
        mov rdi, r12
        mov r15, qword[rbp - 56]
        mov rsi, r15
        mov ebx, dword[rbp - 48]
        mov edx, ebx
        mov dword[rbp - 76], ecx
        xor r8d, r8d
        mov r9d, r13d
        push rax
        mov r13, qword[rbp - 72]
        push r13
        call scroll_fill
        pop rax
        pop rcx
        mov eax, dword[r12 + 36]
        mov rdi, r12
        mov rsi, r15
        mov edx, ebx
        mov ecx, r14d
        xor r8d, r8d
        push 1
        pop r9
        push rax
        push r13
        call scroll_fill
        pop rax
        pop rcx
        cmp byte[rbp - 41], 0
        je boxlib_LBB10_16
boxlib_LBB10_22:
        inc dword[rbp - 60]
        mov r13d, dword[rbp - 108]
        mov r14d, dword[rbp - 104]
        jmp boxlib_LBB10_3
boxlib_LBB10_16:
        mov eax, dword[rbp - 76]
        add eax, dword[rbp - 100]
        mov dword[rbp - 76], eax
        xor r13d, r13d
        push 1
        pop rax
        mov r15d, eax
        xor ecx, ecx
boxlib_LBB10_17:
        cmp r13d, -4
        je boxlib_LBB10_22
        lea eax, [r13 + 2]
        lea r14d, [rcx - 2]
        cmp dword[rbp - 60], 0
        cmovne r14d, eax
        add r14d, dword[rbp - 76]
        mov qword[rbp - 120], rcx
        mov rbx, qword[rbp - 128]
        lea r8d, [rbx + r13]
        cmp dword[r12 + 12], 2
        jne boxlib_LBB10_20
        mov eax, dword[r12 + 36]
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov ecx, r14d
        push 1
        pop r9
        push rax
        push r9
        call scroll_fill
        pop rax
        pop rcx
        mov r12, qword[rbp - 120]
        lea r8d, [rbx + r12]
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 36]
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 56]
        mov rbx, qword[rbp - 88]
        mov edx, dword[rbp - 48]
        mov ecx, r14d
        push 1
        pop r9
        push rax
        push r9
        call scroll_fill
        pop rax
        pop rcx
        mov rcx, r12
        mov r12, rbx
        jmp boxlib_LBB10_21
boxlib_LBB10_20:
        mov eax, dword[r12 + 36]
        mov rdi, r12
        mov rsi, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov ecx, r14d
        push 1
        pop r9
        push rax
        push r15
        call scroll_fill
        pop rax
        pop rcx
        mov rcx, qword[rbp - 120]
boxlib_LBB10_21:
        inc ecx
        dec r13d
        add r15d, 2
        jmp boxlib_LBB10_17
scrollbar_h_draw:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        pop rbp
        jmp draw_scroll
scrollbar_v_mouse:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        mov r8d, ecx
        mov ecx, edx
        xor edx, edx
        pop rbp
        jmp mouse_scroll
mouse_scroll:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r9d
        mov r12d, r8d
        mov r13d, ecx
        mov r14d, edx
        mov qword[rbp - 48], rsi
        mov rbx, rdi
        mov esi, edx
        call layout_scroll
        mov edx, dword[rbx + 16]
        xor ecx, ecx
        sub edx, dword[rbx + 20]
        cmovb edx, ecx
        mov edi, dword[rbx + 84]
        cmp edi, 1
        adc edi, 0
        mov ecx, dword[rbx + 24]
        xor r8d, r8d
        test r14d, r14d
        sete r8b
        movzx r9d, word[rbx + 4*r8]
        mov esi, r13d
        cmove esi, r12d
        movzx r8d, word[rbx + 4*r8 + 2]
        mov r10d, dword[rbx + 56]
        mov dword[rbx + 60], r10d
        mov r10d, r13d
        shl r10d, 16
        movzx r11d, r12w
        or r11d, r10d
        mov dword[rbx + 56], r11d
        mov r10d, r15d
        and r10d, 7
        mov dword[rbx + 64], r10d
        test r15w, 257
        je boxlib_LBB13_1
        movsxd rsi, esi
        sub rsi, r8
        bt r15d, 8
        mov r8d, eax
        jb boxlib_LBB13_3
        cmp word[rbx + 46], 0
        je boxlib_LBB13_18
boxlib_LBB13_14:
        mov r9d, dword[rbx + 68]
        mov r10d, dword[rbx + 76]
        mov edi, r10d
        sub edi, r9d
        movzx eax, word[rbx + 44]
        add rax, r8
        sub rsi, rax
        cmp rsi, rdi
        mov r8, rdi
        cmovl r8, rsi
        xor eax, eax
        test rsi, rsi
        cmovle r8d, eax
        cmp r8d, dword[rbx + 72]
        je boxlib_LBB13_18
        cmp r10d, r9d
        je boxlib_LBB13_17
        mov eax, r8d
        mov edx, edx
        imul rdx, rax
        mov eax, edi
        shr eax, 1
        add rax, rdx
        xor edx, edx
        div rdi
        jmp boxlib_LBB13_17
boxlib_LBB13_1:
        and word[rbx + 46], 0
        jmp boxlib_LBB13_18
boxlib_LBB13_3:
        and word[rbx + 46], 0
        movzx r10d, word[rbx + 2]
        sub r13d, r10d
        movzx r10d, word[rbx]
        cmp r13d, r10d
        jae boxlib_LBB13_18
        movzx r10d, word[rbx + 6]
        sub r12d, r10d
        movzx r10d, word[rbx + 4]
        cmp r12d, r10d
        jae boxlib_LBB13_18
        cmp rsi, r8
        jge boxlib_LBB13_7
        xor edx, edx
        mov eax, ecx
        sub eax, edi
        cmovb eax, edx
        jmp boxlib_LBB13_17
boxlib_LBB13_7:
        sub r9d, eax
        cmp rsi, r9
        jae boxlib_LBB13_8
        mov eax, dword[rbx + 68]
        cmp dword[rbx + 76], eax
        jbe boxlib_LBB13_18
        mov r9d, dword[rbx + 72]
        add r9, r8
        mov rdi, rsi
        sub rdi, r9
        mov word[rbx + 46], 1
        setns r9b
        cmp rdi, rax
        setb r10b
        and r10b, r9b
        cmp r10b, 1
        jne boxlib_LBB13_12
        mov word[rbx + 44], di
        jmp boxlib_LBB13_18
boxlib_LBB13_8:
        sub edx, ecx
        cmp edi, edx
        cmovb edx, edi
        add edx, ecx
        mov eax, edx
boxlib_LBB13_17:
        mov dword[rbx + 24], eax
        cmp ecx, eax
        jne boxlib_LBB13_19
boxlib_LBB13_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB13_19:
        mov dword[rbx + 40], 1
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_scroll
boxlib_LBB13_12:
        shr eax, 1
        mov word[rbx + 44], ax
        jmp boxlib_LBB13_14
scrollbar_h_mouse:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        mov r8d, ecx
        mov ecx, edx
        push 1
        pop rdx
        pop rbp
        jmp mouse_scroll
PathShow_prepare:
        mov rcx, qword[rdi + 40]
        and dword[rdi + 48], 0
        test rcx, rcx
        je boxlib_LBB15_30
        mov r9d, dword[rdi + 52]
        test r9d, r9d
        je boxlib_LBB15_30
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rsi, qword[rdi + 32]
        test rsi, rsi
        je boxlib_LBB15_4
        movzx ebx, word[rdi + 8]
        test bx, bx
        je boxlib_LBB15_4
        movzx eax, word[rdi + 10]
        xor edx, edx
        push 1
        pop r10
        push -1
        pop r11
boxlib_LBB15_6:
        mov r8d, edx
        inc edx
        dec r10d
        inc r11d
        cmp byte[rsi + r8], 0
        jne boxlib_LBB15_6
        xor edx, edx
        div bx
        xor ebx, ebx
        movzx eax, ax
        lea r14d, [r9 - 1]
        cmp eax, r14d
        cmovb r14d, eax
        mov eax, r10d
        neg eax
        cmp eax, r14d
        ja boxlib_LBB15_12
        cmp r14d, 10
        jb boxlib_LBB15_9
        test dx, dx
        jne boxlib_LBB15_9
        mov edx, eax
        mov r15d, eax
        cmp eax, r14d
        jne boxlib_LBB15_18
boxlib_LBB15_12:
        xor ebx, ebx
        xor edx, edx
boxlib_LBB15_13:
        cmp edx, eax
        jae boxlib_LBB15_17
        cmp r14d, 10
        jb boxlib_LBB15_17
        cmp edx, 5
        ja boxlib_LBB15_17
        inc edx
        dec ebx
        jmp boxlib_LBB15_13
boxlib_LBB15_4:
        mov byte[rcx], 0
        jmp boxlib_LBB15_29
boxlib_LBB15_17:
        xor r15d, r15d
        xor r12d, r12d
        cmp r14d, 4
        setae r15b
        setb r12b
        lea r12d, [r12 + 2*r12]
        add r12d, ebx
        lea ebx, [r15 + 2*r15]
        lea r15d, [rdx + rbx]
        cmp r14d, r15d
        cmova r15d, r14d
        xor r14d, r14d
        sub r11d, edx
        cmovb r11d, r14d
        lea r14d, [r15 + r12]
        add r14d, -3
        cmp r14d, r11d
        cmovb r11d, r14d
        add r11d, r10d
        neg r11d
        mov r15d, r11d
boxlib_LBB15_18:
        lea r14d, [rbx + rdx]
        mov r11d, r14d
        sub r11d, r15d
        sub r11d, r10d
        cmp r11d, r9d
        jae boxlib_LBB15_27
        mov r9d, edx
        xor r10d, r10d
boxlib_LBB15_20:
        cmp r9, r10
        je boxlib_LBB15_21
        mov r12b, byte[rsi + r10]
        mov byte[rcx + r10], r12b
        inc r10
        jmp boxlib_LBB15_20
boxlib_LBB15_27:
        mov byte[rcx], 0
        jmp boxlib_LBB15_28
boxlib_LBB15_21:
        mov r9d, ebx
boxlib_LBB15_22:
        sub r9, 1
        jb boxlib_LBB15_23
        mov r10d, edx
        mov byte[rcx + r10], 46
        inc edx
        jmp boxlib_LBB15_22
boxlib_LBB15_23:
        mov edx, r15d
boxlib_LBB15_24:
        cmp rdx, r8
        jae boxlib_LBB15_25
        mov r9b, byte[rsi + rdx]
        mov r10d, r14d
        mov byte[rcx + r10], r9b
        inc rdx
        inc r14d
        jmp boxlib_LBB15_24
boxlib_LBB15_25:
        mov edx, r11d
        mov byte[rcx + rdx], 0
boxlib_LBB15_28:
        mov dword[rdi + 48], eax
boxlib_LBB15_29:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
boxlib_LBB15_30:
        ret
boxlib_LBB15_9:
        mov edx, eax
        mov r15d, eax
        jmp boxlib_LBB15_18
PathShow_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 64], rsi
        mov rax, qword[rdi + 40]
        mov qword[rbp - 72], rax
        test rax, rax
        je boxlib_LBB16_13
        mov r14, rdi
        mov ecx, dword[rdi + 52]
        test ecx, ecx
        je boxlib_LBB16_13
        cmp word[r14 + 8], 0
        je boxlib_LBB16_13
        mov eax, dword[r14 + 12]
        and eax, 1
        mov qword[rbp - 56], rax
        lea esi, [2*rax + 6]
        movzx eax, word[r14 + 10]
        xor r9d, r9d
        xor edx, edx
        mov r13d, esi
        div si
        movzx eax, ax
        dec ecx
        cmp eax, ecx
        cmovb ecx, eax
        xor r12d, r12d
        mov rax, qword[rbp - 72]
boxlib_LBB16_4:
        cmp r12, rcx
        jae boxlib_LBB16_7
        cmp byte[rax + r12], 0
        je boxlib_LBB16_7
        inc r12
        add r9d, r13d
        jmp boxlib_LBB16_4
boxlib_LBB16_7:
        test r12, r12
        je boxlib_LBB16_10
        test byte[r14 + 16], 1
        je boxlib_LBB16_10
        cmp dword[rbp - 56], 0
        movzx edi, word[r14 + 6]
        push 9
        pop rax
        push 16
        pop rcx
        cmove ecx, eax
        movzx esi, word[r14 + 4]
        mov r8d, 16777215
        and r8d, dword[r14 + 24]
        mov edx, r9d
        mov rax, qword[rbp - 64]
        call qword[rax]
boxlib_LBB16_10:
        mov rax, qword[rbp - 56]
        shl eax, 4
        mov qword[rbp - 56], rax
        xor r15d, r15d
        xor ebx, ebx
boxlib_LBB16_11:
        cmp r12, rbx
        je boxlib_LBB16_13
        mov rax, qword[rbp - 72]
        mov al, byte[rax + rbx]
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        movzx edi, word[r14 + 6]
        add edi, r15d
        movzx esi, word[r14 + 4]
        mov ecx, dword[r14 + 20]
        mov eax, 16777215
        and ecx, eax
        mov rdx, qword[rbp - 56]
        lea r8, [rbp - 42]
        mov rax, qword[rbp - 64]
        call qword[rax + 8]
        inc rbx
        add r15d, r13d
        jmp boxlib_LBB16_11
boxlib_LBB16_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
layout_scroll:
        push rbp
        mov rbp, rsp
        push rbx
        xor eax, eax
        test esi, esi
        sete al
        movzx r9d, word[rdi + 4*rax]
        mov ecx, r9d
        shr ecx, 1
        mov eax, dword[rdi + 8]
        cmp eax, ecx
        cmovb ecx, eax
        mov r10d, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        xor eax, eax
        mov r8d, r10d
        sub r8d, edx
        cmovb r8d, eax
        mov r11d, dword[rdi + 24]
        cmp r11d, r8d
        cmovae r11d, r8d
        sub r9d, ecx
        sub r9d, ecx
        mov dword[rdi + 24], r11d
        mov dword[rdi + 76], r9d
        cmp r10d, edx
        jbe boxlib_LBB17_1
        mov ebx, r9d
        imul rbx, rdx
        mov eax, r10d
        shr eax, 1
        add rax, rbx
        xor edx, edx
        div r10
        cmp eax, 11
        push 10
        pop rbx
        cmovae ebx, eax
        cmp r9d, ebx
        mov r10d, ebx
        cmovb r10d, r9d
        mov eax, r9d
        sub eax, r10d
        mov edx, r11d
        imul rax, rdx
        mov r11d, r8d
        shr r8d, 1
        add r8, rax
        mov rax, r8
        xor edx, edx
        div r11
        mov dword[rdi + 68], r10d
        mov dword[rdi + 72], eax
        cmp r9d, ebx
        jbe boxlib_LBB17_3
        jmp boxlib_LBB17_4
boxlib_LBB17_1:
        mov dword[rdi + 68], r9d
        and dword[rdi + 72], 0
        mov r10d, r9d
boxlib_LBB17_3:
        and word[rdi + 46], 0
boxlib_LBB17_4:
        movzx edx, word[rdi + 2]
        add eax, ecx
        test esi, esi
        je boxlib_LBB17_6
        add edx, eax
        movzx esi, word[rdi + 4]
        movzx eax, word[rdi + 6]
        jmp boxlib_LBB17_7
boxlib_LBB17_6:
        add ax, word[rdi + 6]
        mov esi, r10d
        movzx r8d, word[rdi]
        mov r10d, r8d
boxlib_LBB17_7:
        mov word[rdi + 50], dx
        mov word[rdi + 54], ax
        mov word[rdi + 48], r10w
        mov word[rdi + 52], si
        mov eax, ecx
        pop rbx
        pop rbp
        ret
scroll_fill:
        push rbp
        mov rbp, rsp
        push rbx
        test r9d, r9d
        je boxlib_LBB18_5
        mov eax, dword[rbp + 24]
        mov r10d, dword[rbp + 16]
        mov r11, qword[rsi]
        movzx ebx, word[rdi + 2]
        movzx esi, word[rdi + 6]
        test edx, edx
        je boxlib_LBB18_4
        add ecx, ebx
        add r8d, esi
        mov edi, ecx
        mov esi, r8d
        mov edx, r9d
        mov ecx, r10d
        jmp boxlib_LBB18_3
boxlib_LBB18_5:
        pop rbx
        pop rbp
        ret
boxlib_LBB18_4:
        add r8d, ebx
        add ecx, esi
        mov edi, r8d
        mov esi, ecx
        mov edx, r10d
        mov ecx, r9d
boxlib_LBB18_3:
        mov r8d, eax
        pop rbx
        pop rbp
        jmp r11
