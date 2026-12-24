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
legal_move:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        mov ecx, esi
        movsxd rax, edi
        lea rdx, [board]
        movzx ebx, byte[rax + rdx]
        push 8
        pop r13
        mov qword[rbp - 72], rax
        cdq
        idiv r13d
        mov r8d, edx
        mov r11d, eax
        mov eax, esi
        cdq
        idiv r13d
        mov r10d, eax
        lea esi, [rbx - 6]
        cmp ebx, 7
        cmovb esi, ebx
        mov r9d, edx
        sub r9d, r8d
        mov r15d, eax
        sub r15d, r11d
        mov r14d, r8d
        sub r14d, edx
        cmovl r14d, r9d
        mov r12d, r11d
        sub r12d, eax
        cmovl r12d, r15d
        xor eax, eax
        test ebx, ebx
        je cmm_LBB2_1
        mov dword[rbp - 52], edi
        mov dword[rbp - 44], r8d
        cmp bl, 7
        setb dil
        cmp dword[turn], 0
        sete r8b
        cmp dil, r8b
        je cmm_LBB2_1
        mov qword[rbp - 64], r11
        movsxd rdi, ecx
        lea r8, [board]
        mov dil, byte[rdi + r8]
        cmp bl, 7
        setb r11b
        test dil, dil
        setne r8b
        mov byte[rbp - 45], dil
        cmp dil, 7
        setae dil
        cmp dword[rbp - 52], ecx
        je cmm_LBB2_1
        xor r11b, dil
        and r8b, r11b
        jne cmm_LBB2_1
        cmp esi, 5
        je cmm_LBB2_28
        cmp esi, 2
        mov r11, qword[rbp - 64]
        je cmm_LBB2_24
        mov r8d, edx
        cmp esi, 3
        je cmm_LBB2_25
        cmp esi, 4
        je cmm_LBB2_27
        cmp esi, 1
        jne cmm_LBB2_34
        mov r9b, byte[rbp - 45]
        test r9b, r9b
        setne al
        xor edx, edx
        cmp bl, 7
        setae dl
        lea edx, [2*rdx - 1]
        cmp r8d, dword[rbp - 44]
        setne sil
        or sil, al
        push 1
        pop rax
        jne cmm_LBB2_12
        cmp r15d, edx
        je cmm_LBB2_43
cmm_LBB2_12:
        lea edi, [rdx + rdx]
        cmp r15d, edi
        setne dil
        or sil, dil
        je cmm_LBB2_13
        cmp r14d, 1
        sete sil
        jne cmm_LBB2_19
        test r9b, r9b
        je cmm_LBB2_19
        cmp r15d, edx
        jne cmm_LBB2_19
        jmp cmm_LBB2_43
cmm_LBB2_24:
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
        jmp cmm_LBB2_42
cmm_LBB2_27:
        cmp r8d, dword[rbp - 44]
        setne cl
        cmp r10d, r11d
        setne dl
        mov eax, 0
        test cl, dl
        je cmm_LBB2_26
        jmp cmm_LBB2_43
cmm_LBB2_25:
        mov eax, 0
        cmp r14d, r12d
        jne cmm_LBB2_43
cmm_LBB2_26:
        mov edi, dword[rbp - 44]
        mov esi, r11d
        mov edx, r8d
        jmp cmm_LBB2_32
cmm_LBB2_34:
        xor esi, 6
        xor r10d, r11d
        or r10d, esi
        mov ecx, r14d
        xor ecx, 2
        or ecx, r10d
        jne cmm_LBB2_41
        lea rcx, [moved]
        mov rsi, qword[rbp - 72]
        cmp byte[rsi + rcx], 0
        je cmm_LBB2_36
cmm_LBB2_41:
        cmp r14d, 2
        setb al
        cmp r12d, 2
        setb cl
        and cl, al
cmm_LBB2_42:
        movzx eax, cl
        jmp cmm_LBB2_43
cmm_LBB2_28:
        mov rsi, qword[rbp - 64]
        cmp r10d, esi
        je cmm_LBB2_31
        cmp edx, dword[rbp - 44]
        je cmm_LBB2_31
        mov eax, 0
        cmp r14d, r12d
        jne cmm_LBB2_43
cmm_LBB2_31:
        mov edi, dword[rbp - 44]
cmm_LBB2_32:
        mov ecx, r10d
cmm_LBB2_33:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp clear_path
cmm_LBB2_13:
        mov edi, dword[rbp - 52]
        and edi, -8
        cmp bl, 7
        push 48
        pop rsi
        cmovb r13d, esi
        cmp edi, r13d
        jne cmm_LBB2_15
        lea esi, [rdx + r11]
        movsxd rsi, esi
        movsxd rdi, dword[rbp - 44]
        lea rsi, [rdi + 8*rsi]
        lea rdi, [board]
        cmp byte[rdi + rsi], 0
        je cmm_LBB2_43
cmm_LBB2_15:
        cmp r14d, 1
        sete sil
cmm_LBB2_19:
        test sil, sil
        je cmm_LBB2_1
        test r9b, r9b
        jne cmm_LBB2_1
        cmp r15d, edx
        jne cmm_LBB2_1
        mov eax, 0
        cmp ecx, dword[ep]
        jne cmm_LBB2_43
        cmp bl, 7
        movsxd rax, r11d
        movsxd rcx, r8d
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
        jmp cmm_LBB2_43
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_43:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_36:
        cmp bl, 7
        setb sil
        mov edi, dword[rbp - 52]
        and edi, -8
        cmp edi, 56
        sete dil
        test dil, sil
        jne cmm_LBB2_38
        cmp bl, 7
        setb sil
        mov edi, dword[rbp - 52]
        add edi, -8
        cmp edi, -15
        setb dil
        or dil, sil
        jne cmm_LBB2_41
cmm_LBB2_38:
        test r9d, r9d
        push 3
        pop rsi
        push -4
        pop r9
        cmovg r9, rsi
        add r9, qword[rbp - 72]
        cmp bl, 7
        lea rsi, [board]
        movzx esi, byte[rsi + r9]
        push 4
        pop rdi
        push 10
        pop r8
        cmovb r8d, edi
        cmp r8d, esi
        jne cmm_LBB2_43
        cmp byte[rcx + r9], 0
        mov eax, 0
        jne cmm_LBB2_43
        mov edi, dword[rbp - 44]
        mov esi, r11d
        mov ecx, r11d
        jmp cmm_LBB2_33
reset_board:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rax, [board]
        lea rdx, [moved]
        xor esi, esi
cmm_LBB3_1:
        cmp rsi, 64
        je cmm_LBB3_3
        mov byte[rsi + rax], cl
        mov byte[rsi + rdx], cl
        inc rsi
        jmp cmm_LBB3_1
cmm_LBB3_3:
        mov rcx, 288796650493903364
        mov qword[board], rcx
        xor ecx, ecx
cmm_LBB3_4:
        cmp rcx, 8
        je cmm_LBB3_5
        mov byte[rcx + rax + 8], 1
        inc rcx
        jmp cmm_LBB3_4
cmm_LBB3_5:
        xor ecx, ecx
cmm_LBB3_6:
        cmp rcx, 8
        je cmm_LBB3_8
        mov byte[rcx + rax + 48], 7
        inc rcx
        jmp cmm_LBB3_6
cmm_LBB3_8:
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
cmm_LBB4_1:
        cmp r14, 8
        je cmm_LBB4_8
        imul r15d, r14d, 36
        lea eax, [r15 + 12]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], r14
        mov qword[rbp - 64], r12
        xor r13d, r13d
cmm_LBB4_3:
        cmp r13, 288
        je cmm_LBB4_7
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
        je cmm_LBB4_6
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
cmm_LBB4_6:
        add r13, 36
        inc r12
        inc r14
        jmp cmm_LBB4_3
cmm_LBB4_7:
        mov r14, qword[rbp - 56]
        inc r14
        mov r12, qword[rbp - 64]
        add r12, 8
        jmp cmm_LBB4_1
cmm_LBB4_8:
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
cmm_LBB5_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB5_5
        jmp cmm_LBB5_2
cmm_LBB5_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB5_2:
        cmp r11, rdx
        jl cmm_LBB5_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB5_1
cmm_LBB5_5:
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
        jne cmm_LBB6_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB6_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB6_12
        cmp r12d, eax
        jge cmm_LBB6_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB6_5:
        cmp rdx, 9
        je cmm_LBB6_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB6_7:
        cmp r14d, 6
        je cmm_LBB6_8
        bt r15d, r14d
        jae cmm_LBB6_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB6_11:
        inc r14d
        jmp cmm_LBB6_7
cmm_LBB6_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB6_5
cmm_LBB6_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB6_2
cmm_LBB6_12:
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
        jne cmm_LBB7_44
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
cmm_LBB7_2:
        call draw
cmm_LBB7_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB7_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB7_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB7_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_44
        mov r12, rax
        test r12b, 16
        jne cmm_LBB7_44
        bt r12d, 11
        jb cmm_LBB7_2
        test r12b, 2
        je cmm_LBB7_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB7_12:
        test r12b, 1
        je cmm_LBB7_3
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edi, cl
        cmp edi, 1
        je cmm_LBB7_44
        mov esi, dword[sel]
        mov eax, esi
        cdq
        push 8
        pop r8
        idiv r8d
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
        lea r12d, [rdx + 8*rsi]
        mov dword[sel], r12d
        cmp cl, 57
        je cmm_LBB7_17
        movzx eax, cl
        cmp eax, 19
        jne cmm_LBB7_2
        call reset_board
        jmp cmm_LBB7_2
cmm_LBB7_4:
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
        jmp cmm_LBB7_2
cmm_LBB7_17:
        mov r13d, dword[held]
        movsxd rcx, r12d
        test r13d, r13d
        js cmm_LBB7_18
        mov qword[rbp - 48], rcx
        mov edi, r13d
        mov esi, r12d
        call legal_move
        test eax, eax
        je cmm_LBB7_2
        lea rax, [board]
        movzx ecx, byte[r13 + rax]
        mov byte[r13 + rax], 0
        cmp ecx, 7
        je cmm_LBB7_24
        push -1
        pop rax
        cmp ecx, 1
        jne cmm_LBB7_29
cmm_LBB7_24:
        cmp r12d, dword[ep]
        jne cmm_LBB7_26
        mov esi, r13d
        and esi, 2147483640
        mov eax, r12d
        cdq
        push 8
        pop rdi
        idiv edi
        movsxd rax, edx
        add rax, rsi
        lea rdx, [board]
        mov byte[rdx + rax], 0
cmm_LBB7_26:
        or dword[ep], -1
        mov esi, r13d
        shr esi, 3
        mov eax, r12d
        cdq
        push -8
        pop rdi
        idiv edi
        add eax, esi
        cmp eax, 2
        je cmm_LBB7_28
        cmp eax, -2
        jne cmm_LBB7_30
cmm_LBB7_28:
        lea eax, [r12 + r13]
        cdq
        push 2
        pop rsi
        idiv esi
cmm_LBB7_29:
        mov dword[ep], eax
cmm_LBB7_30:
        lea rax, [board]
        mov rdx, qword[rbp - 48]
        mov byte[rdx + rax], cl
        lea rax, [moved]
        mov byte[rdx + rax], 1
        cmp ecx, 12
        je cmm_LBB7_37
        cmp ecx, 6
        je cmm_LBB7_37
        cmp ecx, 7
        je cmm_LBB7_35
        cmp ecx, 1
        jne cmm_LBB7_43
        add r12d, 7
        cmp r12d, 15
        jb cmm_LBB7_36
        jmp cmm_LBB7_43
cmm_LBB7_18:
        lea rax, [board]
        mov al, byte[rcx + rax]
        test al, al
        je cmm_LBB7_2
        cmp al, 7
        setb al
        cmp dword[turn], 0
        sete cl
        cmp al, cl
        je cmm_LBB7_2
        mov dword[held], r12d
        jmp cmm_LBB7_2
cmm_LBB7_37:
        mov eax, r12d
        cdq
        push 8
        pop rsi
        idiv esi
        mov eax, r13d
        and eax, 7
        sub edx, eax
        cmp edx, 2
        jne cmm_LBB7_39
        cmp cl, 7
        push 10
        pop rax
        push 4
        pop rsi
        cmovb eax, esi
        mov esi, r13d
        and esi, 2147483640
        lea rdi, [board]
        mov byte[rsi + rdi + 5], al
        lea rax, [moved]
        mov byte[rsi + rax + 5], 1
        mov rax, r13
        or rax, 7
        mov byte[rax + rdi], 0
cmm_LBB7_39:
        cmp ecx, 12
        je cmm_LBB7_41
        cmp ecx, 6
        jne cmm_LBB7_43
cmm_LBB7_41:
        cmp edx, -2
        jne cmm_LBB7_43
        cmp cl, 7
        push 10
        pop rax
        push 4
        pop rcx
        cmovb eax, ecx
        and r13d, 2147483640
        lea rcx, [board]
        mov byte[r13 + rcx + 3], al
        lea rax, [moved]
        mov byte[r13 + rax + 3], 1
        mov byte[r13 + rcx], 0
        jmp cmm_LBB7_43
cmm_LBB7_35:
        and r12d, -8
        cmp r12d, 56
        jne cmm_LBB7_43
cmm_LBB7_36:
        cmp cl, 7
        push 11
        pop rax
        push 5
        pop rcx
        cmovb eax, ecx
        lea rcx, [board]
        mov byte[rdx + rcx], al
cmm_LBB7_43:
        or dword[held], -1
        xor eax, eax
        cmp dword[turn], 0
        sete al
        mov dword[turn], eax
        jmp cmm_LBB7_2
cmm_LBB7_44:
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
