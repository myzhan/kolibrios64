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
        xor ecx, ecx
        push 24
        pop r8
        lea rsi, [stock]
        mov r9b, 13
        lea rdi, [stock_suit]
cmm_LBB2_1:
        mov rax, rcx
        xor edx, edx
        div r8
        cmp ecx, 52
        je cmm_LBB2_2
        mov byte[rdx + rsi], cl
        movzx eax, cl
        div r9b
        mov byte[rdx + rdi], al
        inc rcx
        jmp cmm_LBB2_1
cmm_LBB2_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        xor edx, edx
        push 1
        pop r8
        lea r9, [counts]
        lea r10, [tableau]
        mov r11b, 13
        lea rbx, [tcolor]
        xor eax, eax
        xor r14d, r14d
cmm_LBB2_5:
        mov ecx, r14d
        cmp rax, 7
        je cmm_LBB2_9
        lea r15, [rax + 1]
        mov dword[r9 + 4*rax], r15d
        xor r12d, r12d
cmm_LBB2_7:
        cmp r8, r12
        je cmm_LBB2_4
        lea eax, [rcx + r12]
        lea r13, [rdx + r12]
        mov byte[r10 + r13], al
        movzx eax, al
        div r11b
        and al, 1
        mov byte[rbx + r13], al
        inc r12
        jmp cmm_LBB2_7
cmm_LBB2_4:
        inc r8
        add rdx, 13
        add r14d, r12d
        mov rax, r15
        jmp cmm_LBB2_5
cmm_LBB2_9:
        push 52
        pop rdx
        sub edx, r14d
        mov dword[stock_count], edx
        and dword[waste_count], 0
        xor r8d, r8d
        test edx, edx
        cmovle edx, r8d
        mov r9b, 13
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB2_10:
        cmp rdx, r8
        je cmm_LBB2_11
        lea eax, [rcx + r8]
        mov byte[r8 + rsi], al
        movzx eax, al
        div r9b
        mov byte[r8 + rdi], al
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
        je cmm_LBB5_7
        lea rax, [counts]
        test r14d, r14d
        js cmm_LBB5_6
        dec dword[rax + 4*r14]
cmm_LBB5_6:
        movsxd rcx, ebx
        movsxd rdx, dword[rax + 4*rcx]
        imul rsi, rcx, 13
        lea rdi, [tableau]
        add rdi, rsi
        mov byte[rdx + rdi], r15b
        mov dil, byte[held_suit]
        lea r8d, [rdx + 1]
        mov dword[rax + 4*rcx], r8d
        lea rax, [tcolor]
        and dword[held], 0
        add rax, rsi
        or dword[held_source], -1
        mov byte[rdx + rax], dil
        add dword[score], 5
        jmp cmm_LBB5_7
cmm_LBB5_1:
        movsxd rcx, ebx
        lea rax, [counts]
        movsxd rax, dword[rax + 4*rcx]
        test rax, rax
        je cmm_LBB5_7
        imul rcx, rcx, 13
        lea rdx, [tableau]
        add rdx, rcx
        movzx edx, byte[rax + rdx - 1]
        mov dword[held], edx
        lea rdx, [tcolor]
        add rdx, rcx
        movzx eax, byte[rax + rdx - 1]
        mov dword[held_suit], eax
        mov dword[held_source], ebx
cmm_LBB5_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
collect:
        push rbp
        mov rbp, rsp
        mov eax, dword[held]
        test eax, eax
        je cmm_LBB6_5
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
        jne cmm_LBB6_9
        mov byte[rax + rdx], cl
        movsxd rax, dword[held_source]
        test rax, rax
        js cmm_LBB6_4
        lea rcx, [counts]
        dec dword[rcx + 4*rax]
cmm_LBB6_4:
        and dword[held], 0
        or dword[held_source], -1
        jmp cmm_LBB6_8
cmm_LBB6_5:
        mov eax, dword[sel]
        push 7
        pop rcx
        cdq
        idiv ecx
        movsxd rcx, edx
        lea rdx, [counts]
        movsxd rsi, dword[rdx + 4*rcx]
        test rsi, rsi
        je cmm_LBB6_9
        imul rax, rcx, 13
        lea rdi, [tableau]
        add rdi, rax
        movzx eax, byte[rsi + rdi - 1]
        mov dil, 13
        div dil
        movzx edi, ah
        inc dil
        movzx r9d, dil
        movzx eax, al
        lea r8, [foundation]
        movzx r10d, byte[rax + r8]
        inc r10d
        cmp r10d, r9d
        jne cmm_LBB6_9
        dec rsi
        mov byte[rax + r8], dil
        mov dword[rdx + 4*rcx], esi
cmm_LBB6_8:
        add dword[score], 10
cmm_LBB6_9:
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
        lea rdx, [cmm_L_str]
        mov edi, 130
        mov esi, 170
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
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, 420
        mov ecx, 360
        mov r8d, 2121760
        call DrawBar
        lea r14, [counts]
cmm_LBB7_5:
        cmp rbx, 7
        je cmm_LBB7_14
        imul r12d, ebx, 58
        add r12d, 10
        mov edi, r12d
        push 20
        pop rsi
        push 50
        pop rdx
        push 70
        pop rcx
        mov r8d, 1589272
        call DrawBar
        xor r15d, r15d
        push 100
        pop r13
cmm_LBB7_7:
        mov ecx, dword[r14 + 4*rbx]
        cmp r15d, ecx
        jge cmm_LBB7_13
        mov eax, dword[sel]
        cdq
        push 7
        pop rsi
        idiv esi
        dec ecx
        mov r8d, 13684800
        cmp r15d, ecx
        je cmm_LBB7_10
        mov r8d, 16777215
cmm_LBB7_10:
        cmp rbx, rdx
        je cmm_LBB7_12
        mov r8d, 16777215
cmm_LBB7_12:
        mov edi, r12d
        mov esi, r13d
        push 50
        pop rdx
        push 70
        pop rcx
        call DrawBar
        inc r15d
        add r13d, 24
        jmp cmm_LBB7_7
cmm_LBB7_13:
        inc rbx
        jmp cmm_LBB7_5
cmm_LBB7_14:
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
        je cmm_LBB7_16
        lea rdx, [cmm_L_str_1]
        push 22
        pop rdi
        push 48
        pop rsi
        call WriteText
cmm_LBB7_16:
        lea rdx, [cmm_L_str_2]
        push 65
        pop rdi
        push 45
        pop rsi
        call WriteText
        lea r12, [foundation]
        xor r13d, r13d
        push 20
        pop rbx
        push 35
        pop r14
        push 50
        pop r15
cmm_LBB7_17:
        cmp r13, 160
        je cmm_LBB7_21
        lea edi, [r13 + 250]
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 1589272
        call DrawBar
        cmp byte[r12], 0
        je cmm_LBB7_20
        mov edi, r13d
        or edi, 262
        push 40
        pop rsi
        lea rdx, [cmm_L_str_3]
        call WriteText
cmm_LBB7_20:
        add r13, 40
        inc r12
        jmp cmm_LBB7_17
cmm_LBB7_21:
        lea rdx, [cmm_L_str_4]
        push 10
        pop rdi
        mov esi, 330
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
        jne cmm_LBB8_12
        push 1
        pop r12
cmm_LBB8_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB8_12
        cmp r15d, eax
        jge cmm_LBB8_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB8_5:
        cmp rsi, 9
        je cmm_LBB8_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB8_7:
        cmp r14d, 6
        je cmm_LBB8_8
        bt ebx, r14d
        jae cmm_LBB8_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 16777215
        call DrawBar
cmm_LBB8_11:
        inc r14d
        jmp cmm_LBB8_7
cmm_LBB8_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB8_5
cmm_LBB8_13:
        inc rdx
        add r15d, 6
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
        lea rdx, [cmm_L_str_5]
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
        db 83,84,75,0
cmm_L_str_2:
        db 83,0
cmm_L_str_3:
        db 65,0
cmm_L_str_4:
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,83,112,97,99,101,32,109,111,118,101,32,32,70,32,99,111,108,108,101,99,116,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_5:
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
