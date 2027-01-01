; Generated native x86-64 assembly.
        align 2, 0x90
_ZN4List6createEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        and qword[rdi + 1536], 0
        and word[rdi + 1544], 0
        and dword[_ZL4deck+360], 0
        call _ZN4List14create_toplistEv
        mov rdi, rbx
        call _ZN4List17create_boardlistsEv
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN4List17create_foundlistsEv
        align 2, 0x90
_ZN4List14create_toplistEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        and qword[rdi], 0
        movsxd rcx, dword[_ZL4deck+360]
        lea rdx, [_ZL4deck]
        movsxd rsi, dword[rdi + 1536]
        imul rax, rcx, 6
        add rax, rdx
        inc ecx
        imul rdx, rsi, 24
        lea r12, [rdx + rdi]
        add r12, 24
        lea edx, [rsi + 1]
        xor esi, esi
        push 1
        pop r8
        push 12
        pop r9
        push 13
        pop r10
        push 11
        pop r11
        push 10
        pop rbx
        xor r14d, r14d
sol_LBB1_1:
        mov r15, r14
        mov r14, r12
        mov dword[_ZL4deck+360], ecx
        mov r12b, byte[rax]
        cmp r12b, 42
        je sol_LBB1_11
        mov dword[rdi + 1536], edx
        and qword[r14 + 16], 0
        mov byte[r14], r12b
        mov r12b, byte[rax + 1]
        mov byte[r14 + 1], r12b
        movzx r12d, byte[rax + 2]
        mov r13d, r8d
        cmp r12d, 65
        je sol_LBB1_10
        cmp r12d, 81
        je sol_LBB1_7
        cmp r12d, 75
        je sol_LBB1_8
        cmp r12d, 74
        jne sol_LBB1_9
        mov r13d, r11d
        jmp sol_LBB1_10
sol_LBB1_7:
        mov r13d, r9d
        jmp sol_LBB1_10
sol_LBB1_8:
        mov r13d, r10d
        jmp sol_LBB1_10
sol_LBB1_9:
        movsx r12d, r12b
        lea r13d, [r12 - 48]
        cmp r12b, 49
        cmove r13d, ebx
sol_LBB1_10:
        mov dword[r14 + 4], r13d
        mov r12b, byte[rax + 5]
        add r15, 16
        test rsi, rsi
        cmove r15, rdi
        mov byte[r14 + 8], r12b
        cmove rsi, r14
        mov qword[r15], r14
        add rax, 6
        inc ecx
        lea r12, [r14 + 24]
        inc edx
        jmp sol_LBB1_1
sol_LBB1_11:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN4List17create_boardlistsEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd rax, dword[rdi + 1540]
        lea r10d, [rax + 1]
        mov dword[rdi + 1540], r10d
        imul rax, rax, 24
        lea r9, [rdi + rax]
        add r9, 1272
        lea rbx, [rdi + 1272]
        mov qword[rdi + 16], r9
        mov dword[r9], 1
        xorps xmm0, xmm0
        movups dqword[r9 + 8], xmm0
        movsxd rcx, dword[_ZL4deck+356]
        movsxd rdx, dword[_ZL4deck+360]
        mov r14d, dword[rdi + 1536]
        push 2
        pop r12
        xor eax, eax
        mov qword[rbp - 48], rax
        lea rsi, [_ZL4deck]
sol_LBB2_1:
        imul r11, rdx, 6
        mov rax, rsi
        add r11, rsi
        mov r13d, r10d
        movsxd rsi, r10d
        imul r8, rsi, 24
        mov r15, rbx
        add r8, rbx
        mov ebx, r12d
        xor r10d, r10d
sol_LBB2_2:
        mov rsi, r8
        lea r8, [rdx + r10]
        cmp r8, rcx
        jge sol_LBB2_18
        lea r12, [rbx + r10]
        lea r8d, [rdx + r10]
        inc r8d
        mov dword[_ZL4deck+360], r8d
        mov r8b, byte[r11]
        cmp r8b, 42
        jne sol_LBB2_5
        lea r8d, [r10 + r13]
        inc r8d
        mov dword[rdi + 1540], r8d
        mov dword[rsi], r12d
        movups dqword[rsi + 8], xmm0
        mov qword[r9 + 8], rsi
        add r11, 6
        inc r10
        lea r8, [rsi + 24]
        mov r9, rsi
        jmp sol_LBB2_2
sol_LBB2_5:
        lea ebx, [r14 + 1]
        mov dword[rdi + 1536], ebx
        movsxd rsi, r14d
        imul r14, rsi, 24
        and qword[rdi + r14 + 40], 0
        mov byte[rdi + r14 + 24], r8b
        mov sil, byte[r11 + 1]
        mov byte[rdi + r14 + 25], sil
        movzx esi, byte[r11 + 2]
        push 1
        pop r8
        cmp esi, 65
        je sol_LBB2_14
        cmp esi, 81
        je sol_LBB2_11
        cmp esi, 75
        je sol_LBB2_12
        cmp esi, 74
        jne sol_LBB2_13
        push 11
        jmp sol_LBB2_10
sol_LBB2_11:
        push 12
        jmp sol_LBB2_10
sol_LBB2_12:
        push 13
sol_LBB2_10:
        pop r8
        jmp sol_LBB2_14
sol_LBB2_13:
        movsx esi, sil
        lea r8d, [rsi - 48]
        cmp sil, 49
        push 10
        pop rsi
        cmove r8d, esi
sol_LBB2_14:
        lea rsi, [rdi + r14]
        add rsi, 24
        mov dword[rsi + 4], r8d
        mov r8b, byte[r11 + 5]
        mov byte[rsi + 8], r8b
        cmp qword[r9 + 16], 0
        je sol_LBB2_16
        mov r8, qword[rbp - 48]
        mov qword[r8 + 16], rsi
        jmp sol_LBB2_17
sol_LBB2_16:
        mov qword[r9 + 16], rsi
sol_LBB2_17:
        add r13, r10
        add rdx, r10
        inc rdx
        mov r14d, ebx
        mov r10d, r13d
        mov qword[rbp - 48], rsi
        mov rsi, rax
        mov rbx, r15
        jmp sol_LBB2_1
sol_LBB2_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN4List17create_foundlistsEv:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[rdi + 1540]
        lea ecx, [rax + 1]
        imul rdx, rax, 24
        add rdx, rdi
        add rdx, 1272
        xorps xmm0, xmm0
        movups dqword[rdx + 8], xmm0
        mov dword[rdx], 1
        mov qword[rdi + 8], rdx
        movsxd rsi, ecx
        imul rcx, rsi, 24
        add rcx, rdi
        add rcx, 1272
        push 2
        pop rdx
sol_LBB3_1:
        mov r8, rsi
        cmp edx, 5
        je sol_LBB3_2
        lea rsi, [r8 + 1]
        movups dqword[rcx + 8], xmm0
        mov dword[rcx], edx
        inc edx
        imul rax, rax, 24
        mov qword[rdi + rax + 1280], rcx
        add rcx, 24
        mov rax, r8
        jmp sol_LBB3_1
sol_LBB3_2:
        mov dword[rdi + 1540], r8d
        pop rbp
        ret
        align 2, 0x90
_ZN4List13addcardtolistEP9List_NodeP9Card_Nodei:
        push rbp
        mov rbp, rsp
        mov rax, qword[rsi + 16]
        cmp ecx, 1
        jne sol_LBB4_9
        test rax, rax
        je sol_LBB4_2
sol_LBB4_4:
        mov rdi, rax
        mov rax, qword[rax + 16]
        test rax, rax
        jne sol_LBB4_4
        cmp byte[rdi + 8], 0
        je sol_LBB4_6
        mov al, byte[rdx]
        cmp al, byte[rdi]
        je sol_LBB4_8
        mov eax, dword[rdi + 4]
        sub eax, dword[rdx + 4]
        cmp eax, 1
        je sol_LBB4_6
sol_LBB4_8:
        mov rax, rdi
sol_LBB4_9:
        cmp ecx, 2
        jne sol_LBB4_17
        test rax, rax
        je sol_LBB4_11
sol_LBB4_14:
        mov rdi, rax
        mov rax, qword[rax + 16]
        test rax, rax
        jne sol_LBB4_14
        mov eax, dword[rdx + 4]
        sub eax, dword[rdi + 4]
        cmp eax, 1
        jne sol_LBB4_16
sol_LBB4_6:
        mov qword[rdi + 16], rdx
        jmp sol_LBB4_31
sol_LBB4_2:
        cmp dword[rdx + 4], 13
        je sol_LBB4_12
        jmp sol_LBB4_3
sol_LBB4_16:
        mov rax, rdi
sol_LBB4_17:
        cmp ecx, 3
        jne sol_LBB4_26
        test rax, rax
        je sol_LBB4_19
sol_LBB4_21:
        mov rdi, rax
        mov rax, qword[rax + 16]
        test rax, rax
        jne sol_LBB4_21
        cmp byte[rdi + 8], 0
        je sol_LBB4_23
        mov al, byte[rdx]
        cmp al, byte[rdi]
        je sol_LBB4_25
        mov eax, dword[rdi + 4]
        sub eax, dword[rdx + 4]
        cmp eax, 1
        jne sol_LBB4_25
sol_LBB4_23:
        mov qword[rdi + 16], rdx
        jmp sol_LBB4_32
sol_LBB4_19:
        cmp dword[rdx + 4], 13
        jne sol_LBB4_3
        mov qword[rsi + 16], rdx
        jmp sol_LBB4_32
sol_LBB4_25:
        mov rax, rdi
sol_LBB4_26:
        cmp ecx, 4
        jne sol_LBB4_3
        test rax, rax
        je sol_LBB4_11
sol_LBB4_28:
        mov rcx, rax
        mov rax, qword[rax + 16]
        test rax, rax
        jne sol_LBB4_28
        mov eax, dword[rdx + 4]
        sub eax, dword[rcx + 4]
        cmp eax, 1
        jne sol_LBB4_3
        mov qword[rcx + 16], rdx
        jmp sol_LBB4_31
sol_LBB4_11:
        cmp dword[rdx + 4], 1
        jne sol_LBB4_3
sol_LBB4_12:
        mov qword[rsi + 16], rdx
sol_LBB4_31:
        and qword[rdx + 16], 0
sol_LBB4_32:
        mov al, 1
        jmp sol_LBB4_33
sol_LBB4_3:
        xor eax, eax
sol_LBB4_33:
        pop rbp
        ret
        align 2, 0x90
_ZN4List15TopToFoundationEcci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, qword[rdi]
        test r15, r15
        je sol_LBB5_1
        mov rbx, rdi
        lea rax, [sol_L_str_1]
        mov rdi, r15
        mov r12, r15
sol_LBB5_3:
        test rdi, rdi
        je sol_LBB5_17
        mov r14, rdi
        cmp byte[rdi], sil
        jne sol_LBB5_7
        cmp byte[r14 + 1], dl
        jne sol_LBB5_7
        cmp dword[r14 + 4], ecx
        je sol_LBB5_8
sol_LBB5_7:
        mov rdi, qword[r14 + 16]
        mov r12, r14
        jmp sol_LBB5_3
sol_LBB5_1:
        lea rax, [sol_L_str]
sol_LBB5_17:
        mov qword[_ZL6status], rax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sol_LBB5_8:
        lea rsi, [rbx + 8]
        xor eax, eax
        cmp dl, 72
        sete al
        cmp dl, 68
        push 2
        pop rcx
        cmovne ecx, eax
        cmp dl, 67
        push 3
        pop rax
        cmovne eax, ecx
sol_LBB5_9:
        mov rsi, qword[rsi]
        sub eax, 1
        jb sol_LBB5_10
        add rsi, 8
        jmp sol_LBB5_9
sol_LBB5_10:
        cmp r14, r12
        je sol_LBB5_11
        mov rax, qword[r14 + 16]
        mov qword[r12 + 16], rax
        jmp sol_LBB5_13
sol_LBB5_11:
        mov r15, qword[r15 + 16]
sol_LBB5_13:
        push 2
        pop rcx
        mov rdx, r14
        call _ZN4List13addcardtolistEP9List_NodeP9Card_Nodei
        test al, al
        je sol_LBB5_15
        mov qword[rbx], r15
        lea rax, [sol_L_str_2]
        jmp sol_LBB5_17
sol_LBB5_15:
        lea rax, [sol_L_str_3]
        cmp r14, r12
        je sol_LBB5_17
        mov qword[r12 + 16], r14
        jmp sol_LBB5_17
        align 2, 0x90
_ZN4List10TopToBoardEicci:
        lea eax, [rsi - 8]
        cmp eax, -7
        jb sol_LBB6_19
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r15, qword[rdi]
        test r15, r15
        je sol_LBB6_2
        lea rax, [sol_L_str_1]
        mov rdi, r15
        mov r12, r15
sol_LBB6_4:
        test rdi, rdi
        je sol_LBB6_18
        mov r14, rdi
        cmp byte[rdi], dl
        jne sol_LBB6_8
        cmp byte[r14 + 1], cl
        jne sol_LBB6_8
        cmp dword[r14 + 4], r8d
        je sol_LBB6_9
sol_LBB6_8:
        mov rdi, qword[r14 + 16]
        mov r12, r14
        jmp sol_LBB6_4
sol_LBB6_2:
        lea rax, [sol_L_str]
sol_LBB6_18:
        mov qword[_ZL6status], rax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
sol_LBB6_19:
        ret
sol_LBB6_9:
        lea rax, [rbx + 16]
        dec esi
sol_LBB6_10:
        mov rax, qword[rax]
        sub esi, 1
        jb sol_LBB6_11
        add rax, 8
        jmp sol_LBB6_10
sol_LBB6_11:
        cmp r14, r12
        je sol_LBB6_12
        mov rcx, qword[r14 + 16]
        mov qword[r12 + 16], rcx
        jmp sol_LBB6_14
sol_LBB6_12:
        mov r15, qword[r15 + 16]
sol_LBB6_14:
        push 1
        pop rcx
        mov rsi, rax
        mov rdx, r14
        call _ZN4List13addcardtolistEP9List_NodeP9Card_Nodei
        test al, al
        je sol_LBB6_16
        mov qword[rbx], r15
        lea rax, [sol_L_str_2]
        jmp sol_LBB6_18
sol_LBB6_16:
        lea rax, [sol_L_str_3]
        cmp r14, r12
        je sol_LBB6_18
        mov qword[r12 + 16], r14
        jmp sol_LBB6_18
        align 2, 0x90
_ZN4List12BoardToBoardEiicci:
        cmp esi, edx
        je sol_LBB7_24
        mov eax, esi
        lea esi, [rax - 8]
        cmp esi, -7
        jb sol_LBB7_24
        lea esi, [rdx - 8]
        cmp esi, -7
        jb sol_LBB7_24
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rsi, qword[rdi + 16]
        dec eax
        mov r15, rsi
sol_LBB7_4:
        sub eax, 1
        jb sol_LBB7_5
        mov r15, qword[r15 + 8]
        jmp sol_LBB7_4
sol_LBB7_5:
        mov r13, qword[r15 + 16]
        lea r14, [sol_L_str_3]
        mov rax, r13
        mov rbx, r13
sol_LBB7_6:
        test rax, rax
        je sol_LBB7_22
        mov r12, rbx
        mov rbx, rax
        cmp byte[rax + 8], 0
        je sol_LBB7_26
        cmp byte[rbx], cl
        jne sol_LBB7_26
        cmp byte[rbx + 1], r8b
        jne sol_LBB7_26
        cmp dword[rbx + 4], r9d
        je sol_LBB7_11
sol_LBB7_26:
        mov rax, qword[rbx + 16]
        jmp sol_LBB7_6
sol_LBB7_11:
        dec edx
sol_LBB7_12:
        sub edx, 1
        jb sol_LBB7_13
        mov rsi, qword[rsi + 8]
        jmp sol_LBB7_12
sol_LBB7_13:
        cmp rbx, r12
        je sol_LBB7_14
        and qword[r12 + 16], 0
        jmp sol_LBB7_17
sol_LBB7_14:
        xor r13d, r13d
sol_LBB7_17:
        push 3
        pop rcx
        mov rdx, rbx
        call _ZN4List13addcardtolistEP9List_NodeP9Card_Nodei
        test al, al
        je sol_LBB7_20
        mov qword[r15 + 16], r13
        lea r14, [sol_L_str_2]
        cmp byte[r12 + 8], 0
        jne sol_LBB7_22
        mov byte[r12 + 8], 1
        jmp sol_LBB7_22
sol_LBB7_20:
        cmp rbx, r12
        je sol_LBB7_23
        mov qword[r12 + 16], rbx
sol_LBB7_22:
        mov qword[_ZL6status], r14
sol_LBB7_23:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
sol_LBB7_24:
        ret
        align 2, 0x90
_ZN4List17BoardToFoundationEi:
        mov eax, esi
        lea ecx, [rax - 8]
        cmp ecx, -7
        jb sol_LBB8_19
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov rsi, qword[rdi + 8]
        add rbx, 16
        dec eax
sol_LBB8_2:
        mov rbx, qword[rbx]
        sub eax, 1
        jb sol_LBB8_3
        add rbx, 8
        jmp sol_LBB8_2
sol_LBB8_3:
        mov r12, qword[rbx + 16]
        test r12, r12
        je sol_LBB8_18
        mov rax, r12
        mov r14, r12
sol_LBB8_5:
        mov r15, r14
        mov r14, rax
        mov rax, qword[rax + 16]
        test rax, rax
        jne sol_LBB8_5
        mov al, byte[r14 + 1]
        xor ecx, ecx
        cmp al, 72
        sete cl
        cmp al, 68
        push 2
        pop rdx
        cmovne edx, ecx
        cmp al, 67
        push 3
        pop rax
        cmovne eax, edx
sol_LBB8_7:
        sub eax, 1
        jb sol_LBB8_8
        mov rsi, qword[rsi + 8]
        jmp sol_LBB8_7
sol_LBB8_8:
        cmp r14, r15
        je sol_LBB8_9
        and qword[r15 + 16], 0
        jmp sol_LBB8_12
sol_LBB8_9:
        xor r12d, r12d
sol_LBB8_12:
        push 4
        pop rcx
        mov rdx, r14
        call _ZN4List13addcardtolistEP9List_NodeP9Card_Nodei
        test al, al
        je sol_LBB8_15
        mov qword[rbx + 16], r12
        lea rax, [sol_L_str_2]
        cmp byte[r15 + 8], 0
        jne sol_LBB8_17
        mov byte[r15 + 8], 1
        jmp sol_LBB8_17
sol_LBB8_15:
        cmp r14, r15
        je sol_LBB8_18
        mov qword[r15 + 16], r14
        lea rax, [sol_L_str_3]
sol_LBB8_17:
        mov qword[_ZL6status], rax
sol_LBB8_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
sol_LBB8_19:
        ret
solitaire_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdi, rdi
        je sol_LBB9_23
        mov rbx, rdi
        mov al, byte[rdi]
        test al, al
        je sol_LBB9_23
        mov rcx, 4294977024
        mov rdx, rbx
sol_LBB9_3:
        cmp al, 32
        ja sol_LBB9_6
        movzx esi, al
        bt rcx, rsi
        jae sol_LBB9_6
        mov al, byte[rdx + 1]
        inc rdx
        jmp sol_LBB9_3
sol_LBB9_6:
        xor edi, edi
        cmp al, 34
        sete dil
        lea rsi, [rdx + rdi]
        mov qword[rbp - 56], rsi
        xor r15d, r15d
        lea r14, [_ZZL9load_filePKcE4path]
sol_LBB9_7:
        lea r8, [rdi + r15]
        movzx r8d, byte[rdx + r8]
        test r8d, r8d
        je sol_LBB9_15
        cmp al, 34
        jne sol_LBB9_10
        cmp r8b, 34
        jne sol_LBB9_12
        jmp sol_LBB9_16
sol_LBB9_10:
        cmp r8d, 32
        ja sol_LBB9_12
        mov r9d, r8d
        bt rcx, r9
        jb sol_LBB9_14
sol_LBB9_12:
        cmp r15, 4095
        je sol_LBB9_19
        mov byte[r15 + r14], r8b
        inc r15
        jmp sol_LBB9_7
sol_LBB9_14:
        add rsi, r15
        mov qword[rbp - 56], rsi
        jmp sol_LBB9_17
sol_LBB9_15:
        add rsi, r15
        mov qword[rbp - 56], rsi
        cmp al, 34
        jne sol_LBB9_17
        jmp sol_LBB9_19
sol_LBB9_16:
        lea rax, [r15 + rsi]
        inc rax
        mov qword[rbp - 56], rax
sol_LBB9_17:
        test r15, r15
        je sol_LBB9_19
        lea rdi, [rbp - 56]
        call _ZL4takeRPKc
        test al, al
        je sol_LBB9_157
sol_LBB9_19:
        xor edi, edi
        xor esi, esi
        mov edx, 660
        mov ecx, 466
        mov r8d, 1066551
        call _ZL3boxiiiij
        lea rdx, [sol_L_str_4]
        push 20
        pop rbx
        push 40
        pop rsi
        push 1
        pop r14
        mov edi, ebx
        mov ecx, 16449519
        mov r8d, r14d
        call _ZL4textiiPKcji
        lea rdx, [sol_L_str_5]
        push 65
        pop rsi
        mov edi, ebx
        mov ecx, 16768376
        mov r8d, r14d
        call _ZL4textiiPKcji
        mov edi, 660
        mov esi, 466
        call present
        push 15
        pop rbx
        push 1
        pop r14
        push -1
        pop r15
sol_LBB9_20:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js sol_LBB9_156
        call key_event
        movzx ecx, ah
        xor eax, eax
        cmp ecx, 19
        sete al
        add eax, eax
        cmp ecx, 1
        cmove eax, ecx
        test eax, eax
        je sol_LBB9_20
        cmp eax, 1
        je sol_LBB9_156
sol_LBB9_23:
        lea rdi, [_ZL4deck]
        lea rsi, [original_deal]
        call _ZN4Deck5parseEPKc
        test al, al
        je sol_LBB9_156
sol_LBB9_24:
        call _ZL7restartv
        push 12
        pop r13
        push 10
        pop r14
sol_LBB9_25:
        xor edi, edi
        xor esi, esi
        mov edx, 660
        mov ecx, 466
        mov r8d, 1730126
        call _ZL3boxiiiij
        xor edi, edi
        xor esi, esi
        mov edx, 660
        push 99
        pop rcx
        mov r8d, 1066551
        call _ZL3boxiiiij
        push 15
        pop rdi
        mov esi, r13d
        lea rdx, [sol_L_str_10]
        mov ecx, 12314574
        push 1
        pop rbx
        mov r8d, ebx
        call _ZL4textiiPKcji
        mov edi, 450
        mov esi, r13d
        lea rdx, [sol_L_str_11]
        mov ecx, 12314574
        mov r8d, ebx
        call _ZL4textiiPKcji
        and dword[rbp - 48], 0
        and qword[rbp - 56], 0
        mov ecx, dword[_ZL5score]
        lea rbx, [rbp - 45]
sol_LBB9_26:
        mov eax, ecx
        cdq
        idiv r14d
        add dl, 48
        mov byte[rbx - 1], dl
        dec rbx
        add ecx, 9
        cmp ecx, 18
        mov ecx, eax
        ja sol_LBB9_26
        mov edi, 566
        mov esi, r13d
        lea rdx, [sol_L_str_12]
        mov ecx, 12314574
        push 1
        pop r14
        mov r8d, r14d
        call _ZL4textiiPKcji
        mov edi, 604
        mov esi, r13d
        mov rdx, rbx
        mov ecx, 16768376
        mov r8d, r14d
        call _ZL4textiiPKcji
        xor r12d, r12d
        push 14
        pop r14
        lea rbx, [islem]
sol_LBB9_28:
        mov eax, r12d
        xor edx, edx
        div r13d
        mov rbx, qword[rbx]
        test rbx, rbx
        je sol_LBB9_30
        imul eax, eax, 420
        mov edi, r14d
        sub edi, eax
        mov eax, r12d
        xor edx, edx
        div r13d
        imul esi, eax, 30
        add esi, 30
        xor r9d, r9d
        cmp rbx, qword[_ZL4held]
        sete r9b
        push 32
        pop rdx
        push 27
        pop rcx
        mov r8, rbx
        call _ZL4faceiiiiP9Card_Nodeb
        add rbx, 16
        inc r12d
        add r14d, 35
        jmp sol_LBB9_28
sol_LBB9_30:
        mov r12d, 450
        lea rbx, [_ZL5suits]
        lea r14, [islem+8]
sol_LBB9_31:
        mov r14, qword[r14]
        test r14, r14
        je sol_LBB9_35
        mov rdi, qword[r14 + 16]
        call _ZL4lastP9Card_Node
        mov edi, r12d
        push 30
        pop rsi
        push 46
        pop rdx
        push 57
        pop rcx
        mov r8, rax
        xor r9d, r9d
        call _ZL4faceiiiiP9Card_Nodeb
        cmp qword[r14 + 16], 0
        jne sol_LBB9_34
        mov al, byte[rbx]
        mov byte[rbp - 43], al
        mov byte[rbp - 42], 0
        lea edi, [r12 + 17]
        push 49
        pop rsi
        lea rdx, [rbp - 43]
        mov ecx, 12314574
        push 2
        pop r8
        call _ZL4textiiPKcji
sol_LBB9_34:
        add r14, 8
        add r12d, 49
        inc rbx
        jmp sol_LBB9_31
sol_LBB9_35:
        lea rcx, [islem+16]
sol_LBB9_36:
        mov rcx, qword[rcx]
        test rcx, rcx
        je sol_LBB9_47
        mov r15d, dword[rcx]
        imul ebx, r15d, 90
        lea r12d, [rbx - 75]
        lea eax, [r15 + 48]
        mov byte[rbp - 43], al
        mov byte[rbp - 42], 0
        mov eax, dword[_ZL8selected]
        mov dword[rbp - 72], eax
        cmp eax, r15d
        mov r8d, 1462335
        mov eax, 16768376
        cmove r8d, eax
        mov qword[rbp - 64], rcx
        mov r14d, 12314574
        mov eax, 1066551
        cmove r14d, eax
        mov edi, r12d
        push 106
        pop rsi
        push 84
        pop rdx
        push 15
        pop rcx
        call _ZL3boxiiiij
        add ebx, -36
        mov edi, ebx
        push 109
        pop rsi
        lea rdx, [rbp - 43]
        mov ecx, r14d
        mov r14, qword[rbp - 64]
        push 1
        pop r8
        call _ZL4textiiPKcji
        mov rbx, qword[r14 + 16]
        mov rdi, rbx
        call _ZL7spacingP9Card_Node
        mov r13d, eax
        test rbx, rbx
        jne sol_LBB9_39
        xor r9d, r9d
        cmp dword[rbp - 72], r15d
        sete r9b
        mov edi, r12d
        push 126
        pop rsi
        push 84
        pop rdx
        push 64
        pop rcx
        xor r8d, r8d
        call _ZL4faceiiiiP9Card_Nodeb
sol_LBB9_39:
        lea rbx, [r14 + 16]
        xor eax, eax
        push 126
        pop r14
sol_LBB9_40:
        mov rbx, qword[rbx]
        test rbx, rbx
        je sol_LBB9_46
        mov rcx, qword[_ZL4held]
        test rcx, rcx
        jne sol_LBB9_43
        mov rcx, qword[_ZL5focus]
sol_LBB9_43:
        push 1
        pop r15
        cmp rbx, rcx
        je sol_LBB9_45
        movzx r15d, al
sol_LBB9_45:
        mov r9d, r15d
        and r9d, 1
        mov edi, r12d
        mov esi, r14d
        push 84
        pop rdx
        push 64
        pop rcx
        mov r8, rbx
        call _ZL4faceiiiiP9Card_Nodeb
        add rbx, 16
        add r14d, r13d
        mov eax, r15d
        jmp sol_LBB9_40
sol_LBB9_46:
        mov rcx, qword[rbp - 64]
        add rcx, 8
        push 12
        pop r13
        jmp sol_LBB9_36
sol_LBB9_47:
        xor edi, edi
        mov esi, 392
        mov edx, 660
        push 74
        pop rcx
        mov r8d, 866606
        call _ZL3boxiiiij
        cmp byte[_ZL3won], 0
        mov rdx, qword[_ZL6status]
        mov ecx, 16768376
        mov eax, 16449519
        cmove ecx, eax
        push 15
        pop rdi
        mov esi, 403
        push 1
        pop r8
        call _ZL4textiiPKcji
        movzx eax, byte[_ZL9operation]
        test eax, eax
        je sol_LBB9_51
        lea rdx, [sol_L_str_13]
        cmp eax, 49
        je sol_LBB9_53
        cmp eax, 50
        jne sol_LBB9_52
        lea rdx, [sol_L_str_14]
        jmp sol_LBB9_53
sol_LBB9_51:
        push 15
        pop r14
        mov edi, r14d
        mov esi, 423
        lea rdx, [sol_L_str_18]
        mov ecx, 12314574
        push 1
        pop rbx
        mov r8d, ebx
        call _ZL4textiiPKcji
        mov edi, r14d
        mov esi, 442
        lea rdx, [sol_L_str_19]
        mov ecx, 12314574
        jmp sol_LBB9_54
sol_LBB9_52:
        cmp al, 51
        lea rdx, [sol_L_str_16]
        lea rax, [sol_L_str_15]
        cmove rdx, rax
sol_LBB9_53:
        push 15
        pop r14
        mov edi, r14d
        mov esi, 423
        mov ecx, 12314574
        push 1
        pop rbx
        mov r8d, ebx
        call _ZL4textiiPKcji
        mov edi, r14d
        mov esi, 442
        lea rdx, [sol_L_str_17]
        mov ecx, 16768376
        mov r8d, ebx
        call _ZL4textiiPKcji
        push 29
        pop rdi
        mov esi, 442
        lea rdx, [_ZL7command]
        mov ecx, 16768376
sol_LBB9_54:
        mov r8d, ebx
        call _ZL4textiiPKcji
        mov edi, 660
        mov esi, 466
        call present
        mov esi, 2051
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js sol_LBB9_156
        mov r15, rax
        test r15b, 1
        je sol_LBB9_101
        call key_event
        mov ebx, eax
        shr ebx, 8
        cmp bl, 15
        je sol_LBB9_63
        movzx r14d, bl
        cmp r14d, 1
        je sol_LBB9_156
        mov r13b, byte[_ZL9operation]
        test r13b, r13b
        je sol_LBB9_65
        cmp r14d, 28
        jne sol_LBB9_72
        lea rax, [_ZL7command]
        mov qword[rbp - 56], rax
        xor ebx, ebx
        cmp r13b, 51
        jb sol_LBB9_79
        lea rbx, [rbp - 56]
        mov rdi, rbx
        call _ZL4takeRPKc
        movsx r14d, al
        add r14d, -48
        cmp r13b, 51
        jne sol_LBB9_80
        mov rdi, rbx
        call _ZL4takeRPKc
        movsx ebx, al
        add ebx, -48
        jmp sol_LBB9_81
sol_LBB9_63:
        mov byte[_ZL9operation], 0
        and qword[_ZL4held], 0
        lea rax, [sol_L_str_20]
sol_LBB9_64:
        mov qword[_ZL6status], rax
        jmp sol_LBB9_101
sol_LBB9_65:
        cmp bl, 19
        push 12
        pop r13
        je sol_LBB9_75
        cmp r14d, 10
        je sol_LBB9_156
        cmp byte[_ZL3won], 0
        jne sol_LBB9_101
        mov r12, r15
        cmp bl, 77
        je sol_LBB9_129
        cmp r14d, 75
        jne sol_LBB9_130
        mov edi, dword[_ZL8selected]
        dec edi
        jmp sol_LBB9_71
sol_LBB9_72:
        mov edx, dword[_ZL5typed]
        movsxd rcx, edx
        cmp r14d, 14
        jne sol_LBB9_76
        test edx, edx
        je sol_LBB9_76
        lea rax, [rcx - 1]
        mov dword[_ZL5typed], eax
        lea rax, [_ZL7command]
        mov byte[rcx + rax - 1], 0
        jmp sol_LBB9_100
sol_LBB9_75:
        call _ZL7restartv
        jmp sol_LBB9_101
sol_LBB9_76:
        movsx edx, al
        add edx, -32
        cmp edx, 94
        push 12
        pop r13
        ja sol_LBB9_101
        cmp ecx, 30
        jg sol_LBB9_101
        lea rdx, [rcx + 1]
        mov dword[_ZL5typed], edx
        lea rdx, [_ZL7command]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
        jmp sol_LBB9_101
sol_LBB9_79:
        xor r14d, r14d
        jmp sol_LBB9_81
sol_LBB9_80:
        xor ebx, ebx
sol_LBB9_81:
        lea rax, [sol_L_str_22]
        mov qword[_ZL6status], rax
        cmp r13b, 51
        jb sol_LBB9_83
        lea eax, [r14 - 8]
        cmp eax, -7
        jb sol_LBB9_100
sol_LBB9_83:
        lea rax, [islem]
        test r14d, r14d
        je sol_LBB9_85
        mov edi, r14d
        call _ZL6columni
        add rax, 16
sol_LBB9_85:
        mov r12, qword[rax]
        cmp r13b, 52
        jne sol_LBB9_87
        mov rdi, r12
        call _ZL4lastP9Card_Node
        mov r12, rax
        jmp sol_LBB9_96
sol_LBB9_87:
        mov qword[rbp - 80], rbx
        mov qword[rbp - 72], r14
        mov qword[rbp - 64], r15
        lea r15, [rbp - 56]
        mov rdi, r15
        call _ZL4takeRPKc
        mov ebx, eax
        mov rdi, r15
        call _ZL4takeRPKc
        mov r14d, eax
        mov rdi, r15
        lea rsi, [rbp - 43]
        call _ZL9read_rankRPKcPc
sol_LBB9_88:
        test r12, r12
        je sol_LBB9_93
        cmp bl, byte[r12]
        jne sol_LBB9_92
        cmp r14b, byte[r12 + 1]
        jne sol_LBB9_92
        cmp eax, dword[r12 + 4]
        je sol_LBB9_93
sol_LBB9_92:
        mov r12, qword[r12 + 16]
        jmp sol_LBB9_88
sol_LBB9_93:
        cmp r13b, 50
        mov rbx, qword[rbp - 80]
        jne sol_LBB9_95
        lea rdi, [rbp - 56]
        call _ZL4takeRPKc
        movsx ebx, al
        add ebx, -48
sol_LBB9_95:
        mov r15, qword[rbp - 64]
        mov r14, qword[rbp - 72]
sol_LBB9_96:
        and r13b, -2
        cmp r13b, 50
        sete al
        lea ecx, [rbx - 8]
        cmp ecx, -7
        setb cl
        test r12, r12
        je sol_LBB9_100
        and al, cl
        jne sol_LBB9_100
        lea rdi, [rbp - 56]
        call _ZL4takeRPKc
        test al, al
        jne sol_LBB9_100
        mov byte[_ZL9operation], 0
        mov rdi, r12
        mov esi, r14d
        mov edx, ebx
        call _ZL4moveP9Card_Nodeii
sol_LBB9_100:
        push 12
        pop r13
sol_LBB9_101:
        test r15b, 2
        push 10
        pop r14
        je sol_LBB9_25
        call click_event
        test eax, eax
        js sol_LBB9_25
        mov r12d, eax
        mov al, byte[_ZL3won]
        or al, byte[_ZL9operation]
        jne sol_LBB9_25
        movzx eax, r12w
        mov r15d, r12d
        shr r15d, 16
        lea edx, [r12 - 1966080]
        cmp edx, 3932159
        ja sol_LBB9_110
        lea ecx, [rax - 14]
        cmp ecx, 419
        ja sol_LBB9_110
        mov eax, ecx
        xor edx, edx
        mov cx, 35
        div cx
        movzx esi, ax
        add r15d, -30
        mov eax, r15d
        xor edx, edx
        push 30
        pop rcx
        div ecx
        imul ecx, eax, 12
        add ecx, esi
        lea rax, [islem]
sol_LBB9_107:
        mov rax, qword[rax]
        add ecx, -1
        jae sol_LBB9_113
        test rax, rax
        je sol_LBB9_113
        add rax, 16
        jmp sol_LBB9_107
sol_LBB9_110:
        cmp edx, 3932159
        ja sol_LBB9_117
        lea ecx, [rax - 450]
        cmp ecx, 195
        ja sol_LBB9_117
        call _ZL7collectv
        jmp sol_LBB9_25
sol_LBB9_113:
        test rax, rax
        je sol_LBB9_25
        cmp byte[rax + 8], 0
        je sol_LBB9_25
        mov qword[_ZL4held], rax
        and dword[_ZL6source], 0
sol_LBB9_116:
        lea rax, [sol_L_str_26]
        mov qword[_ZL6status], rax
        jmp sol_LBB9_25
sol_LBB9_117:
        lea ecx, [r12 - 6881280]
        cmp ecx, 18808831
        ja sol_LBB9_25
        add eax, -15
        cmp eax, 629
        ja sol_LBB9_25
        xor edx, edx
        mov cx, 90
        div cx
        inc eax
        movzx edi, ax
        call _ZL13select_columni
        cmp qword[_ZL4held], 0
        je sol_LBB9_121
        call _ZL5placev
        jmp sol_LBB9_25
sol_LBB9_121:
        cmp r12d, 8257536
        jb sol_LBB9_25
        mov r12d, dword[_ZL8selected]
        mov edi, r12d
        call _ZL6columni
        mov rbx, qword[rax + 16]
        test rbx, rbx
        je sol_LBB9_25
        mov rdi, rbx
        call _ZL7spacingP9Card_Node
        mov edx, 190
        sub edx, eax
        lea esi, [rax + 126]
sol_LBB9_124:
        mov rcx, rbx
        mov rbx, qword[rbx + 16]
        add edx, eax
        test rbx, rbx
        je sol_LBB9_126
        lea edi, [rsi + rax]
        cmp r15d, esi
        mov esi, edi
        jae sol_LBB9_124
sol_LBB9_126:
        cmp r15d, edx
        jae sol_LBB9_25
        cmp byte[rcx + 8], 0
        je sol_LBB9_25
        mov qword[_ZL5focus], rcx
        mov qword[_ZL4held], rcx
        mov dword[_ZL6source], r12d
        jmp sol_LBB9_116
sol_LBB9_129:
        mov edi, dword[_ZL8selected]
        inc edi
sol_LBB9_71:
        call _ZL13select_columni
sol_LBB9_144:
        cmp r14d, 31
        jne sol_LBB9_152
        mov rax, qword[islem]
        test rax, rax
        je sol_LBB9_152
        mov rcx, qword[_ZL4held]
        test rcx, rcx
        mov r15, r12
        je sol_LBB9_149
        cmp dword[_ZL6source], 0
        jne sol_LBB9_149
        mov rcx, qword[rcx + 16]
        test rcx, rcx
        jne sol_LBB9_150
sol_LBB9_149:
        mov rcx, rax
sol_LBB9_150:
        cmp byte[rcx + 8], 0
        je sol_LBB9_101
        mov qword[_ZL4held], rcx
        and dword[_ZL6source], 0
        lea rax, [sol_L_str_26]
        jmp sol_LBB9_64
sol_LBB9_152:
        cmp r14d, 33
        mov r15, r12
        jne sol_LBB9_154
        call _ZL7collectv
        jmp sol_LBB9_101
sol_LBB9_130:
        cmp bl, 57
        je sol_LBB9_143
        cmp r14d, 80
        je sol_LBB9_133
        cmp r14d, 72
        jne sol_LBB9_144
sol_LBB9_133:
        cmp qword[_ZL4held], 0
        jne sol_LBB9_144
        mov r15, qword[_ZL5focus]
        test r15, r15
        je sol_LBB9_144
        cmp r14d, 72
        jne sol_LBB9_140
        mov edi, dword[_ZL8selected]
        call _ZL6columni
        mov rcx, qword[rax + 16]
sol_LBB9_137:
        test rcx, rcx
        je sol_LBB9_142
        mov rax, rcx
        mov rcx, qword[rcx + 16]
        cmp rcx, r15
        jne sol_LBB9_137
        cmp byte[rax + 8], 0
        jne sol_LBB9_141
        jmp sol_LBB9_142
sol_LBB9_154:
        dec r14d
        cmp r14d, 4
        ja sol_LBB9_101
        and qword[_ZL4held], 0
        and dword[_ZL5typed], 0
        add bl, 47
        mov byte[_ZL9operation], bl
        mov byte[_ZL7command], 0
        lea rax, [sol_L_str_21]
        jmp sol_LBB9_64
sol_LBB9_140:
        mov rax, qword[r15 + 16]
        test rax, rax
        je sol_LBB9_144
sol_LBB9_141:
        mov qword[_ZL5focus], rax
sol_LBB9_142:
        cmp r14d, 57
        jne sol_LBB9_144
sol_LBB9_143:
        call _ZL5placev
        jmp sol_LBB9_144
sol_LBB9_156:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sol_LBB9_157:
        mov byte[r15 + r14], 0
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js sol_LBB9_19
        mov r15, rax
        xor r13d, r13d
        push 5
        pop r12
        push -1
        pop r14
sol_LBB9_159:
        cmp r13, 4096
        jg sol_LBB9_161
        lea rax, [_ZZL9load_filePKcE4file]
        lea rdx, [rax + r13]
        mov ecx, 4097
        sub rcx, r13
        mov rdi, r12
        mov rsi, r15
        xor r8d, r8d
        call native_call
        add r13, rax
        test rax, rax
        cmovs r13, r14
        jg sol_LBB9_159
sol_LBB9_161:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rax, [r13 - 4097]
        cmp rax, -4096
        jb sol_LBB9_19
        xor eax, eax
        lea rcx, [_ZZL9load_filePKcE4file]
sol_LBB9_163:
        cmp r13, rax
        je sol_LBB9_165
        cmp byte[rax + rcx], 0
        lea rax, [rax + 1]
        jne sol_LBB9_163
        jmp sol_LBB9_19
sol_LBB9_165:
        lea rsi, [_ZZL9load_filePKcE4file]
        mov byte[r13 + rsi], 0
        lea rdi, [_ZL4deck]
        call _ZN4Deck5parseEPKc
        test al, al
        je sol_LBB9_19
        cmp byte[rbx], 0
        jne sol_LBB9_24
        jmp sol_LBB9_23
_ZL3boxiiiij:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movsxd rsi, esi
        movsxd rdi, edi
        test ecx, ecx
        cmovle ecx, eax
        imul rsi, rsi, 2640
        lea rdi, [rsi + 4*rdi]
        lea rsi, [frame]
        add rsi, rdi
sol_LBB10_1:
        cmp rax, rcx
        je sol_LBB10_6
        xor edi, edi
sol_LBB10_3:
        cmp rdx, rdi
        je sol_LBB10_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp sol_LBB10_3
sol_LBB10_4:
        inc rax
        add rsi, 2640
        jmp sol_LBB10_1
sol_LBB10_6:
        pop rbp
        ret
_ZL4textiiPKcji:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, r8d
        mov dword[rbp - 60], ecx
        mov r14, rdx
        mov dword[rbp - 56], esi
        mov qword[rbp - 48], rdi
        call glyphs
        mov qword[rbp - 72], rax
        imul eax, ebx, 6
        mov qword[rbp - 80], rax
sol_LBB11_1:
        movzx eax, byte[r14]
        test rax, rax
        je sol_LBB11_11
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 80]
        add ecx, edx
        mov dword[rbp - 52], ecx
        cmp ecx, 660
        jg sol_LBB11_11
        mov qword[rbp - 88], r14
        lea r15, [rax + 8*rax]
        add r15, qword[rbp - 72]
        xor r14d, r14d
sol_LBB11_4:
        cmp r14, 9
        je sol_LBB11_12
        mov eax, r14d
        imul eax, ebx
        add eax, dword[rbp - 56]
        mov dword[rbp - 64], eax
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        mov r12d, eax
sol_LBB11_6:
        cmp r13d, 6
        je sol_LBB11_7
        movzx eax, byte[r15 + r14]
        bt eax, r13d
        jae sol_LBB11_10
        mov edi, r12d
        mov esi, dword[rbp - 64]
        mov edx, ebx
        mov ecx, ebx
        mov r8d, dword[rbp - 60]
        call _ZL3boxiiiij
sol_LBB11_10:
        inc r13d
        add r12d, ebx
        jmp sol_LBB11_6
sol_LBB11_7:
        inc r14
        jmp sol_LBB11_4
sol_LBB11_12:
        mov r14, qword[rbp - 88]
        inc r14
        mov eax, dword[rbp - 52]
        mov qword[rbp - 48], rax
        jmp sol_LBB11_1
sol_LBB11_11:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN4Deck5parseEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        lea r14, [rbp - 96]
        mov qword[r14], rsi
        mov qword[rbp - 56], rdi
        and dword[rdi + 356], 0
        xor r13d, r13d
        push 24
        pop rbx
        xor r12d, r12d
sol_LBB12_1:
        cmp r13d, 8
        je sol_LBB12_19
        mov eax, ebx
        test r13d, r13d
        je sol_LBB12_8
        push 7
        pop r15
sol_LBB12_4:
        dec r15d
        je sol_LBB12_7
        mov rdi, r14
        call _ZL4takeRPKc
        cmp al, 42
        je sol_LBB12_4
        jmp sol_LBB12_6
sol_LBB12_7:
        mov rdx, qword[rbp - 56]
        movsxd rax, dword[rdx + 356]
        lea ecx, [rax + 1]
        mov dword[rdx + 356], ecx
        imul rax, rax, 6
        mov byte[rdx + rax], 42
        mov eax, r13d
sol_LBB12_8:
        lea ecx, [rax - 1]
        mov dword[rbp - 60], ecx
        xor ecx, ecx
        mov qword[rbp - 88], r13
        mov qword[rbp - 72], rax
sol_LBB12_9:
        cmp ecx, eax
        je sol_LBB12_18
        mov dword[rbp - 44], ecx
        mov rbx, r12
        mov r12, qword[rbp - 56]
        movsxd rax, dword[r12 + 356]
        lea ecx, [rax + 1]
        mov dword[r12 + 356], ecx
        imul r15, rax, 6
        mov rdi, r14
        call _ZL4takeRPKc
        lea r13, [r12 + r15]
        add r13, 2
        mov byte[r13 - 2], al
        mov rdi, r14
        call _ZL4takeRPKc
        mov byte[r13 - 1], al
        movsx esi, al
        lea rdi, [_ZL5suits]
        call _ZL8index_ofPKcc
        mov r12d, eax
        mov rdi, r14
        mov rsi, r13
        call _ZL9read_rankRPKcPc
        mov ecx, eax
        xor eax, eax
        test r12d, r12d
        js sol_LBB12_20
        test ecx, ecx
        je sol_LBB12_20
        mov rax, qword[rbp - 56]
        add rax, r15
        mov al, byte[rax]
        mov edx, r12d
        lea rsi, [sol_L_str_6]
        cmp al, byte[rdx + rsi]
        jne sol_LBB12_6
        imul eax, r12d, 13
        add ecx, eax
        dec cl
        push 1
        pop rax
        shl rax, cl
        movzx ecx, cl
        bt rbx, rcx
        jb sol_LBB12_6
        mov r13, qword[rbp - 88]
        test r13d, r13d
        sete cl
        or rbx, rax
        mov qword[rbp - 80], rbx
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 60]
        sete al
        or al, cl
        mov rcx, qword[rbp - 56]
        mov byte[rcx + r15 + 5], al
        lea r15, [sol_L_str_8]
        lea rax, [sol_L_str_7]
        cmovne r15, rax
sol_LBB12_15:
        mov r12b, byte[r15]
        test r12b, r12b
        je sol_LBB12_17
        mov rdi, r14
        call _ZL4takeRPKc
        inc r15
        cmp al, r12b
        je sol_LBB12_15
        jmp sol_LBB12_6
sol_LBB12_17:
        mov ecx, dword[rbp - 44]
        inc ecx
        push 24
        pop rbx
        mov r12, qword[rbp - 80]
        mov rax, qword[rbp - 72]
        jmp sol_LBB12_9
sol_LBB12_18:
        inc r13d
        jmp sol_LBB12_1
sol_LBB12_6:
        xor eax, eax
sol_LBB12_20:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sol_LBB12_19:
        lea rdi, [rbp - 96]
        call _ZL4takeRPKc
        test al, al
        sete al
        jmp sol_LBB12_20
_ZL7restartv:
        push rbp
        mov rbp, rsp
        lea rdi, [islem]
        call _ZN4List6createEv
        push 1
        pop rdi
        call _ZL13select_columni
        and dword[_ZL5score], 0
        xor eax, eax
        and qword[_ZL4held], 0
        mov byte[_ZL3won], al
        mov byte[_ZL9operation], al
        lea rax, [sol_L_str_9]
        mov qword[_ZL6status], rax
        pop rbp
        ret
_ZL4takeRPKc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        inc rcx
        mov rdx, 4294977024
sol_LBB14_1:
        movzx eax, byte[rcx - 1]
        cmp rax, 32
        ja sol_LBB14_4
        bt rdx, rax
        jae sol_LBB14_3
        mov qword[rdi], rcx
        inc rcx
        jmp sol_LBB14_1
sol_LBB14_3:
        test rax, rax
        je sol_LBB14_5
sol_LBB14_4:
        mov qword[rdi], rcx
        movzx ecx, byte[rcx - 1]
        lea eax, [rcx - 97]
        lea edx, [rcx - 32]
        cmp al, 26
        movzx eax, dl
        cmovae eax, ecx
sol_LBB14_5:
        pop rbp
        ret
_ZL8index_ofPKcc:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push -1
        pop rax
sol_LBB15_1:
        mov dl, byte[rdi + rcx]
        test dl, dl
        je sol_LBB15_5
        cmp dl, sil
        je sol_LBB15_4
        inc rcx
        jmp sol_LBB15_1
sol_LBB15_4:
        mov eax, ecx
sol_LBB15_5:
        pop rbp
        ret
_ZL9read_rankRPKcPc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZL4takeRPKc
        mov byte[rbx], al
        and word[rbx + 1], 0
        cmp al, 49
        jne sol_LBB16_3
        mov rcx, qword[r14]
        cmp byte[rcx], 48
        jne sol_LBB16_3
        lea rax, [rcx + 1]
        mov qword[r14], rax
        mov al, byte[rcx]
        mov byte[rbx + 1], al
        push 10
        pop rax
        jmp sol_LBB16_4
sol_LBB16_3:
        movsx esi, al
        lea rdi, [_ZL5ranks]
        call _ZL8index_ofPKcc
        inc eax
sol_LBB16_4:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL13select_columni:
        lea eax, [rdi - 8]
        cmp eax, -7
        jb sol_LBB17_2
        push rbp
        mov rbp, rsp
        mov dword[_ZL8selected], edi
        call _ZL6columni
        mov rdi, qword[rax + 16]
        call _ZL4lastP9Card_Node
        mov qword[_ZL5focus], rax
        pop rbp
sol_LBB17_2:
        ret
_ZL4lastP9Card_Node:
        test rdi, rdi
        je sol_LBB18_1
        push rbp
        mov rbp, rsp
sol_LBB18_4:
        mov rax, rdi
        mov rdi, qword[rdi + 16]
        test rdi, rdi
        jne sol_LBB18_4
        pop rbp
        ret
sol_LBB18_1:
        xor eax, eax
        ret
_ZL6columni:
        push rbp
        mov rbp, rsp
        lea rcx, [islem+16]
sol_LBB19_1:
        mov rax, qword[rcx]
        lea rcx, [rax + 8]
        dec edi
        jne sol_LBB19_1
        pop rbp
        ret
_ZL4faceiiiiP9Card_Nodeb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13, r8
        mov r12d, ecx
        mov r15d, edx
        mov r14d, esi
        mov ebx, edi
        mov dword[rbp - 48], r9d
        test r9d, r9d
        mov eax, 16768376
        mov r8d, 1066551
        cmovne r8d, eax
        call _ZL3boxiiiij
        test r13, r13
        je sol_LBB20_4
        mov qword[rbp - 64], r12
        cmp byte[r13 + 8], 0
        je sol_LBB20_5
        cmp byte[r13], 82
        mov eax, 11936318
        mov ecx, 1648180
        cmove ecx, eax
        mov dword[rbp - 52], ecx
        lea edi, [rbx + 2]
        lea esi, [r14 + 2]
        lea edx, [r15 - 4]
        mov rax, qword[rbp - 64]
        lea ecx, [rax - 4]
        cmp byte[rbp - 48], 0
        mov eax, 16771235
        mov r8d, 16449519
        cmovne r8d, eax
        mov dword[rbp - 48], esi
        call _ZL3boxiiiij
        movsxd rcx, dword[r13 + 4]
        lea rax, [_ZL5ranks]
        mov al, byte[rcx + rax - 1]
        mov byte[rbp - 44], al
        mov al, byte[r13 + 1]
        and word[rbp - 42], 0
        mov byte[rbp - 43], al
        cmp rcx, 10
        jne sol_LBB20_8
        mov word[rbp - 44], 12337
        mov byte[rbp - 42], al
        test al, al
        push -24
        pop rax
        push -36
        pop r12
        cmove r12d, eax
        jmp sol_LBB20_9
sol_LBB20_4:
        add ebx, 2
        add r14d, 2
        add r15d, -4
        add r12d, -4
        mov edi, ebx
        mov esi, r14d
        mov edx, r15d
        mov ecx, r12d
        mov r8d, 1527869
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL3boxiiiij
sol_LBB20_5:
        lea edi, [rbx + 1]
        lea esi, [r14 + 1]
        lea edx, [r15 - 2]
        mov rcx, qword[rbp - 64]
        add ecx, -2
        mov r8d, 6326954
        call _ZL3boxiiiij
        add r15d, -6
        add r14d, 5
        push 5
        pop r13
        push 3
        pop r12
sol_LBB20_6:
        cmp r13d, r15d
        jge sol_LBB20_15
        lea edi, [rbx + r13]
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 11653608
        call _ZL3boxiiiij
        add r13d, 7
        jmp sol_LBB20_6
sol_LBB20_8:
        push -24
        pop r12
sol_LBB20_9:
        mov rax, qword[rbp - 64]
        cmp eax, 31
        jg sol_LBB20_11
        add ebx, 7
        push 8
        jmp sol_LBB20_13
sol_LBB20_11:
        lea edi, [rbx + 6]
        lea rdx, [rbp - 44]
        push 1
        pop r8
        mov esi, dword[rbp - 48]
        mov r13d, dword[rbp - 52]
        mov ecx, r13d
        call _ZL4textiiPKcji
        add r12d, r15d
        push 2
        pop r8
        mov eax, r12d
        cdq
        idiv r8d
        lea edi, [rax + rbx]
        lea esi, [r14 + 23]
        lea rdx, [rbp - 44]
        mov ecx, r13d
        call _ZL4textiiPKcji
        cmp dword[rbp - 64], 64
        jb sol_LBB20_15
        add ebx, r15d
        add ebx, -24
        push 51
sol_LBB20_13:
        pop rsi
        add esi, r14d
        lea rdx, [rbp - 44]
        push 1
        pop r8
        mov edi, ebx
        mov ecx, dword[rbp - 52]
        call _ZL4textiiPKcji
sol_LBB20_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7spacingP9Card_Node:
        push rbp
        mov rbp, rsp
        push -1
        pop rcx
sol_LBB21_1:
        test rdi, rdi
        je sol_LBB21_3
        mov rdi, qword[rdi + 16]
        inc ecx
        jmp sol_LBB21_1
sol_LBB21_3:
        lea eax, [rcx + 1]
        cmp eax, 10
        jae sol_LBB21_5
        push 24
        pop rax
        jmp sol_LBB21_6
sol_LBB21_5:
        mov eax, 192
        xor edx, edx
        div ecx
sol_LBB21_6:
        pop rbp
        ret
_ZL5placev:
        push rbp
        mov rbp, rsp
        mov rdi, qword[_ZL4held]
        mov edx, dword[_ZL8selected]
        test rdi, rdi
        je sol_LBB22_1
        mov esi, dword[_ZL6source]
        cmp esi, edx
        jne sol_LBB22_8
        and qword[_ZL4held], 0
        lea rax, [sol_L_str_20]
        jmp sol_LBB22_6
sol_LBB22_1:
        mov rax, qword[_ZL5focus]
        test rax, rax
        je sol_LBB22_7
        cmp byte[rax + 8], 0
        je sol_LBB22_7
        mov qword[_ZL4held], rax
        mov dword[_ZL6source], edx
        lea rax, [sol_L_str_26]
sol_LBB22_6:
        mov qword[_ZL6status], rax
sol_LBB22_7:
        pop rbp
        ret
sol_LBB22_8:
        pop rbp
        jmp _ZL4moveP9Card_Nodeii
_ZL7collectv:
        mov rdi, qword[_ZL4held]
        test rdi, rdi
        je sol_LBB23_2
        mov esi, dword[_ZL6source]
        xor edx, edx
        jmp _ZL4moveP9Card_Nodeii
sol_LBB23_2:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[_ZL8selected]
        mov edi, ebx
        call _ZL6columni
        mov rdi, qword[rax + 16]
        call _ZL4lastP9Card_Node
        mov rdi, rax
        mov esi, ebx
        xor edx, edx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL4moveP9Card_Nodeii
_ZL4moveP9Card_Nodeii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [sol_L_str_23]
        test rdi, rdi
        je sol_LBB24_8
        mov r14, rdi
        cmp byte[rdi + 8], 0
        je sol_LBB24_8
        mov ebx, edx
        mov r12d, esi
        test esi, esi
        je sol_LBB24_4
        cmp r12d, ebx
        je sol_LBB24_8
sol_LBB24_4:
        test r12d, r12d
        je sol_LBB24_10
        test ebx, ebx
        jne sol_LBB24_10
        cmp qword[r14 + 16], 0
        je sol_LBB24_11
        lea rax, [sol_L_str_24]
        jmp sol_LBB24_8
sol_LBB24_10:
        test ebx, ebx
        je sol_LBB24_11
        mov edi, ebx
        call _ZL6columni
        mov r15, rax
        lea rax, [sol_L_str_3]
        mov qword[_ZL6status], rax
        mov r13b, byte[r14 + 1]
        test r12d, r12d
        jne sol_LBB24_16
        jmp sol_LBB24_20
sol_LBB24_11:
        mov r13b, byte[r14 + 1]
        movsx esi, r13b
        lea rdi, [_ZL5suits]
        mov dword[rbp - 44], esi
        call _ZL8index_ofPKcc
        lea r15, [islem+8]
sol_LBB24_12:
        mov r15, qword[r15]
        test eax, eax
        jle sol_LBB24_18
        add r15, 8
        dec eax
        jmp sol_LBB24_12
sol_LBB24_18:
        lea rax, [sol_L_str_3]
        mov qword[_ZL6status], rax
        test r12d, r12d
        je sol_LBB24_19
        test ebx, ebx
        je sol_LBB24_17
sol_LBB24_16:
        movsx ecx, byte[r14]
        mov r9d, dword[r14 + 4]
        movsx r8d, r13b
        lea rdi, [islem]
        mov esi, r12d
        mov edx, ebx
        call _ZN4List12BoardToBoardEiicci
        jmp sol_LBB24_22
sol_LBB24_19:
        test ebx, ebx
        je sol_LBB24_21
sol_LBB24_20:
        movsx edx, byte[r14]
        mov r8d, dword[r14 + 4]
        movsx ecx, r13b
        lea rdi, [islem]
        mov esi, ebx
        call _ZN4List10TopToBoardEicci
        jmp sol_LBB24_22
sol_LBB24_17:
        lea rdi, [islem]
        mov esi, r12d
        call _ZN4List17BoardToFoundationEi
        jmp sol_LBB24_22
sol_LBB24_21:
        movsx esi, byte[r14]
        mov ecx, dword[r14 + 4]
        lea rdi, [islem]
        mov edx, dword[rbp - 44]
        call _ZN4List15TopToFoundationEcci
sol_LBB24_22:
        add r15, 16
sol_LBB24_23:
        mov rax, qword[r15]
        test rax, rax
        je sol_LBB24_9
        lea r15, [rax + 16]
        cmp rax, r14
        jne sol_LBB24_23
        and qword[_ZL4held], 0
        xor eax, eax
        test ebx, ebx
        sete al
        lea eax, [rax + 4*rax]
        mov ecx, dword[_ZL5score]
        lea eax, [rcx + rax + 5]
        mov dword[_ZL5score], eax
        jne sol_LBB24_27
        mov ebx, dword[_ZL8selected]
sol_LBB24_27:
        mov edi, ebx
        call _ZL13select_columni
        mov rax, qword[islem]
        test rax, rax
        sete byte[islem+1544]
        mov byte[islem+1545], 1
        lea rdx, [islem+16]
        mov cl, 1
sol_LBB24_28:
        mov rdx, qword[rdx]
        test rdx, rdx
        je sol_LBB24_29
        cmp qword[rdx + 16], 0
        je sol_LBB24_33
        mov byte[islem+1545], 0
        xor ecx, ecx
sol_LBB24_33:
        add rdx, 8
        jmp sol_LBB24_28
sol_LBB24_29:
        test rax, rax
        sete al
        test cl, cl
        setne cl
        and cl, al
        mov byte[_ZL3won], cl
        je sol_LBB24_9
        lea rax, [sol_L_str_25]
sol_LBB24_8:
        mov qword[_ZL6status], rax
sol_LBB24_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sol_L_str:
        db 84,111,112,32,108,105,115,116,32,105,115,32,101,109,112,116,121,44,32,121,111,117,32,99,97,110,110,111,116,32,109,97,107,101,32,116,104,105,115,32,109,111,118,101,46,0
sol_L_str_1:
        db 69,110,116,101,114,101,100,32,99,97,114,100,32,105,115,32,110,111,116,32,105,110,32,116,104,101,32,116,111,112,32,108,105,115,116,33,0
sol_L_str_2:
        db 77,111,118,101,109,101,110,116,32,105,115,32,115,117,99,99,101,115,115,102,117,108,33,0
sol_L_str_3:
        db 87,114,111,110,103,32,77,111,118,101,109,101,110,116,33,0
sol_L_str_4:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,100,101,97,108,32,111,114,32,116,104,101,32,99,97,114,100,115,32,97,114,101,32,105,110,118,97,108,105,100,46,0
sol_L_str_5:
        db 80,114,101,115,115,32,82,32,102,111,114,32,116,104,101,32,111,114,105,103,105,110,97,108,32,100,101,97,108,32,111,114,32,69,115,99,32,116,111,32,113,117,105,116,46,0
_ZL5suits:
        db 83,72,68,67,0
sol_L_str_6:
        db 66,82,82,66,0
sol_L_str_7:
        db 85,80,0
sol_L_str_8:
        db 68,79,87,78,0
_ZL5ranks:
        db 65,50,51,52,53,54,55,56,57,84,74,81,75,0
sol_L_str_9:
        db 67,104,111,111,115,101,32,97,110,121,32,116,111,112,32,99,97,114,100,32,111,114,32,97,32,102,97,99,101,45,117,112,32,114,117,110,32,111,110,32,116,104,101,32,98,111,97,114,100,46,0
sol_L_str_10:
        db 84,79,80,32,76,73,83,84,32,32,32,32,83,32,116,111,32,99,121,99,108,101,44,32,111,114,32,99,108,105,99,107,32,97,32,99,97,114,100,0
sol_L_str_11:
        db 70,79,85,78,68,65,84,73,79,78,83,0
sol_L_str_12:
        db 83,99,111,114,101,0
sol_L_str_13:
        db 49,32,32,84,111,112,32,116,111,32,102,111,117,110,100,97,116,105,111,110,58,32,32,99,111,108,111,114,32,115,117,105,116,32,114,97,110,107,0
sol_L_str_14:
        db 50,32,32,84,111,112,32,116,111,32,98,111,97,114,100,58,32,32,99,111,108,111,114,32,115,117,105,116,32,114,97,110,107,32,100,101,115,116,105,110,97,116,105,111,110,0
sol_L_str_15:
        db 51,32,32,66,111,97,114,100,32,116,111,32,98,111,97,114,100,58,32,32,115,111,117,114,99,101,32,100,101,115,116,105,110,97,116,105,111,110,32,99,111,108,111,114,32,115,117,105,116,32,114,97,110,107,0
sol_L_str_16:
        db 52,32,32,66,111,97,114,100,32,116,111,32,102,111,117,110,100,97,116,105,111,110,58,32,32,115,111,117,114,99,101,0
sol_L_str_17:
        db 62,0
sol_L_str_18:
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,32,83,112,97,99,101,32,112,105,99,107,47,112,108,97,99,101,32,32,32,70,32,99,111,108,108,101,99,116,32,32,32,84,97,98,32,99,97,110,99,101,108,32,32,32,82,32,114,101,115,116,97,114,116,32,32,32,69,115,99,32,113,117,105,116,0
sol_L_str_19:
        db 49,32,84,111,112,32,116,111,32,102,111,117,110,100,97,116,105,111,110,32,32,32,50,32,84,111,112,32,116,111,32,98,111,97,114,100,32,32,32,51,32,66,111,97,114,100,32,116,111,32,98,111,97,114,100,32,32,32,52,32,66,111,97,114,100,32,116,111,32,102,111,117,110,100,97,116,105,111,110,0
sol_L_str_20:
        db 83,101,108,101,99,116,105,111,110,32,99,97,110,99,101,108,108,101,100,46,0
sol_L_str_21:
        db 84,121,112,101,32,116,104,101,32,102,105,101,108,100,115,44,32,116,104,101,110,32,69,110,116,101,114,46,32,84,97,98,32,99,97,110,99,101,108,115,46,0
sol_L_str_22:
        db 67,104,101,99,107,32,116,104,101,32,99,97,114,100,32,97,110,100,32,99,111,108,117,109,110,32,110,117,109,98,101,114,115,46,0
sol_L_str_23:
        db 80,105,99,107,32,97,32,102,97,99,101,45,117,112,32,99,97,114,100,32,97,110,100,32,97,32,100,105,102,102,101,114,101,110,116,32,100,101,115,116,105,110,97,116,105,111,110,46,0
sol_L_str_24:
        db 79,110,108,121,32,116,104,101,32,108,97,115,116,32,98,111,97,114,100,32,99,97,114,100,32,99,97,110,32,103,111,32,116,111,32,97,32,102,111,117,110,100,97,116,105,111,110,46,0
sol_L_str_25:
        db 89,79,85,32,87,73,78,33,32,32,32,80,114,101,115,115,32,82,32,116,111,32,112,108,97,121,32,97,103,97,105,110,46,0
sol_L_str_26:
        db 83,112,97,99,101,32,112,108,97,99,101,115,32,116,104,101,32,115,101,108,101,99,116,105,111,110,46,32,70,32,99,111,108,108,101,99,116,115,32,97,32,115,105,110,103,108,101,32,99,97,114,100,46,32,84,97,98,32,99,97,110,99,101,108,115,46,0
virtual at sol_bss
        align 8
islem:
        rb 1552
        align 4
_ZL4deck:
        rb 364
        align 8
_ZL6status:
        rb 8
        align 16
_ZZL9load_filePKcE4file:
        rb 4097
        align 16
_ZZL9load_filePKcE4path:
        rb 4096
        align 4
_ZL5score:
        rb 4
        align 1
_ZL3won:
        rb 1
        align 8
_ZL4held:
        rb 8
        align 1
_ZL9operation:
        rb 1
        align 4
_ZL8selected:
        rb 4
        align 8
_ZL5focus:
        rb 8
        align 16
_ZL7command:
        rb 32
        align 4
_ZL5typed:
        rb 4
        align 4
_ZL6source:
        rb 4
assert $ <= 0x1007ef000
end virtual
