; Generated native x86-64 assembly.
main:
        push rbp
        mov rbp, rsp
        call kol_main
kol_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 15
        pop rbx
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov dword[seed_o], edx
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov dword[size], 20
        mov dword[x_start], 5
        mov dword[y_start], 30
        mov dword[window_width], 179
        mov dword[window_height], 242
        call init_board
        push 23
        pop r14
        push -1
        pop r15
        mov r13, -9223372036854775792
foxhunt_LBB1_1:
        call wnd_draw
foxhunt_LBB1_2:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, r13
        jne foxhunt_LBB1_6
        test al, 1
        jne foxhunt_LBB1_4
        test al, 6
        je foxhunt_LBB1_2
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov r12, rdx
        and r12d, 768
        cmp r12d, 512
        je foxhunt_LBB1_16
        cmp r12d, 256
        jne foxhunt_LBB1_2
        movzx ecx, ax
        shr eax, 16
        cmp byte[button_w], 1
        jne foxhunt_LBB1_17
        mov edx, ecx
        sub edx, dword[button_x]
        cmp edx, 39
        ja foxhunt_LBB1_17
        cmp byte[button_h], 1
        jne foxhunt_LBB1_17
        mov edx, eax
        sub edx, dword[button_y]
        cmp edx, 15
        jbe foxhunt_LBB1_14
        jmp foxhunt_LBB1_17
foxhunt_LBB1_4:
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        cmp rdx, 60
        je foxhunt_LBB1_14
        cmp rdx, 1
        jne foxhunt_LBB1_2
        jmp foxhunt_LBB1_6
foxhunt_LBB1_14:
        cmp byte[new_id], 0
        je foxhunt_LBB1_2
        jmp foxhunt_LBB1_15
foxhunt_LBB1_16:
        movzx ecx, ax
        shr eax, 16
foxhunt_LBB1_17:
        xor esi, esi
        mov edi, 0
        cmp ecx, dword[window_width]
        ja foxhunt_LBB1_19
        mov edi, ecx
foxhunt_LBB1_19:
        cmp eax, dword[window_height]
        ja foxhunt_LBB1_21
        mov esi, eax
foxhunt_LBB1_21:
        lea rdx, [rbp - 48]
        lea rcx, [rbp - 44]
        call pos_to_grid
        test eax, eax
        jle foxhunt_LBB1_2
        mov eax, dword[result]
        cmp r12d, 256
        jne foxhunt_LBB1_26
        test eax, eax
        jne foxhunt_LBB1_2
        movsxd rax, dword[rbp - 48]
        movsxd rcx, dword[rbp - 44]
        shl rax, 5
        lea rdx, [board]
        add rax, rdx
        cmp byte[rax + 4*rcx + 2], 0
        jne foxhunt_LBB1_2
        jmp foxhunt_LBB1_25
foxhunt_LBB1_26:
        test eax, eax
        jne foxhunt_LBB1_2
        movsxd rax, dword[rbp - 48]
        movsxd rdx, dword[rbp - 44]
        shl rax, 5
        lea rcx, [board]
        add rax, rcx
        lea rcx, [rax + 4*rdx]
        add rcx, 2
        cmp byte[rcx], 0
        je foxhunt_LBB1_28
        mov byte[rcx], 0
        mov eax, dword[foxLeft]
        inc eax
foxhunt_LBB1_30:
        mov dword[foxLeft], eax
        inc dword[moves]
        jmp foxhunt_LBB1_33
foxhunt_LBB1_6:
        call kol_exit
foxhunt_LBB1_15:
        call init_board
        jmp foxhunt_LBB1_1
foxhunt_LBB1_28:
        cmp byte[rax + 4*rdx + 3], 0
        je foxhunt_LBB1_29
        mov eax, dword[foxLeft]
foxhunt_LBB1_33:
        test eax, eax
        jne foxhunt_LBB1_1
        call check
        mov dword[result], eax
        jmp foxhunt_LBB1_1
foxhunt_LBB1_25:
        cmp byte[rax + 4*rcx + 3], 0
        sete byte[rax + 4*rcx + 3]
        inc dword[moves]
        jmp foxhunt_LBB1_1
foxhunt_LBB1_29:
        mov byte[rcx], 1
        mov eax, dword[foxLeft]
        dec eax
        jmp foxhunt_LBB1_30
init_board:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov edx, dword[seed_o]
        lea rcx, [board]
        push 4
        pop rsi
foxhunt_LBB2_1:
        mov rax, rcx
        xor edi, edi
foxhunt_LBB2_2:
        cmp rdi, 8
        je foxhunt_LBB2_3
        mov r8, rax
        xor r9d, r9d
foxhunt_LBB2_11:
        cmp r9, 8
        je foxhunt_LBB2_16
        xor r10d, r10d
foxhunt_LBB2_13:
        cmp r10, 4
        je foxhunt_LBB2_15
        mov byte[r8 + r10], 0
        inc r10
        jmp foxhunt_LBB2_13
foxhunt_LBB2_15:
        inc r9
        add r8, 4
        jmp foxhunt_LBB2_11
foxhunt_LBB2_16:
        inc rdi
        add rax, 32
        jmp foxhunt_LBB2_2
foxhunt_LBB2_3:
        mov eax, esi
foxhunt_LBB2_4:
        sub eax, 1
        jb foxhunt_LBB2_5
        imul edi, edx, 22695477
        inc edi
        imul edx, edi, 22695477
        inc edx
        shr edi, 11
        and edi, 224
        add rdi, rcx
        mov r8d, edx
        shr r8d, 14
        and r8d, 28
        mov byte[r8 + rdi], 1
        jmp foxhunt_LBB2_4
foxhunt_LBB2_5:
        xor edi, edi
        mov r8, rcx
        xor eax, eax
        xor r9d, r9d
foxhunt_LBB2_6:
        cmp rdi, 8
        je foxhunt_LBB2_19
        xor r10d, r10d
        mov r11d, r9d
foxhunt_LBB2_8:
        cmp r10, 8
        je foxhunt_LBB2_18
        lea ebx, [r11 + 1]
        cmp byte[r8 + 4*r10], 1
        cmove eax, ebx
        cmove r9d, ebx
        cmove r11d, ebx
        inc r10
        jmp foxhunt_LBB2_8
foxhunt_LBB2_18:
        inc rdi
        add r8, 32
        jmp foxhunt_LBB2_6
foxhunt_LBB2_19:
        cmp eax, 4
        jl foxhunt_LBB2_1
        mov dword[seed_o], edx
        mov dword[foxN], eax
        lea rdi, [board]
        xor ecx, ecx
        xor r15d, r15d
foxhunt_LBB2_21:
        cmp rcx, 8
        je foxhunt_LBB2_46
        mov rdx, rcx
        shl rdx, 5
        lea r11, [board]
        add rdx, r11
        mov qword[rbp - 56], rdx
        xor ebx, ebx
        mov r14, rcx
        mov dword[rbp - 44], r15d
        mov qword[rbp - 64], rcx
        mov r8d, ecx
foxhunt_LBB2_23:
        mov r13d, r14d
        sub r13d, 7
        mov ecx, 0
        cmovb r13d, ecx
        cmp r14, 7
        push 7
        pop rsi
        cmovb rsi, r14
        test r8d, r8d
        mov r9d, 0
        cmovg r9d, r8d
        test r15d, r15d
        mov edx, 0
        cmovg edx, r15d
        cmp rbx, 8
        je foxhunt_LBB2_45
        mov dword[rbp - 48], r8d
        mov rcx, r13
        shl rcx, 5
        lea r8d, [4*rsi]
        or r8, rcx
        lea r12, [board]
        add r8, r12
        mov rcx, r9
        shl rcx, 5
        lea r10, [rcx + 4*rdx]
        add r10, r12
        mov rcx, qword[rbp - 56]
        lea rcx, [rcx + 4*rbx]
        inc rcx
        xor r12d, r12d
foxhunt_LBB2_25:
        cmp r12, 256
        je foxhunt_LBB2_26
        cmp byte[r11 + r12], 1
        jne foxhunt_LBB2_33
        inc byte[rcx]
foxhunt_LBB2_33:
        add r12, 32
        jmp foxhunt_LBB2_25
foxhunt_LBB2_26:
        xor r12d, r12d
foxhunt_LBB2_27:
        cmp r12, 8
        je foxhunt_LBB2_34
        cmp byte[rdi + 4*r12], 1
        jne foxhunt_LBB2_30
        inc byte[rcx]
foxhunt_LBB2_30:
        inc r12
        jmp foxhunt_LBB2_27
foxhunt_LBB2_34:
        cmp byte[r10], 1
        jne foxhunt_LBB2_36
        inc byte[rcx]
foxhunt_LBB2_36:
        cmp r9, 6
        ja foxhunt_LBB2_38
        inc r9
        lea r12, [rdx + 1]
        add r10, 36
        cmp rdx, 7
        mov rdx, r12
        jb foxhunt_LBB2_34
foxhunt_LBB2_38:
        cmp byte[r8], 1
        jne foxhunt_LBB2_40
        inc byte[rcx]
foxhunt_LBB2_40:
        cmp r13, 6
        ja foxhunt_LBB2_42
        inc r13
        lea rdx, [rsi - 1]
        add r8, 28
        test rsi, rsi
        mov rsi, rdx
        jg foxhunt_LBB2_38
foxhunt_LBB2_42:
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + 4*rbx], 1
        jne foxhunt_LBB2_44
        add byte[rcx], -3
foxhunt_LBB2_44:
        inc rbx
        mov r8d, dword[rbp - 48]
        dec r8d
        inc r15d
        inc r14
        add r11, 4
        jmp foxhunt_LBB2_23
foxhunt_LBB2_45:
        mov rcx, qword[rbp - 64]
        inc rcx
        mov r15d, dword[rbp - 44]
        dec r15d
        add rdi, 32
        jmp foxhunt_LBB2_21
foxhunt_LBB2_46:
        and dword[moves], 0
        mov dword[foxLeft], eax
        and dword[result], 0
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
init_grid_sizes:
        push rbp
        mov rbp, rsp
        mov dword[size], 20
        mov dword[x_start], 5
        mov dword[y_start], 30
        mov dword[window_width], 179
        mov dword[window_height], 242
        pop rbp
        ret
wnd_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14d, dword[window_width]
        mov ebx, dword[window_height]
        add ebx, -24
        test r14d, r14d
        je foxhunt_LBB4_3
        test ebx, ebx
        je foxhunt_LBB4_3
        mov eax, 39022
        xor edx, edx
        div ebx
        cmp eax, r14d
        jae foxhunt_LBB4_4
foxhunt_LBB4_3:
        call kol_exit
foxhunt_LBB4_4:
        mov eax, dword[canvas]
        test eax, eax
        jne foxhunt_LBB4_8
        mov edx, ebx
        shl edx, 16
        or edx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 6553700
        xor r8d, r8d
        call k64_call
        test rax, rax
        jns foxhunt_LBB4_7
        call kol_exit
foxhunt_LBB4_7:
        lea rdx, [foxhunt_L_str]
        push 13
        pop rdi
        push 35
        pop rsi
        push 21
        pop rcx
        xor r8d, r8d
        call k64_call
        mov dword[canvas], r14d
        mov dword[canvas+4], ebx
        mov eax, r14d
foxhunt_LBB4_8:
        imul ebx, r14d
        xor edx, edx
        lea rcx, [canvas]
foxhunt_LBB4_9:
        cmp rbx, rdx
        je foxhunt_LBB4_11
        mov dword[rcx + 4*rdx + 8], 14540287
        inc rdx
        jmp foxhunt_LBB4_9
foxhunt_LBB4_11:
        mov esi, dword[x_start]
        mov dword[button_x], esi
        mov dword[button_y], esi
        mov dl, 1
        mov byte[button_w], dl
        mov byte[button_h], dl
        mov byte[new_id], dl
        lea edx, [rsi + 16]
        lea edi, [rsi + 40]
        lea r8d, [rax + 1]
        imul r8d, esi
        mov r9d, esi
foxhunt_LBB4_12:
        cmp r9d, edx
        jae foxhunt_LBB4_17
        mov r10d, r8d
        mov r11, rsi
foxhunt_LBB4_14:
        cmp r11, rdi
        jae foxhunt_LBB4_16
        mov ebx, r10d
        mov dword[rcx + 4*rbx + 8], 13421806
        inc r11
        inc r10d
        jmp foxhunt_LBB4_14
foxhunt_LBB4_16:
        inc r9d
        add r8d, eax
        jmp foxhunt_LBB4_12
foxhunt_LBB4_17:
        lea edi, [rsi + 8]
        add esi, 5
        lea rdx, [foxhunt_L_str_1]
        mov ecx, -1876811009
        call kol_paint_string
        lea rsi, [foxhunt_L_str_2]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call strcpy
        mov edi, dword[foxLeft]
        lea r14, [rbp - 192]
        mov rsi, r14
        call itoa
        mov rdi, rbx
        mov rsi, r14
        call strcat
        lea rsi, [foxhunt_L_str_3]
        mov rdi, rbx
        call strcat
        mov esi, dword[x_start]
        lea edi, [rsi + 55]
        add esi, 5
        mov rdx, rbx
        mov ecx, -1876811009
        call kol_paint_string
        lea rsi, [foxhunt_L_str_4]
        mov rdi, rbx
        call strcpy
        mov edi, dword[moves]
        mov rsi, r14
        call itoa
        mov rdi, rbx
        mov rsi, r14
        call strcat
        mov esi, dword[x_start]
        lea edi, [rsi + 110]
        add esi, 5
        mov rdx, rbx
        mov ecx, -1876811009
        call kol_paint_string
        xor ebx, ebx
foxhunt_LBB4_18:
        cmp ebx, 9
        je foxhunt_LBB4_19
        mov eax, dword[size]
        mov esi, dword[y_start]
        lea ecx, [rsi + 8*rax]
        mov edi, eax
        imul edi, ebx
        add edi, dword[x_start]
        mov edx, edi
        call kol_paint_line
        mov edi, dword[x_start]
        mov eax, dword[size]
        lea edx, [rdi + 8*rax]
        mov ecx, eax
        imul ecx, ebx
        add ecx, dword[y_start]
        mov esi, ecx
        call kol_paint_line
        inc ebx
        jmp foxhunt_LBB4_18
foxhunt_LBB4_19:
        lea r15, [board+2]
        xor r12d, r12d
        push 2
        pop r14
        lea rbx, [foxhunt_L_str_5]
foxhunt_LBB4_20:
        cmp r12, 8
        je foxhunt_LBB4_21
        xor r13d, r13d
foxhunt_LBB4_29:
        cmp r13, 8
        je foxhunt_LBB4_33
        cmp byte[r15 + 4*r13], 1
        jne foxhunt_LBB4_32
        mov eax, dword[size]
        mov ecx, r13d
        imul ecx, eax
        mov esi, eax
        imul esi, r12d
        cdq
        idiv r14d
        lea edi, [rax - 4]
        add edi, dword[x_start]
        add edi, esi
        lea esi, [rax + rcx]
        add esi, -4
        add esi, dword[y_start]
        mov rdx, rbx
        mov ecx, -1876789470
        call kol_paint_string
foxhunt_LBB4_32:
        inc r13
        jmp foxhunt_LBB4_29
foxhunt_LBB4_33:
        inc r12
        add r15, 32
        jmp foxhunt_LBB4_20
foxhunt_LBB4_21:
        lea r15, [board+3]
        xor r12d, r12d
        lea rbx, [rbp - 128]
foxhunt_LBB4_22:
        cmp r12, 8
        je foxhunt_LBB4_35
        xor r13d, r13d
foxhunt_LBB4_24:
        cmp r13, 8
        je foxhunt_LBB4_34
        cmp byte[r15 + 4*r13], 1
        jne foxhunt_LBB4_27
        movsx edi, byte[r15 + 4*r13 - 2]
        mov rsi, rbx
        call itoa
        mov eax, dword[size]
        mov ecx, r13d
        imul ecx, eax
        mov esi, eax
        imul esi, r12d
        cdq
        idiv r14d
        lea edi, [rax - 4]
        add edi, dword[x_start]
        add edi, esi
        lea esi, [rax + rcx]
        add esi, -4
        add esi, dword[y_start]
        mov rdx, rbx
        mov ecx, -1876811009
        call kol_paint_string
foxhunt_LBB4_27:
        inc r13
        jmp foxhunt_LBB4_24
foxhunt_LBB4_34:
        inc r12
        add r15, 32
        jmp foxhunt_LBB4_22
foxhunt_LBB4_35:
        mov eax, dword[result]
        test eax, eax
        jle foxhunt_LBB4_37
        mov rax, 9324241397882959
        lea rbx, [rbp - 64]
        mov qword[rbx + 8], rax
        mov rax, 2329522379933950038
        mov qword[rbx], rax
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 52]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1876789470
        call kol_paint_string
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 53]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1876789470
        call kol_paint_string
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 51]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1876789470
        call kol_paint_string
        mov eax, dword[result]
foxhunt_LBB4_37:
        test eax, eax
        jns foxhunt_LBB4_47
        lea r15, [board]
        xor r12d, r12d
        lea rbx, [foxhunt_L_str_5]
foxhunt_LBB4_39:
        cmp r12, 8
        je foxhunt_LBB4_46
        xor r13d, r13d
foxhunt_LBB4_41:
        cmp r13, 8
        je foxhunt_LBB4_45
        cmp byte[r15 + 4*r13], 1
        jne foxhunt_LBB4_44
        mov eax, dword[size]
        mov ecx, r13d
        imul ecx, eax
        mov esi, eax
        imul esi, r12d
        cdq
        idiv r14d
        lea edi, [rax - 2]
        add edi, dword[x_start]
        add edi, esi
        lea esi, [rax + rcx]
        add esi, -2
        add esi, dword[y_start]
        mov rdx, rbx
        mov ecx, -1862327774
        call kol_paint_string
foxhunt_LBB4_44:
        inc r13
        jmp foxhunt_LBB4_41
foxhunt_LBB4_45:
        inc r12
        add r15, 32
        jmp foxhunt_LBB4_39
foxhunt_LBB4_46:
        mov rax, 2325300336888061984
        lea rbx, [rbp - 64]
        mov qword[rbx + 8], rax
        mov rax, 2325300298232438855
        mov qword[rbx], rax
        mov dword[rbx + 16], 2170962
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 68]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1862327774
        call kol_paint_string
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 69]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1862327774
        call kol_paint_string
        mov eax, dword[window_width]
        cdq
        idiv r14d
        lea edi, [rax - 67]
        mov esi, dword[window_height]
        add esi, -42
        mov rdx, rbx
        mov ecx, -1862327774
        call kol_paint_string
foxhunt_LBB4_47:
        mov r8d, dword[canvas]
        mov r9d, dword[canvas+4]
        and qword[rsp], 0
        lea rsi, [canvas+8]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        call k64_call6
        test rax, rax
        jns foxhunt_LBB4_49
        call kol_exit
foxhunt_LBB4_49:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kol_paint_string:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov r8, rdx
        mov edx, edi
        shl edx, 16
        or edx, esi
        and ecx, 16777215
        or ecx, -2013265920
        lea rax, [canvas]
        mov qword[rsp], rax
        push 13
        pop rdi
        mov esi, 159
        xor r9d, r9d
        call k64_call6
        add rsp, 16
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        xor eax, eax
foxhunt_LBB6_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne foxhunt_LBB6_1
        pop rbp
        ret
itoa:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
foxhunt_LBB7_1:
        mov eax, edi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp edi, 9
        mov edi, eax
        ja foxhunt_LBB7_1
        mov ecx, ecx
        mov rax, rcx
foxhunt_LBB7_3:
        sub rax, 1
        jb foxhunt_LBB7_5
        mov cl, byte[rbp + rcx - 11]
        mov byte[rsi], cl
        inc rsi
        mov rcx, rax
        jmp foxhunt_LBB7_3
foxhunt_LBB7_5:
        mov byte[rsi], 0
        add rsp, 10
        pop rbp
        ret
strcat:
        push rbp
        mov rbp, rsp
        dec rdi
foxhunt_LBB8_1:
        cmp byte[rdi + 1], 0
        lea rdi, [rdi + 1]
        jne foxhunt_LBB8_1
        pop rbp
        jmp strcpy
kol_paint_line:
        push rbp
        mov rbp, rsp
        mov eax, dword[canvas]
        mov r8d, eax
        imul r8d, esi
        lea r9, [canvas]
foxhunt_LBB9_1:
        cmp esi, ecx
        ja foxhunt_LBB9_6
        mov r10d, edi
foxhunt_LBB9_3:
        cmp r10d, edx
        ja foxhunt_LBB9_5
        lea r11d, [r8 + r10]
        mov dword[r9 + 4*r11 + 8], 51
        inc r10d
        jmp foxhunt_LBB9_3
foxhunt_LBB9_5:
        inc esi
        add r8d, eax
        jmp foxhunt_LBB9_1
foxhunt_LBB9_6:
        pop rbp
        ret
grid_to_pos:
        push rbp
        mov rbp, rsp
        imul edi, dword[size]
        add edi, dword[x_start]
        mov dword[rdx], edi
        imul esi, dword[size]
        add esi, dword[y_start]
        mov dword[rcx], esi
        pop rbp
        ret
check:
        push rbp
        mov rbp, rsp
        lea rcx, [board+2]
        xor edx, edx
        push 1
        pop rax
        push -1
        pop rsi
foxhunt_LBB11_1:
        cmp rdx, 8
        je foxhunt_LBB11_6
        xor edi, edi
foxhunt_LBB11_3:
        cmp rdi, 8
        je foxhunt_LBB11_7
        mov r8b, byte[rcx + 4*rdi - 2]
        lea r9, [rdi + 1]
        cmp r8b, byte[rcx + 4*rdi]
        mov rdi, r9
        je foxhunt_LBB11_3
        jmp foxhunt_LBB11_5
foxhunt_LBB11_7:
        inc rdx
        add rcx, 32
        jmp foxhunt_LBB11_1
foxhunt_LBB11_5:
        mov eax, esi
foxhunt_LBB11_6:
        pop rbp
        ret
pos_to_grid:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov eax, edi
        sub eax, dword[x_start]
        xor edx, edx
        div dword[size]
        mov dword[r8], eax
        sub esi, dword[y_start]
        mov eax, esi
        xor edx, edx
        div dword[size]
        mov dword[rcx], eax
        cmp dword[r8], 8
        setae cl
        test eax, eax
        sets dl
        or dl, cl
        cmp eax, 8
        setge al
        or al, dl
        movzx eax, al
        neg eax
        or eax, 1
        pop rbp
        ret
kol_exit:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp k64_call
foxhunt_L_str:
        db 70,111,120,72,117,110,116,32,118,48,46,50,32,98,121,32,65,108,98,111,109,0
foxhunt_L_str_1:
        db 78,101,119,0
foxhunt_L_str_2:
        db 70,58,0
foxhunt_L_str_3:
        db 47,52,0
foxhunt_L_str_4:
        db 77,58,0
foxhunt_L_str_5:
        db 70,0
        align 16
foxhunt_L__const_wnd_draw_victory:
        db 86,32,73,32,67,32,84,32,79,32,82,32,89,32,33,0
        align 16
foxhunt_L__const_wnd_draw_game_over:
        db 71,32,65,32,77,32,69,32,32,32,79,32,86,32,69,32,82,32,33,0
virtual at 0x100600000
        align 16
board:
        rb 256
        align 4
foxN:
        dd 0
        align 4
foxLeft:
        dd 0
        align 4
moves:
        dd 0
        align 4
result:
        dd 0
        align 4
size:
        dd 0
        align 4
x_start:
        dd 0
        align 4
y_start:
        dd 0
        align 4
window_width:
        dd 0
        align 4
window_height:
        dd 0
        align 4
seed_o:
        rb 4
        align 4
canvas:
        rb 156096
        align 4
button_x:
        rb 4
        align 4
button_y:
        rb 4
        align 4
button_w:
        rb 1
        align 4
button_h:
        rb 1
        align 4
new_id:
        rb 1
end virtual
