; Generated native x86-64 assembly.
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[cmm_frame_pixels], 154999
        jbe cmm_LBB0_12
        cmp dword[frame_w], 500
        jne cmm_LBB0_5
        cmp dword[frame_h], 310
        jne cmm_LBB0_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_7
cmm_LBB0_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20316660
        mov ecx, 6553800
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_12
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 500
        mov dword[frame_h], 310
cmm_LBB0_7:
        lea rdx, [cmm_L_str]
        push 13
        pop rdi
        push 35
        pop rsi
        push 26
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 500
        mov ecx, 310
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_1]
        push 25
        pop rbx
        push 24
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 1276848
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_2]
        push 57
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_3]
        push 76
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_4]
        push 102
        pop rsi
        mov edi, ebx
        mov edx, 128
        mov ecx, 3355443
        call _ZL9WriteTextiiijPKc
        cmp byte[_ZL6folder], 0
        lea rax, [_ZL6folder]
        lea r8, [cmm_L_str_5]
        cmovne r8, rax
        mov edi, ebx
        mov esi, 132
        mov edx, 128
        mov ecx, 3355443
        call _ZL9WriteTextiiijPKc
        push 16
        pop rcx
        mov edi, ebx
        mov esi, 162
        mov edx, 450
        mov r8d, 14211288
        call _ZL7DrawBariiiij
        mov edx, dword[_ZL8progress]
        test edx, edx
        je cmm_LBB0_9
        push 25
        pop rdi
        push 16
        pop rcx
        mov esi, 162
        mov r8d, 37592
        call _ZL7DrawBariiiij
cmm_LBB0_9:
        mov r8, qword[_ZL6notice]
        test r8, r8
        je cmm_LBB0_11
        push 25
        pop rdi
        mov esi, 195
        mov edx, 144
        mov ecx, 2236962
        call _ZL9WriteTextiiijPKc
cmm_LBB0_11:
        lea rcx, [cmm_L_str_6]
        push 25
        pop rdi
        push 8
        pop rsi
        mov edx, 7895160
        call _ZL14DrawCaptButtoniiiijjjPKc
        lea rax, [cmm_L_str_7]
        lea rcx, [cmm_L_str_8]
        cmp byte[_ZL8complete], 0
        cmovne rcx, rax
        push 9
        pop rsi
        mov edi, 180
        mov edx, 37592
        call _ZL14DrawCaptButtoniiiijjjPKc
        lea rcx, [cmm_L_str_9]
        push 10
        pop rsi
        mov edi, 335
        mov edx, 7895160
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL14DrawCaptButtoniiiijjjPKc
cmm_LBB0_12:
        call _ZL11ExitProcessv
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
        jne cmm_LBB1_43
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
cmm_LBB1_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB1_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB1_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB1_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB1_44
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
cmm_LBB1_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB1_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB1_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB1_11:
        inc ebx
        jmp cmm_LBB1_7
cmm_LBB1_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB1_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB1_14:
        cmp edi, 1
        jg cmm_LBB1_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB1_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB1_42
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
cmm_LBB1_18:
        cmp r13d, 1
        jg cmm_LBB1_42
        cmp ebx, 7
        ja cmm_LBB1_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB1_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB1_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB1_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB1_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB1_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB1_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB1_34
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
        jne cmm_LBB1_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB1_34
cmm_LBB1_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB1_34
cmm_LBB1_26:
        test dword[rbp - 132], eax
        jne cmm_LBB1_27
        jmp cmm_LBB1_34
cmm_LBB1_24:
        test dword[rbp - 52], ecx
        je cmm_LBB1_25
cmm_LBB1_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB1_18
cmm_LBB1_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB1_26
        jmp cmm_LBB1_34
cmm_LBB1_32:
        mov bl, cl
        inc ebx
cmm_LBB1_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB1_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB1_27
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
cmm_LBB1_37:
        sub ebx, 1
        jb cmm_LBB1_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB1_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB1_41:
        inc r15d
        dec r14d
        jmp cmm_LBB1_37
cmm_LBB1_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB1_35
cmm_LBB1_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB1_14
cmm_LBB1_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB1_5
cmm_LBB1_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB1_2
cmm_LBB1_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        jle cmm_LBB2_4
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
cmm_LBB2_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB2_6
        jmp cmm_LBB2_3
cmm_LBB2_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB2_6:
        cmp r11, rdx
        jl cmm_LBB2_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB2_2
cmm_LBB2_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB2_4:
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r15d, edx
        mov r14d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB3_1:
        cmp rax, rcx
        je cmm_LBB3_4
        cmp dword[rdx], esi
        je cmm_LBB3_5
        inc rcx
        add rdx, 20
        jmp cmm_LBB3_1
cmm_LBB3_4:
        mov ecx, eax
cmm_LBB3_5:
        cmp ecx, 512
        je cmm_LBB3_9
        cmp ecx, eax
        jne cmm_LBB3_8
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB3_8:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r14d
        mov rdx, 601295421684
        mov qword[rax + rcx + 4], rdx
        mov dword[rax + rcx + 12], 28
        mov dword[rax + rcx + 16], esi
        push 28
        pop rcx
        mov edi, r14d
        mov esi, 244
        mov edx, 140
        mov r8d, r15d
        call _ZL7DrawBariiiij
        push 1
        pop r12
        mov edi, r14d
        mov esi, 244
        mov edx, 140
        mov ecx, r12d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 26
        pop rcx
        mov edi, r14d
        mov esi, 245
        mov edx, r12d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r14 + 139]
        push 27
        pop rcx
        mov esi, 245
        mov edx, r12d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        mov edi, r14d
        mov esi, 271
        mov edx, 139
        mov ecx, r12d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
cmm_LBB3_9:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB3_10:
        cmp ecx, 24
        jae cmm_LBB3_12
        mov eax, r15d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB3_10
cmm_LBB3_12:
        shl esi, 3
        mov eax, 140
        sub eax, esi
        sar eax, 1
        lea r15d, [r14 + rax]
        inc r15d
        lea edi, [r14 + rax + 2]
        mov esi, 253
        mov edx, 144
        mov ecx, r8d
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r15d
        mov esi, 252
        mov edx, 144
        mov ecx, 16777215
        mov r8, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 856
        call _ZL13cmm_load_proci
        xor edi, edi
        call _ZL10cmm_dialogP10opendialogb
        push 13
        pop r13
        lea r14, [_ZL11cmm_buttons]
        push 72
        pop r15
        push 1
        pop r12
cmm_LBB4_1:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB4_2
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB4_5
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB4_5:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_90
        mov rbx, rax
        test bl, 16
        jne cmm_LBB4_89
        bt ebx, 11
        jb cmm_LBB4_88
        test bl, 2
        je cmm_LBB4_15
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB4_10
cmm_LBB4_15:
        test bl, 1
        je cmm_LBB4_88
        call cmm_box_event
        shr rax, 32
        movzx eax, al
        cmp eax, 1
        je cmm_LBB4_89
        cmp byte[_ZL6folder], 1
        push 9
        pop rcx
        mov ebx, ecx
        sbb ebx, 0
        cmp eax, 28
        mov eax, 0
        cmovne ebx, eax
cmm_LBB4_19:
        cmp ebx, 9
        jne cmm_LBB4_21
        test byte[_ZL8complete], 1
        jne cmm_LBB4_89
cmm_LBB4_21:
        cmp ebx, 8
        jne cmm_LBB4_26
        push 1
        pop rdi
        call _ZL10cmm_dialogP10opendialogb
        cmp eax, 2
        jne cmm_LBB4_24
        lea rax, [cmm_L_str_10]
        jmp cmm_LBB4_87
cmm_LBB4_2:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r13
        mov rsi, r15
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB4_88:
        call _Z11draw_windowv
        jmp cmm_LBB4_1
cmm_LBB4_26:
        lea eax, [rbx - 9]
        cmp eax, 1
        ja cmm_LBB4_88
        and dword[_ZL8progress], 0
        mov byte[_ZL8complete], 0
        cmp byte[_ZL6folder], 0
        je cmm_LBB4_30
        lea rdi, [_ZL6folder]
        call _ZL10cmm_lengthPKc
        cmp eax, 3800
        ja cmm_LBB4_30
        push 41
        pop rdi
        lea rsi, [_ZL6folder]
        lea rdx, [rbp - 768]
        xor ecx, ecx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB4_31
cmm_LBB4_30:
        lea rax, [cmm_L_str_14]
cmm_LBB4_87:
        mov qword[_ZL6notice], rax
        jmp cmm_LBB4_88
cmm_LBB4_10:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB4_11:
        test rdx, rdx
        je cmm_LBB4_15
        mov esi, ecx
        sub esi, dword[rdx + r14 - 20]
        cmp esi, dword[rdx + r14 - 12]
        jae cmm_LBB4_14
        mov esi, eax
        sub esi, dword[rdx + r14 - 16]
        cmp esi, dword[rdx + r14 - 8]
        jb cmm_LBB4_18
cmm_LBB4_14:
        add rdx, -20
        jmp cmm_LBB4_11
cmm_LBB4_24:
        cmp dword[picker+72], 0
        je cmm_LBB4_88
        and dword[_ZL8progress], 0
        mov byte[_ZL8complete], 0
        and qword[_ZL6notice], 0
        jmp cmm_LBB4_88
cmm_LBB4_18:
        movzx ebx, word[rdx + r14 - 4]
        cmp ebx, 1
        je cmm_LBB4_89
        jmp cmm_LBB4_19
cmm_LBB4_31:
        lea rdi, [_ZL6target]
        lea rsi, [cmm_L_str_15]
        call _ZL4joinPcPKc
        lea rdi, [_ZL7partial]
        lea rsi, [cmm_L_str_16]
        call _ZL4joinPcPKc
        lea rdi, [_ZL8checksum]
        lea rsi, [cmm_L_str_17]
        call _ZL4joinPcPKc
        lea rdi, [_ZL6target]
        mov rcx, rdi
        cmp ebx, 10
        jne cmm_LBB4_32
cmm_LBB4_40:
        mov qword[rbp - 48], rcx
        lea rax, [cmm_L_str_25]
        mov qword[_ZL6notice], rax
        call _ZL13show_progressv
        push 34
        pop rdi
        lea rsi, [_ZL8checksum]
        lea rdx, [rbp - 184]
        push 40
        pop rcx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB4_81
        cmp qword[rbp - 152], 65
        jb cmm_LBB4_81
        push 31
        pop rdi
        lea rsi, [_ZL8checksum]
        lea rdx, [rbp - 256]
        push 65
        pop rcx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB4_43
cmm_LBB4_81:
        lea rax, [cmm_L_str_26]
        mov qword[_ZL6notice], rax
        cmp ebx, 10
        je cmm_LBB4_88
        push 2
        pop rbx
        mov rdi, rbx
        lea rsi, [_ZL7partial]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        mov rdi, rbx
        lea rsi, [_ZL8checksum]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        jmp cmm_LBB4_88
cmm_LBB4_32:
        call _ZL11file_existsIPcEbT_
        test al, al
        jne cmm_LBB4_35
        lea rdi, [_ZL7partial]
        call _ZL11file_existsIPcEbT_
        test al, al
        jne cmm_LBB4_35
        lea rdi, [_ZL8checksum]
        call _ZL11file_existsIPcEbT_
        test al, al
        je cmm_LBB4_36
cmm_LBB4_35:
        lea rax, [cmm_L_str_18]
        jmp cmm_LBB4_87
cmm_LBB4_43:
        movzx eax, byte[rbp - 192]
        cmp rax, 32
        ja cmm_LBB4_81
        mov rcx, 4294976512
        bt rcx, rax
        jae cmm_LBB4_81
        push 34
        pop rdi
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB4_81
        mov rax, qword[rbp - 80]
        mov rcx, -4294967296
        add rax, rcx
        add rcx, 33554432
        cmp rax, rcx
        jb cmm_LBB4_81
        push 31
        pop rdi
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 768]
        mov ecx, 512
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB4_81
        cmp byte[rbp - 318], -17
        jne cmm_LBB4_81
        cmp byte[rbp - 258], 85
        jne cmm_LBB4_81
        cmp byte[rbp - 257], -86
        jne cmm_LBB4_81
        mov r8d, dword[rbp - 314]
        mov eax, dword[rbp - 310]
        test r8, r8
        setne cl
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB4_81
        mov ecx, eax
        lea rax, [rcx + r8]
        shl rax, 9
        cmp rax, qword[rbp - 80]
        jne cmm_LBB4_81
        shl r8, 9
        push 31
        pop rdi
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 768]
        mov qword[rbp - 56], rcx
        mov ecx, 512
        call _ZL11cmm_file_oplmmjm
        mov rcx, qword[rbp - 56]
        test eax, eax
        jne cmm_LBB4_81
        cmp byte[rbp - 258], 85
        jne cmm_LBB4_81
        cmp byte[rbp - 257], -86
        jne cmm_LBB4_81
        cmp dword[rbp - 736], ecx
        jne cmm_LBB4_81
        cmp dword[rbp - 686], 861159750
        jne cmm_LBB4_81
        cmp byte[rbp - 682], 50
        jne cmm_LBB4_81
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB4_61
        mov qword[rbp - 64], rax
        mov rax, qword[rax]
        mov qword[_ZL8cmm_bins+96], rax
        jmp cmm_LBB4_66
cmm_LBB4_36:
        lea rax, [cmm_L_str_19]
        mov qword[_ZL6notice], rax
        call _ZL13show_progressv
        lea rdi, [cmm_L_str_20]
        lea rsi, [_ZL8checksum]
        call _ZL8downloadPKcS0_
        test al, al
        je cmm_LBB4_37
        lea rax, [cmm_L_str_22]
        mov qword[_ZL6notice], rax
        call _ZL13show_progressv
        lea rdi, [cmm_L_str_23]
        lea rsi, [_ZL7partial]
        call _ZL8downloadPKcS0_
        lea rcx, [_ZL7partial]
        test al, al
        jne cmm_LBB4_40
        push 2
        pop rdi
        lea rsi, [_ZL8checksum]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB4_87
cmm_LBB4_37:
        lea rax, [cmm_L_str_21]
        jmp cmm_LBB4_87
cmm_LBB4_61:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rax, [rdx + 65552]
        mov qword[rbp - 56], rax
        cmp rax, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB4_62
        add rdx, 131087
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        mov rdi, r13
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_80
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB4_65
cmm_LBB4_62:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB4_65:
        add rax, rdx
        add rax, 16
        mov qword[rbp - 64], rax
        mov dword[rax - 16], 12
        mov rax, qword[rbp - 56]
        mov qword[_ZZL16cmm_try_allocatemE4used], rax
cmm_LBB4_66:
        lea rdi, [rbp - 896]
        call sha256_init
        push 4
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[rbp - 56], rax
        xor esi, esi
cmm_LBB4_67:
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 56], 0
        mov qword[rbp - 48], rsi
        js cmm_LBB4_72
        cmp rsi, rax
        jae cmm_LBB4_72
        mov ecx, 65536
        push 5
        pop rdi
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB4_73
        lea rdi, [rbp - 896]
        mov rsi, qword[rbp - 64]
        mov rdx, rax
        mov qword[rbp - 72], rax
        call sha256_update
        mov rsi, qword[rbp - 48]
        add rsi, qword[rbp - 72]
        imul rax, rsi, 450
        xor edx, edx
        div qword[rbp - 80]
        mov ecx, dword[_ZL8progress]
        add ecx, 15
        cmp ecx, eax
        jg cmm_LBB4_67
        mov dword[_ZL8progress], eax
        mov qword[rbp - 48], rsi
        call _ZL13show_progressv
        mov rsi, qword[rbp - 48]
        jmp cmm_LBB4_67
cmm_LBB4_72:
        cmp qword[rbp - 56], 0
        js cmm_LBB4_74
cmm_LBB4_73:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[rbp - 80]
cmm_LBB4_74:
        mov rdi, qword[rbp - 64]
        mov ecx, dword[rdi - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rcx]
        mov qword[rdi], rdx
        mov qword[rsi + 8*rcx], rdi
        cmp qword[rbp - 48], rax
        jne cmm_LBB4_81
        lea rdi, [rbp - 896]
        lea rsi, [rbp - 144]
        call sha256_final
        xor eax, eax
        xor edx, edx
cmm_LBB4_76:
        cmp rdx, 64
        je cmm_LBB4_83
        mov ecx, edx
        shr ecx, 1
        movzx esi, byte[rbp + rcx - 144]
        mov ecx, eax
        not cl
        and cl, 4
        shr esi, cl
        and esi, 15
        mov cl, byte[rbp + rdx - 256]
        lea rdi, [cmm_L_str_30]
        cmp cl, byte[rsi + rdi]
        je cmm_LBB4_79
        lea rdi, [cmm_L_str_31]
        cmp cl, byte[rsi + rdi]
        jne cmm_LBB4_81
cmm_LBB4_79:
        inc rdx
        add eax, 4
        jmp cmm_LBB4_76
cmm_LBB4_83:
        cmp ebx, 10
        je cmm_LBB4_86
        push 11
        pop rdi
        push 37
        pop rsi
        lea rdx, [_ZL7partial]
        lea rcx, [cmm_L_str_15]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB4_86
        lea rax, [cmm_L_str_27]
        jmp cmm_LBB4_87
cmm_LBB4_86:
        mov byte[_ZL8complete], 1
        mov dword[_ZL8progress], 450
        lea rax, [cmm_L_str_28]
        jmp cmm_LBB4_87
cmm_LBB4_80:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        jmp cmm_LBB4_81
cmm_LBB4_89:
        add rsp, 856
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_90:
        call _ZL11ExitProcessv
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB5_1
cmm_LBB5_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB5_1:
        lea rdx, [cmm_L_str_11]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_2
        mov r14, rax
        lea rcx, [cmm_L_str_12]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_13]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB5_7
cmm_LBB5_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB5_7
cmm_LBB5_2:
        xor ebx, ebx
        jmp cmm_LBB5_7
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB7_1
        push -1
        pop rax
cmm_LBB7_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB7_3
        jmp cmm_LBB7_4
cmm_LBB7_1:
        xor eax, eax
cmm_LBB7_4:
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[picker+72], 0
        push 2
        pop r15
        cmp qword[picker+80], 0
        je cmm_LBB8_1
        cmp dword[picker], 2
        ja cmm_LBB8_1
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB8_1
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB8_1
        mov eax, dword[picker]
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[picker+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rsi, qword[picker+80]
        mov rdx, qword[picker+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB8_1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB8_1
        test bl, bl
        je cmm_LBB8_26
        mov rsi, qword[picker+32]
        test rsi, rsi
        je cmm_LBB8_10
        mov rdx, qword[picker+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB8_1
cmm_LBB8_10:
        mov rax, qword[picker+96]
        test rax, rax
        je cmm_LBB8_15
        mov rdx, qword[picker+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB8_12:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB8_1
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB8_12
        cmp rsi, rcx
        jae cmm_LBB8_1
cmm_LBB8_15:
        mov rax, qword[picker+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB8_25
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB8_25
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB8_1
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB8_1
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB8_20:
        cmp rcx, 2
        jb cmm_LBB8_24
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB8_23
        dec rcx
        jmp cmm_LBB8_20
cmm_LBB8_23:
        mov edx, ecx
cmm_LBB8_24:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB8_25:
        mov rax, qword[picker+64]
        mov qword[_ZL8cmm_proc+24], rax
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+9272], rcx
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 1
        jne cmm_LBB8_32
cmm_LBB8_26:
        mov rdi, qword[picker+80]
        mov rsi, qword[picker+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB8_1
        mov r14, qword[picker+32]
        mov rsi, qword[picker+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB8_1
        mov rdi, qword[picker+96]
        mov rsi, qword[picker+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        mov ecx, eax
        mov eax, r15d
        test cl, cl
        je cmm_LBB8_32
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[picker+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[picker+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test bl, bl
        je cmm_LBB8_30
        push 1
        pop rax
        mov dword[picker+72], 1
        jmp cmm_LBB8_32
cmm_LBB8_1:
        mov eax, r15d
cmm_LBB8_32:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB8_30:
        mov eax, dword[picker+72]
        jmp cmm_LBB8_32
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB9_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB9_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB9_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB9_4
cmm_LBB9_6:
        pop rbp
        ret
cmm_LBB9_1:
        mov al, 1
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB10_1
        mov rdx, rcx
cmm_LBB10_5:
        sub rdx, 1
        jb cmm_LBB10_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB10_5
cmm_LBB10_1:
        xor edx, edx
cmm_LBB10_2:
        cmp rcx, rdx
        je cmm_LBB10_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB10_2
cmm_LBB10_7:
        pop rbp
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB11_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB11_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB12_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rbx, rax
        seta al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB12_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB13_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB13_1:
        ret
_ZL4joinPcPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [_ZL6folder]
cmm_LBB14_1:
        mov dl, byte[rax + rcx]
        test dl, dl
        je cmm_LBB14_3
        mov byte[rdi + rax], dl
        inc rax
        jmp cmm_LBB14_1
cmm_LBB14_3:
        cmp byte[rdi + rax - 1], 47
        je cmm_LBB14_5
        mov byte[rdi + rax], 47
        inc rax
cmm_LBB14_5:
        movsxd rcx, eax
        shl rax, 32
        add rcx, rdi
        xor edx, edx
        mov r8, 4294967296
cmm_LBB14_6:
        mov r9b, byte[rsi + rdx]
        test r9b, r9b
        je cmm_LBB14_8
        mov byte[rcx + rdx], r9b
        add rax, r8
        inc rdx
        jmp cmm_LBB14_6
cmm_LBB14_8:
        sar rax, 32
        mov byte[rdi + rax], 0
        pop rbp
        ret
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
        xor r8d, r8d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
_ZL13show_progressv:
        push rbp
        mov rbp, rsp
        call _Z11draw_windowv
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
        pop rbp
        ret
_ZL8downloadPKcS0_:
        xor eax, eax
        lea rcx, [_ZL7command]
cmm_LBB17_1:
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB17_2
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB17_1
cmm_LBB17_2:
        xor edx, edx
cmm_LBB17_3:
        mov dil, byte[rsi + rdx]
        test dil, dil
        je cmm_LBB17_5
        lea r8, [rax + rdx]
        mov byte[rcx + r8], dil
        inc rdx
        jmp cmm_LBB17_3
cmm_LBB17_5:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        add eax, edx
        mov byte[rax + rcx], 0
        lea rdx, [cmm_L_str_29]
        xor ebx, ebx
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jle cmm_LBB17_7
        and eax, 2147483647
        mov rdi, rax
        call WaitProcess
        test rax, rax
        sete bl
cmm_LBB17_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov r9, r8
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        pop rbp
        jmp cmm_call_at
cmm_L_str:
        db 75,111,108,105,98,114,105,79,83,54,52,32,79,110,108,105,110,101,32,85,112,100,97,116,101,114,0
cmm_L_str_1:
        db 79,110,108,105,110,101,32,85,112,100,97,116,101,114,0
cmm_L_str_2:
        db 68,111,119,110,108,111,97,100,32,116,104,101,32,108,97,116,101,115,116,32,54,52,45,98,105,116,32,86,101,110,116,111,121,32,105,109,97,103,101,32,97,110,100,32,118,101,114,105,102,121,0
cmm_L_str_3:
        db 105,116,115,32,83,72,65,45,50,53,54,32,99,104,101,99,107,115,117,109,46,32,84,104,101,32,114,117,110,110,105,110,103,32,115,121,115,116,101,109,32,105,115,32,107,101,112,116,46,0
cmm_L_str_4:
        db 67,104,111,111,115,101,32,97,32,119,114,105,116,97,98,108,101,32,100,105,115,107,32,119,105,116,104,32,101,110,111,117,103,104,32,102,114,101,101,32,115,112,97,99,101,46,32,72,84,84,80,83,32,117,115,101,115,32,116,104,101,32,87,101,98,86,105,101,119,32,112,114,111,120,121,46,0
cmm_L_str_5:
        db 78,111,32,102,111,108,100,101,114,32,115,101,108,101,99,116,101,100,0
cmm_L_str_6:
        db 70,111,108,100,101,114,46,46,46,0
cmm_L_str_7:
        db 69,120,105,116,0
cmm_L_str_8:
        db 68,111,119,110,108,111,97,100,0
cmm_L_str_9:
        db 67,104,101,99,107,32,108,111,99,97,108,0
cmm_L_str_10:
        db 70,111,108,100,101,114,32,99,104,111,111,115,101,114,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_11:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_12:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_13:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
cmm_L_str_14:
        db 83,101,108,101,99,116,32,97,32,119,114,105,116,97,98,108,101,32,100,101,115,116,105,110,97,116,105,111,110,32,102,111,108,100,101,114,32,102,105,114,115,116,46,0
cmm_L_str_15:
        db 75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,0
cmm_L_str_16:
        db 75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,46,112,97,114,116,0
cmm_L_str_17:
        db 75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,46,115,104,97,50,53,54,0
cmm_L_str_18:
        db 70,105,108,101,115,32,101,120,105,115,116,46,32,67,104,101,99,107,32,108,111,99,97,108,32,111,114,32,115,101,108,101,99,116,32,97,110,111,116,104,101,114,32,102,111,108,100,101,114,46,0
cmm_L_str_19:
        db 68,111,119,110,108,111,97,100,105,110,103,32,114,101,108,101,97,115,101,32,99,104,101,99,107,115,117,109,46,46,46,0
cmm_L_str_20:
        db 45,105,32,104,116,116,112,115,58,47,47,103,105,116,104,117,98,46,99,111,109,47,109,121,122,104,97,110,47,107,111,108,105,98,114,105,111,115,54,52,47,114,101,108,101,97,115,101,115,47,108,97,116,101,115,116,47,100,111,119,110,108,111,97,100,47,75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,46,115,104,97,50,53,54,124,0
cmm_L_str_21:
        db 67,97,110,110,111,116,32,100,111,119,110,108,111,97,100,32,99,104,101,99,107,115,117,109,46,32,67,104,101,99,107,32,112,114,111,120,121,32,97,110,100,32,114,101,108,101,97,115,101,46,0
cmm_L_str_22:
        db 68,111,119,110,108,111,97,100,105,110,103,32,86,101,110,116,111,121,32,105,109,97,103,101,46,46,46,0
cmm_L_str_23:
        db 45,105,32,104,116,116,112,115,58,47,47,103,105,116,104,117,98,46,99,111,109,47,109,121,122,104,97,110,47,107,111,108,105,98,114,105,111,115,54,52,47,114,101,108,101,97,115,101,115,47,108,97,116,101,115,116,47,100,111,119,110,108,111,97,100,47,75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,124,0
cmm_L_str_24:
        db 68,111,119,110,108,111,97,100,32,102,97,105,108,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,32,97,110,100,32,99,111,110,110,101,99,116,105,111,110,46,0
cmm_L_str_25:
        db 67,104,101,99,107,105,110,103,32,69,70,73,32,112,97,114,116,105,116,105,111,110,32,97,110,100,32,83,72,65,45,50,53,54,46,46,46,0
cmm_L_str_26:
        db 73,109,97,103,101,32,111,114,32,99,104,101,99,107,115,117,109,32,105,110,118,97,108,105,100,46,32,78,111,32,105,109,97,103,101,32,105,110,115,116,97,108,108,101,100,46,0
cmm_L_str_27:
        db 86,101,114,105,102,105,101,100,46,32,67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,46,112,97,114,116,32,102,105,108,101,46,0
cmm_L_str_28:
        db 67,104,101,99,107,115,117,109,32,109,97,116,99,104,101,100,46,32,66,111,111,116,32,75,111,108,105,98,114,105,79,83,54,52,46,105,109,103,32,118,105,97,32,86,101,110,116,111,121,46,0
cmm_L_str_29:
        db 47,80,82,79,71,82,65,77,83,47,68,76,46,66,73,78,0
cmm_L_str_30:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
cmm_L_str_31:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
align 16
cmm_initial:
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        picker = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq 0
        dq 0
        dq 0
        db 16 dup 0
        dq 0
        dq _ZL16open_dialog_path
        dq _Z11draw_windowv
        dd 0
        db 4 dup 0
        dq _ZL6folder
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
_ZL6folder:
        rb 4096
        align 4
_ZL8progress:
        rb 4
        align 8
_ZL6notice:
        rb 8
        align 1
_ZL8complete:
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
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 16
_ZL6target:
        rb 4096
        align 16
_ZL7partial:
        rb 4096
        align 16
_ZL8checksum:
        rb 4096
        align 16
_ZL7command:
        rb 4096
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
