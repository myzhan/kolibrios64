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
        lea r14, [_ZL11cmm_buttons]
        push 13
        pop r15
        push 1
        pop r13
        push 72
        pop r12
cmm_LBB0_1:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB0_2
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB0_5
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB0_5:
        movzx eax, byte[_ZL9cmm_count]
        lea rsi, [2*rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_54
        mov rbx, rax
        push 1
        pop rax
        test bl, 16
        jne cmm_LBB0_18
        bt ebx, 11
        jb cmm_LBB0_52
        test bl, 2
        je cmm_LBB0_16
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB0_10
cmm_LBB0_16:
        test bl, 1
        je cmm_LBB0_1
        call cmm_box_event
        shr rax, 32
        movzx ecx, al
        movzx eax, byte[_ZL16install_complete]
        or eax, 10
        cmp ecx, 28
        mov edx, 0
        cmovne eax, edx
        cmp ecx, 1
        je cmm_LBB0_53
cmm_LBB0_18:
        cmp eax, 1
        je cmm_LBB0_53
        cmp eax, 11
        je cmm_LBB0_53
        mov cl, byte[_ZL16install_complete]
        cmp eax, 10
        jne cmm_LBB0_1
        test cl, 1
        jne cmm_LBB0_1
        lea rdi, [cmm_L_str_13]
        call _ZL11file_existsIPKcEbT_
        lea rbx, [cmm_L_str_18]
        mov rcx, rbx
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_14]
        call _ZL11file_existsIPKcEbT_
        mov rcx, rbx
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_15]
        call _ZL11file_existsIPKcEbT_
        mov rcx, rbx
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_16]
        call _ZL11file_existsIPKcEbT_
        mov rcx, rbx
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_17]
        call _ZL11file_existsIPKcEbT_
        mov rcx, rbx
        test al, al
        je cmm_LBB0_51
        mov rdi, r15
        push 96
        pop rsi
        xor edx, edx
        lea rcx, [_ZL7taskbar]
        xor r8d, r8d
        call cmm_call
        mov rcx, rbx
        test rax, rax
        js cmm_LBB0_51
        cmp qword[_ZL7cmm_ini], 0
        push 10
        pop rbx
        jne cmm_LBB0_39
        mov rdi, rbx
        push 23
        pop rsi
        lea rdx, [cmm_L_str_31]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_54
        mov rbx, rax
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        lea rcx, [cmm_L_str_32]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_55
        mov qword[_ZL7cmm_ini+16], rax
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        lea rcx, [cmm_L_str_33]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_55
        mov qword[_ZL7cmm_ini+32], rax
        mov rdi, rbx
        lea rsi, [cmm_L_str_34]
        lea rdx, [_ZL7cmm_ini+24]
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB0_55
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        lea rcx, [cmm_L_str_35]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_55
        mov qword[_ZL7cmm_ini+48], rax
        mov rdi, rbx
        lea rsi, [cmm_L_str_36]
        lea rdx, [_ZL7cmm_ini+40]
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB0_55
        mov rdi, rbx
        lea rsi, [cmm_L_str_37]
        lea rdx, [_ZL7cmm_ini+72]
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB0_55
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        lea rcx, [cmm_L_str_38]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_55
        mov qword[_ZL7cmm_ini+56], rax
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        lea rcx, [cmm_L_str_39]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_55
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB0_39:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB0_42
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB0_54
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB0_42:
        xor edi, edi
        lea rsi, [cmm_L_str_19]
        lea rdx, [_ZL12app_settings]
        mov ecx, 834
        call _ZL11cmm_file_oplmmjm
        lea rcx, [cmm_L_str_24]
        test eax, eax
        jne cmm_LBB0_51
        xor edi, edi
        lea rsi, [cmm_L_str_20]
        lea rdx, [_ZL13dock_settings]
        mov ecx, 764
        call _ZL11cmm_file_oplmmjm
        lea rcx, [cmm_L_str_24]
        test eax, eax
        jne cmm_LBB0_51
        xor edi, edi
        lea rsi, [cmm_L_str_21]
        lea rdx, [_ZL13icon_settings]
        mov ecx, 1185
        call _ZL11cmm_file_oplmmjm
        lea rcx, [cmm_L_str_24]
        test eax, eax
        jne cmm_LBB0_51
        lea rdi, [cmm_L_str_17]
        lea rsi, [cmm_L_str_22]
        lea rdx, [cmm_L_str_23]
        xor ecx, ecx
        call qword[_ZL7cmm_ini+40]
        lea rcx, [cmm_L_str_24]
        test eax, eax
        je cmm_LBB0_46
cmm_LBB0_51:
        mov qword[_ZL6notice], rcx
        jmp cmm_LBB0_52
cmm_LBB0_2:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_52:
        call _ZL11draw_windowv
        jmp cmm_LBB0_1
cmm_LBB0_10:
        movsx ecx, ax
        sar eax, 16
        movzx edx, byte[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB0_11:
        test rdx, rdx
        je cmm_LBB0_16
        mov esi, ecx
        sub esi, dword[rdx + r14 - 20]
        cmp esi, dword[rdx + r14 - 12]
        jae cmm_LBB0_14
        mov esi, eax
        sub esi, dword[rdx + r14 - 16]
        cmp esi, dword[rdx + r14 - 8]
        jb cmm_LBB0_15
cmm_LBB0_14:
        add rdx, -20
        jmp cmm_LBB0_11
cmm_LBB0_15:
        movzx eax, word[rdx + r14 - 4]
        jmp cmm_LBB0_18
cmm_LBB0_46:
        or byte[_ZL7taskbar+4], 2
        mov rdi, r15
        push 96
        pop rsi
        mov rdx, r13
        lea rcx, [_ZL7taskbar]
        xor r8d, r8d
        call cmm_call
        lea rcx, [cmm_L_str_27]
        test rax, rax
        js cmm_LBB0_51
        lea rdi, [cmm_L_str_13]
        lea rsi, [cmm_L_str_25]
        call _ZL7restartPKcS0_
        lea rcx, [cmm_L_str_27]
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_14]
        lea rsi, [cmm_L_str_26]
        call _ZL7restartPKcS0_
        lea rcx, [cmm_L_str_27]
        test al, al
        je cmm_LBB0_51
        lea rdi, [cmm_L_str_15]
        lea rsi, [cmm_L_str_28]
        call _ZL7restartPKcS0_
        lea rcx, [cmm_L_str_29]
        test al, al
        je cmm_LBB0_51
        mov byte[_ZL16install_complete], 1
        lea rcx, [cmm_L_str_30]
        jmp cmm_LBB0_51
cmm_LBB0_53:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_54:
        call _ZL11ExitProcessv
cmm_LBB0_55:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _ZL11ExitProcessv
_ZL11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[cmm_frame_pixels], 119999
        jbe cmm_LBB1_22
        cmp dword[frame_w], 400
        jne cmm_LBB1_5
        cmp dword[frame_h], 300
        jne cmm_LBB1_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB1_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB1_7
cmm_LBB1_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 19661200
        mov ecx, 6553815
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_22
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 400
        mov dword[frame_h], 300
cmm_LBB1_7:
        lea rdx, [cmm_L_str]
        xor r12d, r12d
        push 13
        pop rdi
        push 35
        pop rsi
        push 10
        pop rcx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov ecx, 300
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        push 9
        pop r14
        push 8
        pop r15
cmm_LBB1_8:
        cmp r12, 7
        je cmm_LBB1_15
        lea rax, [_ZZL8DrawLogovE4rows.rel]
        movsxd rbx, dword[rax + 4*r12]
        add rbx, rax
        mov qword[rbp - 48], r12
        lea r12d, [r12 + 8*r12]
        add r12d, 28
        push 62
        pop rax
        mov r13d, eax
        jmp cmm_LBB1_10
cmm_LBB1_13:
        mov edi, r13d
        mov esi, r12d
        push 11
        pop rdx
        mov ecx, r14d
        mov r8d, 8311267
        call _ZL7DrawBariiiij
        lea edi, [r13 - 2]
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 15466636
        call _ZL7DrawBariiiij
cmm_LBB1_14:
        add r13d, 6
        inc rbx
cmm_LBB1_10:
        movzx eax, byte[rbx]
        cmp eax, 35
        je cmm_LBB1_13
        test eax, eax
        jne cmm_LBB1_14
        mov r12, qword[rbp - 48]
        inc r12
        jmp cmm_LBB1_8
cmm_LBB1_15:
        mov r14b, byte[_ZL16install_complete]
        test r14b, r14b
        jne cmm_LBB1_17
        lea r8, [cmm_L_str_1]
        push 26
        pop rbx
        push 124
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 2236962
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_2]
        mov edi, ebx
        mov esi, 149
        mov edx, 128
        mov ecx, 3355443
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_3]
        mov edi, ebx
        mov esi, 165
        mov edx, 128
        mov ecx, 3355443
        call _ZL9WriteTextiiijPKc
cmm_LBB1_17:
        mov r8, qword[_ZL6notice]
        test r8, r8
        je cmm_LBB1_19
        push 26
        pop rdi
        mov esi, 198
        mov edx, 144
        mov ecx, 2236962
        call _ZL9WriteTextiiijPKc
cmm_LBB1_19:
        movzx eax, r14b
        or eax, 10
        lea rcx, [cmm_L_str_4]
        lea rbx, [cmm_L_str_5]
        test r14b, r14b
        cmovne rbx, rcx
        mov byte[_ZL9cmm_count], 1
        mov rcx, 987842478225
        mov qword[_ZL11cmm_buttons], rcx
        mov rcx, 120259084398
        mov qword[_ZL11cmm_buttons+8], rcx
        mov dword[_ZL11cmm_buttons+16], eax
        push 110
        pop r15
        push 28
        pop rcx
        mov edi, 145
        mov esi, 230
        mov edx, r15d
        mov r8d, 37592
        call _ZL7DrawBariiiij
        push 1
        pop r14
        mov edi, 145
        mov esi, 230
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 26
        pop rcx
        mov edi, 145
        mov esi, 231
        mov edx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 27
        pop rcx
        mov edi, 254
        mov esi, 231
        mov edx, r14d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        push 109
        pop rdx
        mov edi, 145
        mov esi, 257
        mov ecx, r14d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        xor eax, eax
        push 118
        pop rdi
cmm_LBB1_20:
        mov ecx, eax
        inc eax
        add edi, -8
        cmp byte[rbx + rcx], 0
        jne cmm_LBB1_20
        sar edi, 1
        lea r14d, [rdi + 146]
        add edi, 147
        mov esi, 239
        mov edx, 144
        mov ecx, 33730
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r14d
        mov esi, 238
        mov edx, 144
        mov ecx, 16777215
        mov r8, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB1_22:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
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
        jne cmm_LBB3_43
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
cmm_LBB3_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB3_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB3_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB3_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB3_44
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
cmm_LBB3_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB3_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB3_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB3_11:
        inc ebx
        jmp cmm_LBB3_7
cmm_LBB3_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB3_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB3_14:
        cmp edi, 1
        jg cmm_LBB3_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB3_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB3_42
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
cmm_LBB3_18:
        cmp r13d, 1
        jg cmm_LBB3_42
        cmp ebx, 7
        ja cmm_LBB3_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB3_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB3_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB3_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB3_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB3_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB3_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB3_34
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
        jne cmm_LBB3_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB3_34
cmm_LBB3_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB3_34
cmm_LBB3_26:
        test dword[rbp - 132], eax
        jne cmm_LBB3_27
        jmp cmm_LBB3_34
cmm_LBB3_24:
        test dword[rbp - 52], ecx
        je cmm_LBB3_25
cmm_LBB3_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB3_18
cmm_LBB3_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB3_26
        jmp cmm_LBB3_34
cmm_LBB3_32:
        mov bl, cl
        inc ebx
cmm_LBB3_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB3_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB3_27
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
cmm_LBB3_37:
        sub ebx, 1
        jb cmm_LBB3_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB3_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB3_41:
        inc r15d
        dec r14d
        jmp cmm_LBB3_37
cmm_LBB3_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB3_35
cmm_LBB3_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB3_14
cmm_LBB3_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB3_5
cmm_LBB3_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB3_2
cmm_LBB3_43:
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
        jle cmm_LBB4_4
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
cmm_LBB4_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB4_6
        jmp cmm_LBB4_3
cmm_LBB4_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB4_6:
        cmp r11, rdx
        jl cmm_LBB4_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB4_2
cmm_LBB4_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB4_4:
        ret
_ZL11file_existsIPKcEbT_:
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
_ZL7restartPKcS0_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, rsi
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jle cmm_LBB7_2
        and eax, 2147483647
        mov rdi, rax
        call WaitProcess
        test rax, rax
        sete bl
cmm_LBB7_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB8_2
        mov qword[rbx], rax
cmm_LBB8_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 75,111,108,105,98,114,105,78,49,48,0
cmm_L_str_1:
        db 73,110,115,116,97,108,108,32,116,104,101,32,75,111,108,105,98,114,105,78,101,120,116,32,100,101,115,107,116,111,112,32,116,104,101,109,101,63,0
cmm_L_str_2:
        db 82,101,112,108,97,99,101,115,32,105,99,111,110,115,44,32,68,111,99,107,121,32,97,110,100,32,65,112,112,80,108,117,115,32,115,101,116,116,105,110,103,115,44,0
cmm_L_str_3:
        db 109,111,118,101,115,32,116,104,101,32,116,97,115,107,98,97,114,32,97,110,100,32,99,104,97,110,103,101,115,32,116,104,101,32,119,97,108,108,112,97,112,101,114,46,0
cmm_L_str_4:
        db 69,120,105,116,0
cmm_L_str_5:
        db 73,110,115,116,97,108,108,0
        align 4
_ZZL8DrawLogovE4rows.rel:
        dd cmm_L_str_6-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_7-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_8-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_9-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_10-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_11-_ZZL8DrawLogovE4rows.rel
        dd cmm_L_str_12-_ZZL8DrawLogovE4rows.rel
cmm_L_str_6:
        db 35,35,35,35,32,32,32,35,35,35,32,35,35,35,35,35,35,35,35,35,35,32,35,35,35,35,32,32,32,35,35,35,35,32,35,35,35,35,35,35,35,35,35,35,35,0
cmm_L_str_7:
        db 32,35,35,35,35,32,32,35,35,32,32,35,35,35,32,32,32,32,32,32,32,32,32,35,35,35,32,35,35,35,32,32,32,35,35,32,32,35,35,35,32,32,35,35,0
cmm_L_str_8:
        db 32,35,35,35,35,35,32,35,35,32,32,35,35,35,32,32,32,32,32,32,32,32,32,32,35,35,35,35,35,32,32,32,32,32,32,32,32,35,35,35,0
cmm_L_str_9:
        db 32,35,35,32,35,35,35,35,35,32,32,35,35,35,35,35,35,35,32,32,32,32,32,32,32,35,35,35,32,32,32,32,32,32,32,32,32,35,35,35,0
cmm_L_str_10:
        db 32,35,35,32,32,35,35,35,35,32,32,35,35,35,32,32,32,32,32,32,32,32,32,32,35,35,35,35,35,32,32,32,32,32,32,32,32,35,35,35,0
cmm_L_str_11:
        db 32,35,35,32,32,32,35,35,35,32,32,35,35,35,32,32,32,32,32,32,32,32,32,35,35,35,32,35,35,35,32,32,32,32,32,32,32,35,35,35,0
cmm_L_str_12:
        db 35,35,35,32,32,32,32,35,35,32,32,35,35,35,35,35,35,35,35,35,35,32,35,35,35,35,32,32,32,35,35,35,35,32,32,32,35,35,35,35,35,0
cmm_L_str_13:
        db 47,83,89,83,47,64,73,67,79,78,0
cmm_L_str_14:
        db 47,83,89,83,47,64,68,79,67,75,89,0
cmm_L_str_15:
        db 47,83,89,83,47,77,69,68,73,65,47,75,73,86,0
cmm_L_str_16:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,87,65,76,76,80,65,80,69,82,83,47,70,114,101,101,32,89,111,117,114,115,101,108,102,46,106,112,103,0
cmm_L_str_17:
        db 47,83,69,84,84,73,78,71,83,47,84,65,83,75,66,65,82,46,73,78,73,0
cmm_L_str_18:
        db 84,104,101,109,101,32,114,101,115,111,117,114,99,101,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_19:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,95,80,76,85,83,46,73,78,73,0
        align 16
_ZL12app_settings:
        db 91,67,111,110,102,105,103,93,10,119,105,110,95,119,105,100,116,104,61,54,48,48,10,99,101,108,108,95,119,61,55,51,10,99,101,108,108,95,104,61,55,49,10,116,105,116,108,101,61,75,111,108,105,98,114,105,79,83,32,65,100,100,105,116,105,111,110,97,108,32,83,111,102,116,119,97,114,101,10,10,91,77,101,100,105,97,93,10,69,97,115,121,83,104,111,116,61,47,80,82,79,71,82,65,77,83,47,69,65,83,89,83,72,79,84,46,66,73,78,44,54,50,10,77,105,100,65,109,112,61,47,80,82,79,71,82,65,77,83,47,77,73,68,65,77,80,46,66,73,78,44,55,52,10,10,10,91,51,68,32,84,111,111,108,115,32,97,110,100,32,68,101,109,111,115,93,10,73,110,102,111,51,68,115,80,114,111,61,47,80,82,79,71,82,65,77,83,47,73,78,70,79,51,68,83,46,66,73,78,44,55,53,10,73,110,102,111,51,68,115,85,115,101,114,61,47,80,82,79,71,82,65,77,83,47,73,78,70,79,51,68,83,95,85,46,66,73,78,44,55,53,10,86,111,120,101,108,69,100,105,116,111,114,61,47,80,82,79,71,82,65,77,83,47,86,79,88,95,67,82,69,65,84,79,82,46,66,73,78,44,51,48,10,51,100,115,72,101,97,114,116,61,47,80,82,79,71,82,65,77,83,47,51,68,83,72,69,65,82,84,46,66,73,78,44,55,56,10,67,117,98,101,108,105,110,101,61,47,80,82,79,71,82,65,77,83,47,67,85,66,69,76,73,78,69,46,66,73,78,44,55,56,10,77,50,86,105,101,119,61,47,80,82,79,71,82,65,77,83,47,77,68,50,86,73,69,87,46,66,73,78,44,55,56,10,71,108,111,98,101,61,47,80,82,79,71,82,65,77,83,47,84,69,88,84,85,82,69,83,49,46,66,73,78,44,55,56,10,10,91,77,105,115,99,93,10,75,70,77,61,47,80,82,79,71,82,65,77,83,47,75,70,77,46,66,73,78,44,51,10,102,78,97,118,61,47,80,82,79,71,82,65,77,83,47,70,78,65,86,46,66,73,78,44,57,51,10,10,67,110,99,69,100,105,116,111,114,61,47,80,82,79,71,82,65,77,83,47,67,78,67,95,69,68,73,84,79,82,46,66,73,78,44,49,53,10,76,105,102,101,61,47,80,82,79,71,82,65,77,83,47,76,73,70,69,50,46,66,73,78,44,49,51,10,67,97,108,99,43,61,47,80,82,79,71,82,65,77,83,47,67,65,76,67,80,76,85,83,46,66,73,78,44,52,10,84,105,110,121,66,97,115,105,99,61,47,80,82,79,71,82,65,77,83,47,84,73,78,89,66,65,83,73,67,46,66,73,78,44,57,49,10,84,97,98,108,101,61,47,80,82,79,71,82,65,77,83,47,84,65,66,76,69,46,66,73,78,44,50,56,10,70,116,112,67,108,105,101,110,116,61,47,80,82,79,71,82,65,77,83,47,70,84,80,67,46,66,73,78,44,57,48,10,86,110,99,86,105,101,119,101,114,61,47,80,82,79,71,82,65,77,83,47,86,78,67,67,46,66,73,78,44,55,55,10,84,105,109,101,114,61,47,80,82,79,71,82,65,77,83,47,84,73,77,69,82,46,66,73,78,44,49,49,57,10,73,82,67,61,47,80,82,79,71,82,65,77,83,47,73,82,67,67,46,66,73,78,44,50,57,10,85,78,90,61,47,80,82,79,71,82,65,77,83,47,85,78,90,46,66,73,78,44,56,57,10,65,83,67,73,73,32,86,105,101,119,61,47,80,82,79,71,82,65,77,83,47,65,83,67,73,73,86,74,85,46,66,73,78,44,49,49,56,10
cmm_L_str_20:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,68,79,67,75,89,46,73,78,73,0
        align 16
_ZL13dock_settings:
        db 91,64,93,10,108,111,99,97,116,105,111,110,61,51,10,102,115,105,122,101,61,48,10,97,115,104,111,119,61,49,10,10,91,65,112,112,80,108,117,115,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,65,80,80,80,76,85,83,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,50,55,10,10,36,61,49,10,10,91,75,70,65,82,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,75,70,65,82,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,49,54,10,10,91,80,105,120,105,101,50,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,80,73,88,73,69,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,54,53,10,10,91,73,99,111,110,69,100,105,116,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,73,67,79,78,69,68,73,84,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,57,56,10,10,91,67,97,108,99,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,67,65,76,67,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,52,10,10,91,78,111,116,101,115,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,78,79,84,69,83,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,49,49,55,10,10,91,68,105,99,116,105,111,110,97,114,121,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,68,73,67,84,89,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,55,57,10,10,91,70,66,50,82,101,97,100,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,70,66,50,82,69,65,68,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,52,52,10,10,91,65,110,105,109,97,103,101,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,65,78,73,77,65,71,69,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,49,53,10,10,91,82,68,83,97,118,101,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,82,68,83,65,86,69,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,49,55,10,10,36,61,49,10,10,91,86,111,108,117,109,101,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,86,79,76,85,77,69,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,54,52,10,10,91,78,101,116,83,116,97,116,117,115,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,78,69,84,83,84,65,84,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,51,51,10,10,91,83,121,115,77,111,110,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,83,89,83,77,79,78,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,53,55,10,10,91,83,121,115,80,97,110,101,108,93,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,83,89,83,80,65,78,69,76,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,110,61,54,10
cmm_L_str_21:
        db 47,83,69,84,84,73,78,71,83,47,73,67,79,78,46,73,78,73,0
        align 16
_ZL13icon_settings:
        db 91,114,98,109,101,110,117,93,10,80,114,111,99,101,115,115,101,115,61,99,112,117,10,84,104,101,109,101,32,115,101,116,116,105,110,103,115,61,115,107,105,110,99,102,103,10,66,97,99,107,103,114,111,117,110,100,61,47,115,121,115,47,109,101,100,105,97,47,112,97,108,105,116,114,97,10,83,121,115,116,101,109,32,112,97,110,101,108,61,115,121,115,112,97,110,101,108,10,91,48,49,93,10,110,97,109,101,61,70,73,76,69,83,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,55,10,120,61,52,10,121,61,50,49,10,91,48,50,93,10,110,97,109,101,61,70,80,76,65,89,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,70,80,76,65,89,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,57,54,10,120,61,54,53,10,121,61,50,49,10,91,48,51,93,10,110,97,109,101,61,71,65,77,69,83,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,83,89,83,80,65,78,69,76,46,66,73,78,10,112,97,114,97,109,61,47,115,101,116,116,105,110,103,115,47,103,97,109,101,115,46,105,110,105,10,105,99,111,61,51,53,10,120,61,49,50,53,10,121,61,50,49,10,91,48,52,93,10,110,97,109,101,61,84,73,78,89,80,65,68,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,57,10,120,61,52,10,121,61,57,54,10,91,48,53,93,10,110,97,109,101,61,122,83,69,65,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,90,83,69,65,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,52,54,10,120,61,54,53,10,121,61,57,54,10,91,48,54,93,10,110,97,109,101,61,87,69,66,86,73,69,87,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,51,49,10,120,61,49,50,53,10,121,61,57,54,10,10,59,32,61,61,61,61,61,61,61,61,61,10,59,32,82,73,71,72,84,32,84,79,80,10,59,32,61,61,61,61,61,61,61,61,61,10,10,91,49,48,93,10,110,97,109,101,61,68,69,66,85,71,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,77,84,68,66,71,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,51,57,10,120,61,45,50,48,52,10,121,61,50,49,10,91,49,49,93,10,110,97,109,101,61,66,79,65,82,68,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,66,79,65,82,68,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,49,57,10,120,61,45,49,52,48,10,121,61,50,49,10,91,49,50,93,10,110,97,109,101,61,75,80,65,67,75,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,75,80,65,67,75,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,57,57,10,120,61,45,55,55,10,121,61,50,49,10,91,49,51,93,10,110,97,109,101,61,68,73,70,70,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,68,73,70,70,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,56,52,10,120,61,45,50,48,51,10,121,61,57,54,10,91,49,52,93,10,110,97,109,101,61,70,65,83,77,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,70,65,83,77,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,49,48,10,120,61,45,49,52,49,10,121,61,57,54,10,91,49,53,93,10,110,97,109,101,61,68,79,67,80,65,67,75,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,10,112,97,114,97,109,61,47,107,111,108,105,98,114,105,111,115,47,114,101,115,47,103,117,105,100,101,47,103,117,105,100,101,46,104,116,109,10,105,99,111,61,56,10,120,61,45,55,54,10,121,61,57,54,10,91,49,54,93,10,110,97,109,101,61,83,72,69,76,76,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,83,72,69,76,76,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,49,10,120,61,45,50,48,51,10,121,61,49,54,54,10,91,49,55,93,10,110,97,109,101,61,72,69,88,69,68,73,84,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,50,50,10,120,61,45,49,52,49,10,121,61,49,54,54,10,91,49,56,93,10,110,97,109,101,61,67,69,68,73,84,10,112,97,116,104,61,47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,10,112,97,114,97,109,61,10,105,99,111,61,53,56,10,120,61,45,55,52,10,121,61,49,54,54,10
cmm_L_str_22:
        db 70,108,97,103,115,0
cmm_L_str_23:
        db 65,116,116,97,99,104,109,101,110,116,0
cmm_L_str_24:
        db 83,111,109,101,32,115,101,116,116,105,110,103,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,115,97,118,101,100,46,0
cmm_L_str_25:
        db 105,110,105,0
cmm_L_str_26:
        db 1 dup 0
cmm_L_str_27:
        db 83,101,116,116,105,110,103,115,32,115,97,118,101,100,46,32,68,101,115,107,116,111,112,32,114,101,108,111,97,100,32,102,97,105,108,101,100,46,0
cmm_L_str_28:
        db 92,115,32,47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,87,65,76,76,80,65,80,69,82,83,47,70,114,101,101,32,89,111,117,114,115,101,108,102,46,106,112,103,0
cmm_L_str_29:
        db 76,97,121,111,117,116,32,97,112,112,108,105,101,100,46,32,87,97,108,108,112,97,112,101,114,32,102,97,105,108,101,100,46,0
cmm_L_str_30:
        db 73,110,115,116,97,108,108,32,99,111,109,112,108,101,116,101,0
cmm_L_str_31:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_32:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_33:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_34:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_35:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_36:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_37:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_38:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_39:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 1
_ZL16install_complete:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL9cmm_count:
        rb 1
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 8
_ZL6notice:
        rb 8
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 16
_ZL7taskbar:
        rb 24
        align 8
_ZL7cmm_ini:
        rb 80
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
