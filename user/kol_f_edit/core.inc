; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov rbx, rdi
        call _ZL8new_formv
        test rbx, rbx
        je cmm_LBB0_3
        cmp byte[rbx], 0
        je cmm_LBB0_3
        mov rdi, rbx
        call _ZL9open_formPKc
cmm_LBB0_3:
        cmp dword[cmm_frame_pixels], 419200
        jae cmm_LBB0_5
cmm_LBB0_4:
        call _ZL11ExitProcessv
cmm_LBB0_5:
        cmp dword[frame_w], 800
        jne cmm_LBB0_9
        cmp dword[frame_h], 524
        jne cmm_LBB0_9
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_9
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_11
cmm_LBB0_9:
        mov edx, 34341664
        mov ecx, 5767268
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_4
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 800
        mov dword[frame_h], 524
cmm_LBB0_11:
        push 13
        pop rdi
        push 35
        pop rsi
        lea rdx, [cmm_L_str_35]
        push 26
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 800
        mov ecx, 524
        mov r8d, 15330801
        call _ZL7DrawBariiiij
        cmp dword[_ZL9code_view], 0
        je cmm_LBB0_26
        and dword[rsp], 0
        push 8
        pop rbx
        mov edi, ebx
        push 6
        pop r14
        mov esi, r14d
        push 108
        pop r15
        mov edx, r15d
        push 12
        pop rcx
        mov r8d, ecx
        lea r9, [cmm_L_str_62]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        push 120
        pop rdi
        mov esi, r14d
        push 114
        pop rdx
        push 13
        pop rcx
        push 17
        pop r8
        lea r9, [cmm_L_str_63]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 238
        mov esi, r14d
        mov edx, r15d
        push 14
        pop rcx
        push 11
        pop r8
        lea r9, [cmm_L_str_64]
        call _ZL6buttoniiiiiPKcb
        mov edi, 362
        push 10
        pop rsi
        lea rdx, [_ZL11source_path]
        push 53
        pop rcx
        mov r8d, 2383505
        call _ZL7clippediiPKcij
        mov edi, ebx
        push 38
        pop r14
        mov esi, r14d
        mov edx, 784
        mov ecx, 432
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov edi, ebx
        mov esi, r14d
        push 48
        pop rdx
        mov ecx, 432
        mov r8d, 14018296
        call _ZL7DrawBariiiij
        mov r13, qword[_ZL6source]
        mov ecx, dword[_ZL10source_top]
        lea edx, [rcx + 24]
        movsxd rax, dword[_ZL11source_left]
        mov qword[rbp - 152], rax
        mov esi, eax
        neg esi
        xor ebx, ebx
        mov qword[rbp - 56], rcx
        mov dword[rbp - 72], edx
        mov dword[rbp - 112], esi
cmm_LBB0_13:
        mov al, byte[r13]
        test al, al
        je cmm_LBB0_25
        cmp ebx, edx
        jge cmm_LBB0_25
        mov r15d, esi
        mov r14, r13
cmm_LBB0_16:
        test al, al
        je cmm_LBB0_19
        movzx eax, al
        cmp eax, 10
        je cmm_LBB0_19
        mov al, byte[r14 + 1]
        inc r14
        inc r15d
        jmp cmm_LBB0_16
cmm_LBB0_19:
        mov eax, ebx
        sub eax, ecx
        jge cmm_LBB0_21
        inc ebx
        jmp cmm_LBB0_24
cmm_LBB0_21:
        imul r12d, eax, 18
        add r12d, 39
        inc ebx
        mov edi, ebx
        call _ZL4itoai
        push 12
        pop rdi
        mov esi, r12d
        mov rdx, rax
        mov ecx, 2383505
        call _ZL4textiiPKcj
        test r15d, r15d
        jle cmm_LBB0_23
        add r13, qword[rbp - 152]
        cmp r15d, 90
        push 90
        pop rax
        cmovae r15d, eax
        push 64
        pop rdi
        mov esi, r12d
        mov rdx, r13
        mov ecx, r15d
        mov r8d, 2105376
        call _ZL7clippediiPKcij
cmm_LBB0_23:
        mov rcx, qword[rbp - 56]
        mov edx, dword[rbp - 72]
        mov esi, dword[rbp - 112]
cmm_LBB0_24:
        cmp byte[r14], 1
        sbb r14, -1
        mov r13, r14
        jmp cmm_LBB0_13
cmm_LBB0_25:
        mov rdx, qword[_ZL6status]
        push 10
        pop rbx
        mov edi, ebx
        mov esi, 476
        mov ecx, 2383505
        call _ZL4textiiPKcj
        lea rdx, [cmm_L_str_65]
        jmp cmm_LBB0_97
cmm_LBB0_26:
        and dword[rsp], 0
        push 8
        pop rdi
        push 6
        pop r14
        mov esi, r14d
        push 68
        pop rdx
        push 2
        pop rcx
        push 12
        pop r8
        lea r9, [cmm_L_str_36]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        push 80
        pop rdi
        mov esi, r14d
        push 72
        pop r13
        mov edx, r13d
        push 3
        pop rcx
        push 22
        pop r8
        lea r9, [cmm_L_str_37]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 156
        mov esi, r14d
        mov edx, r13d
        push 4
        pop rcx
        push 17
        pop r15
        mov r8d, r15d
        lea r9, [cmm_L_str_38]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 232
        mov esi, r14d
        push 86
        pop rdx
        push 5
        pop rcx
        mov r8d, r15d
        lea r9, [cmm_L_str_39]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 322
        mov esi, r14d
        mov edx, r13d
        mov ecx, r14d
        push 33
        pop r8
        lea r9, [cmm_L_str_40]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 398
        mov esi, r14d
        mov edx, r13d
        push 7
        pop r12
        mov ecx, r12d
        push 34
        pop rbx
        mov r8d, ebx
        lea r9, [cmm_L_str_41]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 474
        mov esi, r14d
        mov edx, r13d
        push 9
        pop rcx
        push 30
        pop r8
        lea r9, [cmm_L_str_42]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 550
        mov esi, r14d
        push 76
        pop rdx
        push 10
        pop r13
        mov ecx, r13d
        push 31
        pop r8
        lea r9, [cmm_L_str_43]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 630
        mov esi, r14d
        push 84
        pop r15
        mov edx, r15d
        push 8
        pop rcx
        mov r8d, r12d
        lea r9, [cmm_L_str_44]
        call _ZL6buttoniiiiiPKcb
        and dword[rsp], 0
        mov edi, 718
        mov esi, r14d
        push 74
        pop rdx
        push 12
        pop rcx
        push 11
        pop r8
        lea r9, [cmm_L_str_45]
        call _ZL6buttoniiiiiPKcb
        mov edi, r13d
        mov esi, ebx
        lea rdx, [cmm_L_str_46]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        push 80
        pop r14
        mov edi, r14d
        push 33
        pop rsi
        mov edx, 710
        push 18
        pop rcx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        xor r8d, r8d
        cmp dword[_ZL7editing], 2
        setge r8b
        lea rcx, [_ZL4path]
        lea rax, [_ZL4edit]
        cmovge rcx, rax
        mov edi, r15d
        mov esi, ebx
        push 87
        pop rdx
        call _ZL9show_editiiiPKcb
        mov edi, r13d
        push 59
        pop rsi
        lea rdx, [cmm_L_str_47]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        mov ebx, r14d
        push 1
        pop r14
        push 106
        pop r15
        lea r12, [cmm_L__const__ZL4drawv_images]
cmm_LBB0_27:
        cmp r14, 7
        je cmm_LBB0_29
        mov r8d, dword[r12 + 4*r14]
        lea rax, [_ZL5names]
        mov r9, qword[rax + 8*r14]
        mov eax, dword[_ZL4tool]
        xor edx, edx
        cmp r14, rax
        sete dl
        lea ecx, [r14 + 20]
        mov dword[rsp], edx
        push 8
        pop rdi
        mov esi, ebx
        mov edx, r15d
        call _ZL6buttoniiiiiPKcb
        inc r14
        add ebx, 26
        jmp cmm_LBB0_27
cmm_LBB0_29:
        mov edi, r13d
        mov esi, 244
        lea rdx, [cmm_L_str_48]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        mov ebx, 264
        push 8
        pop rdi
        mov esi, 264
        mov edx, r15d
        mov ecx, 198
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        movsxd r15, dword[_ZL4page]
        mov eax, dword[_ZL5total]
        mov ecx, dword[_ZL8selected]
        mov dword[rbp - 72], ecx
        mov dword[rbp - 60], eax
        cdqe
        mov qword[rbp - 56], rax
        lea eax, [r15 + 1]
        mov qword[rbp - 112], rax
        lea r12, [4*r15]
        xor r13d, r13d
cmm_LBB0_30:
        cmp r13, 11
        je cmm_LBB0_35
        lea rax, [r15 + r13]
        cmp rax, qword[rbp - 56]
        jge cmm_LBB0_35
        lea rax, [r12 + 4*r13]
        lea rcx, [_ZL6visual]
        mov r14d, dword[rcx + rax]
        cmp r14d, dword[rbp - 72]
        jne cmm_LBB0_34
        push 8
        pop rdi
        mov esi, ebx
        push 106
        pop rdx
        push 18
        pop rcx
        mov r8d, 14018296
        call _ZL7DrawBariiiij
cmm_LBB0_34:
        mov rax, qword[rbp - 112]
        lea edi, [rax + r13]
        call _ZL4itoai
        lea esi, [rbx + 1]
        push 10
        pop rdi
        mov rdx, rax
        mov ecx, 2383505
        call _ZL4textiiPKcj
        mov edi, r14d
        call _ZL7kind_ofi
        cdqe
        lea rcx, [_ZL5names]
        mov r8, qword[rcx + 8*rax]
        lea esi, [rbx + 4]
        push 36
        pop rdi
        mov edx, 128
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        inc r13
        add ebx, 18
        jmp cmm_LBB0_30
cmm_LBB0_35:
        call _ZL8canvas_wv
        mov r14d, eax
        call _ZL8canvas_hv
        mov r15d, eax
        push 120
        pop rdi
        push 56
        pop rsi
        mov edx, 476
        mov ecx, 388
        mov r8d, 11780558
        call _ZL7DrawBariiiij
        mov ebx, dword[_ZL4form]
        mov edi, ebx
        push 7
        pop rsi
        mov edx, 5273242
        call _ZL4propiii
        mov edi, 128
        push 66
        pop rsi
        mov edx, r14d
        push 24
        pop rcx
        mov r8d, eax
        call _ZL7DrawBariiiij
        call _ZL12window_titlev
        lea ecx, [r14 + 65526]
        shr ecx, 3
        and ecx, 8191
        mov edi, 134
        push 70
        pop rsi
        mov rdx, rax
        mov r8d, 16777215
        call _ZL7clippediiPKcij
        mov edi, ebx
        push 6
        pop rsi
        mov edx, 16053750
        call _ZL4propiii
        mov edi, 128
        push 90
        pop rsi
        mov qword[rbp - 184], r14
        mov edx, r14d
        mov qword[rbp - 176], r15
        mov ecx, r15d
        mov r8d, eax
        call _ZL7DrawBariiiij
        xor r12d, r12d
        mov ebx, dword[rbp - 60]
cmm_LBB0_36:
        movsxd rax, ebx
        cmp r12, rax
        jge cmm_LBB0_76
        lea rax, [_ZL6visual]
        mov r14d, dword[rax + 4*r12]
        mov edi, r14d
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB0_75
        mov r15d, eax
        mov qword[rbp - 128], r12
        mov dword[rbp - 60], ebx
        movsxd r12, r14d
        mov edi, r12d
        lea rsi, [rbp - 84]
        lea rdx, [rbp - 80]
        lea rcx, [rbp - 44]
        lea r8, [rbp - 76]
        call _ZL6boundsiRiS_S_S_
        call _ZL8canvas_wv
        mov ecx, eax
        mov r13d, dword[rbp - 84]
        lea eax, [r13 + 128]
        mov qword[rbp - 104], rax
        mov ebx, dword[rbp - 80]
        lea eax, [rbx + 90]
        mov dword[rbp - 96], eax
        cmp r15d, 6
        je cmm_LBB0_51
        cmp r15d, 2
        je cmm_LBB0_44
        sub ecx, r13d
        cmp r15d, 5
        je cmm_LBB0_45
        cmp r15d, 1
        jne cmm_LBB0_52
        imul rax, r12, 214
        lea rcx, [_ZL7project]
        test byte[rax + rcx + 210], 1
        jne cmm_LBB0_63
        mov ebx, dword[rbp - 44]
        mov r14d, dword[rbp - 76]
        mov edi, r12d
        push 5
        pop rsi
        mov edx, 8827866
        call _ZL4propiii
        mov r12, qword[rbp - 104]
        mov edi, r12d
        mov r15d, dword[rbp - 96]
        mov esi, r15d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, eax
        call _ZL7DrawBariiiij
        dec ebx
        dec r14d
        mov edi, r12d
        mov esi, r15d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 16777215
        mov r9d, 4545908
        jmp cmm_LBB0_64
cmm_LBB0_44:
        mov dword[rbp - 116], r14d
        mov r14d, dword[rbp - 44]
        mov r15d, dword[rbp - 76]
        mov edi, r12d
        push 4
        pop rsi
        mov edx, 16777215
        call _ZL4propiii
        mov rdi, qword[rbp - 104]
        mov qword[rbp - 144], r12
        mov r12d, dword[rbp - 96]
        mov esi, r12d
        mov edx, r14d
        mov ecx, r15d
        mov r8d, eax
        call _ZL7DrawBariiiij
        lea eax, [r14 - 1]
        mov dword[rbp - 56], eax
        dec r15d
        mov edi, dword[rbp - 116]
        push 6
        pop rsi
        mov edx, 2383505
        call _ZL4propiii
        mov rdi, qword[rbp - 104]
        mov esi, r12d
        mov edx, dword[rbp - 56]
        mov ecx, r15d
        mov r8d, eax
        mov r9d, eax
        call _ZL15DrawRectangle3Diiiijj
        add r13d, 132
        add ebx, 93
        mov rdi, qword[rbp - 144]
        push 10
        pop rsi
        call _ZL5fieldii
        mov r15, rax
        add r14d, -8
        mov eax, r14d
        cdq
        push 8
        pop rsi
        idiv esi
        mov r14d, eax
        mov edi, dword[rbp - 116]
        mov edx, 2105376
        call _ZL4propiii
        mov edi, r13d
        mov esi, ebx
        mov rdx, r15
        jmp cmm_LBB0_69
cmm_LBB0_45:
        mov dword[rbp - 132], ecx
        mov qword[rbp - 144], r12
        mov edi, r14d
        xor esi, esi
        call _ZL5fieldii
        mov rbx, rax
        movzx eax, byte[rax]
        cmp eax, 39
        je cmm_LBB0_47
        cmp eax, 34
        jne cmm_LBB0_71
cmm_LBB0_47:
        xor ecx, ecx
        mov r12, qword[rbp - 128]
        mov r13, qword[rbp - 104]
cmm_LBB0_48:
        mov dl, byte[rbx + rcx + 1]
        test dl, dl
        je cmm_LBB0_62
        cmp dl, al
        je cmm_LBB0_62
        mov byte[rbp + rcx - 256], dl
        inc rcx
        jmp cmm_LBB0_48
cmm_LBB0_51:
        mov ebx, dword[rbp - 44]
        mov r14d, dword[rbp - 76]
        mov edi, r12d
        xor esi, esi
        mov edx, 12111582
        call _ZL4propiii
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 96]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, eax
        call _ZL7DrawBariiiij
        jmp cmm_LBB0_70
cmm_LBB0_52:
        mov qword[rbp - 56], rbx
        mov dword[rbp - 132], ecx
        xor eax, eax
        cmp r15d, 4
        setne al
        lea ebx, [rax + 2*rax + 3]
        lea esi, [rax + 2*rax + 4]
        mov dword[rbp - 116], r14d
        mov edi, r14d
        mov edx, 2383505
        call _ZL4propiii
        mov dword[rbp - 112], eax
        mov eax, dword[rbp - 44]
        mov ecx, dword[rbp - 76]
        mov qword[rbp - 72], rcx
        mov edi, r12d
        mov qword[rbp - 192], rbx
        mov esi, ebx
        mov rbx, rax
        mov edx, 16777215
        call _ZL4propiii
        mov qword[rbp - 144], r12
        mov r14, qword[rbp - 104]
        mov edi, r14d
        mov esi, dword[rbp - 96]
        mov edx, ebx
        mov r12, qword[rbp - 72]
        mov ecx, r12d
        mov r8d, eax
        call _ZL7DrawBariiiij
        lea edx, [rbx - 1]
        lea ecx, [r12 - 1]
        mov edi, r14d
        mov esi, dword[rbp - 96]
        mov r8d, dword[rbp - 112]
        mov r9d, r8d
        call _ZL15DrawRectangle3Diiiijj
        cmp r15d, 4
        jne cmm_LBB0_65
        mov edi, dword[_ZL4form]
        push 6
        pop rsi
        mov edx, 15330801
        call _ZL4propiii
        mov dword[rbp - 56], eax
        mov rax, qword[rbp - 72]
        cmp ebx, eax
        cmovl eax, ebx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ecx, eax
        imul ecx, eax
        mov dword[rbp - 72], ecx
        lea ecx, [rax - 1]
        imul ecx, ecx
        mov dword[rbp - 152], ecx
        mov rcx, qword[rbp - 104]
        add ecx, eax
        mov qword[rbp - 200], rcx
        mov ecx, eax
        neg ecx
        mov edx, eax
        cmovns edx, ecx
        mov dword[rbp - 168], edx
        add eax, eax
        mov qword[rbp - 208], rax
        mov dword[rbp - 164], ecx
        mov qword[rbp - 216], rbx
cmm_LBB0_54:
        cmp ecx, dword[rbp - 168]
        je cmm_LBB0_67
        mov r14d, ecx
        imul r14d, ecx
        mov rax, qword[rbp - 200]
        mov qword[rbp - 160], rcx
        lea r13d, [rax + rcx]
        mov rax, qword[rbp - 208]
        mov ebx, eax
        mov r12d, dword[rbp - 96]
        mov r15d, dword[rbp - 164]
cmm_LBB0_56:
        sub ebx, 1
        jb cmm_LBB0_61
        mov eax, r15d
        imul eax, r15d
        add eax, r14d
        mov r8d, dword[rbp - 56]
        cmp eax, dword[rbp - 72]
        ja cmm_LBB0_59
        mov r8d, dword[rbp - 112]
        cmp eax, dword[rbp - 152]
        jbe cmm_LBB0_60
cmm_LBB0_59:
        mov edi, r13d
        mov esi, r12d
        push 1
        pop rcx
        mov edx, ecx
        call _ZL7DrawBariiiij
cmm_LBB0_60:
        inc r15d
        inc r12d
        jmp cmm_LBB0_56
cmm_LBB0_61:
        mov rcx, qword[rbp - 160]
        inc ecx
        mov rbx, qword[rbp - 216]
        jmp cmm_LBB0_54
cmm_LBB0_62:
        mov eax, ecx
        mov byte[rbp + rax - 256], 0
        lea rbx, [rbp - 256]
        jmp cmm_LBB0_72
cmm_LBB0_63:
        mov edi, r14d
        push 5
        pop rsi
        mov edx, 8827866
        call _ZL4propiii
        mov edx, dword[rbp - 44]
        dec edx
        mov ecx, dword[rbp - 76]
        dec ecx
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 96]
        mov r8d, eax
        mov r9d, eax
cmm_LBB0_64:
        call _ZL15DrawRectangle3Diiiijj
        jmp cmm_LBB0_70
cmm_LBB0_65:
        mov rdi, qword[rbp - 72]
        mov r14, qword[rbp - 144]
        imul rax, r14, 214
        lea rcx, [_ZL7project]
        test byte[rax + rcx + 210], 1
        push 5
        pop rsi
        je cmm_LBB0_68
        add r13d, 131
        mov rsi, qword[rbp - 56]
        add esi, 93
        lea edx, [rbx - 6]
        mov rcx, rdi
        add ecx, -6
        mov edi, r13d
        mov r8d, dword[rbp - 112]
        call _ZL7DrawBariiiij
        push 5
        pop rsi
        jmp cmm_LBB0_68
cmm_LBB0_67:
        push 7
        pop rsi
        mov r14, qword[rbp - 144]
cmm_LBB0_68:
        mov edi, r14d
        push 6
        pop rdx
        call _ZL4propiii
        mov r12d, dword[rbp - 132]
        cmp eax, r12d
        mov ecx, r12d
        cmovl ecx, eax
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
        add ebx, ecx
        mov r15, qword[rbp - 104]
        add r15d, ebx
        mov r13, qword[rbp - 192]
        lea esi, [r13 + 3]
        mov edi, r14d
        call _ZL5fieldii
        mov rcx, rbx
        mov rbx, rax
        sub r12d, ecx
        mov eax, r12d
        cdq
        push 8
        pop rcx
        idiv ecx
        mov r14d, eax
        add r13d, 2
        mov edi, dword[rbp - 116]
        mov esi, r13d
        mov edx, 2105376
        call _ZL4propiii
        mov edi, r15d
        mov esi, dword[rbp - 96]
        mov rdx, rbx
cmm_LBB0_69:
        mov ecx, r14d
        mov r8d, eax
        call _ZL7clippediiPKcij
cmm_LBB0_70:
        mov ebx, dword[rbp - 60]
        mov r12, qword[rbp - 128]
        jmp cmm_LBB0_75
cmm_LBB0_71:
        mov r12, qword[rbp - 128]
        mov r13, qword[rbp - 104]
cmm_LBB0_72:
        mov r15d, r14d
        mov rdi, qword[rbp - 144]
        imul rax, rdi, 214
        lea rcx, [_ZL7project]
        test byte[rax + rcx + 210], 2
        je cmm_LBB0_74
        mov r14d, dword[rbp - 44]
        mov eax, dword[rbp - 76]
        mov dword[rbp - 56], eax
        push 4
        pop rsi
        mov edx, 16777215
        call _ZL4propiii
        mov edi, r13d
        mov esi, dword[rbp - 96]
        mov edx, r14d
        mov ecx, dword[rbp - 56]
        mov r8d, eax
        call _ZL7DrawBariiiij
cmm_LBB0_74:
        mov eax, dword[rbp - 132]
        cdq
        push 8
        pop rcx
        idiv ecx
        mov r14d, eax
        mov edi, r15d
        push 3
        pop rsi
        mov edx, 2105376
        call _ZL4propiii
        mov edi, r13d
        mov esi, dword[rbp - 96]
        mov rdx, rbx
        mov ecx, r14d
        mov r8d, eax
        call _ZL7clippediiPKcij
        mov ebx, dword[_ZL5total]
cmm_LBB0_75:
        inc r12
        jmp cmm_LBB0_36
cmm_LBB0_76:
        mov r13d, dword[_ZL8selected]
        mov edi, r13d
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB0_78
        mov edi, r13d
        lea rsi, [rbp - 80]
        lea rdx, [rbp - 44]
        lea rcx, [rbp - 256]
        lea r8, [rbp - 84]
        call _ZL6boundsiRiS_S_S_
        mov r14d, dword[rbp - 80]
        mov ebx, dword[rbp - 44]
        mov r15d, dword[rbp - 256]
        mov eax, dword[rbp - 84]
        jmp cmm_LBB0_79
cmm_LBB0_78:
        xor ebx, ebx
        xor r14d, r14d
        mov r15, qword[rbp - 184]
        mov rax, qword[rbp - 176]
cmm_LBB0_79:
        lea edi, [r14 + 126]
        lea esi, [rbx + 88]
        lea edx, [r15 + 3]
        lea ecx, [rax + 3]
        mov r8d, 2383505
        mov r9d, 2383505
        mov r12, rax
        call _ZL15DrawRectangle3Diiiijj
        mov edi, r13d
        call _ZL7kind_ofi
        cmp eax, 5
        je cmm_LBB0_81
        lea edi, [r15 + r14]
        add edi, 125
        lea esi, [r12 + rbx + 87]
        push 7
        pop rcx
        mov edx, ecx
        mov r8d, 2383505
        call _ZL7DrawBariiiij
cmm_LBB0_81:
        movsxd rax, r13d
        mov qword[rbp - 96], rax
        mov dword[rbp - 152], r13d
        mov edi, r13d
        call _ZL7kind_ofi
        mov r14d, eax
        mov edi, 606
        push 60
        pop rbx
        mov esi, ebx
        lea rdx, [cmm_L_str_49]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        mov dword[rbp - 160], r14d
        movsxd r14, r14d
        lea rax, [_ZL5names]
        mov rdx, qword[rax + 8*r14]
        mov edi, 698
        mov esi, ebx
        mov ecx, 2105376
        call _ZL4textiiPKcj
        mov edi, r14d
        call _ZL6fieldsi
        mov r15d, eax
        mov eax, dword[_ZL7editing]
        mov dword[rbp - 56], eax
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        mov eax, dword[_ZL8property]
        mov qword[rbp - 72], rax
        imul rax, r14, 88
        mov qword[rbp - 112], rax
        push 90
        pop rax
        mov r13d, eax
        xor r14d, r14d
cmm_LBB0_82:
        cmp r15, r14
        je cmm_LBB0_86
        cmp dword[rbp - 56], 1
        sete r12b
        mov rax, qword[rbp - 112]
        lea rax, [rax + 8*r14]
        lea rcx, [_ZL6labels]
        mov rdx, qword[rcx + rax]
        mov edi, 606
        mov esi, r13d
        mov ecx, 2105376
        call _ZL4textiiPKcj
        lea esi, [r13 - 2]
        mov edi, 674
        push 116
        pop rdx
        push 20
        pop rcx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        cmp qword[rbp - 72], r14
        sete bl
        lea rcx, [_ZL4edit]
        and bl, r12b
        jne cmm_LBB0_85
        mov edi, dword[rbp - 152]
        mov esi, r14d
        call _ZL5fieldii
        mov rcx, rax
cmm_LBB0_85:
        movzx r8d, bl
        mov edi, 676
        mov esi, r13d
        push 14
        pop rdx
        call _ZL9show_editiiiPKcb
        inc r14
        add r13d, 29
        jmp cmm_LBB0_82
cmm_LBB0_86:
        mov r14d, dword[rbp - 160]
        cmp r14d, 1
        je cmm_LBB0_92
        cmp r14d, 2
        push 10
        pop rbx
        je cmm_LBB0_91
        lea rdx, [cmm_L_str_50]
        cmp r14d, 3
        je cmm_LBB0_93
        cmp r14d, 5
        jne cmm_LBB0_94
        lea rdx, [cmm_L_str_53]
        jmp cmm_LBB0_93
cmm_LBB0_91:
        lea rdx, [cmm_L_str_52]
        jmp cmm_LBB0_93
cmm_LBB0_92:
        lea rdx, [cmm_L_str_51]
        push 10
        pop rbx
cmm_LBB0_93:
        mov edi, 606
        mov esi, 414
        mov ecx, 2105376
        call _ZL4textiiPKcj
        imul rax, qword[rbp - 96], 214
        lea rcx, [_ZL7project]
        movzx eax, byte[rax + rcx + 210]
        xor ecx, ecx
        cmp r14d, 5
        sete cl
        inc ecx
        test ecx, eax
        lea rdx, [cmm_L_str_54]
        lea rax, [cmm_L_str_55]
        cmove rdx, rax
        mov edi, 726
        mov esi, 414
        mov ecx, 2383505
        call _ZL4textiiPKcj
cmm_LBB0_94:
        push 126
        pop rdi
        mov esi, 450
        lea rdx, [cmm_L_str_56]
        mov ecx, 2383505
        call _ZL4textiiPKcj
        lea rdx, [cmm_L_str_39]
        cmp dword[rbp - 56], 4
        je cmm_LBB0_96
        mov rdx, qword[_ZL6status]
cmm_LBB0_96:
        mov r14d, dword[rbp - 56]
        cmp r14d, 3
        lea rax, [cmm_L_str_57]
        cmove rdx, rax
        mov edi, ebx
        mov esi, 476
        mov ecx, 2383505
        call _ZL4textiiPKcj
        cmp dword[_ZL4tool], 0
        lea rdx, [cmm_L_str_59]
        lea rax, [cmm_L_str_60]
        cmove rdx, rax
        test r14d, r14d
        lea rax, [cmm_L_str_58]
        cmovne rdx, rax
        mov edi, 300
        mov esi, 476
        mov ecx, 2105376
        call _ZL4textiiPKcj
        lea rdx, [cmm_L_str_61]
cmm_LBB0_97:
        mov edi, ebx
        mov esi, 498
        mov ecx, 2105376
        call _ZL4textiiPKcj
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB0_111
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB0_100
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB0_100:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r14d, dword[_ZL5mouse.2]
        mov eax, r14d
        and eax, 7
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea rbx, [2*rcx - 1]
cmm_LBB0_101:
        mov esi, 2075
        push 15
        pop rdi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14b, 7
        je cmm_LBB0_117
        test rax, rax
        jne cmm_LBB0_117
        mov r13d, dword[_ZL5mouse.0]
        mov r12d, dword[_ZL5mouse.1]
        mov r15d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB0_106
        cmp r12d, dword[_ZL5mouse.1]
        jne cmm_LBB0_106
        mov eax, dword[_ZL5mouse.2]
        xor r15d, eax
        and r15d, 7
        and eax, 1792
        or eax, r15d
        je cmm_LBB0_101
cmm_LBB0_106:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB0_107:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB0_112
cmm_LBB0_108:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _ZL13cmm_mouse_getv
        cmp dword[_ZL9code_view], 0
        je cmm_LBB0_132
        imul edi, dword[_ZL5mouse.3], 3
cmm_LBB0_110:
        xor esi, esi
        call _ZL11scroll_codeii
        jmp cmm_LBB0_5
cmm_LBB0_111:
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
        jmp cmm_LBB0_5
cmm_LBB0_112:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB0_113:
        test rcx, rcx
        je cmm_LBB0_108
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB0_116
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB0_134
cmm_LBB0_116:
        add rcx, -20
        jmp cmm_LBB0_113
cmm_LBB0_117:
        test rax, rax
        js cmm_LBB0_4
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB0_135
        bt eax, 11
        jb cmm_LBB0_5
        test al, 2
        jne cmm_LBB0_107
        test al, 8
        jne cmm_LBB0_148
        test al, 1
        je cmm_LBB0_5
        call cmm_box_event
        mov rbx, rax
        shr rax, 32
        mov ecx, ebx
        test bl, bl
        je cmm_LBB0_158
cmm_LBB0_124:
        movzx r12d, al
        mov rdx, rbx
        shr rdx, 56
        cmp r12d, 28
        movzx ecx, cl
        mov esi, ecx
        push 13
        pop rdi
        cmove esi, edi
        test dl, 1
        cmove esi, ecx
        cmp r12d, 53
        mov r15d, esi
        push 47
        pop rcx
        cmove r15d, ecx
        test dl, 1
        cmove r15d, esi
        test al, al
        js cmm_LBB0_5
        mov r13d, dword[_ZL7editing]
        test r13d, r13d
        je cmm_LBB0_173
        lea rdi, [_ZL4edit]
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        mov eax, 160
        cmp r13d, 1
        jne cmm_LBB0_128
        mov edi, dword[_ZL8selected]
        call _ZL7kind_ofi
        mov esi, dword[_ZL8property]
        mov edi, eax
        call _ZL4roomii
cmm_LBB0_128:
        cmp r12d, 28
        je cmm_LBB0_147
        cmp r12d, 1
        jne cmm_LBB0_179
        and dword[_ZL7editing], 0
cmm_LBB0_131:
        lea rax, [cmm_L_str_92]
        mov qword[_ZL6status], rax
        jmp cmm_LBB0_5
cmm_LBB0_132:
        mov r14d, dword[_ZL5mouse.0]
        mov ebx, dword[_ZL5mouse.1]
        mov edx, dword[_ZL5mouse.3]
        test edx, edx
        setne sil
        lea ecx, [r14 - 8]
        cmp ecx, 106
        setb dil
        lea eax, [rbx - 264]
        cmp eax, 198
        setb r8b
        and r8b, dil
        and r8b, sil
        cmp r8b, 1
        jne cmm_LBB0_137
        lea eax, [rdx + 2*rdx]
        add eax, dword[_ZL4page]
        mov ecx, dword[_ZL5total]
        cmp ecx, 12
        push 11
        pop rdx
        cmovl ecx, edx
        add ecx, -11
        cmp eax, ecx
        cmovl ecx, eax
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
        mov dword[_ZL4page], ecx
        jmp cmm_LBB0_5
cmm_LBB0_134:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB0_135:
        cmp edi, 1
        push 11
        pop rax
        cmove edi, eax
cmm_LBB0_136:
        call _ZL7commandi
        jmp cmm_LBB0_5
cmm_LBB0_137:
        mov edx, dword[_ZL5mouse.2]
        test dx, 257
        je cmm_LBB0_145
        bt edx, 8
        jb cmm_LBB0_146
        mov r15d, dword[_ZL4drag]
        test r15d, r15d
        je cmm_LBB0_5
        sub r14d, dword[_ZL8anchor_x]
        mov al, byte[_ZL7changed]
        setne cl
        or cl, al
        sub ebx, dword[_ZL8anchor_y]
        setne dl
        or dl, cl
        test dl, 1
        je cmm_LBB0_5
        test al, 1
        jne cmm_LBB0_143
        call _ZL10checkpointv
cmm_LBB0_143:
        mov byte[_ZL7changed], 1
        cmp r15d, 1
        jne cmm_LBB0_157
        mov edi, dword[_ZL8selected]
        add r14d, dword[_ZL7start_x]
        add ebx, dword[_ZL7start_y]
        mov esi, r14d
        mov edx, ebx
        call _ZL8positioniii
        jmp cmm_LBB0_5
cmm_LBB0_145:
        and dword[_ZL4drag], 0
        jmp cmm_LBB0_5
cmm_LBB0_146:
        and dword[_ZL7pending], 0
        and dword[_ZL4drag], 0
        xor edx, edx
        cmp dword[_ZL7editing], edx
        je cmm_LBB0_149
cmm_LBB0_147:
        call _ZL10apply_editv
        jmp cmm_LBB0_5
cmm_LBB0_148:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.3], eax
        jmp cmm_LBB0_108
cmm_LBB0_149:
        lea edx, [r14 - 80]
        cmp edx, 710
        setb dl
        lea esi, [rbx - 33]
        cmp esi, 19
        setb sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB0_153
cmm_LBB0_150:
        push 2
cmm_LBB0_151:
        pop rdi
        xor esi, esi
        call _ZL10begin_editii
        jmp cmm_LBB0_5
cmm_LBB0_153:
        cmp eax, 198
        setb dl
        cmp ecx, 106
        setb cl
        and cl, dl
        cmp cl, 1
        jne cmm_LBB0_169
        movsxd rcx, dword[_ZL4page]
        movzx eax, al
        mov dl, 18
        div dl
        movzx eax, al
        add rax, rcx
        cmp eax, dword[_ZL5total]
        jge cmm_LBB0_156
        lea rcx, [_ZL6visual]
        mov edi, dword[rcx + 4*rax]
        call _ZL6choosei
cmm_LBB0_156:
        and dword[_ZL4tool], 0
        jmp cmm_LBB0_5
cmm_LBB0_157:
        add r14d, dword[_ZL7start_w]
        add ebx, dword[_ZL7start_h]
        mov edi, r14d
        mov esi, ebx
        call _ZL13resize_objectii
        jmp cmm_LBB0_5
cmm_LBB0_158:
        cmp al, 71
        je cmm_LBB0_216
        movzx ecx, al
        cmp ecx, 72
        je cmm_LBB0_209
        cmp ecx, 73
        je cmm_LBB0_217
        cmp ecx, 75
        je cmm_LBB0_211
        cmp ecx, 83
        je cmm_LBB0_214
        cmp ecx, 79
        je cmm_LBB0_215
        cmp ecx, 80
        je cmm_LBB0_208
        cmp ecx, 81
        je cmm_LBB0_212
        cmp ecx, 82
        je cmm_LBB0_210
        cmp ecx, 77
        jne cmm_LBB0_213
        mov cl, -77
        jmp cmm_LBB0_124
cmm_LBB0_169:
        mov r13d, dword[_ZL8selected]
        mov edi, r13d
        call _ZL7kind_ofi
        mov r15d, eax
        lea eax, [r14 - 606]
        cmp eax, 183
        ja cmm_LBB0_177
        cmp ebx, 88
        jl cmm_LBB0_5
        mov edi, r15d
        call _ZL6fieldsi
        imul eax, eax, 29
        add eax, 88
        cmp ebx, eax
        jge cmm_LBB0_204
        add ebx, -88
        mov eax, ebx
        xor edx, edx
        push 29
        pop rcx
        div ecx
        push 1
        pop rdi
        mov esi, eax
        call _ZL10begin_editii
        jmp cmm_LBB0_5
cmm_LBB0_173:
        cmp r12d, 63
        je cmm_LBB0_175
        mov eax, dword[_ZL9code_view]
        test eax, eax
        sete cl
        cmp r12d, 1
        setne dl
        or dl, cl
        jne cmm_LBB0_196
cmm_LBB0_175:
        push 12
cmm_LBB0_176:
        pop rdi
        jmp cmm_LBB0_136
cmm_LBB0_177:
        mov dword[_ZL8anchor_x], r14d
        mov dword[_ZL8anchor_y], ebx
        and dword[_ZL7start_y], 0
        mov byte[_ZL7changed], 0
        and dword[_ZL7start_x], 0
        call _ZL8canvas_wv
        mov r12d, eax
        mov dword[_ZL7start_w], eax
        call _ZL8canvas_hv
        mov dword[_ZL7start_h], eax
        test r15d, r15d
        je cmm_LBB0_181
        mov edi, r13d
        lea rsi, [_ZL7start_x]
        lea rdx, [_ZL7start_y]
        lea rcx, [_ZL7start_w]
        lea r8, [_ZL7start_h]
        call _ZL6boundsiRiS_S_S_
        mov edx, dword[_ZL7start_x]
        mov r12d, dword[_ZL7start_w]
        mov ecx, dword[_ZL7start_y]
        mov eax, dword[_ZL7start_h]
        jmp cmm_LBB0_182
cmm_LBB0_179:
        bt rbx, 42
        setae cl
        cmp r12d, 30
        setne dl
        or dl, cl
        jne cmm_LBB0_192
        mov byte[_ZL11replace_all], 1
        jmp cmm_LBB0_5
cmm_LBB0_181:
        xor ecx, ecx
        xor edx, edx
cmm_LBB0_182:
        mov r13d, dword[_ZL4tool]
        cmp r15d, 5
        je cmm_LBB0_187
        test r13d, r13d
        jne cmm_LBB0_187
        add r12d, edx
        mov edx, r14d
        sub edx, r12d
        add edx, -125
        cmp edx, 6
        ja cmm_LBB0_187
        add eax, ecx
        mov ecx, ebx
        sub ecx, eax
        add ecx, -87
        cmp ecx, 6
        ja cmm_LBB0_187
        mov dword[_ZL4drag], 2
        jmp cmm_LBB0_5
cmm_LBB0_187:
        lea r15d, [r14 - 128]
        lea r12d, [rbx - 90]
        cmp r14d, 128
        setl al
        cmp ebx, 90
        setl cl
        or cl, al
        jne cmm_LBB0_5
        call _ZL8canvas_wv
        cmp r15d, eax
        jae cmm_LBB0_5
        call _ZL8canvas_hv
        cmp r12d, eax
        jae cmm_LBB0_5
        test r13d, r13d
        je cmm_LBB0_230
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        xor ecx, ecx
        call _ZL10add_objectiiib
        jmp cmm_LBB0_5
cmm_LBB0_192:
        cmp r12d, 83
        je cmm_LBB0_194
        cmp r12d, 14
        jne cmm_LBB0_221
cmm_LBB0_194:
        cmp byte[_ZL11replace_all], 1
        jne cmm_LBB0_218
        mov byte[_ZL4edit], 0
        jmp cmm_LBB0_220
cmm_LBB0_196:
        cmp r12d, 65
        je cmm_LBB0_225
        cmp r12d, 64
        je cmm_LBB0_136
        test eax, eax
        je cmm_LBB0_226
        lea eax, [r12 - 71]
        ror eax, 1
        cmp eax, 5
        je cmm_LBB0_229
        cmp eax, 1
        je cmm_LBB0_229
        cmp eax, 4
        je cmm_LBB0_241
        test eax, eax
        jne cmm_LBB0_242
        and dword[_ZL11source_left], 0
        and dword[_ZL10source_top], 0
        jmp cmm_LBB0_5
cmm_LBB0_204:
        add ebx, -414
        cmp ebx, 17
        ja cmm_LBB0_5
        movsxd rbx, r13d
        cmp r15d, 5
        ja cmm_LBB0_5
        push 46
        pop rax
        bt eax, r15d
        jae cmm_LBB0_5
        cmp r15d, 5
        sete r14b
        call _ZL10checkpointv
        inc r14b
        imul rax, rbx, 214
        lea rcx, [_ZL7project]
        xor byte[rax + rcx + 210], r14b
        jmp cmm_LBB0_5
cmm_LBB0_208:
        mov cl, -79
        jmp cmm_LBB0_124
cmm_LBB0_209:
        mov cl, -78
        jmp cmm_LBB0_124
cmm_LBB0_210:
        mov cl, -71
        jmp cmm_LBB0_124
cmm_LBB0_211:
        mov cl, -80
        jmp cmm_LBB0_124
cmm_LBB0_212:
        mov cl, -73
        jmp cmm_LBB0_124
cmm_LBB0_213:
        xor ecx, ecx
        jmp cmm_LBB0_124
cmm_LBB0_214:
        mov cl, -74
        jmp cmm_LBB0_124
cmm_LBB0_215:
        mov cl, -75
        jmp cmm_LBB0_124
cmm_LBB0_216:
        mov cl, -76
        jmp cmm_LBB0_124
cmm_LBB0_217:
        mov cl, -72
        jmp cmm_LBB0_124
cmm_LBB0_218:
        test r14d, r14d
        je cmm_LBB0_220
        movsxd rax, r14d
        lea rcx, [_ZL4edit]
        mov byte[rax + rcx - 1], 0
cmm_LBB0_220:
        mov byte[_ZL11replace_all], 0
        jmp cmm_LBB0_5
cmm_LBB0_221:
        lea ecx, [r15 - 127]
        bt rbx, 42
        jb cmm_LBB0_5
        cmp cl, -95
        jb cmm_LBB0_5
        cmp byte[_ZL11replace_all], 0
        mov ecx, 0
        cmovne r14d, ecx
        mov byte[_ZL11replace_all], 0
        movsxd rdx, r14d
        lea rcx, [rdx + 1]
        cmp ecx, eax
        jge cmm_LBB0_5
        lea rax, [_ZL4edit]
        mov byte[rdx + rax], r15b
        mov byte[rcx + rax], 0
        jmp cmm_LBB0_5
cmm_LBB0_225:
        push 14
        jmp cmm_LBB0_176
cmm_LBB0_226:
        cmp r12d, 1
        jne cmm_LBB0_239
        cmp dword[_ZL4tool], 0
        je cmm_LBB0_239
        and dword[_ZL4tool], 0
        jmp cmm_LBB0_131
cmm_LBB0_229:
        cmp r12d, 73
        push 24
        pop rdi
        push -24
        pop rax
        cmove edi, eax
        jmp cmm_LBB0_110
cmm_LBB0_230:
        mov r14d, dword[_ZL5total]
cmm_LBB0_231:
        test r14d, r14d
        jle cmm_LBB0_238
        lea rax, [_ZL6visual]
        mov ebx, dword[rax + 4*r14 - 4]
        mov edi, ebx
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB0_237
        mov edi, ebx
        lea rsi, [_ZL7start_x]
        lea rdx, [_ZL7start_y]
        lea rcx, [_ZL7start_w]
        lea r8, [_ZL7start_h]
        call _ZL6boundsiRiS_S_S_
        mov eax, dword[_ZL7start_x]
        cmp r15d, eax
        jl cmm_LBB0_237
        add eax, dword[_ZL7start_w]
        cmp r15d, eax
        jge cmm_LBB0_237
        mov eax, dword[_ZL7start_y]
        cmp r12d, eax
        jl cmm_LBB0_237
        add eax, dword[_ZL7start_h]
        cmp r12d, eax
        jl cmm_LBB0_252
cmm_LBB0_237:
        dec r14
        jmp cmm_LBB0_231
cmm_LBB0_238:
        mov edi, dword[_ZL4form]
        call _ZL6choosei
        jmp cmm_LBB0_5
cmm_LBB0_239:
        cmp r12d, 1
        jne cmm_LBB0_243
        push 11
        jmp cmm_LBB0_176
cmm_LBB0_241:
        mov edi, dword[_ZL12source_lines]
        jmp cmm_LBB0_110
cmm_LBB0_242:
        xor edi, edi
        cmp r12d, 80
        sete dil
        xor eax, eax
        cmp r12d, 72
        sete al
        sub edi, eax
        xor esi, esi
        cmp r12d, 77
        sete sil
        xor eax, eax
        cmp r12d, 75
        sete al
        sub esi, eax
        shl esi, 3
        call _ZL11scroll_codeii
        jmp cmm_LBB0_5
cmm_LBB0_243:
        cmp r12d, 31
        sete cl
        cmp r12d, 60
        je cmm_LBB0_250
        mov rax, rbx
        shr rax, 42
        and cl, al
        jne cmm_LBB0_250
        cmp r12d, 24
        sete cl
        cmp r12d, 61
        je cmm_LBB0_251
        and al, cl
        jne cmm_LBB0_251
        cmp r12d, 62
        je cmm_LBB0_150
        bt rbx, 42
        setae al
        cmp r12d, 49
        setne cl
        or cl, al
        jne cmm_LBB0_253
        push 2
        jmp cmm_LBB0_176
cmm_LBB0_250:
        push 4
        jmp cmm_LBB0_176
cmm_LBB0_251:
        push 3
        jmp cmm_LBB0_176
cmm_LBB0_252:
        mov edi, ebx
        call _ZL6choosei
        mov dword[_ZL4drag], 1
        jmp cmm_LBB0_5
cmm_LBB0_253:
        bt rbx, 42
        setae al
        cmp r12d, 44
        setne cl
        or cl, al
        jne cmm_LBB0_255
        push 6
        jmp cmm_LBB0_176
cmm_LBB0_255:
        bt rbx, 42
        setae al
        cmp r12d, 21
        setne cl
        or cl, al
        jne cmm_LBB0_257
        push 7
        jmp cmm_LBB0_176
cmm_LBB0_257:
        bt rbx, 42
        setae al
        cmp r12d, 46
        setne cl
        or cl, al
        jne cmm_LBB0_259
        push 9
        jmp cmm_LBB0_176
cmm_LBB0_259:
        bt rbx, 42
        setae al
        cmp r12d, 47
        setne cl
        or cl, al
        push 10
        pop rdi
        je cmm_LBB0_136
        cmp r12d, 83
        je cmm_LBB0_267
        cmp r12d, 28
        je cmm_LBB0_268
        cmp r12d, 15
        jne cmm_LBB0_269
        mov ecx, dword[_ZL5total]
        test ecx, ecx
        mov edx, 0
        cmovg edx, ecx
        mov esi, dword[_ZL8selected]
        shl rdx, 2
        xor edi, edi
        push 1
        pop rax
cmm_LBB0_264:
        cmp rdx, rdi
        je cmm_LBB0_5
        lea r8, [_ZL6visual]
        cmp dword[rdi + r8], esi
        je cmm_LBB0_274
        inc eax
        add rdi, 4
        jmp cmm_LBB0_264
cmm_LBB0_267:
        push 8
        jmp cmm_LBB0_176
cmm_LBB0_268:
        push 1
        jmp cmm_LBB0_151
cmm_LBB0_269:
        cmp r12d, 77
        sete r15b
        cmp r12d, 75
        sete r13b
        cmp r12d, 80
        sete dl
        cmp r12d, 72
        sete r12b
        mov eax, r13d
        xor al, r15b
        mov ecx, r12d
        xor cl, dl
        or cl, al
        cmp cl, 1
        jne cmm_LBB0_5
        mov byte[rbp - 56], dl
        and dword[rbp - 256], 0
        and dword[rbp - 84], 0
        call _ZL8canvas_wv
        mov dword[rbp - 80], eax
        call _ZL8canvas_hv
        mov dword[rbp - 44], eax
        mov r14d, dword[_ZL8selected]
        mov edi, r14d
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB0_272
        mov edi, r14d
        lea rsi, [rbp - 256]
        lea rdx, [rbp - 84]
        lea rcx, [rbp - 80]
        lea r8, [rbp - 44]
        call _ZL6boundsiRiS_S_S_
cmm_LBB0_272:
        mov dword[rbp - 72], r14d
        xor eax, eax
        mov al, r15b
        mov r15d, eax
        xor eax, eax
        mov al, r13b
        sub r15d, eax
        xor r14d, r14d
        mov cl, byte[rbp - 56]
        mov r14b, cl
        xor eax, eax
        mov al, r12b
        sub r14d, eax
        call _ZL10checkpointv
        mov rax, 3298534883328
        test rbx, rax
        je cmm_LBB0_275
        add r15d, dword[rbp - 80]
        add r14d, dword[rbp - 44]
        mov edi, r15d
        mov esi, r14d
        call _ZL13resize_objectii
        jmp cmm_LBB0_5
cmm_LBB0_274:
        cdq
        idiv ecx
        lea rax, [_ZL6visual]
        mov edi, dword[rax + 4*rdx]
        call _ZL6choosei
        jmp cmm_LBB0_5
cmm_LBB0_275:
        mov r12d, dword[rbp - 72]
        mov edi, r12d
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB0_277
        mov ebx, dword[rbp - 256]
        mov edx, dword[rbp - 84]
        jmp cmm_LBB0_278
cmm_LBB0_277:
        mov edi, r12d
        push 2
        pop rsi
        xor edx, edx
        call _ZL4propiii
        mov ebx, eax
        mov edi, r12d
        push 3
        pop rsi
        xor edx, edx
        call _ZL4propiii
        mov edx, eax
cmm_LBB0_278:
        add ebx, r15d
        add edx, r14d
        mov edi, r12d
        mov esi, ebx
        call _ZL8positioniii
        jmp cmm_LBB0_5
_ZL8new_formv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[_ZL5count], 1
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        call _ZL11init_recordii
        call _ZL13index_objectsv
        xor edi, edi
        call _ZL6choosei
        lea rdi, [_ZL4path]
        lea rsi, [cmm_L_str]
        mov edx, 160
        call _ZL9copy_textPcPKci
        mov byte[_ZL8own_path], bl
        lea rax, [cmm_L_str_1]
        mov qword[_ZL6status], rax
        mov byte[_ZL5dirty], bl
        and dword[_ZL7history], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL9open_formPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        cmp eax, 159
        ja cmm_LBB2_23
        push 34
        pop rdi
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB2_23
        test byte[rbp - 112], 24
        setne al
        mov rcx, qword[rbp - 80]
        cmp rcx, 54789
        setae dl
        or dl, al
        jne cmm_LBB2_23
        lea r15, [_ZL8incoming]
        push 31
        pop rdi
        mov rsi, rbx
        mov rdx, r15
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB2_23
        mov r12, qword[rbp - 80]
        cmp r12d, 218
        jl cmm_LBB2_23
        lea r13d, [r12 - 4]
        mov ecx, 214
        mov eax, r13d
        xor edx, edx
        div ecx
        test edx, edx
        jne cmm_LBB2_23
        mov eax, r12d
        and eax, 2147483647
        cmp dword[rax + r15 - 4], 0
        je cmm_LBB2_7
cmm_LBB2_23:
        lea rax, [cmm_L_str_33]
        mov qword[_ZL6status], rax
cmm_LBB2_25:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_7:
        mov eax, r13d
        lea r14, [_ZL8incoming+4]
        xor r9d, r9d
        mov qword[rbp - 56], 0
        mov dword[rbp - 44], r13d
        mov qword[rbp - 64], rax
cmm_LBB2_8:
        cmp r9, rax
        jae cmm_LBB2_22
        cmp dword[r9 + r15], 0
        je cmm_LBB2_23
        mov qword[rbp - 72], r9
        lea rdi, [r15 + r9]
        call _ZL8identifyPKh
        test eax, eax
        js cmm_LBB2_11
        mov r13d, eax
        sete al
        mov rcx, qword[rbp - 56]
        or cl, al
        mov qword[rbp - 56], rcx
        mov edi, r13d
        call _ZL6fieldsi
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        mov ecx, r13d
        imul rcx, rcx, 12
        lea rdx, [_ZL7offsets]
        add rcx, rdx
        xor edx, edx
        mov r13d, dword[rbp - 44]
        mov r9, qword[rbp - 72]
cmm_LBB2_14:
        cmp rdx, rax
        je cmm_LBB2_15
        movzx edi, byte[rdx + rcx]
        movzx esi, byte[rdx + rcx + 1]
        inc rdx
        cmp dil, sil
        mov r8, rsi
        cmova r8, rdi
cmm_LBB2_17:
        cmp rdi, rsi
        jae cmm_LBB2_21
        cmp byte[r14 + rdi], 0
        je cmm_LBB2_20
        inc rdi
        jmp cmm_LBB2_17
cmm_LBB2_20:
        mov r8d, edi
cmm_LBB2_21:
        cmp r8d, esi
        jne cmm_LBB2_14
        jmp cmm_LBB2_23
cmm_LBB2_11:
        mov r13d, dword[rbp - 44]
        mov rax, qword[rbp - 64]
        mov r9, qword[rbp - 72]
        jmp cmm_LBB2_12
cmm_LBB2_15:
        mov rax, qword[rbp - 64]
cmm_LBB2_12:
        mov ecx, 214
        add r9, rcx
        add r14, rcx
        jmp cmm_LBB2_8
cmm_LBB2_22:
        test byte[rbp - 56], 1
        je cmm_LBB2_23
        lea rdi, [_ZL7project]
        lea rsi, [_ZL8incoming]
        mov edx, r12d
        call _ZL10copy_bytesPhPKhi
        lea rdi, [_ZL4path]
        mov rsi, rbx
        mov edx, 160
        call _ZL9copy_textPcPKci
        mov ecx, 214
        mov eax, r13d
        cdq
        idiv ecx
        mov dword[_ZL5count], eax
        call _ZL13index_objectsv
        mov edi, dword[_ZL4form]
        call _ZL6choosei
        mov byte[_ZL8own_path], 1
        lea rax, [cmm_L_str_34]
        mov qword[_ZL6status], rax
        mov byte[_ZL5dirty], 0
        and dword[_ZL7history], 0
        jmp cmm_LBB2_25
_ZL7commandi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp dword[_ZL7editing], 0
        je cmm_LBB3_2
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10apply_editv
cmm_LBB3_2:
        mov ebx, edi
        and dword[_ZL4drag], 0
        and dword[_ZL4tool], 0
        mov eax, edi
        and eax, 65534
        cmp eax, 12
        setne cl
        cmp edi, 14
        setne dl
        test dl, cl
        jne cmm_LBB3_6
        cmp ebx, 12
        jne cmm_LBB3_19
        and dword[_ZL7pending], 0
        cmp dword[_ZL9code_view], 0
        je cmm_LBB3_30
        and dword[_ZL9code_view], 0
        lea rax, [cmm_L_str_100]
        jmp cmm_LBB3_35
cmm_LBB3_6:
        mov ecx, dword[_ZL7pending]
        cmp byte[_ZL5dirty], 1
        jne cmm_LBB3_8
        cmp eax, 2
        setne dl
        cmp ebx, 11
        setne sil
        and sil, dl
        cmp ecx, ebx
        sete dl
        or dl, sil
        je cmm_LBB3_27
cmm_LBB3_8:
        cmp ebx, 4
        setne dl
        or dl, byte[_ZL8own_path]
        cmp ecx, 4
        sete cl
        or cl, dl
        test cl, 1
        je cmm_LBB3_25
        and dword[_ZL7pending], 0
        cmp bx, 2
        je cmm_LBB3_38
        cmp ebx, 3
        je cmm_LBB3_37
        cmp ebx, 4
        je cmm_LBB3_32
        cmp ebx, 5
        je cmm_LBB3_39
        cmp ebx, 11
        je cmm_LBB3_66
        cmp eax, 6
        jne cmm_LBB3_42
        xor r14d, r14d
        cmp ebx, 6
        setne r14b
        inc r14d
        cmp dword[_ZL7history], r14d
        jne cmm_LBB3_36
        mov eax, dword[_ZL5count]
        mov ecx, dword[_ZL11saved_count]
        cmp eax, ecx
        mov edx, ecx
        cmovg edx, eax
        imul esi, edx, 214
        cmp esi, -3
        push -4
        pop rdx
        cmovge edx, esi
        add edx, 4
        xor esi, esi
        lea rdi, [_ZL6backup]
        lea r8, [_ZL7project]
cmm_LBB3_17:
        cmp rdx, rsi
        je cmm_LBB3_49
        mov r9b, byte[rsi + rdi]
        mov r10b, byte[rsi + r8]
        mov byte[rsi + rdi], r10b
        mov byte[rsi + r8], r9b
        inc rsi
        jmp cmm_LBB3_17
cmm_LBB3_19:
        cmp dword[_ZL9code_view], 0
        jne cmm_LBB3_21
        call _ZL15generate_sourcev
        movzx eax, al
        mov dword[_ZL9code_view], eax
        test al, al
        je cmm_LBB3_36
cmm_LBB3_21:
        cmp ebx, 13
        jne cmm_LBB3_28
        cmp dword[_ZL7pending], 13
        je cmm_LBB3_33
        lea rdi, [_ZL11source_path]
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB3_33
        mov dword[_ZL7pending], 13
        lea rax, [cmm_L_str_160]
        jmp cmm_LBB3_35
cmm_LBB3_25:
        lea rdi, [_ZL4path]
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB3_31
        mov dword[_ZL7pending], 4
        lea rax, [cmm_L_str_94]
        jmp cmm_LBB3_35
cmm_LBB3_27:
        mov dword[_ZL7pending], ebx
        lea rax, [cmm_L_str_101]
        jmp cmm_LBB3_35
cmm_LBB3_28:
        and dword[_ZL7pending], 0
        lea rdi, [_ZL11source_path]
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB3_34
        lea rbx, [_ZL11source_path]
        push 34
        pop rdi
        lea r14, [rbp - 80]
        push 40
        pop rcx
        mov rsi, rbx
        mov rdx, r14
        call _ZL11cmm_file_oplmmjm
        mov rcx, qword[r14 + 32]
        cmp ecx, 65537
        lea rdx, [cmm_L_str_164]
        lea rcx, [cmm_L_str_165]
        cmovb rdx, rcx
        test eax, eax
        cmovne rdx, rcx
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        test eax, eax
        lea rcx, [cmm_L_str_167]
        lea rax, [cmm_L_str_166]
        cmovns rax, rcx
        jmp cmm_LBB3_35
cmm_LBB3_30:
        call _ZL15generate_sourcev
        movzx eax, al
        mov dword[_ZL9code_view], eax
        jmp cmm_LBB3_36
cmm_LBB3_31:
        and dword[_ZL7pending], 0
cmm_LBB3_32:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9save_formv
cmm_LBB3_33:
        and dword[_ZL7pending], 0
        mov rdx, qword[_ZL6source]
        mov ecx, dword[_ZL4used]
        lea rsi, [_ZL11source_path]
        push 36
        pop rdi
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        lea rcx, [cmm_L_str_162]
        lea rax, [cmm_L_str_161]
        cmove rax, rcx
        jmp cmm_LBB3_35
cmm_LBB3_34:
        lea rax, [cmm_L_str_163]
cmm_LBB3_35:
        mov qword[_ZL6status], rax
cmm_LBB3_36:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB3_37:
        push 3
        jmp cmm_LBB3_40
cmm_LBB3_38:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL8new_formv
cmm_LBB3_39:
        push 4
cmm_LBB3_40:
        pop rdi
        xor esi, esi
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10begin_editii
cmm_LBB3_42:
        cmp bx, 10
        je cmm_LBB3_52
        movzx eax, bx
        cmp eax, 9
        je cmm_LBB3_50
        cmp eax, 8
        jne cmm_LBB3_54
        mov ebx, dword[_ZL8selected]
        mov edi, ebx
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB3_36
        movsxd r15, ebx
        lea rax, [r15 + 1]
        mov r12d, dword[_ZL5count]
        lea rcx, [_ZL7project]
        cmp eax, r12d
        jge cmm_LBB3_56
        cdqe
        imul rbx, rax, 214
        mov al, byte[rbx + rcx + 204]
        imul r14, r15, 214
        cmp al, byte[r14 + rcx + 204]
        jbe cmm_LBB3_57
        lea rax, [cmm_L_str_168]
        jmp cmm_LBB3_35
cmm_LBB3_49:
        mov dword[_ZL5count], ecx
        mov dword[_ZL11saved_count], eax
        mov r15d, dword[_ZL8selected]
        call _ZL13index_objectsv
        mov edi, dword[_ZL15saved_selection]
        call _ZL6choosei
        xor r14d, 3
        cmp ebx, 6
        mov dword[_ZL15saved_selection], r15d
        mov dword[_ZL7history], r14d
        mov byte[_ZL5dirty], 1
        lea rax, [cmm_L_str_40]
        lea rcx, [cmm_L_str_41]
        cmove rcx, rax
        mov qword[_ZL6status], rcx
        jmp cmm_LBB3_36
cmm_LBB3_50:
        mov ebx, dword[_ZL8selected]
        mov edi, ebx
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB3_36
        movsxd rax, ebx
        imul rax, rax, 214
        lea rsi, [_ZL7project]
        add rsi, rax
        lea rdi, [_ZL4clip]
        mov edx, 214
        call _ZL10copy_bytesPhPKhi
        lea rax, [cmm_L_str_102]
        jmp cmm_LBB3_35
cmm_LBB3_52:
        lea r14, [_ZL4clip]
        mov rdi, r14
        call _ZL8identifyPKh
        test eax, eax
        jle cmm_LBB3_36
        mov ebx, eax
        mov eax, eax
        mov ecx, ebx
        and ecx, 2147483645
        imul rax, rax, 12
        cmp ecx, 1
        lea r12, [_ZL7offsets]
        adc r12, rax
        movzx eax, byte[r12 + 1]
        lea rdi, [rax + r14]
        add rdi, 4
        xor esi, esi
        call _ZL6numberPKci
        lea r15d, [rax + 12]
        movzx eax, byte[r12 + 2]
        lea rdi, [rax + r14]
        add rdi, 4
        xor esi, esi
        call _ZL6numberPKci
        lea edx, [rax + 12]
        push 1
        pop rcx
        mov edi, ebx
        mov esi, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10add_objectiiib
cmm_LBB3_54:
        lea eax, [rbx - 21]
        cmp eax, 5
        ja cmm_LBB3_36
        add ebx, -20
        mov dword[_ZL4tool], ebx
        lea rax, [_ZL5names]
        mov rax, qword[rax + 8*rbx]
        jmp cmm_LBB3_35
cmm_LBB3_56:
        imul r14, r15, 214
        imul rbx, rax, 214
cmm_LBB3_57:
        call _ZL10checkpointv
        lea r13d, [r12 - 1]
        mov dword[_ZL5count], r13d
        lea rax, [_ZL7project]
        add r14, rax
        add rbx, rax
        mov eax, r13d
        sub eax, r15d
        imul edx, eax, 214
        add edx, 4
        mov rdi, r14
        mov rsi, rbx
        call _ZL10copy_bytesPhPKhi
        inc r12d
        add r15d, 2
        xor r14d, r14d
        test r13d, r13d
        cmovg r14d, r13d
        lea rbx, [_ZL7project+206]
cmm_LBB3_58:
        sub r14, 1
        jb cmm_LBB3_65
        mov eax, dword[rbx]
        cmp eax, r12d
        ja cmm_LBB3_64
        xor esi, esi
        cmp eax, r15d
        je cmm_LBB3_63
        jbe cmm_LBB3_64
        dec eax
        mov esi, eax
cmm_LBB3_63:
        mov rdi, rbx
        call _ZL7write32Phj
cmm_LBB3_64:
        add rbx, 214
        jmp cmm_LBB3_58
cmm_LBB3_65:
        call _ZL13index_objectsv
        mov edi, dword[_ZL4form]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL6choosei
cmm_LBB3_66:
        call _ZL11ExitProcessv
_ZL11init_recordii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edi
        imul eax, edi, 214
        cdqe
        lea rbx, [_ZL7project]
        add rbx, rax
        xor eax, eax
cmm_LBB4_1:
        cmp rax, 218
        je cmm_LBB4_2
        mov byte[rbx + rax], 0
        inc rax
        jmp cmm_LBB4_1
cmm_LBB4_2:
        mov dword[rbp - 44], esi
        movsxd r12, esi
        lea rax, [_ZL4tags]
        mov esi, dword[rax + 4*r12]
        mov rdi, rbx
        call _ZL7write32Phj
        mov edi, r12d
        call _ZL6fieldsi
        movsxd r13, eax
        imul r14, r12, 88
        xor r12d, r12d
cmm_LBB4_3:
        cmp r12, r13
        jge cmm_LBB4_4
        lea rax, [r14 + 8*r12]
        lea rcx, [_ZL8defaults]
        mov rdx, qword[rcx + rax]
        mov edi, r15d
        mov esi, r12d
        call _ZL9set_fieldiiPKc
        inc r12
        jmp cmm_LBB4_3
cmm_LBB4_4:
        mov eax, dword[rbp - 44]
        test eax, eax
        je cmm_LBB4_5
        cmp eax, 5
        jne cmm_LBB4_10
        mov al, 1
        jmp cmm_LBB4_9
cmm_LBB4_5:
        mov al, 3
cmm_LBB4_9:
        mov byte[rbx + 210], al
cmm_LBB4_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13index_objectsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[_ZL5total], 0
        or dword[_ZL4form], -1
        mov r14d, dword[_ZL5count]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
        push -1
        pop r13
        lea r12, [_ZL6visual]
        xor ebx, ebx
cmm_LBB5_1:
        cmp r14d, ebx
        je cmm_LBB5_2
        mov edi, ebx
        call _ZL7kind_ofi
        test eax, eax
        js cmm_LBB5_9
        sete al
        test r13d, r13d
        sets cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB5_8
        mov dword[_ZL4form], ebx
        mov r13d, ebx
cmm_LBB5_8:
        movsxd rax, r15d
        lea ecx, [r15 + 1]
        mov dword[_ZL5total], ecx
        mov dword[r12 + 4*rax], ebx
        mov r15d, ecx
cmm_LBB5_9:
        inc ebx
        jmp cmm_LBB5_1
cmm_LBB5_2:
        mov eax, dword[_ZL4page]
        cmp eax, r15d
        setge cl
        test eax, eax
        sets al
        or al, cl
        je cmm_LBB5_4
        and dword[_ZL4page], 0
cmm_LBB5_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL6choosei:
        push rbp
        mov rbp, rsp
        mov dword[_ZL8selected], edi
        mov eax, dword[_ZL5total]
        mov edx, dword[_ZL4page]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea rsi, [_ZL6visual]
cmm_LBB6_1:
        cmp rax, rcx
        je cmm_LBB6_8
        cmp dword[rsi], edi
        jne cmm_LBB6_7
        movsxd rdx, edx
        cmp rcx, rdx
        setge r8b
        cmp ecx, edx
        cmovl edx, ecx
        lea r9d, [rdx + 11]
        movsxd r9, r9d
        cmp rcx, r9
        setl r9b
        jl cmm_LBB6_5
        lea edx, [rcx - 10]
cmm_LBB6_5:
        test r8b, r9b
        jne cmm_LBB6_7
        mov dword[_ZL4page], edx
cmm_LBB6_7:
        inc rcx
        add rsi, 4
        jmp cmm_LBB6_1
cmm_LBB6_8:
        pop rbp
        ret
_ZL9copy_textPcPKci:
        push rbp
        mov rbp, rsp
        movsxd rcx, edx
        push 1
        pop rax
cmm_LBB7_1:
        cmp rax, rcx
        jge cmm_LBB7_4
        mov dl, byte[rsi + rax - 1]
        test dl, dl
        je cmm_LBB7_4
        mov byte[rdi + rax - 1], dl
        inc rax
        jmp cmm_LBB7_1
cmm_LBB7_4:
        mov byte[rdi + rax - 1], 0
        pop rbp
        ret
_ZL7write32Phj:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
cmm_LBB8_1:
        cmp rcx, 32
        je cmm_LBB8_2
        mov eax, esi
        shr eax, cl
        mov byte[rdi], al
        add rcx, 8
        inc rdi
        jmp cmm_LBB8_1
cmm_LBB8_2:
        pop rbp
        ret
_ZL6fieldsi:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        imul rax, rax, 12
        lea rcx, [_ZL7offsets]
        add rcx, rax
        inc rcx
        xor eax, eax
cmm_LBB9_1:
        cmp byte[rcx + rax], -56
        lea rax, [rax + 1]
        jne cmm_LBB9_1
        pop rbp
        ret
_ZL9set_fieldiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        call _ZL5fieldii
        mov r12, rax
        mov edi, r15d
        call _ZL7kind_ofi
        mov edi, eax
        mov esi, r14d
        call _ZL4roomii
        mov rdi, r12
        mov rsi, rbx
        mov edx, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL9copy_textPcPKci
_ZL5fieldii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        imul eax, edi, 214
        cdqe
        lea r14, [_ZL7project]
        add r14, rax
        call _ZL7kind_ofi
        cdqe
        movsxd rcx, ebx
        imul rax, rax, 12
        lea rdx, [_ZL7offsets]
        add rdx, rax
        movzx eax, byte[rcx + rdx]
        add rax, r14
        add rax, 4
        pop rbx
        pop r14
        pop rbp
        ret
_ZL4roomii:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        imul rax, rax, 12
        lea rcx, [_ZL7offsets]
        add rcx, rax
        movsxd rdx, esi
        movzx eax, byte[rdx + rcx + 1]
        movzx ecx, byte[rdx + rcx]
        sub eax, ecx
        pop rbp
        ret
_ZL7kind_ofi:
        push rbp
        mov rbp, rsp
        imul eax, edi, 214
        cdqe
        lea rdi, [_ZL7project]
        add rdi, rax
        pop rbp
        jmp _ZL8identifyPKh
_ZL8identifyPKh:
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi]
        lea rsi, [_ZL4tags]
        xor ecx, ecx
        push -1
        pop rax
cmm_LBB14_1:
        cmp rcx, 7
        je cmm_LBB14_5
        cmp dword[rsi], edx
        je cmm_LBB14_4
        inc rcx
        add rsi, 4
        jmp cmm_LBB14_1
cmm_LBB14_4:
        mov eax, ecx
cmm_LBB14_5:
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB15_1
        push -1
        pop rax
cmm_LBB15_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB15_3
        jmp cmm_LBB15_4
cmm_LBB15_1:
        xor eax, eax
cmm_LBB15_4:
        pop rbp
        ret
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL10copy_bytesPhPKhi:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
cmm_LBB17_1:
        cmp rdx, rax
        je cmm_LBB17_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB17_1
cmm_LBB17_2:
        pop rbp
        ret
_ZL6buttoniiiiiPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r9
        mov r12d, r8d
        mov r13d, ecx
        mov r14d, esi
        mov r15d, edi
        mov al, byte[rbp + 16]
        mov byte[rbp - 41], al
        test al, al
        mov eax, 2383505
        mov r8d, 13884646
        cmovne r8d, eax
        mov eax, dword[_ZL9cmm_count]
        test ecx, ecx
        js cmm_LBB18_1
        mov ebx, edx
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB18_8:
        cmp rax, rcx
        je cmm_LBB18_11
        cmp dword[rdx], r13d
        je cmm_LBB18_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB18_8
cmm_LBB18_1:
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB18_2:
        cmp rax, rcx
        je cmm_LBB18_6
        mov edi, dword[rcx + rdx + 16]
        xor edi, r13d
        test edi, 16777215
        je cmm_LBB18_5
        lea rdi, [rdx + rcx]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB18_5:
        add rcx, 20
        jmp cmm_LBB18_2
cmm_LBB18_6:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB18_18
cmm_LBB18_11:
        mov ecx, eax
cmm_LBB18_12:
        cmp ecx, 512
        je cmm_LBB18_18
        cmp ecx, eax
        jne cmm_LBB18_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB18_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r15d
        mov dword[rax + rcx + 4], r14d
        mov dword[rax + rcx + 8], ebx
        mov dword[rax + rcx + 12], 24
        mov dword[rax + rcx + 16], r13d
        cmp r13d, 1073741823
        ja cmm_LBB18_18
        push 24
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        call _ZL7DrawBariiiij
        cmp r13d, 536870911
        ja cmm_LBB18_18
        dec ebx
        push 23
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        mov r8d, 16777215
        mov r9d, 8421504
        call _ZL15DrawRectangle3Diiiijj
cmm_LBB18_18:
        add r14d, 4
        shl r12d, 8
        neg r12d
        mov eax, dword[frame_w]
        mov ecx, eax
        imul ecx, r14d
        add ecx, r15d
        add ecx, 4
        xor edx, edx
        lea rsi, [icons]
        lea rdi, [frame]
cmm_LBB18_19:
        cmp rdx, 16
        je cmm_LBB18_26
        mov r9d, edx
        shl r9d, 4
        mov r8d, r12d
        sub r8d, r9d
        xor r9d, r9d
cmm_LBB18_21:
        cmp r9, 16
        je cmm_LBB18_22
        mov r10d, r8d
        or r10d, r9d
        lea r10d, [r10 + 2*r10]
        add r10d, 26832
        movsxd r10, r10d
        movzx r11d, word[rsi + r10 + 54]
        movzx r10d, byte[rsi + r10 + 56]
        shl r10d, 16
        or r10d, r11d
        cmp r10d, 16711935
        je cmm_LBB18_25
        lea r11d, [rcx + r9]
        mov dword[rdi + 4*r11], r10d
cmm_LBB18_25:
        inc r9
        jmp cmm_LBB18_21
cmm_LBB18_22:
        inc rdx
        add rcx, rax
        jmp cmm_LBB18_19
cmm_LBB18_26:
        add r15d, 24
        cmp byte[rbp - 41], 0
        mov eax, 16777215
        mov ecx, 2105376
        cmovne ecx, eax
        mov edi, r15d
        mov esi, r14d
        mov rdx, qword[rbp - 56]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL4textiiPKcj
_ZL4textiiPKcj:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov edx, 144
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB20_4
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
cmm_LBB20_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB20_6
        jmp cmm_LBB20_3
cmm_LBB20_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB20_6:
        cmp r11, rdx
        jl cmm_LBB20_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB20_2
cmm_LBB20_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB20_4:
        ret
_ZL9show_editiiiPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r8d
        mov rbx, rcx
        mov r12d, edx
        mov dword[rbp - 44], esi
        mov r14d, edi
        mov rdi, rcx
        call _ZL10cmm_lengthPKc
        sub eax, r12d
        lea r13, [rbx + rax + 1]
        cmovl r13, rbx
        mov dword[rbp - 48], r15d
        test r15d, r15d
        cmove r13, rbx
        mov ebx, dword[rbp - 44]
        je cmm_LBB21_3
        test byte[_ZL11replace_all], 1
        je cmm_LBB21_3
        lea edx, [8*r12]
        push 16
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov r8d, 14018296
        call _ZL7DrawBariiiij
cmm_LBB21_3:
        mov edi, r14d
        mov esi, ebx
        mov rdx, r13
        mov ecx, r12d
        mov r8d, 2105376
        call _ZL7clippediiPKcij
        cmp byte[rbp - 48], 0
        je cmm_LBB21_4
        mov rdi, r13
        call _ZL10cmm_lengthPKc
        lea edi, [r14 + 8*rax]
        push 1
        pop rdx
        push 16
        pop rcx
        mov esi, ebx
        mov r8d, 2383505
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB21_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB22_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB22_1
        test edi, edi
        js cmm_LBB22_4
        inc rcx
        jmp cmm_LBB22_5
cmm_LBB22_4:
        mov byte[rcx], 45
cmm_LBB22_5:
        mov rax, rcx
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 80], ecx
        test r8, r8
        setne cl
        mov qword[rbp - 176], rsi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB23_43
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r9, [cmm_font8]
        cmove r9, rcx
        mov qword[rbp - 168], r9
        mov rcx, r8
        mov qword[rbp - 64], rdx
        imul edx, esi
        mov dword[rbp - 160], edx
        mov dword[rbp - 128], edi
        mov dword[rbp - 48], esi
        imul edi, esi
        mov dword[rbp - 124], edi
cmm_LBB23_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB23_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB23_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB23_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB23_44
        mov rdx, rax
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax + rdx]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 48]
        mov esi, eax
        mov qword[rbp - 104], rdx
        imul esi, edx
        mov rax, qword[rbp - 176]
        mov qword[rbp - 200], rsi
        add eax, esi
        mov dword[rbp - 84], eax
        xor ebx, ebx
cmm_LBB23_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB23_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB23_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB23_11:
        inc ebx
        jmp cmm_LBB23_7
cmm_LBB23_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB23_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB23_14:
        cmp edi, 1
        jg cmm_LBB23_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB23_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB23_42
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 56], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r13d, eax
        mov qword[rbp - 192], rdi
cmm_LBB23_18:
        cmp r13d, 1
        jg cmm_LBB23_42
        cmp ebx, 7
        ja cmm_LBB23_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB23_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB23_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB23_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB23_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB23_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB23_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB23_34
        mov esi, dword[rbp - 56]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        xor ebx, ebx
        test dword[rbp - 52], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB23_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB23_34
cmm_LBB23_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB23_34
cmm_LBB23_26:
        test dword[rbp - 132], eax
        jne cmm_LBB23_27
        jmp cmm_LBB23_34
cmm_LBB23_24:
        test dword[rbp - 52], ecx
        je cmm_LBB23_25
cmm_LBB23_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB23_18
cmm_LBB23_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB23_26
        jmp cmm_LBB23_34
cmm_LBB23_32:
        mov bl, cl
        inc ebx
cmm_LBB23_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB23_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB23_27
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r12d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r14d
        mov dword[rbp - 152], r15d
cmm_LBB23_37:
        sub ebx, 1
        jb cmm_LBB23_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB23_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB23_41:
        inc r15d
        dec r14d
        jmp cmm_LBB23_37
cmm_LBB23_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB23_35
cmm_LBB23_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB23_14
cmm_LBB23_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB23_5
cmm_LBB23_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB23_2
cmm_LBB23_43:
        add rsp, 168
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
_ZL7clippediiPKcij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 112
        mov ebx, r8d
        mov r14d, esi
        mov r15d, edi
        xor esi, esi
        test ecx, ecx
        cmovg esi, ecx
        cmp esi, 99
        push 99
        pop rax
        cmovl eax, esi
        inc eax
        lea r12, [rbp - 144]
        mov rdi, r12
        mov rsi, rdx
        mov edx, eax
        call _ZL9copy_textPcPKci
        mov edi, r15d
        mov esi, r14d
        mov rdx, r12
        mov ecx, ebx
        call _ZL4textiiPKcj
        add rsp, 112
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL15DrawRectangle3Diiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        lea edx, [r15 + 1]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r14d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, r12d
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL8canvas_wv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[_ZL4form]
        push 4
        pop rsi
        mov ebx, 460
        mov edx, 460
        call _ZL4propiii
        cmp eax, 65
        push 64
        pop rcx
        cmovl eax, ecx
        cmp eax, ebx
        cmovge eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL8canvas_hv:
        push rbp
        mov rbp, rsp
        mov edi, dword[_ZL4form]
        push 5
        pop rsi
        mov edx, 300
        call _ZL4propiii
        cmp eax, 49
        push 48
        pop rcx
        cmovl eax, ecx
        mov ecx, 340
        cmp eax, ecx
        cmovge eax, ecx
        pop rbp
        ret
_ZL4propiii:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        call _ZL5fieldii
        mov rdi, rax
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL6numberPKci
_ZL12window_titlev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov edi, dword[_ZL4form]
        xor r14d, r14d
        xor esi, esi
        call _ZL5fieldii
        mov rbx, rax
        cmp byte[rax], 0
        je cmm_LBB30_20
        mov eax, dword[_ZL5count]
        test eax, eax
        cmovle eax, r14d
        lea rcx, [_ZL7project+4]
        lea rdi, [_ZL7project+45]
        lea r8, [_ZL7project]
        mov r9d, 214
cmm_LBB30_2:
        cmp r14, rax
        je cmm_LBB30_20
        imul rsi, r14, 214
        cmp dword[rsi + r8], 754974720
        jne cmm_LBB30_21
        add rsi, r8
        xor edx, edx
cmm_LBB30_5:
        cmp rdx, 40
        je cmm_LBB30_21
        mov r10b, byte[rcx + rdx]
        test r10b, r10b
        je cmm_LBB30_9
        cmp r10b, byte[rbx + rdx]
        jne cmm_LBB30_9
        inc rdx
        jmp cmm_LBB30_5
cmm_LBB30_9:
        cmp byte[rcx + rdx], 0
        jne cmm_LBB30_21
        cmp byte[rbx + rdx], 0
        je cmm_LBB30_11
cmm_LBB30_21:
        inc r14
        add rcx, r9
        add rdi, r9
        jmp cmm_LBB30_2
cmm_LBB30_11:
        movzx r10d, byte[rsi + 44]
        cmp r10d, 39
        je cmm_LBB30_13
        cmp r10d, 34
        jne cmm_LBB30_21
cmm_LBB30_13:
        xor edx, edx
cmm_LBB30_14:
        cmp rdx, 39
        je cmm_LBB30_21
        mov r11b, byte[rdi + rdx]
        test r11b, r11b
        je cmm_LBB30_18
        cmp r11b, r10b
        je cmm_LBB30_18
        inc rdx
        jmp cmm_LBB30_14
cmm_LBB30_18:
        cmp byte[rdi + rdx], r10b
        jne cmm_LBB30_21
        inc edx
        add rsi, 45
        lea rbx, [_ZZL12window_titlevE5title]
        mov rdi, rbx
        call _ZL9copy_textPcPKci
cmm_LBB30_20:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL6boundsiRiS_S_S_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, r8
        mov r13, rcx
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rsi
        mov r15d, edi
        call _ZL7kind_ofi
        mov ebx, eax
        test eax, eax
        je cmm_LBB31_6
        cmp ebx, 2
        je cmm_LBB31_4
        cmp ebx, 5
        jne cmm_LBB31_7
        mov edi, r15d
        xor esi, esi
        call _ZL5fieldii
        mov rdi, rax
        call _ZL10cmm_lengthPKc
        shl eax, 3
        mov dword[r13], eax
        push 16
        jmp cmm_LBB31_5
cmm_LBB31_4:
        push 1
        pop rsi
        push 24
        pop rdx
        mov edi, r15d
        call _ZL4propiii
        mov dword[r13], eax
        push 22
cmm_LBB31_5:
        pop rax
        jmp cmm_LBB31_9
cmm_LBB31_6:
        push 4
        pop rsi
        push 24
        pop rdx
        mov edi, r15d
        call _ZL4propiii
        mov dword[r13], eax
        jmp cmm_LBB31_8
cmm_LBB31_7:
        xor eax, eax
        cmp ebx, 4
        sete al
        lea esi, [rax + 4*rax + 3]
        push 24
        pop rdx
        mov edi, r15d
        call _ZL4propiii
        mov dword[r13], eax
        cmp ebx, 4
        je cmm_LBB31_9
cmm_LBB31_8:
        push 4
        pop rsi
        push 24
        pop rdx
        mov edi, r15d
        call _ZL4propiii
cmm_LBB31_9:
        xor r12d, r12d
        test ebx, -3
        sete r12b
        lea ecx, [r12 + 1]
        mov dword[rbp - 48], ecx
        mov dword[r14], eax
        mov dword[rbp - 44], r15d
        mov r15, r14
        mov r14d, dword[r13]
        call _ZL8canvas_wv
        cmp r14d, eax
        cmovl eax, r14d
        push 8
        pop rbx
        cmp r14d, ebx
        cmovl eax, ebx
        mov dword[r13], eax
        mov r14d, dword[r15]
        call _ZL8canvas_hv
        cmp r14d, eax
        cmovl eax, r14d
        cmp r14d, 8
        cmovl eax, ebx
        mov dword[r15], eax
        mov r14d, dword[rbp - 44]
        mov edi, r14d
        mov esi, dword[rbp - 48]
        xor edx, edx
        call _ZL4propiii
        mov ebx, eax
        call _ZL8canvas_wv
        sub eax, dword[r13]
        cmp ebx, eax
        cmovl eax, ebx
        test ebx, ebx
        mov ecx, 0
        cmovs eax, ecx
        xor r13d, r13d
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        or r12d, 2
        mov edi, r14d
        mov esi, r12d
        xor edx, edx
        call _ZL4propiii
        mov ebx, eax
        call _ZL8canvas_hv
        sub eax, dword[r15]
        cmp ebx, eax
        cmovl eax, ebx
        test ebx, ebx
        cmovs eax, r13d
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL6numberPKci:
        mov al, byte[rdi]
        cmp al, 48
        jne cmm_LBB32_3
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne cmm_LBB32_6
        mov al, byte[rdi + 2]
        add rdi, 2
        push 16
        jmp cmm_LBB32_4
cmm_LBB32_3:
        push 10
cmm_LBB32_4:
        pop rcx
        test al, al
        jne cmm_LBB32_7
        jmp cmm_LBB32_17
cmm_LBB32_6:
        mov al, 48
        push 10
        pop rcx
cmm_LBB32_7:
        push rbp
        mov rbp, rsp
        inc rdi
        xor r9d, r9d
        push -1
        pop r8
cmm_LBB32_8:
        test al, al
        je cmm_LBB32_15
        movsx r10d, al
        add al, -48
        cmp al, 9
        ja cmm_LBB32_11
        add r10d, -48
        jmp cmm_LBB32_12
cmm_LBB32_11:
        or r10d, 32
        lea eax, [r10 - 97]
        add r10d, -87
        cmp eax, 6
        cmovae r10d, r8d
cmm_LBB32_12:
        cmp r10d, ecx
        jae cmm_LBB32_16
        mov eax, 16777215
        sub eax, r10d
        xor edx, edx
        div ecx
        cmp r9d, eax
        jg cmm_LBB32_16
        imul r9d, ecx
        add r10d, r9d
        mov al, byte[rdi]
        inc rdi
        mov r9d, r10d
        jmp cmm_LBB32_8
cmm_LBB32_15:
        mov esi, r9d
cmm_LBB32_16:
        pop rbp
cmm_LBB32_17:
        mov eax, esi
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB33_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB33_2:
        push rbp
        mov rbp, rsp
        and dword[_ZL5mouse.3], 0
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_ZL10apply_editv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[_ZL7editing]
        cmp ebx, 1
        jne cmm_LBB34_2
        call _ZL10checkpointv
        mov edi, dword[_ZL8selected]
        mov esi, dword[_ZL8property]
        lea rdx, [_ZL4edit]
        call _ZL9set_fieldiiPKc
        jmp cmm_LBB34_9
cmm_LBB34_2:
        cmp byte[_ZL4edit], 0
        je cmm_LBB34_9
        cmp ebx, 3
        jne cmm_LBB34_5
        lea rdi, [_ZL4edit]
        call _ZL9open_formPKc
        jmp cmm_LBB34_9
cmm_LBB34_5:
        lea rdi, [_ZL4path]
        lea rsi, [_ZL4edit]
        mov edx, 160
        call _ZL9copy_textPcPKci
        mov byte[_ZL8own_path], 0
        lea rax, [cmm_L_str_93]
        mov qword[_ZL6status], rax
        cmp ebx, 4
        jne cmm_LBB34_9
        lea rdi, [_ZL4path]
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB34_8
        mov dword[_ZL7pending], 4
        lea rax, [cmm_L_str_94]
        mov qword[_ZL6status], rax
        jmp cmm_LBB34_9
cmm_LBB34_8:
        call _ZL9save_formv
cmm_LBB34_9:
        and dword[_ZL7editing], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11scroll_codeii:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL12source_lines]
        add edi, dword[_ZL10source_top]
        cmp eax, 25
        push 24
        pop rcx
        cmovge ecx, eax
        add ecx, -24
        cmp edi, ecx
        cmovl ecx, edi
        xor eax, eax
        test edi, edi
        cmovs ecx, eax
        mov dword[_ZL10source_top], ecx
        add esi, dword[_ZL11source_left]
        test esi, esi
        cmovle esi, eax
        mov eax, 512
        cmp esi, eax
        cmovge esi, eax
        mov dword[_ZL11source_left], esi
        pop rbp
        ret
_ZL10begin_editii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[_ZL7editing], edi
        and dword[_ZL7pending], 0
        mov dword[_ZL8property], esi
        and dword[_ZL4drag], 0
        and dword[_ZL4tool], 0
        cmp edi, 1
        jne cmm_LBB36_2
        mov ebx, esi
        mov r14d, dword[_ZL8selected]
        mov edi, r14d
        call _ZL5fieldii
        lea rdi, [_ZL4edit]
        mov rsi, rax
        mov edx, 160
        call _ZL9copy_textPcPKci
        mov edi, r14d
        call _ZL7kind_ofi
        cdqe
        mov ecx, ebx
        imul rax, rax, 88
        lea rdx, [_ZL6labels]
        add rdx, rax
        mov rax, qword[rdx + 8*rcx]
        jmp cmm_LBB36_3
cmm_LBB36_2:
        lea rdi, [_ZL4edit]
        lea rsi, [_ZL4path]
        mov edx, 160
        call _ZL9copy_textPcPKci
        lea rax, [cmm_L_str_97]
cmm_LBB36_3:
        mov byte[_ZL11replace_all], 1
        mov qword[_ZL6status], rax
        pop rbx
        pop r14
        pop rbp
        ret
_ZL10checkpointv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[_ZL5count]
        imul edx, ebx, 214
        add edx, 4
        lea rdi, [_ZL6backup]
        lea rsi, [_ZL7project]
        call _ZL10copy_bytesPhPKhi
        mov dword[_ZL11saved_count], ebx
        mov eax, dword[_ZL8selected]
        mov dword[_ZL15saved_selection], eax
        mov dword[_ZL7history], 1
        mov byte[_ZL5dirty], 1
        lea rax, [cmm_L_str_98]
        mov qword[_ZL6status], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL13resize_objectii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, esi
        mov r13d, edi
        mov ebx, dword[_ZL8selected]
        mov edi, ebx
        call _ZL7kind_ofi
        cmp eax, 5
        je cmm_LBB38_14
        mov r15d, eax
        mov dword[rbp - 44], r14d
        push 4
        pop r14
        test eax, eax
        je cmm_LBB38_5
        lea r12, [rbp - 60]
        lea rdx, [rbp - 48]
        lea rcx, [rbp - 56]
        lea r8, [rbp - 52]
        mov edi, ebx
        mov rsi, r12
        call _ZL6boundsiRiS_S_S_
        call _ZL8canvas_wv
        mov r14d, eax
        sub r14d, dword[r12]
        call _ZL8canvas_hv
        mov r12d, eax
        lea rax, [rbp - 48]
        sub r12d, dword[rax]
        cmp r12d, r14d
        mov edi, r14d
        cmovl edi, r12d
        cmp r15d, 4
        cmovne edi, r14d
        test r15d, r15d
        je cmm_LBB38_6
        cmp r15d, 2
        jne cmm_LBB38_8
        push 1
        jmp cmm_LBB38_7
cmm_LBB38_5:
        mov r12d, 340
        mov edi, 460
        push 64
        jmp cmm_LBB38_10
cmm_LBB38_6:
        push 4
cmm_LBB38_7:
        pop r14
        jmp cmm_LBB38_9
cmm_LBB38_8:
        xor eax, eax
        cmp r15d, 4
        sete al
        lea r14d, [rax + 4*rax]
        add r14d, 3
cmm_LBB38_9:
        push 8
cmm_LBB38_10:
        pop rax
        cmp r13d, edi
        cmovl edi, r13d
        cmp r13d, eax
        cmovl edi, eax
        call _ZL4itoai
        mov edi, ebx
        mov esi, r14d
        mov rdx, rax
        call _ZL9set_fieldiiPKc
        cmp r15d, 2
        je cmm_LBB38_14
        cmp r15d, 4
        je cmm_LBB38_14
        xor r14d, r14d
        test r15d, r15d
        sete r14b
        push 48
        pop rax
        push 8
        pop rcx
        cmove ecx, eax
        or r14d, 4
        mov eax, dword[rbp - 44]
        cmp eax, r12d
        cmovl r12d, eax
        cmp eax, ecx
        cmovl r12d, ecx
        mov edi, r12d
        call _ZL4itoai
        mov edi, ebx
        mov esi, r14d
        mov rdx, rax
        call _ZL9set_fieldiiPKc
cmm_LBB38_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL8positioniii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edx
        mov r15d, esi
        mov ebx, edi
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB39_1
        lea rsi, [rbp - 60]
        lea rdx, [rbp - 56]
        lea r12, [rbp - 52]
        lea r8, [rbp - 48]
        mov edi, ebx
        mov rcx, r12
        call _ZL6boundsiRiS_S_S_
        mov edi, ebx
        call _ZL7kind_ofi
        xor r13d, r13d
        test eax, -3
        sete r13b
        lea eax, [r13 + 1]
        mov dword[rbp - 44], eax
        call _ZL8canvas_wv
        sub eax, dword[r12]
        cmp r15d, eax
        cmovl eax, r15d
        xor r12d, r12d
        test r15d, r15d
        cmovs eax, r12d
        mov edi, eax
        call _ZL4itoai
        mov edi, ebx
        mov esi, dword[rbp - 44]
        mov rdx, rax
        call _ZL9set_fieldiiPKc
        or r13d, 2
        call _ZL8canvas_hv
        lea rcx, [rbp - 48]
        sub eax, dword[rcx]
        cmp r14d, eax
        cmovl eax, r14d
        test r14d, r14d
        cmovns r12d, eax
        mov edi, r12d
        call _ZL4itoai
        mov edi, ebx
        mov esi, r13d
        jmp cmm_LBB39_2
cmm_LBB39_1:
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
        mov r13d, 65535
        cmp r15d, r13d
        cmovge r15d, r13d
        mov edi, r15d
        call _ZL4itoai
        push 2
        pop rsi
        mov edi, ebx
        mov rdx, rax
        call _ZL9set_fieldiiPKc
        test r14d, r14d
        cmovg r12d, r14d
        cmp r12d, r13d
        cmovge r12d, r13d
        mov edi, r12d
        call _ZL4itoai
        push 3
        pop rsi
        mov edi, ebx
cmm_LBB39_2:
        mov rdx, rax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9set_fieldiiPKc
_ZL11file_existsIPcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov rsi, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 40]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
_ZL9save_formv:
        push rbp
        mov rbp, rsp
        imul ecx, dword[_ZL5count], 214
        add ecx, 4
        lea rsi, [_ZL4path]
        lea rdx, [_ZL7project]
        push 36
        pop rdi
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB41_2
        lea rax, [cmm_L_str_95]
        jmp cmm_LBB41_3
cmm_LBB41_2:
        mov byte[_ZL5dirty], 0
        mov byte[_ZL8own_path], 1
        lea rax, [cmm_L_str_96]
cmm_LBB41_3:
        mov qword[_ZL6status], rax
        pop rbp
        ret
_ZL10add_objectiiib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd r15, dword[_ZL5count]
        cmp r15, 256
        jne cmm_LBB42_2
        lea rax, [cmm_L_str_99]
        mov qword[_ZL6status], rax
        jmp cmm_LBB42_9
cmm_LBB42_2:
        mov r13d, ecx
        mov r14d, esi
        mov r12d, edi
        mov dword[rbp - 44], edx
        call _ZL10checkpointv
        lea eax, [r15 + 1]
        mov dword[_ZL5count], eax
        mov edi, r15d
        mov esi, r12d
        call _ZL11init_recordii
        test r13b, r13b
        je cmm_LBB42_4
        imul rbx, r15, 214
        lea r13, [_ZL7project]
        lea rdi, [rbx + r13]
        lea rsi, [_ZL4clip]
        mov edx, 214
        call _ZL10copy_bytesPhPKhi
        lea rdi, [rbx + r13]
        add rdi, 206
        and word[rdi - 2], 0
        xor esi, esi
        call _ZL7write32Phj
cmm_LBB42_4:
        cmp r12d, 1
        jne cmm_LBB42_8
        xor r12d, r12d
        test r15d, r15d
        mov ebx, 0
        cmovg ebx, r15d
        push 3
        pop r13
cmm_LBB42_6:
        cmp ebx, r12d
        je cmm_LBB42_7
        mov edi, r12d
        call _ZL7kind_ofi
        cmp eax, 1
        jne cmm_LBB42_12
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        inc eax
        cmp r13d, eax
        cmovle r13d, eax
cmm_LBB42_12:
        inc r12d
        jmp cmm_LBB42_6
cmm_LBB42_7:
        mov edi, r13d
        call _ZL4itoai
        mov edi, r15d
        xor esi, esi
        mov rdx, rax
        call _ZL9set_fieldiiPKc
cmm_LBB42_8:
        call _ZL13index_objectsv
        mov edi, r15d
        call _ZL6choosei
        mov edi, r15d
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call _ZL8positioniii
        and dword[_ZL4tool], 0
cmm_LBB42_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL15generate_sourcev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov rcx, qword[_ZL6source]
        test rcx, rcx
        jne cmm_LBB43_9
        mov rcx, qword[_ZL8cmm_bins.0]
        test rcx, rcx
        je cmm_LBB43_3
        mov rax, qword[rcx]
        mov qword[_ZL8cmm_bins.0], rax
        jmp cmm_LBB43_8
cmm_LBB43_3:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 524304]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB43_6
        add rdx, 589839
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB43_88
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB43_7
cmm_LBB43_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB43_7:
        lea rcx, [rax + rdx]
        add rcx, 16
        mov dword[rcx - 16], 15
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
cmm_LBB43_8:
        mov qword[_ZL6source], rcx
cmm_LBB43_9:
        mov qword[rbp - 136], rcx
        and dword[_ZL11source_left], 0
        and dword[_ZL10source_top], 0
        and dword[_ZL12source_lines], 0
        mov byte[_ZL8overflow], 0
        and dword[_ZL4used], 0
        lea rdi, [cmm_L_str_104]
        call _ZL4emitPKc
        movsxd rcx, dword[_ZL5total]
        mov qword[rbp - 112], rcx
        mov qword[rbp - 64], 0
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        mov qword[rbp - 104], rax
        lea rax, [_ZL6visual]
        mov qword[rbp - 128], rax
        lea r13, [cmm_L_str_111]
        xor r14d, r14d
        mov dword[rbp - 56], 0
        mov dword[rbp - 72], 0
        xor r15d, r15d
cmm_LBB43_10:
        cmp r14, qword[rbp - 104]
        je cmm_LBB43_28
        lea rax, [_ZL6visual]
        mov r12d, dword[rax + 4*r14]
        mov edi, r12d
        call _ZL7kind_ofi
        cmp eax, 4
        je cmm_LBB43_24
        movsxd rbx, r12d
        cmp eax, 2
        je cmm_LBB43_21
        cmp eax, 3
        je cmm_LBB43_22
        cmp eax, 1
        jne cmm_LBB43_26
        mov qword[rbp - 88], r14
        mov dword[rbp - 44], r15d
        xor r13d, r13d
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        mov r14d, eax
        lea eax, [r14 - 65536]
        cmp eax, -65534
        jb cmm_LBB43_87
        xor ebx, ebx
cmm_LBB43_17:
        cmp qword[rbp - 64], rbx
        je cmm_LBB43_25
        lea rax, [_ZL6visual]
        mov r15d, dword[rbx + rax]
        mov edi, r15d
        call _ZL7kind_ofi
        cmp eax, 1
        jne cmm_LBB43_20
        xor r13d, r13d
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        cmp eax, r14d
        je cmm_LBB43_27
cmm_LBB43_20:
        add rbx, 4
        jmp cmm_LBB43_17
cmm_LBB43_21:
        inc dword[rbp - 72]
        imul rax, rbx, 214
        mov ecx, r12d
        add ecx, 65536
        lea rdx, [_ZL7project]
        test byte[rax + rdx + 210], 1
        cmovne r15d, ecx
        lea rdi, [cmm_L_str_112]
        call _ZL4emitPKc
        mov edi, r12d
        call _ZL5valuei
        lea rdi, [cmm_L_str_113]
        call _ZL4emitPKc
        mov edi, r12d
        call _ZL10edit_limiti
        lea edi, [rax + 1]
        call _ZL5valuei
        lea rdi, [cmm_L_str_114]
        call _ZL4emitPKc
        mov edi, r12d
        push 10
        pop rsi
        call _ZL5fieldii
        mov r13d, r15d
        mov r15, r14
        mov r14, rax
        mov edi, r12d
        call _ZL10edit_limiti
        cmp eax, 30
        push 30
        pop rcx
        cmovae eax, ecx
        lea edx, [rax + 1]
        lea rbx, [rbp - 192]
        mov rdi, rbx
        mov rsi, r14
        mov r14, r15
        mov r15d, r13d
        lea r13, [cmm_L_str_111]
        call _ZL9copy_textPcPKci
        mov rdi, rbx
        xor esi, esi
        call _ZL7literalPKcb
        jmp cmm_LBB43_23
cmm_LBB43_22:
        lea rdi, [cmm_L_str_109]
        call _ZL4emitPKc
        mov edi, r12d
        call _ZL5valuei
        lea rdi, [cmm_L_str_110]
        call _ZL4emitPKc
        imul rax, rbx, 214
        lea rcx, [_ZL7project]
        movzx edi, byte[rax + rcx + 210]
        and edi, 1
        call _ZL5valuei
cmm_LBB43_23:
        mov rdi, r13
        call _ZL4emitPKc
        jmp cmm_LBB43_26
cmm_LBB43_24:
        inc dword[rbp - 56]
        jmp cmm_LBB43_26
cmm_LBB43_25:
        lea rdi, [cmm_L_str_107]
        call _ZL4emitPKc
        mov edi, r12d
        call _ZL7handleri
        lea rdi, [cmm_L_str_108]
        call _ZL4emitPKc
        mov r15d, dword[rbp - 44]
        lea r13, [cmm_L_str_111]
        mov r14, qword[rbp - 88]
cmm_LBB43_26:
        inc r14
        add qword[rbp - 64], 4
        jmp cmm_LBB43_10
cmm_LBB43_27:
        lea rax, [cmm_L_str_106]
        jmp cmm_LBB43_90
cmm_LBB43_28:
        cmp dword[rbp - 56], 0
        je cmm_LBB43_30
        lea rdi, [cmm_L_str_115]
        call _ZL4emitPKc
cmm_LBB43_30:
        cmp dword[rbp - 72], 0
        je cmm_LBB43_32
        lea rdi, [cmm_L_str_116]
        call _ZL4emitPKc
        mov edi, r15d
        call _ZL5valuei
        lea rdi, [cmm_L_str_117]
        call _ZL4emitPKc
cmm_LBB43_32:
        lea rdi, [cmm_L_str_118]
        call _ZL4emitPKc
        mov ebx, dword[_ZL4form]
        push 2
        pop rsi
        push 20
        pop r15
        mov edi, ebx
        mov edx, r15d
        call _ZL4propiii
        mov r14d, eax
        xor r13d, r13d
        test eax, eax
        cmovle r14d, r13d
        mov r12d, 32767
        cmp r14d, r12d
        cmovge r14d, r12d
        push 3
        pop rsi
        mov edi, ebx
        mov edx, r15d
        call _ZL4propiii
        test eax, eax
        cmovle eax, r13d
        cmp eax, r12d
        cmovl r12d, eax
        call _ZL8canvas_wv
        mov r15d, eax
        call _ZL8canvas_hv
        mov edi, r14d
        mov esi, r12d
        mov edx, r15d
        mov ecx, eax
        call _ZL8geometryiiii
        lea rdi, [cmm_L_str_119]
        call _ZL4emitPKc
        push 6
        pop rsi
        mov edi, ebx
        mov edx, 16053750
        call _ZL4propiii
        mov edi, eax
        call _ZL3argi
        call _ZL12window_titlev
        mov rdi, rax
        xor esi, esi
        call _ZL7literalPKcb
        lea rdi, [cmm_L_str_120]
        call _ZL4emitPKc
        lea rbx, [cmm_L_str_133]
        xor r12d, r12d
        mov r14, qword[rbp - 112]
cmm_LBB43_33:
        cmp r12, r14
        jge cmm_LBB43_53
        mov rax, qword[rbp - 128]
        mov r15d, dword[rax]
        mov edi, r15d
        call _ZL7kind_ofi
        test eax, eax
        je cmm_LBB43_52
        mov r13d, eax
        mov edi, r15d
        lea rsi, [rbp - 192]
        lea rdx, [rbp - 68]
        lea rcx, [rbp - 80]
        lea r8, [rbp - 76]
        call _ZL6boundsiRiS_S_S_
        cmp r13d, 6
        je cmm_LBB43_45
        movsxd rax, r15d
        imul rax, rax, 214
        lea rcx, [_ZL7project]
        movzx ebx, byte[rax + rcx + 210]
        cmp r13d, 5
        je cmm_LBB43_43
        cmp r13d, 1
        jne cmm_LBB43_47
        lea rdi, [cmm_L_str_142]
        call _ZL4emitPKc
        mov edi, dword[rbp - 192]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 80]
        mov ecx, dword[rbp - 76]
        call _ZL8geometryiiii
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        test bl, 1
        je cmm_LBB43_40
        lea rdi, [cmm_L_str_143]
        call _ZL4emitPKc
cmm_LBB43_40:
        test bl, 2
        je cmm_LBB43_42
        lea rdi, [cmm_L_str_144]
        call _ZL4emitPKc
cmm_LBB43_42:
        lea rdi, [cmm_L_str_132]
        call _ZL4emitPKc
        mov edi, r15d
        push 5
        pop rsi
        mov edx, 8827866
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        lea rbx, [cmm_L_str_133]
        jmp cmm_LBB43_51
cmm_LBB43_43:
        test bl, 2
        lea rdi, [cmm_L_str_146]
        lea rax, [cmm_L_str_147]
        cmove rdi, rax
        call _ZL4emitPKc
        mov edi, dword[rbp - 192]
        call _ZL3argi
        mov edi, dword[rbp - 68]
        call _ZL3argi
        lea rdi, [cmm_L_str_148]
        call _ZL4emitPKc
        mov edi, r15d
        push 3
        pop rsi
        mov edx, 2105376
        call _ZL4propiii
        mov edi, eax
        call _ZL3argi
        mov edi, r15d
        xor esi, esi
        call _ZL5fieldii
        mov rdi, rax
        push 1
        pop rsi
        call _ZL7literalPKcb
        test bl, 2
        lea rbx, [cmm_L_str_133]
        je cmm_LBB43_51
        lea rdi, [cmm_L_str_132]
        call _ZL4emitPKc
        mov edi, r15d
        push 4
        pop rsi
        mov edx, 16777215
        jmp cmm_LBB43_46
cmm_LBB43_45:
        lea rdi, [cmm_L_str_145]
        call _ZL4emitPKc
        mov edi, dword[rbp - 192]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 80]
        mov ecx, dword[rbp - 76]
        call _ZL8geometryiiii
        mov edi, r15d
        xor esi, esi
        mov edx, 12111582
cmm_LBB43_46:
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        jmp cmm_LBB43_51
cmm_LBB43_47:
        lea ebx, [r15 + 65536]
        lea rdi, [cmm_L_str_149]
        call _ZL4emitPKc
        mov edi, dword[rbp - 192]
        mov esi, dword[rbp - 68]
        mov edx, dword[rbp - 80]
        mov r14d, dword[rbp - 76]
        mov qword[rbp - 56], rdi
        mov qword[rbp - 64], rsi
        mov qword[rbp - 88], rdx
        mov ecx, r14d
        call _ZL8geometryiiii
        mov dword[rbp - 44], ebx
        mov edi, ebx
        call _ZL5valuei
        lea rbx, [cmm_L_str_133]
        mov rdi, rbx
        call _ZL4emitPKc
        cmp r13d, 2
        jne cmm_LBB43_49
        lea rdi, [cmm_L_str_145]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 88]
        mov r13d, r14d
        mov r14, rdx
        mov ecx, r13d
        call _ZL8geometryiiii
        mov edi, r15d
        push 4
        pop rsi
        mov edx, 16777215
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        mov rdi, rbx
        call _ZL4emitPKc
        lea rdi, [cmm_L_str_150]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        mov ecx, r13d
        call _ZL8geometryiiii
        lea rdi, [cmm_L_str_151]
        call _ZL4emitPKc
        mov edi, dword[rbp - 44]
        call _ZL5valuei
        lea rdi, [cmm_L_str_152]
        call _ZL4emitPKc
        mov edi, r15d
        push 6
        pop rsi
        mov edx, 2383505
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        lea rdi, [cmm_L_str_153]
        call _ZL4emitPKc
        mov edi, r15d
        push 7
        pop rsi
        mov edx, 8947848
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        mov rdi, rbx
        call _ZL4emitPKc
        lea rdi, [cmm_L_str_154]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 56]
        add edi, 4
        call _ZL3argi
        mov rdi, qword[rbp - 64]
        add edi, 3
        call _ZL3argi
        mov edi, r15d
        push 8
        pop r14
        mov esi, r14d
        mov edx, 2105376
        call _ZL4propiii
        mov edi, eax
        call _ZL3argi
        lea rdi, [cmm_L_str_155]
        call _ZL4emitPKc
        mov edi, r15d
        call _ZL5valuei
        lea rdi, [cmm_L_str_132]
        call _ZL4emitPKc
        mov rax, qword[rbp - 88]
        add eax, -8
        cdq
        idiv r14d
        mov edi, eax
        call _ZL5valuei
        jmp cmm_LBB43_50
cmm_LBB43_49:
        xor eax, eax
        cmp r13d, 3
        setne al
        mov ecx, 0
        sete cl
        lea edx, [rcx + 2*rcx + 3]
        mov dword[rbp - 116], edx
        mov r13, rcx
        mov qword[rbp - 152], rcx
        lea rdx, [cmm_L_str_158]
        lea rcx, [cmm_L_str_126]
        cmove rdx, rcx
        mov qword[rbp - 144], rdx
        mov ecx, dword[rbp - 44]
        cmove ecx, r15d
        mov dword[rbp - 44], ecx
        lea esi, [rax + rax + 5]
        mov edi, r15d
        push 6
        pop rdx
        call _ZL4propiii
        mov ebx, eax
        call _ZL8canvas_wv
        mov ecx, eax
        cmp ebx, eax
        cmovb ecx, ebx
        test ebx, ebx
        lea rbx, [cmm_L_str_133]
        lea eax, [r13 + 2*r13 + 4]
        mov dword[rbp - 92], eax
        mov eax, 0
        cmovs ecx, eax
        mov dword[rbp - 120], ecx
        lea rdi, [cmm_L_str_145]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov r13, qword[rbp - 88]
        mov edx, r13d
        mov ecx, r14d
        call _ZL8geometryiiii
        mov edi, r15d
        mov esi, dword[rbp - 116]
        mov edx, 16777215
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        mov rdi, rbx
        call _ZL4emitPKc
        lea rdi, [cmm_L_str_150]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        mov ecx, r14d
        call _ZL8geometryiiii
        lea rdi, [cmm_L_str_156]
        call _ZL4emitPKc
        mov edi, r15d
        mov esi, dword[rbp - 92]
        mov edx, 2383505
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        mov rdi, rbx
        call _ZL4emitPKc
        lea rdi, [cmm_L_str_157]
        call _ZL4emitPKc
        mov rdi, qword[rbp - 144]
        call _ZL4emitPKc
        mov edi, dword[rbp - 44]
        call _ZL5valuei
        lea rdi, [cmm_L_str_159]
        call _ZL4emitPKc
        mov rax, qword[rbp - 56]
        lea edi, [rax + 3]
        mov rax, qword[rbp - 64]
        lea esi, [rax + 3]
        lea edx, [r13 - 6]
        add r14d, -6
        mov ecx, r14d
        call _ZL8geometryiiii
        mov edi, r15d
        mov esi, dword[rbp - 92]
        mov edx, 2383505
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        mov rdi, rbx
        call _ZL4emitPKc
        lea rdi, [cmm_L_str_147]
        call _ZL4emitPKc
        add r13d, dword[rbp - 56]
        add r13d, dword[rbp - 120]
        mov edi, r13d
        call _ZL3argi
        mov rdi, qword[rbp - 64]
        call _ZL3argi
        lea rdi, [cmm_L_str_148]
        call _ZL4emitPKc
        mov r14, qword[rbp - 152]
        lea esi, [r14 + 2*r14]
        add esi, 5
        mov edi, r15d
        mov edx, 2105376
        call _ZL4propiii
        mov edi, eax
        call _ZL3argi
        lea esi, [r14 + 2*r14]
        add esi, 6
        mov edi, r15d
        call _ZL5fieldii
        mov rdi, rax
        xor esi, esi
        call _ZL7literalPKcb
cmm_LBB43_50:
        mov r14, qword[rbp - 112]
cmm_LBB43_51:
        mov rdi, rbx
        call _ZL4emitPKc
cmm_LBB43_52:
        inc r12
        add qword[rbp - 128], 4
        jmp cmm_LBB43_33
cmm_LBB43_53:
        lea rdi, [cmm_L_str_121]
        call _ZL4emitPKc
        cmp dword[rbp - 72], 0
        je cmm_LBB43_55
        lea rdi, [cmm_L_str_122]
        call _ZL4emitPKc
cmm_LBB43_55:
        shl qword[rbp - 104], 2
        xor ebx, ebx
        lea r15, [_ZL6visual]
        push 26
        pop r14
cmm_LBB43_56:
        cmp qword[rbp - 104], rbx
        je cmm_LBB43_69
        mov r12d, dword[rbx + r15]
        mov edi, r12d
        call _ZL7kind_ofi
        cmp eax, 4
        ja cmm_LBB43_68
        mov r13d, eax
        bt r14d, eax
        jae cmm_LBB43_68
        lea rdi, [cmm_L_str_123]
        call _ZL4emitPKc
        cmp r13d, 1
        jne cmm_LBB43_61
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        mov edi, eax
        jmp cmm_LBB43_62
cmm_LBB43_61:
        lea edi, [r12 + 65536]
cmm_LBB43_62:
        call _ZL5valuei
        lea rdi, [cmm_L_str_124]
        call _ZL4emitPKc
        cmp r13d, 1
        jne cmm_LBB43_64
        mov edi, r12d
        call _ZL7handleri
        lea rdi, [cmm_L_str_125]
        jmp cmm_LBB43_67
cmm_LBB43_64:
        lea rdi, [cmm_L_str_128]
        cmp r13d, 4
        je cmm_LBB43_67
        cmp r13d, 3
        jne cmm_LBB43_68
        lea rdi, [cmm_L_str_126]
        call _ZL4emitPKc
        mov edi, r12d
        call _ZL5valuei
        lea rdi, [cmm_L_str_127]
cmm_LBB43_67:
        call _ZL4emitPKc
cmm_LBB43_68:
        add rbx, 4
        jmp cmm_LBB43_56
cmm_LBB43_69:
        lea rdi, [cmm_L_str_129]
        call _ZL4emitPKc
        xor r14d, r14d
        lea r12, [cmm_L_str_133]
cmm_LBB43_70:
        cmp qword[rbp - 104], r14
        je cmm_LBB43_74
        mov r13d, dword[r14 + r15]
        mov edi, r13d
        call _ZL7kind_ofi
        cmp eax, 2
        jne cmm_LBB43_73
        movsxd rbx, r13d
        lea rdi, [cmm_L_str_130]
        call _ZL4emitPKc
        mov edi, r13d
        add edi, 65536
        call _ZL5valuei
        lea rdi, [cmm_L_str_131]
        call _ZL4emitPKc
        mov edi, r13d
        call _ZL5valuei
        lea rdi, [cmm_L_str_132]
        call _ZL4emitPKc
        mov edi, r13d
        call _ZL10edit_limiti
        mov edi, eax
        call _ZL3argi
        imul rax, rbx, 214
        lea rcx, [_ZL7project]
        movzx edi, byte[rax + rcx + 210]
        and edi, 2
        call _ZL5valuei
        mov rdi, r12
        call _ZL4emitPKc
cmm_LBB43_73:
        add r14, 4
        jmp cmm_LBB43_70
cmm_LBB43_74:
        lea rdi, [cmm_L_str_134]
        call _ZL4emitPKc
        cmp byte[_ZL8overflow], 0
        je cmm_LBB43_76
        lea rax, [cmm_L_str_135]
        jmp cmm_LBB43_89
cmm_LBB43_76:
        movsxd rax, dword[_ZL4used]
        mov rcx, qword[rbp - 136]
        mov byte[rcx + rax], 0
        lea rbx, [_ZL4path]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        lea rcx, [r14 + rbx]
        dec rcx
        xor edx, edx
cmm_LBB43_77:
        mov rax, rdx
        add edx, r14d
        test edx, edx
        jle cmm_LBB43_79
        mov sil, byte[rcx + rax]
        and sil, -2
        lea rdx, [rax - 1]
        cmp sil, 46
        jne cmm_LBB43_77
        jmp cmm_LBB43_80
cmm_LBB43_79:
        mov rcx, r14
        add rcx, rax
        je cmm_LBB43_84
cmm_LBB43_80:
        mov ecx, r14d
        dec ecx
        movsxd rcx, ecx
        add rcx, rbx
        cmp byte[rax + rcx], 46
        jne cmm_LBB43_84
        cmp eax, -1
        jne cmm_LBB43_83
        movsxd rcx, r14d
        add rbx, rcx
        mov cl, byte[rax + rbx]
        and cl, -33
        cmp cl, 67
        je cmm_LBB43_84
cmm_LBB43_83:
        dec r14d
        add r14, rax
cmm_LBB43_84:
        cmp r14d, 156
        jg cmm_LBB43_86
        lea edx, [r14 + 1]
        lea rbx, [_ZL11source_path]
        lea rsi, [_ZL4path]
        mov rdi, rbx
        call _ZL9copy_textPcPKci
        movsxd rdi, r14d
        add rdi, rbx
        lea rsi, [cmm_L_str_137]
        push 3
        pop rdx
        call _ZL9copy_textPcPKci
        mov r13b, 1
        lea rax, [cmm_L_str_138]
        jmp cmm_LBB43_90
cmm_LBB43_86:
        lea rax, [cmm_L_str_136]
        jmp cmm_LBB43_89
cmm_LBB43_87:
        lea rax, [cmm_L_str_105]
        jmp cmm_LBB43_90
cmm_LBB43_88:
        and qword[_ZL6source], 0
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        lea rax, [cmm_L_str_103]
cmm_LBB43_89:
        xor r13d, r13d
cmm_LBB43_90:
        mov qword[_ZL6status], rax
        mov eax, r13d
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4emitPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
cmm_LBB44_1:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB44_3
        inc rbx
        movsx edi, al
        call _ZL9emit_charc
        jmp cmm_LBB44_1
cmm_LBB44_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL7handleri:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea rdi, [cmm_L_str_139]
        call _ZL4emitPKc
        mov edi, ebx
        xor esi, esi
        xor edx, edx
        call _ZL4propiii
        mov edi, eax
        call _ZL5valuei
        lea rdi, [cmm_L_str_140]
        call _ZL4emitPKc
        push 6
        pop rsi
        mov edi, ebx
        call _ZL5fieldii
        mov rbx, rax
        cmp byte[rax], 0
        jne cmm_LBB45_2
        lea rdi, [cmm_L_str_141]
        call _ZL4emitPKc
cmm_LBB45_2:
        push 95
        pop r14
cmm_LBB45_3:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB45_5
        inc rbx
        mov ecx, eax
        and cl, -33
        add cl, -65
        lea edx, [rax - 48]
        cmp cl, 26
        movzx eax, al
        mov ecx, r14d
        cmovb ecx, eax
        cmp dl, 10
        cmovb ecx, eax
        movsx edi, cl
        call _ZL9emit_charc
        jmp cmm_LBB45_3
cmm_LBB45_5:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL5valuei:
        push rbp
        mov rbp, rsp
        call _ZL4itoai
        mov rdi, rax
        pop rbp
        jmp _ZL4emitPKc
_ZL10edit_limiti:
        push rbp
        mov rbp, rsp
        push 9
        pop rsi
        push 80
        pop rdx
        call _ZL4propiii
        cmp eax, 2
        push 1
        pop rcx
        cmovl eax, ecx
        mov ecx, 4096
        cmp eax, ecx
        cmovge eax, ecx
        pop rbp
        ret
_ZL7literalPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        test esi, esi
        je cmm_LBB48_1
        movzx r15d, byte[rbx]
        cmp r15d, 39
        je cmm_LBB48_4
        cmp r15d, 34
        jne cmm_LBB48_1
cmm_LBB48_4:
        inc rbx
        jmp cmm_LBB48_5
cmm_LBB48_1:
        xor r15d, r15d
cmm_LBB48_5:
        mov r12b, 34
        push 92
        pop r14
cmm_LBB48_6:
        movsx edi, r12b
        call _ZL9emit_charc
        movsx r12d, byte[rbx]
        test r12d, r12d
        je cmm_LBB48_13
        cmp r15d, r12d
        je cmm_LBB48_13
        movzx r13d, r12b
        cmp r13d, 92
        je cmm_LBB48_10
        cmp r13d, 34
        jne cmm_LBB48_11
cmm_LBB48_10:
        mov edi, r14d
        call _ZL9emit_charc
cmm_LBB48_11:
        inc rbx
        lea eax, [r13 - 127]
        cmp al, -95
        setae al
        cmp r13d, 63
        setne cl
        test cl, al
        jne cmm_LBB48_6
        mov edi, r14d
        call _ZL9emit_charc
        mov eax, r12d
        shr al, 6
        or al, 48
        movzx edi, al
        call _ZL9emit_charc
        mov eax, r12d
        shr al, 3
        and al, 7
        or al, 48
        movzx edi, al
        call _ZL9emit_charc
        and r12b, 7
        or r12b, 48
        jmp cmm_LBB48_6
cmm_LBB48_13:
        push 34
        pop rdi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9emit_charc
_ZL8geometryiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        call _ZL3argi
        mov edi, r15d
        call _ZL3argi
        mov edi, r14d
        call _ZL3argi
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL3argi
_ZL3argi:
        push rbp
        mov rbp, rsp
        call _ZL5valuei
        lea rdi, [cmm_L_str_132]
        pop rbp
        jmp _ZL4emitPKc
_ZL9emit_charc:
        movsxd rax, dword[_ZL4used]
        cmp rax, 327679
        jl cmm_LBB51_3
        mov byte[_ZL8overflow], 1
        ret
cmm_LBB51_3:
        push rbp
        mov rbp, rsp
        mov rcx, qword[_ZL6source]
        lea edx, [rax + 1]
        mov dword[_ZL4used], edx
        mov byte[rcx + rax], dil
        cmp dil, 10
        jne cmm_LBB51_5
        inc dword[_ZL12source_lines]
cmm_LBB51_5:
        pop rbp
        ret
cmm_L_str:
        db 47,70,79,82,77,46,67,69,68,0
cmm_L_str_1:
        db 78,101,119,32,112,114,111,106,101,99,116,0
        align 16
_ZL4tags:
        dd 1996488704
        dd 1644167168
        dd 1694498816
        dd 1114335299
        dd 1862270976
        dd 1954047316
        dd 1952671058
        align 16
_ZL8defaults:
        dq cmm_L_str_2
        dq cmm_L_str_3
        dq cmm_L_str_4
        dq cmm_L_str_4
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
        dq cmm_L_str_8
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_3
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_10
        dq cmm_L_str_11
        dq cmm_L_str_12
        dq cmm_L_str_13
        dq 0
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_14
        dq cmm_L_str_15
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_16
        dq cmm_L_str_17
        dq cmm_L_str_8
        dq cmm_L_str_18
        dq cmm_L_str_9
        dq cmm_L_str_19
        dq cmm_L_str_20
        dq cmm_L_str_21
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_22
        dq cmm_L_str_22
        dq cmm_L_str_23
        dq cmm_L_str_16
        dq cmm_L_str_24
        dq cmm_L_str_9
        dq cmm_L_str_25
        dq 0
        dq cmm_L_str_26
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_16
        dq cmm_L_str_24
        dq cmm_L_str_9
        dq cmm_L_str_27
        dq cmm_L_str_23
        dq cmm_L_str_22
        dq 0
        dq 0
        dq cmm_L_str_28
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_29
        dq cmm_L_str_16
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_30
        dq cmm_L_str_9
        dq cmm_L_str_9
        dq cmm_L_str_31
        dq cmm_L_str_32
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        align 16
_ZL7offsets:
        db 0,98,100,110,120,130,150,170,200,0,0,0
        db 0,20,40,60,80,100,120,200,0,0,0,0
        db 0,30,40,50,60,80,100,120,140,160,170,200
        db 0,40,50,60,70,80,90,110,130,150,200,0
        db 0,40,50,60,80,100,120,180,190,200,0,0
        db 0,40,50,60,80,200,0,0,0,0,0,0
        db 0,20,40,60,80,200,0,0,0,0,0,0
cmm_L_str_2:
        db 70,111,114,109,49,0
cmm_L_str_3:
        db 51,0
cmm_L_str_4:
        db 50,48,0
cmm_L_str_5:
        db 52,54,48,0
cmm_L_str_6:
        db 51,48,48,0
cmm_L_str_7:
        db 48,120,102,52,102,53,102,54,0
cmm_L_str_8:
        db 48,120,53,48,55,54,57,97,0
cmm_L_str_9:
        db 48,0
cmm_L_str_10:
        db 56,52,0
cmm_L_str_11:
        db 50,54,0
cmm_L_str_12:
        db 48,120,56,54,98,51,100,97,0
cmm_L_str_13:
        db 111,110,95,99,108,105,99,107,0
cmm_L_str_14:
        db 101,100,105,116,0
cmm_L_str_15:
        db 49,50,56,0
cmm_L_str_16:
        db 48,120,102,102,102,102,102,102,0
cmm_L_str_17:
        db 48,120,56,48,98,48,102,102,0
cmm_L_str_18:
        db 48,120,56,56,56,56,56,56,0
cmm_L_str_19:
        db 56,48,0
cmm_L_str_20:
        db 69,100,105,116,0
cmm_L_str_21:
        db 99,104,101,99,107,0
cmm_L_str_22:
        db 49,54,0
cmm_L_str_23:
        db 54,0
cmm_L_str_24:
        db 48,120,52,53,53,100,55,52,0
cmm_L_str_25:
        db 67,104,101,99,107,0
cmm_L_str_26:
        db 114,97,100,105,111,0
cmm_L_str_27:
        db 79,112,116,105,111,110,0
cmm_L_str_28:
        db 39,76,97,98,101,108,39,44,48,0
cmm_L_str_29:
        db 48,120,50,48,50,48,50,48,0
cmm_L_str_30:
        db 48,120,98,56,99,101,100,101,0
cmm_L_str_31:
        db 57,54,0
cmm_L_str_32:
        db 52,56,0
cmm_L_str_33:
        db 67,97,110,110,111,116,32,111,112,101,110,32,67,69,68,32,112,114,111,106,101,99,116,0
cmm_L_str_34:
        db 80,114,111,106,101,99,116,32,111,112,101,110,101,100,0
cmm_L_str_35:
        db 107,111,108,95,102,95,101,100,105,116,32,45,32,70,111,114,109,32,100,101,115,105,103,110,101,114,0
cmm_L_str_36:
        db 78,101,119,0
cmm_L_str_37:
        db 79,112,101,110,0
cmm_L_str_38:
        db 83,97,118,101,0
cmm_L_str_39:
        db 83,97,118,101,32,97,115,0
cmm_L_str_40:
        db 85,110,100,111,0
cmm_L_str_41:
        db 82,101,100,111,0
cmm_L_str_42:
        db 67,111,112,121,0
cmm_L_str_43:
        db 80,97,115,116,101,0
cmm_L_str_44:
        db 68,101,108,101,116,101,0
cmm_L_str_45:
        db 67,111,100,101,0
cmm_L_str_46:
        db 80,114,111,106,101,99,116,0
cmm_L_str_47:
        db 67,111,110,116,114,111,108,115,0
        align 16
cmm_L__const__ZL4drawv_images:
        dd 12
        dd 29
        dd 10
        dd 8
        dd 9
        dd 4
        dd 25
        align 16
_ZL5names:
        dq cmm_L_str_66
        dq cmm_L_str_67
        dq cmm_L_str_68
        dq cmm_L_str_69
        dq cmm_L_str_70
        dq cmm_L_str_71
        dq cmm_L_str_72
cmm_L_str_48:
        db 79,98,106,101,99,116,115,0
cmm_L_str_49:
        db 80,114,111,112,101,114,116,105,101,115,0
        align 16
_ZL6labels:
        dq cmm_L_str_73
        dq cmm_L_str_74
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_77
        dq cmm_L_str_78
        dq cmm_L_str_79
        dq cmm_L_str_80
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_81
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_77
        dq cmm_L_str_78
        dq cmm_L_str_79
        dq cmm_L_str_82
        dq 0
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_83
        dq cmm_L_str_77
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_79
        dq cmm_L_str_84
        dq cmm_L_str_85
        dq cmm_L_str_86
        dq cmm_L_str_87
        dq cmm_L_str_88
        dq cmm_L_str_71
        dq cmm_L_str_83
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_77
        dq cmm_L_str_78
        dq cmm_L_str_89
        dq cmm_L_str_79
        dq cmm_L_str_85
        dq cmm_L_str_87
        dq cmm_L_str_90
        dq 0
        dq cmm_L_str_83
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_79
        dq cmm_L_str_85
        dq cmm_L_str_87
        dq cmm_L_str_90
        dq cmm_L_str_89
        dq cmm_L_str_91
        dq 0
        dq 0
        dq cmm_L_str_71
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_87
        dq cmm_L_str_79
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq cmm_L_str_79
        dq cmm_L_str_75
        dq cmm_L_str_76
        dq cmm_L_str_77
        dq cmm_L_str_78
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
cmm_L_str_50:
        db 67,104,101,99,107,101,100,0
cmm_L_str_51:
        db 73,110,118,105,115,105,98,108,101,0
cmm_L_str_52:
        db 70,111,99,117,115,0
cmm_L_str_53:
        db 70,105,108,108,32,116,101,120,116,0
cmm_L_str_54:
        db 91,120,93,0
cmm_L_str_55:
        db 91,32,93,0
cmm_L_str_56:
        db 68,114,97,103,32,116,111,32,109,111,118,101,32,111,114,32,114,101,115,105,122,101,46,32,65,114,114,111,119,115,32,109,111,118,101,44,32,83,104,105,102,116,32,43,32,97,114,114,111,119,115,32,114,101,115,105,122,101,46,0
cmm_L_str_57:
        db 79,112,101,110,32,112,97,116,104,0
cmm_L_str_58:
        db 69,110,116,101,114,32,97,112,112,108,105,101,115,32,32,32,32,69,115,99,32,99,97,110,99,101,108,115,32,32,32,32,67,116,114,108,43,65,32,115,101,108,101,99,116,115,32,97,108,108,0
cmm_L_str_59:
        db 67,108,105,99,107,32,116,104,101,32,102,111,114,109,32,116,111,32,112,108,97,99,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,99,111,110,116,114,111,108,46,0
cmm_L_str_60:
        db 67,116,114,108,43,90,32,85,110,100,111,32,32,32,32,67,116,114,108,43,89,32,82,101,100,111,32,32,32,32,84,97,98,32,78,101,120,116,32,32,32,32,68,101,108,32,82,101,109,111,118,101,0
cmm_L_str_61:
        db 70,50,32,83,97,118,101,32,32,32,32,70,51,32,79,112,101,110,32,32,32,32,70,52,32,80,97,116,104,32,32,32,32,70,53,32,67,111,100,101,32,32,32,32,67,116,114,108,43,78,32,78,101,119,32,32,32,32,67,116,114,108,43,67,32,67,111,112,121,32,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,32,32,32,69,115,99,32,69,120,105,116,0
cmm_L_str_62:
        db 70,53,32,70,111,114,109,0
cmm_L_str_63:
        db 70,54,32,69,120,112,111,114,116,0
cmm_L_str_64:
        db 70,55,32,69,100,105,116,0
cmm_L_str_65:
        db 65,114,114,111,119,115,32,115,99,114,111,108,108,32,32,32,32,80,103,85,112,32,47,32,80,103,68,110,32,112,97,103,101,32,32,32,32,70,54,32,119,114,105,116,101,115,32,67,45,45,32,115,111,117,114,99,101,32,32,32,32,70,55,32,111,112,101,110,115,32,116,104,101,32,102,105,108,101,32,105,110,32,97,110,32,101,100,105,116,111,114,0
cmm_L_str_66:
        db 87,105,110,100,111,119,0
cmm_L_str_67:
        db 66,117,116,116,111,110,0
cmm_L_str_68:
        db 69,100,105,116,32,98,111,120,0
cmm_L_str_69:
        db 67,104,101,99,107,32,98,111,120,0
cmm_L_str_70:
        db 82,97,100,105,111,0
cmm_L_str_71:
        db 84,101,120,116,0
cmm_L_str_72:
        db 82,101,99,116,97,110,103,108,101,0
cmm_L_str_73:
        db 84,105,116,108,101,0
cmm_L_str_74:
        db 83,116,121,108,101,0
cmm_L_str_75:
        db 76,101,102,116,0
cmm_L_str_76:
        db 84,111,112,0
cmm_L_str_77:
        db 87,105,100,116,104,0
cmm_L_str_78:
        db 72,101,105,103,104,116,0
cmm_L_str_79:
        db 70,105,108,108,0
cmm_L_str_80:
        db 72,101,97,100,101,114,0
cmm_L_str_81:
        db 73,68,0
cmm_L_str_82:
        db 79,110,32,99,108,105,99,107,0
cmm_L_str_83:
        db 78,97,109,101,0
cmm_L_str_84:
        db 83,101,108,101,99,116,0
cmm_L_str_85:
        db 66,111,114,100,101,114,0
cmm_L_str_86:
        db 73,110,97,99,116,105,118,101,0
cmm_L_str_87:
        db 73,110,107,0
cmm_L_str_88:
        db 76,105,109,105,116,0
cmm_L_str_89:
        db 71,97,112,0
cmm_L_str_90:
        db 67,97,112,116,105,111,110,0
cmm_L_str_91:
        db 83,105,122,101,0
cmm_L_str_92:
        db 67,97,110,99,101,108,108,101,100,0
cmm_L_str_93:
        db 80,97,116,104,32,99,104,97,110,103,101,100,0
cmm_L_str_94:
        db 70,50,32,97,103,97,105,110,32,116,111,32,111,118,101,114,119,114,105,116,101,0
cmm_L_str_95:
        db 83,97,118,101,32,102,97,105,108,101,100,0
cmm_L_str_96:
        db 80,114,111,106,101,99,116,32,115,97,118,101,100,0
cmm_L_str_97:
        db 80,114,111,106,101,99,116,32,112,97,116,104,0
cmm_L_str_98:
        db 77,111,100,105,102,105,101,100,0
cmm_L_str_99:
        db 80,114,111,106,101,99,116,32,102,117,108,108,0
cmm_L_str_100:
        db 70,111,114,109,32,100,101,115,105,103,110,101,114,0
cmm_L_str_101:
        db 82,101,112,101,97,116,32,116,111,32,100,105,115,99,97,114,100,32,117,110,115,97,118,101,100,32,99,104,97,110,103,101,115,0
cmm_L_str_102:
        db 67,111,110,116,114,111,108,32,99,111,112,105,101,100,0
cmm_L_str_103:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_104:
        db 47,47,32,75,111,108,32,70,32,69,100,105,116,32,45,32,110,97,116,105,118,101,32,67,45,45,32,102,111,114,109,10,35,105,110,99,108,117,100,101,32,34,46,46,47,108,105,98,47,103,117,105,46,104,34,10,35,105,110,99,108,117,100,101,32,34,46,46,47,108,105,98,47,107,101,121,98,111,97,114,100,46,104,34,10,10,0
cmm_L_str_105:
        db 66,117,116,116,111,110,32,73,68,32,109,117,115,116,32,98,101,32,50,32,116,111,32,54,53,53,51,53,0
cmm_L_str_106:
        db 68,117,112,108,105,99,97,116,101,32,98,117,116,116,111,110,32,73,68,0
cmm_L_str_107:
        db 118,111,105,100,32,0
cmm_L_str_108:
        db 40,41,10,123,10,32,32,32,32,47,47,32,65,100,100,32,98,117,116,116,111,110,32,97,99,116,105,111,110,32,104,101,114,101,46,10,125,10,10,0
cmm_L_str_109:
        db 105,110,116,32,99,104,101,99,107,101,100,95,0
cmm_L_str_110:
        db 61,0
cmm_L_str_111:
        db 59,10,0
cmm_L_str_112:
        db 99,104,97,114,32,105,110,112,117,116,95,0
cmm_L_str_113:
        db 91,0
cmm_L_str_114:
        db 93,61,0
cmm_L_str_115:
        db 105,110,116,32,99,104,111,105,99,101,59,10,0
cmm_L_str_116:
        db 105,110,116,32,102,111,99,117,115,61,0
cmm_L_str_117:
        db 59,10,10,118,111,105,100,32,115,104,111,119,95,105,110,112,117,116,40,105,110,116,32,120,44,105,110,116,32,121,44,105,110,116,32,105,110,107,44,99,104,97,114,32,42,115,44,105,110,116,32,99,111,108,115,41,10,123,10,32,32,32,32,105,110,116,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,32,40,115,91,110,93,41,32,110,43,43,59,10,32,32,32,32,105,102,32,40,110,62,99,111,108,115,41,32,115,43,61,110,45,99,111,108,115,59,10,32,32,32,32,87,114,105,116,101,84,101,120,116,40,120,44,121,44,48,120,57,48,44,105,110,107,44,115,41,59,10,125,10,10,118,111,105,100,32,116,121,112,101,95,107,101,121,40,99,104,97,114,32,42,115,44,105,110,116,32,99,97,112,44,105,110,116,32,100,105,103,105,116,115,41,10,123,10,32,32,32,32,105,110,116,32,110,61,48,59,10,32,32,32,32,119,104,105,108,101,32,40,115,91,110,93,41,32,110,43,43,59,10,32,32,32,32,105,102,32,40,107,101,121,95,115,99,97,110,99,111,100,101,61,61,49,52,32,38,38,32,110,41,32,115,91,110,45,49,93,61,48,59,10,32,32,32,32,105,102,32,40,100,105,103,105,116,115,32,38,38,32,40,107,101,121,95,97,115,99,105,105,60,52,56,32,124,124,32,107,101,121,95,97,115,99,105,105,62,53,55,41,41,32,114,101,116,117,114,110,59,10,32,32,32,32,105,102,32,40,107,101,121,95,97,115,99,105,105,62,61,51,50,32,38,38,32,107,101,121,95,97,115,99,105,105,60,49,50,55,32,38,38,32,110,60,99,97,112,41,32,123,10,32,32,32,32,32,32,32,32,115,91,110,93,61,107,101,121,95,97,115,99,105,105,59,10,32,32,32,32,32,32,32,32,115,91,110,43,49,93,61,48,59,10,32,32,32,32,125,10,125,10,0
cmm_L_str_118:
        db 10,118,111,105,100,32,100,114,97,119,95,119,105,110,100,111,119,40,41,10,123,10,32,32,32,32,68,101,102,105,110,101,65,110,100,68,114,97,119,87,105,110,100,111,119,40,0
cmm_L_str_119:
        db 87,73,78,68,79,87,95,78,79,82,77,65,76,44,0
cmm_L_str_120:
        db 44,48,41,59,10,0
cmm_L_str_121:
        db 125,10,10,118,111,105,100,32,109,97,105,110,40,41,10,123,10,32,32,32,32,83,101,116,69,118,101,110,116,77,97,115,107,40,69,86,77,95,82,69,68,82,65,87,43,69,86,77,95,66,85,84,84,79,78,43,69,86,77,95,75,69,89,41,59,10,32,32,32,32,108,111,111,112,40,41,32,123,10,32,32,32,32,32,32,32,32,100,114,97,119,95,119,105,110,100,111,119,40,41,59,10,32,32,32,32,32,32,32,32,105,110,116,32,101,118,101,110,116,61,87,97,105,116,69,118,101,110,116,40,41,59,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,66,117,116,116,111,110,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,105,110,116,32,105,100,61,71,101,116,66,117,116,116,111,110,73,68,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,105,100,61,61,49,41,32,114,101,116,117,114,110,59,10,0
cmm_L_str_122:
        db 32,32,32,32,32,32,32,32,32,32,32,32,102,111,99,117,115,61,105,100,59,10,0
cmm_L_str_123:
        db 32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,105,100,61,61,0
cmm_L_str_124:
        db 41,32,0
cmm_L_str_125:
        db 40,41,59,10,0
cmm_L_str_126:
        db 99,104,101,99,107,101,100,95,0
cmm_L_str_127:
        db 94,61,49,59,10,0
cmm_L_str_128:
        db 99,104,111,105,99,101,61,105,100,59,10,0
cmm_L_str_129:
        db 32,32,32,32,32,32,32,32,125,10,32,32,32,32,32,32,32,32,105,102,32,40,101,118,101,110,116,61,61,101,118,75,101,121,41,32,123,10,32,32,32,32,32,32,32,32,32,32,32,32,71,101,116,75,101,121,40,41,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,107,101,121,95,115,99,97,110,99,111,100,101,61,61,49,41,32,114,101,116,117,114,110,59,10,32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,107,101,121,95,115,99,97,110,99,111,100,101,38,49,50,56,41,32,99,111,110,116,105,110,117,101,59,10,0
cmm_L_str_130:
        db 32,32,32,32,32,32,32,32,32,32,32,32,105,102,32,40,102,111,99,117,115,61,61,0
cmm_L_str_131:
        db 41,32,116,121,112,101,95,107,101,121,40,105,110,112,117,116,95,0
cmm_L_str_132:
        db 44,0
cmm_L_str_133:
        db 41,59,10,0
cmm_L_str_134:
        db 32,32,32,32,32,32,32,32,125,10,32,32,32,32,125,10,125,10,0
cmm_L_str_135:
        db 83,111,117,114,99,101,32,101,120,99,101,101,100,115,32,51,50,48,32,75,105,66,0
cmm_L_str_136:
        db 80,114,111,106,101,99,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_137:
        db 46,67,0
cmm_L_str_138:
        db 67,45,45,32,115,111,117,114,99,101,32,114,101,97,100,121,0
cmm_L_str_139:
        db 98,117,116,116,111,110,95,0
cmm_L_str_140:
        db 95,0
cmm_L_str_141:
        db 99,108,105,99,107,0
cmm_L_str_142:
        db 32,32,32,32,68,101,102,105,110,101,66,117,116,116,111,110,40,0
cmm_L_str_143:
        db 124,66,84,95,72,73,68,69,0
cmm_L_str_144:
        db 124,66,84,95,78,79,70,82,65,77,69,0
cmm_L_str_145:
        db 32,32,32,32,68,114,97,119,66,97,114,40,0
cmm_L_str_146:
        db 32,32,32,32,87,114,105,116,101,84,101,120,116,87,105,116,104,66,103,40,0
cmm_L_str_147:
        db 32,32,32,32,87,114,105,116,101,84,101,120,116,40,0
cmm_L_str_148:
        db 48,120,57,48,44,0
cmm_L_str_149:
        db 32,32,32,32,68,101,102,105,110,101,72,105,100,100,101,110,66,117,116,116,111,110,40,0
cmm_L_str_150:
        db 32,32,32,32,68,114,97,119,87,105,100,101,82,101,99,116,97,110,103,108,101,40,0
cmm_L_str_151:
        db 49,44,102,111,99,117,115,61,61,0
cmm_L_str_152:
        db 32,63,32,0
cmm_L_str_153:
        db 32,58,32,0
cmm_L_str_154:
        db 32,32,32,32,115,104,111,119,95,105,110,112,117,116,40,0
cmm_L_str_155:
        db 105,110,112,117,116,95,0
cmm_L_str_156:
        db 49,44,0
cmm_L_str_157:
        db 32,32,32,32,105,102,32,40,0
cmm_L_str_158:
        db 99,104,111,105,99,101,61,61,0
cmm_L_str_159:
        db 41,32,68,114,97,119,66,97,114,40,0
cmm_L_str_160:
        db 80,114,101,115,115,32,70,54,32,97,103,97,105,110,32,116,111,32,114,101,112,108,97,99,101,32,116,104,101,32,101,120,105,115,116,105,110,103,32,115,111,117,114,99,101,32,102,105,108,101,46,0
cmm_L_str_161:
        db 83,111,117,114,99,101,32,101,120,112,111,114,116,32,102,97,105,108,101,100,0
cmm_L_str_162:
        db 83,111,117,114,99,101,32,101,120,112,111,114,116,101,100,0
cmm_L_str_163:
        db 69,120,112,111,114,116,32,119,105,116,104,32,70,54,32,102,105,114,115,116,46,0
cmm_L_str_164:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,67,69,68,73,84,0
cmm_L_str_165:
        db 47,83,89,83,47,84,73,78,89,80,65,68,0
cmm_L_str_166:
        db 67,97,110,110,111,116,32,111,112,101,110,32,101,100,105,116,111,114,0
cmm_L_str_167:
        db 79,112,101,110,101,100,32,115,97,118,101,100,32,115,111,117,114,99,101,32,105,110,32,101,100,105,116,111,114,0
cmm_L_str_168:
        db 67,97,110,110,111,116,32,114,101,109,111,118,101,32,97,32,112,97,114,101,110,116,32,110,111,100,101,0
align 16
cmm_initial:
        align 16
        _ZL4path = cmm_rw + ($ - cmm_initial)
        db 47,70,79,82,77,46,67,69,68,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL5count:
        rb 4
        align 4
_ZL8own_path:
        rb 1
        align 8
_ZL6status:
        rb 8
        align 4
_ZL5dirty:
        rb 1
        align 4
_ZL7history:
        rb 4
        align 16
_ZL7project:
        rb 54788
        align 4
_ZL5total:
        rb 4
        align 4
_ZL4form:
        rb 4
        align 16
_ZL6visual:
        rb 1024
        align 4
_ZL4page:
        rb 4
        align 4
_ZL8selected:
        rb 4
        align 16
_ZL8incoming:
        rb 54788
        align 4
_ZL9code_view:
        rb 4
        align 4
_ZL7editing:
        rb 4
        align 16
_ZL4edit:
        rb 160
        align 4
_ZL4tool:
        rb 4
        align 4
_ZL8property:
        rb 4
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11source_path:
        rb 160
        align 8
_ZL6source:
        rb 8
        align 4
_ZL10source_top:
        rb 4
        align 4
_ZL11source_left:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL11replace_all:
        rb 1
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 16
_ZZL12window_titlevE5title:
        rb 40
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 4
_ZL5mouse.3:
        rb 4
        align 4
_ZL12source_lines:
        rb 4
        align 4
_ZL7pending:
        rb 4
        align 4
_ZL4drag:
        rb 4
        align 16
_ZL6backup:
        rb 54788
        align 4
_ZL11saved_count:
        rb 4
        align 4
_ZL15saved_selection:
        rb 4
        align 4
_ZL8anchor_x:
        rb 4
        align 4
_ZL8anchor_y:
        rb 4
        align 4
_ZL7changed:
        rb 1
        align 4
_ZL7start_x:
        rb 4
        align 4
_ZL7start_y:
        rb 4
        align 4
_ZL7start_w:
        rb 4
        align 4
_ZL7start_h:
        rb 4
        align 16
_ZL4clip:
        rb 214
        align 4
_ZL8overflow:
        rb 1
        align 4
_ZL4used:
        rb 4
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 8
_ZL8cmm_bins.0:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
