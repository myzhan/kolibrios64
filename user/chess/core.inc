; Generated native x86-64 assembly.
abs_i:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
clear_path:
        push rbp
        mov rbp, rsp
        cmp edx, edi
        setl al
        setg r9b
        sub r9b, al
        cmp ecx, esi
        setl al
        setg r8b
        sub r8b, al
        movsx r8d, r8b
        movsxd rdi, edi
        movsx r9, r9b
        movsxd rax, esi
        movsx rsi, r8b
        movsxd rdx, edx
        lea r10, [rsi + rax]
        add rdi, r9
        lea r11, [rdi + 8*r10]
        lea r10, [board]
        add r10, r11
        lea rsi, [r9 + 8*rsi]
        add eax, r8d
        sub ecx, eax
        push 1
        pop rax
cmm_LBB1_1:
        cmp rdx, rdi
        jne cmm_LBB1_3
        test ecx, ecx
        je cmm_LBB1_5
cmm_LBB1_3:
        sub ecx, r8d
        add rdi, r9
        cmp byte[r10], 0
        lea r10, [r10 + rsi]
        je cmm_LBB1_1
        xor eax, eax
cmm_LBB1_5:
        pop rbp
        ret
basic_move:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 20
        mov r8d, esi
        mov dword[rbp - 56], edi
        movsxd r9, edi
        lea rsi, [board]
        movzx ebx, byte[r9 + rsi]
        push 8
        pop r13
        mov eax, r9d
        cdq
        idiv r13d
        mov r11d, edx
        mov ecx, eax
        mov dword[rbp - 60], r8d
        mov eax, r8d
        cdq
        idiv r13d
        lea edi, [rbx - 6]
        cmp ebx, 7
        cmovb edi, ebx
        mov r8d, edx
        sub r8d, r11d
        mov r15d, eax
        sub r15d, ecx
        mov r14d, r11d
        sub r14d, edx
        cmovl r14d, r8d
        mov r12d, ecx
        sub r12d, eax
        cmovl r12d, r15d
        test ebx, ebx
        je cmm_LBB2_1
        mov r10d, eax
        mov dword[rbp - 44], r11d
        mov dword[rbp - 48], edx
        mov rax, rsi
        mov rsi, rcx
        cmp bl, 7
        setb cl
        cmp dword[turn], 0
        sete r11b
        cmp cl, r11b
        je cmm_LBB2_1
        mov edx, dword[rbp - 60]
        movsxd rcx, edx
        mov r11, rax
        mov al, byte[rcx + rax]
        test al, al
        je cmm_LBB2_8
        cmp bl, 7
        setb cl
        cmp al, 7
        setae byte[rbp - 49]
        cmp dword[rbp - 56], edx
        je cmm_LBB2_1
        cmp al, 12
        je cmm_LBB2_1
        cmp al, 6
        je cmm_LBB2_1
        xor cl, byte[rbp - 49]
        jne cmm_LBB2_1
        jmp cmm_LBB2_9
cmm_LBB2_8:
        cmp dword[rbp - 56], edx
        jne cmm_LBB2_9
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_44:
        add rsp, 20
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_9:
        cmp edi, 5
        je cmm_LBB2_33
        cmp edi, 2
        je cmm_LBB2_28
        cmp edi, 3
        je cmm_LBB2_29
        cmp edi, 4
        je cmm_LBB2_32
        cmp edi, 1
        jne cmm_LBB2_35
        mov r8d, eax
        test al, al
        setne cl
        xor edx, edx
        cmp bl, 7
        setae dl
        lea edx, [2*rdx - 1]
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 48], eax
        setne dil
        or dil, cl
        push 1
        pop rax
        jne cmm_LBB2_16
        cmp r15d, edx
        je cmm_LBB2_44
cmm_LBB2_16:
        lea ecx, [rdx + rdx]
        cmp r15d, ecx
        setne cl
        or dil, cl
        je cmm_LBB2_17
        cmp r14d, 1
        sete cl
        jne cmm_LBB2_23
        test r8b, r8b
        je cmm_LBB2_23
        cmp r15d, edx
        je cmm_LBB2_44
        jmp cmm_LBB2_23
cmm_LBB2_28:
        mov eax, r14d
        xor eax, 1
        mov ecx, r12d
        xor ecx, 2
        or ecx, eax
        sete al
        xor r14d, 2
        xor r12d, 1
        or r12d, r14d
        sete cl
        or cl, al
        jmp cmm_LBB2_43
cmm_LBB2_32:
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 48], eax
        setne cl
        cmp r10d, esi
        setne dl
        mov eax, 0
        test cl, dl
        jne cmm_LBB2_44
        jmp cmm_LBB2_30
cmm_LBB2_35:
        xor edi, 6
        mov eax, dword[rbp - 44]
        xor eax, 4
        or eax, edi
        xor r10d, esi
        or r10d, eax
        mov eax, r14d
        xor eax, 2
        or eax, r10d
        jne cmm_LBB2_42
        lea rcx, [moved]
        cmp byte[r9 + rcx], 0
        je cmm_LBB2_37
cmm_LBB2_42:
        cmp r14d, 2
        setb al
        cmp r12d, 2
        setb cl
        and cl, al
cmm_LBB2_43:
        movzx eax, cl
        jmp cmm_LBB2_44
cmm_LBB2_33:
        cmp r10d, esi
        je cmm_LBB2_30
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 48], eax
        je cmm_LBB2_30
cmm_LBB2_29:
        mov eax, 0
        cmp r14d, r12d
        jne cmm_LBB2_44
cmm_LBB2_30:
        mov edi, dword[rbp - 44]
        mov edx, dword[rbp - 48]
        mov ecx, r10d
cmm_LBB2_31:
        add rsp, 20
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp clear_path
cmm_LBB2_17:
        mov edi, dword[rbp - 56]
        and edi, -8
        cmp bl, 7
        push 48
        pop rcx
        cmovb r13d, ecx
        cmp edi, r13d
        jne cmm_LBB2_19
        lea ecx, [rdx + rsi]
        movsxd rcx, ecx
        movsxd rdi, dword[rbp - 44]
        lea rcx, [rdi + 8*rcx]
        cmp byte[r11 + rcx], 0
        je cmm_LBB2_44
cmm_LBB2_19:
        cmp r14d, 1
        sete cl
cmm_LBB2_23:
        test cl, cl
        je cmm_LBB2_1
        test r8b, r8b
        jne cmm_LBB2_1
        cmp r15d, edx
        jne cmm_LBB2_1
        mov eax, 0
        mov ecx, dword[rbp - 60]
        cmp ecx, dword[ep]
        jne cmm_LBB2_44
        cmp bl, 7
        movsxd rcx, esi
        movsxd rax, dword[rbp - 48]
        lea rax, [rax + 8*rcx]
        push 7
        pop rcx
        push 1
        pop rdx
        cmovb edx, ecx
        movzx eax, byte[r11 + rax]
        cmp edx, eax
        mov eax, 0
        sete al
        jmp cmm_LBB2_44
cmm_LBB2_37:
        cmp bl, 7
        setb al
        mov edi, dword[rbp - 56]
        and edi, -8
        cmp edi, 56
        sete dil
        test dil, al
        jne cmm_LBB2_39
        cmp bl, 7
        setb al
        mov edx, dword[rbp - 56]
        add edx, -8
        cmp edx, -15
        setb dil
        or dil, al
        jne cmm_LBB2_42
cmm_LBB2_39:
        lea rax, [r9 - 4]
        add r9, 3
        test r8d, r8d
        cmovle r9, rax
        cmp bl, 7
        movzx eax, byte[r9 + r11]
        push 4
        pop rdx
        push 10
        pop rdi
        cmovb edi, edx
        cmp edi, eax
        jne cmm_LBB2_1
        cmp byte[r9 + rcx], 0
        mov eax, 0
        jne cmm_LBB2_44
        movsx eax, r9b
        mov cl, 8
        idiv cl
        movsx edx, ah
        push 4
        pop rdi
        mov ecx, esi
        jmp cmm_LBB2_31
attacked:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8d, esi
        mov eax, edi
        push 8
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        xor eax, eax
        mov ecx, esi
        neg ecx
        setae al
        lea r9d, [2*rax - 1]
        lea r10, [board]
        xor r13d, r13d
        mov dword[rbp - 52], esi
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], r9d
cmm_LBB3_1:
        cmp r13, 64
        je cmm_LBB3_2
        movzx eax, byte[r13 + r10]
        test eax, eax
        je cmm_LBB3_21
        cmp al, 7
        mov ecx, r8d
        sbb ecx, 0
        jne cmm_LBB3_21
        mov edi, r13d
        and edi, 7
        mov esi, r13d
        shr esi, 3
        mov ecx, edx
        sub ecx, edi
        mov r14d, edi
        sub r14d, edx
        cmovl r14d, ecx
        mov r15d, ebx
        sub r15d, esi
        mov ecx, esi
        sub ecx, ebx
        cmovge r15d, ecx
        lea r12d, [rax - 6]
        cmp al, 7
        cmovb r12d, eax
        cmp r12d, 1
        jne cmm_LBB3_10
        cmp r14d, 1
        jne cmm_LBB3_10
        neg ecx
        cmp ecx, r9d
        je cmm_LBB3_9
        jmp cmm_LBB3_18
cmm_LBB3_10:
        cmp r12d, 5
        je cmm_LBB3_22
        cmp r12d, 3
        je cmm_LBB3_24
        cmp r12d, 4
        je cmm_LBB3_16
        cmp r12d, 2
        jne cmm_LBB3_18
        mov eax, r14d
        xor eax, 1
        mov ecx, r15d
        xor ecx, 2
        or ecx, eax
        je cmm_LBB3_9
        mov eax, r14d
        xor eax, 2
        mov ecx, r15d
        xor ecx, 1
        or ecx, eax
        je cmm_LBB3_9
        jmp cmm_LBB3_18
cmm_LBB3_16:
        cmp edx, edi
        setne al
        cmp ebx, esi
        setne cl
        test al, cl
        je cmm_LBB3_17
        jmp cmm_LBB3_18
cmm_LBB3_22:
        cmp ebx, esi
        je cmm_LBB3_17
        cmp edx, edi
        je cmm_LBB3_17
cmm_LBB3_24:
        cmp r14d, r15d
        jne cmm_LBB3_18
cmm_LBB3_17:
        mov edx, dword[rbp - 44]
        mov ecx, ebx
        call clear_path
        lea r10, [board]
        mov r9d, dword[rbp - 48]
        mov edx, dword[rbp - 44]
        mov r8d, dword[rbp - 52]
        test eax, eax
        jne cmm_LBB3_9
cmm_LBB3_18:
        cmp r12d, 6
        jne cmm_LBB3_21
        cmp r14d, 1
        ja cmm_LBB3_21
        cmp r15d, 2
        jb cmm_LBB3_9
cmm_LBB3_21:
        inc r13
        jmp cmm_LBB3_1
cmm_LBB3_2:
        xor eax, eax
        jmp cmm_LBB3_3
cmm_LBB3_9:
        push 1
        pop rax
cmm_LBB3_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
legal_move:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, esi
        mov r15d, edi
        call basic_move
        xor ebx, ebx
        test eax, eax
        je cmm_LBB4_21
        movsxd r8, r15d
        lea r13, [board]
        movzx r12d, byte[r8 + r13]
        movsxd r9, r14d
        mov r10b, byte[r9 + r13]
        cmp r12d, 1
        je cmm_LBB4_9
        cmp r12d, 12
        je cmm_LBB4_5
        cmp r12d, 7
        je cmm_LBB4_9
        cmp r12d, 6
        jne cmm_LBB4_10
cmm_LBB4_5:
        mov eax, r14d
        sub eax, r15d
        add eax, 2
        test eax, -5
        jne cmm_LBB4_8
        mov byte[rbp - 41], r10b
        mov qword[rbp - 56], r9
        mov qword[rbp - 64], r8
        xor esi, esi
        cmp r12b, 7
        setae sil
        mov edi, r15d
        mov dword[rbp - 68], esi
        call attacked
        test eax, eax
        jne cmm_LBB4_21
        lea eax, [r14 + r15]
        push 2
        pop rcx
        cdq
        idiv ecx
        mov edi, eax
        mov esi, dword[rbp - 68]
        call attacked
        test eax, eax
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        mov r10b, byte[rbp - 41]
        jne cmm_LBB4_21
cmm_LBB4_8:
        cmp r12b, 7
        jne cmm_LBB4_10
cmm_LBB4_9:
        cmp r14d, dword[ep]
        jne cmm_LBB4_10
        push 8
        pop rsi
        mov eax, r15d
        cdq
        idiv esi
        mov ecx, eax
        shl ecx, 3
        mov eax, r14d
        cdq
        idiv esi
        add edx, ecx
        mov byte[r8 + r13], 0
        js cmm_LBB4_12
        mov eax, edx
        mov byte[rax + r13], 0
        mov sil, 1
        jmp cmm_LBB4_14
cmm_LBB4_10:
        mov byte[r8 + r13], 0
        push -1
        pop rdx
cmm_LBB4_12:
        xor esi, esi
cmm_LBB4_14:
        cmp r12b, 7
        mov byte[r9 + r13], r12b
        push 12
        pop rcx
        push 6
        pop rax
        cmovae eax, ecx
        xor ebx, ebx
        xor edi, edi
cmm_LBB4_15:
        cmp rdi, 64
        je cmm_LBB4_19
        movzx ecx, byte[rdi + r13]
        cmp eax, ecx
        je cmm_LBB4_18
        inc rdi
        jmp cmm_LBB4_15
cmm_LBB4_18:
        mov dword[rbp - 56], esi
        xor esi, esi
        cmp r12b, 7
        setae sil
        mov qword[rbp - 64], r8
        mov r15, r9
        mov r14d, r10d
        mov ebx, edx
        call attacked
        mov esi, dword[rbp - 56]
        mov edx, ebx
        mov r10d, r14d
        mov r9, r15
        mov r8, qword[rbp - 64]
        mov ebx, eax
        xor ebx, 1
cmm_LBB4_19:
        mov byte[r8 + r13], r12b
        mov byte[r9 + r13], r10b
        test sil, sil
        je cmm_LBB4_21
        cmp r12b, 7
        push 1
        pop rax
        push 7
        pop rcx
        cmovae ecx, eax
        mov eax, edx
        mov byte[rax + r13], cl
cmm_LBB4_21:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reset_board:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rax, [board]
        lea rdx, [moved]
        xor esi, esi
cmm_LBB5_1:
        cmp rsi, 64
        je cmm_LBB5_3
        mov byte[rsi + rax], cl
        mov byte[rsi + rdx], cl
        inc rsi
        jmp cmm_LBB5_1
cmm_LBB5_3:
        mov rcx, 722837687522363402
        mov qword[board], rcx
        push -8
        pop rcx
cmm_LBB5_4:
        test rcx, rcx
        je cmm_LBB5_6
        mov byte[rcx + rax + 16], 7
        mov byte[rcx + rax + 56], 1
        mov dl, byte[rcx + rax + 8]
        add dl, -6
        mov byte[rcx + rax + 64], dl
        inc rcx
        jmp cmm_LBB5_4
cmm_LBB5_6:
        or dword[held], -1
        or dword[ep], -1
        mov dword[sel], 52
        and dword[finished], 0
        mov dword[turn], 1
        and dword[check_now], 0
        pop rbp
        ret
evaluate_position:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor ebx, ebx
        cmp dword[turn], 0
        sete bl
        push 12
        pop rax
        push 6
        pop r12
        cmove r12d, eax
        xor r14d, r14d
        lea r15, [board]
cmm_LBB6_1:
        cmp r14, 64
        je cmm_LBB6_2
        movzx eax, byte[r14 + r15]
        cmp r12d, eax
        jne cmm_LBB6_11
        mov edi, r14d
        mov esi, ebx
        call attacked
        mov dword[check_now], eax
cmm_LBB6_11:
        inc r14
        jmp cmm_LBB6_1
cmm_LBB6_2:
        xor ebx, ebx
cmm_LBB6_3:
        cmp rbx, 64
        je cmm_LBB6_13
        mov al, byte[rbx + r15]
        test al, al
        je cmm_LBB6_12
        cmp al, 7
        mov eax, dword[turn]
        sbb eax, 0
        jne cmm_LBB6_12
        xor r14d, r14d
cmm_LBB6_7:
        cmp r14d, 64
        je cmm_LBB6_12
        mov edi, ebx
        mov esi, r14d
        call legal_move
        inc r14d
        test eax, eax
        je cmm_LBB6_7
        jmp cmm_LBB6_14
cmm_LBB6_12:
        inc rbx
        jmp cmm_LBB6_3
cmm_LBB6_13:
        mov dword[finished], 1
cmm_LBB6_14:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
choose:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[finished], 0
        je cmm_LBB7_1
cmm_LBB7_4:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB7_1:
        mov esi, edi
        mov dword[sel], edi
        movsxd rax, edi
        lea rbx, [board]
        mov al, byte[rax + rbx]
        test al, al
        je cmm_LBB7_5
        cmp al, 7
        mov eax, dword[turn]
        sbb eax, 0
        jne cmm_LBB7_5
        cmp dword[held], esi
        push -1
        pop rax
        cmovne eax, esi
        mov dword[held], eax
        jmp cmm_LBB7_4
cmm_LBB7_5:
        mov edi, dword[held]
        test edi, edi
        js cmm_LBB7_4
        call legal_move
        test eax, eax
        je cmm_LBB7_4
        movsxd rcx, dword[held]
        movzx edi, byte[rcx + rbx]
        mov byte[rcx + rbx], 0
        cmp edi, 7
        je cmm_LBB7_9
        cmp edi, 1
        jne cmm_LBB7_11
cmm_LBB7_9:
        mov esi, dword[sel]
        cmp esi, dword[ep]
        jne cmm_LBB7_11
        push 8
        pop r8
        mov eax, ecx
        cdq
        idiv r8d
        movsxd r9, eax
        mov eax, esi
        cdq
        idiv r8d
        movsxd rax, edx
        lea rax, [rax + 8*r9]
        mov byte[rbx + rax], 0
cmm_LBB7_11:
        or dword[ep], -1
        push 2
        pop r8
        cmp edi, 1
        je cmm_LBB7_14
        cmp edi, 7
        jne cmm_LBB7_13
cmm_LBB7_14:
        mov esi, dword[sel]
        mov eax, ecx
        sub eax, esi
        add eax, 16
        test eax, -33
        jne cmm_LBB7_16
        lea eax, [rsi + rcx]
        cdq
        idiv r8d
        mov dword[ep], eax
        jmp cmm_LBB7_16
cmm_LBB7_13:
        mov esi, dword[sel]
cmm_LBB7_16:
        cmp dil, 7
        sete dl
        cmp dil, 1
        sete r11b
        movsxd rax, esi
        mov byte[rax + rbx], dil
        lea r9, [moved]
        mov byte[rax + r9], 1
        cmp eax, 8
        setl r14b
        cmp eax, 56
        setge r10b
        test r11b, r14b
        jne cmm_LBB7_18
        and dl, r10b
        je cmm_LBB7_19
cmm_LBB7_18:
        cmp dword[turn], 0
        push 11
        pop rdx
        push 5
        pop r10
        cmove r10d, edx
        mov byte[rax + rbx], r10b
cmm_LBB7_19:
        cmp edi, 12
        je cmm_LBB7_21
        cmp edi, 6
        jne cmm_LBB7_23
cmm_LBB7_21:
        mov eax, esi
        sub eax, ecx
        add eax, 2
        test eax, -5
        jne cmm_LBB7_23
        lea rax, [rcx - 4]
        mov rdi, rcx
        add rdi, 3
        cmp esi, ecx
        cmovle rdi, rax
        add esi, ecx
        mov eax, esi
        cdq
        idiv r8d
        mov cl, byte[rdi + rbx]
        cdqe
        mov byte[rax + rbx], cl
        mov byte[rax + r9], 1
        mov byte[rdi + rbx], 0
cmm_LBB7_23:
        or dword[held], -1
        xor eax, eax
        cmp dword[turn], 0
        sete al
        mov dword[turn], eax
        pop rbx
        pop r14
        pop rbp
        jmp evaluate_position
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r13d, r13d
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 360
        mov r8d, 2109504
        call DrawBar
        mov r14d, dword[cmm_count]
cmm_LBB8_1:
        cmp r13, 64
        je cmm_LBB8_14
        mov dword[rbp - 48], r14d
        mov r14d, r14d
        mov eax, r13d
        and eax, 7
        mov ecx, r13d
        shr ecx, 3
        lea rdx, [board]
        movzx ebx, byte[r13 + rdx]
        lea edx, [rcx + r13]
        test dl, 1
        mov r8d, 11896931
        mov edx, 15784373
        cmove r8d, edx
        mov edx, dword[sel]
        cmp r13, rdx
        mov edx, 13684800
        cmove r8d, edx
        mov edx, dword[held]
        cmp r13, rdx
        mov edx, 7519376
        cmove r8d, edx
        imul r15d, eax, 36
        imul r12d, ecx, 36
        mov edi, r15d
        mov esi, r12d
        push 35
        pop rcx
        mov edx, ecx
        call DrawBar
        lea rax, [r13 + 1073742324]
        lea rdx, [cmm_buttons+16]
        xor ecx, ecx
cmm_LBB8_3:
        cmp r14, rcx
        je cmm_LBB8_6
        mov esi, dword[rdx]
        cmp rax, rsi
        je cmm_LBB8_7
        inc rcx
        add rdx, 20
        jmp cmm_LBB8_3
cmm_LBB8_6:
        mov ecx, r14d
cmm_LBB8_7:
        cmp ecx, 512
        mov r14d, dword[rbp - 48]
        je cmm_LBB8_11
        cmp ecx, r14d
        jne cmm_LBB8_10
        inc r14d
        mov dword[cmm_count], r14d
cmm_LBB8_10:
        mov ecx, ecx
        imul rcx, rcx, 20
        lea rdx, [cmm_buttons]
        mov dword[rcx + rdx], r15d
        mov dword[rcx + rdx + 4], r12d
        mov rsi, 154618822692
        mov qword[rcx + rdx + 8], rsi
        mov dword[rcx + rdx + 16], eax
cmm_LBB8_11:
        test rbx, rbx
        je cmm_LBB8_13
        lea rax, [cmm_L_str]
        mov al, byte[rbx + rax]
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        add r15d, 10
        or r12d, 2
        mov edi, r15d
        mov esi, r12d
        mov edx, 145
        mov ecx, 2105376
        lea r8, [rbp - 42]
        call WriteText
cmm_LBB8_13:
        inc r13
        jmp cmm_LBB8_1
cmm_LBB8_14:
        cmp dword[finished], 0
        je cmm_LBB8_16
        cmp dword[turn], 0
        lea rax, [cmm_L_str_2]
        lea rcx, [cmm_L_str_1]
        cmove rcx, rax
        cmp dword[check_now], 0
        lea r8, [cmm_L_str_3]
        cmovne r8, rcx
        push 8
        pop rdi
        mov esi, 300
        mov edx, 128
        mov ecx, 16777215
        jmp cmm_LBB8_18
cmm_LBB8_16:
        cmp dword[turn], 0
        lea rax, [cmm_L_str_5]
        lea r8, [cmm_L_str_4]
        cmove r8, rax
        push 8
        pop rdi
        mov esi, 300
        mov edx, 128
        mov ecx, 16777215
        call WriteText
        cmp dword[check_now], 0
        je cmm_LBB8_19
        lea r8, [cmm_L_str_6]
        mov edi, 130
        mov esi, 300
        mov edx, 128
        mov ecx, 16744576
cmm_LBB8_18:
        call WriteText
cmm_LBB8_19:
        lea r8, [cmm_L_str_7]
        push 8
        pop rdi
        mov esi, 324
        mov edx, 128
        mov ecx, 16777215
        call WriteText
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
        test edx, edx
        jle cmm_LBB9_4
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB9_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB9_6
        jmp cmm_LBB9_3
cmm_LBB9_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB9_6:
        cmp r11, rdx
        jl cmm_LBB9_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB9_2
cmm_LBB9_3:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB9_4:
        ret
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 80], ecx
        test r8, r8
        setne cl
        mov qword[rbp - 176], rsi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB10_43
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r9, [cmm_font8]
        cmove r9, rcx
        mov qword[rbp - 168], r9
        mov rcx, r8
        mov qword[rbp - 64], rdx
        imul edx, esi
        mov dword[rbp - 160], edx
        mov dword[rbp - 128], edi
        mov dword[rbp - 48], esi
        imul edi, esi
        mov dword[rbp - 124], edi
cmm_LBB10_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB10_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB10_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB10_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB10_44
        mov rdx, rax
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax + rdx]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 48]
        mov esi, eax
        mov qword[rbp - 104], rdx
        imul esi, edx
        mov rax, qword[rbp - 176]
        mov qword[rbp - 200], rsi
        add eax, esi
        mov dword[rbp - 84], eax
        xor ebx, ebx
cmm_LBB10_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB10_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB10_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call DrawBar
        mov rcx, qword[rbp - 112]
cmm_LBB10_11:
        inc ebx
        jmp cmm_LBB10_7
cmm_LBB10_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB10_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB10_14:
        cmp edi, 1
        jg cmm_LBB10_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB10_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB10_42
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 56], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r13d, eax
        mov qword[rbp - 192], rdi
cmm_LBB10_18:
        cmp r13d, 1
        jg cmm_LBB10_42
        cmp ebx, 7
        ja cmm_LBB10_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB10_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB10_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB10_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB10_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB10_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB10_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB10_34
        mov esi, dword[rbp - 56]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        xor ebx, ebx
        test dword[rbp - 52], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB10_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB10_34
cmm_LBB10_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB10_34
cmm_LBB10_26:
        test dword[rbp - 132], eax
        jne cmm_LBB10_27
        jmp cmm_LBB10_34
cmm_LBB10_24:
        test dword[rbp - 52], ecx
        je cmm_LBB10_25
cmm_LBB10_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB10_18
cmm_LBB10_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB10_26
        jmp cmm_LBB10_34
cmm_LBB10_32:
        mov bl, cl
        inc ebx
cmm_LBB10_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB10_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB10_27
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r12d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r14d
        mov dword[rbp - 152], r15d
cmm_LBB10_37:
        sub ebx, 1
        jb cmm_LBB10_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB10_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call DrawBar
cmm_LBB10_41:
        inc r15d
        dec r14d
        jmp cmm_LBB10_37
cmm_LBB10_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB10_35
cmm_LBB10_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB10_14
cmm_LBB10_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB10_5
cmm_LBB10_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB10_2
cmm_LBB10_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call reset_board
        lea rdx, [cmm_L_str_8]
        push 13
        pop rbx
        push 35
        pop rsi
        push 5
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 23593280
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB11_36
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
        lea r12, [cmm_buttons]
cmm_LBB11_2:
        call draw
cmm_LBB11_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB11_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB11_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB11_7:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_36
        mov r13, rax
        test r13b, 16
        jne cmm_LBB11_36
        bt r13d, 11
        jb cmm_LBB11_2
        test r13b, 2
        je cmm_LBB11_21
        mov edi, r15d
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB11_12
cmm_LBB11_21:
        test r13b, 1
        je cmm_LBB11_3
        jmp cmm_LBB11_22
cmm_LBB11_12:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB11_13:
        test rdx, rdx
        je cmm_LBB11_21
        mov esi, ecx
        sub esi, dword[rdx + r12 - 20]
        cmp esi, dword[rdx + r12 - 12]
        jae cmm_LBB11_16
        mov esi, eax
        sub esi, dword[rdx + r12 - 16]
        cmp esi, dword[rdx + r12 - 8]
        jb cmm_LBB11_17
cmm_LBB11_16:
        add rdx, -20
        jmp cmm_LBB11_13
cmm_LBB11_17:
        mov eax, dword[rdx + r12 - 4]
        cmp ax, 1
        je cmm_LBB11_36
        mov ecx, eax
        add ecx, -500
        cmp cx, 63
        ja cmm_LBB11_2
        movzx edi, ax
        add edi, -500
cmm_LBB11_20:
        call choose
        jmp cmm_LBB11_2
cmm_LBB11_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB11_2
cmm_LBB11_22:
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edx, cl
        test al, al
        cmp cl, 75
        je cmm_LBB11_27
        cmp edx, 77
        je cmm_LBB11_24
        cmp edx, 1
        je cmm_LBB11_36
        mov edi, dword[sel]
        mov eax, ecx
        jmp cmm_LBB11_31
cmm_LBB11_24:
        mov edi, dword[sel]
        mov eax, edi
        cdq
        push 8
        pop rsi
        idiv esi
        mov al, 77
        cmp edx, 6
        jg cmm_LBB11_31
        inc edi
        jmp cmm_LBB11_26
cmm_LBB11_27:
        mov edi, dword[sel]
        mov al, 75
        test dil, 7
        je cmm_LBB11_31
        dec edi
cmm_LBB11_26:
        mov dword[sel], edi
cmm_LBB11_31:
        movzx ecx, cl
        cmp ecx, 72
        sete dl
        cmp edi, 8
        setge sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB11_37
        add edi, -8
        mov dword[sel], edi
        jmp cmm_LBB11_33
cmm_LBB11_37:
        cmp ecx, 80
        sete cl
        cmp edi, 56
        setl dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB11_33
        add edi, 8
        mov dword[sel], edi
        jmp cmm_LBB11_2
cmm_LBB11_33:
        cmp al, 57
        je cmm_LBB11_20
        movzx eax, al
        cmp eax, 19
        jne cmm_LBB11_2
        call reset_board
        jmp cmm_LBB11_2
cmm_LBB11_36:
        call ExitProcess
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_L_str:
        db 32,80,78,66,82,81,75,112,110,98,114,113,107,0
cmm_L_str_1:
        db 66,108,97,99,107,32,119,105,110,115,32,98,121,32,99,104,101,99,107,109,97,116,101,0
cmm_L_str_2:
        db 87,104,105,116,101,32,119,105,110,115,32,98,121,32,99,104,101,99,107,109,97,116,101,0
cmm_L_str_3:
        db 83,116,97,108,101,109,97,116,101,0
cmm_L_str_4:
        db 87,104,105,116,101,32,116,111,32,109,111,118,101,0
cmm_L_str_5:
        db 66,108,97,99,107,32,116,111,32,109,111,118,101,0
cmm_L_str_6:
        db 67,104,101,99,107,0
cmm_L_str_7:
        db 67,108,105,99,107,32,111,114,32,97,114,114,111,119,115,32,43,32,83,112,97,99,101,32,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_8:
        db 67,104,101,115,115,0
align 16
cmm_initial:
        align 4
        held = cmm_rw + ($ - cmm_initial)
        dd 4294967295
        align 4
        turn = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        ep = cmm_rw + ($ - cmm_initial)
        dd 4294967295
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
sel:
        dd 0
        align 16
board:
        rb 64
        align 16
moved:
        rb 64
        align 4
finished:
        dd 0
        align 4
check_now:
        dd 0
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_count:
        rb 4
        align 16
cmm_buttons:
        rb 10240
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
