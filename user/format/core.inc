; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov dword[_ZL4slot], 9
        call _ZL9next_slotv
        test rbx, rbx
        je cmm_LBB0_9
        mov al, byte[rbx]
        test al, al
        je cmm_LBB0_9
        xor ecx, ecx
        lea rdx, [_ZL5image]
cmm_LBB0_3:
        test al, al
        je cmm_LBB0_6
        cmp rcx, 126
        ja cmm_LBB0_6
        mov byte[rcx + rdx], al
        mov al, byte[rbx + rcx + 1]
        inc rcx
        jmp cmm_LBB0_3
cmm_LBB0_6:
        mov byte[rcx + rdx], 0
        cmp byte[rbx + rcx], 0
        je cmm_LBB0_8
        mov byte[_ZL5image], 0
cmm_LBB0_8:
        mov byte[_ZL9temporary], 0
cmm_LBB0_9:
        cmp dword[cmm_frame_pixels], 146400
        jae cmm_LBB0_10
cmm_LBB0_54:
        call _ZL11ExitProcessv
cmm_LBB0_10:
        push 16
        pop rbx
        push 38
        pop r15
        mov r14b, 1
cmm_LBB0_11:
        cmp dword[frame_w], 400
        jne cmm_LBB0_15
        cmp dword[frame_h], 366
        jne cmm_LBB0_15
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_15
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_17
cmm_LBB0_15:
        mov edx, 23986576
        mov ecx, 5767268
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_54
        mov byte[_ZL8cmm_left], r14b
        mov byte[_ZL7cmm_top], r14b
        mov dword[frame_w], 400
        mov dword[frame_h], 366
cmm_LBB0_17:
        push 13
        pop rdi
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        push 23
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov ecx, 366
        mov r8d, 15330801
        call _ZL7DrawBariiiij
        mov edi, ebx
        push 14
        pop rsi
        lea rdx, [cmm_L_str_1]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        movzx r13d, byte[_ZL9temporary]
        push 7
        pop rdi
        mov esi, ebx
        mov edx, r15d
        mov ecx, 174
        lea r8, [cmm_L_str_2]
        mov r9d, r13d
        call _ZL6buttoniiiiPKcb
        mov r12d, r13d
        xor r12d, 1
        push 2
        pop rdi
        mov esi, 202
        mov edx, r15d
        mov ecx, 180
        lea r8, [cmm_L_str_3]
        mov r9d, r12d
        call _ZL6buttoniiiiPKcb
        test r12d, r12d
        jne cmm_LBB0_19
        push 10
        pop rdi
        mov esi, ebx
        push 72
        pop rdx
        mov ecx, 366
        lea r8, [_ZL6target]
        xor r9d, r9d
        call _ZL6buttoniiiiPKcb
        jmp cmm_LBB0_20
cmm_LBB0_19:
        push 11
        pop rdi
        mov esi, ebx
        push 72
        pop rdx
        mov ecx, 366
        lea r8, [_ZL5image]
        call _ZL3boxiiiiPKc
cmm_LBB0_20:
        mov edi, ebx
        push 112
        pop rsi
        lea rdx, [cmm_L_str_4]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        push 3
        pop rdi
        mov esi, 228
        push 108
        pop rdx
        mov ecx, 154
        lea r8, [_ZL9size_text]
        call _ZL3boxiiiiPKc
        mov edi, ebx
        mov esi, 146
        lea rdx, [cmm_L_str_5]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        mov edi, 232
        mov esi, 146
        lea rdx, [cmm_L_str_6]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        mov edi, ebx
        mov esi, 178
        lea rdx, [cmm_L_str_7]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        mov edi, ebx
        mov esi, 210
        lea rdx, [cmm_L_str_8]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        test r13b, r13b
        je cmm_LBB0_22
        mov edi, 232
        mov esi, 178
        lea rdx, [cmm_L_str_17]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        mov edi, 232
        mov esi, 210
        lea rdx, [cmm_L_str_9]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        mov edi, ebx
        mov esi, 246
        lea rdx, [cmm_L_str_10]
        mov ecx, 2105376
        call _ZL4textiiPKcj
        jmp cmm_LBB0_23
cmm_LBB0_22:
        mov eax, dword[_ZL4unit]
        lea rcx, [_ZL5units.rel]
        movsxd r8, dword[rcx + 4*rax]
        add r8, rcx
        push 5
        pop rdi
        mov esi, 228
        mov edx, 174
        mov ecx, 154
        xor r9d, r9d
        call _ZL6buttoniiiiPKcb
        push 4
        pop rdi
        mov esi, 228
        mov edx, 206
        mov ecx, 154
        lea r8, [_ZL6volume]
        call _ZL3boxiiiiPKc
        cmp byte[_ZL9partition], 0
        lea r8, [cmm_L_str_12]
        lea rax, [cmm_L_str_11]
        cmovne r8, rax
        push 6
        pop rdi
        mov esi, ebx
        mov edx, 238
        mov ecx, 366
        xor r9d, r9d
        call _ZL6buttoniiiiPKcb
cmm_LBB0_23:
        mov rdx, qword[_ZL7message]
        mov edi, ebx
        mov esi, 276
        mov ecx, 2383505
        call _ZL4textiiPKcj
        cmp byte[_ZL7confirm], 0
        lea r8, [cmm_L_str_14]
        lea rax, [cmm_L_str_13]
        cmovne r8, rax
        lea r12, [cmm_L_str_16]
        lea rax, [cmm_L_str_15]
        cmovne r12, rax
        push 8
        pop rdi
        mov esi, ebx
        mov edx, 308
        mov ecx, 174
        push 1
        pop r9
        call _ZL6buttoniiiiPKcb
        push 9
        pop rdi
        mov esi, 202
        mov edx, 308
        mov ecx, 180
        mov r8, r12
        xor r9d, r9d
        call _ZL6buttoniiiiPKcb
        push -1
        pop rdi
        call _ZL16WaitEventTimeoutl
        cmp eax, 3
        je cmm_LBB0_53
        cmp eax, 2
        jne cmm_LBB0_11
        call _ZL6GetKeyv
        mov r13d, dword[_ZL12key_scancode]
        test r13b, r13b
        js cmm_LBB0_11
        cmp r13d, 28
        je cmm_LBB0_29
        cmp r13d, 1
        jne cmm_LBB0_30
        push 9
        pop rdi
        call _ZL6actioni
        jmp cmm_LBB0_11
cmm_LBB0_53:
        movzx edi, word[_ZL8cmm_last]
        call _ZL6actioni
        jmp cmm_LBB0_11
cmm_LBB0_29:
        call _ZL6submitv
        jmp cmm_LBB0_11
cmm_LBB0_30:
        cmp byte[_ZL7confirm], 0
        jne cmm_LBB0_11
        cmp r13d, 15
        jne cmm_LBB0_33
        mov eax, dword[_ZL5field]
        push 3
        pop rcx
        cmp eax, ecx
        push 11
        pop rdi
        push 4
        pop rdx
        cmove edi, edx
        cmp eax, 11
        cmove edi, ecx
        cmp byte[_ZL9temporary], 0
        cmovne edi, ecx
        call _ZL6actioni
        jmp cmm_LBB0_11
cmm_LBB0_33:
        test byte[_ZL7cmm_key+5], 4
        jne cmm_LBB0_34
        mov r8d, dword[_ZL5field]
        cmp r8d, 4
        lea rdi, [_ZL5image]
        lea rax, [_ZL6volume]
        cmove rdi, rax
        push 127
        pop r12
        push 11
        pop rax
        cmove r12d, eax
        cmp r8d, 3
        lea rax, [_ZL9size_text]
        cmove rdi, rax
        push 4
        pop rax
        cmove r12d, eax
        xor eax, eax
        cmp byte[_ZL11replace_all], 1
        jne cmm_LBB0_38
        mov qword[rbp - 56], rdi
        mov rdi, qword[rbp - 56]
        mov dword[rbp - 44], r8d
        call _ZL10cmm_lengthPKc
        mov r8d, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
cmm_LBB0_38:
        cmp r13d, 83
        je cmm_LBB0_40
        cmp r13d, 14
        jne cmm_LBB0_41
cmm_LBB0_40:
        sub eax, 1
        mov ecx, 0
        cmovb eax, ecx
cmm_LBB0_52:
        cdqe
        mov byte[rdi + rax], 0
        mov byte[_ZL11replace_all], 1
        jmp cmm_LBB0_11
cmm_LBB0_34:
        cmp r13d, 30
        jne cmm_LBB0_11
        mov byte[_ZL11replace_all], 0
        jmp cmm_LBB0_11
cmm_LBB0_41:
        movzx edx, byte[_ZL9key_ascii]
        lea ecx, [rdx - 32]
        cmp cl, 94
        ja cmm_LBB0_11
        cmp eax, r12d
        jge cmm_LBB0_11
        cmp r8d, 3
        sete cl
        lea esi, [rdx - 58]
        cmp sil, -10
        setb sil
        test cl, sil
        jne cmm_LBB0_11
        cmp r8d, 4
        jne cmm_LBB0_45
        lea esi, [rdx - 97]
        lea ecx, [rdx - 32]
        cmp sil, 26
        cmovae ecx, edx
        lea edx, [rcx - 65]
        cmp edx, 26
        setb dl
        lea esi, [rcx - 48]
        cmp esi, 10
        setb sil
        or sil, dl
        jne cmm_LBB0_51
        cmp ecx, 45
        je cmm_LBB0_51
        cmp ecx, 95
        je cmm_LBB0_51
        test eax, eax
        je cmm_LBB0_11
        cmp ecx, 32
        push 32
        pop rcx
        jne cmm_LBB0_11
        jmp cmm_LBB0_51
cmm_LBB0_45:
        mov ecx, edx
cmm_LBB0_51:
        movsxd rdx, eax
        inc eax
        mov byte[rdi + rdx], cl
        jmp cmm_LBB0_52
_ZL9next_slotv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rcx, rax
        push 11
        pop rsi
        mov edx, dword[_ZL4slot]
        push 10
        pop rdi
cmm_LBB1_1:
        dec esi
        je cmm_LBB1_3
        inc edx
        mov eax, edx
        xor edx, edx
        div edi
        mov dword[_ZL4slot], edx
        bt ecx, edx
        jb cmm_LBB1_1
cmm_LBB1_3:
        add dl, 48
        mov byte[_ZL6target+4], dl
        pop rbp
        ret
_ZL6actioni:
        push rbp
        mov rbp, rsp
        mov eax, edi
        and eax, 65527
        cmp eax, 1
        jne cmm_LBB2_3
        cmp byte[_ZL7confirm], 0
        je cmm_LBB2_17
        mov byte[_ZL7confirm], 0
        lea rax, [cmm_L_str_35]
        mov qword[_ZL7message], rax
        jmp cmm_LBB2_16
cmm_LBB2_3:
        cmp edi, 8
        jne cmm_LBB2_4
        pop rbp
        jmp _ZL6submitv
cmm_LBB2_4:
        mov byte[_ZL7confirm], 0
        lea rcx, [cmm_L_str_43]
        mov qword[_ZL7message], rcx
        cmp di, 2
        je cmm_LBB2_9
        cmp edi, 5
        je cmm_LBB2_11
        cmp edi, 6
        je cmm_LBB2_12
        cmp edi, 10
        je cmm_LBB2_10
        cmp edi, 7
        jne cmm_LBB2_13
cmm_LBB2_9:
        xor eax, eax
        cmp edi, 7
        sete byte[_ZL9temporary]
        setne al
        lea eax, [8*rax + 3]
        mov dword[_ZL5field], eax
        jmp cmm_LBB2_15
cmm_LBB2_11:
        mov eax, dword[_ZL4unit]
        inc eax
        and eax, 7
        mov dword[_ZL4unit], eax
        jmp cmm_LBB2_15
cmm_LBB2_10:
        call _ZL9next_slotv
        jmp cmm_LBB2_15
cmm_LBB2_12:
        xor byte[_ZL9partition], 1
        jmp cmm_LBB2_15
cmm_LBB2_13:
        cmp eax, 3
        setne al
        cmp edi, 4
        setne cl
        test cl, al
        jne cmm_LBB2_15
        mov dword[_ZL5field], edi
cmm_LBB2_15:
        mov byte[_ZL11replace_all], 0
cmm_LBB2_16:
        pop rbp
        ret
cmm_LBB2_17:
        call _ZL11ExitProcessv
_ZL4textiiPKcj:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov edx, ecx
        mov rcx, rax
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL6buttoniiiiPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, r8
        mov r14d, edx
        mov r15d, esi
        mov eax, edi
        test r9d, r9d
        mov edx, 2383505
        mov r8d, 13884646
        cmovne r8d, edx
        mov edx, 16777215
        mov r12d, 2105376
        cmovne r12d, edx
        mov edi, esi
        mov esi, r14d
        mov edx, ecx
        mov ecx, eax
        call _ZL12DefineButtoniiiijj
        add r15d, 8
        add r14d, 4
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        mov ecx, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL4textiiPKcj
_ZL3boxiiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r8
        mov r13d, ecx
        mov ebx, edx
        mov r14d, esi
        mov r12d, edi
        mov rdi, r8
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        lea eax, [r13 - 12]
        mov rdx, r13
        shr eax, 3
        xor ecx, ecx
        mov qword[rbp - 48], r15
        sub r15d, eax
        cmovle r15d, ecx
        test byte[_ZL11replace_all], 1
        mov eax, 16777215
        mov r8d, 13165823
        cmovne r8d, eax
        mov r13d, dword[_ZL5field]
        cmp r13d, r12d
        cmovne r8d, eax
        mov edi, r14d
        mov esi, ebx
        mov ecx, r12d
        call _ZL12DefineButtoniiiijj
        lea edi, [r14 + 4]
        add ebx, 4
        mov rax, qword[rbp - 56]
        lea rdx, [r15 + rax]
        mov esi, ebx
        mov ecx, 2105376
        call _ZL4textiiPKcj
        cmp r13d, r12d
        jne cmm_LBB5_1
        mov rax, qword[rbp - 48]
        sub eax, r15d
        lea edi, [r14 + 8*rax]
        add edi, 5
        push 1
        pop rdx
        push 16
        pop rcx
        mov esi, ebx
        mov r8d, 2383505
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB5_1:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL7DrawBariiiij:
        test edx, edx
        jle cmm_LBB7_4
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
cmm_LBB7_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB7_6
        jmp cmm_LBB7_3
cmm_LBB7_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB7_6:
        cmp r11, rdx
        jl cmm_LBB7_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB7_2
cmm_LBB7_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB7_4:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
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
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB8_12
        cmp r12d, eax
        jge cmm_LBB8_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB8_5:
        cmp rdx, 16
        je cmm_LBB8_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB8_7:
        cmp r14d, 8
        je cmm_LBB8_8
        bt r15d, r14d
        jae cmm_LBB8_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call _ZL7DrawBariiiij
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
        add r12d, 8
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
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rsi, [_ZL11cmm_buttons+16]
        xor edx, edx
cmm_LBB9_1:
        cmp rax, rdx
        je cmm_LBB9_4
        cmp dword[rsi], ecx
        je cmm_LBB9_5
        inc rdx
        add rsi, 20
        jmp cmm_LBB9_1
cmm_LBB9_4:
        mov edx, eax
cmm_LBB9_5:
        cmp edx, 512
        jne cmm_LBB9_6
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB9_6:
        cmp edx, eax
        jne cmm_LBB9_8
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB9_8:
        mov eax, edx
        imul rax, rax, 20
        lea rdx, [_ZL11cmm_buttons]
        mov dword[rax + rdx], r14d
        mov dword[rax + rdx + 4], ebx
        mov dword[rax + rdx + 8], r15d
        mov dword[rax + rdx + 12], 24
        mov dword[rax + rdx + 16], ecx
        push 24
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov edx, r15d
        call _ZL7DrawBariiiij
        lea eax, [r15 - 1]
        mov dword[rbp - 44], eax
        push 1
        pop r13
        mov edi, r14d
        mov esi, ebx
        mov edx, r15d
        mov ecx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea r12d, [rbx + 1]
        push 22
        pop rcx
        mov edi, r14d
        mov esi, r12d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r15 + r14]
        dec edi
        push 23
        pop rcx
        mov esi, r12d
        mov edx, r13d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        add ebx, 23
        mov edi, r14d
        mov esi, ebx
        mov edx, dword[rbp - 44]
        mov ecx, r13d
        mov r8d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB10_1
        push -1
        pop rax
cmm_LBB10_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB10_3
        jmp cmm_LBB10_4
cmm_LBB10_1:
        xor eax, eax
cmm_LBB10_4:
        pop rbp
        ret
_ZL16WaitEventTimeoutl:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB11_9
        mov rbx, rdi
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB11_3
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB11_3:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        push 15
        pop rdi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_20
        mov rbx, rax
        test bl, 16
        jne cmm_LBB11_11
        bt ebx, 11
        jb cmm_LBB11_10
        test bl, 2
        je cmm_LBB11_8
        push 3
        pop r14
        mov edi, r14d
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB11_14
cmm_LBB11_8:
        add ebx, ebx
        and ebx, 2
        mov r14d, ebx
        jmp cmm_LBB11_13
cmm_LBB11_9:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB11_10:
        push 1
        jmp cmm_LBB11_12
cmm_LBB11_11:
        mov dword[_ZL8cmm_last], 1
        push 3
cmm_LBB11_12:
        pop r14
cmm_LBB11_13:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB11_14:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
        lea rsi, [_ZL11cmm_buttons]
cmm_LBB11_15:
        test rdx, rdx
        je cmm_LBB11_8
        mov edi, ecx
        sub edi, dword[rdx + rsi - 20]
        cmp edi, dword[rdx + rsi - 12]
        jae cmm_LBB11_18
        mov edi, eax
        sub edi, dword[rdx + rsi - 16]
        cmp edi, dword[rdx + rsi - 8]
        jb cmm_LBB11_19
cmm_LBB11_18:
        add rdx, -20
        jmp cmm_LBB11_15
cmm_LBB11_19:
        mov eax, 16777215
        and eax, dword[rdx + rsi - 4]
        mov dword[_ZL8cmm_last], eax
        jmp cmm_LBB11_13
cmm_LBB11_20:
        call _ZL11ExitProcessv
_ZL6GetKeyv:
        push rbp
        mov rbp, rsp
        call cmm_box_event
        mov qword[_ZL7cmm_key], rax
        mov rsi, rax
        shr rsi, 32
        movzx ecx, sil
        mov dword[_ZL12key_scancode], ecx
        mov edx, eax
        test al, al
        je cmm_LBB12_1
cmm_LBB12_22:
        shr rax, 56
        cmp ecx, 28
        movzx edx, dl
        push 13
        pop rsi
        cmovne esi, edx
        test al, 1
        cmove esi, edx
        cmp ecx, 53
        push 47
        pop rcx
        cmovne ecx, esi
        test al, 1
        cmove ecx, esi
        mov byte[_ZL9key_ascii], cl
        pop rbp
        ret
cmm_LBB12_1:
        cmp sil, 71
        je cmm_LBB12_15
        movzx edx, sil
        cmp edx, 72
        je cmm_LBB12_13
        cmp edx, 73
        je cmm_LBB12_17
        cmp edx, 75
        je cmm_LBB12_5
        cmp edx, 83
        je cmm_LBB12_19
        cmp edx, 79
        je cmm_LBB12_16
        cmp edx, 80
        je cmm_LBB12_14
        cmp edx, 81
        je cmm_LBB12_18
        cmp edx, 82
        je cmm_LBB12_20
        cmp edx, 77
        jne cmm_LBB12_21
        mov dl, -77
        jmp cmm_LBB12_22
cmm_LBB12_14:
        mov dl, -79
        jmp cmm_LBB12_22
cmm_LBB12_13:
        mov dl, -78
        jmp cmm_LBB12_22
cmm_LBB12_20:
        mov dl, -71
        jmp cmm_LBB12_22
cmm_LBB12_18:
        mov dl, -73
        jmp cmm_LBB12_22
cmm_LBB12_5:
        mov dl, -80
        jmp cmm_LBB12_22
cmm_LBB12_21:
        xor edx, edx
        jmp cmm_LBB12_22
cmm_LBB12_16:
        mov dl, -75
        jmp cmm_LBB12_22
cmm_LBB12_19:
        mov dl, -74
        jmp cmm_LBB12_22
cmm_LBB12_15:
        mov dl, -76
        jmp cmm_LBB12_22
cmm_LBB12_17:
        mov dl, -72
        jmp cmm_LBB12_22
_ZL6submitv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        xor ebx, ebx
        lea rax, [_ZL9size_text]
cmm_LBB13_1:
        movsx ecx, byte[rax]
        test ecx, ecx
        je cmm_LBB13_3
        imul edx, ebx, 10
        lea ebx, [rdx + rcx]
        add ebx, -48
        inc rax
        jmp cmm_LBB13_1
cmm_LBB13_3:
        cmp byte[_ZL9temporary], 0
        je cmm_LBB13_4
        lea eax, [rbx - 1025]
        cmp eax, -992
        jae cmm_LBB13_12
        lea rsi, [cmm_L_str_27]
        jmp cmm_LBB13_106
cmm_LBB13_4:
        cmp byte[_ZL5image], 47
        lea rsi, [cmm_L_str_26]
        jne cmm_LBB13_106
        cmp byte[_ZL5image+1], 0
        je cmm_LBB13_106
        lea eax, [rbx - 4096]
        lea rsi, [cmm_L_str_28]
        cmp eax, -4063
        jb cmm_LBB13_106
        movzx eax, byte[_ZL9partition]
        mov cl, byte[_ZL4unit]
        mov edi, ebx
        sub edi, eax
        shl eax, 11
        push 1
        pop r8
        shl r8d, cl
        mov dword[_ZL4disk.0], eax
        shl edi, 11
        mov eax, 128
        shl eax, cl
        push 2
        pop rdx
        shl edx, cl
        mov dword[_ZL4disk.1], edi
        mov dword[_ZL4disk.2], r8d
        lea ecx, [rdx + rax]
        add ecx, 2
        mov r9d, eax
        or r9d, 2
        lea eax, [rdi + rcx]
        add eax, -33
        xor edx, edx
        div r9d
        mov dword[_ZL4disk.3], eax
        add eax, eax
        neg eax
        add eax, edi
        add eax, -32
        cdq
        idiv r8d
        mov dword[_ZL4disk.4], eax
        cmp eax, 65525
        jl cmm_LBB13_106
        lea rdx, [_ZL5image]
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 144]
        push 40
        pop r8
        xor r9d, r9d
        call cmm_call_at
        test eax, eax
        je cmm_LBB13_9
cmm_LBB13_12:
        cmp byte[_ZL7confirm], 0
        je cmm_LBB13_13
        mov byte[_ZL7confirm], 0
        cmp byte[_ZL9temporary], 1
        jne cmm_LBB13_16
        mov ecx, dword[_ZL4slot]
        mov r8d, ebx
        push 13
        pop rdi
        push 73
        pop rsi
        push 2
        pop rdx
        call cmm_call
        test eax, eax
        lea rax, [cmm_L_str_33]
        lea rsi, [cmm_L_str_32]
        jmp cmm_LBB13_105
cmm_LBB13_13:
        mov byte[_ZL7confirm], 1
        lea rax, [cmm_L_str_30]
        lea rsi, [cmm_L_str_31]
        cmp byte[_ZL9temporary], 0
        cmovne rsi, rax
        jmp cmm_LBB13_106
cmm_LBB13_16:
        lea rdx, [_ZL5image]
        push 11
        pop rdi
        push 6
        pop rsi
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        test r12d, r12d
        jne cmm_LBB13_102
        movsxd rcx, dword[_ZL4disk.1]
        movsxd rax, dword[_ZL4disk.0]
        add rcx, rax
        mov qword[rbp - 72], rcx
        mov ecx, dword[_ZL4disk.3]
        lea eax, [rax + 2*rcx]
        add eax, 160
        cdqe
        mov qword[rbp - 88], rax
        xor ebx, ebx
        push 16
        pop r14
        push 10
        pop r15
cmm_LBB13_18:
        cmp rbx, qword[rbp - 72]
        jge cmm_LBB13_98
        test bx, 1920
        jne cmm_LBB13_25
        push 12
        pop rdi
        mov esi, 270
        mov edx, 376
        push 72
        pop rcx
        mov r8d, 15330801
        call _ZL7DrawBariiiij
        mov edi, r14d
        mov esi, 276
        mov edx, 2383505
        lea rcx, [cmm_L_str_37]
        call _ZL9WriteTextiiijPKc
        mov esi, ebx
        shr esi, 11
        lea rcx, [_ZZL4itoaiE3buf+11]
cmm_LBB13_21:
        mov eax, esi
        xor edx, edx
        div r15d
        or dl, 48
        mov byte[rcx - 1], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB13_21
        mov edi, 190
        mov esi, 276
        mov edx, 2383505
        call _ZL9WriteTextiiijPKc
        mov edi, 230
        mov esi, 276
        mov edx, 2383505
        lea rcx, [cmm_L_str_38]
        call _ZL9WriteTextiiijPKc
        mov edi, r14d
        mov esi, 300
        mov edx, 366
        push 5
        pop r15
        mov ecx, r15d
        mov r8d, 13884646
        call _ZL7DrawBariiiij
        test rbx, rbx
        je cmm_LBB13_24
        imul rax, rbx, 366
        cqo
        idiv qword[rbp - 72]
        mov edi, r14d
        mov esi, 300
        mov edx, eax
        mov ecx, r15d
        mov r8d, 2383505
        call _ZL7DrawBariiiij
cmm_LBB13_24:
        mov edi, r14d
        mov esi, 312
        mov edx, 2383505
        lea rcx, [cmm_L_str_39]
        call _ZL9WriteTextiiijPKc
        mov edi, 202
        mov esi, 308
        mov edx, 180
        push 9
        pop rcx
        mov r8d, 13884646
        call _ZL12DefineButtoniiiijj
        mov edi, 210
        mov esi, 312
        mov edx, 2105376
        lea rcx, [cmm_L_str_15]
        call _ZL9WriteTextiiijPKc
cmm_LBB13_25:
        xor edi, edi
        call _ZL16WaitEventTimeoutl
        cmp eax, 3
        je cmm_LBB13_29
        cmp eax, 2
        lea rdx, [_ZL5block]
        jne cmm_LBB13_30
        call _ZL6GetKeyv
        lea rdx, [_ZL5block]
        cmp dword[_ZL12key_scancode], 1
        je cmm_LBB13_28
        jmp cmm_LBB13_30
cmm_LBB13_29:
        mov eax, dword[_ZL8cmm_last]
        mov ecx, 65527
        and eax, ecx
        cmp eax, 1
        lea rdx, [_ZL5block]
        je cmm_LBB13_28
cmm_LBB13_30:
        xor eax, eax
cmm_LBB13_31:
        cmp rax, 65536
        je cmm_LBB13_32
        mov byte[rax + rdx], 0
        inc rax
        jmp cmm_LBB13_31
cmm_LBB13_32:
        cmp rbx, qword[rbp - 88]
        jle cmm_LBB13_33
cmm_LBB13_100:
        mov ecx, 65536
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        sub rbx, -128
        test r12d, r12d
        push 16
        pop r14
        push 10
        pop r15
        je cmm_LBB13_18
        jmp cmm_LBB13_101
cmm_LBB13_33:
        mov r15d, dword[_ZL4disk.0]
        mov eax, dword[_ZL4disk.4]
        dec eax
        mov dword[rbp - 56], eax
        mov eax, dword[_ZL4disk.3]
        lea ecx, [rax + 32]
        mov dword[rbp - 52], ecx
        mov qword[rbp - 104], rax
        lea eax, [rax + rax + 32]
        mov dword[rbp - 48], eax
        mov al, byte[_ZL6volume]
        mov ecx, dword[_ZL4disk.1]
        mov qword[rbp - 80], rcx
        add ecx, 1261830144
        mov dword[rbp - 60], ecx
        mov byte[rbp - 41], al
        test al, al
        mov al, byte[_ZL4disk.2]
        mov byte[rbp - 42], al
        lea rcx, [_ZL6volume]
        lea rax, [cmm_L_str_41]
        cmove rcx, rax
        mov qword[rbp - 96], rcx
        mov r14, rdx
        xor r12d, r12d
cmm_LBB13_34:
        cmp r12, 128
        je cmm_LBB13_100
        test r15d, r15d
        sete al
        mov r13, r12
        shl r13, 9
        add r13, rdx
        mov rcx, r12
        or rcx, rbx
        setne sil
        or sil, al
        jne cmm_LBB13_48
        mov ax, 8480
        mov ecx, 447
cmm_LBB13_37:
        cmp rcx, 450
        je cmm_LBB13_39
        movzx eax, ax
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_37
cmm_LBB13_48:
        mov eax, ecx
        sub eax, r15d
        cmp rcx, r15
        sete cl
        cmp eax, 6
        sete sil
        or sil, cl
        cmp sil, 1
        jne cmm_LBB13_67
        mov eax, 9459947
        push -3
        pop rcx
cmm_LBB13_50:
        test rcx, rcx
        je cmm_LBB13_52
        mov byte[r14 + rcx + 3], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_50
cmm_LBB13_39:
        mov byte[r13 + 450], 12
        mov eax, 16777214
        mov ecx, 451
cmm_LBB13_40:
        cmp rcx, 454
        je cmm_LBB13_42
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_40
cmm_LBB13_42:
        mov eax, 454
        mov ecx, r15d
cmm_LBB13_43:
        cmp rax, 458
        je cmm_LBB13_45
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_43
cmm_LBB13_45:
        mov eax, 458
        mov rcx, qword[rbp - 80]
cmm_LBB13_46:
        cmp rax, 462
        je cmm_LBB13_95
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_46
cmm_LBB13_67:
        cmp eax, 1
        je cmm_LBB13_70
        cmp eax, 32
        je cmm_LBB13_83
        cmp eax, 7
        jne cmm_LBB13_82
cmm_LBB13_70:
        mov eax, 1096897106
        xor ecx, ecx
cmm_LBB13_71:
        cmp rcx, 4
        je cmm_LBB13_73
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_71
cmm_LBB13_52:
        mov rdi, r13
        push 3
        pop rsi
        lea rdx, [cmm_L_str_40]
        call _ZL7literalPhiPKc
        mov word[r13 + 11], 512
        mov al, byte[rbp - 42]
        mov byte[r13 + 13], al
        mov word[r13 + 14], 32
        mov byte[r13 + 16], 2
        mov byte[r13 + 21], -8
        mov dword[r13 + 24], 16711743
        push 28
        pop rax
        mov ecx, r15d
cmm_LBB13_53:
        cmp rax, 32
        je cmm_LBB13_55
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_53
cmm_LBB13_55:
        push 32
        pop rax
        mov rcx, qword[rbp - 80]
cmm_LBB13_56:
        cmp rax, 36
        je cmm_LBB13_58
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_56
cmm_LBB13_58:
        push 36
        pop rax
        mov rcx, qword[rbp - 104]
cmm_LBB13_59:
        cmp rax, 40
        je cmm_LBB13_61
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_59
cmm_LBB13_61:
        mov cl, 2
        push 44
        pop rax
cmm_LBB13_62:
        cmp rax, 48
        je cmm_LBB13_64
        mov byte[r14 + rax], cl
        inc rax
        xor ecx, ecx
        jmp cmm_LBB13_62
cmm_LBB13_64:
        mov dword[r13 + 48], 393217
        mov byte[r13 + 64], -128
        mov byte[r13 + 66], 41
        push 67
        pop rax
        mov ecx, dword[rbp - 60]
cmm_LBB13_65:
        cmp rax, 71
        je cmm_LBB13_94
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_65
cmm_LBB13_94:
        mov rdi, r13
        push 71
        pop rsi
        mov rdx, qword[rbp - 96]
        call _ZL11label_fieldPhiPKc
        mov rdi, r13
        push 82
        pop rsi
        lea rdx, [cmm_L_str_42]
        call _ZL7literalPhiPKc
        mov word[r13 + 90], -277
        mov byte[r13 + 510], 85
        mov al, -86
        mov ecx, 511
        lea rdx, [_ZL5block]
        jmp cmm_LBB13_96
cmm_LBB13_73:
        mov eax, 1631679090
        mov ecx, 484
cmm_LBB13_74:
        cmp rcx, 488
        je cmm_LBB13_76
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_74
cmm_LBB13_76:
        mov eax, 488
        mov ecx, dword[rbp - 56]
cmm_LBB13_77:
        cmp rax, 492
        je cmm_LBB13_79
        mov byte[r14 + rax], cl
        shr ecx, 8
        inc rax
        jmp cmm_LBB13_77
cmm_LBB13_79:
        mov cl, 3
        mov eax, 492
cmm_LBB13_80:
        cmp rax, 496
        je cmm_LBB13_95
        mov byte[r14 + rax], cl
        inc rax
        xor ecx, ecx
        jmp cmm_LBB13_80
cmm_LBB13_95:
        mov byte[r13 + 510], 85
        mov al, -86
        mov ecx, 511
cmm_LBB13_96:
        mov byte[r13 + rcx], al
cmm_LBB13_97:
        inc r12
        add r14, 512
        jmp cmm_LBB13_34
cmm_LBB13_82:
        cmp eax, dword[rbp - 52]
        jne cmm_LBB13_92
cmm_LBB13_83:
        mov eax, 268435448
        xor ecx, ecx
cmm_LBB13_84:
        cmp rcx, 4
        je cmm_LBB13_86
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_84
cmm_LBB13_86:
        mov eax, 268435455
        push 4
        pop rcx
cmm_LBB13_87:
        cmp rcx, 8
        je cmm_LBB13_89
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_87
cmm_LBB13_89:
        mov eax, 268435455
        push 8
        pop rcx
cmm_LBB13_90:
        cmp rcx, 12
        je cmm_LBB13_97
        mov byte[r14 + rcx], al
        shr eax, 8
        inc rcx
        jmp cmm_LBB13_90
cmm_LBB13_92:
        cmp byte[rbp - 41], 0
        sete cl
        cmp eax, dword[rbp - 48]
        setne al
        or al, cl
        jne cmm_LBB13_97
        mov rdi, r13
        xor esi, esi
        lea rdx, [_ZL6volume]
        call _ZL11label_fieldPhiPKc
        lea rdx, [_ZL5block]
        mov al, 8
        push 11
        pop rcx
        jmp cmm_LBB13_96
cmm_LBB13_9:
        mov byte[_ZL7confirm], 0
        lea rsi, [cmm_L_str_29]
        jmp cmm_LBB13_106
cmm_LBB13_98:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        test r12d, r12d
        jne cmm_LBB13_101
        lea rsi, [cmm_L_str_34]
        jmp cmm_LBB13_106
cmm_LBB13_28:
        mov r12d, -1000
cmm_LBB13_101:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB13_102:
        cmp r12d, -1000
        jne cmm_LBB13_104
        lea rsi, [cmm_L_str_35]
        jmp cmm_LBB13_106
cmm_LBB13_104:
        cmp r12d, -4
        lea rax, [cmm_L_str_29]
        lea rsi, [cmm_L_str_36]
cmm_LBB13_105:
        cmove rsi, rax
cmm_LBB13_106:
        mov qword[_ZL7message], rsi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7literalPhiPKc:
        push rbp
        mov rbp, rsp
        mov eax, esi
        add rax, rdi
        xor ecx, ecx
cmm_LBB14_1:
        mov sil, byte[rdx + rcx]
        test sil, sil
        je cmm_LBB14_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp cmm_LBB14_1
cmm_LBB14_3:
        pop rbp
        ret
_ZL11label_fieldPhiPKc:
        push rbp
        mov rbp, rsp
        mov eax, esi
        add rax, rdi
        push -11
        pop rcx
        push 32
        pop rsi
cmm_LBB15_1:
        test rcx, rcx
        je cmm_LBB15_2
        movzx edi, byte[rdx]
        xor r8d, r8d
        test dil, dil
        cmove edi, esi
        setne r8b
        add rdx, r8
        mov byte[rax + rcx + 11], dil
        inc rcx
        jmp cmm_LBB15_1
cmm_LBB15_2:
        pop rbp
        ret
cmm_L_str:
        db 70,111,114,109,97,116,116,105,110,103,32,68,105,115,107,32,85,116,105,108,105,116,121,0
cmm_L_str_1:
        db 83,116,111,114,97,103,101,32,100,101,118,105,99,101,0
cmm_L_str_2:
        db 84,101,109,112,111,114,97,114,121,32,118,111,108,117,109,101,0
cmm_L_str_3:
        db 68,105,115,107,32,105,109,97,103,101,0
cmm_L_str_4:
        db 83,105,122,101,32,105,110,32,77,105,66,0
cmm_L_str_5:
        db 70,105,108,101,32,115,121,115,116,101,109,0
cmm_L_str_6:
        db 70,65,84,51,50,0
cmm_L_str_7:
        db 65,108,108,111,99,97,116,105,111,110,32,117,110,105,116,32,115,105,122,101,0
cmm_L_str_8:
        db 86,111,108,117,109,101,32,108,97,98,101,108,0
        align 4
_ZL5units.rel:
        dd cmm_L_str_17-_ZL5units.rel
        dd cmm_L_str_18-_ZL5units.rel
        dd cmm_L_str_19-_ZL5units.rel
        dd cmm_L_str_20-_ZL5units.rel
        dd cmm_L_str_21-_ZL5units.rel
        dd cmm_L_str_22-_ZL5units.rel
        dd cmm_L_str_23-_ZL5units.rel
        dd cmm_L_str_24-_ZL5units.rel
cmm_L_str_9:
        db 65,117,116,111,109,97,116,105,99,0
cmm_L_str_10:
        db 84,101,109,112,111,114,97,114,121,32,115,116,111,114,97,103,101,32,111,110,108,121,46,32,51,51,45,49,48,50,52,32,77,105,66,46,0
cmm_L_str_11:
        db 91,120,93,32,77,66,82,32,112,97,114,116,105,116,105,111,110,32,116,97,98,108,101,0
cmm_L_str_12:
        db 91,32,93,32,77,66,82,32,112,97,114,116,105,116,105,111,110,32,116,97,98,108,101,0
cmm_L_str_13:
        db 67,111,110,102,105,114,109,0
cmm_L_str_14:
        db 70,111,114,109,97,116,0
cmm_L_str_15:
        db 67,97,110,99,101,108,0
cmm_L_str_16:
        db 67,108,111,115,101,0
cmm_L_str_17:
        db 53,49,50,32,98,121,116,101,115,0
cmm_L_str_18:
        db 49,48,50,52,32,98,121,116,101,115,0
cmm_L_str_19:
        db 50,48,52,56,32,98,121,116,101,115,0
cmm_L_str_20:
        db 52,48,57,54,32,98,121,116,101,115,0
cmm_L_str_21:
        db 56,49,57,50,32,98,121,116,101,115,0
cmm_L_str_22:
        db 49,54,32,75,105,66,0
cmm_L_str_23:
        db 51,50,32,75,105,66,0
cmm_L_str_24:
        db 54,52,32,75,105,66,0
cmm_L_str_25:
        db 83,101,108,101,99,116,32,97,32,102,114,101,101,32,115,108,111,116,32,111,114,32,97,32,110,101,119,32,105,109,97,103,101,46,0
cmm_L_str_26:
        db 69,110,116,101,114,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,112,97,116,104,46,0
cmm_L_str_27:
        db 67,104,111,111,115,101,32,51,51,32,116,111,32,49,48,50,52,32,77,105,66,46,0
cmm_L_str_28:
        db 67,104,101,99,107,32,115,105,122,101,32,97,110,100,32,70,65,84,51,50,32,97,108,108,111,99,97,116,105,111,110,32,117,110,105,116,46,0
cmm_L_str_29:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
cmm_L_str_30:
        db 67,114,101,97,116,101,32,97,32,110,101,119,32,116,101,109,112,111,114,97,114,121,32,118,111,108,117,109,101,63,0
cmm_L_str_31:
        db 67,114,101,97,116,101,32,97,32,110,101,119,32,122,101,114,111,45,102,105,108,108,101,100,32,100,105,115,107,32,105,109,97,103,101,63,0
cmm_L_str_32:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,118,111,108,117,109,101,46,32,67,104,101,99,107,32,115,108,111,116,32,97,110,100,32,82,65,77,46,0
cmm_L_str_33:
        db 84,101,109,112,111,114,97,114,121,32,118,111,108,117,109,101,32,99,114,101,97,116,101,100,46,0
cmm_L_str_34:
        db 70,65,84,51,50,32,105,109,97,103,101,32,99,114,101,97,116,101,100,46,0
cmm_L_str_35:
        db 67,97,110,99,101,108,108,101,100,46,0
cmm_L_str_36:
        db 73,109,97,103,101,32,110,111,116,32,99,114,101,97,116,101,100,46,32,67,104,101,99,107,32,112,97,116,104,32,97,110,100,32,115,112,97,99,101,46,0
cmm_L_str_37:
        db 87,114,105,116,105,110,103,32,70,65,84,51,50,32,105,109,97,103,101,0
cmm_L_str_38:
        db 77,105,66,0
cmm_L_str_39:
        db 69,115,99,32,116,111,32,99,97,110,99,101,108,0
cmm_L_str_40:
        db 75,79,76,73,66,82,73,32,0
cmm_L_str_41:
        db 78,79,32,78,65,77,69,0
cmm_L_str_42:
        db 70,65,84,51,50,32,32,32,0
cmm_L_str_43:
        db 69,120,105,115,116,105,110,103,32,102,105,108,101,115,32,97,110,100,32,118,111,108,117,109,101,115,32,97,114,101,32,112,114,111,116,101,99,116,101,100,46,0
align 16
cmm_initial:
        align 16
        _ZL5image = cmm_rw + ($ - cmm_initial)
        db 47,86,79,76,85,77,69,46,73,77,71,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        _ZL9temporary = cmm_rw + ($ - cmm_initial)
        db 1
        _ZL6target = cmm_rw + ($ - cmm_initial)
        db 47,116,109,112,48,47,0
        _ZL9size_text = cmm_rw + ($ - cmm_initial)
        db 54,52,0,0,0
        _ZL6volume = cmm_rw + ($ - cmm_initial)
        db 75,79,76,73,66,82,73,79,83,0,0,0
        align 8
        _ZL7message = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_25
        align 4
        _ZL5field = cmm_rw + ($ - cmm_initial)
        dd 3
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL4slot:
        rb 4
        align 4
_ZL4unit:
        rb 4
        align 1
_ZL9partition:
        rb 1
        align 1
_ZL7confirm:
        rb 1
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 4
_ZL9cmm_dirty:
        rb 1
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 1
_ZL11replace_all:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL8cmm_last:
        rb 4
        align 4
_ZL12key_scancode:
        rb 4
        align 8
_ZL7cmm_key:
        rb 8
        align 1
_ZL9key_ascii:
        rb 1
        align 4
_ZL4disk.0:
        rb 4
        align 4
_ZL4disk.1:
        rb 4
        align 4
_ZL4disk.2:
        rb 4
        align 4
_ZL4disk.3:
        rb 4
        align 4
_ZL4disk.4:
        rb 4
        align 16
_ZL5block:
        rb 65536
        align 1
_ZZL4itoaiE3buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
