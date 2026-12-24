; Generated native x86-64 assembly.
card_rank:
        push rbp
        mov rbp, rsp
        movzx eax, dil
        mov cl, 13
        div cl
        movzx eax, ah
        inc al
        movzx eax, al
        pop rbp
        ret
card_suit:
        push rbp
        mov rbp, rsp
        movzx eax, dil
        mov cl, 13
        div cl
        movzx eax, al
        pop rbp
        ret
restart:
        xor esi, esi
        lea rcx, [stock]
        mov dil, 13
        lea rdx, [stock_suit]
cmm_LBB2_1:
        cmp rsi, 52
        je cmm_LBB2_2
        mov byte[rsi + rcx], sil
        movzx eax, sil
        div dil
        mov byte[rsi + rdx], al
        inc rsi
        jmp cmm_LBB2_1
cmm_LBB2_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        xor edi, edi
        lea r9, [tableau]
        mov r10b, 13
        lea r11, [tcolor]
        lea r14, [faceup]
        xor r15d, r15d
        xor ebx, ebx
cmm_LBB2_5:
        mov esi, ebx
        cmp r15, 7
        je cmm_LBB2_9
        lea r12, [r15 + 1]
        lea rax, [counts]
        mov dword[rax + 4*r15], r12d
        xor r13d, r13d
cmm_LBB2_7:
        cmp r12, r13
        je cmm_LBB2_4
        lea eax, [rsi + r13]
        lea r8, [rdi + r13]
        mov byte[r9 + r8], al
        movzx eax, al
        div r10b
        and al, 1
        mov byte[r11 + r8], al
        cmp r15, r13
        sete byte[r14 + r8]
        inc r13
        jmp cmm_LBB2_7
cmm_LBB2_4:
        add rdi, 13
        add ebx, r13d
        mov r15, r12
        jmp cmm_LBB2_5
cmm_LBB2_9:
        push 52
        pop rdi
        sub edi, ebx
        mov dword[stock_count], edi
        and dword[waste_count], 0
        xor r8d, r8d
        test edi, edi
        cmovle edi, r8d
        mov r9b, 13
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB2_10:
        cmp rdi, r8
        je cmm_LBB2_11
        lea eax, [rsi + r8]
        mov byte[r8 + rcx], al
        movzx eax, al
        div r9b
        mov byte[r8 + rdx], al
        inc r8
        jmp cmm_LBB2_10
cmm_LBB2_11:
        xor eax, eax
        lea rcx, [foundation]
cmm_LBB2_12:
        cmp rax, 4
        je cmm_LBB2_14
        mov byte[rax + rcx], 0
        inc rax
        jmp cmm_LBB2_12
cmm_LBB2_14:
        and dword[held], 0
        or dword[held_source], -1
        and dword[stock_pos], 0
        and dword[sel], 0
        and dword[score], 0
        ret
legal_move:
        push rbp
        mov rbp, rsp
        push rbx
        movzx eax, byte[held]
        mov r8b, 13
        div r8b
        movzx ebx, ah
        movsxd rdx, esi
        lea rax, [counts]
        movsxd rcx, dword[rax + 4*rdx]
        test rcx, rcx
        je cmm_LBB3_1
        imul rax, rdx, 13
        lea r9, [tableau]
        add r9, rax
        movzx eax, byte[rcx + r9 - 1]
        div r8b
        movzx eax, ah
        inc al
        movzx eax, al
        jmp cmm_LBB3_3
cmm_LBB3_1:
        push 14
        pop rax
cmm_LBB3_3:
        cmp edi, esi
        sete dil
        add bl, 2
        movzx esi, bl
        cmp eax, esi
        setne sil
        or sil, dil
        mov eax, esi
        xor al, 1
        test ecx, ecx
        je cmm_LBB3_6
        test sil, sil
        jne cmm_LBB3_6
        imul rax, rdx, 13
        lea rdx, [tcolor]
        add rdx, rax
        movzx eax, byte[rcx + rdx - 1]
        cmp dword[held_suit], eax
        setne al
cmm_LBB3_6:
        movzx eax, al
        pop rbx
        pop rbp
        ret
draw_stock:
        push rbp
        mov rbp, rsp
        cmp dword[held], 0
        jne cmm_LBB4_9
        mov edx, dword[stock_count]
        test edx, edx
        sete al
        mov ecx, dword[waste_count]
        test ecx, ecx
        setne sil
        and sil, al
        cmp sil, 1
        jne cmm_LBB4_2
        xor edx, edx
        test ecx, ecx
        mov esi, 0
        cmovg esi, ecx
        mov edi, ecx
        dec edi
        lea r8, [waste]
        lea r9, [stock]
        mov r10b, 13
        lea r11, [stock_suit]
cmm_LBB4_4:
        cmp rsi, rdx
        je cmm_LBB4_6
        movsxd rdi, edi
        mov al, byte[rdi + r8]
        mov byte[rdx + r9], al
        movzx eax, al
        div r10b
        mov byte[rdx + r11], al
        inc rdx
        dec edi
        jmp cmm_LBB4_4
cmm_LBB4_2:
        mov eax, ecx
        mov ecx, edx
        jmp cmm_LBB4_7
cmm_LBB4_6:
        mov dword[stock_count], ecx
        and dword[waste_count], 0
        xor eax, eax
cmm_LBB4_7:
        test ecx, ecx
        je cmm_LBB4_9
        movsxd rcx, ecx
        lea rdx, [rcx - 1]
        lea rsi, [stock]
        movzx esi, byte[rcx + rsi - 1]
        mov dword[held], esi
        lea rdi, [stock_suit]
        movzx ecx, byte[rcx + rdi - 1]
        mov dword[held_suit], ecx
        mov dword[held_source], -2
        mov dword[stock_count], edx
        lea ecx, [rax + 1]
        mov dword[waste_count], ecx
        cdqe
        lea rcx, [waste]
        mov byte[rax + rcx], sil
cmm_LBB4_9:
        pop rbp
        ret
move_card:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov eax, dword[sel]
        push 7
        pop rcx
        cdq
        idiv ecx
        mov ebx, edx
        mov r15d, dword[held]
        test r15d, r15d
        je cmm_LBB5_1
        mov r14d, dword[held_source]
        mov edi, r14d
        mov esi, ebx
        call legal_move
        test eax, eax
        je cmm_LBB5_11
        lea rax, [counts]
        test r14d, r14d
        js cmm_LBB5_8
        movsxd rcx, dword[rax + 4*r14]
        mov edx, ecx
        dec edx
        mov dword[rax + 4*r14], edx
        je cmm_LBB5_10
        imul rdx, r14, 13
        lea rsi, [faceup]
        add rsi, rdx
        mov byte[rcx + rsi - 2], 1
        jmp cmm_LBB5_10
cmm_LBB5_1:
        movsxd rcx, ebx
        lea rax, [counts]
        movsxd rax, dword[rax + 4*rcx]
        test rax, rax
        je cmm_LBB5_11
        imul rcx, rcx, 13
        lea rdx, [faceup]
        add rdx, rcx
        cmp byte[rax + rdx - 1], 0
        je cmm_LBB5_11
        dec rax
        lea rdx, [tableau]
        add rdx, rcx
        movzx edx, byte[rax + rdx]
        mov dword[held], edx
        lea rdx, [tcolor]
        add rdx, rcx
        movzx eax, byte[rax + rdx]
        mov dword[held_suit], eax
        mov dword[held_source], ebx
        jmp cmm_LBB5_11
cmm_LBB5_8:
        cmp r14d, -2
        sete dl
        mov ecx, dword[waste_count]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB5_10
        dec ecx
        mov dword[waste_count], ecx
cmm_LBB5_10:
        movsxd rcx, ebx
        movsxd rdx, dword[rax + 4*rcx]
        imul rsi, rcx, 13
        lea rdi, [tableau]
        add rdi, rsi
        mov byte[rdx + rdi], r15b
        mov dil, byte[held_suit]
        lea r8, [tcolor]
        add r8, rsi
        mov byte[rdx + r8], dil
        lea edi, [rdx + 1]
        mov dword[rax + 4*rcx], edi
        lea rax, [faceup]
        and dword[held], 0
        add rax, rsi
        or dword[held_source], -1
        mov byte[rdx + rax], 1
        add dword[score], 5
cmm_LBB5_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
collect:
        push rbp
        mov rbp, rsp
        push rbx
        mov eax, dword[held]
        test eax, eax
        je cmm_LBB6_8
        movzx eax, al
        mov cl, 13
        div cl
        movzx ecx, ah
        inc cl
        movzx esi, cl
        movzx eax, al
        lea rdx, [foundation]
        movzx edi, byte[rax + rdx]
        inc edi
        cmp edi, esi
        jne cmm_LBB6_14
        mov byte[rax + rdx], cl
        movsxd rax, dword[held_source]
        test rax, rax
        js cmm_LBB6_5
        lea rdx, [counts]
        movsxd rcx, dword[rdx + 4*rax]
        mov esi, ecx
        dec esi
        mov dword[rdx + 4*rax], esi
        je cmm_LBB6_7
        imul rax, rax, 13
        lea rdx, [faceup]
        add rdx, rax
        mov byte[rcx + rdx - 2], 1
        jmp cmm_LBB6_7
cmm_LBB6_8:
        mov eax, dword[sel]
        push 7
        pop rcx
        cdq
        idiv ecx
        movsxd rdx, edx
        lea rsi, [counts]
        movsxd rcx, dword[rsi + 4*rdx]
        test rcx, rcx
        je cmm_LBB6_14
        imul rax, rdx, 13
        lea rdi, [faceup]
        add rdi, rax
        cmp byte[rcx + rdi - 1], 0
        je cmm_LBB6_14
        lea r8, [rcx - 1]
        lea r9, [tableau]
        add r9, rax
        movzx eax, byte[r8 + r9]
        mov r9b, 13
        div r9b
        movzx ebx, ah
        inc bl
        movzx r10d, bl
        movzx eax, al
        lea r9, [foundation]
        movzx r11d, byte[rax + r9]
        inc r11d
        cmp r11d, r10d
        jne cmm_LBB6_14
        mov byte[rax + r9], bl
        mov dword[rsi + 4*rdx], r8d
        test r8d, r8d
        je cmm_LBB6_13
        mov byte[rcx + rdi - 2], 1
        jmp cmm_LBB6_13
cmm_LBB6_5:
        cmp eax, -2
        sete cl
        mov eax, dword[waste_count]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_7
        dec eax
        mov dword[waste_count], eax
cmm_LBB6_7:
        and dword[held], 0
        or dword[held_source], -1
cmm_LBB6_13:
        add dword[score], 10
cmm_LBB6_14:
        pop rbx
        pop rbp
        ret
draw:
        cmp byte[foundation], 13
        jne cmm_LBB7_4
        cmp byte[foundation+1], 13
        jne cmm_LBB7_4
        cmp byte[foundation+2], 13
        jne cmm_LBB7_4
        cmp byte[foundation+3], 13
        jne cmm_LBB7_4
        lea rcx, [cmm_L_str]
        mov edi, 130
        mov esi, 170
        mov edx, 16777215
        jmp WriteText
cmm_LBB7_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 420
        mov ecx, 360
        mov r8d, 2121760
        call DrawBar
        lea r15, [faceup]
cmm_LBB7_5:
        cmp r14, 7
        je cmm_LBB7_16
        imul r12d, r14d, 58
        lea ebx, [r12 + 10]
        mov edi, ebx
        push 20
        pop rsi
        push 50
        pop rdx
        push 70
        pop rcx
        mov r8d, 1589272
        call DrawBar
        add r12d, 22
        mov qword[rbp - 48], r12
        push 100
        pop rax
        mov r12d, eax
        xor r13d, r13d
cmm_LBB7_7:
        lea rax, [counts]
        movsxd rcx, dword[rax + 4*r14]
        cmp r13, rcx
        jge cmm_LBB7_15
        cmp byte[r15 + r13], 0
        je cmm_LBB7_9
        mov eax, dword[sel]
        cdq
        push 7
        pop rsi
        idiv esi
        xor rdx, r14
        dec ecx
        xor rcx, r13
        or rcx, rdx
        mov r8d, 13684800
        je cmm_LBB7_12
        mov r8d, 16777215
        jmp cmm_LBB7_12
cmm_LBB7_9:
        mov r8d, 4219008
cmm_LBB7_12:
        mov edi, ebx
        mov esi, r12d
        push 50
        pop rdx
        push 70
        pop rcx
        call DrawBar
        cmp byte[r15 + r13], 0
        je cmm_LBB7_14
        lea esi, [r12 + 28]
        mov rdi, qword[rbp - 48]
        mov edx, 2105376
        lea rcx, [cmm_L_str_1]
        call WriteText
cmm_LBB7_14:
        inc r13
        add r12d, 24
        jmp cmm_LBB7_7
cmm_LBB7_15:
        inc r14
        add r15, 13
        jmp cmm_LBB7_5
cmm_LBB7_16:
        push 10
        pop rdi
        push 20
        pop rsi
        push 50
        pop rdx
        push 70
        pop rcx
        mov r8d, 1589272
        call DrawBar
        cmp dword[stock_count], 0
        je cmm_LBB7_18
        lea rcx, [cmm_L_str_2]
        push 22
        pop rdi
        push 48
        pop rsi
        mov edx, 16777215
        call WriteText
cmm_LBB7_18:
        lea rcx, [cmm_L_str_3]
        push 65
        pop rdi
        push 45
        pop rsi
        mov edx, 16777215
        call WriteText
        lea r12, [foundation]
        xor r13d, r13d
        push 20
        pop rbx
        push 35
        pop r14
        push 50
        pop r15
cmm_LBB7_19:
        cmp r13, 160
        je cmm_LBB7_23
        lea edi, [r13 + 250]
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 1589272
        call DrawBar
        cmp byte[r12], 0
        je cmm_LBB7_22
        mov edi, r13d
        or edi, 262
        push 40
        pop rsi
        mov edx, 16777215
        lea rcx, [cmm_L_str_4]
        call WriteText
cmm_LBB7_22:
        add r13, 40
        inc r12
        jmp cmm_LBB7_19
cmm_LBB7_23:
        lea rcx, [cmm_L_str_5]
        push 10
        pop rdi
        mov esi, 330
        mov edx, 16777215
        add rsp, 8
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
cmm_LBB9_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB9_5
        jmp cmm_LBB9_2
cmm_LBB9_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB9_2:
        cmp r11, rdx
        jl cmm_LBB9_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB9_1
cmm_LBB9_5:
        mov byte[cmm_dirty], 1
        pop rbx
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
        call restart
        lea rdx, [cmm_L_str_6]
        push 13
        pop rbx
        push 35
        pop rsi
        push 9
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 23593380
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB10_30
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
        push 1
        pop r12
cmm_LBB10_2:
        call draw
cmm_LBB10_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB10_16
        cmp byte[cmm_dirty], 1
        jne cmm_LBB10_6
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB10_6:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB10_30
        mov r13, rax
        test r13b, 16
        jne cmm_LBB10_30
        bt r13d, 11
        jb cmm_LBB10_2
        test r13b, 2
        je cmm_LBB10_11
        mov edi, r15d
        call cmm_read_input
cmm_LBB10_11:
        test r13b, 1
        je cmm_LBB10_3
        call cmm_box_event
        mov r13, rax
        shr rax, 32
        movzx ecx, al
        test r13b, r13b
        cmp al, 57
        je cmm_LBB10_19
        cmp ecx, 75
        je cmm_LBB10_20
        cmp ecx, 77
        je cmm_LBB10_17
        cmp ecx, 1
        jne cmm_LBB10_23
        jmp cmm_LBB10_30
cmm_LBB10_16:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB10_2
cmm_LBB10_17:
        mov ecx, dword[sel]
        mov eax, ecx
        cdq
        push 7
        pop rsi
        idiv esi
        mov al, 77
        cmp edx, 5
        jg cmm_LBB10_23
        inc ecx
        jmp cmm_LBB10_22
cmm_LBB10_19:
        call move_card
        mov al, 57
        jmp cmm_LBB10_23
cmm_LBB10_20:
        mov ecx, dword[sel]
        mov eax, ecx
        cdq
        push 7
        pop rsi
        idiv esi
        mov al, 75
        test edx, edx
        je cmm_LBB10_23
        dec ecx
cmm_LBB10_22:
        mov dword[sel], ecx
cmm_LBB10_23:
        mov rcx, 1095216660480
        and r13, rcx
        mov rcx, 133143986176
        cmp r13, rcx
        jne cmm_LBB10_26
        cmp dword[held], 0
        jne cmm_LBB10_26
        call draw_stock
        jmp cmm_LBB10_2
cmm_LBB10_26:
        cmp al, 19
        je cmm_LBB10_29
        movzx eax, al
        cmp eax, 33
        jne cmm_LBB10_2
        call collect
        jmp cmm_LBB10_2
cmm_LBB10_29:
        call restart
        jmp cmm_LBB10_2
cmm_LBB10_30:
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
        db 89,79,85,32,87,73,78,33,0
cmm_L_str_1:
        db 67,65,82,68,0
cmm_L_str_2:
        db 83,84,75,0
cmm_L_str_3:
        db 83,0
cmm_L_str_4:
        db 65,0
cmm_L_str_5:
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,83,112,97,99,101,32,109,111,118,101,32,32,70,32,99,111,108,108,101,99,116,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_6:
        db 83,111,108,105,116,97,105,114,101,0
align 16
cmm_initial:
        align 4
        held_source = cmm_rw + ($ - cmm_initial)
        dd 4294967295
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
stock_count:
        dd 0
        align 4
waste_count:
        dd 0
        align 4
stock_pos:
        dd 0
        align 4
sel:
        dd 0
        align 4
held:
        dd 0
        align 4
held_suit:
        dd 0
        align 4
score:
        dd 0
        align 16
stock:
        rb 52
        align 16
stock_suit:
        rb 52
        align 16
counts:
        rb 28
        align 16
tableau:
        rb 91
        align 16
tcolor:
        rb 91
        align 16
faceup:
        rb 91
foundation:
        rb 4
        align 16
waste:
        rb 52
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
