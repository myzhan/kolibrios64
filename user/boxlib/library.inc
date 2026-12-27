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
        mov qword[rbp - 80], rsi
        cmp qword[rdi + 40], 0
        je boxlib_LBB0_19
        mov eax, -65536
        add eax, dword[rdi]
        cmp eax, -65532
        jb boxlib_LBB0_19
        mov qword[rbp - 48], rdi
        mov rdi, qword[rbp - 48]
        call geometry
        mov rax, qword[rbp - 48]
        mov r12, qword[rax + 40]
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 60]
        mov byte[r12 + rax], 0
        mov rax, qword[rbp - 48]
        mov esi, dword[rax + 56]
        mov ecx, 16777215
        mov rax, qword[rbp - 48]
        and ecx, dword[rax + 28]
        mov dword[rbp - 60], ecx
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax]
        mov rax, qword[rbp - 48]
        mov r13d, dword[rax + 4]
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + 8]
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 80]
        mov qword[rbp - 72], rax
        lea edx, [r14 + 1]
        lea ecx, [rax + 1]
        xor eax, eax
        mov dword[rbp - 64], esi
        test sil, 2
        sete al
        mov rsi, qword[rbp - 48]
        mov r8d, dword[rsi + 4*rax + 20]
        mov edi, r13d
        mov esi, ebx
        mov r15, qword[rbp - 80]
        call qword[r15]
        mov r9, r15
        lea edi, [r13 + 1]
        lea esi, [rbx + 1]
        dec r14d
        mov r15, qword[rbp - 72]
        lea ecx, [r15 - 1]
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 12]
        mov edx, r14d
        call qword[r9]
        mov rdi, qword[rbp - 48]
        movzx eax, word[rdi + 76]
        mov ecx, dword[rdi + 64]
        mov r14d, dword[rdi + 68]
        cmp eax, ecx
        mov edx, ecx
        cmova ecx, eax
        mov dword[rbp - 84], ecx
        cmovb edx, eax
        mov dword[rbp - 88], edx
        add r13d, 2
        mov qword[rbp - 112], r13
        add ebx, 2
        mov qword[rbp - 104], rbx
        add r15d, -3
        mov qword[rbp - 72], r15
        xor r15d, r15d
boxlib_LBB0_3:
        cmp r14d, dword[rdi + 60]
        jae boxlib_LBB0_16
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        lea rdx, [rbp - 92]
        call advance
        mov rdi, qword[rbp - 48]
        mov r13d, eax
        mov eax, dword[rbp - 92]
        lea ebx, [rax + r15]
        movzx ecx, word[rdi + 78]
        cmp ebx, ecx
        ja boxlib_LBB0_16
        mov edx, dword[rdi + 84]
        imul r15d, edx
        add r15d, dword[rbp - 112]
        test byte[rbp - 64], 2
        je boxlib_LBB0_9
        cmp dword[rbp - 88], r14d
        ja boxlib_LBB0_9
        cmp r14d, dword[rbp - 84]
        jae boxlib_LBB0_9
        imul edx, eax
        mov r8d, dword[rdi + 16]
        mov edi, r15d
        mov rsi, qword[rbp - 104]
        mov rcx, qword[rbp - 72]
        mov rax, qword[rbp - 80]
        call qword[rax]
        mov rdi, qword[rbp - 48]
boxlib_LBB0_9:
        test byte[rdi + 56], 1
        jne boxlib_LBB0_14
        mov eax, r14d
        mov ecx, r13d
        lea rdx, [rbp - 53]
boxlib_LBB0_11:
        cmp rax, rcx
        jae boxlib_LBB0_12
        mov sil, byte[r12 + rax]
        mov byte[rdx], sil
        inc rax
        inc rdx
        jmp boxlib_LBB0_11
boxlib_LBB0_12:
        mov eax, r13d
        sub eax, r14d
        mov byte[rbp + rax - 53], 0
        jmp boxlib_LBB0_15
boxlib_LBB0_14:
        mov word[rbp - 53], 42
boxlib_LBB0_15:
        movzx edx, byte[rdi + 31]
        and edx, 23
        mov edi, r15d
        mov rsi, qword[rbp - 104]
        mov ecx, dword[rbp - 60]
        lea r8, [rbp - 53]
        mov rax, qword[rbp - 80]
        call qword[rax + 8]
        mov rdi, qword[rbp - 48]
        mov r15d, ebx
        mov r14d, r13d
        jmp boxlib_LBB0_3
boxlib_LBB0_16:
        mov edx, dword[rbp - 64]
        shr dl, 1
        mov eax, dword[rdi + 56]
        bt eax, 11
        setae cl
        and cl, dl
        cmp cl, 1
        jne boxlib_LBB0_18
        mov rax, qword[rbp - 48]
        movzx edi, word[rax + 72]
        mov rax, qword[rbp - 48]
        movzx esi, word[rax + 74]
        push 1
        pop rdx
        mov rcx, qword[rbp - 72]
        mov r8d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        call qword[rax]
        mov rdi, qword[rbp - 48]
        mov eax, dword[rdi + 56]
boxlib_LBB0_18:
        or eax, 16
        mov dword[rdi + 56], eax
boxlib_LBB0_19:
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
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 28]
        mov edx, ecx
        shr edx, 24
        and edx, 7
        inc edx
        and ecx, 268435456
        push 9
        pop rsi
        push 16
        pop rdi
        cmove edi, esi
        imul edi, edx
        add edi, 4
        mov dword[rbx + 80], edi
        shr ecx, 27
        add ecx, 6
        imul ecx, edx
        mov dword[rbx + 84], ecx
        xor r14d, r14d
        cmp eax, 5
        jb boxlib_LBB1_2
        add eax, -4
        xor edx, edx
        div ecx
        mov r14d, eax
boxlib_LBB1_2:
        mov eax, 65535
        cmp r14d, eax
        mov ecx, 65535
        cmovb ecx, r14d
        mov word[rbx + 78], cx
        mov ecx, dword[rbx + 32]
        mov r12d, dword[rbx + 60]
        cmp ecx, r12d
        cmovb r12d, ecx
        cmp r12d, eax
        cmovae r12d, eax
        mov dword[rbx + 60], r12d
        mov esi, dword[rbx + 64]
        cmp esi, r12d
        cmovae esi, r12d
        mov rdi, rbx
        call boundary
        mov r15d, eax
        mov dword[rbx + 64], eax
        movzx eax, word[rbx + 76]
        cmp eax, r12d
        cmovb r12d, eax
        mov rdi, rbx
        mov esi, r12d
        call boundary
        mov word[rbx + 76], ax
        mov ecx, dword[rbx + 56]
        test cl, 4
        jne boxlib_LBB1_4
        mov word[rbx + 76], r15w
        mov eax, r15d
boxlib_LBB1_4:
        movzx eax, ax
        cmp r15d, eax
        jne boxlib_LBB1_6
        and ecx, -5
        mov dword[rbx + 56], ecx
boxlib_LBB1_6:
        mov eax, dword[rbx + 68]
        cmp eax, r15d
        mov esi, r15d
        cmovb esi, eax
        mov rdi, rbx
        call boundary
        mov dword[rbx + 68], eax
        xor r13d, r13d
        lea r12, [rbp - 44]
boxlib_LBB1_7:
        cmp eax, r15d
        jae boxlib_LBB1_8
        mov rdi, rbx
        mov esi, eax
        mov rdx, r12
        call advance
        add r13d, dword[rbp - 44]
        mov r15d, dword[rbx + 64]
        jmp boxlib_LBB1_7
boxlib_LBB1_8:
        lea r15, [rbp - 44]
boxlib_LBB1_9:
        cmp r13d, r14d
        jbe boxlib_LBB1_11
        mov esi, dword[rbx + 68]
        mov rdi, rbx
        mov rdx, r15
        call advance
        mov dword[rbx + 68], eax
        sub r13d, dword[rbp - 44]
        jmp boxlib_LBB1_9
boxlib_LBB1_11:
        mov eax, dword[rbx + 64]
        lea r12, [rbp - 44]
        mov r15d, r13d
boxlib_LBB1_12:
        cmp eax, dword[rbx + 60]
        jae boxlib_LBB1_14
        cmp r15d, r14d
        jae boxlib_LBB1_14
        mov rdi, rbx
        mov esi, eax
        mov rdx, r12
        call advance
        add r15d, dword[rbp - 44]
        jmp boxlib_LBB1_12
boxlib_LBB1_14:
        mov r12d, dword[rbx + 68]
boxlib_LBB1_15:
        test r12d, r12d
        je boxlib_LBB1_19
        cmp r15d, r14d
        jae boxlib_LBB1_19
        mov rdi, rbx
        mov esi, r12d
        call previous
        mov r12d, eax
        mov rdi, rbx
        mov esi, eax
        lea rdx, [rbp - 44]
        call advance
        mov eax, dword[rbp - 44]
        add r15d, eax
        cmp r15d, r14d
        ja boxlib_LBB1_19
        mov dword[rbx + 68], r12d
        add r13d, eax
        jmp boxlib_LBB1_15
boxlib_LBB1_19:
        imul r13d, dword[rbx + 84]
        mov eax, dword[rbx + 4]
        mov ecx, dword[rbx + 8]
        add eax, r13d
        inc eax
        mov word[rbx + 72], ax
        add ecx, 2
        mov word[rbx + 74], cx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
advance:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov dword[rdx], 1
        mov eax, dword[rdi + 60]
        mov esi, eax
        sub esi, ebx
        jbe boxlib_LBB2_7
        mov r15d, dword[rdi + 56]
        bt r15d, 16
        jb boxlib_LBB2_3
        inc ebx
        jmp boxlib_LBB2_6
boxlib_LBB2_3:
        mov r14, rdx
        mov eax, ebx
        add rax, qword[rdi + 40]
        lea rdx, [rbp - 28]
        mov rdi, rax
        call utf8_cell
        test r15b, 1
        jne boxlib_LBB2_5
        mov ecx, -12288
        add ecx, dword[rbp - 28]
        xor edx, edx
        cmp ecx, 28672
        adc edx, 1
        mov dword[r14], edx
boxlib_LBB2_5:
        cmp eax, 1
        adc ebx, eax
boxlib_LBB2_6:
        mov eax, ebx
boxlib_LBB2_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
edit_box_set_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdx, rdx
        je boxlib_LBB3_13
        mov r14, qword[rdi + 40]
        test r14, r14
        je boxlib_LBB3_13
        mov r8, rdx
        mov qword[rbp - 48], rsi
        xor r12d, r12d
        mov r10d, 65535
        push 1
        pop r11
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], rdx
boxlib_LBB3_3:
        mov esi, dword[rdi + 32]
        cmp esi, r10d
        cmovae esi, r10d
        mov ebx, r12d
        sub esi, r12d
        jbe boxlib_LBB3_12
        mov r15b, byte[r8 + rbx]
        test r15b, r15b
        je boxlib_LBB3_12
        lea r13, [r8 + rbx]
        test byte[rdi + 58], 1
        mov eax, r11d
        je boxlib_LBB3_8
        mov rdi, r13
        lea rdx, [rbp - 68]
        call utf8_cell
        push 1
        pop r11
        mov r10d, 65535
        mov rdi, qword[rbp - 64]
        mov r8, qword[rbp - 56]
        cmp eax, 1
        jne boxlib_LBB3_8
        mov eax, r11d
        test r15b, r15b
        js boxlib_LBB3_12
boxlib_LBB3_8:
        mov eax, eax
        add rbx, r14
        xor ecx, ecx
boxlib_LBB3_9:
        cmp rax, rcx
        je boxlib_LBB3_11
        mov dl, byte[r13 + rcx]
        mov byte[rbx + rcx], dl
        inc rcx
        jmp boxlib_LBB3_9
boxlib_LBB3_11:
        add eax, r12d
        mov r12d, eax
        jmp boxlib_LBB3_3
boxlib_LBB3_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB3_12:
        mov byte[r14 + rbx], 0
        mov dword[rdi + 60], r12d
        mov dword[rdi + 64], r12d
        and dword[rdi + 56], -261
        mov rsi, qword[rbp - 48]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_box_draw
utf8_cell:
        push rbp
        mov rbp, rsp
        push rbx
        mov dword[rdx], 63
        xor eax, eax
        test esi, esi
        je boxlib_LBB4_16
        movzx r8d, byte[rdi]
        test r8d, r8d
        je boxlib_LBB4_16
        test r8b, r8b
        js boxlib_LBB4_4
        push 1
        pop rcx
        mov esi, r8d
boxlib_LBB4_15:
        mov dword[rdx], esi
        mov eax, ecx
        jmp boxlib_LBB4_16
boxlib_LBB4_4:
        lea ecx, [r8 + 11]
        push 1
        pop rax
        cmp cl, -51
        jb boxlib_LBB4_16
        cmp r8b, -16
        push 4
        pop r9
        sbb r9d, 0
        cmp r8b, -32
        push 2
        pop rcx
        cmovae ecx, r9d
        cmp ecx, esi
        ja boxlib_LBB4_16
        push 127
        pop rsi
        shr esi, cl
        and esi, r8d
        mov r9d, ecx
        push 1
        pop r10
boxlib_LBB4_7:
        cmp r10, r9
        jae boxlib_LBB4_10
        movzx r11d, byte[rdi + r10]
        mov ebx, r11d
        and ebx, -64
        cmp ebx, 128
        jne boxlib_LBB4_16
        shl esi, 6
        and r11d, 63
        or esi, r11d
        inc r10
        jmp boxlib_LBB4_7
boxlib_LBB4_10:
        and r8b, -16
        cmp r8b, -32
        jne boxlib_LBB4_12
        cmp esi, 2048
        jb boxlib_LBB4_16
boxlib_LBB4_12:
        cmp ecx, 4
        jne boxlib_LBB4_14
        cmp esi, 65536
        jb boxlib_LBB4_16
boxlib_LBB4_14:
        mov edi, esi
        and edi, -2048
        cmp edi, 55296
        sete dil
        cmp esi, 1114112
        setae r8b
        or r8b, dil
        je boxlib_LBB4_15
boxlib_LBB4_16:
        pop rbx
        pop rbp
        ret
edit_box_mouse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp qword[rdi + 40], 0
        je boxlib_LBB5_25
        mov r14, rdi
        test byte[rdi + 57], 8
        jne boxlib_LBB5_25
        mov r12d, r8d
        mov ebx, ecx
        mov r13d, edx
        mov r15, rsi
        mov rdi, r14
        call geometry
        sub r13d, dword[r14 + 4]
        mov dword[rbp - 44], r12d
        and r12d, 256
        jne boxlib_LBB5_4
        mov eax, dword[r14 + 56]
        jmp boxlib_LBB5_10
boxlib_LBB5_25:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB5_4:
        cmp r13d, dword[r14]
        ja boxlib_LBB5_6
        sub ebx, dword[r14 + 8]
        cmp ebx, dword[r14 + 80]
        jbe boxlib_LBB5_8
boxlib_LBB5_6:
        mov eax, dword[r14 + 56]
        bt eax, 14
        jb boxlib_LBB5_10
        and eax, -16647
        jmp boxlib_LBB5_9
boxlib_LBB5_8:
        mov eax, -263
        and eax, dword[r14 + 56]
        or eax, 258
boxlib_LBB5_9:
        mov dword[r14 + 56], eax
boxlib_LBB5_10:
        test word[rbp - 44], 257
        je boxlib_LBB5_22
        and eax, 256
        je boxlib_LBB5_22
        mov ebx, dword[r14 + 68]
        test r13d, r13d
        js boxlib_LBB5_20
        mov qword[rbp - 56], r15
        push 2
        pop r15
boxlib_LBB5_14:
        cmp ebx, dword[r14 + 60]
        jae boxlib_LBB5_18
        mov rdi, r14
        mov esi, ebx
        lea rdx, [rbp - 48]
        call advance
        mov ecx, dword[rbp - 48]
        imul ecx, dword[r14 + 84]
        mov edx, ecx
        shr edx, 1
        add edx, r15d
        cmp r13d, edx
        jb boxlib_LBB5_18
        add r15d, ecx
        cmp r15d, dword[r14]
        ja boxlib_LBB5_17
        mov ebx, eax
        jmp boxlib_LBB5_14
boxlib_LBB5_20:
        mov rdi, r14
        mov esi, ebx
        call previous
        mov ebx, eax
        jmp boxlib_LBB5_21
boxlib_LBB5_17:
        mov ebx, eax
boxlib_LBB5_18:
        mov r15, qword[rbp - 56]
boxlib_LBB5_21:
        mov esi, dword[r14 + 60]
        cmp ebx, esi
        cmovb esi, ebx
        shr r12d, 8
        xor r12d, 1
        mov rdi, r14
        mov edx, r12d
        call select_to
boxlib_LBB5_22:
        test byte[rbp - 44], 1
        jne boxlib_LBB5_24
        and byte[r14 + 57], -2
boxlib_LBB5_24:
        mov rdi, r14
        mov rsi, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_box_draw
previous:
        push rbp
        mov rbp, rsp
        test esi, esi
        je boxlib_LBB6_1
        dec esi
        pop rbp
        jmp boundary
boxlib_LBB6_1:
        xor eax, eax
        pop rbp
        ret
select_to:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 56]
        test al, 4
        jne boxlib_LBB7_2
        movzx ecx, word[rdi + 64]
        mov word[rdi + 76], cx
boxlib_LBB7_2:
        mov dword[rdi + 64], esi
        test edx, edx
        je boxlib_LBB7_5
        movzx ecx, word[rdi + 76]
        cmp esi, ecx
        jne boxlib_LBB7_4
boxlib_LBB7_5:
        and eax, -5
        jmp boxlib_LBB7_6
boxlib_LBB7_4:
        or eax, 4
boxlib_LBB7_6:
        mov dword[rdi + 56], eax
        pop rbp
        ret
edit_box_replace:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp qword[rdi + 40], 0
        je boxlib_LBB8_2
        mov r12, rdi
        mov eax, 2050
        and eax, dword[rdi + 56]
        cmp eax, 2
        jne boxlib_LBB8_2
        mov ebx, ecx
        mov r14, rdx
        mov r15, rsi
        mov rdi, r12
        call geometry
        movzx eax, word[r12 + 76]
        mov ecx, dword[r12 + 64]
        cmp eax, ecx
        mov edx, ecx
        cmova ecx, eax
        cmovb edx, eax
        mov rdi, r12
        mov rsi, r15
        mov r8, r14
        mov r9d, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp replace_span
boxlib_LBB8_2:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
replace_span:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12, rdi
        mov eax, dword[rdi + 32]
        mov r11d, dword[rdi + 60]
        mov edi, edx
        sub edi, ecx
        add edi, r11d
        mov ebx, 65535
        cmp eax, ebx
        cmovb ebx, eax
        sub ebx, edi
        xor eax, eax
        cmp r9d, ebx
        ja boxlib_LBB9_23
        mov qword[rbp - 88], rdi
        test r9d, r9d
        setne bl
        test r8, r8
        sete dil
        test dil, bl
        jne boxlib_LBB9_23
        mov qword[rbp - 72], rdx
        mov qword[rbp - 80], rsi
        xor ebx, ebx
        mov qword[rbp - 64], r9
        mov qword[rbp - 56], r11
        mov dword[rbp - 44], ecx
boxlib_LBB9_3:
        mov esi, r9d
        sub esi, ebx
        jbe boxlib_LBB9_12
        mov edi, ebx
        movzx r15d, byte[r8 + rdi]
        mov dword[rbp - 48], r15d
        mov r13d, dword[r12 + 56]
        bt r13d, 16
        push 1
        pop rax
        jae boxlib_LBB9_8
        mov r14, r8
        add rdi, r8
        lea rdx, [rbp - 48]
        call utf8_cell
        cmp eax, 1
        je boxlib_LBB9_7
        test eax, eax
        mov r9, qword[rbp - 64]
        mov r8, r14
        mov r11, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        je boxlib_LBB9_10
        jmp boxlib_LBB9_8
boxlib_LBB9_7:
        push 1
        pop rax
        test r15b, r15b
        mov r9, qword[rbp - 64]
        mov r8, r14
        mov r11, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        js boxlib_LBB9_10
boxlib_LBB9_8:
        mov edx, dword[rbp - 48]
        cmp edx, 32
        jb boxlib_LBB9_10
        cmp edx, 127
        je boxlib_LBB9_10
        add ebx, eax
        test r13w, r13w
        setns al
        add edx, -48
        cmp edx, 10
        setb dl
        or dl, al
        jne boxlib_LBB9_3
boxlib_LBB9_10:
        xor eax, eax
        jmp boxlib_LBB9_23
boxlib_LBB9_12:
        mov rax, qword[r12 + 40]
        mov rbx, qword[rbp - 72]
        lea r14d, [r9 + rbx]
        cmp r14d, ecx
        jbe boxlib_LBB9_16
        mov edx, ecx
        mov esi, r11d
        add esi, r9d
        add esi, ebx
        not ecx
        add ecx, esi
boxlib_LBB9_14:
        cmp r11, rdx
        jbe boxlib_LBB9_20
        dec r11
        mov esi, r11d
        mov sil, byte[rax + rsi]
        mov edi, ecx
        mov byte[rax + rdi], sil
        dec ecx
        jmp boxlib_LBB9_14
boxlib_LBB9_16:
        jae boxlib_LBB9_20
        mov edx, ecx
        mov esi, r14d
boxlib_LBB9_18:
        mov edi, r11d
        cmp rdx, rdi
        jae boxlib_LBB9_20
        mov dil, byte[rax + rdx]
        mov r11d, esi
        mov byte[rax + r11], dil
        inc rdx
        mov r11d, dword[r12 + 60]
        inc esi
        jmp boxlib_LBB9_18
boxlib_LBB9_20:
        mov edx, r9d
        mov esi, ebx
        xor edi, edi
boxlib_LBB9_21:
        cmp rdx, rdi
        je boxlib_LBB9_22
        mov bl, byte[r8 + rdi]
        lea r11d, [rsi + rdi]
        mov byte[rax + r11], bl
        inc rdi
        jmp boxlib_LBB9_21
boxlib_LBB9_22:
        mov rdx, qword[rbp - 88]
        add edx, r9d
        mov dword[r12 + 60], edx
        mov byte[rax + rdx], 0
        mov dword[r12 + 64], r14d
        and byte[r12 + 56], -5
        mov rdi, r12
        mov rsi, qword[rbp - 80]
        call edit_box_draw
        push 1
        pop rax
boxlib_LBB9_23:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
edit_box_key:
        cmp qword[rdi + 40], 0
        je boxlib_LBB10_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, ecx
        test r13b, r13b
        js boxlib_LBB10_8
        mov r14, rdi
        mov eax, 2050
        and eax, dword[rdi + 56]
        cmp eax, 2
        jne boxlib_LBB10_8
        mov r15d, r8d
        mov ebx, edx
        mov qword[rbp - 56], rsi
        mov rdi, r14
        call geometry
        mov eax, dword[r14 + 60]
        mov esi, dword[r14 + 64]
        movzx ecx, word[r14 + 76]
        cmp ecx, esi
        mov r9d, esi
        cmovb r9d, ecx
        mov r12d, esi
        cmova r12d, ecx
        test r15b, 4
        sete dl
        cmp r13d, 30
        setne dil
        or dil, dl
        jne boxlib_LBB10_7
        and byte[r14 + 56], -5
        and dword[r14 + 64], 0
        push 1
        pop rdx
        mov rdi, r14
        mov esi, eax
boxlib_LBB10_5:
        call select_to
boxlib_LBB10_6:
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call edit_box_draw
        jmp boxlib_LBB10_8
boxlib_LBB10_7:
        test r15b, 12
        je boxlib_LBB10_10
boxlib_LBB10_8:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
boxlib_LBB10_9:
        ret
boxlib_LBB10_10:
        and r15d, 3
        cmp r13d, 71
        je boxlib_LBB10_28
        cmp r13d, 75
        je boxlib_LBB10_16
        cmp r13d, 77
        je boxlib_LBB10_20
        cmp r13d, 79
        je boxlib_LBB10_19
        cmp r13d, 82
        jne boxlib_LBB10_23
        xor byte[r14 + 56], -128
        jmp boxlib_LBB10_6
boxlib_LBB10_16:
        test r15d, r15d
        setne al
        cmp esi, ecx
        sete cl
        or cl, al
        cmp cl, 1
        jne boxlib_LBB10_18
        mov rdi, r14
        call previous
        mov r9d, eax
boxlib_LBB10_18:
        mov rdi, r14
        mov esi, r9d
        jmp boxlib_LBB10_29
boxlib_LBB10_19:
        mov rdi, r14
        mov esi, eax
        jmp boxlib_LBB10_29
boxlib_LBB10_20:
        test r15d, r15d
        setne al
        cmp esi, ecx
        sete cl
        or cl, al
        cmp cl, 1
        jne boxlib_LBB10_22
        lea rdx, [rbp - 48]
        mov rdi, r14
        call advance
        mov r12d, eax
boxlib_LBB10_22:
        mov rdi, r14
        mov esi, r12d
        jmp boxlib_LBB10_29
boxlib_LBB10_23:
        xor r15d, r15d
        cmp r13d, 14
        je boxlib_LBB10_33
        cmp r13d, 83
        je boxlib_LBB10_33
        test ebx, ebx
        je boxlib_LBB10_8
        test byte[r14 + 58], 1
        jne boxlib_LBB10_30
        cmp ebx, 255
        ja boxlib_LBB10_8
        jmp boxlib_LBB10_31
boxlib_LBB10_28:
        mov rdi, r14
        xor esi, esi
boxlib_LBB10_29:
        mov edx, r15d
        jmp boxlib_LBB10_5
boxlib_LBB10_30:
        cmp ebx, 128
        jae boxlib_LBB10_40
boxlib_LBB10_31:
        push 1
        pop r15
boxlib_LBB10_32:
        mov byte[rbp - 44], bl
boxlib_LBB10_33:
        cmp esi, ecx
        jne boxlib_LBB10_39
        cmp r13d, 83
        je boxlib_LBB10_38
        cmp r13d, 14
        jne boxlib_LBB10_37
        mov rdi, r14
        mov esi, r9d
        call previous
        mov r9d, eax
        jmp boxlib_LBB10_39
boxlib_LBB10_37:
        test byte[r14 + 56], -128
        je boxlib_LBB10_39
boxlib_LBB10_38:
        lea rdx, [rbp - 48]
        mov rdi, r14
        mov esi, r12d
        mov ebx, r9d
        call advance
        mov r9d, ebx
        mov r12d, eax
boxlib_LBB10_39:
        lea r8, [rbp - 44]
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        mov edx, r9d
        mov ecx, r12d
        mov r9d, r15d
        call replace_span
        jmp boxlib_LBB10_8
boxlib_LBB10_40:
        cmp ebx, 1114112
        setae al
        mov edx, ebx
        and edx, 2095104
        cmp edx, 55296
        sete dl
        or dl, al
        jne boxlib_LBB10_8
        cmp ebx, 65536
        push 4
        pop rax
        sbb eax, 0
        cmp ebx, 2048
        push 2
        pop r15
        cmovae r15d, eax
        lea edx, [r15 - 1]
        mov eax, ebx
boxlib_LBB10_42:
        test edx, edx
        je boxlib_LBB10_44
        mov edi, eax
        and dil, 63
        or dil, -128
        mov byte[rbp + rdx - 44], dil
        shr eax, 6
        dec rdx
        jmp boxlib_LBB10_42
boxlib_LBB10_44:
        lea edx, [rbx - 2048]
        xor edi, edi
        cmp edx, 63488
        setae dil
        or edi, 14
        shl edi, 4
        cmp ebx, 2048
        mov edx, 192
        cmovae edx, edi
        or eax, edx
        mov ebx, eax
        jmp boxlib_LBB10_32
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
        je boxlib_LBB11_1
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB11_1:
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
        jbe boxlib_LBB11_4
        mov esi, dword[r15]
        cmp esi, r8d
        jbe boxlib_LBB11_4
        mov edi, r14d
        cmp esi, eax
        cmovb eax, esi
        sub eax, r8d
        imul rax, rdi
        xor edx, edx
        div rcx
        mov rdx, rax
boxlib_LBB11_4:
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
        jae boxlib_LBB12_2
        inc eax
        mov dword[rdi], eax
boxlib_LBB12_2:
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
        jne boxlib_LBB14_23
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
        jae boxlib_LBB14_2
boxlib_LBB14_4:
        mov r9d, dword[r12 + 68]
        test r9d, r9d
        je boxlib_LBB14_23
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
        jb boxlib_LBB14_23
        mov r9d, dword[r14 + 68]
        cmp r9d, 3
        jb boxlib_LBB14_23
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
        jne boxlib_LBB14_9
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
boxlib_LBB14_9:
        cmp eax, 2
        mov rax, qword[rbp - 88]
        je boxlib_LBB14_23
        cmp word[rbp - 72], 7
        jb boxlib_LBB14_23
        cmp dword[rax + 68], 10
        jb boxlib_LBB14_23
        mov rax, qword[rbp - 72]
        add eax, -4
        mov qword[rbp - 72], rax
        push -2
        pop rbx
        push 2
        pop r14
        push 1
        pop r12
boxlib_LBB14_13:
        cmp ebx, 2
        mov rdi, qword[rbp - 88]
        jg boxlib_LBB14_23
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
        jmp boxlib_LBB14_13
boxlib_LBB14_23:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB14_2:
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
boxlib_LBB14_3:
        cmp dword[rbp - 60], 2
        je boxlib_LBB14_4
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
        je boxlib_LBB14_16
boxlib_LBB14_22:
        inc dword[rbp - 60]
        mov r13d, dword[rbp - 108]
        mov r14d, dword[rbp - 104]
        jmp boxlib_LBB14_3
boxlib_LBB14_16:
        mov eax, dword[rbp - 76]
        add eax, dword[rbp - 100]
        mov dword[rbp - 76], eax
        xor r13d, r13d
        push 1
        pop rax
        mov r15d, eax
        xor ecx, ecx
boxlib_LBB14_17:
        cmp r13d, -4
        je boxlib_LBB14_22
        lea eax, [r13 + 2]
        lea r14d, [rcx - 2]
        cmp dword[rbp - 60], 0
        cmovne r14d, eax
        add r14d, dword[rbp - 76]
        mov qword[rbp - 120], rcx
        mov rbx, qword[rbp - 128]
        lea r8d, [rbx + r13]
        cmp dword[r12 + 12], 2
        jne boxlib_LBB14_20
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
        jmp boxlib_LBB14_21
boxlib_LBB14_20:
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
boxlib_LBB14_21:
        inc ecx
        dec r13d
        add r15d, 2
        jmp boxlib_LBB14_17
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
        je boxlib_LBB17_1
        movsxd rsi, esi
        sub rsi, r8
        bt r15d, 8
        mov r8d, eax
        jb boxlib_LBB17_3
        cmp word[rbx + 46], 0
        je boxlib_LBB17_18
boxlib_LBB17_14:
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
        je boxlib_LBB17_18
        cmp r10d, r9d
        je boxlib_LBB17_17
        mov eax, r8d
        mov edx, edx
        imul rdx, rax
        mov eax, edi
        shr eax, 1
        add rax, rdx
        xor edx, edx
        div rdi
        jmp boxlib_LBB17_17
boxlib_LBB17_1:
        and word[rbx + 46], 0
        jmp boxlib_LBB17_18
boxlib_LBB17_3:
        and word[rbx + 46], 0
        movzx r10d, word[rbx + 2]
        sub r13d, r10d
        movzx r10d, word[rbx]
        cmp r13d, r10d
        jae boxlib_LBB17_18
        movzx r10d, word[rbx + 6]
        sub r12d, r10d
        movzx r10d, word[rbx + 4]
        cmp r12d, r10d
        jae boxlib_LBB17_18
        cmp rsi, r8
        jge boxlib_LBB17_7
        xor edx, edx
        mov eax, ecx
        sub eax, edi
        cmovb eax, edx
        jmp boxlib_LBB17_17
boxlib_LBB17_7:
        sub r9d, eax
        cmp rsi, r9
        jae boxlib_LBB17_8
        mov eax, dword[rbx + 68]
        cmp dword[rbx + 76], eax
        jbe boxlib_LBB17_18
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
        jne boxlib_LBB17_12
        mov word[rbx + 44], di
        jmp boxlib_LBB17_18
boxlib_LBB17_8:
        sub edx, ecx
        cmp edi, edx
        cmovb edx, edi
        add edx, ecx
        mov eax, edx
boxlib_LBB17_17:
        mov dword[rbx + 24], eax
        cmp ecx, eax
        jne boxlib_LBB17_19
boxlib_LBB17_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB17_19:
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
boxlib_LBB17_12:
        shr eax, 1
        mov word[rbx + 44], ax
        jmp boxlib_LBB17_14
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
        mov rax, qword[rdi + 40]
        and dword[rdi + 48], 0
        test rax, rax
        je boxlib_LBB19_55
        mov ecx, dword[rdi + 52]
        test ecx, ecx
        je boxlib_LBB19_55
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r13, qword[rdi + 32]
        test r13, r13
        je boxlib_LBB19_4
        movzx r15d, word[rdi + 8]
        test r15w, r15w
        je boxlib_LBB19_4
        mov qword[rbp - 72], rcx
        mov qword[rbp - 80], rax
        movzx eax, word[rdi + 10]
        mov word[rbp - 44], ax
        mov qword[rbp - 88], rdi
        mov r11d, dword[rdi]
        xor ebx, ebx
        cmp r11d, 1
        lea rax, [path_cells]
        cmovne rax, rbx
        mov qword[rbp - 112], rax
        push 1
        pop r12
        xor r14d, r14d
        mov dword[rbp - 48], r11d
boxlib_LBB19_6:
        mov edi, ebx
        cmp byte[r13 + rdi], 0
        je boxlib_LBB19_13
        cmp r11d, 1
        jne boxlib_LBB19_8
        add rdi, r13
        call path_cells
boxlib_LBB19_10:
        inc ebx
        cmp byte[r13 + rbx], -64
        jl boxlib_LBB19_10
        mov r11d, dword[rbp - 48]
        jmp boxlib_LBB19_12
boxlib_LBB19_8:
        inc ebx
        mov eax, r12d
boxlib_LBB19_12:
        add r14d, eax
        jmp boxlib_LBB19_6
boxlib_LBB19_4:
        mov byte[rax], 0
        jmp boxlib_LBB19_54
boxlib_LBB19_13:
        cmp r11d, 1
        sete sil
        movzx eax, word[rbp - 44]
        xor edx, edx
        div r15w
        xor r12d, r12d
        movzx eax, ax
        mov r8, qword[rbp - 72]
        cmp r8d, eax
        seta cl
        or cl, sil
        lea esi, [r8 - 1]
        test cl, cl
        cmovne esi, eax
        cmp ebx, r8d
        jae boxlib_LBB19_16
        cmp r14d, esi
        ja boxlib_LBB19_16
        test dx, dx
        sete al
        cmp r14d, esi
        sete dl
        and dl, al
        cmp esi, 10
        setae al
        and cl, al
        and cl, dl
        mov qword[rbp - 64], 0
        mov eax, ebx
        mov r15d, ebx
        cmp cl, 1
        jne boxlib_LBB19_34
boxlib_LBB19_16:
        xor eax, eax
        cmp esi, 4
        setae al
        cmp dword[rbp - 72], 4
        lea eax, [rax + 2*rax]
        cmovb eax, r12d
        mov qword[rbp - 64], rax
        cmp r14d, esi
        push 6
        pop r14
        cmovb r14d, r12d
        cmp esi, 10
        cmovb r14d, r12d
        xor ecx, ecx
        mov qword[rbp - 96], rdi
        mov dword[rbp - 52], esi
boxlib_LBB19_17:
        mov r15d, r12d
        cmp r12d, ebx
        jae boxlib_LBB19_23
        cmp ecx, r14d
        jae boxlib_LBB19_23
        cmp r11d, 1
        jne boxlib_LBB19_56
        lea rdi, [r15 + r13]
        mov dword[rbp - 44], ecx
        call path_cells
        mov ecx, dword[rbp - 44]
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 96]
        add eax, ecx
        cmp eax, r14d
        ja boxlib_LBB19_23
boxlib_LBB19_21:
        inc r12d
        cmp byte[r13 + r12], -64
        jl boxlib_LBB19_21
        mov ecx, eax
        mov r11d, dword[rbp - 48]
        jmp boxlib_LBB19_17
boxlib_LBB19_56:
        inc ecx
        inc r12d
        jmp boxlib_LBB19_17
boxlib_LBB19_23:
        mov qword[rbp - 104], r15
        add ecx, dword[rbp - 64]
        mov r14d, ebx
        mov r11d, dword[rbp - 48]
boxlib_LBB19_24:
        mov r15d, r14d
        cmp r14d, r12d
        jbe boxlib_LBB19_33
        cmp ecx, esi
        jae boxlib_LBB19_33
        lea r14d, [r15 - 1]
        cmp r11d, 1
        jne boxlib_LBB19_27
        mov dword[rbp - 44], ecx
boxlib_LBB19_29:
        cmp r14d, r12d
        jbe boxlib_LBB19_30
        mov edi, r14d
        cmp byte[r13 + rdi], -65
        jg boxlib_LBB19_31
        dec r14d
        jmp boxlib_LBB19_29
boxlib_LBB19_27:
        push 1
        pop rax
        jmp boxlib_LBB19_32
boxlib_LBB19_30:
        mov rdi, qword[rbp - 104]
        mov r14d, r12d
boxlib_LBB19_31:
        add rdi, r13
        call qword[rbp - 112]
        mov rdi, qword[rbp - 96]
        mov r11d, dword[rbp - 48]
        mov esi, dword[rbp - 52]
        mov ecx, dword[rbp - 44]
boxlib_LBB19_32:
        add ecx, eax
        cmp ecx, esi
        jbe boxlib_LBB19_24
boxlib_LBB19_33:
        mov eax, r12d
boxlib_LBB19_34:
        mov r14, qword[rbp - 64]
        lea ecx, [r14 + rbx]
        mov edx, eax
        sub edx, r15d
        add edx, ecx
        mov r8, qword[rbp - 72]
        cmp edx, r8d
        jae boxlib_LBB19_45
        mov edx, r15d
        mov r9, qword[rbp - 88]
        mov r10, qword[rbp - 80]
boxlib_LBB19_36:
        mov esi, eax
        xor r11d, r11d
boxlib_LBB19_37:
        cmp rsi, r11
        je boxlib_LBB19_38
        mov r8b, byte[r13 + r11]
        mov byte[r10 + r11], r8b
        inc r11
        jmp boxlib_LBB19_37
boxlib_LBB19_38:
        mov esi, r14d
        mov r11d, eax
boxlib_LBB19_39:
        sub rsi, 1
        jb boxlib_LBB19_40
        mov r8d, r11d
        mov byte[r10 + r8], 46
        inc r11d
        jmp boxlib_LBB19_39
boxlib_LBB19_40:
        add r14d, eax
        mov esi, edx
boxlib_LBB19_41:
        cmp rsi, rdi
        jae boxlib_LBB19_53
        mov r11b, byte[r13 + rsi]
        mov r8d, r14d
        mov byte[r10 + r8], r11b
        inc rsi
        inc r14d
        jmp boxlib_LBB19_41
boxlib_LBB19_53:
        add eax, ecx
        sub eax, edx
        mov byte[r10 + rax], 0
        mov dword[r9 + 48], ebx
boxlib_LBB19_54:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
boxlib_LBB19_55:
        ret
boxlib_LBB19_45:
        mov r9, qword[rbp - 88]
        mov r10, qword[rbp - 80]
boxlib_LBB19_46:
        mov edx, r15d
        xor eax, eax
        cmp r15d, ebx
        jae boxlib_LBB19_36
        mov esi, ecx
        sub esi, edx
        cmp esi, r8d
        jb boxlib_LBB19_36
        lea r15d, [rdx + 1]
        cmp r11d, 1
        jne boxlib_LBB19_46
        mov r15d, edx
boxlib_LBB19_50:
        inc r15d
        cmp byte[r13 + r15], -64
        jl boxlib_LBB19_50
        jmp boxlib_LBB19_46
path_cells:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 4
        pop rsi
        lea rbx, [rbp - 12]
        mov rdx, rbx
        call utf8_cell
        mov ecx, -12288
        add ecx, dword[rbx]
        xor eax, eax
        cmp ecx, 28672
        adc eax, 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
PathShow_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 56], rsi
        mov r15, qword[rdi + 40]
        test r15, r15
        je boxlib_LBB21_23
        mov r14, rdi
        mov esi, dword[rdi + 52]
        test esi, esi
        je boxlib_LBB21_23
        cmp word[r14 + 8], 0
        je boxlib_LBB21_23
        mov ebx, dword[r14 + 12]
        and ebx, 1
        lea ecx, [2*rbx + 6]
        cmp dword[r14], 1
        mov dword[rbp - 48], ecx
        jne boxlib_LBB21_13
        dec esi
        test ebx, ebx
        push 9
        pop rax
        push 16
        pop rcx
        cmove ecx, eax
        mov dword[rbp - 76], ecx
        shl ebx, 4
        mov qword[rbp - 72], rbx
        xor ebx, ebx
boxlib_LBB21_5:
        test esi, esi
        je boxlib_LBB21_23
        cmp byte[r15], 0
        je boxlib_LBB21_23
        mov rdi, r15
        mov qword[rbp - 96], rsi
        lea rdx, [rbp - 80]
        call utf8_cell
        mov ecx, dword[rbp - 80]
        mov edx, -12288
        add ecx, edx
        cmp ecx, 28672
        setb cl
        mov edx, dword[rbp - 48]
        shl edx, cl
        mov r12d, eax
        lea r13d, [rdx + rbx]
        movzx eax, word[r14 + 10]
        cmp r13d, eax
        ja boxlib_LBB21_23
        mov qword[rbp - 88], rbx
        mov ebx, r12d
        xor eax, eax
boxlib_LBB21_9:
        cmp rbx, rax
        je boxlib_LBB21_10
        mov cl, byte[r15 + rax]
        mov byte[rbp + rax - 61], cl
        inc rax
        jmp boxlib_LBB21_9
boxlib_LBB21_10:
        mov byte[rbp + rbx - 61], 0
        test byte[r14 + 16], 1
        je boxlib_LBB21_12
        movzx edi, word[r14 + 6]
        add edi, dword[rbp - 88]
        movzx esi, word[r14 + 4]
        mov r8d, dword[r14 + 24]
        mov eax, 16777215
        and r8d, eax
        mov ecx, dword[rbp - 76]
        mov rax, qword[rbp - 56]
        call qword[rax]
boxlib_LBB21_12:
        movzx eax, word[r14 + 6]
        mov rdi, qword[rbp - 88]
        add edi, eax
        movzx esi, word[r14 + 4]
        mov ecx, dword[r14 + 20]
        mov eax, 16777215
        and ecx, eax
        mov rdx, qword[rbp - 72]
        lea r8, [rbp - 61]
        mov rax, qword[rbp - 56]
        call qword[rax + 8]
        mov rsi, qword[rbp - 96]
        sub esi, r12d
        add r15, rbx
        mov ebx, r13d
        jmp boxlib_LBB21_5
boxlib_LBB21_13:
        movzx eax, word[r14 + 10]
        xor r9d, r9d
        xor edx, edx
        div cx
        movzx eax, ax
        dec esi
        cmp eax, esi
        cmovb esi, eax
        xor r12d, r12d
boxlib_LBB21_14:
        cmp r12, rsi
        jae boxlib_LBB21_17
        cmp byte[r15 + r12], 0
        je boxlib_LBB21_17
        inc r12
        add r9d, ecx
        jmp boxlib_LBB21_14
boxlib_LBB21_17:
        test r12, r12
        je boxlib_LBB21_20
        test byte[r14 + 16], 1
        je boxlib_LBB21_20
        test ebx, ebx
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
        mov rax, qword[rbp - 56]
        call qword[rax]
boxlib_LBB21_20:
        shl ebx, 4
        mov qword[rbp - 72], rbx
        xor r13d, r13d
        xor ebx, ebx
boxlib_LBB21_21:
        cmp r12, rbx
        je boxlib_LBB21_23
        mov al, byte[r15 + rbx]
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        movzx edi, word[r14 + 6]
        add edi, r13d
        movzx esi, word[r14 + 4]
        mov ecx, dword[r14 + 20]
        mov eax, 16777215
        and ecx, eax
        mov rdx, qword[rbp - 72]
        lea r8, [rbp - 42]
        mov rax, qword[rbp - 56]
        call qword[rax + 8]
        inc rbx
        add r13d, dword[rbp - 48]
        jmp boxlib_LBB21_21
boxlib_LBB21_23:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
init_checkbox2:
        mov eax, dword[rdi + 8]
        mov rcx, qword[rdi + 24]
        test rcx, rcx
        je boxlib_LBB22_4
        push rbp
        mov rbp, rsp
boxlib_LBB22_2:
        cmp byte[rcx], 0
        je boxlib_LBB22_3
        add eax, 6
        inc rcx
        jmp boxlib_LBB22_2
boxlib_LBB22_3:
        pop rbp
boxlib_LBB22_4:
        mov dword[rdi + 36], eax
        or byte[rdi + 23], -128
        ret
check_box_draw2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rax, rsi
        mov r14, rdi
        movzx ebx, word[rdi]
        cmp ebx, 3
        setb byte[rbp - 41]
        movzx r15d, word[rdi + 2]
        movzx r13d, word[rdi + 4]
        cmp r13d, 3
        setb r12b
        movzx esi, word[rdi + 6]
        mov r8d, dword[rdi + 16]
        mov edi, r15d
        mov qword[rbp - 56], rsi
        mov edx, ebx
        mov ecx, r13d
        mov qword[rbp - 64], rax
        call qword[rax]
        or r12b, byte[rbp - 41]
        mov r12, rbx
        jne boxlib_LBB23_2
        lea edi, [r15 + 1]
        mov rax, qword[rbp - 56]
        lea esi, [rax + 1]
        lea edx, [r12 - 2]
        lea ecx, [r13 - 2]
        mov r8d, dword[r14 + 12]
        mov rax, qword[rbp - 64]
        call qword[rax]
boxlib_LBB23_2:
        cmp r13w, 5
        jb boxlib_LBB23_6
        cmp r12w, 5
        jb boxlib_LBB23_6
        mov eax, dword[r14 + 32]
        and eax, 2
        je boxlib_LBB23_6
        lea edi, [r15 + 2]
        mov rax, qword[rbp - 56]
        lea esi, [rax + 2]
        lea edx, [r12 - 4]
        lea ecx, [r13 - 4]
        mov r8d, dword[r14 + 16]
        mov rax, qword[rbp - 64]
        call qword[rax]
boxlib_LBB23_6:
        mov rbx, qword[r14 + 24]
        test rbx, rbx
        je boxlib_LBB23_15
        mov eax, dword[r14 + 32]
        test al, 8
        jne boxlib_LBB23_8
        test al, 4
        je boxlib_LBB23_12
        add r13d, -8
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        add eax, dword[rbp - 56]
        jmp boxlib_LBB23_11
boxlib_LBB23_8:
        mov rax, qword[rbp - 56]
        add eax, r13d
        add eax, -8
boxlib_LBB23_11:
        mov qword[rbp - 56], rax
boxlib_LBB23_12:
        add r15d, r12d
        add r15d, dword[r14 + 8]
        mov r12d, 16777215
        lea r13, [rbp - 43]
boxlib_LBB23_13:
        mov al, byte[rbx]
        test al, al
        je boxlib_LBB23_15
        mov byte[rbp - 43], al
        mov byte[rbp - 42], 0
        mov ecx, dword[r14 + 20]
        and ecx, r12d
        mov edi, r15d
        mov rsi, qword[rbp - 56]
        xor edx, edx
        mov r8, r13
        mov rax, qword[rbp - 64]
        call qword[rax + 8]
        inc rbx
        add r15d, 6
        jmp boxlib_LBB23_13
boxlib_LBB23_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
check_box_mouse2:
        push rbp
        mov rbp, rsp
        test r8w, 768
        je boxlib_LBB24_5
        movzx eax, word[rdi + 2]
        sub edx, eax
        jl boxlib_LBB24_5
        movzx eax, word[rdi + 6]
        sub ecx, eax
        jl boxlib_LBB24_5
        movzx eax, word[rdi]
        add eax, dword[rdi + 36]
        cmp edx, eax
        ja boxlib_LBB24_5
        movzx eax, word[rdi + 4]
        cmp ecx, eax
        jle boxlib_LBB24_6
boxlib_LBB24_5:
        pop rbp
        ret
boxlib_LBB24_6:
        xor byte[rdi + 32], 2
        pop rbp
        jmp check_box_draw2
option_box_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rsi
        test rdi, rdi
        je boxlib_LBB25_12
        mov qword[rbp - 56], rdi
        mov r14, rdi
boxlib_LBB25_2:
        mov rbx, qword[r14]
        test rbx, rbx
        je boxlib_LBB25_13
        mov r15d, dword[rbx + 16]
        lea eax, [r15 - 65536]
        cmp eax, -65535
        jb boxlib_LBB25_11
        movzx r12d, word[rbx + 8]
        movzx r13d, word[rbx + 10]
        mov r8d, dword[rbx + 24]
        mov edi, r12d
        mov esi, r13d
        mov edx, r15d
        mov ecx, r15d
        mov rax, qword[rbp - 48]
        call qword[rax]
        cmp r15d, 3
        jb boxlib_LBB25_6
        lea edi, [r12 + 1]
        lea esi, [r13 + 1]
        lea ecx, [r15 - 2]
        mov r8d, dword[rbx + 20]
        mov edx, ecx
        mov rax, qword[rbp - 48]
        call qword[rax]
boxlib_LBB25_6:
        mov eax, dword[rbx + 12]
        cmp eax, 65535
        ja boxlib_LBB25_11
        mov r9d, dword[rbx + 28]
        test r9d, r9d
        js boxlib_LBB25_8
        mov r8d, dword[rbx + 40]
        jmp boxlib_LBB25_10
boxlib_LBB25_8:
        mov r8d, 65535
boxlib_LBB25_10:
        add r12d, r15d
        add r12d, eax
        shr r15d, 1
        lea edx, [r15 + r13]
        add edx, -3
        mov rcx, qword[rbx + 32]
        mov rdi, qword[rbp - 48]
        mov esi, r12d
        push 0
        push 0
        call box_label
        pop rax
        pop rcx
boxlib_LBB25_11:
        add r14, 8
        jmp boxlib_LBB25_2
boxlib_LBB25_13:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp option_marks
boxlib_LBB25_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, r8d
        mov r15, rcx
        mov r8d, edx
        mov r13d, esi
        mov qword[rbp - 80], rdi
        mov edx, r9d
        shr edx, 24
        mov eax, edx
        and eax, 55
        mov dword[rbp - 60], eax
        mov eax, edx
        and eax, 7
        inc eax
        xor ecx, ecx
        and edx, 48
        mov dword[rbp - 48], edx
        setne cl
        push 9
        pop rdx
        push 16
        pop rsi
        cmove esi, edx
        lea r12d, [2*rcx + 6]
        imul r12d, eax
        imul esi, eax
        mov dword[rbp - 56], esi
        mov eax, 16777215
        and r9d, eax
        mov dword[rbp - 64], r9d
        and eax, dword[rbp + 24]
        mov dword[rbp - 52], eax
        mov dword[rbp - 44], r8d
boxlib_LBB26_1:
        test r15, r15
        je boxlib_LBB26_7
        add r14d, -1
        jae boxlib_LBB26_7
        cmp r13d, 65535
        jg boxlib_LBB26_7
        mov cl, byte[r15]
        cmp dword[rbp - 48], 32
        jne boxlib_LBB26_8
        push 2
        pop rax
        test cl, cl
        jne boxlib_LBB26_11
        cmp byte[r15 + 1], 0
        je boxlib_LBB26_7
        jmp boxlib_LBB26_11
boxlib_LBB26_8:
        test cl, cl
        je boxlib_LBB26_7
        push 1
        pop rax
        cmp dword[rbp - 48], 48
        jne boxlib_LBB26_11
        mov rdi, r15
        push 4
        pop rsi
        lea rdx, [rbp - 84]
        call utf8_cell
        mov r8d, dword[rbp - 44]
boxlib_LBB26_11:
        mov ebx, eax
        xor eax, eax
boxlib_LBB26_12:
        cmp rbx, rax
        je boxlib_LBB26_13
        mov cl, byte[r15 + rax]
        mov byte[rbp + rax - 70], cl
        inc rax
        jmp boxlib_LBB26_12
boxlib_LBB26_13:
        and word[rbp + rbx - 70], 0
        cmp dword[rbp + 16], 0
        je boxlib_LBB26_15
        mov edi, r13d
        mov esi, r8d
        mov edx, r12d
        mov ecx, dword[rbp - 56]
        mov r8d, dword[rbp - 52]
        mov rax, qword[rbp - 80]
        call qword[rax]
        mov r8d, dword[rbp - 44]
boxlib_LBB26_15:
        mov edi, r13d
        mov esi, r8d
        mov edx, dword[rbp - 60]
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 70]
        mov rax, qword[rbp - 80]
        call qword[rax + 8]
        mov r8d, dword[rbp - 44]
        add r13d, r12d
        add r15, rbx
        jmp boxlib_LBB26_1
boxlib_LBB26_7:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
option_marks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        push 20
        pop r15
        push 24
        pop r12
boxlib_LBB27_1:
        mov rax, qword[r14]
        test rax, rax
        je boxlib_LBB27_8
        mov ecx, dword[rax + 16]
        lea edx, [rcx - 65536]
        cmp edx, -65533
        jb boxlib_LBB27_7
        mov edx, ecx
        shr edx, 2
        cmp edx, 1
        adc edx, 0
        mov rdi, qword[rax]
        test rdi, rdi
        je boxlib_LBB27_5
        mov rsi, r12
        cmp qword[rdi], rax
        je boxlib_LBB27_6
boxlib_LBB27_5:
        mov rsi, r15
boxlib_LBB27_6:
        sub ecx, edx
        sub ecx, edx
        mov r8d, dword[rax + rsi]
        movzx edi, word[rax + 8]
        add edi, edx
        movzx esi, word[rax + 10]
        add esi, edx
        mov edx, ecx
        call qword[rbx]
boxlib_LBB27_7:
        add r14, 8
        jmp boxlib_LBB27_1
boxlib_LBB27_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
option_box_mouse:
        test rdi, rdi
        sete al
        test r8w, 1823
        sete r8b
        or r8b, al
        je boxlib_LBB28_1
        ret
boxlib_LBB28_1:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, rdi
boxlib_LBB28_2:
        mov r8, qword[rax]
        test r8, r8
        je boxlib_LBB28_11
        mov r9, qword[r8]
        test r9, r9
        je boxlib_LBB28_9
        mov r10d, dword[r8 + 16]
        lea r11d, [r10 - 65536]
        cmp r11d, -65535
        jb boxlib_LBB28_9
        movzx ebx, word[r8 + 8]
        mov r11d, edx
        sub r11d, ebx
        jl boxlib_LBB28_9
        mov ebx, dword[r8 + 12]
        mov r14d, dword[r8 + 40]
        add rbx, r10
        imul r14, r14, 6
        add r14, rbx
        cmp r14, r11
        jb boxlib_LBB28_9
        movzx r11d, word[r8 + 10]
        mov ebx, ecx
        sub ebx, r11d
        setl r11b
        cmp ebx, r10d
        seta r10b
        or r10b, r11b
        jne boxlib_LBB28_9
        mov qword[r9], r8
boxlib_LBB28_9:
        add rax, 8
        jmp boxlib_LBB28_2
boxlib_LBB28_11:
        pop rbx
        pop r14
        pop rbp
        jmp option_marks
dbutton_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 72], rsi
        mov eax, dword[rdi + 68]
        xor ecx, ecx
        cmp eax, 1
        setne cl
        lea rcx, [8*rcx + 24]
        cmp eax, 2
        push 40
        pop rax
        cmovne rax, rcx
        mov rax, qword[rdi + rax]
        mov qword[rbp - 88], rax
        test rax, rax
        je boxlib_LBB29_5
        mov rbx, rdi
        mov eax, dword[rdi + 4]
        mov dword[rbp - 44], eax
        movzx eax, ax
        mov dword[rbp - 48], eax
        test eax, eax
        je boxlib_LBB29_5
        mov eax, dword[rbx + 8]
        mov qword[rbp - 64], rax
        movzx eax, ax
        mov qword[rbp - 96], rax
        test eax, eax
        je boxlib_LBB29_5
        mov edx, dword[rbx + 48]
        cmp edx, 8
        ja boxlib_LBB29_6
        cmp qword[rbx + 56], 0
        setne al
        mov ecx, edx
        add ecx, -1
        setb sil
        and sil, al
        test edx, ecx
        sete al
        test sil, al
        jne boxlib_LBB29_8
boxlib_LBB29_5:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB29_6:
        cmp edx, 32
        ja boxlib_LBB29_5
        mov eax, edx
        mov rcx, 4311843328
        bt rcx, rax
        jae boxlib_LBB29_5
boxlib_LBB29_8:
        shr dword[rbp - 44], 16
        mov rax, qword[rbp - 64]
        shr eax, 16
        mov qword[rbp - 64], rax
        cmp edx, 15
        push 16
        pop rax
        cmovne eax, edx
        cmp edx, 9
        push 8
        pop rcx
        cmovne ecx, eax
        imul ecx, dword[rbp - 48]
        add ecx, 7
        shr ecx, 3
        movsxd rax, dword[rbx + 64]
        add rax, rcx
        mov qword[rbp - 80], rax
        xor r12d, r12d
        mov dword[rbp - 56], edx
boxlib_LBB29_9:
        cmp r12, qword[rbp - 96]
        je boxlib_LBB29_5
        mov rdi, qword[rbp - 80]
        imul rdi, r12
        add rdi, qword[rbp - 88]
        mov rcx, qword[rbx + 56]
        xor r15d, r15d
        mov qword[rbp - 112], rdi
        xor esi, esi
        call button_pixel
        mov r14d, eax
        mov rax, qword[rbp - 64]
        mov qword[rbp - 104], r12
        add eax, r12d
        mov dword[rbp - 52], eax
        push 1
        pop r12
boxlib_LBB29_11:
        cmp r12d, dword[rbp - 48]
        jae boxlib_LBB29_12
        mov r13, rbx
        mov rcx, qword[rbx + 56]
        mov rdi, qword[rbp - 112]
        mov esi, r12d
        mov edx, dword[rbp - 56]
        call button_pixel
        cmp eax, r14d
        je boxlib_LBB29_15
        mov ebx, eax
        mov edx, r12d
        sub edx, r15d
        add r15d, dword[rbp - 44]
        mov edi, r15d
        mov esi, dword[rbp - 52]
        push 1
        pop rcx
        mov r8d, r14d
        mov rax, qword[rbp - 72]
        call qword[rax]
        mov r15d, r12d
        mov r14d, ebx
boxlib_LBB29_15:
        inc r12d
        mov rbx, r13
        jmp boxlib_LBB29_11
boxlib_LBB29_12:
        mov edx, dword[rbp - 48]
        sub edx, r15d
        add r15d, dword[rbp - 44]
        mov edi, r15d
        mov esi, dword[rbp - 52]
        push 1
        pop rcx
        mov r8d, r14d
        mov rax, qword[rbp - 72]
        call qword[rax]
        mov r12, qword[rbp - 104]
        inc r12
        mov edx, dword[rbp - 56]
        jmp boxlib_LBB29_9
button_pixel:
        push rbp
        mov rbp, rsp
        cmp edx, 8
        ja boxlib_LBB30_2
        mov r8, rcx
        imul esi, edx
        mov eax, esi
        shr eax, 3
        movzx eax, byte[rdi + rax]
        and esi, 7
        add esi, edx
        mov cl, 8
        sub cl, sil
        shr eax, cl
        push -1
        pop rsi
        mov ecx, edx
        shl esi, cl
        not esi
        and esi, eax
        mov eax, 16777215
        and eax, dword[r8 + 4*rsi]
        jmp boxlib_LBB30_7
boxlib_LBB30_2:
        cmp edx, 9
        jne boxlib_LBB30_4
        mov eax, esi
        movzx eax, byte[rdi + rax]
        imul eax, eax, 65793
        jmp boxlib_LBB30_7
boxlib_LBB30_4:
        cmp edx, 16
        ja boxlib_LBB30_6
        mov eax, esi
        movzx esi, byte[rdi + 2*rax]
        movzx edi, byte[rdi + 2*rax + 1]
        mov r8d, edi
        shl r8d, 8
        or r8d, esi
        and esi, 31
        xor r9d, r9d
        cmp edx, 15
        sete al
        setne r9b
        or r9d, 62
        shl r9d, 10
        lea ecx, [rax + 5]
        shl r8d, cl
        or al, 16
        mov ecx, eax
        shl edi, cl
        and r8d, r9d
        and edi, 16252928
        or edi, r8d
        lea eax, [rdi + 8*rsi]
        jmp boxlib_LBB30_7
boxlib_LBB30_6:
        shr edx, 3
        imul edx, esi
        movzx ecx, word[rdi + rdx]
        movzx eax, byte[rdi + rdx + 2]
        shl eax, 16
        or eax, ecx
boxlib_LBB30_7:
        pop rbp
        ret
dbutton_mouse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, r9
        mov r14, rsi
        mov rbx, rdi
        mov edi, dword[rdi + 4]
        mov eax, dword[rbx + 16]
        mov dword[rbx + 20], eax
        mov esi, r8d
        and esi, 31
        shr r8d, 8
        and r8d, 7
        or r8d, esi
        mov dword[rbx + 16], r8d
        mov esi, edx
        shl esi, 16
        mov r9d, 65535
        mov r10d, ecx
        and r10d, r9d
        or r10d, esi
        mov dword[rbx + 12], r10d
        mov esi, edi
        shr esi, 16
        sub edx, esi
        and edi, r9d
        xor esi, esi
        cmp edx, edi
        ja boxlib_LBB31_4
        mov edx, dword[rbx + 8]
        movzx edi, dx
        shr edx, 16
        sub ecx, edx
        cmp ecx, edi
        ja boxlib_LBB31_4
        test r8b, 1
        jne boxlib_LBB31_6
        push 1
        pop rsi
boxlib_LBB31_4:
        cmp dword[rbx + 68], esi
        jne boxlib_LBB31_5
boxlib_LBB31_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
boxlib_LBB31_5:
        mov dword[rbx + 68], esi
        mov rdi, rbx
        mov rsi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp dbutton_draw
boxlib_LBB31_6:
        cmp eax, r8d
        je boxlib_LBB31_10
        mov dword[rbx + 68], 2
        mov rdi, rbx
        mov rsi, r14
        call dbutton_draw
        test r15, r15
        je boxlib_LBB31_9
        push 25
        pop rdi
        call r15
boxlib_LBB31_9:
        push 1
        pop r15
        mov dword[rbx + 68], r15d
        mov rdi, rbx
        mov rsi, r14
        call dbutton_draw
        mov dword[rbx + 72], r15d
        jmp boxlib_LBB31_10
frame_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r8d, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        mov r12d, 65535
        mov r14d, r8d
        and r14d, r12d
        and r12d, edx
        cmp r14d, 2
        setb al
        cmp r12d, 2
        setb cl
        or cl, al
        jne boxlib_LBB32_7
        mov r15, rdi
        shr r8d, 16
        shr edx, 16
        mov r13d, dword[rdi + 20]
        and r13d, 14
        mov ebx, dword[rdi + 12]
        mov eax, dword[rdi + 16]
        lea ecx, [r13 - 4]
        mov dword[rbp - 68], ecx
        test ecx, -4
        mov r9d, ebx
        cmove r9d, eax
        mov dword[rbp - 72], eax
        cmove eax, ebx
        test r13d, r13d
        cmove eax, ebx
        mov dword[rsp], eax
        mov qword[rbp - 64], rsi
        mov rdi, rsi
        mov qword[rbp - 56], r8
        mov esi, r8d
        mov qword[rbp - 48], rdx
        mov ecx, r14d
        mov r8d, r12d
        call frame_edges
        cmp r14d, 4
        setae al
        cmp r12d, 4
        setae cl
        and cl, al
        cmp cl, 1
        jne boxlib_LBB32_3
        mov rax, qword[rbp - 56]
        lea esi, [rax + 1]
        mov rax, qword[rbp - 48]
        lea edx, [rax + 1]
        lea ecx, [r14 - 2]
        test dword[rbp - 68], -5
        mov r9d, ebx
        mov eax, dword[rbp - 72]
        cmove r9d, eax
        cmovne ebx, eax
        lea r8d, [r12 - 2]
        test r13d, r13d
        cmove r9d, eax
        mov dword[rsp], ebx
        mov rdi, qword[rbp - 64]
        call frame_edges
boxlib_LBB32_3:
        mov eax, dword[r15 + 20]
        mov ecx, eax
        and ecx, 16
        shr ecx, 4
        cmp r14d, 5
        setae dl
        cmp r12d, 5
        setae sil
        and sil, dl
        and sil, cl
        cmp sil, 1
        jne boxlib_LBB32_5
        mov rax, qword[rbp - 56]
        lea edi, [rax + 2]
        mov rax, qword[rbp - 48]
        lea esi, [rax + 2]
        add r14d, -4
        lea ecx, [r12 - 4]
        mov r8d, 16777215
        and r8d, dword[r15 + 48]
        mov edx, r14d
        mov rax, qword[rbp - 64]
        call qword[rax]
        mov eax, dword[r15 + 20]
boxlib_LBB32_5:
        test al, 1
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        je boxlib_LBB32_7
        mov eax, dword[r15 + 40]
        mov ecx, eax
        shr ecx, 1
        and ecx, 32767
        or eax, -2
        add eax, edx
        mov edx, dword[r15 + 32]
        test edx, edx
        cmove r12d, edx
        sub eax, ecx
        mov ecx, 16777215
        and ecx, dword[r15 + 44]
        lea edx, [rax + r12]
        inc edx
        mov r9d, dword[r15 + 36]
        and r9d, 3
        shl r9d, 28
        or r9d, ecx
        add esi, 10
        mov rcx, qword[r15 + 24]
        mov eax, dword[r15 + 48]
        mov dword[rsp + 8], eax
        mov dword[rsp], 1
        mov r8d, 65535
        call box_label
boxlib_LBB32_7:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
frame_edges:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], r8
        mov r12d, ecx
        mov r15d, edx
        mov r13d, esi
        mov r14, rdi
        mov eax, dword[rbp + 16]
        mov dword[rbp - 48], eax
        push 1
        pop rbx
        mov edi, esi
        mov esi, edx
        mov edx, ecx
        mov ecx, ebx
        mov r8d, r9d
        call qword[r14]
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        mov rbx, qword[rbp - 56]
        mov ecx, ebx
        mov r8d, dword[rbp - 44]
        call qword[r14]
        lea esi, [r15 + rbx]
        dec esi
        mov edi, r13d
        mov edx, r12d
        push 1
        pop rcx
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call qword[r14]
        mov rax, qword[r14]
        lea edi, [r12 + r13]
        dec edi
        mov esi, r15d
        push 1
        pop rdx
        mov rcx, qword[rbp - 56]
        mov r8d, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
boundary:
        mov eax, esi
        test esi, esi
        je boxlib_LBB34_8
        mov ecx, 65536
        and ecx, dword[rdi + 56]
        je boxlib_LBB34_8
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 60]
boxlib_LBB34_3:
        cmp eax, ecx
        jae boxlib_LBB34_7
        mov rdx, qword[rdi + 40]
        mov esi, eax
        cmp byte[rdx + rsi], -65
        jg boxlib_LBB34_7
        dec eax
        jne boxlib_LBB34_3
        xor eax, eax
boxlib_LBB34_7:
        pop rbp
boxlib_LBB34_8:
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
        jbe boxlib_LBB35_1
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
        jbe boxlib_LBB35_3
        jmp boxlib_LBB35_4
boxlib_LBB35_1:
        mov dword[rdi + 68], r9d
        and dword[rdi + 72], 0
        mov r10d, r9d
boxlib_LBB35_3:
        and word[rdi + 46], 0
boxlib_LBB35_4:
        movzx edx, word[rdi + 2]
        add eax, ecx
        test esi, esi
        je boxlib_LBB35_6
        add edx, eax
        movzx esi, word[rdi + 4]
        movzx eax, word[rdi + 6]
        jmp boxlib_LBB35_7
boxlib_LBB35_6:
        add ax, word[rdi + 6]
        mov esi, r10d
        movzx r8d, word[rdi]
        mov r10d, r8d
boxlib_LBB35_7:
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
        je boxlib_LBB36_5
        mov eax, dword[rbp + 24]
        mov r10d, dword[rbp + 16]
        mov r11, qword[rsi]
        movzx ebx, word[rdi + 2]
        movzx esi, word[rdi + 6]
        test edx, edx
        je boxlib_LBB36_4
        add ecx, ebx
        add r8d, esi
        mov edi, ecx
        mov esi, r8d
        mov edx, r9d
        mov ecx, r10d
        jmp boxlib_LBB36_3
boxlib_LBB36_5:
        pop rbx
        pop rbp
        ret
boxlib_LBB36_4:
        add r8d, ebx
        add ecx, esi
        mov edi, r8d
        mov esi, ecx
        mov edx, r10d
        mov ecx, r9d
boxlib_LBB36_3:
        mov r8d, eax
        pop rbx
        pop rbp
        jmp r11
