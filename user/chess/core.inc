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
        sub rsp, 24
        mov ecx, esi
        mov dword[rbp - 52], edi
        movsxd r9, edi
        lea rax, [board]
        movzx ebx, byte[r9 + rax]
        push 8
        pop r13
        mov eax, r9d
        cdq
        idiv r13d
        mov r11d, edx
        mov r8d, eax
        mov eax, esi
        cdq
        idiv r13d
        mov r10d, eax
        lea esi, [rbx - 6]
        cmp ebx, 7
        cmovb esi, ebx
        mov edi, edx
        sub edi, r11d
        mov r15d, eax
        sub r15d, r8d
        mov r14d, r11d
        sub r14d, edx
        cmovl r14d, edi
        mov r12d, r8d
        sub r12d, eax
        cmovl r12d, r15d
        xor eax, eax
        test ebx, ebx
        je cmm_LBB2_1
        mov dword[rbp - 44], r11d
        mov dword[rbp - 48], edx
        mov qword[rbp - 64], r8
        cmp bl, 7
        setb r11b
        cmp dword[turn], 0
        sete r8b
        cmp r11b, r8b
        je cmm_LBB2_1
        movsxd r8, ecx
        lea rdx, [board]
        mov r8b, byte[r8 + rdx]
        test r8b, r8b
        je cmm_LBB2_8
        cmp bl, 7
        setb r11b
        cmp r8b, 7
        setae dl
        cmp dword[rbp - 52], ecx
        je cmm_LBB2_1
        cmp r8b, 12
        je cmm_LBB2_1
        cmp r8b, 6
        je cmm_LBB2_1
        xor r11b, dl
        jne cmm_LBB2_1
        jmp cmm_LBB2_9
cmm_LBB2_8:
        cmp dword[rbp - 52], ecx
        jne cmm_LBB2_9
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_48:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_9:
        cmp esi, 5
        je cmm_LBB2_35
        cmp esi, 2
        mov r11, qword[rbp - 64]
        je cmm_LBB2_29
        cmp esi, 3
        je cmm_LBB2_30
        cmp esi, 4
        je cmm_LBB2_34
        cmp esi, 1
        jne cmm_LBB2_39
        test r8b, r8b
        setne al
        xor edx, edx
        cmp bl, 7
        setae dl
        lea edx, [2*rdx - 1]
        mov esi, dword[rbp - 44]
        cmp dword[rbp - 48], esi
        setne sil
        or sil, al
        push 1
        pop rax
        jne cmm_LBB2_16
        cmp r15d, edx
        je cmm_LBB2_48
cmm_LBB2_16:
        mov r9d, r8d
        lea r8d, [rdx + rdx]
        cmp r15d, r8d
        setne r8b
        or sil, r8b
        je cmm_LBB2_17
        cmp r14d, 1
        sete sil
        jne cmm_LBB2_21
        mov r8d, r9d
        test r9b, r9b
        je cmm_LBB2_24
        cmp r15d, edx
        je cmm_LBB2_48
        jmp cmm_LBB2_24
cmm_LBB2_29:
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
        jmp cmm_LBB2_47
cmm_LBB2_34:
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 48], eax
        setne cl
        cmp r10d, r11d
        setne dl
        mov eax, 0
        test cl, dl
        jne cmm_LBB2_48
        jmp cmm_LBB2_31
cmm_LBB2_30:
        mov eax, 0
        cmp r14d, r12d
        jne cmm_LBB2_48
cmm_LBB2_31:
        mov edi, dword[rbp - 44]
        mov esi, r11d
        jmp cmm_LBB2_32
cmm_LBB2_39:
        xor esi, 6
        xor r10d, r11d
        or r10d, esi
        mov ecx, r14d
        xor ecx, 2
        or ecx, r10d
        jne cmm_LBB2_46
        lea rcx, [moved]
        cmp byte[r9 + rcx], 0
        je cmm_LBB2_41
cmm_LBB2_46:
        cmp r14d, 2
        setb al
        cmp r12d, 2
        setb cl
        and cl, al
cmm_LBB2_47:
        movzx eax, cl
        jmp cmm_LBB2_48
cmm_LBB2_35:
        mov rsi, qword[rbp - 64]
        cmp r10d, esi
        je cmm_LBB2_38
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 48], eax
        je cmm_LBB2_38
        mov eax, 0
        cmp r14d, r12d
        jne cmm_LBB2_48
cmm_LBB2_38:
        mov edi, dword[rbp - 44]
cmm_LBB2_32:
        mov edx, dword[rbp - 48]
        mov ecx, r10d
cmm_LBB2_33:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp clear_path
cmm_LBB2_17:
        mov edi, dword[rbp - 52]
        and edi, -8
        cmp bl, 7
        push 48
        pop rsi
        cmovb r13d, esi
        cmp edi, r13d
        mov r8d, r9d
        jne cmm_LBB2_19
        lea esi, [rdx + r11]
        movsxd rsi, esi
        movsxd rdi, dword[rbp - 44]
        lea rsi, [rdi + 8*rsi]
        lea rdi, [board]
        cmp byte[rdi + rsi], 0
        je cmm_LBB2_48
cmm_LBB2_19:
        cmp r14d, 1
        sete sil
        jmp cmm_LBB2_24
cmm_LBB2_41:
        cmp bl, 7
        setb sil
        mov r8d, dword[rbp - 52]
        and r8d, -8
        cmp r8d, 56
        sete r8b
        test r8b, sil
        jne cmm_LBB2_43
        cmp bl, 7
        setb sil
        mov edx, dword[rbp - 52]
        add edx, -8
        cmp edx, -15
        setb r8b
        or r8b, sil
        jne cmm_LBB2_46
cmm_LBB2_43:
        test edi, edi
        push 3
        pop rsi
        push -4
        pop rdx
        cmovg rdx, rsi
        add rdx, r9
        cmp bl, 7
        lea rsi, [board]
        movzx esi, byte[rsi + rdx]
        push 4
        pop r8
        push 10
        pop r9
        cmovb r9d, r8d
        cmp r9d, esi
        jne cmm_LBB2_48
        cmp byte[rcx + rdx], 0
        mov eax, 0
        jne cmm_LBB2_48
        mov edi, dword[rbp - 44]
        mov esi, r11d
        mov edx, dword[rbp - 48]
        mov ecx, r11d
        jmp cmm_LBB2_33
cmm_LBB2_21:
        mov r8d, r9d
cmm_LBB2_24:
        test sil, sil
        je cmm_LBB2_1
        test r8b, r8b
        jne cmm_LBB2_1
        cmp r15d, edx
        jne cmm_LBB2_1
        mov eax, 0
        cmp ecx, dword[ep]
        jne cmm_LBB2_48
        cmp bl, 7
        movsxd rax, r11d
        movsxd rcx, dword[rbp - 48]
        lea rax, [rcx + 8*rax]
        push 7
        pop rcx
        push 1
        pop rdx
        cmovb edx, ecx
        lea rcx, [board]
        movzx ecx, byte[rcx + rax]
        xor eax, eax
        cmp edx, ecx
        sete al
        jmp cmm_LBB2_48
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
        sub rsp, 24
        mov r14d, esi
        mov r12d, edi
        call basic_move
        xor ebx, ebx
        test eax, eax
        je cmm_LBB4_23
        movsxd rsi, r12d
        lea r13, [board]
        movzx r15d, byte[rsi + r13]
        movsxd r8, r14d
        mov r9b, byte[r8 + r13]
        push 8
        pop rdi
        cmp r15d, 1
        je cmm_LBB4_11
        cmp r15d, 12
        je cmm_LBB4_5
        cmp r15d, 7
        je cmm_LBB4_11
        cmp r15d, 6
        jne cmm_LBB4_10
cmm_LBB4_5:
        mov eax, r12d
        cdq
        idiv edi
        mov r10d, eax
        mov eax, r14d
        cdq
        idiv edi
        cmp r10d, eax
        jne cmm_LBB4_8
        mov eax, r14d
        cdq
        idiv edi
        mov ecx, edx
        mov eax, r12d
        cdq
        idiv edi
        mov eax, ecx
        sub eax, edx
        add eax, 2
        test eax, -5
        jne cmm_LBB4_8
        mov qword[rbp - 56], rsi
        xor esi, esi
        cmp r15b, 7
        setae sil
        add ecx, edx
        movsx eax, cl
        mov cl, 2
        idiv cl
        movsx eax, al
        lea edi, [rax + 8*r10]
        mov r12, r8
        mov byte[rbp - 44], r9b
        mov qword[rbp - 64], r10
        call attacked
        mov r10, qword[rbp - 64]
        push 8
        pop rdi
        mov r9b, byte[rbp - 44]
        mov r8, r12
        mov rsi, qword[rbp - 56]
        test eax, eax
        jne cmm_LBB4_23
cmm_LBB4_8:
        cmp r15b, 7
        jne cmm_LBB4_10
        cmp r14d, dword[ep]
        je cmm_LBB4_13
        jmp cmm_LBB4_10
cmm_LBB4_11:
        cmp r14d, dword[ep]
        jne cmm_LBB4_10
        mov eax, r12d
        cdq
        idiv edi
        mov r10d, eax
cmm_LBB4_13:
        shl r10d, 3
        mov eax, r14d
        cdq
        idiv edi
        add edx, r10d
        mov byte[rsi + r13], 0
        js cmm_LBB4_14
        mov eax, edx
        mov byte[rax + r13], 0
        mov r10b, 1
        jmp cmm_LBB4_16
cmm_LBB4_10:
        mov byte[rsi + r13], 0
        push -1
        pop rdx
cmm_LBB4_14:
        xor r10d, r10d
cmm_LBB4_16:
        cmp r15b, 7
        mov byte[r8 + r13], r15b
        push 12
        pop rcx
        push 6
        pop rax
        cmovae eax, ecx
        xor ebx, ebx
        xor edi, edi
cmm_LBB4_17:
        cmp rdi, 64
        je cmm_LBB4_21
        movzx ecx, byte[rdi + r13]
        cmp eax, ecx
        je cmm_LBB4_20
        inc rdi
        jmp cmm_LBB4_17
cmm_LBB4_20:
        mov qword[rbp - 56], rsi
        xor esi, esi
        cmp r15b, 7
        setae sil
        mov r12, r8
        mov r14d, r9d
        mov dword[rbp - 44], edx
        mov ebx, r10d
        call attacked
        mov r10d, ebx
        mov edx, dword[rbp - 44]
        mov r9d, r14d
        mov r8, r12
        mov rsi, qword[rbp - 56]
        mov ebx, eax
        xor ebx, 1
cmm_LBB4_21:
        mov byte[rsi + r13], r15b
        mov byte[r8 + r13], r9b
        test r10b, r10b
        je cmm_LBB4_23
        cmp r15b, 7
        push 1
        pop rax
        push 7
        pop rcx
        cmovae ecx, eax
        mov eax, edx
        mov byte[rax + r13], cl
cmm_LBB4_23:
        mov eax, ebx
        add rsp, 24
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
        mov rcx, 288796650493903364
        mov qword[board], rcx
        xor ecx, ecx
cmm_LBB5_4:
        cmp rcx, 8
        je cmm_LBB5_5
        mov byte[rcx + rax + 8], 1
        inc rcx
        jmp cmm_LBB5_4
cmm_LBB5_5:
        xor ecx, ecx
cmm_LBB5_6:
        cmp rcx, 8
        je cmm_LBB5_8
        mov byte[rcx + rax + 48], 7
        inc rcx
        jmp cmm_LBB5_6
cmm_LBB5_8:
        mov rax, 722837687522363402
        and dword[sel], 0
        mov qword[board+56], rax
        or dword[held], -1
        mov dword[turn], 1
        or dword[ep], -1
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 35
        pop rbx
        xor r12d, r12d
        xor r14d, r14d
cmm_LBB6_1:
        cmp r14, 8
        je cmm_LBB6_8
        imul r15d, r14d, 36
        lea eax, [r15 + 12]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], r14
        mov qword[rbp - 64], r12
        xor r13d, r13d
cmm_LBB6_3:
        cmp r13, 288
        je cmm_LBB6_7
        test r14b, 1
        mov r8d, 11896931
        mov eax, 15784373
        cmove r8d, eax
        mov eax, dword[sel]
        cmp r12, rax
        mov eax, 13684800
        cmove r8d, eax
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        call DrawBar
        lea rax, [board]
        mov al, byte[r12 + rax]
        test al, al
        je cmm_LBB6_6
        mov ecx, eax
        or cl, 80
        lea esi, [rax + 105]
        cmp al, 7
        mov edx, 16777215
        mov eax, 0
        cmovb edx, eax
        movzx eax, cl
        movzx ecx, sil
        cmovb ecx, eax
        mov byte[rbp - 42], cl
        mov byte[rbp - 41], 0
        lea edi, [r13 + 12]
        mov esi, dword[rbp - 48]
        lea rcx, [rbp - 42]
        call WriteText
cmm_LBB6_6:
        add r13, 36
        inc r12
        inc r14
        jmp cmm_LBB6_3
cmm_LBB6_7:
        mov r14, qword[rbp - 56]
        inc r14
        mov r12, qword[rbp - 64]
        add r12, 8
        jmp cmm_LBB6_1
cmm_LBB6_8:
        lea rcx, [cmm_L_str]
        push 8
        pop rdi
        mov esi, 300
        mov edx, 16777215
        call WriteText
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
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
cmm_LBB7_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB7_5
        jmp cmm_LBB7_2
cmm_LBB7_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB7_2:
        cmp r11, rdx
        jl cmm_LBB7_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB7_1
cmm_LBB7_5:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
        ret
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB8_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB8_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB8_12
        cmp r12d, eax
        jge cmm_LBB8_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB8_5:
        cmp rdx, 9
        je cmm_LBB8_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB8_7:
        cmp r14d, 6
        je cmm_LBB8_8
        bt r15d, r14d
        jae cmm_LBB8_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB8_11:
        inc r14d
        jmp cmm_LBB8_7
cmm_LBB8_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB8_5
cmm_LBB8_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB8_2
cmm_LBB8_12:
        add rsp, 40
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
        lea rdx, [cmm_L_str_1]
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
        jne cmm_LBB9_44
        push 15
        pop rbx
        push -1
        pop r14
        push 8
        pop r12
        push 3
        pop r15
cmm_LBB9_2:
        call draw
cmm_LBB9_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB9_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB9_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB9_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB9_44
        mov r13, rax
        test r13b, 16
        jne cmm_LBB9_44
        bt r13d, 11
        jb cmm_LBB9_2
        test r13b, 2
        je cmm_LBB9_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB9_12:
        test r13b, 1
        je cmm_LBB9_3
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edi, cl
        cmp edi, 1
        je cmm_LBB9_44
        mov esi, dword[sel]
        mov eax, esi
        cdq
        idiv r12d
        lea edx, [8*rax]
        mov r8d, esi
        sub r8d, edx
        cmp edi, 75
        sete dl
        test r8d, r8d
        setne r9b
        and r9b, dl
        movzx edx, r9b
        sub r8d, edx
        cmp edi, 77
        sete dl
        cmp r8d, 7
        setl r9b
        and r9b, dl
        movzx edx, r9b
        add edx, r8d
        cmp edi, 72
        sete r8b
        add esi, -8
        cmp esi, -15
        setb sil
        and sil, r8b
        movzx esi, sil
        sub eax, esi
        cmp edi, 80
        sete sil
        cmp eax, 7
        setl dil
        and dil, sil
        movzx esi, dil
        add esi, eax
        lea esi, [rdx + 8*rsi]
        mov dword[sel], esi
        cmp cl, 57
        je cmm_LBB9_17
        movzx eax, cl
        cmp eax, 19
        jne cmm_LBB9_2
        call reset_board
        jmp cmm_LBB9_2
cmm_LBB9_4:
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
        jmp cmm_LBB9_2
cmm_LBB9_17:
        mov edi, dword[held]
        test edi, edi
        js cmm_LBB9_18
        call legal_move
        test eax, eax
        je cmm_LBB9_2
        movsxd rcx, dword[held]
        lea rax, [board]
        movzx r8d, byte[rcx + rax]
        mov byte[rcx + rax], 0
        cmp r8d, 7
        je cmm_LBB9_24
        cmp r8d, 1
        jne cmm_LBB9_29
cmm_LBB9_24:
        mov esi, dword[sel]
        mov eax, ecx
        cdq
        idiv r12d
        mov edi, eax
        cmp esi, dword[ep]
        jne cmm_LBB9_26
        movsxd r9, edi
        mov eax, esi
        cdq
        idiv r12d
        movsxd rax, edx
        lea rax, [rax + 8*r9]
        lea rdx, [board]
        mov byte[rdx + rax], 0
cmm_LBB9_26:
        or dword[ep], -1
        mov eax, esi
        cdq
        push -8
        pop r9
        idiv r9d
        add eax, edi
        cmp eax, 2
        je cmm_LBB9_28
        cmp eax, -2
        jne cmm_LBB9_30
cmm_LBB9_28:
        lea eax, [rsi + rcx]
        cdq
        push 2
        pop rdi
        idiv edi
        mov dword[ep], eax
        jmp cmm_LBB9_30
cmm_LBB9_18:
        movsxd rax, esi
        lea rcx, [board]
        mov al, byte[rax + rcx]
        test al, al
        je cmm_LBB9_2
        cmp al, 7
        setb al
        cmp dword[turn], 0
        sete cl
        cmp al, cl
        je cmm_LBB9_2
        mov dword[held], esi
        jmp cmm_LBB9_2
cmm_LBB9_29:
        or dword[ep], -1
        mov esi, dword[sel]
cmm_LBB9_30:
        movsxd rax, esi
        lea rdx, [board]
        mov byte[rax + rdx], r8b
        lea rdx, [moved]
        mov byte[rax + rdx], 1
        cmp r8d, 12
        je cmm_LBB9_37
        cmp r8d, 6
        je cmm_LBB9_37
        cmp r8d, 7
        je cmm_LBB9_35
        cmp r8d, 1
        jne cmm_LBB9_43
        add esi, 7
        cmp esi, 15
        jb cmm_LBB9_36
        jmp cmm_LBB9_43
cmm_LBB9_37:
        mov eax, esi
        cdq
        idiv r12d
        mov edi, edx
        mov eax, ecx
        cdq
        idiv r12d
        mov esi, eax
        lea edi, [rdi + 8*rsi]
        sub edi, ecx
        cmp edi, 2
        jne cmm_LBB9_39
        cmp r8b, 7
        push 10
        pop r9
        push 4
        pop rax
        cmovb r9d, eax
        mov eax, ecx
        cdq
        idiv r12d
        shl eax, 3
        cdqe
        lea rcx, [board]
        mov byte[rax + rcx + 5], r9b
        lea rdx, [moved]
        mov byte[rax + rdx + 5], 1
        mov byte[rax + rcx + 7], 0
cmm_LBB9_39:
        cmp r8d, 12
        je cmm_LBB9_41
        cmp r8d, 6
        jne cmm_LBB9_43
cmm_LBB9_41:
        cmp edi, -2
        jne cmm_LBB9_43
        cmp r8b, 7
        push 10
        pop rax
        push 4
        pop rcx
        cmovb eax, ecx
        movsxd rcx, esi
        lea rdx, [8*rcx]
        movsxd rdx, edx
        lea rsi, [board]
        mov byte[rdx + rsi + 3], al
        lea rax, [moved]
        mov byte[rdx + rax + 3], 1
        mov byte[rsi + 8*rcx], 0
        jmp cmm_LBB9_43
cmm_LBB9_35:
        and esi, -8
        cmp esi, 56
        jne cmm_LBB9_43
cmm_LBB9_36:
        cmp r8b, 7
        push 11
        pop rcx
        push 5
        pop rdx
        cmovb ecx, edx
        lea rdx, [board]
        mov byte[rax + rdx], cl
cmm_LBB9_43:
        or dword[held], -1
        xor eax, eax
        cmp dword[turn], 0
        sete al
        mov dword[turn], eax
        jmp cmm_LBB9_2
cmm_LBB9_44:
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
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,32,83,112,97,99,101,32,112,105,99,107,47,112,108,97,99,101,32,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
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
cmm_dirty:
        rb 1
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
