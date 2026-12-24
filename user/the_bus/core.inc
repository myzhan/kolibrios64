; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 2
        pop rdi
        call load_picture
        xor edi, edi
        call load_picture
        push 13
        pop rbx
        mov r12b, 1
        push 7
        pop r15
cmm_LBB0_1:
        xor r14d, r14d
        cmp dword[screen_type], 2
        sete r13b
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB0_2
        cmp byte[cmm_dirty], 1
        jne cmm_LBB0_13
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB0_13:
        mov r14b, r13b
        lea rdx, [2*r14 - 1]
        mov esi, 2065
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_51
        mov r14, rax
        test r14b, 16
        jne cmm_LBB0_51
        bt r14d, 11
        jb cmm_LBB0_3
        test r14b, 2
        je cmm_LBB0_18
        push 3
        pop rdi
        call cmm_read_input
cmm_LBB0_18:
        test r14b, 1
        jne cmm_LBB0_19
        cmp dword[screen_type], 2
        jne cmm_LBB0_1
        mov ecx, dword[don_x]
        mov eax, dword[don_y]
        cmp ecx, dword[bus_x]
        jne cmm_LBB0_46
        mov edx, dword[don_h]
        add edx, eax
        mov esi, dword[bus_y]
        cmp edx, esi
        setg dl
        lea edi, [rsi + 88]
        cmp eax, edi
        setl dil
        and dil, dl
        cmp dil, 1
        jne cmm_LBB0_46
        dec dword[lifes]
        imul edi, ecx, 80
        add edi, 180
        add esi, 10
        push 78
        pop rdx
        push 66
        pop rcx
        mov r8d, 536
        call DrawObject
        mov edi, 150
        call HoldFrame
        call GetNewObstacle
        cmp dword[lifes], 0
        je cmm_LBB0_52
        mov eax, dword[don_y]
cmm_LBB0_46:
        cmp eax, 382
        jl cmm_LBB0_49
        call GetNewObstacle
        mov esi, dword[score]
        lea eax, [rsi + 1]
        mov dword[score], eax
        mov ecx, dword[don_step_y]
        mov edx, ecx
        not edx
        add dword[bus_y], edx
        cdq
        push 15
        pop rdi
        idiv edi
        test edx, edx
        jne cmm_LBB0_50
        add esi, 2
        inc dword[level]
        mov dword[score], esi
        mov dword[bus_y], 290
        inc ecx
        mov dword[don_step_y], ecx
        jmp cmm_LBB0_50
cmm_LBB0_2:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, rbx
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_3:
        cmp dword[cmm_frame_pixels], 197111
        jbe cmm_LBB0_51
        cmp dword[frame_w], 516
        jne cmm_LBB0_8
        cmp dword[frame_h], 382
        jne cmm_LBB0_8
        cmp byte[cmm_left], 1
        jne cmm_LBB0_8
        cmp byte[cmm_top], 0
        jne cmm_LBB0_10
cmm_LBB0_8:
        mov edx, 25035268
        mov ecx, 9830650
        mov rdi, rbx
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_51
        mov byte[cmm_left], r12b
        mov byte[cmm_top], r12b
        mov dword[frame_w], 516
        mov dword[frame_h], 382
cmm_LBB0_10:
        mov rdi, rbx
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 516
        mov ecx, 382
        xor r8d, r8d
        call DrawBar
        call DrawScreen
        jmp cmm_LBB0_1
cmm_LBB0_19:
        call cmm_box_event
        shr rax, 32
        movzx ecx, al
        mov edx, dword[screen_type]
        cmp edx, 1
        jne cmm_LBB0_29
        cmp ecx, 1
        je cmm_LBB0_51
        cmp al, 28
        je cmm_LBB0_25
        movzx eax, al
        cmp eax, 80
        je cmm_LBB0_24
        cmp eax, 72
        jne cmm_LBB0_1
cmm_LBB0_24:
        xor eax, eax
        cmp ecx, 80
        setne al
        mov ecx, dword[active_menu_item]
        lea eax, [rcx + 2*rax]
        inc eax
        and eax, 3
        mov dword[active_menu_item], eax
        call DrawScreen
        jmp cmm_LBB0_1
cmm_LBB0_29:
        cmp ecx, 25
        jne cmm_LBB0_31
        xor edi, edi
        cmp edx, 2
        sete dil
        or edi, 2
        call SetScreen
        jmp cmm_LBB0_1
cmm_LBB0_31:
        cmp edx, 2
        jne cmm_LBB0_1
        cmp al, 77
        je cmm_LBB0_39
        movzx eax, al
        cmp eax, 57
        je cmm_LBB0_38
        cmp eax, 75
        je cmm_LBB0_35
        cmp eax, 1
        jne cmm_LBB0_1
        jmp cmm_LBB0_37
cmm_LBB0_49:
        mov ecx, dword[don_step_y]
        add eax, ecx
        mov dword[don_y], eax
cmm_LBB0_50:
        add ecx, dword[line_y]
        cmp ecx, 20
        mov eax, 0
        cmovge ecx, eax
        mov dword[line_y], ecx
        call DrawScreen
        jmp cmm_LBB0_1
cmm_LBB0_25:
        mov edi, dword[active_menu_item]
        test edi, edi
        je cmm_LBB0_28
        cmp edi, 3
        je cmm_LBB0_51
        call show_notice
        jmp cmm_LBB0_1
cmm_LBB0_28:
        and dword[score], 0
        and dword[level], 0
        push 3
        pop rax
        mov dword[lifes], eax
        mov dword[bus_y], 290
        mov dword[don_step_y], eax
        call GetNewObstacle
        push 2
        pop rdi
        call SetScreen
        jmp cmm_LBB0_1
cmm_LBB0_52:
        xor edi, edi
        xor esi, esi
        mov edx, 516
        mov ecx, 382
        mov r8d, 15983037
        call DrawBar
        push 40
        pop r14
        mov edi, r14d
        mov esi, r14d
        mov edx, 129
        mov ecx, 10783860
        lea r8, [cmm_L_str_9]
        call WriteText
        mov edi, r14d
        push 75
        pop rsi
        mov edx, 129
        mov ecx, 10783860
        lea r8, [cmm_L_str_10]
        call WriteText
        mov edi, dword[score]
        call itoa
        mov edi, r14d
        mov esi, 140
        mov edx, 133
        mov ecx, 10783860
        mov r8, rax
        call WriteTextB
        mov edi, 350
        call HoldFrame
        and dword[active_menu_item], 0
cmm_LBB0_37:
        push 1
        pop rdi
        call SetScreen
        jmp cmm_LBB0_1
cmm_LBB0_38:
        push 1
        pop rax
        sub eax, dword[bus_x]
        jmp cmm_LBB0_40
cmm_LBB0_35:
        xor eax, eax
        jmp cmm_LBB0_40
cmm_LBB0_39:
        push 1
        pop rax
cmm_LBB0_40:
        mov dword[bus_x], eax
        call DrawScreen
        jmp cmm_LBB0_1
cmm_LBB0_51:
        call ExitProcess
DrawScreen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call copy_background
        mov r12d, dword[screen_type]
        cmp r12d, 1
        jne cmm_LBB1_4
        lea r8, [cmm_L_str]
        push 20
        pop rdi
        mov esi, edi
        mov edx, 131
        mov ecx, 15235135
        call WriteTextB
        mov r13d, dword[active_menu_item]
        shl r13, 3
        push 118
        pop r14
        xor ebx, ebx
        mov r15d, 16711680
cmm_LBB1_2:
        cmp rbx, 32
        je cmm_LBB1_8
        lea rax, [MENU_LIST]
        mov r12, qword[rbx + rax]
        push 22
        pop rdi
        mov esi, r14d
        mov edx, 129
        mov ecx, 11184810
        mov r8, r12
        call WriteText
        cmp r13, rbx
        mov ecx, 16777215
        cmove ecx, r15d
        lea esi, [r14 - 2]
        push 20
        pop rdi
        mov edx, 129
        mov r8, r12
        call WriteText
        add r14d, 56
        add rbx, 8
        jmp cmm_LBB1_2
cmm_LBB1_4:
        lea r8, [cmm_L_str_1]
        push 20
        pop rbx
        mov edi, ebx
        mov esi, ebx
        mov edx, 129
        mov ecx, 16777215
        call WriteText
        mov edi, dword[lifes]
        call itoa
        push 46
        pop rsi
        mov edi, ebx
        mov edx, 129
        mov ecx, 16777215
        mov r8, rax
        call WriteText
        lea r8, [cmm_L_str_2]
        push 80
        pop rsi
        mov edi, ebx
        mov edx, 129
        mov ecx, 16777215
        call WriteText
        mov edi, dword[level]
        call itoa
        push 106
        pop rsi
        mov edi, ebx
        mov edx, 129
        mov ecx, 16777215
        mov r8, rax
        call WriteText
        lea r8, [cmm_L_str_3]
        mov edi, ebx
        mov esi, 140
        mov edx, 129
        mov ecx, 16777215
        call WriteText
        mov edi, dword[score]
        call itoa
        mov edi, ebx
        mov esi, 166
        mov edx, 129
        mov ecx, 16777215
        mov r8, rax
        call WriteText
        mov ebx, dword[line_y]
        add ebx, -20
        push 2
        pop r14
        push 10
        pop r15
cmm_LBB1_5:
        cmp ebx, 381
        jg cmm_LBB1_7
        mov edi, 258
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 14543346
        call DrawBar
        lea esi, [rbx + 10]
        mov edi, 258
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 7178139
        call DrawBar
        add ebx, 20
        jmp cmm_LBB1_5
cmm_LBB1_7:
        imul edi, dword[don_x], 78
        add edi, 186
        mov esi, dword[don_y]
        mov ecx, dword[don_h]
        mov r8d, dword[don_image_y]
        push 68
        pop rdx
        call DrawObject
        imul edi, dword[bus_x], 80
        add edi, 200
        mov esi, dword[bus_y]
        push 42
        pop rdx
        push 88
        pop rcx
        mov r8d, 444
        call DrawObject
        cmp r12d, 3
        jne cmm_LBB1_8
        push 60
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 140
        mov r8d, 16711680
        call DrawBar
        lea r8, [cmm_L_str_4]
        push 10
        pop rdi
        push 14
        pop rsi
        mov edx, 131
        mov ecx, 16777215
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
cmm_LBB1_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
DrawBar:
        test edx, edx
        jle cmm_LBB3_4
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
cmm_LBB3_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB3_6
        jmp cmm_LBB3_3
cmm_LBB3_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB3_6:
        cmp r11, rdx
        jl cmm_LBB3_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_2
cmm_LBB3_3:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB3_4:
        ret
WriteTextB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call WriteText
        inc r13d
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8, rbx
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
        sub rsp, 152
        mov dword[rbp - 80], ecx
        mov r9, r8
        test r8, r8
        setne cl
        mov qword[rbp - 176], rsi
        cmp esi, dword[frame_h]
        setl r8b
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl sil
        and sil, r8b
        and sil, cl
        cmp sil, 1
        jne cmm_LBB5_42
        and edx, 7
        mov qword[rbp - 120], rdx
        lea ecx, [rdx + 1]
        lea edx, [rcx + 8*rcx]
        mov dword[rbp - 156], edx
        mov qword[rbp - 104], rcx
        imul ecx, ecx, 6
        mov dword[rbp - 124], ecx
cmm_LBB5_2:
        mov qword[rbp - 168], r9
        movzx ecx, byte[r9]
        test rcx, rcx
        je cmm_LBB5_42
        cmp dword[rbp - 44], eax
        jge cmm_LBB5_42
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 96], rax
        xor ebx, ebx
cmm_LBB5_5:
        mov rax, qword[rbp - 168]
        cmp rbx, 9
        je cmm_LBB5_43
        mov rax, qword[rbp - 96]
        add rax, rbx
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        mov dword[rbp - 68], eax
        mov rax, qword[rbp - 104]
        mov ecx, eax
        imul ecx, ebx
        mov rax, qword[rbp - 176]
        mov qword[rbp - 192], rcx
        add eax, ecx
        mov dword[rbp - 84], eax
        xor ecx, ecx
        mov qword[rbp - 112], rbx
cmm_LBB5_7:
        cmp ecx, 6
        je cmm_LBB5_8
        push 1
        pop rdx
        mov qword[rbp - 64], rcx
        mov rcx, qword[rbp - 64]
        shl edx, cl
        mov rcx, qword[rbp - 64]
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB5_12
        mov edi, ecx
        mov rcx, qword[rbp - 104]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call DrawBar
        mov rcx, qword[rbp - 64]
cmm_LBB5_11:
        inc ecx
        jmp cmm_LBB5_7
cmm_LBB5_12:
        cmp dword[rbp - 120], 0
        je cmm_LBB5_11
        mov eax, ecx
        imul eax, dword[rbp - 104]
        add eax, dword[rbp - 44]
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov edi, eax
        mov dword[rbp - 76], edx
cmm_LBB5_14:
        cmp edi, 1
        jg cmm_LBB5_11
        lea eax, [rdi + rcx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB5_41
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB5_41
        mov rax, qword[rbp - 64]
        mov ecx, eax
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 52], ecx
        shl eax, cl
        mov dword[rbp - 128], eax
        push -1
        pop rax
        mov r8d, eax
        mov qword[rbp - 184], rdi
cmm_LBB5_18:
        cmp r8d, 1
        jg cmm_LBB5_41
        lea eax, [r8 + rbx]
        cmp eax, 8
        ja cmm_LBB5_26
        mov eax, eax
        add rax, qword[rbp - 96]
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB5_26
        mov rcx, qword[rbp - 112]
        mov esi, ecx
        sub esi, r8d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, 8
        ja cmm_LBB5_44
        mov ecx, esi
        add rcx, qword[rbp - 96]
        lea rsi, [cmm_font6]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB5_23
        push 1
        pop r12
        test dword[rbp - 48], ecx
        je cmm_LBB5_33
        and ecx, dword[rbp - 76]
        jne cmm_LBB5_33
        mov rax, qword[rbp - 112]
        sub eax, r8d
        sub eax, r8d
        push 2
        pop r12
        cmp eax, 8
        ja cmm_LBB5_33
        mov esi, dword[rbp - 52]
        cmp esi, 8
        setb dl
        mov eax, eax
        add rax, qword[rbp - 96]
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        xor r12d, r12d
        test dword[rbp - 48], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB5_31
        bt eax, esi
        push 2
        pop r12
        sbb r12d, 0
        jmp cmm_LBB5_33
cmm_LBB5_44:
        cmp dword[rbp - 52], 8
        setb cl
        push 1
        pop r12
        test dl, cl
        je cmm_LBB5_33
cmm_LBB5_25:
        test dword[rbp - 128], eax
        jne cmm_LBB5_26
        jmp cmm_LBB5_33
cmm_LBB5_23:
        test dword[rbp - 48], ecx
        je cmm_LBB5_24
cmm_LBB5_26:
        add r8d, 2
        mov rbx, qword[rbp - 112]
        jmp cmm_LBB5_18
cmm_LBB5_24:
        push 1
        pop r12
        cmp dword[rbp - 52], 7
        jbe cmm_LBB5_25
        jmp cmm_LBB5_33
cmm_LBB5_31:
        mov r12b, cl
        inc r12d
cmm_LBB5_33:
        xor r13d, r13d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 136], r12d
cmm_LBB5_34:
        mov rax, qword[rbp - 120]
        mov r15d, eax
        sub r15d, ecx
        je cmm_LBB5_26
        mov dword[rbp - 140], ecx
        mov rax, qword[rbp - 104]
        mov ecx, eax
        sub ecx, r15d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 132]
        mov dword[rbp - 152], ecx
        mov dword[rbp - 144], r14d
        mov dword[rbp - 148], r13d
cmm_LBB5_36:
        sub r12d, 1
        jb cmm_LBB5_37
        test r8d, r8d
        mov esi, r14d
        cmovs esi, r13d
        mov rax, qword[rbp - 192]
        add eax, esi
        cmp eax, dword[rbp - 156]
        jae cmm_LBB5_40
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 152]
        mov edx, r15d
        push 1
        pop rcx
        mov rbx, r8
        mov r8d, dword[rbp - 80]
        call DrawBar
        mov r8, rbx
cmm_LBB5_40:
        inc r13d
        dec r14d
        jmp cmm_LBB5_36
cmm_LBB5_37:
        mov ecx, dword[rbp - 140]
        inc ecx
        mov r12d, dword[rbp - 136]
        mov r13d, dword[rbp - 148]
        add r13d, r12d
        mov r14d, dword[rbp - 144]
        sub r14d, r12d
        mov rdi, qword[rbp - 184]
        jmp cmm_LBB5_34
cmm_LBB5_41:
        add edi, 2
        mov rcx, qword[rbp - 64]
        jmp cmm_LBB5_14
cmm_LBB5_8:
        inc rbx
        jmp cmm_LBB5_5
cmm_LBB5_43:
        inc rax
        mov ecx, dword[rbp - 124]
        add dword[rbp - 44], ecx
        mov r9, rax
        mov eax, dword[frame_w]
        jmp cmm_LBB5_2
cmm_LBB5_42:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB6_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB6_1
        test edi, edi
        js cmm_LBB6_4
        inc rcx
        jmp cmm_LBB6_5
cmm_LBB6_4:
        mov byte[rcx], 45
cmm_LBB6_5:
        mov rax, rcx
        pop rbp
        ret
DrawObject:
        push rbp
        mov rbp, rsp
        movsxd r8, r8d
        movsxd rax, esi
        movsxd r9, edi
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
        mov edx, edx
        imul r8, r8, 312
        lea rdi, [sprites]
        add rdi, r8
        imul r8, rax, 2064
        lea r9, [r8 + 4*r9]
        lea r8, [frame]
        add r8, r9
cmm_LBB7_1:
        cmp rsi, rcx
        je cmm_LBB7_7
        lea r9, [rsi + rax]
        cmp r9, 381
        jbe cmm_LBB7_3
cmm_LBB7_6:
        inc rsi
        add rdi, 312
        add r8, 2064
        jmp cmm_LBB7_1
cmm_LBB7_3:
        xor r9d, r9d
cmm_LBB7_4:
        cmp rdx, r9
        je cmm_LBB7_6
        mov r10d, dword[rdi + 4*r9]
        mov dword[r8 + 4*r9], r10d
        inc r9
        jmp cmm_LBB7_4
cmm_LBB7_7:
        pop rbp
        ret
SetScreen:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp edi, 1
        sete al
        cmp dword[screen_type], 1
        setne cl
        xor cl, al
        jne cmm_LBB8_2
        xor edi, edi
        cmp ebx, 1
        setne dil
        call load_picture
cmm_LBB8_2:
        mov dword[screen_type], ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawScreen
GetNewObstacle:
        push rbp
        mov rbp, rsp
        push 2
        pop rdi
        call random_below_n
        mov dword[don_x], eax
        push 7
        pop rdi
        call random_below_n
        cdqe
        lea rcx, [don_h_mas]
        mov edx, dword[rcx + 4*rax]
        mov dword[don_h], edx
        and dword[don_image_y], 0
        neg edx
        mov dword[don_y], edx
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        shl rax, 2
        xor esi, esi
cmm_LBB9_1:
        cmp rax, rdx
        je cmm_LBB9_2
        mov edi, dword[rdx + rcx]
        add esi, edi
        add esi, 2
        mov dword[don_image_y], esi
        add rdx, 4
        jmp cmm_LBB9_1
cmm_LBB9_2:
        pop rbp
        ret
HoldFrame:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call cmm_present
        mov edx, ebx
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
cmm_L_str:
        db 84,72,69,32,66,85,83,0
        align 16
MENU_LIST:
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
        dq cmm_L_str_8
cmm_L_str_1:
        db 76,105,102,101,115,0
cmm_L_str_2:
        db 76,101,118,101,108,0
cmm_L_str_3:
        db 83,99,111,114,101,0
cmm_L_str_4:
        db 80,65,85,83,69,0
cmm_L_str_5:
        db 78,101,119,32,103,97,109,101,0
cmm_L_str_6:
        db 67,111,110,116,114,111,108,32,107,101,121,115,0
cmm_L_str_7:
        db 65,98,111,117,116,0
cmm_L_str_8:
        db 69,120,105,116,0
        align 16
don_h_mas:
        dd 36
        dd 72
        dd 36
        dd 74
        dd 24
        dd 64
        dd 48
        dd 74
cmm_L_str_9:
        db 71,65,77,69,32,79,86,69,82,0
cmm_L_str_10:
        db 70,105,110,97,108,32,83,99,111,114,101,0
align 16
cmm_initial:
        align 4
        screen_type = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
WaitEventTimeout.started:
        rb 1
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_left:
        rb 1
        align 4
cmm_top:
        rb 1
        align 4
active_menu_item:
        rb 4
        align 4
lifes:
        rb 4
        align 4
level:
        rb 4
        align 4
score:
        rb 4
        align 1
itoa.buf:
        rb 12
        align 4
line_y:
        rb 4
        align 4
don_x:
        rb 4
        align 4
don_y:
        rb 4
        align 4
don_h:
        rb 4
        align 4
don_image_y:
        rb 4
        align 4
bus_x:
        rb 4
        align 4
bus_y:
        rb 4
        align 4
don_step_y:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
