; Generated native x86-64 assembly.
_Z15DrawLoginScreenv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [cmm_L_str_1]
        lea rdi, [cmm_L_str_2]
        cmp byte[_ZL13liza_settings], 0
        cmovne rdi, rax
        call _ZL19DefineAndDrawWindowiiiiijPKci
        cmp byte[_ZL13liza_settings], 1
        jne cmm_LBB0_5
        lea r8, [cmm_L_str_3]
        push 25
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 1654624
        call _ZL9WriteTextiiijPKc
        push 60
        pop rsi
        push 24
        pop rcx
        push 18
        pop r8
        mov edi, ebx
        mov edx, 230
        call _ZL18DefineHiddenButtoniiiij
        cmp dword[automatic], 0
        lea rax, [cmm_L_str_5]
        lea r8, [cmm_L_str_4]
        cmove r8, rax
        push 64
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_6]
        push 65
        pop rbx
        mov edi, ebx
        mov esi, 128
        mov edx, 144
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_7]
        mov edi, ebx
        mov esi, 163
        mov edx, 144
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        mov eax, dword[automatic]
        test eax, eax
        jne cmm_LBB0_4
        mov ecx, dword[_ZL9liza_host+56]
        mov edx, dword[_ZL9liza_port+56]
        mov esi, edx
        or esi, ecx
        test sil, 2
        jne cmm_LBB0_4
        mov esi, -263
        and ecx, esi
        and edx, esi
        mov dword[_ZL9liza_port+56], edx
        or ecx, 2
        mov dword[_ZL9liza_host+56], ecx
cmm_LBB0_4:
        xor esi, esi
        test eax, eax
        setne sil
        lea rdi, [_ZL9liza_host]
        call _ZL9LizaFieldRN9NativeBox8edit_boxEb
        xor esi, esi
        cmp dword[automatic], 0
        setne sil
        lea rdi, [_ZL9liza_port]
        call _ZL9LizaFieldRN9NativeBox8edit_boxEb
        push 1
        pop rcx
        xor edi, edi
        mov esi, 400
        mov edx, 600
        mov r8d, 13290186
        call _ZL7DrawBariiiij
        lea rax, [cmm_L_str_8]
        mov qword[rsp], rax
        push 70
        pop rdx
        push 25
        pop rcx
        push 19
        pop r8
        mov edi, 521
        mov esi, 408
        mov r9d, 2390188
        call _ZL14DrawCaptButtoniiiijjjPKc
        jmp cmm_LBB0_13
cmm_LBB0_5:
        lea r8, [cmm_L_str_9]
        mov edi, 190
        mov esi, 142
        mov edx, 128
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_10]
        mov edi, 190
        mov esi, 190
        mov edx, 128
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
        mov eax, dword[busy]
        test eax, eax
        jne cmm_LBB0_8
        mov ecx, dword[_ZL10liza_email+56]
        mov edx, dword[_ZL13liza_password+56]
        mov esi, edx
        or esi, ecx
        test sil, 2
        jne cmm_LBB0_8
        mov esi, -263
        and ecx, esi
        and edx, esi
        mov dword[_ZL13liza_password+56], edx
        or ecx, 2
        mov dword[_ZL10liza_email+56], ecx
cmm_LBB0_8:
        xor esi, esi
        test eax, eax
        setne sil
        lea rdi, [_ZL10liza_email]
        call _ZL9LizaFieldRN9NativeBox8edit_boxEb
        xor esi, esi
        cmp dword[busy], 0
        setne sil
        lea rdi, [_ZL13liza_password]
        call _ZL9LizaFieldRN9NativeBox8edit_boxEb
        cmp dword[busy], 0
        je cmm_LBB0_10
        lea rax, [cmm_L_str_12]
        jmp cmm_LBB0_11
cmm_LBB0_10:
        lea rax, [cmm_L_str_11]
        mov qword[rsp], rax
        push 100
        pop rdx
        push 26
        pop rcx
        push 11
        pop r8
        mov edi, 190
        mov esi, 245
        mov r9d, 5467008
        call _ZL14DrawCaptButtoniiiijjjPKc
        cmp dword[busy], 0
        lea rcx, [cmm_L_str_13]
        lea rax, [cmm_L_str_12]
        cmove rax, rcx
cmm_LBB0_11:
        mov qword[rsp], rax
        push 100
        pop rdx
        push 26
        pop rcx
        push 12
        pop r8
        mov edi, 310
        mov esi, 245
        mov r9d, 2390188
        call _ZL14DrawCaptButtoniiiijjjPKc
        mov r8, qword[status_text]
        test r8, r8
        je cmm_LBB0_13
        push 10
        pop rdi
        mov esi, 418
        mov edx, 128
        mov ecx, 2105376
        call _ZL9WriteTextiiijPKc
cmm_LBB0_13:
        lea r8, [cmm_L_str_14]
        push 25
        pop rdi
        mov esi, 355
        mov edx, 144
        mov ecx, 9583382
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL19DefineAndDrawWindowiiiiijPKci:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[cmm_frame_pixels], 263999
        jbe cmm_LBB1_10
        mov rbx, rdi
        cmp dword[frame_w], 600
        jne cmm_LBB1_5
        cmp dword[frame_h], 440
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
        mov edx, 28836440
        mov ecx, 9175252
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_10
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 600
        mov dword[frame_h], 440
cmm_LBB1_7:
        push -1
        pop rcx
cmm_LBB1_8:
        cmp byte[rbx + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB1_8
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 600
        mov ecx, 440
        mov r8d, 16053750
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB1_10:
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
        jne cmm_LBB2_43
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
cmm_LBB2_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB2_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB2_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB2_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB2_44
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
cmm_LBB2_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB2_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB2_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB2_11:
        inc ebx
        jmp cmm_LBB2_7
cmm_LBB2_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB2_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB2_14:
        cmp edi, 1
        jg cmm_LBB2_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB2_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB2_42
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
cmm_LBB2_18:
        cmp r13d, 1
        jg cmm_LBB2_42
        cmp ebx, 7
        ja cmm_LBB2_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB2_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB2_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB2_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB2_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB2_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB2_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB2_34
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
        jne cmm_LBB2_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB2_34
cmm_LBB2_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB2_34
cmm_LBB2_26:
        test dword[rbp - 132], eax
        jne cmm_LBB2_27
        jmp cmm_LBB2_34
cmm_LBB2_24:
        test dword[rbp - 52], ecx
        je cmm_LBB2_25
cmm_LBB2_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB2_18
cmm_LBB2_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB2_26
        jmp cmm_LBB2_34
cmm_LBB2_32:
        mov bl, cl
        inc ebx
cmm_LBB2_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB2_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB2_27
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
cmm_LBB2_37:
        sub ebx, 1
        jb cmm_LBB2_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB2_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB2_41:
        inc r15d
        dec r14d
        jmp cmm_LBB2_37
cmm_LBB2_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB2_35
cmm_LBB2_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB2_14
cmm_LBB2_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB2_5
cmm_LBB2_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB2_2
cmm_LBB2_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL18DefineHiddenButtoniiiij:
        push rbp
        mov rbp, rsp
        or r8d, 1073741824
        xor r9d, r9d
        pop rbp
        jmp _ZL12DefineButtoniiiijj
_ZL9LizaFieldRN9NativeBox8edit_boxEb:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 56]
        mov ecx, eax
        and ecx, -2049
        and eax, -2311
        or eax, 2048
        test esi, esi
        cmove eax, ecx
        mov dword[rdi + 56], eax
        mov eax, dword[rdi + 32]
        mov rcx, qword[rdi + 40]
        xor edx, edx
cmm_LBB4_1:
        mov dword[rbx + 60], edx
        cmp rax, rdx
        je cmm_LBB4_4
        lea rdi, [rdx + 1]
        cmp byte[rcx + rdx], 0
        mov rdx, rdi
        jne cmm_LBB4_1
        dec edi
        mov eax, edi
cmm_LBB4_4:
        cmp dword[rbx + 64], eax
        jbe cmm_LBB4_6
        mov dword[rbx + 64], eax
cmm_LBB4_6:
        test sil, sil
        mov eax, 15067371
        mov ecx, 16777215
        cmovne ecx, eax
        mov dword[rbx + 12], ecx
        mov rdi, rbx
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+8]
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp rcx
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB5_4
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
cmm_LBB5_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB5_6
        jmp cmm_LBB5_3
cmm_LBB5_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB5_6:
        cmp r11, rdx
        jl cmm_LBB5_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB5_2
cmm_LBB5_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB5_4:
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov r14d, ecx
        mov r13d, edx
        mov r12d, edi
        mov r15, qword[rbp + 16]
        mov qword[rbp - 48], rsi
        call _ZL12DefineButtoniiiijj
        mov qword[rbp - 56], r15
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB6_1:
        cmp ecx, 24
        jae cmm_LBB6_3
        mov eax, ebx
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB6_1
cmm_LBB6_3:
        shr r14d, 1
        mov r9, qword[rbp - 48]
        lea ebx, [r9 + r14]
        add ebx, -6
        shl esi, 3
        sub r13d, esi
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        lea r13d, [r12 + rax]
        inc r13d
        lea edi, [r12 + rax + 2]
        lea esi, [r9 + r14 - 5]
        mov edx, 144
        mov ecx, r8d
        mov r14, qword[rbp - 56]
        mov r8, r14
        call _ZL9WriteTextiiijPKc
        mov edi, r13d
        mov esi, ebx
        mov edx, 144
        mov ecx, 16777215
        mov r8, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z10LoginEventi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15b, byte[_ZL13liza_settings]
        lea rax, [_ZL9liza_host]
        lea r13, [_ZL10liza_email]
        test r15b, r15b
        mov r14, r13
        cmovne r14, rax
        lea rax, [_ZL9liza_port]
        lea r12, [_ZL13liza_password]
        mov rdx, r12
        cmovne rdx, rax
        mov eax, dword[busy]
        test eax, eax
        je cmm_LBB7_2
        xor ebx, ebx
        jmp cmm_LBB7_3
cmm_LBB7_2:
        cmp dword[automatic], 0
        sete cl
        mov ebx, r15d
        xor bl, 1
        or bl, cl
cmm_LBB7_3:
        cmp edi, 2
        je cmm_LBB7_16
        cmp edi, 3
        jne cmm_LBB7_79
        movzx ecx, word[_ZL8cmm_last]
        cmp cx, 1
        je cmm_LBB7_85
        test r15b, r15b
        je cmm_LBB7_10
        cmp cx, 19
        je cmm_LBB7_25
        movzx eax, cx
        cmp eax, 18
        je cmm_LBB7_9
        jmp cmm_LBB7_84
cmm_LBB7_16:
        mov qword[rbp - 48], rdx
        call _ZL6GetKeyv
        mov eax, dword[_ZL12key_scancode]
        test al, al
        js cmm_LBB7_84
        cmp eax, 28
        je cmm_LBB7_24
        cmp eax, 1
        je cmm_LBB7_85
        cmp eax, 57
        lea rsi, [_ZL9liza_port]
        jne cmm_LBB7_21
        test byte[_ZL13liza_settings], 1
        je cmm_LBB7_21
cmm_LBB7_9:
        xor eax, eax
        cmp dword[automatic], 0
        sete al
        mov dword[automatic], eax
        jmp cmm_LBB7_84
cmm_LBB7_79:
        cmp edi, 6
        sete al
        and al, bl
        cmp al, 1
        jne cmm_LBB7_84
        mov r12, rdx
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        jne cmm_LBB7_82
        mov eax, dword[_ZL9liza_port+56]
        mov ecx, dword[_ZL13liza_password+56]
        or eax, dword[_ZL9liza_host+56]
        or ecx, dword[_ZL10liza_email+56]
        test r15b, r15b
        cmovne ecx, eax
        bt ecx, 8
        jae cmm_LBB7_84
cmm_LBB7_82:
        mov rdi, r14
        call _ZL14edit_box_mousem
        mov rdi, r12
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL14edit_box_mousem
cmm_LBB7_10:
        cmp cx, 11
        setne dl
        test eax, eax
        setne sil
        or sil, dl
        je cmm_LBB7_11
        cmp cx, 12
        jne cmm_LBB7_84
        test eax, eax
        je cmm_LBB7_15
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10Disconnectv
cmm_LBB7_24:
        cmp byte[_ZL13liza_settings], 1
        jne cmm_LBB7_26
cmm_LBB7_25:
        mov byte[_ZL13liza_settings], 0
        jmp cmm_LBB7_84
cmm_LBB7_11:
        mov byte[_ZL13liza_settings], 1
        cmp dword[automatic], 0
        jne cmm_LBB7_84
        mov eax, -263
        and dword[_ZL9liza_port+56], eax
        mov ecx, dword[_ZL9liza_host+56]
        and ecx, eax
        or ecx, 2
        mov dword[_ZL9liza_host+56], ecx
        jmp cmm_LBB7_84
cmm_LBB7_21:
        cmp eax, 15
        setne cl
        mov edx, ebx
        xor dl, 1
        or dl, cl
        jne cmm_LBB7_27
        lea rax, [_ZL9liza_host+56]
        lea rcx, [_ZL10liza_email+56]
        test r15b, r15b
        cmovne rcx, rax
        mov edx, dword[rcx]
        lea rax, [_ZL9liza_host]
        cmovne r13, rax
        cmovne r12, rsi
        mov eax, -263
        mov ecx, edx
        and ecx, eax
        mov dword[r13 + 56], ecx
        and eax, dword[r12 + 56]
        mov dword[r12 + 56], eax
        test dl, 2
        jne cmm_LBB7_23
        or ecx, 2
        mov dword[r13 + 56], ecx
        jmp cmm_LBB7_84
cmm_LBB7_26:
        cmp dword[busy], 0
        jne cmm_LBB7_84
cmm_LBB7_15:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10StartLoginv
cmm_LBB7_27:
        test bl, bl
        je cmm_LBB7_84
        test r15b, r15b
        lea rcx, [_ZL9liza_port]
        cmovne r12, rcx
        test byte[r12 + 56], 2
        mov rcx, qword[rbp - 48]
        cmove rcx, r14
        mov qword[rbp - 48], rcx
        test byte[rcx + 56], 1
        jne cmm_LBB7_29
cmm_LBB7_31:
        mov ebx, dword[_ZL11key_editbox]
        mov r15d, ebx
        shr r15d, 16
        mov r12d, ebx
        shr r12d, 8
        mov r14d, r12d
        and r14d, 255
        je cmm_LBB7_32
        xor r13d, r13d
        xor edi, edi
        mov esi, r15d
        call _ZL17cmm_key_characterhh
        cmp al, r12b
        cmove r14d, r13d
        jmp cmm_LBB7_34
cmm_LBB7_23:
        or eax, 2
        mov dword[r12 + 56], eax
cmm_LBB7_84:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB7_29:
        add eax, -45
        cmp eax, 1
        ja cmm_LBB7_31
        mov rax, 4398046511104
        and rax, qword[_ZL7cmm_key]
        je cmm_LBB7_31
        jmp cmm_LBB7_84
cmm_LBB7_32:
        xor r14d, r14d
cmm_LBB7_34:
        mov r12, qword[rbp - 48]
        mov rdi, r12
        call _ZL11edit_canvasm
        mov rdi, r12
        mov rcx, qword[_ZL7cmm_key]
        mov rsi, rcx
        shr rsi, 40
        mov r9d, dword[r12 + 56]
        mov r12d, r9d
        and r12d, 65536
        shr ecx, 8
        and ecx, 2097151
        cmove ecx, r14d
        cmp ebx, dword[_ZL11key_editbox]
        cmovne ecx, r14d
        test r12d, r12d
        cmove ecx, r14d
        mov r14, rax
        mov eax, esi
        and eax, 12
        cmp eax, 4
        jne cmm_LBB7_78
        mov rdx, qword[rdi + 40]
        test rdx, rdx
        setne al
        mov r8d, r9d
        and r8d, 2050
        cmp r8d, 2
        sete r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB7_78
        lea eax, [r15 - 45]
        cmp eax, 1
        ja cmm_LBB7_45
        test r9b, 4
        je cmm_LBB7_84
        mov rcx, qword[rbp - 48]
        mov eax, dword[rcx + 64]
        movzx ecx, word[rcx + 76]
        cmp eax, ecx
        je cmm_LBB7_84
        mov rsi, qword[rbp - 48]
        mov esi, dword[rsi + 60]
        cmp esi, ecx
        jb cmm_LBB7_84
        cmp eax, esi
        ja cmm_LBB7_84
        mov rdi, qword[rbp - 48]
        cmp esi, dword[rdi + 32]
        ja cmm_LBB7_84
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r12d, 16
        xor r12, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r12
        call cmm_call
        cmp r15d, 45
        jne cmm_LBB7_84
        test rax, rax
        jne cmm_LBB7_84
        mov rax, qword[_ZL7cmm_box+24]
        mov rdi, qword[rbp - 48]
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB7_45:
        cmp r15d, 47
        jne cmm_LBB7_78
        lea rdi, [rbp - 80]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB7_84
        mov r15, rax
        sub r15d, 1
        jb cmm_LBB7_84
        mov rcx, qword[rbp - 80]
        lea r8, [rbp - 72]
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB7_84
        cmp r13, 196605
        ja cmm_LBB7_84
        mov eax, dword[rbp - 72]
        and eax, -5
        jne cmm_LBB7_84
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 56], rax
        test rax, rax
        je cmm_LBB7_84
        mov rsi, qword[rbp - 56]
        add rsi, 12
        mov rcx, qword[rbp - 80]
        lea r8, [rbp - 72]
        mov edi, r15d
        mov qword[rbp - 64], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB7_53
        lea eax, [r13 + 12]
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        je cmm_LBB7_57
        cmp ecx, 4
        jne cmm_LBB7_58
        push 1
        pop rax
        jmp cmm_LBB7_59
cmm_LBB7_78:
        movzx r8d, sil
        mov rax, qword[_ZL7cmm_box+32]
        mov rsi, r14
        mov edx, ecx
        mov ecx, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB7_57:
        xor eax, eax
        jmp cmm_LBB7_59
cmm_LBB7_58:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB7_59:
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 4], eax
        mov r15d, dword[rbp - 68]
        mov dword[rcx + 8], r15d
        mov byte[rcx + r13 + 12], 0
        mov eax, dword[rcx]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB7_60
        add eax, -13
        mov rcx, qword[rbp - 64]
        cmp byte[rcx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB7_62
cmm_LBB7_60:
        xor r13d, r13d
cmm_LBB7_62:
        test r12d, r12d
        je cmm_LBB7_72
        test r15d, r15d
        je cmm_LBB7_71
        lea eax, [r13 - 1]
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 32]
        jae cmm_LBB7_53
        mov ebx, r13d
        imul rdi, rbx, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB7_53
        mov r15, rax
        xor eax, eax
cmm_LBB7_67:
        cmp rbx, rax
        je cmm_LBB7_68
        mov rcx, qword[rbp - 64]
        mov cl, byte[rcx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB7_67
cmm_LBB7_72:
        mov ecx, r13d
        cmp r15d, 1
        je cmm_LBB7_76
        test r13d, r13d
        je cmm_LBB7_76
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB7_53
        mov r12, rax
        mov rdi, qword[rbp - 64]
        mov rsi, rax
        mov edx, r13d
        mov ecx, r15d
        call cmm_clip_convert
        mov rcx, rax
        mov eax, dword[r12 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r12], rsi
        mov qword[rdx + 8*rax], r12
        jmp cmm_LBB7_76
cmm_LBB7_71:
        mov ecx, r13d
cmm_LBB7_76:
        test rcx, rcx
        jle cmm_LBB7_53
        mov rdi, qword[rbp - 48]
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB7_53
cmm_LBB7_68:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov rax, qword[rbp - 56]
        mov ecx, dword[rax + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB7_70
        mov rdi, qword[rbp - 48]
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB7_70:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB7_53:
        mov rsi, qword[rbp - 56]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB7_84
cmm_LBB7_85:
        call _Z9CloseLizav
_Z9CloseLizav:
        push rbp
        mov rbp, rsp
        call _Z10Disconnectv
        call _ZL11ExitProcessv
_Z10Disconnectv:
        push rbp
        mov rbp, rsp
        cmp dword[_ZL5stage], 1
        jne cmm_LBB9_2
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB9_2:
        mov r8, qword[_ZL6stream]
        test r8, r8
        jle cmm_LBB9_6
        cmp dword[_ZL5stage], 0
        jne cmm_LBB9_5
        lea rdx, [cmm_L_str_15]
        push 13
        pop rdi
        push 53
        pop rsi
        push 6
        pop rcx
        call cmm_call
        mov r8, qword[_ZL6stream]
cmm_LBB9_5:
        push 13
        pop rdi
        push 55
        pop rsi
        xor edx, edx
        xor ecx, ecx
        call cmm_call
cmm_LBB9_6:
        lea rdi, [_ZL7request]
        mov esi, 160
        call _ZL5erasePcj
        lea rdi, [password]
        mov esi, 128
        call _ZL5erasePcj
        and dword[_ZL4sent], 0
        and dword[_ZL7pending], 0
        and dword[_ZL5stage], 0
        and dword[busy], 0
        and qword[_ZL6stream], 0
        and dword[scroll], 0
        and dword[selected], 0
        and dword[first], 0
        and dword[count], 0
        and dword[local_file], 0
        and dword[mailbox], 0
        and dword[_ZL9line_size], 0
        and dword[_ZL10line_start], 0
        and dword[raw_size], 0
        or dword[loaded], -1
        lea rax, [cmm_L_str_16]
        mov qword[status_text], rax
        pop rbp
        ret
_Z10StartLoginv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[busy], 0
        jne cmm_LBB10_44
        xor eax, eax
        lea rcx, [email]
cmm_LBB10_2:
        mov eax, eax
        movzx edx, byte[rax + rcx]
        test dl, -65
        je cmm_LBB10_4
        inc eax
        jmp cmm_LBB10_2
cmm_LBB10_4:
        test rax, rax
        sete sil
        cmp dl, 64
        setne dl
        or dl, sil
        jne cmm_LBB10_42
        lea edx, [rax + 1]
        cmp byte[rdx + rcx], 0
        je cmm_LBB10_42
        cmp byte[password], 0
        je cmm_LBB10_42
        lea rdx, [rcx + rax]
        xor esi, esi
cmm_LBB10_8:
        mov edi, esi
        mov dil, byte[rdi + rcx]
        test dil, dil
        je cmm_LBB10_9
        cmp dil, 33
        jb cmm_LBB10_22
        lea r8d, [rsi + 1]
        cmp eax, esi
        mov esi, r8d
        je cmm_LBB10_8
        mov esi, r8d
        cmp dil, 64
        jne cmm_LBB10_8
cmm_LBB10_22:
        lea rax, [cmm_L_str_18]
        jmp cmm_LBB10_43
cmm_LBB10_42:
        lea rax, [cmm_L_str_17]
cmm_LBB10_43:
        mov qword[status_text], rax
cmm_LBB10_44:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB10_9:
        xor esi, esi
        lea rdi, [password]
cmm_LBB10_10:
        mov r8d, esi
        mov r8b, byte[r8 + rdi]
        test r8b, r8b
        je cmm_LBB10_11
        inc esi
        cmp r8b, 31
        ja cmm_LBB10_10
        lea rax, [cmm_L_str_19]
        jmp cmm_LBB10_43
cmm_LBB10_11:
        xor esi, esi
        lea rdi, [_ZL10login_name]
cmm_LBB10_12:
        cmp rax, rsi
        je cmm_LBB10_13
        mov r8b, byte[rsi + rcx]
        mov byte[rsi + rdi], r8b
        inc rsi
        jmp cmm_LBB10_12
cmm_LBB10_13:
        mov byte[rax + rdi], 0
        inc rdx
        cmp dword[automatic], 0
        mov dword[_ZL4port], 110
        lea rbx, [pop_host]
        cmovne rbx, rdx
        je cmm_LBB10_14
        mov dword[_ZL11server_name], 779120496
        push 4
        pop rdx
        xor ecx, ecx
cmm_LBB10_28:
        lea rax, [_ZL11server_name]
cmm_LBB10_29:
        mov dil, byte[rbx]
        mov esi, edx
        test dil, dil
        je cmm_LBB10_34
        lea r8d, [rdi - 48]
        cmp r8b, 10
        setb r8b
        lea r9d, [rdi - 97]
        cmp r9b, 26
        setb r9b
        or r9b, r8b
        jne cmm_LBB10_33
        lea r8d, [rdi - 65]
        cmp r8b, 26
        setb r8b
        lea r9d, [rdi - 45]
        cmp r9b, 2
        setb r9b
        or r9b, r8b
        je cmm_LBB10_32
cmm_LBB10_33:
        inc rbx
        inc edx
        mov byte[rsi + rax], dil
        jmp cmm_LBB10_29
cmm_LBB10_34:
        mov byte[rsi + rax], 0
        test cl, cl
        je cmm_LBB10_35
cmm_LBB10_40:
        lea rax, [cmm_L_str_23]
        jmp cmm_LBB10_43
cmm_LBB10_14:
        lea rax, [pop_port]
        lea rdi, [rbp - 16]
        mov qword[rdi], rax
        lea rsi, [_ZL4port]
        call _ZL12decimalFieldPPKcPj
        test eax, eax
        je cmm_LBB10_18
        mov rax, qword[rbp - 16]
        cmp byte[rax], 0
        jne cmm_LBB10_18
        mov eax, dword[_ZL4port]
        lea ecx, [rax - 65536]
        cmp ecx, -65535
        jb cmm_LBB10_18
        cmp byte[pop_host], 0
        je cmm_LBB10_18
        cmp eax, 995
        sete cl
        xor edx, edx
        jmp cmm_LBB10_28
cmm_LBB10_18:
        lea rax, [cmm_L_str_20]
        jmp cmm_LBB10_43
cmm_LBB10_35:
        xor ecx, ecx
        lea rdx, [cmm_L_str_22]
cmm_LBB10_36:
        cmp ecx, -1
        je cmm_LBB10_40
        movzx edi, byte[rcx + rax]
        lea esi, [rdi - 65]
        lea r8d, [rdi + 32]
        cmp sil, 26
        movzx esi, r8b
        cmovae esi, edi
        movzx r8d, byte[rcx + rdx]
        lea edi, [r8 - 65]
        lea r9d, [r8 + 32]
        cmp dil, 26
        movzx edi, r9b
        cmovae edi, r8d
        cmp sil, dil
        jne cmm_LBB10_39
        inc rcx
        test sil, sil
        jne cmm_LBB10_36
cmm_LBB10_39:
        cmp sil, dil
        je cmm_LBB10_40
        push 1
        pop rax
        mov dword[busy], eax
        mov dword[_ZL5stage], eax
        call cmm_ticks
        mov qword[_ZL13last_progress], rax
        lea rax, [cmm_L_str_24]
        mov qword[status_text], rax
        lea rdi, [_ZL11server_name]
        call resolve_start
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL11ConnectMaill
cmm_LBB10_32:
        lea rax, [cmm_L_str_21]
        jmp cmm_LBB10_43
_ZL6GetKeyv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call cmm_box_event
        mov r14, rax
        mov qword[_ZL7cmm_key], rax
        mov rbx, rax
        shr rbx, 32
        mov edi, 255
        and ebx, edi
        mov dword[_ZL12key_scancode], ebx
        and edi, r14d
        mov esi, ebx
        call _ZL17cmm_key_characterhh
        shr r14, 56
        movzx eax, al
        shl eax, 8
        cmp ebx, 28
        mov ecx, 3328
        cmovne ecx, eax
        test r14b, 1
        cmove ecx, eax
        cmp ebx, 53
        mov eax, 12032
        cmovne eax, ecx
        test r14b, 1
        cmove eax, ecx
        shl ebx, 16
        or ebx, eax
        mov dword[_ZL11key_editbox], ebx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB12_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB12_2:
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
_ZL14edit_box_mousem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL11edit_canvasm
        mov r9, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp r9
_ZL5erasePcj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
cmm_LBB14_1:
        cmp eax, ecx
        je cmm_LBB14_3
        mov byte[rdi + rcx], 0
        inc rcx
        jmp cmm_LBB14_1
cmm_LBB14_3:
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
_ZL12decimalFieldPPKcPj:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        dec rax
cmm_LBB16_1:
        mov cl, byte[rax + 1]
        inc rax
        cmp cl, 32
        je cmm_LBB16_1
        add cl, -58
        cmp cl, -10
        jb cmm_LBB16_3
        xor ecx, ecx
cmm_LBB16_5:
        movzx edx, byte[rax]
        lea r8d, [rdx - 48]
        cmp r8b, 9
        ja cmm_LBB16_7
        imul rdx, rcx, 10
        inc rax
        movzx ecx, r8b
        add rcx, rdx
        mov rdx, rcx
        shr rdx, 32
        jne cmm_LBB16_3
        jmp cmm_LBB16_5
cmm_LBB16_7:
        test dl, -33
        jne cmm_LBB16_3
        mov dword[rsi], ecx
        mov qword[rdi], rax
        push 1
        pop rax
        jmp cmm_LBB16_9
cmm_LBB16_3:
        xor eax, eax
cmm_LBB16_9:
        pop rbp
        ret
_ZL11ConnectMaill:
        test rdi, rdi
        je cmm_LBB17_8
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rbx, rbx
        js cmm_LBB17_2
        mov dword[_ZL5stage], 2
        mov ecx, dword[_ZL4port]
        push 13
        pop rdi
        push 52
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        mov qword[_ZL6stream], rax
        test rax, rax
        jle cmm_LBB17_5
        lea rbx, [cmm_L_str_44]
        jmp cmm_LBB17_7
cmm_LBB17_2:
        lea rbx, [cmm_L_str_42]
        jmp cmm_LBB17_6
cmm_LBB17_5:
        lea rbx, [cmm_L_str_43]
cmm_LBB17_6:
        call _Z10Disconnectv
cmm_LBB17_7:
        mov qword[status_text], rbx
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB17_8:
        ret
_Z21MailBoxNetworkProcessv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4120
        call cmm_ticks
        sub rax, qword[_ZL13last_progress]
        cmp rax, 3001
        jb cmm_LBB18_4
        call _Z10Disconnectv
        lea rax, [cmm_L_str_25]
cmm_LBB18_2:
        mov qword[status_text], rax
cmm_LBB18_3:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB18_4:
        mov eax, dword[_ZL5stage]
        cmp eax, 2
        je cmm_LBB18_7
        cmp eax, 1
        jne cmm_LBB18_10
        call resolve_poll
        mov rdi, rax
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL11ConnectMaill
cmm_LBB18_7:
        mov r8, qword[_ZL6stream]
        push 13
        pop rdi
        push 56
        pop rsi
        xor edx, edx
        xor ecx, ecx
        call cmm_call
        test rax, rax
        je cmm_LBB18_3
        js cmm_LBB18_87
        mov dword[_ZL5stage], 3
        lea rax, [cmm_L_str_27]
        mov qword[status_text], rax
cmm_LBB18_10:
        mov ecx, dword[_ZL7pending]
        test ecx, ecx
        je cmm_LBB18_15
        mov eax, dword[_ZL4sent]
        lea rdx, [_ZL7request]
        add rdx, rax
        sub ecx, eax
        mov r8, qword[_ZL6stream]
        push 13
        pop rdi
        push 53
        pop rsi
        call cmm_call
        cmp rax, -12
        je cmm_LBB18_3
        mov rbx, rax
        test rax, rax
        jle cmm_LBB18_88
        call cmm_ticks
        add ebx, dword[_ZL4sent]
        mov qword[_ZL13last_progress], rax
        mov dword[_ZL4sent], ebx
        cmp ebx, dword[_ZL7pending]
        jne cmm_LBB18_3
        lea rdi, [_ZL7request]
        mov esi, ebx
        call _ZL5erasePcj
        and dword[_ZL4sent], 0
        and dword[_ZL7pending], 0
        jmp cmm_LBB18_3
cmm_LBB18_15:
        xor r14d, r14d
        lea r15, [cmm_L_str_45]
        lea r13, [_ZL5reply]
cmm_LBB18_16:
        cmp r14d, 8
        je cmm_LBB18_3
        mov r8, qword[_ZL6stream]
        mov ecx, 4096
        push 13
        pop rdi
        push 54
        pop rsi
        lea rdx, [rbp - 4160]
        call cmm_call
        cmp rax, -12
        je cmm_LBB18_3
        mov rbx, rax
        test rax, rax
        jle cmm_LBB18_89
        call cmm_ticks
        mov qword[_ZL13last_progress], rax
        xor r12d, r12d
cmm_LBB18_20:
        cmp r12, rbx
        je cmm_LBB18_86
        mov cl, byte[rbp + r12 - 4160]
        mov eax, dword[_ZL5stage]
        cmp eax, 10
        jne cmm_LBB18_24
        mov eax, dword[raw_size]
        cmp rax, 2097155
        jb cmm_LBB18_27
cmm_LBB18_23:
        call _Z10Disconnectv
        mov qword[status_text], r15
        jmp cmm_LBB18_70
cmm_LBB18_24:
        cmp cl, 10
        jne cmm_LBB18_33
        mov ecx, dword[_ZL9line_size]
        test ecx, ecx
        je cmm_LBB18_36
        lea edx, [rcx - 1]
        cmp byte[rdx + r13], 13
        cmove ecx, edx
        jmp cmm_LBB18_37
cmm_LBB18_27:
        mov rdx, qword[raw]
        lea esi, [rax + 1]
        mov dword[raw_size], esi
        mov byte[rdx + rax], cl
        cmp cl, 10
        jne cmm_LBB18_70
        mov ecx, dword[_ZL10line_start]
        mov rdx, qword[raw]
        cmp byte[rdx + rcx], 46
        mov eax, dword[raw_size]
        jne cmm_LBB18_68
        mov esi, eax
        sub esi, ecx
        cmp esi, 2
        je cmm_LBB18_32
        cmp esi, 3
        jne cmm_LBB18_64
        movsxd rsi, ecx
        cmp byte[rdx + rsi + 1], 13
        jne cmm_LBB18_64
cmm_LBB18_32:
        mov dword[raw_size], ecx
        call _ZL10ShowLetterv
        jmp cmm_LBB18_70
cmm_LBB18_33:
        test cl, cl
        sete dl
        mov eax, dword[_ZL9line_size]
        cmp eax, 1023
        setae sil
        or sil, dl
        cmp sil, 1
        jne cmm_LBB18_35
        call _Z10Disconnectv
        lea rax, [cmm_L_str_46]
cmm_LBB18_73:
        mov qword[status_text], rax
        jmp cmm_LBB18_70
cmm_LBB18_35:
        mov eax, eax
        lea edx, [rax + 1]
        mov dword[_ZL9line_size], edx
        mov byte[rax + r13], cl
        jmp cmm_LBB18_70
cmm_LBB18_36:
        xor ecx, ecx
cmm_LBB18_37:
        mov byte[rcx + r13], 0
        and dword[_ZL9line_size], 0
        mov qword[rbp - 56], r13
        mov cl, byte[_ZL5reply]
        mov dl, byte[_ZL5reply+1]
        cmp eax, 8
        jne cmm_LBB18_42
        xor cl, 46
        or cl, dl
        jne cmm_LBB18_56
        mov eax, dword[_ZL6listed]
        cmp eax, dword[count]
        jne cmm_LBB18_63
        mov dword[mailbox], 1
        and dword[busy], 0
        and dword[_ZL5stage], 0
        test eax, eax
        je cmm_LBB18_72
        xor edi, edi
        call _ZL8Retrievei
        jmp cmm_LBB18_70
cmm_LBB18_42:
        cmp cl, 43
        jne cmm_LBB18_54
        cmp dl, 79
        jne cmm_LBB18_54
        cmp byte[_ZL5reply+2], 75
        jne cmm_LBB18_54
        movzx ecx, byte[_ZL5reply+3]
        test cl, -33
        jne cmm_LBB18_62
        cmp eax, 9
        je cmm_LBB18_83
        cmp eax, 4
        je cmm_LBB18_82
        cmp eax, 5
        je cmm_LBB18_76
        cmp eax, 6
        je cmm_LBB18_78
        cmp eax, 7
        je cmm_LBB18_77
        cmp eax, 3
        jne cmm_LBB18_70
        push 4
        pop rdi
        lea rsi, [cmm_L_str_53]
        lea rdx, [_ZL10login_name]
        jmp cmm_LBB18_53
cmm_LBB18_54:
        cmp eax, 9
        setne dl
        cmp cl, 45
        setne cl
        or cl, dl
        jne cmm_LBB18_62
        and dword[busy], 0
        and dword[_ZL5stage], 0
        lea rax, [cmm_L_str_50]
        jmp cmm_LBB18_73
cmm_LBB18_56:
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 44]
        call _ZL12decimalFieldPPKcPj
        test eax, eax
        je cmm_LBB18_61
        mov r15d, dword[rbp - 44]
        test r15d, r15d
        je cmm_LBB18_61
        cmp r15d, dword[count]
        ja cmm_LBB18_61
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 60]
        call _ZL12decimalFieldPPKcPj
        test eax, eax
        je cmm_LBB18_61
        dec r15d
        imul rax, r15, 100
        lea rcx, [entries]
        cmp dword[rax + rcx], -1
        setne dl
        mov ecx, dword[rbp - 60]
        cmp ecx, -1
        sete sil
        or sil, dl
        cmp sil, 1
        jne cmm_LBB18_74
cmm_LBB18_61:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_49]
        mov qword[status_text], rax
        jmp cmm_LBB18_75
cmm_LBB18_62:
        and eax, -2
        cmp eax, 4
        lea r15, [cmm_L_str_52]
        lea rax, [cmm_L_str_51]
        cmove r15, rax
        call _Z10Disconnectv
        mov qword[status_text], r15
cmm_LBB18_75:
        lea r15, [cmm_L_str_45]
        jmp cmm_LBB18_70
cmm_LBB18_63:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_47]
        jmp cmm_LBB18_73
cmm_LBB18_64:
        lea edx, [rcx + 1]
cmm_LBB18_65:
        cmp edx, eax
        jae cmm_LBB18_67
        mov rax, qword[raw]
        mov sil, byte[rax + rdx]
        mov edi, ecx
        mov byte[rax + rdi], sil
        mov eax, dword[raw_size]
        inc rdx
        inc ecx
        jmp cmm_LBB18_65
cmm_LBB18_67:
        dec eax
        mov dword[raw_size], eax
cmm_LBB18_68:
        cmp eax, 2097152
        jae cmm_LBB18_23
        mov dword[_ZL10line_start], eax
cmm_LBB18_70:
        cmp dword[busy], 0
        je cmm_LBB18_3
        inc r12
        cmp dword[_ZL7pending], 0
        je cmm_LBB18_20
        jmp cmm_LBB18_3
cmm_LBB18_72:
        lea rax, [cmm_L_str_48]
        jmp cmm_LBB18_73
cmm_LBB18_74:
        lea rdx, [entries]
        add rax, rdx
        mov dword[rax], ecx
        inc dword[_ZL6listed]
        jmp cmm_LBB18_75
cmm_LBB18_76:
        call _ZL11RefreshMailv
        jmp cmm_LBB18_70
cmm_LBB18_77:
        mov dword[_ZL5stage], 8
        jmp cmm_LBB18_70
cmm_LBB18_78:
        lea rax, [_ZL5reply+3]
        mov qword[rbp - 56], rax
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 44]
        call _ZL12decimalFieldPPKcPj
        mov ecx, dword[rbp - 44]
        cmp ecx, 2049
        setb dl
        test al, dl
        je cmm_LBB18_84
        mov eax, ecx
        mov dword[count], ecx
        imul rax, rax, 100
        xor ecx, ecx
cmm_LBB18_80:
        cmp rax, rcx
        je cmm_LBB18_85
        lea rdx, [entries]
        or dword[rcx + rdx], -1
        mov byte[rcx + rdx + 4], 0
        add rcx, 100
        jmp cmm_LBB18_80
cmm_LBB18_82:
        push 5
        pop rdi
        lea rsi, [cmm_L_str_54]
        lea rdx, [password]
        call _ZL10GetRequestiPKcS0_
        lea rdi, [password]
        mov esi, 128
        call _ZL5erasePcj
        jmp cmm_LBB18_70
cmm_LBB18_83:
        mov dword[_ZL5stage], 10
        jmp cmm_LBB18_70
cmm_LBB18_84:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_55]
        jmp cmm_LBB18_73
cmm_LBB18_85:
        lea rax, [cmm_L_str_56]
        mov qword[status_text], rax
        push 7
        pop rdi
        lea rsi, [cmm_L_str_57]
        xor edx, edx
cmm_LBB18_53:
        call _ZL10GetRequestiPKcS0_
        jmp cmm_LBB18_70
cmm_LBB18_86:
        inc r14d
        jmp cmm_LBB18_16
cmm_LBB18_87:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_26]
        jmp cmm_LBB18_2
cmm_LBB18_88:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_28]
        jmp cmm_LBB18_2
cmm_LBB18_89:
        call _Z10Disconnectv
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB18_2
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        mov r14, rdi
        mov edi, 2097156
        call _ZL16cmm_try_allocatem
        mov qword[raw], rax
        test rax, rax
        jne cmm_LBB19_10
        lea r14, [cmm_L_str_30]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        lea rbx, [cmm_L_str_31]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea ecx, [r15 - 121]
        cmp ecx, -120
        setb cl
        lea edx, [rax - 121]
        cmp edx, -120
        setb dl
        or dl, cl
        jne cmm_LBB19_9
        mov edx, r15d
        lea rcx, [rdx + 1]
        lea esi, [rcx + rax]
        mov dword[rbp - 432], esi
        mov rsi, 17179869186
        mov qword[rbp - 428], rsi
        mov rsi, 429496729600
        mov qword[rbp - 420], rsi
        xor esi, esi
        push 32
        pop r8
cmm_LBB19_3:
        cmp rdx, rsi
        je cmm_LBB19_5
        mov dil, byte[rsi + r14]
        mov byte[rbp + rsi - 412], dil
        inc rsi
        jmp cmm_LBB19_3
cmm_LBB19_5:
        mov byte[rbp + rdx - 412], 10
        mov eax, eax
        lea rdx, [rbp - 432]
        add rcx, rdx
        add rcx, 20
        xor edx, edx
cmm_LBB19_6:
        cmp rax, rdx
        je cmm_LBB19_8
        movzx esi, byte[rdx + rbx]
        cmp sil, 33
        cmovb esi, r8d
        mov byte[rcx + rdx], sil
        inc rdx
        jmp cmm_LBB19_6
cmm_LBB19_8:
        push 13
        pop rdi
        push 76
        pop rsi
        lea rdx, [rbp - 432]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB19_9:
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB19_10:
        cmp byte[r14], 0
        je cmm_LBB19_16
        push 34
        pop rdi
        lea rdx, [rbp - 432]
        push 40
        pop rcx
        mov rsi, r14
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB19_15
        test byte[rbp - 432], 24
        setne al
        mov rcx, qword[rbp - 400]
        cmp rcx, 2097152
        setae dl
        or dl, al
        jne cmm_LBB19_15
        mov rdx, qword[raw]
        push 31
        pop rdi
        mov rsi, r14
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB19_15
        push 1
        pop rax
        mov dword[count], eax
        mov dword[mailbox], eax
        mov dword[local_file], eax
        mov eax, dword[rbp - 400]
        mov dword[raw_size], eax
        mov dword[entries], eax
        call _ZL10ShowLetterv
        jmp cmm_LBB19_16
cmm_LBB19_15:
        lea rax, [cmm_L_str_32]
        mov qword[status_text], rax
cmm_LBB19_16:
        mov r12d, 16777215
        lea r15, [letter_icons_pal]
        lea rbx, [frame]
cmm_LBB19_17:
        xor r14d, r14d
        cmp dword[busy], 1
        setae r13b
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB19_28
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB19_20
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB19_20:
        mov r14b, r13b
        lea r14, [2*r14 - 1]
        mov byte[_ZL17cmm_pending_mouse], 0
        mov eax, dword[_ZL5mouse.2]
        mov dword[rbp - 80], eax
cmm_LBB19_21:
        mov r13d, dword[rbp - 80]
        test r13b, 7
        mov rdx, r14
        push 1
        pop rax
        cmovne rdx, rax
        mov esi, 2075
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r13b, 7
        je cmm_LBB19_38
        test rax, rax
        jne cmm_LBB19_38
        mov qword[rbp - 56], r14
        mov eax, dword[_ZL5mouse.0]
        mov dword[rbp - 48], eax
        mov r14d, dword[_ZL5mouse.1]
        mov r13d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        mov eax, dword[rbp - 48]
        cmp eax, dword[_ZL5mouse.0]
        jne cmm_LBB19_29
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB19_29
        mov eax, dword[_ZL5mouse.2]
        xor r13d, eax
        and r13d, 7
        and eax, 1792
        or eax, r13d
        jne cmm_LBB19_29
        cmp qword[rbp - 56], 0
        push -1
        pop r14
        js cmm_LBB19_21
        xor edi, edi
        jmp cmm_LBB19_44
cmm_LBB19_28:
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
        push 1
        jmp cmm_LBB19_32
cmm_LBB19_29:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB19_30:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB19_33
cmm_LBB19_31:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 6
cmm_LBB19_32:
        pop rdi
cmm_LBB19_44:
        test edi, edi
        setne r13b
        cmp dword[mailbox], 0
        je cmm_LBB19_58
        xor r14d, r14d
        cmp edi, 6
        je cmm_LBB19_60
        cmp edi, 3
        je cmm_LBB19_74
        cmp edi, 2
        jne cmm_LBB19_75
        call _ZL6GetKeyv
        mov eax, dword[_ZL12key_scancode]
        cmp eax, 1
        je cmm_LBB19_76
        cmp eax, 28
        je cmm_LBB19_159
        cmp eax, 60
        je cmm_LBB19_162
        cmp eax, 81
        je cmm_LBB19_161
        cmp eax, 72
        je cmm_LBB19_156
        cmp eax, 73
        je cmm_LBB19_158
        cmp eax, 80
        je cmm_LBB19_157
        cmp eax, 63
        jne cmm_LBB19_75
        push 21
        jmp cmm_LBB19_57
cmm_LBB19_58:
        test edi, edi
        je cmm_LBB19_64
cmm_LBB19_59:
        call _Z10LoginEventi
        mov r13b, 1
        jmp cmm_LBB19_77
cmm_LBB19_60:
        call _ZL13cmm_mouse_getv
        mov eax, dword[_ZL5mouse.2]
        test ax, 257
        jne cmm_LBB19_62
        and dword[_ZL11panels_drag], 0
cmm_LBB19_62:
        bt eax, 8
        jb cmm_LBB19_65
        mov eax, dword[_ZL11panels_drag]
        jmp cmm_LBB19_66
cmm_LBB19_33:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB19_34:
        test rcx, rcx
        je cmm_LBB19_31
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB19_37
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB19_72
cmm_LBB19_37:
        add rcx, -20
        jmp cmm_LBB19_34
cmm_LBB19_64:
        xor r13d, r13d
        jmp cmm_LBB19_77
cmm_LBB19_38:
        test rax, rax
        js cmm_LBB19_174
        test al, 16
        jne cmm_LBB19_175
        bt eax, 11
        push 1
        pop rdi
        jb cmm_LBB19_44
        test al, 2
        jne cmm_LBB19_30
        test al, 8
        jne cmm_LBB19_163
        add eax, eax
        and eax, 2
        mov edi, eax
        jmp cmm_LBB19_44
cmm_LBB19_65:
        mov eax, dword[_ZL5mouse.1]
        imul ecx, dword[visible], -18
        add eax, ecx
        add eax, -37
        mov dword[_ZL11grab_offset], eax
        cmp eax, 6
        setb al
        cmp dword[_ZL5mouse.0], 600
        setb cl
        and cl, al
        movzx eax, cl
        mov dword[_ZL11panels_drag], eax
cmm_LBB19_66:
        test eax, eax
        je cmm_LBB19_68
        mov eax, dword[_ZL5mouse.1]
        sub eax, dword[_ZL11grab_offset]
        add eax, -28
        cdq
        push 18
        pop rcx
        idiv ecx
        cmp eax, 5
        push 4
        pop rcx
        cmovl eax, ecx
        cmp eax, 12
        push 12
        pop rcx
        cmovge eax, ecx
        mov ecx, dword[first]
        mov edx, dword[count]
        sub edx, eax
        cmp ecx, edx
        cmovl edx, ecx
        xor r14d, r14d
        test edx, edx
        cmovle edx, r14d
        mov dword[visible], eax
        mov dword[first], edx
        mov ecx, dword[scroll]
        mov edx, dword[_ZL5lines]
        imul eax, eax, 238
        add eax, 51
        shr eax, 4
        and eax, 15
        sub edx, eax
        cmp ecx, edx
        cmovl edx, ecx
        test edx, edx
        cmovle edx, r14d
        mov dword[scroll], edx
        jmp cmm_LBB19_75
cmm_LBB19_68:
        mov eax, dword[_ZL5mouse.3]
        test eax, eax
        je cmm_LBB19_150
        mov ecx, dword[_ZL5mouse.1]
        cmp ecx, 37
        jl cmm_LBB19_143
        mov edx, dword[visible]
        imul esi, edx, 18
        add esi, 37
        cmp ecx, esi
        jge cmm_LBB19_143
        lea eax, [rax + 2*rax]
        add eax, dword[first]
        mov ecx, dword[count]
        sub ecx, edx
        cmp eax, ecx
        cmovl ecx, eax
        xor r14d, r14d
        test ecx, ecx
        cmovle ecx, r14d
        mov dword[first], ecx
        jmp cmm_LBB19_75
cmm_LBB19_72:
        mov eax, dword[rcx + rdi - 4]
        mov ecx, eax
        and ecx, 16777215
        mov dword[_ZL8cmm_last], ecx
        cmp ax, 1
        je cmm_LBB19_176
        mov r13b, 1
        cmp dword[mailbox], 0
        push 3
        pop rdi
        je cmm_LBB19_59
cmm_LBB19_74:
        movzx r14d, word[_ZL8cmm_last]
        cmp r14d, 23
        je cmm_LBB19_76
        jmp cmm_LBB19_75
cmm_LBB19_143:
        cmp dword[loaded], 0
        js cmm_LBB19_75
        cmp ecx, 420
        jg cmm_LBB19_75
        mov edx, dword[visible]
        imul esi, edx, 18
        add esi, 111
        cmp ecx, esi
        jl cmm_LBB19_75
        lea ecx, [rax + 2*rax]
        add ecx, dword[scroll]
        imul eax, edx, -18
        add eax, 307
        cdq
        push -16
        pop rsi
        idiv esi
        add eax, dword[_ZL5lines]
        cmp ecx, eax
        cmovl eax, ecx
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        jmp cmm_LBB19_155
cmm_LBB19_150:
        mov eax, dword[count]
        cmp eax, dword[visible]
        jle cmm_LBB19_152
        lea rdi, [_ZL7scroll1]
        call _ZL17scrollbar_v_mousem
        mov eax, dword[_ZL7scroll1+24]
        mov dword[first], eax
cmm_LBB19_152:
        cmp dword[loaded], 0
        js cmm_LBB19_75
        mov ecx, dword[_ZL5lines]
        imul eax, dword[visible], -18
        add eax, 307
        cdq
        push 16
        pop rsi
        idiv esi
        cmp ecx, eax
        jle cmm_LBB19_75
        lea rdi, [_ZL9scroll_wv]
        call _ZL17scrollbar_v_mousem
        mov eax, dword[_ZL9scroll_wv+24]
cmm_LBB19_155:
        mov dword[scroll], eax
        jmp cmm_LBB19_75
cmm_LBB19_156:
        push 24
        jmp cmm_LBB19_57
cmm_LBB19_157:
        push 25
        jmp cmm_LBB19_57
cmm_LBB19_158:
        push 26
        jmp cmm_LBB19_57
cmm_LBB19_159:
        mov edi, dword[selected]
        jmp cmm_LBB19_160
cmm_LBB19_161:
        push 27
        jmp cmm_LBB19_57
cmm_LBB19_162:
        push 22
cmm_LBB19_57:
        pop rax
        mov r14d, eax
cmm_LBB19_75:
        mov eax, dword[busy]
        test eax, eax
        sete cl
        cmp r14d, 21
        setne dl
        or dl, cl
        jne cmm_LBB19_79
cmm_LBB19_76:
        call _Z10Disconnectv
cmm_LBB19_77:
        cmp dword[busy], 0
        jne cmm_LBB19_80
        test r13b, r13b
        je cmm_LBB19_17
        jmp cmm_LBB19_83
cmm_LBB19_79:
        test eax, eax
        je cmm_LBB19_126
cmm_LBB19_80:
        mov r14d, dword[_ZL5stage]
        call _Z21MailBoxNetworkProcessv
        test r13b, r13b
        jne cmm_LBB19_83
        cmp r14d, dword[_ZL5stage]
        jne cmm_LBB19_83
        cmp dword[busy], 0
        jne cmm_LBB19_17
cmm_LBB19_83:
        cmp dword[mailbox], 0
        je cmm_LBB19_125
        lea rdi, [cmm_L_str_85]
        call _ZL19DefineAndDrawWindowiiiiijPKci
        cmp dword[local_file], 0
        jne cmm_LBB19_86
        cmp dword[busy], 0
        lea rax, [cmm_L_str_12]
        lea rcx, [cmm_L_str_86]
        cmove rax, rcx
        mov qword[rsp], rax
        push 10
        pop rdi
        push 7
        pop rsi
        push 82
        pop rdx
        push 22
        pop rcx
        push 21
        pop r8
        mov r9d, 2390188
        call _ZL14DrawCaptButtoniiiijjjPKc
cmm_LBB19_86:
        cmp dword[loaded], 0
        push 22
        pop rcx
        push 7
        pop rsi
        js cmm_LBB19_88
        lea rax, [cmm_L_str_87]
        mov qword[rsp], rax
        push 102
        pop rdi
        push 106
        pop rdx
        push 22
        pop r8
        mov r9d, 5467008
        call _ZL14DrawCaptButtoniiiijjjPKc
        push 7
        pop rsi
        push 22
        pop rcx
cmm_LBB19_88:
        lea rax, [cmm_L_str_88]
        mov qword[rsp], rax
        mov edi, 516
        push 74
        pop rdx
        push 23
        pop r8
        mov r9d, 5467008
        call _ZL14DrawCaptButtoniiiijjjPKc
        xor edi, edi
        push 36
        pop rsi
        mov edx, 600
        push 1
        pop rcx
        mov r8d, 10267576
        call _ZL7DrawBariiiij
        imul r14d, dword[visible], 18
        lea eax, [r14 + 37]
        mov dword[rbp - 92], eax
        lea eax, [r14 + 111]
        mov dword[rbp - 60], eax
        xor edi, edi
        push 37
        pop rsi
        mov edx, 600
        mov ecx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 40
        pop rax
        mov dword[rbp - 68], eax
        push -40
        pop rax
        mov dword[rbp - 64], eax
        xor eax, eax
        mov qword[rbp - 88], r14
cmm_LBB19_89:
        mov r9d, dword[visible]
        mov ecx, dword[first]
        mov r8d, dword[count]
        cmp eax, r9d
        jge cmm_LBB19_103
        lea r14d, [rcx + rax]
        cmp r14d, r8d
        jge cmm_LBB19_103
        imul r13d, eax, 18
        cmp dword[selected], r14d
        mov ecx, 16777215
        mov qword[rbp - 48], rax
        mov eax, 15658734
        cmove ecx, eax
        mov r8d, ecx
        mov dword[rbp - 96], ecx
        lea esi, [r13 + 37]
        mov dword[rbp - 56], esi
        movsxd rax, r14d
        imul rcx, rax, 100
        lea rax, [entries]
        add rcx, rax
        mov qword[rbp - 80], rcx
        xor edi, edi
        mov edx, 583
        push 17
        pop rcx
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 48]
        lea r8d, [rax + 30]
        xor edi, edi
        mov esi, dword[rbp - 56]
        mov edx, 583
        push 17
        pop rcx
        call _ZL18DefineHiddenButtoniiiij
        mov qword[rbp - 56], r13
        add r13d, 41
        lea edi, [r14 + 1]
        call _ZL4itoai
        push 8
        pop rdi
        mov dword[rbp - 100], r13d
        mov esi, r13d
        mov edx, 128
        xor ecx, ecx
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov eax, dword[rbp - 96]
        mov dword[letter_icons_pal], eax
        mov eax, 216
        cmp r14d, dword[loaded]
        je cmm_LBB19_93
        mov rax, qword[rbp - 80]
        cmp byte[rax + 4], 0
        mov eax, 432
        mov ecx, 0
        cmove rax, rcx
cmm_LBB19_93:
        lea rcx, [_ZL12letter_icons]
        add rax, rcx
        je cmm_LBB19_102
        mov rcx, qword[rbp - 56]
        lea esi, [rcx + 40]
        mov ecx, dword[frame_w]
        cmp ecx, 37
        setge dil
        mov edx, dword[frame_h]
        cmp esi, edx
        setl sil
        and sil, dil
        cmp sil, 1
        jne cmm_LBB19_102
        cmp ecx, 54
        push 54
        pop rsi
        cmovb esi, ecx
        add esi, -36
        add edx, dword[rbp - 64]
        cmp edx, 12
        push 12
        pop rdi
        cmovge edx, edi
        mov edi, ecx
        imul edi, dword[rbp - 68]
        add edi, 36
        xor r8d, r8d
cmm_LBB19_96:
        cmp r8, rdx
        je cmm_LBB19_101
        imul r9, r8, 18
        add r9, rax
        xor r10d, r10d
cmm_LBB19_98:
        cmp rsi, r10
        je cmm_LBB19_100
        movzx r11d, byte[r9 + r10]
        mov r11d, dword[r15 + 4*r11]
        and r11d, r12d
        lea r14d, [rdi + r10]
        mov dword[rbx + 4*r14], r11d
        inc r10
        jmp cmm_LBB19_98
cmm_LBB19_100:
        inc r8
        add rdi, rcx
        jmp cmm_LBB19_96
cmm_LBB19_101:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB19_102:
        mov r14, qword[rbp - 56]
        lea esi, [r14 + 38]
        mov r13, qword[rbp - 80]
        lea r8, [r13 + 4]
        cmp byte[r13 + 4], 0
        lea rax, [cmm_L_str_89]
        cmove r8, rax
        push 61
        pop rdi
        mov edx, 425
        xor ecx, ecx
        call _ZL12DrawPathUTF8iiiijPKcij
        mov edi, dword[r13]
        shr edi, 10
        call _ZL4itoai
        mov edi, 503
        mov r13d, dword[rbp - 100]
        mov esi, r13d
        mov edx, 128
        mov ecx, 3492960
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov edi, 553
        mov esi, r13d
        mov edx, 128
        mov ecx, 3492960
        lea r8, [cmm_L_str_90]
        call _ZL9WriteTextiiijPKc
        add r14d, 54
        xor edi, edi
        mov esi, r14d
        mov edx, 583
        push 1
        pop rcx
        mov r8d, 13421772
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 48]
        inc eax
        add dword[rbp - 64], -18
        add dword[rbp - 68], 18
        jmp cmm_LBB19_89
cmm_LBB19_103:
        lea rdi, [_ZL7scroll1]
        push 37
        pop rsi
        mov r13, qword[rbp - 88]
        mov edx, r13d
        call _ZL12DrawScrollerRN9NativeBox10scroll_barEiiiii
        xor edi, edi
        mov esi, dword[rbp - 92]
        mov edx, 600
        push 1
        pop r14
        mov ecx, r14d
        mov r8d, 10267576
        call _ZL7DrawBariiiij
        lea esi, [r13 + 38]
        xor edi, edi
        mov dword[rbp - 56], esi
        mov edx, 600
        mov ecx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea eax, [r13 + 40]
        mov dword[rbp - 48], eax
        mov r13d, 284
cmm_LBB19_104:
        cmp r13d, 320
        je cmm_LBB19_106
        mov edi, r13d
        mov esi, dword[rbp - 56]
        push 8
        pop r12
        mov edx, r12d
        push 1
        pop r14
        mov ecx, r14d
        mov r8d, 5467008
        call _ZL7DrawBariiiij
        mov edi, r13d
        mov esi, dword[rbp - 48]
        mov edx, r12d
        mov ecx, r14d
        mov r8d, 5467008
        call _ZL7DrawBariiiij
        add r13d, 12
        jmp cmm_LBB19_104
cmm_LBB19_106:
        mov rax, qword[rbp - 88]
        lea r14d, [rax + 42]
        lea r12, [cmm_L__const__ZL11DrawMailBoxv_values]
        xor r13d, r13d
cmm_LBB19_107:
        cmp r13, 16
        je cmm_LBB19_111
        lea rax, [cmm_L__const__ZL11DrawMailBoxv_labels_rel]
        movsxd r8, dword[r13 + rax]
        add r8, rax
        push 10
        pop rdi
        mov esi, r14d
        mov edx, 144
        mov ecx, 1654624
        call _ZL9WriteTextiiijPKc
        cmp dword[loaded], 0
        js cmm_LBB19_110
        mov r8, qword[r12]
        push 64
        pop rdi
        mov esi, r14d
        mov edx, 526
        mov ecx, 2105376
        call _ZL12DrawPathUTF8iiiijPKcij
cmm_LBB19_110:
        add r13, 4
        add r12, 8
        add r14d, 16
        jmp cmm_LBB19_107
cmm_LBB19_111:
        mov r13d, 310
        mov r14, qword[rbp - 88]
        sub r13d, r14d
        xor edi, edi
        mov esi, dword[rbp - 60]
        mov edx, 600
        mov ecx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        cmp dword[loaded], 0
        mov r12d, 16777215
        js cmm_LBB19_124
        mov dword[rbp - 48], r13d
        add r14d, 114
        xor r13d, r13d
cmm_LBB19_113:
        imul eax, dword[visible], -18
        add eax, 307
        cdq
        push 16
        pop rcx
        idiv ecx
        mov ecx, dword[scroll]
        mov r8d, dword[_ZL5lines]
        cmp r13d, eax
        lea r9, [letter]
        jge cmm_LBB19_123
        lea edx, [rcx + r13]
        cmp edx, r8d
        jge cmm_LBB19_123
        movsxd rcx, edx
        lea rdx, [_ZL7body_at]
        mov eax, dword[rdx + 4*rcx]
        mov ecx, dword[rdx + 4*rcx + 4]
        xor edx, edx
        push 32
        pop r8
cmm_LBB19_116:
        mov esi, edx
        cmp rax, rcx
        jae cmm_LBB19_122
        cmp edx, 283
        jae cmm_LBB19_122
        movzx edi, byte[rax + r9 + 896]
        cmp edi, 10
        je cmm_LBB19_121
        cmp edi, 13
        je cmm_LBB19_121
        movzx edi, dil
        cmp dil, 33
        cmovb edi, r8d
        inc edx
        mov byte[rbp + rsi - 432], dil
cmm_LBB19_121:
        inc rax
        jmp cmm_LBB19_116
cmm_LBB19_122:
        mov byte[rbp + rsi - 432], 0
        mov esi, r13d
        shl esi, 4
        add esi, r14d
        push 10
        pop rdi
        mov edx, 144
        mov ecx, 2105376
        lea r8, [rbp - 432]
        call _ZL13WriteTextUTF8iiijPKc
        inc r13d
        jmp cmm_LBB19_113
cmm_LBB19_123:
        lea rdi, [_ZL9scroll_wv]
        mov esi, dword[rbp - 60]
        mov edx, dword[rbp - 48]
        mov r9d, eax
        call _ZL12DrawScrollerRN9NativeBox10scroll_barEiiiii
cmm_LBB19_124:
        mov r8, qword[status_text]
        push 10
        pop rdi
        mov esi, 423
        mov edx, 144
        mov ecx, 1654624
        call _ZL9WriteTextiiijPKc
        jmp cmm_LBB19_17
cmm_LBB19_125:
        call _Z15DrawLoginScreenv
        jmp cmm_LBB19_17
cmm_LBB19_126:
        cmp r14d, 21
        jne cmm_LBB19_129
        cmp dword[local_file], 0
        jne cmm_LBB19_129
        call _ZL11RefreshMailv
        jmp cmm_LBB19_77
cmm_LBB19_129:
        cmp r14d, 22
        jne cmm_LBB19_147
        cmp dword[loaded], 0
        js cmm_LBB19_77
        mov dword[rbp - 48], r13d
        mov rax, 327713893936
        mov qword[rbp - 136], rax
        mov rax, 3472328416907316527
        mov qword[rbp - 144], rax
        and qword[rbp - 120], 0
        and qword[rbp - 128], 0
        push 1
        pop r13
        push 11
        pop r14
cmm_LBB19_132:
        cmp r13d, 10000
        je cmm_LBB19_164
        push 8
        pop rcx
        mov eax, r13d
cmm_LBB19_134:
        cmp rcx, 4
        jbe cmm_LBB19_136
        cdq
        push 10
        pop rsi
        idiv esi
        add dl, 48
        mov byte[rbp + rcx - 144], dl
        dec rcx
        jmp cmm_LBB19_134
cmm_LBB19_136:
        push 34
        pop rdi
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 432]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB19_142
        mov rdi, r14
        push 6
        pop rsi
        lea rdx, [rbp - 144]
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, -4
        je cmm_LBB19_142
        test rax, rax
        js cmm_LBB19_164
        mov rdx, qword[raw]
        mov ecx, dword[raw_size]
        mov rdi, r14
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB19_141
        mov rdi, r14
        push 8
        pop rsi
        lea rdx, [rbp - 144]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB19_173
cmm_LBB19_141:
        mov r14, rax
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r14, -4
        push 11
        pop r14
        jne cmm_LBB19_164
cmm_LBB19_142:
        inc r13d
        jmp cmm_LBB19_132
cmm_LBB19_147:
        mov eax, r14d
        and eax, -2
        cmp ax, 26
        je cmm_LBB19_166
        cmp eax, 24
        jne cmm_LBB19_168
        xor eax, eax
        cmp r14d, 24
        setne al
        mov ecx, dword[selected]
        lea edi, [rcx + 2*rax]
        dec edi
cmm_LBB19_160:
        call _ZL8Retrievei
        jmp cmm_LBB19_77
cmm_LBB19_163:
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
        jmp cmm_LBB19_31
cmm_LBB19_164:
        lea rax, [cmm_L_str_84]
        mov qword[status_text], rax
cmm_LBB19_165:
        mov r13d, dword[rbp - 48]
        jmp cmm_LBB19_77
cmm_LBB19_166:
        imul esi, dword[visible], -18
        add esi, 307
        mov edi, dword[scroll]
        cmp r14d, 26
        jne cmm_LBB19_171
        mov eax, esi
        cdq
        push -16
        pop rcx
        idiv ecx
        mov ecx, eax
        jmp cmm_LBB19_172
cmm_LBB19_168:
        cmp r14d, 30
        jb cmm_LBB19_77
        mov eax, dword[visible]
        add eax, 30
        cmp r14d, eax
        jge cmm_LBB19_77
        mov eax, dword[first]
        lea edi, [r14 + rax]
        add edi, -30
        jmp cmm_LBB19_160
cmm_LBB19_171:
        mov eax, esi
        cdq
        push 16
        pop rcx
        idiv ecx
        mov ecx, eax
        mov eax, esi
        cdq
        push -16
        pop rsi
        idiv esi
cmm_LBB19_172:
        add eax, dword[_ZL5lines]
        add ecx, edi
        cmp ecx, eax
        cmovl eax, ecx
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        mov dword[scroll], eax
        jmp cmm_LBB19_77
cmm_LBB19_173:
        lea rax, [cmm_L_str_82]
        mov qword[status_text], rax
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [cmm_L_str_83]
        lea rcx, [rbp - 144]
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB19_165
cmm_LBB19_174:
        call _ZL11ExitProcessv
cmm_LBB19_175:
        mov dword[_ZL8cmm_last], 1
cmm_LBB19_176:
        call _Z9CloseLizav
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB20_1:
        cmp rcx, rdi
        jae cmm_LBB20_4
        cmp ebx, 22
        je cmm_LBB20_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB20_1
cmm_LBB20_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB20_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB20_11
cmm_LBB20_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB20_7
        lea rdx, [r14 + 65535]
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
        js cmm_LBB20_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB20_10
cmm_LBB20_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB20_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB20_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB20_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB20_11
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
_ZL10ShowLetterv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rax, qword[raw]
        mov ecx, dword[raw_size]
        xor esi, esi
        mov byte[rax + rcx], sil
        mov rdi, qword[raw]
        mov edx, dword[raw_size]
        mov byte[letter+512], sil
        mov byte[letter+256], sil
        mov byte[letter], sil
        mov byte[letter+896], sil
        mov byte[letter+640], sil
        test rdi, rdi
        sete al
        test edx, edx
        sete cl
        or cl, al
        jne cmm_LBB22_2
        lea rcx, [letter]
        xor esi, esi
        xor r8d, r8d
        call _ZL11mime_entityPKcjjP6Letterj
cmm_LBB22_2:
        and dword[_ZL5lines], 0
        lea r14, [letter]
        lea rbx, [rbp - 44]
        xor ecx, ecx
        xor eax, eax
cmm_LBB22_3:
        mov edx, eax
        cmp byte[rdx + r14 + 896], 0
        je cmm_LBB22_9
        lea rdx, [rcx + 1]
        mov qword[rbp - 56], rdx
        mov dword[_ZL5lines], edx
        lea rdx, [_ZL7body_at]
        mov dword[rdx + 4*rcx], eax
        xor r13d, r13d
cmm_LBB22_5:
        mov r12d, eax
        mov eax, eax
        movzx r15d, byte[rax + r14 + 896]
        test r15d, r15d
        je cmm_LBB22_8
        cmp r15d, 10
        je cmm_LBB22_8
        lea rdi, [rax + r14]
        add rdi, 896
        mov rsi, rbx
        call _ZL9utf8_cellPKcjPj
        mov ecx, dword[rbp - 44]
        lea edx, [rcx - 12288]
        cmp edx, 28672
        mov edx, 0
        adc edx, 1
        cmp ecx, 13
        mov ecx, 0
        cmove edx, ecx
        add r13d, edx
        add eax, r12d
        cmp r13d, 71
        jb cmm_LBB22_5
cmm_LBB22_8:
        xor eax, eax
        cmp r15b, 10
        sete al
        add r12d, eax
        mov rcx, qword[rbp - 56]
        mov eax, r12d
        jmp cmm_LBB22_3
cmm_LBB22_9:
        movsxd rcx, ecx
        lea rdx, [_ZL7body_at]
        mov dword[rdx + 4*rcx], eax
        movsxd rax, dword[selected]
        mov dword[loaded], eax
        imul rax, rax, 100
        lea rcx, [entries]
        add rax, rcx
        add rax, 4
        xor ecx, ecx
cmm_LBB22_10:
        cmp rcx, 94
        ja cmm_LBB22_12
        mov dl, byte[rcx + r14 + 640]
        test dl, dl
        je cmm_LBB22_12
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB22_10
cmm_LBB22_12:
        mov edx, ecx
cmm_LBB22_13:
        sub edx, 1
        jb cmm_LBB22_14
        mov esi, ecx
        cmp byte[rsi + r14 + 640], -64
        mov ecx, edx
        jl cmm_LBB22_13
        jmp cmm_LBB22_16
cmm_LBB22_14:
        xor esi, esi
cmm_LBB22_16:
        and dword[scroll], 0
        and dword[busy], 0
        mov byte[rax + rsi], 0
        and dword[_ZL5stage], 0
        xor eax, eax
        cmp dword[local_file], eax
        lea rax, [cmm_L_str_64]
        lea rcx, [cmm_L_str_63]
        cmove rcx, rax
        mov qword[status_text], rcx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov eax, dword[_ZL9cmm_count]
        test r8d, r8d
        js cmm_LBB23_1
        mov r14d, ecx
        mov r13d, edx
        mov r12d, esi
        mov r15d, edi
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB23_7:
        cmp rax, rcx
        je cmm_LBB23_10
        cmp dword[rdx], ebx
        je cmm_LBB23_11
        inc rcx
        add rdx, 20
        jmp cmm_LBB23_7
cmm_LBB23_1:
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB23_2:
        cmp rax, rcx
        je cmm_LBB23_17
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB23_5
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
cmm_LBB23_5:
        add rcx, 20
        jmp cmm_LBB23_2
cmm_LBB23_17:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB23_18
cmm_LBB23_10:
        mov ecx, eax
cmm_LBB23_11:
        cmp ecx, 512
        je cmm_LBB23_18
        cmp ecx, eax
        jne cmm_LBB23_14
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB23_14:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r15d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB23_18
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        mov r8d, r9d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB23_18
        lea eax, [r13 - 1]
        mov dword[rbp - 48], eax
        lea eax, [r14 - 1]
        mov dword[rbp - 44], eax
        push 1
        pop rcx
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 2]
        mov edi, r15d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        dec edi
        mov esi, ebx
        push 1
        pop rbx
        mov edx, ebx
        mov ecx, dword[rbp - 44]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r14 + r12]
        dec esi
        mov edi, r15d
        mov edx, dword[rbp - 48]
        mov ecx, ebx
        mov r8d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB23_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_canvasv
        test byte[rbx + 58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 60], esi
        test r8, r8
        je cmm_LBB26_42
        mov r14d, edi
        mov r9d, dword[rbp - 52]
        mov eax, r9d
        and eax, 16
        and r9d, 15
        inc r9d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 68], ecx
        xor ecx, ecx
        test eax, eax
        mov rdi, r8
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 84], edx
        inc ecx
        mov dword[rbp - 88], ecx
        mov dword[rbp - 48], r9d
cmm_LBB26_2:
        cmp byte[rdi], 0
        je cmm_LBB26_42
        mov ebx, dword[frame_w]
        cmp r14d, ebx
        jge cmm_LBB26_42
        mov qword[rbp - 104], rdi
        lea rsi, [rbp - 96]
        call _ZL9utf8_cellPKcjPj
        mov r9d, dword[rbp - 48]
        mov dword[rbp - 76], eax
        mov r15d, dword[rbp - 96]
        lea r8d, [r15 - 12288]
        cmp r8d, 28672
        setb cl
        mov r10d, dword[rbp - 68]
        shl r10d, cl
        mov eax, r10d
        imul eax, r9d
        add eax, r14d
        cmp eax, ebx
        jg cmm_LBB26_42
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        mov dword[rbp - 72], eax
        ja cmm_LBB26_18
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB26_10
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB26_8
cmm_LBB26_18:
        cmp r15d, 128
        jb cmm_LBB26_16
        mov edi, r15d
        mov ebx, r10d
        call compact_unicode_glyph
        mov r10d, ebx
        mov r8d, dword[rbp - 56]
        mov r9d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB26_20
cmm_LBB26_10:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r10d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB26_16
        mov edx, 917504
        lea rdi, [cmm_L_str_41]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB26_13
        mov r9d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r10d, ebx
cmm_LBB26_8:
        test rcx, rcx
        je cmm_LBB26_16
        mov rax, r15
        shl rax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB26_20:
        test r11, r11
        je cmm_LBB26_16
        xor ebx, ebx
        mov dword[rbp - 80], r14d
        mov qword[rbp - 112], r11
cmm_LBB26_22:
        cmp ebx, dword[rbp - 84]
        je cmm_LBB26_17
        test byte[rbp - 52], 16
        jne cmm_LBB26_43
        cmp r8d, 28672
        jae cmm_LBB26_26
        mov esi, ebx
        shl esi, 4
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        add esi, 16
        mov eax, esi
        xor edx, edx
        div edi
        jmp cmm_LBB26_27
cmm_LBB26_43:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB26_27
cmm_LBB26_26:
        imul esi, ebx, 14
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        inc ecx
        add esi, 14
        mov eax, esi
        xor edx, edx
        div edi
        inc eax
cmm_LBB26_27:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB26_28:
        cmp rcx, rax
        jae cmm_LBB26_29
        cmp r8d, 28671
        ja cmm_LBB26_34
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB26_35
cmm_LBB26_34:
        movzx edx, byte[r11 + rcx]
cmm_LBB26_35:
        or r13d, edx
        inc rcx
        jmp cmm_LBB26_28
cmm_LBB26_29:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r9d
        add eax, dword[rbp - 60]
        mov dword[rbp - 92], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r12d, eax
cmm_LBB26_30:
        cmp r10d, ebx
        je cmm_LBB26_31
        cmp r8d, 28671
        ja cmm_LBB26_38
        lea eax, [r12 - 16]
        xor edx, edx
        div r10d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r12d
        xor edx, edx
        div r10d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB26_39
cmm_LBB26_38:
        mov edx, dword[rbp - 88]
        mov ecx, ebx
        shl edx, cl
cmm_LBB26_39:
        test edx, r13d
        je cmm_LBB26_41
        mov edi, r14d
        mov esi, dword[rbp - 92]
        mov edx, r9d
        mov ecx, r9d
        mov r8d, dword[rbp - 64]
        mov r15d, r10d
        call _ZL7DrawBariiiij
        mov r10d, r15d
        mov r8d, dword[rbp - 56]
        mov r9d, dword[rbp - 48]
cmm_LBB26_41:
        inc ebx
        add r12d, 16
        add r14d, r9d
        jmp cmm_LBB26_30
cmm_LBB26_31:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 80]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB26_22
cmm_LBB26_13:
        test rcx, rcx
        je cmm_LBB26_15
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB26_15:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB26_16:
        cmp r15d, 128
        push 63
        pop rax
        cmovae r15d, eax
        mov byte[rbp - 42], r15b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 60]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
cmm_LBB26_17:
        mov eax, dword[rbp - 76]
        mov rdi, qword[rbp - 104]
        add rdi, rax
        mov r14d, dword[rbp - 72]
        jmp cmm_LBB26_2
cmm_LBB26_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB27_10
        lea rdx, [cmm_L_str_33]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB27_12
        mov rbx, rax
        lea rcx, [cmm_L_str_34]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_35]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_36]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_37]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_38]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_39]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB27_11
        lea rsi, [cmm_L_str_40]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB27_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB27_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB27_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB27_12:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_:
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
        jle cmm_LBB28_2
        mov qword[rbx], rax
cmm_LBB28_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL9utf8_cellPKcjPj:
        push rbp
        mov rbp, rsp
        mov dword[rsi], 63
        movzx r8d, byte[rdi]
        test r8d, r8d
        je cmm_LBB29_1
        test r8b, r8b
        js cmm_LBB29_4
        push 1
        pop rcx
        mov edx, r8d
cmm_LBB29_14:
        mov dword[rsi], edx
        mov eax, ecx
        jmp cmm_LBB29_15
cmm_LBB29_1:
        xor eax, eax
        jmp cmm_LBB29_15
cmm_LBB29_4:
        lea ecx, [r8 + 11]
        push 1
        pop rax
        cmp cl, -51
        jb cmm_LBB29_15
        cmp r8b, -16
        push 4
        pop rdx
        sbb edx, 0
        cmp r8b, -32
        push 2
        pop rcx
        cmovae ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, r8d
        push 1
        pop r9
cmm_LBB29_6:
        cmp r9, rcx
        jae cmm_LBB29_9
        movzx r10d, byte[rdi + r9]
        mov r11d, r10d
        and r11d, -64
        cmp r11d, 128
        jne cmm_LBB29_15
        shl edx, 6
        and r10d, 63
        or edx, r10d
        inc r9
        jmp cmm_LBB29_6
cmm_LBB29_9:
        and r8b, -16
        cmp r8b, -32
        jne cmm_LBB29_11
        cmp edx, 2048
        jb cmm_LBB29_15
cmm_LBB29_11:
        cmp ecx, 4
        jne cmm_LBB29_13
        cmp edx, 65536
        jb cmm_LBB29_15
cmm_LBB29_13:
        mov edi, edx
        and edi, -2048
        cmp edi, 55296
        sete dil
        cmp edx, 1114112
        setae r8b
        or r8b, dil
        je cmm_LBB29_14
cmm_LBB29_15:
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB30_1
        push -1
        pop rax
cmm_LBB30_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB30_3
        jmp cmm_LBB30_4
cmm_LBB30_1:
        xor eax, eax
cmm_LBB30_4:
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB31_1
cmm_LBB31_22:
        pop rbp
        ret
cmm_LBB31_1:
        cmp sil, 71
        je cmm_LBB31_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB31_13
        cmp eax, 73
        je cmm_LBB31_17
        cmp eax, 75
        je cmm_LBB31_5
        cmp eax, 83
        je cmm_LBB31_19
        cmp eax, 79
        je cmm_LBB31_16
        cmp eax, 80
        je cmm_LBB31_14
        cmp eax, 81
        je cmm_LBB31_18
        cmp eax, 82
        je cmm_LBB31_20
        cmp eax, 77
        jne cmm_LBB31_21
        mov al, -77
        jmp cmm_LBB31_22
cmm_LBB31_14:
        mov al, -79
        jmp cmm_LBB31_22
cmm_LBB31_13:
        mov al, -78
        jmp cmm_LBB31_22
cmm_LBB31_20:
        mov al, -71
        jmp cmm_LBB31_22
cmm_LBB31_18:
        mov al, -73
        jmp cmm_LBB31_22
cmm_LBB31_5:
        mov al, -80
        jmp cmm_LBB31_22
cmm_LBB31_21:
        xor eax, eax
        jmp cmm_LBB31_22
cmm_LBB31_16:
        mov al, -75
        jmp cmm_LBB31_22
cmm_LBB31_19:
        mov al, -74
        jmp cmm_LBB31_22
cmm_LBB31_15:
        mov al, -76
        jmp cmm_LBB31_22
cmm_LBB31_17:
        mov al, -72
        jmp cmm_LBB31_22
_ZL8Retrievei:
        test edi, edi
        js cmm_LBB32_10
        cmp dword[busy], 0
        jne cmm_LBB32_10
        cmp edi, dword[count]
        jge cmm_LBB32_10
        cmp dword[local_file], 0
        jne cmm_LBB32_10
        mov dword[selected], edi
        mov eax, dword[first]
        cmp edi, eax
        jge cmm_LBB32_6
        mov dword[first], edi
        mov eax, edi
cmm_LBB32_6:
        mov ecx, dword[visible]
        add eax, ecx
        cmp edi, eax
        jl cmm_LBB32_8
        mov eax, edi
        sub eax, ecx
        inc eax
        mov dword[first], eax
cmm_LBB32_8:
        or dword[loaded], -1
        and dword[_ZL10line_start], 0
        and dword[raw_size], 0
        and dword[scroll], 0
        mov eax, edi
        imul rax, rax, 100
        lea rcx, [entries]
        cmp dword[rax + rcx], 2097152
        jb cmm_LBB32_11
        lea rax, [cmm_L_str_58]
        mov qword[status_text], rax
cmm_LBB32_10:
        ret
cmm_LBB32_11:
        push rbp
        mov rbp, rsp
        lea rax, [cmm_L_str_59]
        mov qword[status_text], rax
        inc edi
        call _ZL4itoai
        lea rsi, [cmm_L_str_60]
        push 9
        pop rdi
        mov rdx, rax
        pop rbp
        jmp _ZL10GetRequestiPKcS0_
_ZL10GetRequestiPKcS0_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[_ZL4sent], 0
        mov ebx, edi
        xor ecx, ecx
        lea rax, [_ZL7request]
cmm_LBB33_1:
        mov dil, byte[rsi + rcx]
        test dil, dil
        je cmm_LBB33_3
        mov r8d, ecx
        inc rcx
        mov dword[_ZL7pending], ecx
        mov byte[r8 + rax], dil
        jmp cmm_LBB33_1
cmm_LBB33_3:
        test rdx, rdx
        je cmm_LBB33_8
        mov sil, 32
cmm_LBB33_5:
        mov edi, ecx
        mov byte[rdi + rax], sil
        mov sil, byte[rdx]
        test sil, sil
        je cmm_LBB33_7
        inc rdx
        lea edi, [rcx + 2]
        mov dword[_ZL7pending], edi
        inc ecx
        jmp cmm_LBB33_5
cmm_LBB33_7:
        inc ecx
cmm_LBB33_8:
        lea edx, [rcx + 1]
        mov esi, ecx
        mov byte[rsi + rax], 13
        add ecx, 2
        mov dword[_ZL7pending], ecx
        mov byte[rdx + rax], 10
        call cmm_ticks
        mov qword[_ZL13last_progress], rax
        mov dword[busy], 1
        mov dword[_ZL5stage], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11RefreshMailv:
        push rbp
        mov rbp, rsp
        and dword[_ZL6listed], 0
        and dword[count], 0
        lea rax, [cmm_L_str_61]
        and dword[selected], 0
        mov qword[status_text], rax
        and dword[first], 0
        or dword[loaded], -1
        lea rsi, [cmm_L_str_62]
        push 6
        pop rdi
        xor edx, edx
        pop rbp
        jmp _ZL10GetRequestiPKcS0_
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB35_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB35_1
        test edi, edi
        js cmm_LBB35_4
        inc rcx
        jmp cmm_LBB35_5
cmm_LBB35_4:
        mov byte[rcx], 45
cmm_LBB35_5:
        mov rax, rcx
        pop rbp
        ret
_ZL11mime_entityPKcjjP6Letterj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14d, r8d
        mov r13, rcx
        mov ebx, edx
        lea r15, [rbp - 168]
        mov qword[r15], 1
        and qword[r15 + 8], 0
        mov r12, rdi
        mov byte[r15 + 16], 0
        test r8d, r8d
        mov r8d, 0
        cmove r8, rcx
        mov rcx, r15
        call _ZL12mime_headersPKcjjP9mime_partP6Letter
        cmp dword[r15 + 8], 0
        je cmm_LBB36_2
cmm_LBB36_1:
        xor ecx, ecx
        jmp cmm_LBB36_32
cmm_LBB36_2:
        mov qword[rbp - 56], r13
        cmp dword[rbp - 168], 0
        je cmm_LBB36_4
        mov ecx, eax
        add r12, rcx
        mov esi, ebx
        sub esi, eax
        mov edx, dword[rbp - 156]
        mov rbx, qword[rbp - 56]
        add rbx, 896
        mov rdi, r12
        mov rcx, rbx
        xor r8d, r8d
        mov r9d, 65536
        call _ZL11mime_decodePKcjiPcjj
        mov rdi, rbx
        mov esi, eax
        call _ZL11mime_finishPcj
        push 1
        pop rcx
        jmp cmm_LBB36_32
cmm_LBB36_4:
        cmp dword[rbp - 164], 0
        sete dl
        cmp byte[rbp - 152], 0
        sete cl
        or cl, dl
        cmp r14d, 4
        setae dl
        or dl, cl
        mov ecx, 0
        jne cmm_LBB36_32
        mov r15d, r14d
        mov r14d, ebx
        lea rdi, [rbp - 152]
        mov ebx, eax
        call _ZL10cmm_lengthPKc
        mov r8d, ebx
        mov r13d, eax
        inc r15d
        mov dword[rbp - 48], r15d
        mov r15d, eax
        add r13d, 2
        lea rax, [r15 + 1]
        mov qword[rbp - 80], rax
        mov dword[rbp - 44], r14d
cmm_LBB36_6:
        cmp r8d, r14d
        jae cmm_LBB36_30
        mov ebx, r8d
        mov rdi, r12
        mov esi, r8d
        mov edx, r14d
        lea rcx, [rbp - 68]
        call _ZL9mime_linePKcjjPj
        mov r8d, eax
        mov eax, dword[rbp - 68]
        mov ecx, eax
        sub ecx, ebx
        cmp ecx, r13d
        jb cmm_LBB36_6
        mov ecx, ebx
        cmp byte[r12 + rcx], 45
        jne cmm_LBB36_6
        cmp byte[rcx + r12 + 1], 45
        jne cmm_LBB36_6
        lea ecx, [rbx + 2]
        xor edx, edx
cmm_LBB36_11:
        cmp r15, rdx
        je cmm_LBB36_14
        lea esi, [rcx + rdx]
        mov dil, byte[r12 + rsi]
        lea rsi, [rdx + 1]
        cmp dil, byte[rbp + rdx - 152]
        mov rdx, rsi
        je cmm_LBB36_11
        cmp dword[rbp - 80], esi
        jne cmm_LBB36_6
cmm_LBB36_14:
        lea ecx, [rbx + r13]
        mov edx, eax
        sub edx, ecx
        cmp edx, 2
        jb cmm_LBB36_15
        mov edx, ecx
        cmp byte[r12 + rdx], 45
        jne cmm_LBB36_15
        lea edx, [rcx + 1]
        lea esi, [rcx + 2]
        cmp byte[r12 + rdx], 45
        sete dil
        cmovne esi, ecx
        mov ecx, esi
        jmp cmm_LBB36_18
cmm_LBB36_15:
        xor edi, edi
cmm_LBB36_18:
        mov edx, ecx
        cmp ecx, eax
        cmovbe ecx, eax
cmm_LBB36_19:
        cmp rdx, rax
        jae cmm_LBB36_24
        movzx esi, byte[r12 + rdx]
        cmp esi, 32
        je cmm_LBB36_22
        cmp esi, 9
        jne cmm_LBB36_23
cmm_LBB36_22:
        inc rdx
        jmp cmm_LBB36_19
cmm_LBB36_23:
        mov ecx, edx
cmm_LBB36_24:
        cmp ecx, eax
        jne cmm_LBB36_6
        mov esi, dword[rbp - 44]
        cmp esi, ebx
        mov rcx, qword[rbp - 56]
        jae cmm_LBB36_29
        mov eax, dword[rbp - 48]
        lea edx, [rbx - 1]
        cmp edx, esi
        mov dword[rbp - 64], r8d
        mov dword[rbp - 60], edi
        jbe cmm_LBB36_28
        add ebx, -2
        cmp byte[r12 + rbx], 13
        cmove edx, ebx
cmm_LBB36_28:
        mov rdi, r12
        mov esi, dword[rbp - 44]
        mov r8d, eax
        call _ZL11mime_entityPKcjjP6Letterj
        mov ecx, eax
        mov eax, dword[rbp - 60]
        or al, cl
        mov r8d, dword[rbp - 64]
        mov dword[rbp - 44], r8d
        je cmm_LBB36_6
        jmp cmm_LBB36_32
cmm_LBB36_29:
        mov dword[rbp - 44], r8d
        test dil, dil
        jne cmm_LBB36_1
        jmp cmm_LBB36_6
cmm_LBB36_30:
        xor ecx, ecx
        mov esi, dword[rbp - 44]
        cmp esi, r14d
        mov r8d, dword[rbp - 48]
        jae cmm_LBB36_32
        mov rdi, r12
        mov edx, r14d
        mov rcx, qword[rbp - 56]
        call _ZL11mime_entityPKcjjP6Letterj
        mov ecx, eax
cmm_LBB36_32:
        mov eax, ecx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL12mime_headersPKcjjP9mime_partP6Letter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2120
        mov qword[rbp - 64], rcx
        mov r13d, edx
        mov r15d, esi
        mov r12, rdi
        lea rax, [r8 + 256]
        mov qword[rbp - 104], rax
        lea rax, [r8 + 512]
        mov qword[rbp - 96], rax
        mov qword[rbp - 80], r8
        lea rax, [r8 + 640]
        mov qword[rbp - 88], rax
        mov dword[rbp - 44], edx
cmm_LBB37_1:
        cmp r15d, r13d
        jae cmm_LBB37_2
        mov rdi, r12
        mov esi, r15d
        mov edx, r13d
        lea rcx, [rbp - 52]
        call _ZL9mime_linePKcjjPj
        mov ecx, dword[rbp - 52]
        cmp r15d, ecx
        je cmm_LBB37_3
        mov edi, r15d
        mov edx, ecx
        cmova edx, r15d
        mov rsi, rdi
cmm_LBB37_6:
        cmp rsi, rcx
        jae cmm_LBB37_10
        cmp byte[r12 + rsi], 58
        je cmm_LBB37_9
        inc rsi
        jmp cmm_LBB37_6
cmm_LBB37_9:
        mov edx, esi
cmm_LBB37_10:
        cmp edx, ecx
        jne cmm_LBB37_12
        mov r15d, eax
        jmp cmm_LBB37_1
cmm_LBB37_12:
        add rdi, r12
        mov qword[rbp - 72], rdi
        mov esi, edx
        sub esi, r15d
        mov dword[rbp - 48], esi
        inc edx
        xor r14d, r14d
        mov r15d, edx
cmm_LBB37_13:
        mov esi, r15d
        mov edx, ecx
        cmp r15d, ecx
        cmova ecx, r15d
        mov r15d, eax
cmm_LBB37_14:
        cmp rsi, rdx
        jae cmm_LBB37_19
        movzx eax, byte[r12 + rsi]
        cmp eax, 32
        je cmm_LBB37_17
        cmp eax, 9
        jne cmm_LBB37_18
cmm_LBB37_17:
        inc rsi
        jmp cmm_LBB37_14
cmm_LBB37_18:
        mov ecx, esi
cmm_LBB37_19:
        mov eax, ecx
cmm_LBB37_20:
        cmp rdx, rax
        jbe cmm_LBB37_28
        movzx ecx, byte[r12 + rdx - 1]
        cmp ecx, 32
        je cmm_LBB37_23
        cmp ecx, 9
        jne cmm_LBB37_24
cmm_LBB37_23:
        dec rdx
        jmp cmm_LBB37_20
cmm_LBB37_28:
        mov dword[rbp - 52], edx
cmm_LBB37_29:
        mov esi, r14d
cmm_LBB37_30:
        mov ecx, edx
        mov r14d, esi
cmm_LBB37_31:
        mov ebx, r14d
        cmp rax, rcx
        jae cmm_LBB37_34
        lea edx, [r14 + 1]
        cmp edx, 2047
        ja cmm_LBB37_34
        mov sil, byte[r12 + rax]
        inc rax
        mov byte[rbp + rbx - 2160], sil
        mov r14d, edx
        jmp cmm_LBB37_31
cmm_LBB37_34:
        cmp r15d, r13d
        je cmm_LBB37_35
        mov eax, r15d
        movzx eax, byte[r12 + rax]
        cmp eax, 32
        je cmm_LBB37_43
        cmp eax, 9
        jne cmm_LBB37_36
cmm_LBB37_43:
        mov rdi, r12
        mov esi, r15d
        mov edx, r13d
        lea rcx, [rbp - 52]
        call _ZL9mime_linePKcjjPj
        mov ecx, dword[rbp - 52]
        jmp cmm_LBB37_13
cmm_LBB37_24:
        mov dword[rbp - 52], edx
        test r14d, r14d
        je cmm_LBB37_25
        lea esi, [r14 + 1]
        cmp esi, 2047
        ja cmm_LBB37_29
        mov ecx, r14d
        mov byte[rbp + rcx - 2160], 32
        jmp cmm_LBB37_30
cmm_LBB37_25:
        xor esi, esi
        jmp cmm_LBB37_30
cmm_LBB37_35:
        mov r15d, r13d
cmm_LBB37_36:
        mov byte[rbp + rbx - 2160], 0
        xor r13d, r13d
        mov edx, dword[rbp - 48]
cmm_LBB37_37:
        cmp r13, rbx
        jae cmm_LBB37_44
        movzx eax, byte[rbp + r13 - 2160]
        cmp rax, 59
        ja cmm_LBB37_40
        mov rcx, 576460756598391296
        bt rcx, rax
        jb cmm_LBB37_44
cmm_LBB37_40:
        inc r13
        jmp cmm_LBB37_37
cmm_LBB37_44:
        mov rdi, qword[rbp - 72]
        mov esi, edx
        lea rdx, [cmm_L_str_65]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_99
        xor r13d, r13d
cmm_LBB37_46:
        cmp rbx, r13
        je cmm_LBB37_47
        movzx eax, byte[rbp + r13 - 2160]
        cmp rax, 59
        ja cmm_LBB37_52
        mov rcx, 576460756598391296
        bt rcx, rax
        jb cmm_LBB37_48
cmm_LBB37_52:
        inc r13
        jmp cmm_LBB37_46
cmm_LBB37_99:
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_66]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_101
        lea rdi, [rbp - 2160]
        mov esi, r13d
        lea rdx, [cmm_L_str_67]
        call _ZL10mime_equalPKcjS0_
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 8], eax
        jmp cmm_LBB37_54
cmm_LBB37_47:
        mov r13d, r14d
cmm_LBB37_48:
        lea rdi, [rbp - 2160]
        mov esi, r13d
        lea rdx, [cmm_L_str_75]
        call _ZL10mime_equalPKcjS0_
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        cmp r13d, 10
        jbe cmm_LBB37_49
        lea rdi, [rbp - 2160]
        push 10
        pop rsi
        lea rdx, [cmm_L_str_76]
        call _ZL10mime_equalPKcjS0_
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 4], eax
        mov byte[rcx + 16], 0
        test eax, eax
        je cmm_LBB37_54
cmm_LBB37_55:
        cmp r13d, r14d
        jae cmm_LBB37_54
        mov eax, r13d
cmm_LBB37_57:
        inc r13d
        cmp rbx, rax
        je cmm_LBB37_54
        cmp byte[rbp + rax - 2160], 59
        je cmm_LBB37_60
        inc rax
        jmp cmm_LBB37_57
cmm_LBB37_60:
        inc eax
        cmp r14d, eax
        cmova eax, r14d
cmm_LBB37_61:
        cmp r13d, r14d
        jae cmm_LBB37_62
        mov ecx, r13d
        movzx edx, byte[rbp + rcx - 2160]
        cmp edx, 32
        je cmm_LBB37_65
        cmp edx, 9
        jne cmm_LBB37_66
cmm_LBB37_65:
        inc r13d
        jmp cmm_LBB37_61
cmm_LBB37_62:
        mov ecx, eax
        jmp cmm_LBB37_67
cmm_LBB37_66:
        mov eax, r13d
cmm_LBB37_67:
        cmp eax, r14d
        mov r8d, r14d
        cmova r8d, eax
        mov rdx, rcx
        mov rdi, 2882303765812085248
cmm_LBB37_68:
        cmp rdx, rbx
        jae cmm_LBB37_73
        movzx esi, byte[rbp + rdx - 2160]
        cmp rsi, 61
        ja cmm_LBB37_71
        bt rdi, rsi
        jb cmm_LBB37_72
cmm_LBB37_71:
        inc rdx
        jmp cmm_LBB37_68
cmm_LBB37_72:
        mov r8d, edx
cmm_LBB37_73:
        lea rdi, [rcx + rbp]
        add rdi, -2160
        mov esi, r8d
        sub esi, eax
        lea rdx, [cmm_L_str_77]
        mov r13, r8
        call _ZL10mime_equalPKcjS0_
        mov r9, r13
        mov ecx, r9d
        cmp r9d, r14d
        cmovbe r9d, r14d
cmm_LBB37_74:
        cmp rcx, rbx
        jae cmm_LBB37_79
        movzx edx, byte[rbp + rcx - 2160]
        cmp edx, 32
        je cmm_LBB37_77
        cmp edx, 9
        jne cmm_LBB37_78
cmm_LBB37_77:
        inc rcx
        jmp cmm_LBB37_74
cmm_LBB37_78:
        mov r9d, ecx
cmm_LBB37_79:
        mov r13d, r14d
        cmp r9d, r14d
        je cmm_LBB37_55
        mov ecx, r9d
        cmp byte[rbp + rcx - 2160], 61
        mov r13d, r9d
        jne cmm_LBB37_55
        lea r13d, [r9 + 1]
        cmp r14d, r13d
        lea rdx, [rbp + r13 - 2160]
        cmova r13d, r14d
        add r9d, 2
cmm_LBB37_82:
        lea esi, [r9 - 1]
        xor ecx, ecx
        cmp esi, r14d
        jae cmm_LBB37_83
        mov dil, byte[rdx]
        cmp dil, 32
        je cmm_LBB37_86
        movzx r8d, dil
        cmp r8d, 9
        jne cmm_LBB37_87
cmm_LBB37_86:
        inc r9d
        inc rdx
        jmp cmm_LBB37_82
cmm_LBB37_83:
        xor edx, edx
        jmp cmm_LBB37_88
cmm_LBB37_87:
        cmp dil, 34
        sete dl
        cmove esi, r9d
        mov r13d, esi
cmm_LBB37_88:
        cmp r13d, r14d
        jae cmm_LBB37_97
        mov esi, r13d
        movzx esi, byte[rbp + rsi - 2160]
        test dl, dl
        je cmm_LBB37_92
        cmp esi, 34
        je cmm_LBB37_97
        cmp esi, 92
        sete sil
        mov edi, r14d
        sub edi, r13d
        cmp edi, 2
        setae dil
        and dil, sil
        movzx esi, dil
        add r13d, esi
        jmp cmm_LBB37_94
cmm_LBB37_92:
        cmp esi, 59
        ja cmm_LBB37_94
        mov esi, esi
        mov rdi, 576460756598391296
        bt rdi, rsi
        jb cmm_LBB37_97
cmm_LBB37_94:
        cmp ecx, 70
        setb sil
        and sil, al
        cmp sil, 1
        jne cmm_LBB37_96
        mov esi, r13d
        mov sil, byte[rbp + rsi - 2160]
        mov edi, ecx
        mov r8, qword[rbp - 64]
        mov byte[r8 + rdi + 16], sil
cmm_LBB37_96:
        inc ecx
        inc r13d
        jmp cmm_LBB37_88
cmm_LBB37_97:
        test eax, eax
        mov rax, qword[rbp - 64]
        je cmm_LBB37_55
        cmp ecx, 71
        mov edx, 0
        cmovae ecx, edx
        mov byte[rax + rcx + 16], 0
        jmp cmm_LBB37_54
cmm_LBB37_49:
        and dword[rcx + 4], 0
        mov byte[rcx + 16], 0
cmm_LBB37_54:
        mov r13d, dword[rbp - 44]
        jmp cmm_LBB37_1
cmm_LBB37_101:
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_68]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_106
        lea rbx, [rbp - 2160]
        mov rdi, rbx
        mov esi, r13d
        lea rdx, [cmm_L_str_69]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_104
        mov rax, qword[rbp - 64]
        mov dword[rax + 12], 98
        jmp cmm_LBB37_54
cmm_LBB37_106:
        cmp qword[rbp - 80], 0
        mov r13d, dword[rbp - 44]
        je cmm_LBB37_1
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_71]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_109
        lea rdi, [rbp - 2160]
        mov esi, r14d
        mov rdx, qword[rbp - 80]
        jmp cmm_LBB37_115
cmm_LBB37_104:
        mov rdi, rbx
        mov esi, r13d
        lea rdx, [cmm_L_str_70]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_54
        mov rax, qword[rbp - 64]
        mov dword[rax + 12], 112
        jmp cmm_LBB37_54
cmm_LBB37_109:
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_72]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_111
        lea rdi, [rbp - 2160]
        mov esi, r14d
        mov rdx, qword[rbp - 104]
cmm_LBB37_115:
        mov ecx, 256
cmm_LBB37_116:
        call _ZL11mime_headerPKcjPcj
        jmp cmm_LBB37_1
cmm_LBB37_111:
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_73]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_113
        lea rdi, [rbp - 2160]
        mov esi, r14d
        mov rdx, qword[rbp - 96]
        mov ecx, 128
        jmp cmm_LBB37_116
cmm_LBB37_113:
        mov rdi, rbx
        mov esi, dword[rbp - 48]
        lea rdx, [cmm_L_str_74]
        call _ZL10mime_equalPKcjS0_
        test eax, eax
        je cmm_LBB37_1
        lea rdi, [rbp - 2160]
        mov esi, r14d
        mov rdx, qword[rbp - 88]
        jmp cmm_LBB37_115
cmm_LBB37_2:
        mov eax, r15d
cmm_LBB37_3:
        add rsp, 2120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11mime_decodePKcjiPcjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, r8d
        mov r8, rcx
        mov r10, rdi
        mov r11d, edx
        and r11d, -2
        xor r14d, r14d
        push 63
        pop rdi
        xor r12d, r12d
        mov qword[rbp - 48], 0
cmm_LBB38_1:
        mov ecx, esi
        sub ecx, r14d
        jbe cmm_LBB38_37
        lea r13d, [rbx + 1]
        cmp r13d, r9d
        jae cmm_LBB38_37
        mov r15d, r14d
        movzx eax, byte[r10 + r15]
        cmp edx, 98
        jne cmm_LBB38_9
        cmp eax, 61
        je cmm_LBB38_37
        lea ecx, [rax - 65]
        cmp ecx, 26
        jb cmm_LBB38_20
        lea ecx, [rax - 97]
        cmp cl, 25
        ja cmm_LBB38_15
        add eax, -71
        jmp cmm_LBB38_8
cmm_LBB38_9:
        cmp r11d, 112
        mov dword[rbp - 52], r12d
        jne cmm_LBB38_29
        cmp eax, 95
        mov edi, eax
        push 32
        pop r12
        cmove edi, r12d
        cmp edx, 113
        cmove eax, edi
        cmp eax, 61
        jne cmm_LBB38_28
        mov r12b, 61
        cmp ecx, 2
        jb cmm_LBB38_34
        movsx edi, byte[r10 + r15 + 1]
        cmp edi, 10
        jne cmm_LBB38_23
        inc r15
cmm_LBB38_14:
        mov r13d, ebx
        push 63
        pop rdi
        mov r12d, dword[rbp - 52]
        jmp cmm_LBB38_32
cmm_LBB38_15:
        lea ecx, [rax - 48]
        cmp cl, 9
        ja cmm_LBB38_17
        add eax, 4
cmm_LBB38_8:
        mov ecx, eax
cmm_LBB38_20:
        shl r12d, 6
        or r12d, ecx
        mov rcx, qword[rbp - 48]
        lea eax, [rcx + 6]
        cmp eax, 8
        jae cmm_LBB38_22
        mov r15d, r14d
        mov ecx, eax
        mov r13d, ebx
        jmp cmm_LBB38_36
cmm_LBB38_22:
        add ecx, -2
        mov dword[rbp - 52], r12d
        mov eax, r12d
        mov qword[rbp - 48], rcx
        shr eax, cl
        movzx eax, al
        jmp cmm_LBB38_29
cmm_LBB38_17:
        push 62
        pop rcx
        cmp eax, 43
        je cmm_LBB38_20
        cmp eax, 47
        jne cmm_LBB38_31
        mov ecx, edi
        jmp cmm_LBB38_20
cmm_LBB38_23:
        cmp ecx, 2
        je cmm_LBB38_34
        lea r15d, [r14 + 2]
        cmp dil, 13
        jne cmm_LBB38_26
        cmp byte[r10 + r15], 10
        je cmm_LBB38_14
cmm_LBB38_26:
        mov dword[rbp - 56], r11d
        mov dword[rbp - 60], esi
        mov dword[rbp - 64], edx
        mov qword[rbp - 96], r8
        mov dword[rbp - 68], r9d
        mov qword[rbp - 80], r10
        call _ZL8mime_hexi
        mov dword[rbp - 84], eax
        mov rax, qword[rbp - 80]
        movsx edi, byte[rax + r15]
        call _ZL8mime_hexi
        mov edx, dword[rbp - 84]
        mov ecx, eax
        or ecx, edx
        js cmm_LBB38_33
        shl edx, 4
        add eax, edx
        mov r14d, r15d
        mov r9d, dword[rbp - 68]
        mov r8, qword[rbp - 96]
        mov edx, dword[rbp - 64]
        mov esi, dword[rbp - 60]
        mov r10, qword[rbp - 80]
        mov r11d, dword[rbp - 56]
cmm_LBB38_28:
        push 63
        pop rdi
cmm_LBB38_29:
        mov r12d, edi
        test eax, eax
        je cmm_LBB38_35
        mov r12d, eax
        jmp cmm_LBB38_35
cmm_LBB38_31:
        mov r15d, r14d
        mov r13d, ebx
cmm_LBB38_32:
        mov rcx, qword[rbp - 48]
        jmp cmm_LBB38_36
cmm_LBB38_33:
        mov r9d, dword[rbp - 68]
        mov r8, qword[rbp - 96]
        mov edx, dword[rbp - 64]
        mov esi, dword[rbp - 60]
        mov r10, qword[rbp - 80]
        mov r11d, dword[rbp - 56]
cmm_LBB38_34:
        push 63
        pop rdi
cmm_LBB38_35:
        mov rcx, qword[rbp - 48]
        mov eax, ebx
        mov byte[r8 + rax], r12b
        mov r15d, r14d
        mov r12d, dword[rbp - 52]
cmm_LBB38_36:
        mov qword[rbp - 48], rcx
        inc r15d
        mov r14d, r15d
        mov ebx, r13d
        jmp cmm_LBB38_1
cmm_LBB38_37:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11mime_finishPcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ecx, ecx
        push 4
        pop rax
        push 2
        pop rdx
        push 1
        pop r15
        mov dword[rbp - 44], esi
cmm_LBB39_1:
        mov r11d, esi
        sub r11d, ecx
        jbe cmm_LBB39_15
        mov r10d, ecx
        mov bl, byte[rdi + r10]
        test bl, bl
        js cmm_LBB39_4
        inc ecx
        jmp cmm_LBB39_1
cmm_LBB39_4:
        mov dword[rbp - 48], ecx
        lea r9d, [rbx + 62]
        cmp r9b, 51
        setb r12b
        cmp bl, -16
        mov r14d, eax
        sbb r14d, 0
        cmp bl, -32
        cmovb r14d, edx
cmm_LBB39_5:
        test r12b, 1
        je cmm_LBB39_12
        cmp r15, r14
        jae cmm_LBB39_12
        cmp r15, r11
        jae cmm_LBB39_8
        lea r9d, [r10 + r15]
        mov r9b, byte[rdi + r9]
        cmp r9b, -64
        setl r12b
        cmp r15, 1
        jne cmm_LBB39_11
        cmp r9b, -64
        setl r13b
        cmp bl, -12
        setne al
        cmp bl, -16
        setne dl
        cmp bl, -19
        setne r12b
        cmp bl, -32
        setne r8b
        cmp r9b, -96
        setae cl
        setb sil
        or cl, r8b
        or sil, r12b
        and sil, cl
        cmp r9b, -112
        setae cl
        setb r12b
        or cl, dl
        or r12b, al
        and r12b, cl
        and r12b, sil
        and r12b, r13b
cmm_LBB39_11:
        inc r15
        jmp cmm_LBB39_5
cmm_LBB39_12:
        test r12b, 1
        mov esi, dword[rbp - 44]
        mov eax, dword[rbp - 48]
        jne cmm_LBB39_14
        mov byte[rdi + r10], 63
        push 1
        pop rcx
        mov r14d, ecx
cmm_LBB39_14:
        add r14d, eax
        mov ecx, r14d
        push 4
        pop rax
        push 2
        pop rdx
        push 1
        pop r15
        jmp cmm_LBB39_1
cmm_LBB39_8:
        mov byte[rdi + r10], 0
cmm_LBB39_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB39_15:
        mov eax, esi
        mov byte[rdi + rax], 0
        jmp cmm_LBB39_16
_ZL9mime_linePKcjjPj:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov edx, esi
        mov r8d, eax
        cmp eax, esi
        cmovbe eax, esi
cmm_LBB40_1:
        cmp rdx, r8
        jae cmm_LBB40_5
        cmp byte[rdi + rdx], 10
        je cmm_LBB40_4
        inc rdx
        jmp cmm_LBB40_1
cmm_LBB40_4:
        mov eax, edx
cmm_LBB40_5:
        cmp eax, esi
        jbe cmm_LBB40_7
        lea esi, [rax - 1]
        cmp byte[rdi + rsi], 13
        je cmm_LBB40_8
cmm_LBB40_7:
        mov esi, eax
cmm_LBB40_8:
        cmp rdx, r8
        mov dword[rcx], esi
        adc eax, 0
        pop rbp
        ret
_ZL10mime_equalPKcjS0_:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor esi, esi
cmm_LBB41_1:
        cmp rcx, rsi
        je cmm_LBB41_4
        movsx r8d, byte[rdx + rsi]
        xor eax, eax
        test r8d, r8d
        je cmm_LBB41_5
        movsx r9d, byte[rdi + rsi]
        lea r10d, [r9 - 65]
        lea r11d, [r9 + 32]
        cmp r10d, 26
        cmovae r11d, r9d
        inc rsi
        cmp r11d, r8d
        je cmm_LBB41_1
        jmp cmm_LBB41_5
cmm_LBB41_4:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
cmm_LBB41_5:
        pop rbp
        ret
_ZL11mime_headerPKcjPcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov rbx, rdx
        mov r15d, esi
        mov r12, rdi
        mov r13d, esi
        xor eax, eax
        mov dil, 1
        mov r11, -9223372032559808000
        xor ecx, ecx
cmm_LBB42_1:
        mov r8d, eax
        cmp ecx, r15d
        jae cmm_LBB42_33
        lea eax, [r8 + 1]
        cmp eax, r14d
        jae cmm_LBB42_33
        mov esi, ecx
        mov edx, ecx
        test dil, 1
        jne cmm_LBB42_10
        mov rdx, rsi
cmm_LBB42_5:
        cmp r13, rdx
        je cmm_LBB42_9
        movzx edi, byte[r12 + rdx]
        cmp edi, 32
        je cmm_LBB42_8
        cmp edi, 9
        jne cmm_LBB42_10
cmm_LBB42_8:
        inc rdx
        jmp cmm_LBB42_5
cmm_LBB42_9:
        mov edx, r13d
cmm_LBB42_10:
        mov edi, r15d
        sub edi, edx
        cmp edi, 7
        jb cmm_LBB42_32
        mov edi, edx
        cmp byte[r12 + rdi], 61
        jne cmm_LBB42_32
        lea edi, [rdx + 1]
        cmp byte[r12 + rdi], 63
        jne cmm_LBB42_32
        add edx, 2
        cmp r15d, edx
        mov r9d, edx
        cmova r9d, r15d
        mov rdi, rdx
cmm_LBB42_14:
        cmp rdi, r13
        jae cmm_LBB42_19
        movzx r10d, byte[r12 + rdi]
        cmp r10, 63
        ja cmm_LBB42_17
        bt r11, r10
        jb cmm_LBB42_18
cmm_LBB42_17:
        inc rdi
        jmp cmm_LBB42_14
cmm_LBB42_18:
        mov r9d, edi
cmm_LBB42_19:
        cmp r9d, edx
        setbe dl
        mov edi, r15d
        sub edi, r9d
        cmp edi, 5
        setb dil
        or dil, dl
        jne cmm_LBB42_32
        mov edi, r9d
        cmp byte[r12 + rdi], 63
        jne cmm_LBB42_32
        lea edx, [r9 + 2]
        cmp byte[r12 + rdx], 63
        jne cmm_LBB42_32
        add rdi, r12
        lea edx, [r9 + 1]
        movsx r10d, byte[r12 + rdx]
        lea r11d, [r10 - 65]
        lea edx, [r10 + 32]
        cmp r11d, 26
        cmovae edx, r10d
        lea r10d, [r9 + 3]
        cmp r15d, r10d
        mov r11d, r10d
        cmova r11d, r15d
        mov qword[rbp - 48], r11
cmm_LBB42_23:
        cmp r10, r13
        jae cmm_LBB42_27
        cmp byte[r12 + r10], 63
        je cmm_LBB42_26
        inc r10
        jmp cmm_LBB42_23
cmm_LBB42_26:
        mov qword[rbp - 48], r10
cmm_LBB42_27:
        cmp edx, 113
        mov r11, -9223372032559808000
        je cmm_LBB42_29
        cmp edx, 98
        jne cmm_LBB42_32
cmm_LBB42_29:
        mov r10d, r15d
        sub r10d, dword[rbp - 48]
        cmp r10d, 2
        jb cmm_LBB42_32
        mov r10, qword[rbp - 48]
        inc r10d
        cmp byte[r12 + r10], 61
        jne cmm_LBB42_32
        add rdi, 3
        mov rax, qword[rbp - 48]
        mov esi, eax
        sub esi, r9d
        add esi, -3
        mov rcx, rbx
        mov r9d, r14d
        call _ZL11mime_decodePKcjiPcjj
        mov r11, -9223372032559808000
        mov rcx, qword[rbp - 48]
        add ecx, 2
        xor edi, edi
        jmp cmm_LBB42_1
cmm_LBB42_32:
        inc ecx
        mov dl, byte[r12 + rsi]
        mov esi, r8d
        mov byte[rbx + rsi], dl
        mov dil, 1
        jmp cmm_LBB42_1
cmm_LBB42_33:
        mov rdi, rbx
        mov esi, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL11mime_finishPcj
_ZL8mime_hexi:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb cmm_LBB43_2
        lea eax, [rdi - 65]
        lea ecx, [rdi + 32]
        cmp eax, 26
        cmovae ecx, edi
        lea eax, [rcx - 97]
        add ecx, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, ecx
cmm_LBB43_2:
        pop rbp
        ret
_ZL17scrollbar_v_mousem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL13scroll_canvasv
        mov rax, qword[_ZL10cmm_scroll+16]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
_ZL13scroll_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _ZL10cmm_canvasv
        cmp qword[_ZL10cmm_scroll], 0
        jne cmm_LBB45_5
        mov rbx, qword[_ZL7cmm_box]
        lea rsi, [cmm_L_str_78]
        lea rdx, [_ZL10cmm_scroll]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB45_6
        lea rsi, [cmm_L_str_79]
        lea rdx, [_ZL10cmm_scroll+8]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB45_6
        lea rsi, [cmm_L_str_80]
        lea rdx, [_ZL10cmm_scroll+16]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB45_6
        lea rsi, [cmm_L_str_81]
        lea rdx, [_ZL10cmm_scroll+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB45_6
cmm_LBB45_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB45_6:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_:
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
        jle cmm_LBB46_2
        mov qword[rbx], rax
cmm_LBB46_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_:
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
        jle cmm_LBB47_2
        mov qword[rbx], rax
cmm_LBB47_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL12DrawPathUTF8iiiijPKcij:
        push rbp
        mov rbp, rsp
        sub rsp, 4160
        test r8, r8
        je cmm_LBB48_8
        mov dword[rbp - 56], 1
        mov word[rbp - 52], si
        mov word[rbp - 50], di
        mov word[rbp - 48], 8
        mov word[rbp - 46], dx
        mov qword[rbp - 44], 1
        mov dword[rbp - 36], ecx
        and dword[rbp - 32], 0
        mov qword[rbp - 24], r8
        lea rax, [rbp - 4160]
        mov qword[rbp - 16], rax
        mov rax, 17592186044416
        mov qword[rbp - 8], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB48_4
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_95]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB48_9
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB48_4:
        lea rdi, [rbp - 56]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB48_7
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_96]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB48_9
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB48_7:
        lea rdi, [rbp - 56]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
cmm_LBB48_8:
        add rsp, 4160
        pop rbp
        ret
cmm_LBB48_9:
        call _ZL11ExitProcessv
_ZL12DrawScrollerRN9NativeBox10scroll_barEiiiii:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov word[rdi + 6], si
        mov word[rdi + 4], dx
        mov dword[rdi + 24], ecx
        mov dword[rdi + 16], r8d
        mov dword[rdi + 20], r9d
        cmp r8d, r9d
        jle cmm_LBB49_1
        mov dword[rbx + 80], 1
        call _ZL13scroll_canvasv
        mov rax, qword[_ZL10cmm_scroll]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_LBB49_1:
        and word[rbx + 46], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 80,79,80,51,32,119,105,116,104,111,117,116,32,84,76,83,46,32,85,115,101,32,97,32,116,114,117,115,116,101,100,32,116,101,115,116,32,115,101,114,118,101,114,32,111,110,108,121,46,0
cmm_L_str_1:
        db 79,112,116,105,111,110,115,32,45,32,69,109,97,105,108,32,99,108,105,101,110,116,32,76,105,122,97,0
cmm_L_str_2:
        db 76,111,103,105,110,32,45,32,69,109,97,105,108,32,99,108,105,101,110,116,32,76,105,122,97,0
cmm_L_str_3:
        db 78,101,116,119,111,114,107,32,115,101,116,116,105,110,103,115,0
cmm_L_str_4:
        db 91,120,93,32,65,117,116,111,109,97,116,105,99,32,99,111,110,102,105,103,117,114,97,116,105,111,110,0
cmm_L_str_5:
        db 91,32,93,32,65,117,116,111,109,97,116,105,99,32,99,111,110,102,105,103,117,114,97,116,105,111,110,0
cmm_L_str_6:
        db 80,79,80,32,115,101,114,118,101,114,32,97,100,100,114,101,115,115,58,0
cmm_L_str_7:
        db 80,79,80,32,115,101,114,118,101,114,32,112,111,114,116,58,0
cmm_L_str_8:
        db 65,112,112,108,121,0
cmm_L_str_9:
        db 89,111,117,114,32,69,109,97,105,108,58,0
cmm_L_str_10:
        db 80,97,115,115,119,111,114,100,58,0
cmm_L_str_11:
        db 83,101,116,116,105,110,103,115,0
cmm_L_str_12:
        db 83,116,111,112,0
cmm_L_str_13:
        db 69,110,116,101,114,32,62,0
cmm_L_str_14:
        db 80,79,80,51,32,119,105,116,104,111,117,116,32,84,76,83,46,32,80,97,115,115,119,111,114,100,32,115,101,110,116,32,105,110,32,112,108,97,105,110,32,116,101,120,116,32,97,110,100,32,110,101,118,101,114,32,115,97,118,101,100,46,0
cmm_L_str_15:
        db 81,85,73,84,13,10,0
cmm_L_str_16:
        db 68,105,115,99,111,110,110,101,99,116,101,100,46,0
cmm_L_str_17:
        db 69,110,116,101,114,32,121,111,117,114,32,101,109,97,105,108,32,97,100,100,114,101,115,115,32,97,110,100,32,112,97,115,115,119,111,114,100,46,0
cmm_L_str_18:
        db 73,110,118,97,108,105,100,32,101,109,97,105,108,32,97,100,100,114,101,115,115,46,0
cmm_L_str_19:
        db 73,110,118,97,108,105,100,32,112,97,115,115,119,111,114,100,46,0
cmm_L_str_20:
        db 67,104,101,99,107,32,116,104,101,32,80,79,80,32,115,101,114,118,101,114,32,97,110,100,32,112,111,114,116,46,0
cmm_L_str_21:
        db 73,110,118,97,108,105,100,32,80,79,80,32,115,101,114,118,101,114,32,110,97,109,101,46,0
cmm_L_str_22:
        db 112,111,112,46,103,109,97,105,108,46,99,111,109,0
cmm_L_str_23:
        db 84,76,83,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,32,78,111,32,99,114,101,100,101,110,116,105,97,108,115,32,115,101,110,116,46,0
cmm_L_str_24:
        db 82,101,115,111,108,118,105,110,103,32,115,101,114,118,101,114,46,46,46,0
cmm_L_str_25:
        db 67,111,110,110,101,99,116,105,111,110,32,116,105,109,101,100,32,111,117,116,46,0
cmm_L_str_26:
        db 67,111,110,110,101,99,116,105,111,110,32,102,97,105,108,101,100,46,0
cmm_L_str_27:
        db 87,97,105,116,105,110,103,32,102,111,114,32,115,101,114,118,101,114,46,46,46,0
cmm_L_str_28:
        db 83,101,110,100,32,102,97,105,108,101,100,46,0
cmm_L_str_29:
        db 67,111,110,110,101,99,116,105,111,110,32,99,108,111,115,101,100,32,98,121,32,115,101,114,118,101,114,46,0
cmm_L_str_30:
        db 76,105,122,97,0
cmm_L_str_31:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,46,0
cmm_L_str_32:
        db 67,97,110,110,111,116,32,111,112,101,110,32,108,101,116,116,101,114,46,32,67,104,111,111,115,101,32,97,110,32,69,77,76,32,102,105,108,101,32,115,109,97,108,108,101,114,32,116,104,97,110,32,50,32,77,105,66,46,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_33:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_34:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_35:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_36:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_37:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_38:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_39:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_40:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_41:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_42:
        db 67,97,110,110,111,116,32,114,101,115,111,108,118,101,32,80,79,80,32,115,101,114,118,101,114,46,0
cmm_L_str_43:
        db 67,97,110,110,111,116,32,111,112,101,110,32,80,79,80,32,99,111,110,110,101,99,116,105,111,110,46,0
cmm_L_str_44:
        db 67,111,110,110,101,99,116,105,110,103,46,46,46,0
cmm_L_str_45:
        db 76,101,116,116,101,114,32,116,111,111,32,108,97,114,103,101,46,0
cmm_L_str_46:
        db 73,110,118,97,108,105,100,32,115,101,114,118,101,114,32,114,101,115,112,111,110,115,101,46,0
cmm_L_str_47:
        db 73,110,99,111,109,112,108,101,116,101,32,109,97,105,108,32,108,105,115,116,46,0
cmm_L_str_48:
        db 77,97,105,108,98,111,120,32,101,109,112,116,121,46,0
cmm_L_str_49:
        db 73,110,118,97,108,105,100,32,109,97,105,108,32,108,105,115,116,46,0
cmm_L_str_50:
        db 67,97,110,110,111,116,32,114,101,116,114,105,101,118,101,32,108,101,116,116,101,114,46,0
cmm_L_str_51:
        db 76,111,103,105,110,32,102,97,105,108,101,100,46,0
cmm_L_str_52:
        db 80,79,80,32,115,101,114,118,101,114,32,101,114,114,111,114,46,0
cmm_L_str_53:
        db 85,83,69,82,0
cmm_L_str_54:
        db 80,65,83,83,0
cmm_L_str_55:
        db 73,110,118,97,108,105,100,32,109,97,105,108,98,111,120,32,115,105,122,101,32,40,50,48,52,56,32,109,101,115,115,97,103,101,115,32,109,97,120,105,109,117,109,41,46,0
cmm_L_str_56:
        db 82,101,99,101,105,118,105,110,103,32,109,97,105,108,32,108,105,115,116,46,46,46,0
cmm_L_str_57:
        db 76,73,83,84,0
cmm_L_str_58:
        db 76,101,116,116,101,114,32,116,111,111,32,108,97,114,103,101,32,40,50,32,77,105,66,32,108,105,109,105,116,41,46,0
cmm_L_str_59:
        db 82,101,99,101,105,118,105,110,103,32,108,101,116,116,101,114,46,46,46,0
cmm_L_str_60:
        db 82,69,84,82,0
cmm_L_str_61:
        db 67,111,117,110,116,105,110,103,32,109,97,105,108,46,46,46,0
cmm_L_str_62:
        db 83,84,65,84,0
cmm_L_str_63:
        db 76,111,99,97,108,32,108,101,116,116,101,114,0
cmm_L_str_64:
        db 82,101,97,100,121,0
cmm_L_str_65:
        db 99,111,110,116,101,110,116,45,116,121,112,101,0
cmm_L_str_66:
        db 99,111,110,116,101,110,116,45,100,105,115,112,111,115,105,116,105,111,110,0
cmm_L_str_67:
        db 97,116,116,97,99,104,109,101,110,116,0
cmm_L_str_68:
        db 99,111,110,116,101,110,116,45,116,114,97,110,115,102,101,114,45,101,110,99,111,100,105,110,103,0
cmm_L_str_69:
        db 98,97,115,101,54,52,0
cmm_L_str_70:
        db 113,117,111,116,101,100,45,112,114,105,110,116,97,98,108,101,0
cmm_L_str_71:
        db 102,114,111,109,0
cmm_L_str_72:
        db 116,111,0
cmm_L_str_73:
        db 100,97,116,101,0
cmm_L_str_74:
        db 115,117,98,106,101,99,116,0
cmm_L_str_75:
        db 116,101,120,116,47,112,108,97,105,110,0
cmm_L_str_76:
        db 109,117,108,116,105,112,97,114,116,47,0
cmm_L_str_77:
        db 98,111,117,110,100,97,114,121,0
cmm_L_str_78:
        db 115,99,114,111,108,108,98,97,114,95,118,95,100,114,97,119,0
cmm_L_str_79:
        db 115,99,114,111,108,108,98,97,114,95,104,95,100,114,97,119,0
cmm_L_str_80:
        db 115,99,114,111,108,108,98,97,114,95,118,95,109,111,117,115,101,0
cmm_L_str_81:
        db 115,99,114,111,108,108,98,97,114,95,104,95,109,111,117,115,101,0
        align 16
cmm_L__const__ZL10SaveLetterv_path:
        db 47,77,65,73,76,48,48,48,48,46,69,77,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
cmm_L_str_82:
        db 76,101,116,116,101,114,32,115,97,118,101,100,46,0
cmm_L_str_83:
        db 47,83,89,83,47,84,73,78,89,80,65,68,0
cmm_L_str_84:
        db 67,97,110,110,111,116,32,115,97,118,101,32,108,101,116,116,101,114,46,0
cmm_L_str_85:
        db 77,97,105,108,32,66,111,120,32,45,32,69,109,97,105,108,32,99,108,105,101,110,116,32,76,105,122,97,0
cmm_L_str_86:
        db 71,101,116,32,109,97,105,108,0
cmm_L_str_87:
        db 83,97,118,101,32,108,101,116,116,101,114,0
cmm_L_str_88:
        db 60,32,69,120,105,116,0
        align 16
_ZL12letter_icons:
        db 0,1,2,3,4,4,4,4,4,4,4,4,4,4,3,2,1,0,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,8,5,0,0,9,10,11,12,13,14,14,14,14,14,14,15,12,16,17,9,0,0,18,19,20,21,22,23,23,23,23,23,23,22,24,25,19,18,0,0,26,27,16,28,29,30,31,31,31,31,8,32,9,16,27,26,0,0,33,34,34,29,35,29,36,16,16,36,32,2,37,38,39,33,0,0,40,32,32,32,41,42,37,32,32,32,43,41,32,32,44,40,0,0,45,32,21,46,47,48,4,49,50,51,48,52,53,29,32,45,0,0,54,29,55,49,48,31,39,39,39,38,31,22,56,17,29,54,0,0,57,55,40,58,59,16,16,16,16,16,16,31,30,60,17,57,0,0,61,2,36,11,32,37,62,62,62,62,21,37,16,63,1,64,0,0,65,66,64,61,61,64,64,64,64,64,64,61,61,64,67,65,0,0,1,2,3,4,4,4,4,4,4,4,4,4,4,3,2,1,0,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,8,5,0,0,9,10,11,12,68,68,14,14,14,14,14,15,12,16,17,9,0,0,18,19,20,21,68,69,68,23,23,23,23,22,24,25,19,18,0,68,68,68,68,68,68,70,71,68,31,31,8,32,9,16,27,26,0,68,72,73,73,73,74,75,76,69,68,36,32,2,37,38,39,33,0,68,77,77,77,77,78,79,80,81,68,32,43,41,32,32,44,40,0,82,83,68,68,68,68,84,85,68,50,51,48,52,53,29,32,45,0,0,54,29,55,49,68,77,68,39,39,38,31,22,56,17,29,54,0,0,57,55,40,58,68,68,16,16,16,16,16,31,30,60,17,57,0,0,61,2,36,11,32,37,62,62,62,62,21,37,16,63,1,64,0,0,65,66,64,61,61,64,64,64,64,64,64,61,61,64,67,65,0,0,1,2,3,4,4,4,4,4,4,4,4,4,4,3,2,1,0,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,8,5,0,0,9,10,11,12,13,14,14,14,14,14,14,15,86,86,17,9,0,0,18,19,20,21,22,23,23,23,23,23,23,22,86,87,86,18,0,0,26,27,16,28,29,30,31,86,86,86,86,86,86,88,89,86,0,0,33,34,34,29,35,29,36,86,90,89,89,89,89,91,92,87,86,0,40,32,32,32,41,42,37,86,93,93,93,93,94,95,96,97,98,0,45,32,21,46,47,48,4,98,98,98,98,98,86,99,100,98,0,0,54,29,55,49,48,31,39,39,39,38,31,22,86,93,98,54,0,0,57,55,40,58,59,16,16,16,16,16,16,31,98,98,17,57,0,0,61,2,36,11,32,37,62,62,62,62,21,37,16,63,1,64,0,0,65,66,64,61,61,64,64,64,64,64,64,61,61,64,67,65,0
cmm_L_str_89:
        db 40,110,111,32,115,117,98,106,101,99,116,41,0
cmm_L_str_90:
        db 75,105,66,0
cmm_L_str_91:
        db 70,114,111,109,58,0
cmm_L_str_92:
        db 84,111,58,0
cmm_L_str_93:
        db 68,97,116,101,58,0
cmm_L_str_94:
        db 83,117,98,106,58,0
        align 4
cmm_L__const__ZL11DrawMailBoxv_labels_rel:
        dd cmm_L_str_91-cmm_L__const__ZL11DrawMailBoxv_labels_rel
        dd cmm_L_str_92-cmm_L__const__ZL11DrawMailBoxv_labels_rel
        dd cmm_L_str_93-cmm_L__const__ZL11DrawMailBoxv_labels_rel
        dd cmm_L_str_94-cmm_L__const__ZL11DrawMailBoxv_labels_rel
        align 16
cmm_L__const__ZL11DrawMailBoxv_values:
        dq letter
        dq letter+256
        dq letter+512
        dq letter+640
cmm_L_str_95:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_96:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
align 16
cmm_initial:
        pop_port = cmm_rw + ($ - cmm_initial)
        db 49,49,48,0,0,0,0,0
        align 4
        automatic = cmm_rw + ($ - cmm_initial)
        dd 1
        align 8
        status_text = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        align 4
        visible = cmm_rw + ($ - cmm_initial)
        dd 8
        align 4
        loaded = cmm_rw + ($ - cmm_initial)
        dd 4294967295
        align 8
        _ZL9liza_host = cmm_rw + ($ - cmm_initial)
        dd 210
        dd 230
        dd 125
        dd 16777215
        dd 9744078
        dd 2390188
        dd 13290186
        dd 268435456
        dd 127
        db 4 dup 0
        dq pop_host
        dq 0
        dd 0
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        _ZL9liza_port = cmm_rw + ($ - cmm_initial)
        dd 210
        dd 230
        dd 160
        dd 16777215
        dd 9744078
        dd 2390188
        dd 13290186
        dd 268435456
        dd 7
        db 4 dup 0
        dq pop_port
        dq 0
        dd 32768
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        _ZL10liza_email = cmm_rw + ($ - cmm_initial)
        dd 214
        dd 193
        dd 157
        dd 16777215
        dd 9744078
        dd 2390188
        dd 13290186
        dd 268435456
        dd 127
        db 4 dup 0
        dq email
        dq 0
        dd 65538
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        _ZL13liza_password = cmm_rw + ($ - cmm_initial)
        dd 214
        dd 193
        dd 205
        dd 16777215
        dd 9744078
        dd 2390188
        dd 13290186
        dd 268435456
        dd 127
        db 4 dup 0
        dq password
        dq 0
        dd 65537
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 16
        letter_icons_pal = cmm_rw + ($ - cmm_initial)
        dd 8421568
        dd 11382189
        dd 11250603
        dd 11119017
        dd 11053224
        dd 11711154
        dd 15790320
        dd 16777215
        dd 15856113
        dd 11579568
        dd 13750737
        dd 14606046
        dd 16579836
        dd 16185078
        dd 16053492
        dd 16119285
        dd 14671839
        dd 13553358
        dd 11316396
        dd 16316664
        dd 12500670
        dd 14211288
        dd 15987699
        dd 15527148
        dd 14474460
        dd 12303291
        dd 10855845
        dd 15658734
        dd 11908533
        dd 14079702
        dd 15592941
        dd 15132390
        dd 14342874
        dd 10461087
        dd 14935011
        dd 11447982
        dd 15329769
        dd 14145495
        dd 15000804
        dd 15066597
        dd 10000536
        dd 13619151
        dd 8158332
        dd 7895160
        dd 14737632
        dd 9539985
        dd 13816530
        dd 10329501
        dd 15921906
        dd 10066329
        dd 10197915
        dd 10987431
        dd 10658466
        dd 13948116
        dd 9145227
        dd 13487565
        dd 10592673
        dd 8750469
        dd 15461355
        dd 15198183
        dd 10132122
        dd 8487297
        dd 14277081
        dd 15395562
        dd 8553090
        dd 6316128
        dd 8684676
        dd 8618883
        dd 1547285
        dd 16250829
        dd 9435000
        dd 15005632
        dd 12777382
        dd 15988418
        dd 15464383
        dd 11401105
        dd 9828222
        dd 2945567
        dd 3729450
        dd 2546711
        dd 2477085
        dd 2156821
        dd 1546004
        dd 1481747
        dd 2548253
        dd 2747421
        dd 1413275
        dd 12056570
        dd 7927532
        dd 12843515
        dd 10942179
        dd 9565925
        dd 8255468
        dd 2091506
        dd 2745064
        dd 2215899
        dd 1950411
        dd 1433321
        dd 1212811
        dd 1955810
        dd 1958892
        align 4
        _ZL7scroll1 = cmm_rw + ($ - cmm_initial)
        dw 17
        dw 583
        dw 0
        dw 37
        dd 18
        dd 0
        dd 0
        dd 0
        dd 0
        dd 13421772
        dd 13815504
        dd 5592405
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        align 4
        _ZL9scroll_wv = cmm_rw + ($ - cmm_initial)
        dw 17
        dw 583
        dw 0
        dw 0
        dd 18
        dd 0
        dd 0
        dd 0
        dd 0
        dd 13421772
        dd 13815504
        dd 5592405
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
dns_space:
        rb 4096
        align 16
email:
        rb 128
        align 16
password:
        rb 128
        align 16
pop_host:
        rb 128
        align 4
busy:
        dd 0
letter:
        rb 66432
        align 16
entries:
        rb 204800
        align 4
mailbox:
        dd 0
        align 4
selected:
        dd 0
        align 4
first:
        dd 0
        align 4
count:
        dd 0
        align 4
scroll:
        dd 0
        align 4
local_file:
        dd 0
        align 8
raw:
        dq 0
        align 4
raw_size:
        dd 0
        align 1
_ZL13liza_settings:
        rb 1
        align 4
_ZL12key_scancode:
        rb 4
        align 8
_ZL7cmm_key:
        rb 8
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
_ZL5stage:
        rb 4
        align 8
_ZL6stream:
        rb 8
        align 16
_ZL7request:
        rb 160
        align 4
_ZL4sent:
        rb 4
        align 4
_ZL7pending:
        rb 4
        align 4
_ZL9line_size:
        rb 4
        align 4
_ZL10line_start:
        rb 4
        align 16
_ZL10login_name:
        rb 128
        align 4
_ZL4port:
        rb 4
        align 16
_ZL11server_name:
        rb 132
        align 8
_ZL13last_progress:
        rb 8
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
_ZL11cmm_buttons:
        rb 10240
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
        align 16
_ZL8cmm_bins:
        rb 184
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL8cmm_last:
        rb 4
        align 4
_ZL11key_editbox:
        rb 4
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 16
_ZL5reply:
        rb 1024
        align 4
_ZL6listed:
        rb 4
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 4
_ZL5lines:
        rb 4
        align 16
_ZL7body_at:
        rb 262148
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL11panels_drag:
        rb 4
        align 4
_ZL11grab_offset:
        rb 4
        align 8
_ZL10cmm_scroll:
        rb 32
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
