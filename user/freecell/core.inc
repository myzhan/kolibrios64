; Generated native x86-64 assembly.
freecell_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call restart
        xor ebx, ebx
        push 3
        pop r14
freecell_LBB0_1:
        xor eax, eax
        cmp dword[drag.0], 0
        setns al
        lea rdx, [rax + 2*rax - 1]
        push 15
        pop rdi
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 1
        je freecell_LBB0_4
        call key_event
        sar eax, 8
        cmp eax, 19
        je freecell_LBB0_52
        cmp eax, 1
        je freecell_LBB0_51
freecell_LBB0_4:
        test r15b, 2
        jne freecell_LBB0_6
        cmp dword[drag.0], 0
        js freecell_LBB0_1
freecell_LBB0_6:
        call pointer_state
        cmp dword[won], 0
        jne freecell_LBB0_1
        mov rcx, rax
        movzx r15d, cx
        mov edi, ecx
        shr edi, 16
        shr rax, 32
        movsxd rsi, dword[drag.0]
        test rsi, rsi
        js freecell_LBB0_8
        cmp ecx, -1
        jne freecell_LBB0_28
freecell_LBB0_27:
        or dword[drag.0], -1
freecell_LBB0_50:
        call paint
        jmp freecell_LBB0_1
freecell_LBB0_52:
        call restart
        jmp freecell_LBB0_1
freecell_LBB0_8:
        bt eax, 8
        jae freecell_LBB0_1
        cmp r15d, 16
        setb al
        cmp ecx, 1048576
        setb dl
        or dl, al
        jne freecell_LBB0_1
        lea esi, [r15 - 16]
        mov eax, esi
        xor edx, edx
        mov r8w, 88
        div r8w
        cmp esi, 703
        ja freecell_LBB0_1
        cmp dx, 71
        ja freecell_LBB0_1
        movzx eax, ax
        lea r9d, [rax + 8]
        cmp ecx, 8388608
        cmovae r9d, eax
        imul rcx, r9, 20
        lea rax, [piles]
        mov qword[rbp - 56], rcx
        movsxd r10, dword[rcx + rax + 16]
        lea ecx, [rdi - 96]
        imul edx, r10d, 25
        add edx, 103
        xor eax, eax
freecell_LBB0_13:
        lea esi, [r10 + rax]
        test esi, esi
        jle freecell_LBB0_1
        cmp r9d, 8
        push 16
        pop r13
        cmovb r13d, edx
        mov r12d, edi
        sub r12d, r13d
        setge sil
        cmp r13d, ecx
        setg r8b
        and r8b, sil
        dec eax
        add edx, -25
        cmp r8b, 1
        jne freecell_LBB0_13
        lea rcx, [piles]
        add qword[rbp - 56], rcx
        lea ecx, [r10 + rax]
        mov dword[rbp - 48], ecx
        neg eax
        test eax, eax
        jle freecell_LBB0_1
        xor ecx, ecx
        push 16
        pop rdx
        lea rdi, [piles]
freecell_LBB0_17:
        cmp rdx, 176
        je freecell_LBB0_18
        cmp dword[rdx + rdi], 1
        adc ecx, 0
        add rdx, 20
        jmp freecell_LBB0_17
freecell_LBB0_28:
        sub r15d, dword[drag.4]
        test r15d, r15d
        cmovle r15d, ebx
        mov ecx, dword[drag.2]
        mov edx, 648
        cmp r15d, edx
        cmovge r15d, edx
        mov edx, dword[drag.3]
        mov dword[drag.2], r15d
        sub edi, dword[drag.5]
        imul r10, rsi, 20
        lea r9, [piles]
        mov r13d, dword[r10 + r9 + 16]
        mov r11d, dword[drag.1]
        mov r8d, r11d
        not r8d
        add r8d, r13d
        imul r8d, r8d, -25
        add r8d, 444
        cmp edi, r8d
        cmovl r8d, edi
        test edi, edi
        cmovs r8d, ebx
        mov dword[drag.3], r8d
        test al, 1
        jne freecell_LBB0_48
        add r15d, 20
        mov eax, r15d
        xor edx, edx
        mov cx, 88
        div cx
        movzx ecx, ax
        cmp r8d, 118
        jg freecell_LBB0_33
        cmp dx, 71
        ja freecell_LBB0_27
        add r8d, 32
        cmp r8d, 95
        ja freecell_LBB0_27
        add ecx, 8
freecell_LBB0_33:
        cmp ecx, esi
        je freecell_LBB0_27
        movsxd r15, r11d
        lea rsi, [r9 + r10]
        mov eax, ecx
        imul r12, rax, 20
        add r12, r9
        mov edx, r13d
        sub edx, r11d
        mov al, byte[r15 + rsi]
        cmp ecx, 12
        jb freecell_LBB0_38
        cmp edx, 1
        jne freecell_LBB0_27
        movzx eax, al
        mov dl, 13
        div dl
        movzx edx, ah
        movzx eax, al
        add ecx, -12
        cmp ecx, eax
        jne freecell_LBB0_27
        inc dl
        movzx eax, dl
        mov ecx, dword[r12 + 16]
        inc ecx
        cmp ecx, eax
        je freecell_LBB0_44
        jmp freecell_LBB0_27
freecell_LBB0_48:
        cmp ecx, r15d
        jne freecell_LBB0_50
        cmp edx, r8d
        je freecell_LBB0_1
        jmp freecell_LBB0_50
freecell_LBB0_38:
        cmp ecx, 8
        jb freecell_LBB0_41
        cmp edx, 1
        jne freecell_LBB0_27
        cmp dword[r12 + 16], 0
        je freecell_LBB0_44
        jmp freecell_LBB0_27
freecell_LBB0_41:
        movsxd rcx, dword[r12 + 16]
        add edx, ecx
        cmp edx, 13
        jg freecell_LBB0_27
        test ecx, ecx
        je freecell_LBB0_44
        mov qword[rbp - 48], rsi
        movzx esi, byte[rcx + r12 - 1]
        movzx edi, al
        mov qword[rbp - 56], r10
        mov dword[rbp - 64], r11d
        call fits
        mov rsi, qword[rbp - 48]
        mov r11d, dword[rbp - 64]
        mov r10, qword[rbp - 56]
        lea r9, [piles]
        test eax, eax
        jne freecell_LBB0_44
        jmp freecell_LBB0_27
freecell_LBB0_54:
        lea rax, [r10 + r15]
        mov al, byte[r9 + rax]
        movsxd rcx, dword[r12 + 16]
        lea edx, [rcx + 1]
        mov dword[r12 + 16], edx
        mov byte[r12 + rcx], al
        inc r15
        mov r13d, dword[rsi + 16]
freecell_LBB0_44:
        movsxd rax, r13d
        cmp r15, rax
        jl freecell_LBB0_54
        mov dword[rsi + 16], r11d
        xor eax, eax
        xor ecx, ecx
freecell_LBB0_46:
        cmp rax, 80
        je freecell_LBB0_47
        add ecx, dword[rax + r9 + 256]
        add rax, 20
        jmp freecell_LBB0_46
freecell_LBB0_18:
        xor esi, esi
        push 1
        pop rdx
freecell_LBB0_19:
        cmp rsi, 80
        je freecell_LBB0_21
        cmp dword[rsi + rdi + 176], 1
        adc edx, 0
        add rsi, 20
        jmp freecell_LBB0_19
freecell_LBB0_21:
        shl edx, cl
        cmp eax, edx
        jg freecell_LBB0_1
        mov ecx, dword[rbp - 48]
        mov qword[rbp - 64], r9
freecell_LBB0_23:
        lea rbx, [rcx + 1]
        cmp rbx, r10
        jge freecell_LBB0_25
        mov rax, qword[rbp - 56]
        movzx edi, byte[rax + rcx + 1]
        movzx esi, byte[rax + rcx]
        mov r14, r10
        call fits
        mov r10, r14
        mov r9, qword[rbp - 64]
        push 3
        pop r14
        mov rcx, rbx
        test eax, eax
        mov ebx, 0
        je freecell_LBB0_1
        jmp freecell_LBB0_23
freecell_LBB0_47:
        xor eax, eax
        cmp ecx, 52
        sete al
        mov dword[won], eax
        jmp freecell_LBB0_27
freecell_LBB0_25:
        mov dword[drag.0], r9d
        mov eax, dword[rbp - 48]
        mov dword[drag.1], eax
        and r9d, 7
        imul eax, r9d, 88
        add eax, 16
        mov dword[drag.2], eax
        mov dword[drag.3], r13d
        sub r15d, eax
        mov dword[drag.4], r15d
        mov dword[drag.5], r12d
        xor ebx, ebx
        jmp freecell_LBB0_1
freecell_LBB0_51:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
restart:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        xor r14d, r14d
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        call clock_ticks
        mov rcx, rax
freecell_LBB1_1:
        cmp r14, 52
        je freecell_LBB1_2
        mov byte[rbp + r14 - 80], r14b
        inc r14
        jmp freecell_LBB1_1
freecell_LBB1_2:
        mov edx, 255
        mov edi, ebx
        and edi, edx
        movzx eax, bl
        mov r8b, 10
        div r8b
        movzx eax, al
        imul esi, eax, 6
        and esi, edx
        add esi, edi
        shl esi, 16
        mov edi, ebx
        shr edi, 8
        movzx eax, dil
        and edi, edx
        div r8b
        movzx eax, al
        imul r8d, eax, 6
        and r8d, edx
        add r8d, edi
        shl r8d, 8
        shr ebx, 16
        mov di, 10
        mov eax, ebx
        xor edx, edx
        div di
        imul eax, eax, 6
        movzx eax, ax
        add eax, ebx
        or eax, esi
        or eax, r8d
        xor ecx, eax
        rol ecx, 7
        imul ecx, ecx, 1103515245
        add ecx, 12345
        push 51
        pop rsi
        mov rdi, rsi
freecell_LBB1_3:
        sub rdi, 1
        jb freecell_LBB1_4
        imul ecx, ecx, 1103515245
        add ecx, 12345
        mov eax, ecx
        shr eax, 16
        and eax, 32767
        lea r8d, [rsi + 1]
        xor edx, edx
        div r8d
        mov al, byte[rbp + rsi - 80]
        mov r8b, byte[rbp + rdx - 80]
        mov byte[rbp + rsi - 80], r8b
        mov byte[rbp + rdx - 80], al
        mov rsi, rdi
        jmp freecell_LBB1_3
freecell_LBB1_4:
        lea rax, [piles]
        xor ecx, ecx
        mov rdx, rax
        xor esi, esi
        xor edi, edi
freecell_LBB1_5:
        cmp rsi, 16
        je freecell_LBB1_10
        cmp rsi, 4
        mov r10d, 0
        adc r10d, 6
        cmp rsi, 8
        cmovae r10d, ecx
        imul r9, rsi, 20
        lea r8, [rax + r9]
        mov dword[r9 + rax + 16], r10d
        movsxd rdi, edi
        lea r11, [rdi + rbp]
        add r11, -80
        xor r9d, r9d
freecell_LBB1_7:
        movsxd r10, r10d
        cmp r9, r10
        jge freecell_LBB1_8
        mov r10b, byte[r11 + r9]
        mov byte[rdx + r9], r10b
        inc r9
        mov r10d, dword[r8 + 16]
        jmp freecell_LBB1_7
freecell_LBB1_8:
        inc rsi
        add rdx, 20
        add rdi, r9
        jmp freecell_LBB1_5
freecell_LBB1_10:
        or dword[drag.0], -1
        and dword[won], 0
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        jmp paint
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 720
        mov ecx, 540
        mov r8d, 2125856
        call rect
        cmp dword[won], 0
        je freecell_LBB2_1
        lea rdx, [freecell_L_str]
        push 8
        pop rcx
        mov edi, 288
        mov esi, 234
        mov r8d, 16777215
        call text_at
freecell_LBB2_17:
        mov edi, 720
        mov esi, 540
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
freecell_LBB2_1:
        push 8
        pop rbx
        push 45
        pop r14
        push 72
        pop r15
        push 96
        pop r12
        push 57
        pop r13
freecell_LBB2_2:
        cmp r14d, 749
        je freecell_LBB2_3
        lea edi, [r14 - 29]
        push 16
        pop rsi
        mov edx, r15d
        mov ecx, r12d
        mov r8d, 1593368
        call rect
        cmp ebx, 12
        jb freecell_LBB2_11
        lea edx, [rbx - 12]
        mov edi, r14d
        mov esi, r13d
        call symbol
freecell_LBB2_11:
        inc ebx
        add r14d, 88
        jmp freecell_LBB2_2
freecell_LBB2_3:
        mov qword[rbp - 48], 0
        xor r12d, r12d
freecell_LBB2_4:
        cmp r12, 16
        je freecell_LBB2_5
        imul rax, r12, 20
        mov ecx, dword[drag.0]
        cmp r12, rcx
        lea rcx, [piles]
        lea rax, [rax + rcx + 16]
        lea rcx, [drag.1]
        cmove rax, rcx
        movsxd rbx, dword[rax]
        mov eax, r12d
        and eax, 7
        imul r14d, eax, 88
        add r14d, 16
        mov eax, ebx
        add eax, -1
        movsxd r15, eax
        mov eax, 0
        cmovae r15, rax
        cmp r12, 8
        cmovb r15, rax
        imul r13d, r15d, 25
        sub r13d, -128
freecell_LBB2_13:
        cmp r15, rbx
        jge freecell_LBB2_14
        cmp r12, 8
        push 16
        pop rsi
        cmovb esi, r13d
        mov rax, qword[rbp - 48]
        add rax, r15
        lea rcx, [piles]
        movzx edx, byte[rcx + rax]
        mov edi, r14d
        call paint_card
        inc r15
        add r13d, 25
        jmp freecell_LBB2_13
freecell_LBB2_14:
        inc r12
        add qword[rbp - 48], 20
        jmp freecell_LBB2_4
freecell_LBB2_5:
        movsxd rax, dword[drag.0]
        test rax, rax
        js freecell_LBB2_17
        imul rbx, rax, 20
        lea rax, [piles]
        lea r14, [rax + rbx]
        movsxd r15, dword[drag.1]
        imul r12d, r15d, 25
freecell_LBB2_7:
        movsxd rax, dword[r14 + 16]
        cmp r15, rax
        jge freecell_LBB2_17
        mov edi, dword[drag.2]
        mov esi, dword[drag.3]
        imul eax, dword[drag.1], 25
        sub esi, eax
        add esi, r12d
        lea rax, [rbx + r15]
        lea rcx, [piles]
        movzx edx, byte[rcx + rax]
        call paint_card
        inc r15
        add r12d, 25
        jmp freecell_LBB2_7
fits:
        push rbp
        mov rbp, rsp
        movzx eax, dil
        mov dil, 13
        div dil
        mov ecx, eax
        movzx edx, ah
        movzx eax, sil
        div dil
        movzx esi, ah
        inc dl
        xor al, cl
        and al, 1
        xor ecx, ecx
        cmp dl, sil
        movzx eax, al
        cmovne eax, ecx
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2880
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
freecell_LBB4_1:
        cmp rsi, rax
        je freecell_LBB4_6
        xor edi, edi
freecell_LBB4_3:
        cmp rcx, rdi
        je freecell_LBB4_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp freecell_LBB4_3
freecell_LBB4_4:
        inc rsi
        add rdx, 2880
        jmp freecell_LBB4_1
freecell_LBB4_6:
        pop rbp
        ret
text_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 56], r8d
        mov r14d, ecx
        mov rbx, rdx
        mov dword[rbp - 52], esi
        mov dword[rbp - 44], edi
        call glyphs
        mov qword[rbp - 72], rax
        imul eax, r14d, 6
        mov dword[rbp - 48], eax
freecell_LBB5_1:
        movzx eax, byte[rbx]
        test rax, rax
        je freecell_LBB5_10
        mov qword[rbp - 80], rbx
        lea r15, [rax + 8*rax]
        add r15, qword[rbp - 72]
        xor ebx, ebx
freecell_LBB5_3:
        cmp rbx, 9
        je freecell_LBB5_11
        mov eax, r14d
        imul eax, ebx
        add eax, dword[rbp - 52]
        mov dword[rbp - 60], eax
        xor r12d, r12d
        mov r13d, dword[rbp - 44]
freecell_LBB5_5:
        cmp r12d, 6
        je freecell_LBB5_6
        movzx eax, byte[r15 + rbx]
        bt eax, r12d
        jae freecell_LBB5_9
        mov edi, r13d
        mov esi, dword[rbp - 60]
        mov edx, r14d
        mov ecx, r14d
        mov r8d, dword[rbp - 56]
        call rect
freecell_LBB5_9:
        inc r12d
        add r13d, r14d
        jmp freecell_LBB5_5
freecell_LBB5_6:
        inc rbx
        jmp freecell_LBB5_3
freecell_LBB5_11:
        mov rbx, qword[rbp - 80]
        inc rbx
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        jmp freecell_LBB5_1
freecell_LBB5_10:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 64], rsi
        mov dword[rbp - 44], edi
        mov eax, edx
        and edx, 1
        neg edx
        and edx, 13369344
        mov dword[rbp - 48], edx
        xor ecx, ecx
        imul rax, rax, 7
        lea rdx, [suits]
        add rdx, rax
        mov qword[rbp - 56], rdx
        push 2
        pop r12
freecell_LBB6_1:
        cmp rcx, 7
        je freecell_LBB6_8
        mov rax, qword[rbp - 56]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 72], rcx
        lea r13d, [rax + 2*rcx]
        xor r14d, r14d
        mov r15d, dword[rbp - 44]
freecell_LBB6_3:
        cmp r14d, 7
        je freecell_LBB6_4
        mov eax, ebx
        mov ecx, r14d
        shl eax, cl
        test al, 64
        je freecell_LBB6_7
        mov edi, r15d
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, dword[rbp - 48]
        call rect
freecell_LBB6_7:
        inc r14d
        add r15d, 2
        jmp freecell_LBB6_3
freecell_LBB6_4:
        mov rcx, qword[rbp - 72]
        inc rcx
        jmp freecell_LBB6_1
freecell_LBB6_8:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paint_card:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov r14d, edi
        movzx eax, dl
        mov cl, 13
        div cl
        mov r12d, eax
        movzx eax, ah
        lea rcx, [paint_card.ranks]
        movzx eax, word[rcx + 2*rax]
        lea r15, [rbp - 35]
        mov word[r15], ax
        mov byte[r15 + 2], 0
        push 72
        pop rdx
        push 96
        pop rcx
        xor r8d, r8d
        call rect
        lea edi, [r14 + 1]
        lea esi, [rbx + 1]
        push 70
        pop rdx
        push 94
        pop rcx
        mov r8d, 16777215
        call rect
        lea edi, [r14 + 52]
        add ebx, 6
        movzx r12d, r12b
        mov esi, ebx
        mov edx, r12d
        call symbol
        add r14d, 6
        and r12d, 1
        neg r12d
        and r12d, 13369344
        push 2
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov rdx, r15
        mov r8d, r12d
        call text_at
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
freecell_L_str:
        db 87,79,78,0
        align 16
suits:
        db 8,28,62,127,54,8,28
        db 8,28,62,127,62,28,8
        db 28,28,107,127,54,8,28
        db 54,127,127,127,62,28,8
        align 16
paint_card.ranks:
        db 65,32,50,32,51,32,52,32,53,32,54,32,55,32,56,32,57,32,49,48,74,32,81,32,75,32,0
virtual at freecell_bss
        align 4
drag.0:
        rb 4
        align 4
drag.1:
        rb 4
        align 4
drag.2:
        rb 4
        align 4
drag.3:
        rb 4
        align 4
drag.4:
        rb 4
        align 4
drag.5:
        rb 4
        align 4
won:
        rb 4
        align 16
piles:
        rb 320
end virtual
