; Generated native x86-64 assembly.
resize_board:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        movsxd rax, edi
        lea rcx, [DIFFICULTY_LEV_PARAMS]
        mov r15d, dword[rcx + 4*rax]
        imul r12d, r15d, 21
        lea r13d, [r12 + 35]
        cmp dword[BLOCKS_NUM], 0
        je cmm_LBB0_1
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx ecx, ax
        shr eax, 16
        add eax, -24
        mov edx, 1024
        sub edx, r12d
        cmp ecx, edx
        cmovb edx, ecx
        mov ecx, 681
        sub ecx, r12d
        cmp eax, ecx
        cmovb ecx, eax
        shl ecx, 16
        or ecx, edx
        jmp cmm_LBB0_3
cmm_LBB0_1:
        mov ecx, 11534636
cmm_LBB0_3:
        mov eax, r13d
        shl eax, 16
        or eax, r12d
        movsxd rdx, eax
        xor r14d, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB0_5
        mov dword[frame_w], r12d
        mov dword[frame_h], r13d
        mov dword[DIFFICULTY_LEVEL], ebx
        mov dword[BLOCKS_NUM], r15d
        push 1
        pop r14
cmm_LBB0_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_game:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rbx, [blocks_matrix]
        xor r14d, r14d
        push 5
        pop r15
cmm_LBB1_1:
        mov eax, dword[BLOCKS_NUM]
        imul eax, eax
        cmp r14, rax
        jae cmm_LBB1_6
        cmp byte[cmm_seeded], 1
        jne cmm_LBB1_4
        mov ecx, dword[__generator]
        jmp cmm_LBB1_5
cmm_LBB1_4:
        call cmm_ticks
        mov rcx, rax
        mov dword[__generator], ecx
        mov byte[cmm_seeded], 1
cmm_LBB1_5:
        rdtsc
        shl rdx, 32
        or rdx, rax
        shr rdx, 32
        xor eax, edx
        rol ecx, 29
        not eax
        xor ecx, -559038737
        add ecx, eax
        mov dword[__generator], ecx
        add eax, ecx
        xor edx, edx
        div r15d
        mov dword[rbx], edx
        inc r14
        add rbx, 4
        jmp cmm_LBB1_1
cmm_LBB1_6:
        push 3
        pop rdi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp DeleteButton
DeleteButton:
        push rbp
        mov rbp, rsp
        mov eax, dword[cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [cmm_buttons]
        xor esi, esi
cmm_LBB2_1:
        cmp rax, rcx
        je cmm_LBB2_5
        mov r8d, dword[rcx + rdx + 16]
        xor r8d, edi
        test r8d, 16777215
        je cmm_LBB2_4
        lea r8, [rdx + rcx]
        mov r9d, esi
        inc esi
        imul r9, r9, 20
        mov r10d, dword[r8 + 16]
        mov dword[r9 + rdx + 16], r10d
        mov r10, qword[r8]
        mov r8, qword[r8 + 8]
        mov qword[r9 + rdx + 8], r8
        mov qword[r9 + rdx], r10
cmm_LBB2_4:
        add rcx, 20
        jmp cmm_LBB2_1
cmm_LBB2_5:
        mov dword[cmm_count], esi
        pop rbp
        ret
move_blocks:
        movsxd rcx, edi
        lea rax, [blocks_matrix]
        mov r10d, dword[rax + 4*rcx]
        cmp r10d, 6
        je cmm_LBB3_45
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 72], rcx
        mov dword[rax + 4*rcx], 7
        mov esi, dword[BLOCKS_NUM]
        lea ecx, [rsi - 1]
        mov dword[rbp - 52], ecx
        movsxd r11, ecx
        movsxd rdx, esi
        xor r13d, r13d
        test edx, edx
        mov edi, 0
        mov rcx, rsi
        cmovg edi, esi
        mov qword[rbp - 64], rdi
        lea rdi, [4*rdx]
        push 1
        pop rsi
        mov r14d, esi
        xor r15d, r15d
cmm_LBB3_2:
        cmp r13, qword[rbp - 64]
        jne cmm_LBB3_3
        xor r13d, r13d
        test r15d, r15d
        mov r15d, 0
        jne cmm_LBB3_2
        jmp cmm_LBB3_18
cmm_LBB3_3:
        mov r8, rdi
        imul r8, r13
        add r8, rax
        lea r9, [r13 + 1]
        mov rbx, rdi
        mov qword[rbp - 80], r9
        imul rbx, r9
        mov qword[rbp - 48], rbx
        lea r12, [r13 - 1]
        imul r12, rdi
        xor ebx, ebx
cmm_LBB3_4:
        cmp rcx, rbx
        je cmm_LBB3_16
        cmp dword[r8 + 4*rbx], r10d
        jne cmm_LBB3_15
        test rbx, rbx
        je cmm_LBB3_8
        cmp dword[r8 + 4*rbx - 4], 7
        je cmm_LBB3_14
cmm_LBB3_8:
        test r13, r13
        je cmm_LBB3_10
        lea r9, [r12 + 4*rbx]
        cmp dword[rax + r9], 7
        je cmm_LBB3_14
cmm_LBB3_10:
        cmp rbx, r11
        jge cmm_LBB3_12
        cmp dword[r8 + 4*rbx + 4], 7
        je cmm_LBB3_14
cmm_LBB3_12:
        cmp r13, r11
        jge cmm_LBB3_15
        mov r9, qword[rbp - 48]
        lea r9, [r9 + 4*rbx]
        cmp dword[rax + r9], 7
        jne cmm_LBB3_15
cmm_LBB3_14:
        mov dword[r8 + 4*rbx], 7
        inc r14d
        mov r15d, esi
cmm_LBB3_15:
        inc rbx
        jmp cmm_LBB3_4
cmm_LBB3_16:
        mov r13, qword[rbp - 80]
        jmp cmm_LBB3_2
cmm_LBB3_18:
        cmp r14d, 1
        jne cmm_LBB3_19
        lea rax, [blocks_matrix]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], r10d
cmm_LBB3_44:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB3_45:
        ret
cmm_LBB3_19:
        xor r9d, r9d
        push 1
        pop r8
        mov rsi, rcx
        mov r10d, esi
cmm_LBB3_20:
        cmp r10d, 2
        jl cmm_LBB3_28
        lea r11d, [r10 - 1]
        mov ebx, r11d
        imul ebx, esi
        dec ebx
        add r10d, -2
        imul r10d, esi
        dec r10d
        mov r14, rdx
cmm_LBB3_22:
        test r14, r14
        jle cmm_LBB3_23
        lea r15d, [rbx + r14]
        movsxd r15, r15d
        cmp dword[rax + 4*r15], 7
        jne cmm_LBB3_25
        lea r12d, [r10 + r14]
        movsxd r12, r12d
        mov r13d, dword[rax + 4*r12]
        cmp r13d, 7
        jne cmm_LBB3_27
cmm_LBB3_25:
        dec r14
        jmp cmm_LBB3_22
cmm_LBB3_27:
        mov dword[rax + 4*r15], r13d
        mov dword[rax + 4*r12], 7
        dec r14
        mov r9d, r8d
        jmp cmm_LBB3_22
cmm_LBB3_28:
        mov r10d, esi
        test r9d, r9d
        mov r9d, 0
        jne cmm_LBB3_20
        jmp cmm_LBB3_29
cmm_LBB3_23:
        mov r10d, r11d
        mov rsi, rcx
        jmp cmm_LBB3_20
cmm_LBB3_29:
        mov r8d, esi
        imul r8d, r8d
        shl r8, 2
        xor r9d, r9d
cmm_LBB3_30:
        cmp r8, r9
        je cmm_LBB3_31
        cmp dword[r9 + rax], 7
        jne cmm_LBB3_39
        mov dword[r9 + rax], 6
cmm_LBB3_39:
        add r9, 4
        jmp cmm_LBB3_30
cmm_LBB3_31:
        mov ecx, dword[rbp - 52]
        mov r9d, ecx
        imul ecx, esi
        movsxd r10, ecx
        shl rdx, 32
cmm_LBB3_32:
        test esi, esi
        jle cmm_LBB3_44
        mov qword[rbp - 48], rsi
        mov r11, rax
        mov r8, 4294967296
        xor r14d, r14d
cmm_LBB3_34:
        cmp r14, r9
        je cmm_LBB3_42
        lea r15, [r14 + r10]
        cmp dword[rax + 4*r15], 6
        mov r15, r11
        mov rbx, r8
        mov r13, qword[rbp - 64]
        jne cmm_LBB3_36
cmm_LBB3_40:
        sub r13, 1
        jb cmm_LBB3_36
        mov r12, rbx
        sar r12, 30
        mov esi, dword[r15]
        mov ecx, dword[r12 + rax]
        mov dword[r15], ecx
        mov dword[r12 + rax], esi
        add rbx, rdx
        add r15, rdi
        jmp cmm_LBB3_40
cmm_LBB3_36:
        inc r14
        mov rcx, 4294967296
        add r8, rcx
        add r11, 4
        jmp cmm_LBB3_34
cmm_LBB3_42:
        mov rsi, qword[rbp - 48]
        dec esi
        jmp cmm_LBB3_32
check_for_end:
        cmp dword[BLOCKS_LEFT], 0
        je cmm_LBB4_1
        push rbp
        mov rbp, rsp
        push rbx
        mov ecx, dword[BLOCKS_NUM]
        movsxd rdx, ecx
        lea rsi, [rdx - 1]
        xor edi, edi
        test edx, edx
        mov r8d, 0
        cmovg r8d, edx
        lea rax, [blocks_matrix]
        lea r9, [rax + 4*rdx]
        shl rdx, 2
        lea r10, [blocks_matrix+4]
        push 2
        pop rax
cmm_LBB4_4:
        cmp rdi, r8
        je cmm_LBB4_11
        xor r11d, r11d
cmm_LBB4_6:
        cmp rcx, r11
        je cmm_LBB4_15
        mov ebx, dword[r10 + 4*r11 - 4]
        cmp ebx, 6
        je cmm_LBB4_14
        cmp r11, rsi
        jge cmm_LBB4_12
        cmp dword[r10 + 4*r11], ebx
        je cmm_LBB4_10
cmm_LBB4_12:
        cmp rdi, rsi
        jge cmm_LBB4_14
        cmp dword[r9 + 4*r11], ebx
        je cmm_LBB4_10
cmm_LBB4_14:
        inc r11
        jmp cmm_LBB4_6
cmm_LBB4_15:
        inc rdi
        add r10, rdx
        add r9, rdx
        jmp cmm_LBB4_4
cmm_LBB4_10:
        xor eax, eax
cmm_LBB4_11:
        pop rbx
        pop rbp
        ret
cmm_LBB4_1:
        push 1
        pop rax
        ret
draw_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 64], 0
        mov eax, dword[BLOCKS_NUM]
        lea r8, [blocks_matrix]
        lea r12, [frame]
        mov dword[rbp - 48], 0
        xor ebx, ebx
cmm_LBB5_1:
        cmp ebx, eax
        jge cmm_LBB5_17
        imul ecx, ebx, 21
        mov dword[rbp - 44], ecx
        xor r14d, r14d
        mov qword[rbp - 72], 0
        xor ecx, ecx
cmm_LBB5_3:
        cmp ecx, eax
        jge cmm_LBB5_16
        mov dword[rbp - 52], r14d
        mov r14d, ebx
        imul eax, ebx
        add eax, ecx
        mov dword[rbp - 76], ecx
        imul r15d, ecx, 21
        movsxd r13, eax
        cmp dword[r8 + 4*r13], 6
        mov rbx, r8
        jne cmm_LBB5_6
        mov edi, r15d
        mov esi, dword[rbp - 44]
        push 21
        pop rcx
        mov edx, ecx
        mov r8d, 11711679
        call DrawBar
        mov r8, rbx
        mov ebx, r14d
        mov r14d, dword[rbp - 52]
        jmp cmm_LBB5_11
cmm_LBB5_6:
        lea r8d, [r13 + 100]
        mov edi, r15d
        mov esi, dword[rbp - 44]
        push 21
        pop rcx
        mov edx, ecx
        call DefineHiddenButton
        movsxd rax, dword[rbx + 4*r13]
        imul rax, rax, 1323
        lea rcx, [block]
        add rax, rcx
        mov r8, rbx
        mov ebx, r14d
        mov r14d, dword[rbp - 52]
        je cmm_LBB5_11
        mov ecx, dword[frame_w]
        cmp r15d, ecx
        setl sil
        mov edx, dword[frame_h]
        cmp dword[rbp - 44], edx
        setl dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB5_11
        mov rsi, qword[rbp - 72]
        add esi, ecx
        add edx, dword[rbp - 48]
        push 21
        pop rdi
        cmp edx, edi
        cmovge edx, edi
        cmp esi, edi
        cmovge esi, edi
        lea rsi, [rsi + 2*rsi]
        mov rdi, qword[rbp - 64]
        imul edi, ecx
        add edi, r14d
        xor r8d, r8d
cmm_LBB5_9:
        cmp r8, rdx
        je cmm_LBB5_10
        imul r9, r8, 63
        add r9, rax
        add r9, 2
        mov r10d, edi
        xor r11d, r11d
cmm_LBB5_13:
        cmp rsi, r11
        je cmm_LBB5_14
        movzx r15d, word[r9 + r11 - 2]
        movzx r13d, byte[r9 + r11]
        shl r13d, 16
        or r13d, r15d
        mov r15d, r10d
        mov dword[r12 + 4*r15], r13d
        add r11, 3
        inc r10d
        jmp cmm_LBB5_13
cmm_LBB5_14:
        inc r8
        add edi, ecx
        jmp cmm_LBB5_9
cmm_LBB5_10:
        mov byte[cmm_dirty], 1
        lea r8, [blocks_matrix]
cmm_LBB5_11:
        mov ecx, dword[rbp - 76]
        inc ecx
        mov rax, qword[rbp - 72]
        add eax, -21
        mov qword[rbp - 72], rax
        mov eax, dword[BLOCKS_NUM]
        add r14d, 21
        jmp cmm_LBB5_3
cmm_LBB5_16:
        inc ebx
        add dword[rbp - 48], -21
        mov rcx, qword[rbp - 64]
        add ecx, 21
        mov qword[rbp - 64], rcx
        jmp cmm_LBB5_1
cmm_LBB5_17:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB6_4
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
cmm_LBB6_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB6_6
        jmp cmm_LBB6_3
cmm_LBB6_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB6_6:
        cmp r11, rdx
        jl cmm_LBB6_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB6_2
cmm_LBB6_3:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB6_4:
        ret
DefineHiddenButton:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edi, r8d
        or edi, 1073741824
        test r8d, r8d
        js cmm_LBB7_12
        test edx, edx
        setle r8b
        test ecx, ecx
        setle r9b
        or r9b, r8b
        jne cmm_LBB7_11
        mov r8d, dword[cmm_count]
        lea r10, [cmm_buttons+16]
        xor r9d, r9d
cmm_LBB7_3:
        cmp r8, r9
        je cmm_LBB7_6
        cmp dword[r10], edi
        je cmm_LBB7_7
        inc r9
        add r10, 20
        jmp cmm_LBB7_3
cmm_LBB7_12:
        pop rbp
        jmp DeleteButton
cmm_LBB7_6:
        mov r9d, r8d
cmm_LBB7_7:
        cmp r9d, 512
        je cmm_LBB7_11
        cmp r9d, r8d
        jne cmm_LBB7_10
        inc r8d
        mov dword[cmm_count], r8d
cmm_LBB7_10:
        mov r8d, r9d
        imul r8, r8, 20
        lea r9, [cmm_buttons]
        mov dword[r8 + r9], eax
        mov dword[r8 + r9 + 4], esi
        mov dword[r8 + r9 + 8], edx
        mov dword[r8 + r9 + 12], ecx
        mov dword[r8 + r9 + 16], edi
cmm_LBB7_11:
        pop rbp
        ret
DrawFlatButton:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], r8d
        mov r12d, ecx
        mov r13d, edx
        mov r14d, esi
        mov ebx, edi
        lea r15d, [rbx + 3]
        mov qword[rbp - 56], r9
        mov rax, r9
cmm_LBB8_1:
        add r15d, -3
        cmp byte[rax], 0
        lea rax, [rax + 1]
        jne cmm_LBB8_1
        mov edi, ebx
        mov esi, r14d
        mov edx, r13d
        mov ecx, r12d
        mov r8d, 6710886
        call DrawBar
        lea edi, [rbx + 1]
        lea esi, [r14 + 1]
        lea edx, [r13 - 2]
        lea ecx, [r12 - 2]
        mov r8d, 15790320
        call DrawBar
        mov edi, ebx
        mov esi, r14d
        mov edx, r13d
        mov ecx, r12d
        mov r8d, dword[rbp - 44]
        call DefineHiddenButton
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        add r15d, eax
        mov eax, r12d
        cdq
        idiv ecx
        lea esi, [r14 + rax]
        add esi, -4
        mov edi, r15d
        mov rdx, qword[rbp - 56]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdx, rdx
        setne cl
        mov qword[rbp - 48], rsi
        cmp esi, dword[frame_h]
        mov r15d, edi
        setl dil
        mov eax, dword[frame_w]
        cmp r15d, eax
        setl sil
        and sil, dil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB9_12
        push 1
        pop r12
cmm_LBB9_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB9_12
        cmp r15d, eax
        jge cmm_LBB9_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB9_5:
        cmp rsi, 9
        je cmm_LBB9_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB9_7:
        cmp r14d, 6
        je cmm_LBB9_8
        bt ebx, r14d
        jae cmm_LBB9_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 1184274
        call DrawBar
cmm_LBB9_11:
        inc r14d
        jmp cmm_LBB9_7
cmm_LBB9_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB9_5
cmm_LBB9_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB9_2
cmm_LBB9_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_clicks_num:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rax, 2322296567038698834
        mov qword[rbp - 24], rax
        and dword[BLOCKS_LEFT], 0
        mov qword[rbp - 17], 32
        mov eax, dword[BLOCKS_NUM]
        mov edx, eax
        imul edx, edx
        shl rdx, 2
        xor esi, esi
        lea rdi, [blocks_matrix]
        xor ecx, ecx
cmm_LBB10_1:
        cmp rdx, rsi
        je cmm_LBB10_5
        cmp dword[rsi + rdi], 6
        je cmm_LBB10_4
        inc ecx
        mov dword[BLOCKS_LEFT], ecx
cmm_LBB10_4:
        add rsi, 4
        jmp cmm_LBB10_1
cmm_LBB10_5:
        lea r8, [rbp - 16]
        imul esi, eax, 21
        add esi, 14
        push 2
        pop rbx
        mov eax, esi
        cdq
        idiv ebx
        mov edi, eax
        add edi, 48
        push 10
        pop r9
        cmp ecx, 100
        jl cmm_LBB10_7
        push 100
        pop r10
        mov eax, ecx
        xor edx, edx
        div r10d
        add al, 48
        mov byte[rbp - 16], al
        push 1
        pop r10
        jmp cmm_LBB10_8
cmm_LBB10_7:
        xor r10d, r10d
        cmp ecx, 10
        jl cmm_LBB10_9
cmm_LBB10_8:
        mov eax, ecx
        xor edx, edx
        div r9d
        xor edx, edx
        div r9d
        or dl, 48
        mov eax, r10d
        inc r10d
        mov byte[rbp + rax - 16], dl
cmm_LBB10_9:
        mov eax, ecx
        cdq
        idiv r9d
        add dl, 48
        mov byte[rbp + r10 - 16], dl
        mov rdx, r8
        call WriteText
        call check_for_end
        test eax, eax
        je cmm_LBB10_11
        mov ecx, eax
        imul eax, dword[BLOCKS_NUM], 21
        cdq
        idiv ebx
        lea edi, [rax - 70]
        lea esi, [rax - 20]
        cmp ecx, 1
        lea rax, [cmm_L_str]
        lea r9, [rbp - 24]
        cmove r9, rax
        push 40
        pop rcx
        push 3
        pop r8
        mov edx, 140
        call DrawFlatButton
cmm_LBB10_11:
        add rsp, 24
        pop rbx
        pop rbp
        ret
draw_panel_button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], r8
        mov r12d, ecx
        mov r13d, edx
        mov r14d, esi
        mov r15d, edi
        push 20
        pop rbx
        mov ecx, ebx
        mov r8d, r12d
        call DefineHiddenButton
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        mov ecx, ebx
        mov r8d, 8947848
        call DrawBar
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r13d, -2
        push 18
        pop rcx
        mov edx, r13d
        mov r8d, 14475495
        call DrawBar
        xor edi, edi
        cmp r12d, 2
        sete dil
        xor edi, 7
        add edi, r15d
        add r14d, 6
        mov esi, r14d
        mov rdx, qword[rbp - 48]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
draw_window:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        imul ebx, dword[BLOCKS_NUM], 21
        and dword[cmm_count], 0
        push 35
        pop rcx
        xor edi, edi
        mov esi, ebx
        mov edx, ebx
        mov r8d, 15790320
        call DrawBar
        add ebx, 7
        lea r8, [cmm_L_str_1]
        push 10
        pop r14
        push 90
        pop rdx
        push 2
        pop rcx
        mov edi, r14d
        mov esi, ebx
        call draw_panel_button
        movsxd rax, dword[DIFFICULTY_LEVEL]
        lea rcx, [BOARD_SIZES]
        lea r8, [rcx + 2*rax]
        push 105
        pop rdi
        push 20
        pop rdx
        mov esi, ebx
        mov ecx, r14d
        call draw_panel_button
        call draw_field
        pop rbx
        pop r14
        pop rbp
        jmp draw_clicks_num
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdx, [cmm_L_str_2]
        push 13
        pop rdi
        push 35
        pop rsi
        push 16
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov edi, dword[DIFFICULTY_LEVEL]
        call resize_board
        test eax, eax
        jne cmm_LBB13_1
cmm_LBB13_25:
        call ExitProcess
cmm_LBB13_1:
        call new_game
        lea r14, [cmm_buttons]
        push 13
        pop r12
        push 72
        pop r13
        push 1
        pop r15
cmm_LBB13_2:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB13_3
        cmp byte[cmm_dirty], 1
        jne cmm_LBB13_6
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB13_6:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB13_25
        mov rbx, rax
        test bl, 16
        jne cmm_LBB13_25
        bt ebx, 11
        jb cmm_LBB13_28
        test bl, 2
        je cmm_LBB13_22
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB13_11
cmm_LBB13_22:
        test bl, 1
        je cmm_LBB13_2
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 60
        je cmm_LBB13_27
        cmp ecx, 1
        jne cmm_LBB13_2
        jmp cmm_LBB13_25
cmm_LBB13_3:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, r12
        mov rsi, r13
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB13_28:
        call draw_window
        jmp cmm_LBB13_2
cmm_LBB13_11:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB13_12:
        test rdx, rdx
        je cmm_LBB13_22
        mov esi, ecx
        sub esi, dword[rdx + r14 - 20]
        cmp esi, dword[rdx + r14 - 12]
        jae cmm_LBB13_15
        mov esi, eax
        sub esi, dword[rdx + r14 - 16]
        cmp esi, dword[rdx + r14 - 8]
        jb cmm_LBB13_16
cmm_LBB13_15:
        add rdx, -20
        jmp cmm_LBB13_12
cmm_LBB13_16:
        mov eax, dword[rdx + r14 - 4]
        cmp ax, 10
        je cmm_LBB13_26
        movzx ebx, ax
        cmp ebx, 1
        je cmm_LBB13_25
        mov ecx, eax
        and ecx, 65534
        cmp cx, 2
        je cmm_LBB13_27
        cmp ax, 100
        jb cmm_LBB13_28
        call check_for_end
        test eax, eax
        jne cmm_LBB13_2
        add ebx, -100
        mov edi, ebx
        call move_blocks
        jmp cmm_LBB13_28
cmm_LBB13_26:
        mov eax, dword[DIFFICULTY_LEVEL]
        inc eax
        cdq
        push 3
        pop rcx
        idiv ecx
        mov edi, edx
        call resize_board
        test eax, eax
        je cmm_LBB13_2
cmm_LBB13_27:
        call new_game
        jmp cmm_LBB13_28
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        align 16
block:
        db 226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,226,226,140,120,119,40,226,226,140,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,120,119,40,226,226,140,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,214,212,57,214,212,57,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,120,119,40,226,226,140,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,120,119,40,226,226,140,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,120,119,40,226,226,140,212,210,55,212,210,55,212,210,55,212,210,55,212,210,55,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,212,210,55,210,208,53,210,208,53,120,119,40,226,226,140,210,208,53,212,210,55,212,210,55,212,210,55,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,210,208,53,210,208,53,210,208,53,120,119,40,226,226,140,210,208,53,212,210,55,212,210,55,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,214,212,57,212,210,55,212,210,55,212,210,55,210,208,53,210,208,53,120,119,40,226,226,140,212,210,55,212,210,55,214,212,57,213,212,61,213,212,61,215,214,61,215,214,61,215,214,61,215,214,65,215,214,65,215,214,61,215,214,61,213,212,61,213,212,61,213,212,61,213,212,61,212,210,55,212,210,55,212,210,55,120,119,40,226,226,140,213,212,61,213,212,61,213,212,61,215,214,65,215,214,65,216,216,68,216,216,68,216,216,68,216,216,68,216,216,68,216,216,68,216,216,68,215,214,65,215,214,65,215,214,65,215,214,65,213,212,61,213,212,61,213,212,61,120,119,40,226,226,140,215,214,65,215,214,65,216,214,71,216,214,71,217,216,74,217,216,74,218,217,77,218,217,77,218,217,77,218,217,77,218,217,77,218,217,77,217,216,74,216,214,71,216,214,71,216,214,71,215,214,65,215,214,65,215,214,65,120,119,40,226,226,140,216,214,71,216,214,71,217,216,74,218,217,77,218,217,77,218,217,81,219,218,84,219,218,84,219,218,84,219,218,84,219,218,84,219,218,84,218,217,81,218,217,77,218,217,77,217,216,74,216,214,71,216,214,71,216,214,71,120,119,40,226,226,140,218,217,77,218,217,77,218,217,81,219,218,84,220,218,87,221,219,90,221,219,90,221,219,90,221,219,90,221,219,90,221,219,90,221,219,90,220,218,87,220,218,87,219,218,84,218,217,81,218,217,77,218,217,77,217,216,74,120,119,40,226,226,140,218,217,81,219,218,84,220,218,87,221,219,90,221,220,93,221,220,93,223,221,97,223,221,97,223,221,97,223,221,97,223,221,97,223,221,97,221,220,93,221,220,93,221,219,90,220,218,87,219,218,84,218,217,81,218,217,81,120,119,40,226,226,140,219,218,84,220,218,87,221,220,93,221,220,93,223,221,97,223,221,97,223,222,101,223,222,101,223,222,101,223,222,101,223,222,101,223,222,101,223,222,101,223,221,97,221,220,93,221,219,90,220,218,87,219,218,84,219,218,84,120,119,40,226,226,140,220,218,87,221,219,90,221,220,93,223,221,97,223,222,101,223,222,101,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,223,222,101,223,222,101,223,221,97,221,220,93,221,219,90,220,218,87,220,218,87,120,119,40,226,226,140,220,218,87,221,220,93,221,220,93,223,222,101,223,222,101,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,223,222,101,223,221,97,221,220,93,221,220,93,220,218,87,220,218,87,120,119,40,226,226,140,221,219,90,221,220,93,221,220,93,223,222,101,223,222,101,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,223,222,101,223,221,97,221,220,93,221,220,93,220,218,87,220,218,87,120,119,40,226,226,140,221,219,90,221,220,93,221,220,93,223,222,101,223,222,101,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,223,222,101,223,221,97,221,220,93,221,220,93,220,218,87,220,218,87,120,119,40,226,226,140,220,218,87,221,220,93,221,220,93,223,221,97,223,222,101,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,224,223,106,223,222,101,223,221,97,221,220,93,221,220,93,220,218,87,220,218,87,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,120,119,40,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,172,172,239,46,48,158,172,172,239,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,46,48,158,172,172,239,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,80,81,223,46,48,158,172,172,239,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,80,81,223,76,76,222,80,81,223,76,76,222,80,81,223,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,46,48,158,172,172,239,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,46,48,158,172,172,239,73,73,222,73,73,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,73,73,222,73,73,222,73,73,222,73,73,222,46,48,158,172,172,239,73,73,222,73,73,222,73,73,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,73,73,222,73,73,222,73,73,222,73,73,222,73,73,222,46,48,158,172,172,239,73,73,222,73,73,222,73,73,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,73,73,222,73,73,222,73,73,222,73,73,222,73,73,222,46,48,158,172,172,239,73,73,222,73,73,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,80,81,223,80,81,223,80,81,223,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,73,73,222,73,73,222,73,73,222,46,48,158,172,172,239,76,76,222,76,76,222,76,76,222,76,76,222,80,81,223,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,83,84,224,80,81,223,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,76,76,222,46,48,158,172,172,239,76,76,222,76,76,222,80,81,223,83,84,224,87,88,225,87,88,225,87,88,225,89,90,225,89,90,225,89,90,225,87,88,225,87,88,225,87,88,225,83,84,224,80,81,223,76,76,222,76,76,222,76,76,222,76,76,222,46,48,158,172,172,239,83,84,224,83,84,224,89,90,225,89,90,225,89,90,225,93,96,227,93,96,227,93,96,227,93,96,227,93,96,227,93,96,227,93,96,227,91,93,226,89,90,225,89,90,225,83,84,224,83,84,224,83,84,224,83,84,224,46,48,158,172,172,239,87,88,225,89,90,225,91,93,226,93,96,227,99,100,226,99,100,226,99,100,226,102,103,227,102,103,227,102,103,227,102,103,227,102,103,227,99,100,226,95,99,226,91,93,226,89,90,225,89,90,225,87,88,225,87,88,225,46,48,158,172,172,239,91,93,226,93,96,227,99,100,226,99,100,226,102,103,227,102,103,227,102,103,227,105,107,228,105,107,228,105,107,228,105,107,228,105,107,228,102,103,227,102,103,227,99,100,226,95,99,226,93,96,227,91,93,226,91,93,226,46,48,158,172,172,239,91,93,226,99,100,226,99,100,226,102,103,227,102,103,227,105,107,228,107,109,230,107,109,230,107,109,230,107,109,230,107,109,230,105,107,228,105,107,228,105,107,228,102,103,227,99,100,226,99,100,226,91,93,226,91,93,226,46,48,158,172,172,239,95,99,226,99,100,226,102,103,227,105,107,228,105,107,228,111,112,229,111,112,229,113,114,230,113,114,230,113,114,230,111,112,229,111,112,229,107,109,230,105,107,228,105,107,228,102,103,227,102,103,227,95,99,226,95,99,226,46,48,158,172,172,239,99,100,226,99,100,226,104,105,226,105,107,228,105,107,228,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,107,109,230,105,107,228,104,105,226,102,103,227,102,103,227,99,100,226,99,100,226,46,48,158,172,172,239,99,100,226,99,100,226,104,105,226,105,107,228,111,112,229,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,111,112,229,105,107,228,105,107,228,102,103,227,102,103,227,99,100,226,99,100,226,46,48,158,172,172,239,99,100,226,99,100,226,104,105,226,105,107,228,111,112,229,111,112,229,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,111,112,229,105,107,228,105,107,228,102,103,227,102,103,227,99,100,226,99,100,226,46,48,158,172,172,239,99,100,226,99,100,226,104,105,226,105,107,228,111,112,229,111,112,229,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,113,114,230,111,112,229,105,107,228,105,107,228,102,103,227,99,100,226,99,100,226,99,100,226,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,46,48,158,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,159,219,167,50,105,55,159,219,167,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,50,105,55,159,219,167,74,192,86,74,192,86,74,192,86,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,77,193,88,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,50,105,55,159,219,167,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,72,192,84,50,105,55,159,219,167,72,192,84,72,192,84,72,192,84,72,192,84,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,72,192,84,72,192,84,72,192,84,72,192,84,70,190,81,70,190,81,50,105,55,159,219,167,70,190,81,70,190,81,70,190,81,72,192,84,72,192,84,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,72,192,84,72,192,84,72,192,84,70,190,81,70,190,81,70,190,81,70,190,81,50,105,55,159,219,167,70,190,81,70,190,81,70,190,81,70,190,81,72,192,84,72,192,84,72,192,84,72,192,84,72,192,84,72,192,84,72,192,84,72,192,84,72,192,84,70,190,81,70,190,81,70,190,81,70,190,81,70,190,81,70,190,81,50,105,55,159,219,167,70,190,81,70,190,81,70,190,81,72,192,84,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,72,192,84,70,190,81,70,190,81,70,190,81,70,190,81,70,190,81,50,105,55,159,219,167,70,190,81,70,190,81,72,192,84,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,74,192,86,72,192,84,72,192,84,70,190,81,70,190,81,70,190,81,50,105,55,159,219,167,72,192,84,74,192,86,74,192,86,74,192,86,77,193,88,77,193,88,77,193,88,77,193,88,80,195,91,80,195,91,80,195,91,77,193,88,77,193,88,74,192,86,74,192,86,74,192,86,72,192,84,72,192,84,70,190,81,50,105,55,159,219,167,74,192,86,77,193,88,77,193,88,80,195,91,80,195,91,80,195,91,83,196,93,83,196,93,83,196,93,83,196,93,83,196,93,83,196,93,83,196,93,80,195,91,80,195,91,77,193,88,74,192,86,74,192,86,74,192,86,50,105,55,159,219,167,80,195,91,80,195,91,83,196,93,83,196,93,85,197,96,87,198,98,87,198,98,87,198,98,87,198,98,87,198,98,87,198,98,87,198,98,85,197,96,83,196,93,83,196,93,83,196,93,80,195,91,80,195,91,77,193,88,50,105,55,159,219,167,83,196,93,85,197,96,85,197,96,87,198,98,90,199,101,91,200,102,91,200,102,91,200,102,91,200,102,91,200,102,91,200,102,91,200,102,90,199,101,87,198,98,87,198,98,85,197,96,83,196,93,83,196,93,83,196,93,50,105,55,159,219,167,85,197,96,87,198,98,90,199,101,91,200,102,93,200,105,93,200,105,93,200,105,96,201,107,96,201,107,96,201,107,96,201,107,96,201,107,93,200,105,91,200,102,91,200,102,87,198,98,85,197,96,85,197,96,85,197,96,50,105,55,159,219,167,87,198,98,90,199,101,91,200,102,93,200,105,96,201,107,97,203,109,97,203,109,97,203,109,97,203,109,97,203,109,97,203,109,97,203,109,96,201,107,96,201,107,93,200,105,91,200,102,90,199,101,87,198,98,87,198,98,50,105,55,159,219,167,90,199,101,91,200,102,93,200,105,96,201,107,96,201,107,97,203,109,101,202,111,101,202,111,101,202,111,101,202,111,101,202,111,101,202,111,101,202,111,96,201,107,96,201,107,93,200,105,91,200,102,90,199,101,87,198,98,50,105,55,159,219,167,91,200,102,93,200,105,96,201,107,101,202,111,101,202,111,101,202,111,101,202,111,104,204,114,104,204,114,104,204,114,104,204,114,101,202,111,101,202,111,101,202,111,96,201,107,96,201,107,93,200,105,91,200,102,90,199,101,50,105,55,159,219,167,91,200,102,93,200,105,96,201,107,101,202,111,101,202,111,101,202,111,104,204,114,104,204,114,104,204,114,104,204,114,104,204,114,101,202,111,101,202,111,101,202,111,96,201,107,96,201,107,93,200,105,91,200,102,91,200,102,50,105,55,159,219,167,93,200,105,93,200,105,96,201,107,101,202,111,101,202,111,101,202,111,104,204,114,104,204,114,104,204,114,104,204,114,104,204,114,101,202,111,101,202,111,101,202,111,96,201,107,96,201,107,93,200,105,93,200,105,91,200,102,50,105,55,159,219,167,93,200,105,93,200,105,96,201,107,101,202,111,101,202,111,101,202,111,104,204,114,104,204,114,104,204,114,104,204,114,104,204,114,101,202,111,101,202,111,101,202,111,96,201,107,96,201,107,93,200,105,93,200,105,91,200,102,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,50,105,55,116,134,175,116,134,175,112,133,178,112,133,178,112,133,178,111,134,180,111,134,180,111,134,180,111,134,180,111,134,180,111,134,180,111,134,180,111,134,180,111,134,180,112,133,178,112,133,178,112,133,178,112,133,178,116,134,175,116,134,175,47,56,77,112,131,174,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,47,56,77,112,131,174,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,47,56,77,108,127,175,63,84,128,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,63,84,128,63,84,128,63,84,128,47,56,77,110,129,173,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,47,56,77,110,129,173,62,82,124,62,82,124,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,62,82,124,62,82,124,62,82,124,62,82,124,47,56,77,110,129,173,62,82,124,62,82,124,62,82,124,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,63,84,128,62,82,124,62,82,124,62,82,124,62,82,124,62,82,124,47,56,77,108,127,175,62,82,124,62,82,124,63,84,128,63,84,128,63,84,128,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,63,84,128,63,84,128,63,84,128,63,84,128,62,82,124,62,82,124,62,82,124,47,56,77,108,127,175,63,84,128,63,84,128,63,84,128,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,63,84,128,63,84,128,63,84,128,62,82,124,62,82,124,47,56,77,110,129,173,63,84,128,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,68,90,136,68,90,136,68,90,136,68,90,136,68,90,136,64,86,131,64,86,131,64,86,131,64,86,131,64,86,131,63,84,128,63,84,128,63,84,128,47,56,77,112,131,174,64,86,131,64,86,131,64,86,131,68,90,136,68,90,136,68,90,136,71,93,140,71,93,140,71,93,140,71,93,140,71,93,140,71,93,140,68,90,136,68,90,136,68,90,136,64,86,131,64,86,131,64,86,131,64,86,131,47,56,77,108,127,175,68,90,136,68,90,136,68,90,136,71,93,140,71,93,140,71,93,140,71,93,140,73,96,145,73,96,145,73,96,145,71,93,140,71,93,140,71,93,140,71,93,140,71,93,140,68,90,136,68,90,136,68,90,136,64,86,131,47,56,77,112,133,178,71,93,140,71,93,140,71,93,140,73,96,145,73,96,145,73,96,145,76,99,147,76,99,147,76,99,147,76,99,147,76,99,147,73,96,145,73,96,145,73,96,145,71,93,140,71,93,140,71,93,140,68,90,136,68,90,136,47,56,77,112,133,178,71,93,140,73,96,145,73,96,145,73,96,145,76,99,147,76,99,147,77,101,149,79,103,153,79,103,153,79,103,153,79,103,153,77,101,149,76,99,147,76,99,147,73,96,145,73,96,145,71,93,140,71,93,140,71,93,140,47,56,77,111,134,180,73,96,145,73,96,145,76,99,147,77,101,149,77,101,149,79,103,153,79,103,153,79,103,153,79,103,153,79,103,153,79,103,153,79,103,153,79,103,153,77,101,149,76,99,147,76,99,147,73,96,145,73,96,145,71,93,140,47,56,77,112,133,178,73,96,145,76,99,147,76,99,147,77,101,149,79,103,153,79,103,153,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,79,103,153,79,103,153,79,103,153,77,101,149,76,99,147,73,96,145,73,96,145,73,96,145,47,56,77,112,133,178,73,96,145,76,99,147,77,101,149,79,103,153,79,103,153,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,79,103,153,79,103,153,77,101,149,77,101,149,76,99,147,73,96,145,73,96,145,47,56,77,116,134,175,76,99,147,76,99,147,77,101,149,79,103,153,79,103,153,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,79,103,153,79,103,153,79,103,153,77,101,149,76,99,147,73,96,145,73,96,145,47,56,77,116,134,175,76,99,147,76,99,147,77,101,149,79,103,153,79,103,153,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,79,103,153,79,103,153,79,103,153,76,99,147,76,99,147,73,96,145,73,96,145,47,56,77,116,134,175,76,99,147,76,99,147,77,101,149,79,103,153,79,103,153,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,80,105,157,79,103,153,79,103,153,79,103,153,76,99,147,76,99,147,73,96,145,73,96,145,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,47,56,77,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,232,208,164,130,99,44,232,208,164,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,130,99,44,232,208,164,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,130,99,44,232,208,164,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,130,99,44,232,208,164,210,154,55,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,210,154,55,210,154,55,210,154,55,130,99,44,232,208,164,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,130,99,44,232,208,164,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,130,99,44,232,208,164,210,154,55,210,154,55,210,154,55,210,154,55,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,212,156,57,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,210,154,55,130,99,44,232,208,164,210,154,55,210,154,55,210,154,55,212,156,57,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,158,62,212,156,57,212,156,57,212,156,57,210,154,55,210,154,55,210,154,55,130,99,44,232,208,164,212,156,57,212,156,57,212,158,62,212,158,62,212,158,62,212,158,62,213,162,68,213,162,68,213,162,68,213,162,68,213,162,68,212,158,62,212,158,62,212,158,62,212,158,62,212,156,57,212,156,57,210,154,55,210,154,55,130,99,44,232,208,164,212,158,62,212,158,62,212,158,62,213,162,68,213,162,68,213,162,68,213,162,68,215,165,72,215,165,72,215,165,72,213,162,68,213,162,68,213,162,68,213,162,68,212,158,62,212,158,62,212,158,62,212,158,62,212,156,57,130,99,44,232,208,164,212,158,62,213,162,68,213,162,68,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,215,165,72,213,162,68,213,162,68,213,162,68,212,158,62,212,158,62,130,99,44,232,208,164,213,162,68,215,165,72,215,165,72,215,165,72,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,215,165,72,215,165,72,215,165,72,215,165,72,213,162,68,213,162,68,130,99,44,232,208,164,215,165,72,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,215,165,72,215,165,72,215,165,72,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,219,172,86,219,172,86,219,172,86,219,172,86,219,172,86,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,215,165,72,215,165,72,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,219,172,86,219,172,86,220,173,91,220,173,91,220,173,91,219,172,86,219,172,86,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,130,99,44,232,208,164,217,168,79,217,168,79,217,168,79,219,172,86,219,172,86,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,220,173,91,219,172,86,219,172,86,217,168,79,217,168,79,217,168,79,217,168,79,217,168,79,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44,130,99,44
cmm_L__const_draw_clicks_num_rezult:
        db 82,101,115,117,108,116,58,32,0,0,0,0,0,0,0
cmm_L_str:
        db 69,112,105,99,32,87,73,78,33,33,49,0
cmm_L_str_1:
        db 78,101,119,32,71,97,109,101,32,91,70,50,93,0
cmm_L_str_2:
        db 74,117,115,116,32,67,108,105,99,107,115,32,118,50,46,50,0
align 16
cmm_initial:
        align 4
        DIFFICULTY_LEVEL = cmm_rw + ($ - cmm_initial)
        dd 1
        BOARD_SIZES = cmm_rw + ($ - cmm_initial)
        db 83,0
        db 77,0
        db 76,0
        align 4
        DIFFICULTY_LEV_PARAMS = cmm_rw + ($ - cmm_initial)
        dd 9
        dd 12
        dd 16
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
BLOCKS_NUM:
        dd 0
        align 16
blocks_matrix:
        rb 1024
        align 4
BLOCKS_LEFT:
        dd 0
        align 4
cmm_count:
        rb 4
        align 4
cmm_seeded:
        rb 1
        align 4
__generator:
        rb 4
        align 16
cmm_buttons:
        rb 10240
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
