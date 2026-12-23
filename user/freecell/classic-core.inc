; Generated native x86-64 assembly.
classic_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov edx, 255
        mov edi, ecx
        and edi, edx
        movzx eax, cl
        mov r8b, 10
        div r8b
        movzx eax, al
        imul esi, eax, 6
        and esi, edx
        add esi, edi
        shl esi, 16
        mov edi, ecx
        shr edi, 8
        movzx eax, dil
        and edi, edx
        div r8b
        movzx eax, al
        imul r8d, eax, 6
        and r8d, edx
        add r8d, edi
        shl r8d, 8
        shr ecx, 16
        mov di, 10
        mov eax, ecx
        xor edx, edx
        div di
        imul eax, eax, 6
        movzx edi, ax
        add edi, ecx
        or edi, esi
        or edi, r8d
        mov dword[rbp - 44], edi
        call init_rules
        mov r14, 281474976710655
        push 1
        pop rbx
classic_LBB0_1:
        call paint
        xor r15d, r15d
        push 3
        pop r12
classic_LBB0_2:
        push 15
        pop rdi
        mov rsi, r12
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        test r13b, 1
        je classic_LBB0_4
        call key_event
        and eax, -256
        cmp eax, 256
        je classic_LBB0_40
classic_LBB0_4:
        test r13b, 2
        je classic_LBB0_2
        call click_event
        test eax, eax
        js classic_LBB0_2
        mov ecx, eax
        movzx esi, cx
        mov eax, esi
        xor edx, edx
        mov di, 85
        div di
        cmp ecx, 1245183
        ja classic_LBB0_18
        lea eax, [rsi - 85]
        cmp eax, 86
        jb classic_LBB0_40
        cmp esi, 80
        ja classic_LBB0_2
        jmp classic_LBB0_9
classic_LBB0_18:
        mov edi, ecx
        shr edi, 16
        cmp esi, 679
        ja classic_LBB0_2
        cmp dx, 79
        ja classic_LBB0_2
        add ecx, -1441792
        movzx esi, ax
        cmp ecx, 7864319
        jbe classic_LBB0_21
        lea rax, [count]
        mov r8d, dword[rax + 4*rsi]
        mov ecx, r8d
        sub ecx, 1
        cmovb ecx, r15d
        push 30
        pop rax
        cmp r8d, 8
        jl classic_LBB0_24
        dec r8d
        mov eax, 208
        xor edx, edx
        div r8d
classic_LBB0_24:
        imul eax, ecx
        lea ecx, [rax + 147]
        cmp edi, ecx
        setge cl
        add eax, 267
        cmp edi, eax
        setl al
        and al, cl
        cmp al, 1
        jne classic_LBB0_2
        jmp classic_LBB0_25
classic_LBB0_9:
        cmp byte[seeded], 0
        je classic_LBB0_10
        call clear_table
        jmp classic_LBB0_12
classic_LBB0_21:
        add esi, 8
classic_LBB0_25:
        movsxd r9, dword[selected]
        mov r8d, esi
        test r9, r9
        js classic_LBB0_26
        push -1
        pop rax
        cmp r9d, esi
        je classic_LBB0_39
        lea rax, [count]
        movsxd r10, dword[rax + 4*r9]
        imul r11, r9, 208
        lea rcx, [cards]
        add r11, rcx
        mov ecx, dword[r11 + 4*r10 - 4]
        movsxd rax, dword[rax + 4*r8]
        cmp esi, 12
        jb classic_LBB0_33
        test eax, eax
        je classic_LBB0_32
        imul rdx, r8, 208
        lea rsi, [cards]
        add rdx, rsi
        mov eax, dword[rdx + 4*rax - 4]
        add eax, 4
        cmp ecx, eax
        jne classic_LBB0_1
        jmp classic_LBB0_38
classic_LBB0_10:
        mov edi, dword[rbp - 44]
        call init_rules
classic_LBB0_12:
        xor r15d, r15d
        xor r12d, r12d
classic_LBB0_13:
        cmp r15d, 52
        je classic_LBB0_1
        call draw_index
        mov r13d, eax
        mov rax, rbx
        mov ecx, r13d
        shl rax, cl
        bt r12, r13
        jae classic_LBB0_17
        call draw_index
        xor esi, esi
        cmp eax, 26
        setb sil
        mov rdi, r12
        and rdi, r14
        push 1
        pop r8
        push 52
        pop r9
classic_LBB0_16:
        cmp rdi, r14
        mov eax, esi
        cmove eax, r8d
        test r13d, r13d
        cmove esi, eax
        xor eax, eax
        cmp esi, 1
        setae al
        lea eax, [r13 + 2*rax - 1]
        xor edx, edx
        div r9d
        mov rax, rbx
        mov r13d, edx
        mov ecx, r13d
        shl rax, cl
        bt r12, r13
        jb classic_LBB0_16
classic_LBB0_17:
        or r12, rax
        mov eax, r15d
        and eax, 7
        lea rsi, [count]
        movsxd rcx, dword[rsi + 4*rax]
        lea edx, [rcx + 1]
        mov dword[rsi + 4*rax], edx
        imul rax, rax, 208
        lea rdx, [cards]
        add rax, rdx
        mov dword[rax + 4*rcx], r13d
        inc r15d
        jmp classic_LBB0_13
classic_LBB0_26:
        cmp esi, 11
        ja classic_LBB0_1
        lea rax, [count]
        cmp dword[rax + 4*r8], 0
        mov eax, esi
        je classic_LBB0_1
        jmp classic_LBB0_39
classic_LBB0_33:
        cmp esi, 8
        jb classic_LBB0_35
        test eax, eax
        jne classic_LBB0_1
        jmp classic_LBB0_38
classic_LBB0_35:
        test eax, eax
        je classic_LBB0_38
        imul rdx, r8, 208
        lea rsi, [cards]
        add rdx, rsi
        mov esi, dword[rdx + 4*rax - 4]
        mov eax, esi
        cdq
        push 4
        pop r15
        idiv r15d
        mov edi, eax
        mov eax, ecx
        cdq
        idiv r15d
        inc eax
        cmp edi, eax
        jne classic_LBB0_1
        xor esi, ecx
        test sil, 2
        je classic_LBB0_1
        jmp classic_LBB0_38
classic_LBB0_32:
        cmp ecx, 3
        jg classic_LBB0_1
classic_LBB0_38:
        lea rax, [r11 + 4*r10]
        add rax, -4
        dec r10
        or dword[rax], -1
        lea rsi, [count]
        mov dword[rsi + 4*r9], r10d
        movsxd rax, dword[rsi + 4*r8]
        lea edx, [rax + 1]
        mov dword[rsi + 4*r8], edx
        imul rdx, r8, 208
        lea rsi, [cards]
        add rdx, rsi
        mov dword[rdx + 4*rax], ecx
        push -1
        pop rax
classic_LBB0_39:
        mov dword[selected], eax
        jmp classic_LBB0_1
classic_LBB0_40:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
init_rules:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call clear_table
        imul eax, ebx, -1516355812
        and dword[times_called], 0
        mov dword[randseed], eax
        mov byte[seeded], 1
        xor eax, eax
        lea rcx, [history]
classic_LBB1_1:
        cmp rax, 400
        je classic_LBB1_2
        and dword[rax + rcx], 0
        add rax, 4
        jmp classic_LBB1_1
classic_LBB1_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne classic_LBB2_4
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, 676
        mov ecx, 475
        mov r8d, 32768
        call rect
        mov r8d, dword[rbp - 44]
        push 19
        pop rbx
        xor edi, edi
        xor esi, esi
        mov edx, 676
        mov ecx, ebx
        call rect
        mov r8d, dword[rbp - 56]
        push 81
        pop rdx
        xor edi, edi
        xor esi, esi
        mov ecx, ebx
        call rect
        mov r8d, dword[rbp - 56]
        push 85
        pop rdi
        push 86
        pop rdx
        xor esi, esi
        mov ecx, ebx
        call rect
        mov ecx, dword[rbp - 52]
        lea rdx, [classic_L_str]
        push 15
        pop rdi
        push 6
        pop r14
        mov esi, r14d
        call text
        mov ecx, dword[rbp - 52]
        lea rdx, [classic_L_str_1]
        push 115
        pop rdi
        mov esi, r14d
        call text
        mov r8d, dword[rbp - 44]
        push 1
        pop r14
        xor edi, edi
        mov esi, 144
        mov edx, 676
        mov ecx, r14d
        call rect
        mov r8d, dword[rbp - 44]
        push 125
        pop rcx
        mov edi, 337
        mov esi, ebx
        mov edx, r14d
        call rect
        lea r12, [cards]
        lea r13, [count]
classic_LBB2_2:
        cmp r15, 8
        je classic_LBB2_3
        movsxd rax, dword[r13 + 4*r15 + 32]
        imul r14, r15, 85
        test rax, rax
        je classic_LBB2_7
        mov rsi, r15
        or rsi, 8
        imul rcx, rsi, 208
        lea rdx, [cards]
        add rcx, rdx
        mov edx, dword[rcx + 4*rax - 4]
        mov eax, dword[selected]
        xor ecx, ecx
        cmp rsi, rax
        sete cl
        mov edi, r14d
        push 22
        pop rsi
        call draw_card
classic_LBB2_7:
        xor ebx, ebx
classic_LBB2_8:
        movsxd rdx, dword[r13 + 4*r15]
        cmp rbx, rdx
        jge classic_LBB2_9
        lea ecx, [rdx - 1]
        push 30
        pop rax
        cmp edx, 8
        jl classic_LBB2_12
        mov eax, 208
        xor edx, edx
        div ecx
classic_LBB2_12:
        mov esi, ebx
        imul esi, eax
        add esi, 147
        mov edx, dword[r12 + 4*rbx]
        mov eax, dword[selected]
        xor rax, r15
        mov edi, ecx
        xor rdi, rbx
        xor ecx, ecx
        or rdi, rax
        sete cl
        mov edi, r14d
        call draw_card
        inc rbx
        jmp classic_LBB2_8
classic_LBB2_9:
        inc r15
        add r12, 208
        jmp classic_LBB2_2
classic_LBB2_3:
        mov edi, 676
        mov esi, 475
        call present
classic_LBB2_4:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clear_table:
        push rbp
        mov rbp, rsp
        or dword[selected], -1
        lea rax, [cards]
        xor ecx, ecx
        lea rdx, [count]
classic_LBB3_1:
        cmp rcx, 16
        je classic_LBB3_6
        and dword[rdx + 4*rcx], 0
        xor esi, esi
classic_LBB3_3:
        cmp rsi, 52
        je classic_LBB3_4
        or dword[rax + 4*rsi], -1
        inc rsi
        jmp classic_LBB3_3
classic_LBB3_4:
        inc rcx
        add rax, 208
        jmp classic_LBB3_1
classic_LBB3_6:
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        mov eax, 475
        cmp ecx, eax
        cmovge ecx, eax
        add edx, edi
        mov eax, 676
        cmp edx, eax
        cmovge edx, eax
        imul eax, esi, 676
        mov r9, 4301258752
classic_LBB4_1:
        mov r10d, edi
        cmp esi, ecx
        jge classic_LBB4_7
        jmp classic_LBB4_2
classic_LBB4_4:
        mov r11d, r10d
        or r11d, esi
        js classic_LBB4_6
        lea r11d, [rax + r10]
        mov dword[r9 + 4*r11], r8d
classic_LBB4_6:
        inc r10d
classic_LBB4_2:
        cmp r10d, edx
        jl classic_LBB4_4
        inc esi
        add eax, 676
        jmp classic_LBB4_1
classic_LBB4_7:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], ecx
        mov rbx, rdx
        mov qword[rbp - 80], rsi
        mov qword[rbp - 48], rdi
        call glyphs
        mov qword[rbp - 64], rax
        push 1
        pop r13
classic_LBB5_1:
        movzx eax, byte[rbx]
        test rax, rax
        je classic_LBB5_10
        mov qword[rbp - 72], rbx
        lea r15, [rax + 8*rax]
        add r15, qword[rbp - 64]
        xor ebx, ebx
classic_LBB5_3:
        cmp rbx, 9
        je classic_LBB5_11
        mov rax, qword[rbp - 80]
        lea r14d, [rax + rbx]
        xor r12d, r12d
classic_LBB5_5:
        cmp r12d, 6
        je classic_LBB5_6
        movzx eax, byte[r15 + rbx]
        bt eax, r12d
        jae classic_LBB5_9
        mov rax, qword[rbp - 48]
        lea edi, [rax + r12]
        mov esi, r14d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call rect
classic_LBB5_9:
        inc r12d
        jmp classic_LBB5_5
classic_LBB5_6:
        inc rbx
        jmp classic_LBB5_3
classic_LBB5_11:
        mov rbx, qword[rbp - 72]
        inc rbx
        mov rax, qword[rbp - 48]
        add eax, 6
        mov qword[rbp - 48], rax
        jmp classic_LBB5_1
classic_LBB5_10:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_card:
        cmp edx, 51
        ja classic_LBB6_19
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov ebx, esi
        mov r14d, edi
        mov qword[rbp - 144], rdx
        test ecx, ecx
        mov r15d, 16777215
        cmove r15d, ecx
        mov dword[rbp - 44], r15d
        xor r15d, 16777215
        call classic_suits
        mov qword[rbp - 128], rax
        lea edi, [r14 + 2]
        lea esi, [rbx + 2]
        push 76
        pop rdx
        push 116
        pop rcx
        mov dword[rbp - 116], r15d
        mov r8d, r15d
        call rect
        mov qword[rbp - 104], rbx
        lea eax, [rbx + 5]
        mov dword[rbp - 112], eax
        mov qword[rbp - 80], r14
        lea eax, [r14 + 5]
        mov dword[rbp - 108], eax
        xor r14d, r14d
classic_LBB6_2:
        cmp r14d, 2
        je classic_LBB6_3
        xor r15d, r15d
        mov eax, r14d
        neg eax
        setae r15b
        lea eax, [2*r15 - 1]
        mov qword[rbp - 56], rax
        mov eax, r15d
        add eax, eax
        mov qword[rbp - 64], rax
        imul r13d, r14d, 79
        add r13d, dword[rbp - 80]
        mov edi, r13d
        mov ebx, dword[rbp - 112]
        mov esi, ebx
        push 1
        pop rdx
        push 110
        pop r12
        mov ecx, r12d
        mov r8d, dword[rbp - 44]
        call rect
        lea edi, [r13 + 2*r15 - 1]
        mov dword[rbp - 72], edi
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r12d
        mov r12d, dword[rbp - 116]
        mov r8d, r12d
        call rect
        mov dword[rbp - 84], r14d
        imul ebx, r14d, 119
        add ebx, dword[rbp - 104]
        mov r14d, dword[rbp - 108]
        mov edi, r14d
        mov esi, ebx
        push 70
        pop rdx
        push 1
        pop rcx
        mov r8d, dword[rbp - 44]
        call rect
        lea esi, [rbx + 2*r15]
        dec esi
        mov edi, r14d
        push 70
        pop rdx
        push 1
        pop rcx
        mov r8d, r12d
        call rect
        mov rcx, qword[rbp - 64]
        lea eax, [r13 + 2*rcx - 2]
        mov dword[rbp - 68], eax
        mov rax, qword[rbp - 56]
        lea eax, [rax + 2*rax]
        add eax, r13d
        mov dword[rbp - 92], eax
        lea eax, [r13 + 4*rcx - 4]
        mov dword[rbp - 88], eax
        mov rcx, qword[rbp - 104]
        push 2
        pop rax
        mov edx, eax
classic_LBB6_8:
        sub edx, 1
        jb classic_LBB6_9
        xor r13d, r13d
        cmp eax, 2
        sete r13b
        lea r12d, [2*r13]
        lea esi, [rcx + 4*r12]
        add esi, -4
        mov r15d, dword[rbp - 72]
        mov edi, r15d
        push 1
        pop rbx
        mov dword[rbp - 64], edx
        mov edx, ebx
        mov qword[rbp - 56], rcx
        mov ecx, ebx
        mov r14d, dword[rbp - 44]
        mov r8d, r14d
        call rect
        lea esi, [r12 + 2*r12]
        add esi, -3
        add esi, dword[rbp - 56]
        mov edi, r15d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r14d
        call rect
        mov rax, qword[rbp - 56]
        lea esi, [rax + 2*r12]
        add esi, -2
        mov edi, dword[rbp - 68]
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r14d
        call rect
        mov rax, qword[rbp - 56]
        lea r13d, [rax + 2*r13]
        dec r13d
        mov edi, dword[rbp - 92]
        mov esi, r13d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r14d
        call rect
        mov edi, dword[rbp - 88]
        mov esi, r13d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, r14d
        call rect
        mov edx, dword[rbp - 64]
        mov rcx, qword[rbp - 56]
        add ecx, 119
        mov eax, edx
        jmp classic_LBB6_8
classic_LBB6_9:
        mov r14d, dword[rbp - 84]
        inc r14d
        jmp classic_LBB6_2
classic_LBB6_3:
        mov r14, qword[rbp - 144]
        mov r15d, r14d
        and r15d, 3
        shr r14d, 2
        imul edx, r15d, 1728
        mov rax, qword[rbp - 128]
        lea rcx, [rax + rdx]
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rdx
        lea rdx, [rax + rdx + 1536]
        mov rax, qword[rbp - 80]
        lea ebx, [rax + 4]
        mov r12, qword[rbp - 104]
        lea esi, [r12 + 12]
        push 8
        pop rcx
        mov edi, ebx
        mov r13d, dword[rbp - 44]
        mov r8d, r13d
        call card_stamp
        lea rax, [classic_L_str_2]
        mov al, byte[r14 + rax]
        lea rdx, [rbp - 131]
        mov byte[rdx], al
        xor eax, eax
        cmp r14d, 9
        push 48
        pop rcx
        cmovne ecx, eax
        mov byte[rdx + 1], cl
        mov byte[rdx + 2], 0
        lea esi, [r12 + 4]
        cmp r15d, 2
        mov ecx, 16711680
        cmovae ecx, eax
        xor ecx, r13d
        mov edi, ebx
        call text
        lea rax, [draw_card.groups]
        movzx r13d, byte[r14 + rax]
        test r13b, 1
        je classic_LBB6_5
        mov rax, qword[rbp - 80]
        lea edi, [rax + 32]
        lea esi, [r12 + 52]
        push 16
        pop rcx
        mov rdx, qword[rbp - 56]
        mov r8d, dword[rbp - 44]
        call card_stamp
classic_LBB6_5:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 64]
        lea r15, [rax + rcx]
        add r15, 768
        test r13b, 2
        mov qword[rbp - 64], r15
        jne classic_LBB6_11
        lea eax, [r12 + 14]
        mov dword[rbp - 72], eax
        lea eax, [r12 + 90]
        mov dword[rbp - 68], eax
        jmp classic_LBB6_12
classic_LBB6_11:
        mov rax, qword[rbp - 80]
        lea ebx, [rax + 32]
        lea esi, [r12 + 14]
        push 16
        pop r14
        mov edi, ebx
        mov dword[rbp - 72], esi
        mov rdx, qword[rbp - 56]
        mov ecx, r14d
        mov r12d, dword[rbp - 44]
        mov r8d, r12d
        call card_stamp
        mov rax, qword[rbp - 104]
        lea esi, [rax + 90]
        mov edi, ebx
        mov dword[rbp - 68], esi
        mov rdx, r15
        mov ecx, r14d
        mov r8d, r12d
        mov r12, qword[rbp - 104]
        call card_stamp
classic_LBB6_12:
        push 16
        pop rbx
        lea eax, [r12 + 52]
        mov dword[rbp - 92], eax
        lea eax, [r12 + 40]
        mov dword[rbp - 88], eax
        lea eax, [r12 + 66]
        mov dword[rbp - 84], eax
        push 14
        pop r12
        mov r14, qword[rbp - 80]
classic_LBB6_13:
        cmp r12d, 51
        jae classic_LBB6_14
        test r13b, 4
        je classic_LBB6_22
        mov rax, qword[rbp - 80]
        lea r14d, [rax + r12]
        mov edi, r14d
        mov esi, dword[rbp - 72]
        mov rdx, qword[rbp - 56]
        mov ecx, ebx
        mov r15d, dword[rbp - 44]
        mov r8d, r15d
        call card_stamp
        mov edi, r14d
        mov r14, qword[rbp - 80]
        mov esi, dword[rbp - 68]
        mov rdx, qword[rbp - 64]
        mov ecx, ebx
        mov r8d, r15d
        call card_stamp
classic_LBB6_22:
        test r13b, 8
        je classic_LBB6_24
        lea edi, [r14 + r12]
        mov esi, dword[rbp - 92]
        mov rdx, qword[rbp - 56]
        mov ecx, ebx
        mov r8d, dword[rbp - 44]
        call card_stamp
classic_LBB6_24:
        test r13b, 16
        je classic_LBB6_26
        lea edi, [r14 + r12]
        mov esi, dword[rbp - 88]
        mov rdx, qword[rbp - 56]
        mov ecx, ebx
        mov r15d, dword[rbp - 44]
        mov r8d, r15d
        call card_stamp
        cmp r12d, 14
        mov edi, r12d
        cmove edi, ebx
        add edi, r14d
        mov esi, dword[rbp - 84]
        mov rdx, qword[rbp - 64]
        mov ecx, ebx
        mov r8d, r15d
        call card_stamp
classic_LBB6_26:
        add r12d, 36
        jmp classic_LBB6_13
classic_LBB6_14:
        test r13b, 32
        mov rbx, qword[rbp - 104]
        je classic_LBB6_16
        lea edi, [r14 + 32]
        lea esi, [rbx + 26]
        push 16
        pop rcx
        mov rdx, qword[rbp - 56]
        mov r8d, dword[rbp - 44]
        call card_stamp
classic_LBB6_16:
        test r13b, 64
        je classic_LBB6_18
        add r14d, 32
        add ebx, 80
        push 16
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov rdx, qword[rbp - 64]
        mov r8d, dword[rbp - 44]
        call card_stamp
classic_LBB6_18:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
classic_LBB6_19:
        ret
card_stamp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], r8d
        mov ebx, ecx
        mov r15, rdx
        mov qword[rbp - 64], rsi
        mov dword[rbp - 44], edi
        xor edx, edx
        push 1
        pop r12
        mov dword[rbp - 48], ecx
classic_LBB7_1:
        cmp edx, ebx
        je classic_LBB7_6
        mov rax, qword[rbp - 64]
        mov qword[rbp - 72], rdx
        lea r13d, [rdx + rax]
        mov r14d, dword[rbp - 44]
classic_LBB7_3:
        sub ebx, 1
        jb classic_LBB7_4
        movzx eax, word[r15]
        movzx r8d, byte[r15 + 2]
        shl r8d, 16
        or r8d, eax
        xor r8d, dword[rbp - 52]
        mov edi, r14d
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        call rect
        add r15, 3
        inc r14d
        jmp classic_LBB7_3
classic_LBB7_4:
        mov rdx, qword[rbp - 72]
        inc edx
        mov ebx, dword[rbp - 48]
        jmp classic_LBB7_1
classic_LBB7_6:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_index:
        push rbp
        mov rbp, rsp
        mov ecx, dword[randseed]
        push 7
        pop rsi
        mov eax, ecx
        xor edx, edx
        div esi
        lea rax, [draw_index.increments]
        movzx esi, byte[rdx + rax]
        lea rax, [draw_index.taps]
        movzx eax, byte[rdx + rax]
        lea rdi, [history]
        add esi, ecx
        add esi, dword[rdi + 4*rax]
        mov cx, 100
        mov eax, esi
        xor edx, edx
        div cx
        movzx eax, dx
        mov ecx, dword[history+188]
        imul ecx, dword[rdi + 4*rax]
        add esi, ecx
        add esi, 78542906
        mov dword[randseed], esi
        mov eax, dword[history+24]
        push 100
        pop r8
        xor edx, edx
        div r8d
        mov eax, dword[rdi + 4*rdx]
        add eax, esi
        push 52
        pop rcx
        xor edx, edx
        div ecx
        mov ecx, edx
        mov eax, dword[times_called]
        inc eax
        xor edx, edx
        div r8d
        mov dword[times_called], edx
        mov dword[rdi + 4*rdx], esi
        mov eax, ecx
        pop rbp
        ret
classic_L_str:
        db 78,101,119,32,103,97,109,101,0
classic_L_str_1:
        db 69,120,105,116,0
classic_L_str_2:
        db 65,50,51,52,53,54,55,56,57,49,74,81,75,0
draw_card.groups:
        db 1,2,3,4,5,12,44,20,21,116,0,0,0
draw_index.increments:
        db 58,1,4,79,3,2,151
draw_index.taps:
        db 8,9,88,43,12,63,24
virtual at classic_bss
        align 16
count:
        rb 64
        align 4
randseed:
        rb 4
        align 4
seeded:
        rb 1
        align 4
times_called:
        rb 4
        align 16
history:
        rb 400
        align 4
selected:
        rb 4
        align 16
cards:
        rb 3328
end virtual
