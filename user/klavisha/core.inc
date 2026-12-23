; Generated native x86-64 assembly.
tutor:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        mov r12, rcx
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 1734720
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kla_LBB0_50
        mov qword[pixels], rax
        mov qword[large], r15
        mov qword[mark], r14
        test rbx, rbx
        je kla_LBB0_18
        mov dl, byte[rbx]
        test dl, dl
        je kla_LBB0_18
        lea rsi, [kla_L__const_load_path]
        lea rax, [rbp - 4144]
        mov ecx, 4096
        mov rdi, rax
        rep movsb
        cmp dl, 47
        jne kla_LBB0_5
        mov rax, rbx
        jmp kla_LBB0_11
kla_LBB0_5:
        push 26
        pop rcx
kla_LBB0_6:
        test dl, dl
        je kla_LBB0_9
        cmp rcx, 4094
        ja kla_LBB0_9
        mov byte[rbp + rcx - 4144], dl
        mov dl, byte[rbx + rcx - 25]
        inc rcx
        jmp kla_LBB0_6
kla_LBB0_9:
        test dl, dl
        jne kla_LBB0_18
        mov byte[rbp + rcx - 4144], 0
kla_LBB0_11:
        lea rbx, [loaded]
        mov rdi, rax
        mov rsi, rbx
        call load_packed_file
        cmp rax, 2
        jl kla_LBB0_18
        cmp byte[rax + rbx - 2], -2
        jne kla_LBB0_18
        cmp byte[rax + rbx - 1], -1
        jne kla_LBB0_18
        dec rax
        xor ecx, ecx
kla_LBB0_15:
        cmp rax, rcx
        je kla_LBB0_16
        cmp byte[rcx + rbx], -1
        lea rcx, [rcx + 1]
        jne kla_LBB0_15
        jmp kla_LBB0_18
kla_LBB0_16:
        mov r12, rbx
kla_LBB0_18:
        mov qword[course], r12
        push 15
        pop rbx
        push 3
        pop r14
        push -1
        pop r15
kla_LBB0_19:
        mov rdi, r12
        call begin_lesson
kla_LBB0_20:
        call draw
kla_LBB0_21:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kla_LBB0_50
        mov r12, rax
        xor r13d, r13d
        test r12b, 1
        je kla_LBB0_40
        mov r15, rbx
        call key_event
        movzx ebx, ah
        cmp ebx, 1
        sete cl
        test ax, ax
        sets dl
        xor r13d, r13d
        or dl, cl
        jne kla_LBB0_39
        cmp ebx, 28
        movzx r14d, al
        push 13
        pop rax
        cmove r14d, eax
        call clock_ticks
        test r14d, r14d
        je kla_LBB0_39
        test byte[complete], 1
        jne kla_LBB0_39
        mov rcx, rax
        mov rax, qword[cursor]
        cmp rax, qword[lesson_end]
        je kla_LBB0_27
        mov edi, dword[typed]
        mov edx, dword[mistakes]
        mov esi, edi
        or esi, edx
        jne kla_LBB0_30
        mov qword[started], rcx
kla_LBB0_30:
        movzx esi, byte[rax]
        test esi, esi
        je kla_LBB0_31
kla_LBB0_34:
        cmp r14d, esi
        jne kla_LBB0_51
        lea rdx, [rax + 1]
        mov qword[cursor], rdx
        sub rdx, qword[line_start]
        cmp rdx, 39
        jl kla_LBB0_37
        mov qword[line_start], rax
        jmp kla_LBB0_37
kla_LBB0_27:
        mov byte[complete], 1
        jmp kla_LBB0_38
kla_LBB0_31:
        cmp r14d, 32
        je kla_LBB0_33
        cmp r14d, 13
        jne kla_LBB0_34
kla_LBB0_33:
        inc rax
        mov qword[cursor], rax
        mov qword[line_start], rax
        inc dword[current_line]
kla_LBB0_37:
        sub rcx, qword[started]
        inc edi
        mov dword[typed], edi
        mov rax, rcx
        xor edx, edx
        div rdi
        mov rsi, rax
        cmp rcx, rdi
        push 1
        pop rax
        cmovb rsi, rax
        mov eax, 6000
        xor edx, edx
        div rsi
        mov dword[speed], eax
        jmp kla_LBB0_38
kla_LBB0_51:
        inc edx
        mov dword[mistakes], edx
kla_LBB0_38:
        push 1
        pop r13
kla_LBB0_39:
        cmp ebx, 1
        mov rbx, r15
        push 3
        pop r14
        push -1
        pop r15
        je kla_LBB0_50
kla_LBB0_40:
        test r12b, 2
        je kla_LBB0_49
        call click_event
        mov esi, eax
        movzx edi, si
        sar esi, 16
        add esi, -8
        lea ecx, [rdi - 295]
        mov eax, ecx
        xor edx, edx
        mov r8w, 155
        div r8w
        cmp esi, 17
        ja kla_LBB0_49
        cmp ecx, 454
        ja kla_LBB0_49
        cmp dx, 144
        jbe kla_LBB0_44
kla_LBB0_49:
        test r13d, r13d
        jne kla_LBB0_20
        jmp kla_LBB0_21
kla_LBB0_44:
        cmp edi, 449
        ja kla_LBB0_48
        mov r12, qword[lesson_end]
        cmp byte[r12 + 1], -1
        jne kla_LBB0_46
        mov r12, qword[course]
        jmp kla_LBB0_19
kla_LBB0_48:
        cmp edi, 605
        lea rax, [course]
        lea rcx, [lesson]
        cmovb rax, rcx
        mov r12, qword[rax]
        jmp kla_LBB0_19
kla_LBB0_46:
        inc r12
        jmp kla_LBB0_19
kla_LBB0_50:
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
begin_lesson:
        push rbp
        mov rbp, rsp
        mov qword[cursor], rdi
        mov qword[line_start], rdi
        mov qword[lesson], rdi
        push 1
        pop rax
        mov dword[total_lines], eax
        mov dword[current_line], eax
kla_LBB1_1:
        movzx ecx, byte[rdi]
        test ecx, ecx
        je kla_LBB1_4
        cmp ecx, 254
        je kla_LBB1_3
        jmp kla_LBB1_5
kla_LBB1_4:
        inc eax
        mov dword[total_lines], eax
kla_LBB1_5:
        inc rdi
        jmp kla_LBB1_1
kla_LBB1_3:
        and qword[started], 0
        and dword[speed], 0
        mov qword[lesson_end], rdi
        and dword[typed], 0
        and dword[mistakes], 0
        mov byte[complete], 0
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
        sub rsp, 88
        xor edi, edi
        xor esi, esi
        mov edx, 780
        mov ecx, 556
        mov r8d, 13421772
        call rect
        mov rdx, qword[mark]
        push 32
        pop r14
        push 12
        pop rdi
        mov esi, edi
        mov ecx, r14d
        mov r8d, edi
        mov r9d, 43520
        call bitmap
        lea rbx, [rbp - 53]
        mov byte[rbx + 4], 0
        lea rdx, [kla_L_str]
        push 60
        pop rdi
        push 15
        pop r15
        mov esi, r15d
        mov ecx, 11141120
        call small_text
        mov esi, dword[mistakes]
        mov rdi, rbx
        call digits
        push 105
        pop rdi
        mov esi, r15d
        mov rdx, rbx
        mov ecx, 11141120
        call small_text
        lea rdx, [kla_L_str_1]
        mov edi, 140
        mov esi, r15d
        mov ecx, 43520
        call small_text
        mov esi, dword[current_line]
        mov rdi, rbx
        call digits
        mov edi, 195
        mov esi, r15d
        mov rdx, rbx
        mov ecx, 43520
        call small_text
        mov esi, dword[total_lines]
        mov rdi, rbx
        call digits
        mov edi, 252
        mov esi, r15d
        mov rdx, rbx
        mov ecx, 43520
        call small_text
        push 8
        pop r15
        push 18
        pop rbx
        mov edi, 295
        mov esi, r15d
        mov edx, 145
        mov ecx, ebx
        mov r8d, 10079385
        call rect
        mov edi, 450
        mov esi, r15d
        mov edx, 145
        mov ecx, ebx
        mov r8d, 13408665
        call rect
        mov edi, 605
        mov esi, r15d
        mov edx, 145
        mov ecx, ebx
        mov r8d, 14514039
        call rect
        lea rdx, [kla_L_str_2]
        push 14
        pop r15
        mov edi, 310
        mov esi, r15d
        xor ecx, ecx
        call small_text
        lea rdx, [kla_L_str_3]
        mov edi, 465
        mov esi, r15d
        xor ecx, ecx
        call small_text
        lea rdx, [kla_L_str_4]
        mov edi, 626
        mov esi, r15d
        xor ecx, ecx
        call small_text
        movups xmm0, dqword[kla_L__const_draw_result+46]
        movups dqword[rbp - 82], xmm0
        movaps xmm0, dqword[kla_L__const_draw_result+32]
        movaps dqword[rbp - 96], xmm0
        movaps xmm0, dqword[kla_L__const_draw_result+16]
        movaps dqword[rbp - 112], xmm0
        movaps xmm0, dqword[kla_L__const_draw_result]
        movaps dqword[rbp - 128], xmm0
        mov bl, byte[complete]
        cmp bl, 1
        jne kla_LBB2_1
        lea r15, [rbp - 81]
        mov esi, dword[speed]
        mov rdi, r15
        call digits
        movzx eax, byte[r15]
        cmp al, 48
        cmovne r14d, eax
        mov byte[r15], r14b
        lea r15, [rbp - 128]
        jmp kla_LBB2_3
kla_LBB2_1:
        mov r15, qword[line_start]
kla_LBB2_3:
        mov rax, qword[cursor]
        mov qword[rbp - 48], rax
        push 40
        pop r14
        mov r12, qword[large]
        push 18
        pop r13
kla_LBB2_4:
        movzx edx, byte[r15]
        cmp rdx, 254
        je kla_LBB2_14
        cmp r14d, 524
        jg kla_LBB2_14
        test rdx, rdx
        je kla_LBB2_7
        cmp r13d, 740
        jg kla_LBB2_13
        mov r9d, 43520
        test bl, bl
        jne kla_LBB2_12
        mov r9d, 7829367
        cmp r15, qword[rbp - 48]
        jb kla_LBB2_12
        mov r9d, 0
        mov eax, 11141120
        cmove r9d, eax
kla_LBB2_12:
        shl edx, 6
        add rdx, r12
        mov edi, r13d
        mov esi, r14d
        push 16
        pop rcx
        push 32
        pop r8
        call bitmap
        add r13d, 18
        jmp kla_LBB2_13
kla_LBB2_7:
        add r14d, 33
        push 18
        pop r13
kla_LBB2_13:
        inc r15
        jmp kla_LBB2_4
kla_LBB2_14:
        mov edi, 780
        mov esi, 556
        call present
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        mov esi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 3120
        lea rdx, [rdx + 4*rdi]
        add rdx, qword[pixels]
        xor esi, esi
kla_LBB3_1:
        cmp rsi, rax
        je kla_LBB3_6
        xor edi, edi
kla_LBB3_3:
        cmp rcx, rdi
        je kla_LBB3_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp kla_LBB3_3
kla_LBB3_4:
        inc rsi
        add rdx, 3120
        jmp kla_LBB3_1
kla_LBB3_6:
        pop rbp
        ret
bitmap:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, ecx
        mov r10d, ecx
        shr eax, 3
        movsxd rcx, esi
        movsxd rdi, edi
        mov esi, r8d
        imul rcx, rcx, 3120
        lea rdi, [rcx + 4*rdi]
        xor r8d, r8d
kla_LBB4_1:
        cmp r8, rsi
        je kla_LBB4_8
        mov r11, qword[pixels]
        add r11, rdi
        xor ebx, ebx
kla_LBB4_3:
        cmp r10, rbx
        je kla_LBB4_4
        mov ecx, ebx
        shr ecx, 3
        movzx r14d, byte[rdx + rcx]
        mov ecx, ebx
        and cl, 7
        shl r14d, cl
        test r14b, r14b
        jns kla_LBB4_7
        mov dword[r11 + 4*rbx], r9d
kla_LBB4_7:
        inc rbx
        jmp kla_LBB4_3
kla_LBB4_4:
        inc r8
        add rdx, rax
        add rdi, 3120
        jmp kla_LBB4_1
kla_LBB4_8:
        pop rbx
        pop r14
        pop rbp
        ret
small_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        mov ecx, r15d
        mov edx, r12d
        imul rcx, rcx, 3120
        lea rcx, [rcx + 4*rdx]
kla_LBB5_1:
        movzx edx, byte[r14]
        test rdx, rdx
        je kla_LBB5_10
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
kla_LBB5_3:
        cmp rdi, 9
        je kla_LBB5_11
        mov r8, qword[pixels]
        add r8, rsi
        xor r9d, r9d
kla_LBB5_5:
        cmp r9, 6
        je kla_LBB5_6
        movzx r10d, byte[rdx + rdi]
        bt r10d, r9d
        jae kla_LBB5_9
        mov dword[r8 + 4*r9], ebx
kla_LBB5_9:
        inc r9
        jmp kla_LBB5_5
kla_LBB5_6:
        inc rdi
        add rsi, 3120
        jmp kla_LBB5_3
kla_LBB5_11:
        inc r14
        add rcx, 24
        jmp kla_LBB5_1
kla_LBB5_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
digits:
        push rbp
        mov rbp, rsp
        mov eax, esi
        push 3
        pop rcx
        push 10
        pop rsi
kla_LBB6_1:
        test ecx, ecx
        js kla_LBB6_2
        xor edx, edx
        div esi
        or dl, 48
        mov r8d, ecx
        mov byte[rdi + r8], dl
        dec ecx
        jmp kla_LBB6_1
kla_LBB6_2:
        pop rbp
        ret
        align 16
kla_L__const_load_path:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,75,76,65,86,73,83,72,65,47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
kla_L_str:
        db 142,152,136,129,142,138,58,0
kla_L_str_1:
        db 145,146,144,142,138,128,32,32,32,32,32,32,32,32,136,135,0
kla_L_str_2:
        db 145,171,165,164,227,238,233,165,165,32,227,175,224,160,166,173,165,173,168,165,0
kla_L_str_3:
        db 143,174,162,226,174,224,168,226,236,32,227,175,224,160,166,173,165,173,168,165,0
kla_L_str_4:
        db 141,160,231,160,226,236,32,170,227,224,225,32,167,160,173,174,162,174,0
        align 16
kla_L__const_draw_result:
        db 147,175,224,160,166,173,165,173,168,165,32,167,160,162,165,224,232,165,173,174,33,0,145,224,165,164,173,239,239,32,225,170,174,224,174,225,226,236,32,173,160,161,174,224,160,58,32,48,48,48,48,32,167,173,46,47,172,168,173,46,254,0
virtual at kp_decode_end
        align 8
pixels:
        dq 0
        align 8
large:
        rb 8
        align 8
mark:
        rb 8
        align 8
course:
        rb 8
        align 8
lesson:
        rb 8
        align 16
loaded:
        rb 524288
        align 8
cursor:
        rb 8
        align 8
line_start:
        rb 8
        align 4
total_lines:
        rb 4
        align 4
current_line:
        rb 4
        align 8
lesson_end:
        rb 8
        align 8
started:
        rb 8
        align 4
speed:
        rb 4
        align 4
typed:
        rb 4
        align 4
mistakes:
        rb 4
        align 4
complete:
        rb 1
end virtual
