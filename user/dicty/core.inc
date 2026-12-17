; Generated native x86-64 assembly.
dicty_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 11951664
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dicty_LBB0_152
        mov r14, rax
        add rax, 11299664
        mov qword[frame], rax
        mov dword[client_width], 500
        mov dword[client_height], 326
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 7602576
        xor ecx, ecx
        call native_call
        mov qword[mem], r14
        test rbx, rbx
        je dicty_LBB0_4
        cmp byte[rbx], 0
        je dicty_LBB0_4
        mov rdi, rbx
        call length_of
        push 1
        pop rdx
        mov rdi, rbx
        mov esi, eax
        call paste_text
dicty_LBB0_4:
        call translate
        push 8
        pop r13
dicty_LBB0_5:
        mov r14d, dword[client_width]
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        push 45
        pop rbx
        mov ecx, ebx
        mov r8d, 15395562
        call box
        xor edi, edi
        mov esi, ebx
        mov edx, r14d
        push 1
        pop rcx
        mov r8d, 10197915
        call box
        mov ecx, dword[client_height]
        add ecx, -46
        xor edi, edi
        push 46
        pop rsi
        mov edx, r14d
        mov r8d, 16777215
        call box
        lea edx, [r14 - 138]
        push 10
        pop rdi
        mov esi, edi
        push 26
        pop rcx
        mov r8d, 10197915
        call box
        lea edx, [r14 - 140]
        push 11
        pop rdi
        mov esi, edi
        push 24
        pop rcx
        mov r8d, 16777215
        call box
        mov edi, dword[caret]
        mov ecx, dword[left]
        cmp edi, ecx
        setge sil
        cmovl ecx, edi
        lea eax, [r14 - 164]
        cdq
        idiv r13d
        lea r12d, [rcx + rax]
        mov r15d, edi
        mov qword[rbp - 64], rax
        sub r15d, eax
        cmp edi, r12d
        setle al
        cmovle r15d, ecx
        test sil, al
        jne dicty_LBB0_7
        mov dword[left], r15d
dicty_LBB0_7:
        mov r13d, dword[anchor]
        cmp r13d, edi
        mov eax, edi
        cmovl eax, r13d
        mov dword[rbp - 48], eax
        cmovle r13d, edi
        mov dword[rbp - 76], edi
        lea rdi, [query]
        call length_of
        movsxd rbx, r15d
        cdqe
        mov qword[rbp - 56], rax
        movsxd rax, r13d
        mov qword[rbp - 72], rax
        movsxd rax, dword[rbp - 48]
        mov qword[rbp - 48], rax
        mov eax, dword[rbp - 76]
        cmp eax, r12d
        cmovg r12d, eax
        shl r12d, 3
        mov rax, qword[rbp - 64]
        shl eax, 3
        sub r12d, eax
        add r12d, 16
        push 8
        pop r13
dicty_LBB0_8:
        cmp rbx, qword[rbp - 56]
        jge dicty_LBB0_10
        lea eax, [r14 - 164]
        cdq
        idiv r13d
        add eax, r15d
        cdqe
        cmp rbx, rax
        jge dicty_LBB0_10
        shl r15d, 3
        mov r14d, r12d
        sub r14d, r15d
        xor r8d, r8d
        cmp rbx, qword[rbp - 48]
        jl dicty_LBB0_28
        cmp rbx, qword[rbp - 72]
        jge dicty_LBB0_28
        mov edi, r14d
        push 14
        pop rsi
        mov edx, r13d
        push 18
        pop rcx
        mov r8d, 4355238
        call box
        mov r8d, 16777215
dicty_LBB0_28:
        lea rax, [query]
        lea rcx, [rax + rbx]
        mov edi, r14d
        push 15
        pop rsi
        push 1
        pop rdx
        call text_at
        inc rbx
        mov r15d, dword[left]
        mov r14d, dword[client_width]
        add r12d, 8
        jmp dicty_LBB0_8
dicty_LBB0_10:
        mov eax, dword[caret]
        sub eax, r15d
        lea edi, [8*rax + 16]
        push 14
        pop rsi
        push 1
        pop rbx
        mov edx, ebx
        push 18
        pop r15
        mov ecx, r15d
        mov r8d, 1118481
        call box
        lea edi, [r14 - 79]
        push 12
        pop r12
        mov esi, r12d
        push 20
        pop rcx
        mov edx, ecx
        mov r8d, 8421504
        call box
        lea edi, [r14 - 78]
        push 13
        pop rsi
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 13816530
        call box
        add r14d, -73
        mov edi, r14d
        push 15
        pop rsi
        mov edx, ebx
        lea rcx, [dicty_L_str_8]
        xor r8d, r8d
        call text_at
        mov edi, dword[client_width]
        add edi, -111
        cmp dword[russian], 0
        lea rcx, [dicty_L_str_9]
        lea rax, [dicty_L_str_10]
        cmove rcx, rax
        push 16
        pop rsi
        push 11
        pop rbx
        mov edx, ebx
        xor r8d, r8d
        call text_at
        mov eax, dword[client_width]
        add eax, -20
        cdq
        idiv r13d
        mov edi, ebx
        push 54
        pop r14
        mov esi, r14d
        mov edx, eax
        lea rbx, [header]
        mov rcx, rbx
        mov r8d, 8388736
        call text_at
        mov eax, dword[client_width]
        add eax, -20
        cdq
        idiv r13d
        mov edi, r12d
        mov esi, r14d
        mov edx, eax
        mov rcx, rbx
        mov r8d, 8388736
        call text_at
        xor r13d, r13d
        push 77
        pop r12
dicty_LBB0_11:
        mov esi, dword[client_height]
        lea r14d, [rsi - 109]
        mov ebx, r14d
        shr ebx, 4
        cmp esi, 125
        push 1
        pop rax
        cmovl ebx, eax
        mov r15d, dword[lines]
        cmp r13d, ebx
        jae dicty_LBB0_13
        movsxd rax, dword[scroll]
        lea ecx, [rax + r13]
        cmp ecx, r15d
        jge dicty_LBB0_13
        add rax, r13
        lea rcx, [row_size]
        mov edx, dword[rcx + 4*rax]
        lea rcx, [row_start]
        movsxd rcx, dword[rcx + 4*rax]
        lea rax, [answer]
        add rcx, rax
        push 10
        pop rdi
        mov esi, r12d
        xor r8d, r8d
        call text_at
        add r12d, 16
        inc r13
        jmp dicty_LBB0_11
dicty_LBB0_13:
        cmp r15d, ebx
        jle dicty_LBB0_15
        mov r12d, dword[client_width]
        add r12d, -8
        and r14d, -16
        cmp esi, 125
        push 16
        pop rax
        cmovl r14d, eax
        mov edi, r12d
        mov qword[rbp - 56], rsi
        push 77
        pop rsi
        push 6
        pop r13
        mov edx, r13d
        mov ecx, r14d
        mov r8d, 15658734
        call box
        mov eax, dword[scroll]
        imul eax, r14d
        cdq
        idiv r15d
        lea esi, [rax + 77]
        imul r14d, ebx
        mov eax, r14d
        cdq
        idiv r15d
        mov edi, r12d
        mov edx, r13d
        mov ecx, eax
        mov r8d, 6588321
        call box
        mov rsi, qword[rbp - 56]
dicty_LBB0_15:
        cmp esi, 125
        push 8
        pop r13
        jl dicty_LBB0_17
        cmp dword[russian], 0
        jne dicty_LBB0_17
        call speaker_ptr
        mov ecx, dword[playing]
        imul rcx, rcx, 1380
        add rcx, rax
        movsxd rax, dword[client_height]
        lea r8d, [rax - 32]
        mov r15, rax
        add rax, -12
        movsxd rdi, dword[client_width]
        lea esi, [rdi - 38]
        lea rdx, [rdi - 15]
        movsxd rsi, esi
        movsxd r8, r8d
        mov r9, rdi
        shl r9, 2
        mov r10, r9
        imul r10, r8
        add r10, qword[frame]
        push 1
        pop r12
dicty_LBB0_31:
        cmp r8, rax
        jge dicty_LBB0_32
        mov r11, rsi
dicty_LBB0_34:
        cmp r11, rdx
        jge dicty_LBB0_35
        movzx ebx, word[rcx]
        movzx r14d, byte[rcx + 2]
        shl r14d, 16
        or r14d, ebx
        mov dword[r10 + 4*r11], r14d
        inc r11
        add rcx, 3
        jmp dicty_LBB0_34
dicty_LBB0_35:
        inc r8
        add r10, r9
        jmp dicty_LBB0_31
dicty_LBB0_17:
        mov edi, dword[client_width]
        push 1
        pop r12
        jmp dicty_LBB0_18
dicty_LBB0_32:
        mov rsi, r15
dicty_LBB0_18:
        mov rcx, qword[problem]
        test rcx, rcx
        sete al
        cmp esi, 125
        setl dl
        or dl, al
        jne dicty_LBB0_20
        add esi, -30
        add edi, -60
        mov eax, edi
        cdq
        idiv r13d
        push 10
        pop rdi
        mov edx, eax
        mov r8d, 10027008
        call text_at
        mov esi, dword[client_height]
        mov edi, dword[client_width]
dicty_LBB0_20:
        mov r11, 33924950251325647
        mov rbx, rsi
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -3
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop rsi
dicty_LBB0_21:
        cmp edx, 3
        je dicty_LBB0_38
        mov r8, qword[frame]
        mov r9, rsi
        mov r10d, eax
dicty_LBB0_23:
        sub r9, 1
        jb dicty_LBB0_24
        movsxd r10, r10d
        mov qword[r8 + 4*r10 - 4], r11
        add r10d, -3
        jmp dicty_LBB0_23
dicty_LBB0_24:
        inc edx
        dec rsi
        sub eax, ecx
        jmp dicty_LBB0_21
dicty_LBB0_38:
        mov esi, ebx
        call present
dicty_LBB0_39:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 11
        dec rdx
        or rdx, 25
        cmp dword[playing], 0
        cmovne rdx, r12
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dicty_LBB0_151
        mov r15, rax
        setne al
        bt r15d, 12
        mov byte[rbp - 56], al
        jb dicty_LBB0_42
        test byte[retry_resize], 1
        je dicty_LBB0_60
dicty_LBB0_42:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle dicty_LBB0_60
        mov r12, rax
        mov qword[rbp - 48], r15
        movzx ecx, r12w
        mov r13d, r12d
        shr r13d, 16
        mov eax, dword[client_width]
        mov r14d, dword[client_height]
        imul r14, rax
        shl r14, 2
        mov qword[rbp - 72], rcx
        lea eax, [4*rcx]
        mov rbx, r13
        imul rbx, rax
        mov eax, 11299664
        lea r15, [rbx + rax]
        cmp rbx, r14
        jbe dicty_LBB0_46
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dicty_LBB0_45
dicty_LBB0_46:
        mov qword[rbp - 64], r15
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call native_call
        cmp rax, r12
        jne dicty_LBB0_47
        mov rax, qword[rbp - 72]
        mov dword[client_width], eax
        mov dword[client_height], r13d
        cmp rbx, r14
        jae dicty_LBB0_52
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dicty_LBB0_52:
        cmp dword[lines], 0
        mov r15, qword[rbp - 48]
        je dicty_LBB0_53
        movsxd rax, dword[scroll]
        lea rcx, [row_start]
        mov ebx, dword[rcx + 4*rax]
        jmp dicty_LBB0_55
dicty_LBB0_47:
        cmp rbx, r14
        mov r15, qword[rbp - 48]
        jbe dicty_LBB0_49
        mov eax, 11299664
        add r14, rax
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dicty_LBB0_49:
        mov byte[retry_resize], 1
        push 8
        pop r13
        jmp dicty_LBB0_60
dicty_LBB0_45:
        mov byte[retry_resize], 1
        push 8
        pop r13
        mov r15, qword[rbp - 48]
        jmp dicty_LBB0_60
dicty_LBB0_53:
        xor ebx, ebx
dicty_LBB0_55:
        push 8
        pop r13
        call wrap
        movsxd rax, dword[lines]
        movsxd rcx, dword[scroll]
        mov rdx, rcx
dicty_LBB0_56:
        inc rdx
        cmp rdx, rax
        jge dicty_LBB0_59
        lea rsi, [row_start]
        cmp dword[rsi + 4*rdx], ebx
        jg dicty_LBB0_59
        inc ecx
        mov dword[scroll], ecx
        jmp dicty_LBB0_56
dicty_LBB0_59:
        mov edx, dword[client_height]
        lea esi, [rdx - 109]
        shr esi, 4
        cmp edx, 125
        push 1
        pop rdx
        cmovl esi, edx
        sub eax, esi
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or eax, ecx
        mov r14d, 0
        cmovs edx, r14d
        mov dword[scroll], edx
        mov ebx, dword[left]
        lea rdi, [query]
        call length_of
        mov ecx, eax
        mov eax, dword[client_width]
        mov edx, -164
        add eax, edx
        cdq
        push -8
        pop rsi
        idiv esi
        add eax, ecx
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        or eax, ebx
        cmovs ecx, r14d
        mov dword[left], ecx
        mov byte[rbp - 56], 1
dicty_LBB0_60:
        test r15b, 1
        je dicty_LBB0_108
        call key_event
        mov r14d, eax
        mov r12d, eax
        shr r12d, 8
        mov eax, 255
        and r12d, eax
        call key_modifiers
        mov ebx, eax
        test r12d, r12d
        setne al
        test r14w, r14w
        setns cl
        and cl, al
        cmp cl, 1
        jne dicty_LBB0_108
        cmp r12d, 15
        je dicty_LBB0_71
        cmp r12d, 28
        je dicty_LBB0_72
        cmp r12d, 60
        je dicty_LBB0_71
        cmp r12d, 63
        je dicty_LBB0_72
        cmp r12d, 73
        je dicty_LBB0_73
        cmp r12d, 81
        je dicty_LBB0_73
        cmp r12d, 1
        je dicty_LBB0_151
        lea rdi, [query]
        call length_of
        cmp r12d, 71
        je dicty_LBB0_70
        cmp r12d, 75
        je dicty_LBB0_85
        cmp r12d, 77
        je dicty_LBB0_85
        cmp r12d, 79
        je dicty_LBB0_86
        test bl, 4
        jne dicty_LBB0_83
        mov ecx, r14d
        mov edx, 255
        and ecx, edx
        lea edx, [rcx - 1]
        cmp edx, 26
        setb dl
        cmp r12d, 14
        setne sil
        and sil, dl
        cmp sil, 1
        jne dicty_LBB0_97
dicty_LBB0_83:
        cmp r12d, 30
        jne dicty_LBB0_88
        and dword[anchor], 0
        mov dword[caret], eax
        jmp dicty_LBB0_108
dicty_LBB0_71:
        call swap_language
        jmp dicty_LBB0_108
dicty_LBB0_73:
        mov ecx, dword[client_height]
        cmp r12d, 73
        jne dicty_LBB0_75
        lea eax, [rcx - 109]
        shr eax, 4
        cmp ecx, 125
        push 1
        pop rcx
        cmovl eax, ecx
        mov edx, eax
        neg edx
        jmp dicty_LBB0_77
dicty_LBB0_72:
        call pronounce
        jmp dicty_LBB0_108
dicty_LBB0_75:
        push 1
        pop rdx
        mov eax, edx
        cmp ecx, 125
        jl dicty_LBB0_77
        add ecx, -109
        shr ecx, 4
        mov eax, ecx
        mov edx, ecx
dicty_LBB0_77:
        add edx, dword[scroll]
        mov ecx, dword[lines]
        sub ecx, eax
        cmp edx, ecx
        mov eax, ecx
        cmovl eax, edx
        or ecx, edx
        mov ecx, 0
        cmovs eax, ecx
        mov dword[scroll], eax
dicty_LBB0_108:
        test r15b, 2
        push 1
        pop r12
        je dicty_LBB0_120
        call click_event
        test eax, eax
        js dicty_LBB0_120
        mov r14d, eax
        movzx ebx, r14w
        mov eax, dword[client_width]
        lea ecx, [rax - 79]
        cmp ebx, ecx
        jl dicty_LBB0_113
        add eax, -59
        cmp ebx, eax
        setge al
        lea ecx, [r14 - 786432]
        cmp ecx, 1310720
        setae cl
        or cl, al
        jne dicty_LBB0_113
        call swap_language
dicty_LBB0_113:
        cmp ebx, 10
        jb dicty_LBB0_117
        lea eax, [r14 - 655360]
        cmp eax, 1703935
        ja dicty_LBB0_117
        mov eax, dword[client_width]
        add eax, -128
        cmp ebx, eax
        jge dicty_LBB0_117
        lea eax, [rbx - 12]
        cdq
        idiv r13d
        mov r12d, eax
        add r12d, dword[left]
        lea rdi, [query]
        call length_of
        cmp r12d, eax
        mov ecx, eax
        cmovl ecx, r12d
        or r12d, eax
        push 1
        pop r12
        mov eax, 0
        cmovs ecx, eax
        mov dword[anchor], ecx
        mov dword[caret], ecx
dicty_LBB0_117:
        cmp dword[russian], 0
        sete cl
        mov eax, dword[client_height]
        cmp eax, 125
        setge dl
        and dl, cl
        cmp dl, 1
        jne dicty_LBB0_120
        shr r14d, 16
        mov ecx, dword[client_width]
        lea edx, [rcx - 43]
        cmp ebx, edx
        setge dl
        add ecx, -10
        cmp ebx, ecx
        setl cl
        and cl, dl
        lea edx, [rax - 37]
        cmp r14d, edx
        setae dl
        add eax, -7
        cmp r14d, eax
        setb al
        and al, dl
        and al, cl
        cmp al, 1
        jne dicty_LBB0_120
        call pronounce
dicty_LBB0_120:
        test r15b, 8
        je dicty_LBB0_122
        mov ebx, dword[scroll]
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea eax, [rax + 2*rax]
        add eax, ebx
        mov ecx, dword[lines]
        mov edx, dword[client_height]
        lea esi, [rdx - 109]
        shr esi, 4
        cmp edx, 125
        push 1
        pop rdx
        cmovl esi, edx
        sub ecx, esi
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov dword[scroll], edx
dicty_LBB0_122:
        cmp dword[playing], 0
        je dicty_LBB0_150
        xor r14d, r14d
dicty_LBB0_124:
        cmp r14d, 8
        je dicty_LBB0_150
        mov r15d, dword[voice+40]
        test r15d, r15d
        jne dicty_LBB0_144
        xor r15d, r15d
dicty_LBB0_127:
        cmp r15d, 1023
        jg dicty_LBB0_143
        mov eax, dword[voice+36]
        movsxd rdi, r15d
        test eax, eax
        je dicty_LBB0_130
        lea rcx, [voice]
        and word[rcx + 2*rdi + 44], 0
        inc r15d
        dec eax
dicty_LBB0_137:
        mov dword[voice+36], eax
        jmp dicty_LBB0_127
dicty_LBB0_130:
        mov ecx, dword[voice+32]
        mov eax, ecx
        xor edx, edx
        mov esi, 320
        div esi
        mov r9d, dword[voice+28]
        cmp eax, r9d
        jae dicty_LBB0_131
        mov r10, qword[voice+8]
        mov r11d, eax
        movsx r8d, word[r10 + 2*r11]
        inc eax
        mov esi, r8d
        cmp eax, r9d
        jae dicty_LBB0_140
        movsx esi, word[r10 + 2*r11 + 2]
dicty_LBB0_140:
        mov eax, 320
        sub eax, edx
        imul eax, r8d
        imul esi, edx
        add esi, eax
        mov eax, esi
        cdq
        mov esi, 320
        idiv esi
        inc r15d
        lea rdx, [voice]
        mov word[rdx + 2*rdi + 44], ax
        add ecx, 147
        mov dword[voice+32], ecx
        jmp dicty_LBB0_127
dicty_LBB0_131:
        mov rax, qword[voice+16]
        movzx ebx, byte[rax]
        test ebx, ebx
        je dicty_LBB0_141
        call voice_select
        test eax, eax
        js dicty_LBB0_147
        jne dicty_LBB0_127
        cmp ebx, 59
        ja dicty_LBB0_136
        mov eax, 7200
        mov ecx, ebx
        mov rdx, 576548713233645568
        bt rdx, rcx
        jb dicty_LBB0_137
dicty_LBB0_136:
        cmp ebx, 32
        mov eax, 0
        mov ecx, 1800
        cmove eax, ecx
        jmp dicty_LBB0_137
dicty_LBB0_141:
        test r15d, r15d
        js dicty_LBB0_147
        je dicty_LBB0_149
dicty_LBB0_143:
        add r15d, r15d
        mov dword[voice+40], r15d
dicty_LBB0_144:
        mov ecx, r15d
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [voice+44]
        mov r8, r12
        call native_call
        cmp rax, -12
        je dicty_LBB0_150
        mov ecx, dword[voice+40]
        cmp rax, rcx
        jne dicty_LBB0_147
        and dword[voice+40], 0
        inc r14d
        jmp dicty_LBB0_124
dicty_LBB0_85:
        xor ecx, ecx
        cmp r12d, 75
        setne cl
        mov edx, dword[caret]
        lea ecx, [rdx + 2*rcx]
        dec ecx
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov eax, edx
        jmp dicty_LBB0_86
dicty_LBB0_70:
        xor eax, eax
dicty_LBB0_86:
        mov dword[caret], eax
        test bl, 3
        jne dicty_LBB0_108
        mov dword[anchor], eax
        jmp dicty_LBB0_108
dicty_LBB0_149:
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dicty_LBB0_148
dicty_LBB0_150:
        cmp byte[rbp - 56], 0
        jne dicty_LBB0_5
        jmp dicty_LBB0_39
dicty_LBB0_88:
        lea eax, [r12 - 45]
        cmp eax, 1
        ja dicty_LBB0_94
        mov ecx, dword[anchor]
        mov esi, dword[caret]
        cmp ecx, esi
        mov eax, esi
        cmovl eax, ecx
        cmovg esi, ecx
        sub esi, eax
        jle dicty_LBB0_90
        movsxd rdi, eax
        lea rax, [query]
        add rdi, rax
        call copy_text
        cmp r12d, 45
        jne dicty_LBB0_108
        jmp dicty_LBB0_93
dicty_LBB0_97:
        cmp r12d, 83
        je dicty_LBB0_99
        cmp r12d, 14
        jne dicty_LBB0_101
dicty_LBB0_99:
        mov ecx, dword[caret]
        cmp ecx, dword[anchor]
        jne dicty_LBB0_93
        xor edx, edx
        cmp r12d, 14
        setne dl
        lea ecx, [rcx + 2*rdx]
        dec ecx
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov dword[anchor], edx
dicty_LBB0_93:
        call remove_selection
dicty_LBB0_107:
        call translate
        jmp dicty_LBB0_108
dicty_LBB0_94:
        cmp r12d, 47
        jne dicty_LBB0_108
        push 13
        pop rbx
        mov rdi, rbx
        push 4
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [rax - 1]
        mov rcx, qword[mem]
        mov eax, 11291464
        add rcx, rax
        mov r8d, 4096
        mov rdi, rbx
        push 5
        pop rsi
        call native_call
        lea rcx, [rax - 1]
        cmp rcx, 4095
        ja dicty_LBB0_108
        mov rdi, qword[mem]
        mov ecx, 11291464
        add rdi, rcx
        mov esi, eax
        xor edx, edx
        call paste_text
        jmp dicty_LBB0_107
dicty_LBB0_90:
        cmp r12d, 46
        jne dicty_LBB0_108
        lea rbx, [answer]
        mov rdi, rbx
        call length_of
        mov rdi, rbx
        mov esi, eax
        call copy_text
        jmp dicty_LBB0_108
dicty_LBB0_101:
        cmp ecx, 32
        setb al
        cmp ecx, 127
        sete cl
        or cl, al
        jne dicty_LBB0_108
        call remove_selection
        cmp dword[russian], 0
        je dicty_LBB0_106
        test r14b, r14b
        sets al
        cmp r12d, 54
        setae cl
        or cl, al
        jne dicty_LBB0_106
        mov rax, 13194944905214
        bt rax, r12
        jb dicty_LBB0_106
        lea rax, [ru_key.table]
        mov r14b, byte[r12 + rax]
dicty_LBB0_106:
        movzx edi, r14b
        call append_char
        jmp dicty_LBB0_107
dicty_LBB0_147:
        lea rax, [dicty_L_str]
        mov qword[problem], rax
dicty_LBB0_148:
        and dword[playing], 0
        jmp dicty_LBB0_5
dicty_LBB0_151:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp stop_voice
dicty_LBB0_152:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paste_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        xor eax, eax
dicty_LBB1_1:
        mov r12b, 1
        cmp eax, r14d
        jge dicty_LBB1_6
        movsxd rcx, eax
        mov dl, byte[r15 + rcx]
        test dl, dl
        je dicty_LBB1_6
        jns dicty_LBB1_13
        and dl, -2
        cmp dl, -48
        jne dicty_LBB1_5
        inc rcx
        cmp ecx, r14d
        je dicty_LBB1_5
        cmp byte[r15 + rcx], -65
        mov eax, ecx
        jg dicty_LBB1_5
dicty_LBB1_13:
        inc eax
        jmp dicty_LBB1_1
dicty_LBB1_5:
        xor r12d, r12d
dicty_LBB1_6:
        call remove_selection
        xor r13d, r13d
        xor r12b, 1
dicty_LBB1_7:
        cmp r13d, r14d
        jge dicty_LBB1_10
        movsxd rdx, r13d
        movzx eax, byte[r15 + rdx]
        cmp eax, 32
        jb dicty_LBB1_10
        cmp dword[caret], 248
        jge dicty_LBB1_10
        test al, al
        setns cl
        or cl, r12b
        jne dicty_LBB1_24
        and eax, 31
        mov esi, eax
        shl esi, 6
        movzx ecx, byte[r15 + rdx + 1]
        inc rdx
        mov r13d, edx
        and ecx, 63
        or ecx, esi
        cmp ecx, 1105
        je dicty_LBB1_17
        cmp ecx, 1025
        jne dicty_LBB1_18
dicty_LBB1_17:
        cmp ecx, 1105
        sete al
        or al, -16
        jmp dicty_LBB1_24
dicty_LBB1_18:
        cmp ecx, 1040
        setae dl
        cmp al, 17
        setb sil
        and sil, dl
        cmp sil, 1
        jne dicty_LBB1_20
        add cl, 112
        jmp dicty_LBB1_23
dicty_LBB1_20:
        cmp al, 17
        jb dicty_LBB1_28
        cmp ecx, 1103
        ja dicty_LBB1_28
        add cl, -96
dicty_LBB1_23:
        mov eax, ecx
dicty_LBB1_24:
        test ebx, ebx
        je dicty_LBB1_27
        test al, al
        jns dicty_LBB1_27
        mov dword[russian], 1
dicty_LBB1_27:
        movzx edi, al
        call append_char
dicty_LBB1_28:
        inc r13d
        jmp dicty_LBB1_7
dicty_LBB1_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length_of:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
dicty_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne dicty_LBB2_1
        pop rbp
        ret
translate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov byte[found], 0
        and qword[problem], 0
        mov r14d, dword[russian]
        lea rax, [ready]
        xor r12d, r12d
        cmp dword[rax + 4*r14], 0
        jne dicty_LBB3_37
        mov rbx, qword[mem]
        imul r13, r14, 3024292
        test r14d, r14d
        lea rax, [dicty_L_str_2]
        lea rdi, [dicty_L_str_1]
        cmove rdi, rax
        lea r14, [rbx + r13]
        add r14, 524288
        mov edx, 2500000
        mov rsi, r14
        call load_bounded
        test rax, rax
        jle dicty_LBB3_36
        mov r15, rax
        add eax, -2500001
        cmp eax, -2500000
        jb dicty_LBB3_36
        add rbx, r13
        xor eax, eax
dicty_LBB3_4:
        cmp rax, 131072
        je dicty_LBB3_6
        and dword[rbx + 4*rax], 0
        inc rax
        jmp dicty_LBB3_4
dicty_LBB3_6:
        mov r13d, r15d
        mov byte[rbx + r13 + 524288], 0
        lea r10, [rbx + 524288]
        xor r9d, r9d
        push -1
        pop r11
        xor r12d, r12d
dicty_LBB3_7:
        mov edi, r11d
dicty_LBB3_8:
        mov dword[rbp - 44], edi
        cmp r12d, r15d
        jge dicty_LBB3_63
        mov eax, r12d
        movsxd rcx, eax
        lea rsi, [r10 + rcx]
        mov rdi, r13
        sub rdi, rcx
        xor edx, edx
dicty_LBB3_10:
        cmp rdi, rdx
        je dicty_LBB3_16
        movzx r8d, byte[rsi + rdx]
        test r8d, r8d
        je dicty_LBB3_35
        cmp r8d, 10
        je dicty_LBB3_15
        cmp r8d, 13
        je dicty_LBB3_15
        inc rdx
        jmp dicty_LBB3_10
dicty_LBB3_15:
        add edx, eax
        jmp dicty_LBB3_17
dicty_LBB3_16:
        mov edx, r15d
dicty_LBB3_17:
        movsxd rsi, edx
        sub edx, eax
        cmp esi, r15d
        mov r12d, r15d
        cmovg r12d, esi
        mov rdi, rsi
dicty_LBB3_18:
        cmp rdi, r13
        jge dicty_LBB3_23
        movzx r8d, byte[r14 + rdi]
        cmp r8d, 13
        je dicty_LBB3_21
        cmp r8d, 10
        jne dicty_LBB3_22
dicty_LBB3_21:
        mov byte[r14 + rdi], 0
        inc rdi
        jmp dicty_LBB3_18
dicty_LBB3_22:
        mov r12d, edi
dicty_LBB3_23:
        cmp edx, 3
        jl dicty_LBB3_30
        cmp byte[r14 + rcx], 34
        jne dicty_LBB3_30
        cmp byte[rbx + rsi + 524287], 34
        jne dicty_LBB3_30
        cmp dword[rbp - 44], 0
        js dicty_LBB3_30
        cmp edx, 4097
        ja dicty_LBB3_30
        mov qword[rbp - 56], r10
        mov qword[rbp - 64], r9
        mov byte[rbx + rsi + 524287], 0
        mov esi, dword[rbp - 44]
        add rsi, r14
        mov rdi, rbx
        call word_slot
        test rax, rax
        je dicty_LBB3_62
        cmp dword[rax], 0
        push -1
        pop r11
        mov edi, r11d
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        jne dicty_LBB3_8
        jmp dicty_LBB3_33
dicty_LBB3_30:
        dec edx
        mov edi, r11d
        cmp edx, 247
        ja dicty_LBB3_8
        cmp byte[r14 + rcx], 34
        mov edi, r11d
        je dicty_LBB3_8
        cmp byte[rbx + rsi + 524287], 34
        cmove eax, r11d
        mov edi, eax
        jmp dicty_LBB3_8
dicty_LBB3_33:
        cmp r9d, 65535
        ja dicty_LBB3_35
        inc r9d
        mov ecx, dword[rbp - 44]
        inc ecx
        mov dword[rax], ecx
        jmp dicty_LBB3_7
dicty_LBB3_35:
        xor r12d, r12d
dicty_LBB3_36:
        mov r14d, dword[russian]
        lea rax, [ready]
        mov dword[rax + 4*r14], r12d
        test r12d, r12d
        sete r12b
dicty_LBB3_37:
        lea rbx, [query]
        mov rdi, rbx
        call length_of
        test eax, eax
        je dicty_LBB3_49
        mov dword[rbp - 44], r12d
        movsxd r15, eax
        xor r13d, r13d
        lea r12, [header]
dicty_LBB3_39:
        cmp r13, r15
        jg dicty_LBB3_41
        movzx edi, byte[r13 + rbx]
        call cp_upper
        mov byte[r13 + r12], al
        inc r13
        jmp dicty_LBB3_39
dicty_LBB3_41:
        cmp byte[rbp - 44], 0
        jne dicty_LBB3_50
        mov eax, r14d
        imul rbx, rax, 3024292
        add rbx, qword[mem]
        lea rsi, [query]
        mov rdi, rbx
        call word_slot
        test rax, rax
        je dicty_LBB3_52
        mov eax, dword[rax]
        test rax, rax
        je dicty_LBB3_52
        add rbx, rax
        add rbx, 524287
dicty_LBB3_45:
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne dicty_LBB3_45
        xor eax, eax
dicty_LBB3_47:
        test al, al
        jne dicty_LBB3_54
        mov al, byte[rbx]
        inc rbx
        jmp dicty_LBB3_47
dicty_LBB3_49:
        test r14d, r14d
        lea rax, [dicty_L_str_4]
        lea rsi, [dicty_L_str_3]
        cmove rsi, rax
        lea rdi, [header]
        call set_label
        test r12b, r12b
        je dicty_LBB3_53
dicty_LBB3_50:
        lea rdi, [answer]
        lea rsi, [dicty_L_str_5]
        jmp dicty_LBB3_51
dicty_LBB3_52:
        lea rdi, [answer]
        lea rsi, [dicty_L_str_7]
        jmp dicty_LBB3_51
dicty_LBB3_53:
        lea rdi, [answer]
        lea rsi, [dicty_L_str_6]
dicty_LBB3_51:
        call set_label
dicty_LBB3_61:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp wrap
dicty_LBB3_54:
        xor r14d, r14d
        lea r15, [answer]
dicty_LBB3_55:
        mov al, byte[rbx + r14]
        test al, al
        je dicty_LBB3_60
        movzx edi, al
        test r14, r14
        je dicty_LBB3_58
        call cp_lower
        jmp dicty_LBB3_59
dicty_LBB3_58:
        call cp_upper
dicty_LBB3_59:
        mov byte[r14 + r15], al
        inc r14
        jmp dicty_LBB3_55
dicty_LBB3_60:
        mov byte[r14 + r15], 0
        mov byte[found], 1
        jmp dicty_LBB3_61
dicty_LBB3_62:
        xor r9d, r9d
dicty_LBB3_63:
        xor r12d, r12d
        test r9d, r9d
        setne r12b
        jmp dicty_LBB3_36
wrap:
        push rbp
        mov rbp, rsp
        and dword[scroll], 0
        and dword[lines], 0
        mov eax, dword[client_width]
        add eax, -20
        push 8
        pop rcx
        cdq
        idiv ecx
        xor edi, edi
        test eax, eax
        cmovle eax, edi
        lea rcx, [answer]
        lea rdx, [row_start]
        lea rsi, [row_size]
        xor r8d, r8d
dicty_LBB4_1:
        movsxd r8, r8d
        cmp byte[r8 + rcx], 0
        je dicty_LBB4_12
        xor r10d, r10d
        xor r9d, r9d
dicty_LBB4_3:
        cmp rax, r10
        je dicty_LBB4_4
        lea r11, [r8 + r10]
        movzx r11d, byte[rcx + r11]
        cmp r11d, 32
        je dicty_LBB4_10
        test r11d, r11d
        je dicty_LBB4_5
        jmp dicty_LBB4_11
dicty_LBB4_10:
        mov r9d, r10d
dicty_LBB4_11:
        inc r10
        jmp dicty_LBB4_3
dicty_LBB4_4:
        mov r10d, eax
dicty_LBB4_5:
        movsxd r10, r10d
        lea r11, [r10 + r8]
        test r9d, r9d
        cmove r9d, r10d
        cmp byte[rcx + r11], 0
        cmove r9d, r10d
        mov dword[rdx + 4*rdi], r8d
        lea r10, [rdi + 1]
        mov dword[lines], r10d
        mov dword[rsi + 4*rdi], r9d
        lea edi, [r9 + r8]
        movsxd rdi, edi
        add r8d, r9d
        dec r8d
        add rdi, rcx
dicty_LBB4_6:
        inc r8d
        cmp byte[rdi], 32
        lea rdi, [rdi + 1]
        je dicty_LBB4_6
        mov rdi, r10
        jmp dicty_LBB4_1
dicty_LBB4_12:
        pop rbp
        ret
stop_voice:
        cmp dword[playing], 0
        je dicty_LBB5_2
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
dicty_LBB5_2:
        and dword[playing], 0
        ret
remove_selection:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, dword[anchor]
        mov r14d, dword[caret]
        mov r13d, r12d
        sub r13d, r14d
        mov eax, r14d
        cmovl eax, r12d
        mov dword[rbp - 44], eax
        mov r15d, r14d
        cmovg r15d, r12d
        lea rbx, [query]
        mov rdi, rbx
        call length_of
        sub r14d, r12d
        cmovge r14d, r13d
        movsxd rcx, r15d
        cdqe
dicty_LBB6_1:
        cmp rcx, rax
        jg dicty_LBB6_2
        mov dl, byte[rcx + rbx]
        lea esi, [r14 + rcx]
        movsxd rsi, esi
        mov byte[rsi + rbx], dl
        inc rcx
        jmp dicty_LBB6_1
dicty_LBB6_2:
        mov eax, dword[rbp - 44]
        mov dword[caret], eax
        mov dword[anchor], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
append_char:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea r14, [query]
        mov rdi, r14
        call length_of
        cmp eax, 247
        jg dicty_LBB7_4
        movsxd rcx, dword[caret]
        cdqe
dicty_LBB7_2:
        cmp rax, rcx
        jl dicty_LBB7_3
        mov dl, byte[rax + r14]
        mov byte[rax + r14 + 1], dl
        dec rax
        jmp dicty_LBB7_2
dicty_LBB7_3:
        lea eax, [rcx + 1]
        mov dword[caret], eax
        mov byte[rcx + r14], bl
        mov dword[anchor], eax
dicty_LBB7_4:
        pop rbx
        pop r14
        pop rbp
        ret
set_label:
        push rbp
        mov rbp, rsp
        xor eax, eax
dicty_LBB8_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je dicty_LBB8_3
        mov byte[rdi + rax], cl
        inc rax
        jmp dicty_LBB8_1
dicty_LBB8_3:
        mov byte[rdi + rax], 0
        pop rbp
        ret
cp_upper:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 97]
        cmp cl, 26
        setae dl
        mov ecx, eax
        and cl, -16
        cmp cl, -96
        setne sil
        test dl, sil
        jne dicty_LBB9_2
        add al, -32
        jmp dicty_LBB9_5
dicty_LBB9_2:
        cmp cl, -32
        jne dicty_LBB9_4
        add al, -80
        jmp dicty_LBB9_5
dicty_LBB9_4:
        cmp al, -15
        movzx ecx, al
        mov eax, 240
        cmovne eax, ecx
dicty_LBB9_5:
        pop rbp
        ret
cp_lower:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 26
        setae cl
        cmp al, -112
        setge dl
        test dl, cl
        jne dicty_LBB10_2
        or al, 32
        jmp dicty_LBB10_5
dicty_LBB10_2:
        mov ecx, eax
        and cl, -16
        cmp cl, -112
        jne dicty_LBB10_4
        add al, 80
        jmp dicty_LBB10_5
dicty_LBB10_4:
        cmp al, -16
        movzx ecx, al
        mov eax, 241
        cmovne eax, ecx
dicty_LBB10_5:
        pop rbp
        ret
word_slot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov qword[rbp - 48], rdi
        mov r15d, -2128831035
        mov rbx, rsi
dicty_LBB11_1:
        mov al, byte[rbx]
        test al, al
        je dicty_LBB11_2
        movzx edi, al
        call cp_upper
        movzx eax, al
        xor r15d, eax
        imul r15d, r15d, 16777619
        inc rbx
        jmp dicty_LBB11_1
dicty_LBB11_2:
        mov rax, qword[rbp - 48]
        add rax, 524287
        mov qword[rbp - 72], rax
        xor ecx, ecx
        mov qword[rbp - 64], r15
dicty_LBB11_3:
        cmp ecx, 131072
        je dicty_LBB11_4
        lea edx, [rcx + r15]
        and edx, 131071
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + 4*rdx]
        test rbx, rbx
        je dicty_LBB11_12
        mov qword[rbp - 56], rdx
        mov qword[rbp - 80], rcx
        add rbx, qword[rbp - 72]
        xor r13d, r13d
dicty_LBB11_7:
        mov r15b, byte[r14 + r13]
        mov al, byte[rbx + r13]
        test r15b, r15b
        je dicty_LBB11_9
        movzx edi, al
        call cp_upper
        mov r12d, eax
        movzx edi, r15b
        call cp_upper
        inc r13
        cmp r12b, al
        je dicty_LBB11_7
        jmp dicty_LBB11_10
dicty_LBB11_9:
        test al, al
        je dicty_LBB11_11
dicty_LBB11_10:
        mov rcx, qword[rbp - 80]
        inc ecx
        mov r15, qword[rbp - 64]
        jmp dicty_LBB11_3
dicty_LBB11_4:
        xor eax, eax
        jmp dicty_LBB11_13
dicty_LBB11_12:
        mov rax, qword[rbp - 48]
        lea rax, [rax + 4*rdx]
        jmp dicty_LBB11_13
dicty_LBB11_11:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea rax, [rax + 4*rcx]
dicty_LBB11_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, dword[client_width]
        movsxd rdi, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        mov r9, rax
        imul r9, rsi
        shl r9, 2
        shl rax, 2
dicty_LBB12_1:
        cmp rsi, rcx
        jge dicty_LBB12_6
        mov r10, qword[frame]
        add r10, r9
        mov r11, rdi
dicty_LBB12_3:
        cmp r11, rdx
        jge dicty_LBB12_4
        mov dword[r10 + 4*r11], r8d
        inc r11
        jmp dicty_LBB12_3
dicty_LBB12_4:
        inc rsi
        add r9, rax
        jmp dicty_LBB12_1
dicty_LBB12_6:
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
        push rax
        mov ebx, r8d
        mov r14, rcx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        mov edx, dword[client_width]
        xor esi, esi
        test r15d, r15d
        cmovle r15d, esi
        imul r12d, edx
        add r12d, r13d
dicty_LBB13_1:
        cmp rsi, r15
        je dicty_LBB13_11
        movzx edi, byte[r14 + rsi]
        test rdi, rdi
        je dicty_LBB13_11
        shl edi, 4
        add rdi, rax
        mov r8, r12
        xor r9d, r9d
dicty_LBB13_4:
        cmp r9, 16
        je dicty_LBB13_12
        mov r10, qword[frame]
        xor ecx, ecx
dicty_LBB13_6:
        cmp rcx, 8
        je dicty_LBB13_7
        movzx r11d, byte[rdi + r9]
        shl r11d, cl
        test r11b, r11b
        jns dicty_LBB13_10
        lea r11d, [r8 + rcx]
        movsxd r11, r11d
        mov dword[r10 + 4*r11], ebx
dicty_LBB13_10:
        inc rcx
        jmp dicty_LBB13_6
dicty_LBB13_7:
        inc r9
        add r8, rdx
        jmp dicty_LBB13_4
dicty_LBB13_12:
        inc rsi
        add r12, 8
        jmp dicty_LBB13_1
dicty_LBB13_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
swap_language:
        push rbp
        mov rbp, rsp
        call stop_voice
        xor byte[russian], 1
        and dword[anchor], 0
        lea rdi, [query]
        call length_of
        mov dword[caret], eax
        pop rbp
        jmp translate
pronounce:
        cmp dword[playing], 0
        jne stop_voice
        cmp byte[found], 1
        jne dicty_LBB15_15
        cmp dword[russian], 0
        jne dicty_LBB15_15
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, dword[voice_size]
        test ebx, ebx
        jg dicty_LBB15_5
        mov esi, 6048584
        add rsi, qword[mem]
        lea rdi, [dicty_L_str_11]
        mov edx, 5242880
        call load_bounded
        mov rbx, rax
        mov dword[voice_size], ebx
dicty_LBB15_5:
        lea r14, [answer]
        mov rdi, r14
        call length_of
        mov rdx, qword[mem]
        lea rcx, [rdx + 11295560]
        cdqe
        xor esi, esi
dicty_LBB15_6:
        cmp rsi, rax
        jg dicty_LBB15_7
        mov dil, byte[rsi + r14]
        mov byte[rcx + rsi], dil
        inc rsi
        jmp dicty_LBB15_6
dicty_LBB15_7:
        test ebx, ebx
        jle dicty_LBB15_8
        add rdx, 6048584
        mov qword[voice], rdx
        mov dword[voice+24], ebx
        mov qword[voice+16], rcx
        xorps xmm0, xmm0
        movups dqword[voice+28], xmm0
dicty_LBB15_11:
        mov rax, qword[voice+16]
        cmp byte[rax], 0
        je dicty_LBB15_8
        call voice_select
        test eax, eax
        je dicty_LBB15_11
        xor ecx, ecx
        xor edx, edx
        test eax, eax
        setg dl
        mov dword[playing], edx
        lea rax, [dicty_L_str_12]
        cmovle rcx, rax
        jmp dicty_LBB15_14
dicty_LBB15_8:
        and dword[playing], 0
        lea rcx, [dicty_L_str_12]
dicty_LBB15_14:
        mov qword[problem], rcx
        pop rbx
        pop r14
        pop rbp
dicty_LBB15_15:
        ret
copy_text:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov edx, 11291464
        add rdx, qword[mem]
        movsxd rax, esi
        xor esi, esi
        push 1
        pop r8
        push 2
        pop r9
        xor r10d, r10d
dicty_LBB16_1:
        movsxd rcx, r10d
        cmp rsi, rax
        jge dicty_LBB16_17
        cmp r10d, 4094
        jge dicty_LBB16_17
        mov r11b, byte[rdi + rsi]
        test r11b, r11b
        js dicty_LBB16_5
        mov ecx, r8d
        mov ebx, r10d
        jmp dicty_LBB16_15
dicty_LBB16_5:
        movzx ebx, r11b
        cmp r11b, -81
        ja dicty_LBB16_8
        add ebx, 912
        jmp dicty_LBB16_7
dicty_LBB16_8:
        and r11b, -16
        cmp r11b, -32
        jne dicty_LBB16_10
        add ebx, 864
dicty_LBB16_7:
        mov r11d, ebx
dicty_LBB16_14:
        mov r14d, r11d
        shr r14d, 6
        or r14b, -64
        lea ebx, [r10 + 1]
        mov byte[rdx + rcx], r14b
        and r11b, 63
        or r11b, -128
        mov ecx, r9d
dicty_LBB16_15:
        add r10d, ecx
        movsxd rcx, ebx
        mov byte[rdx + rcx], r11b
dicty_LBB16_16:
        inc rsi
        jmp dicty_LBB16_1
dicty_LBB16_10:
        cmp ebx, 240
        je dicty_LBB16_13
        cmp ebx, 241
        jne dicty_LBB16_16
        mov r11d, 1105
        jmp dicty_LBB16_14
dicty_LBB16_13:
        mov r11d, 1025
        jmp dicty_LBB16_14
dicty_LBB16_17:
        test r10d, r10d
        je dicty_LBB16_19
        push 13
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        pop rbx
        pop r14
        pop rbp
        jmp native_call
dicty_LBB16_19:
        pop rbx
        pop r14
        pop rbp
        ret
voice_select:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, dword[voice+24]
        lea ecx, [r12 - 5242881]
        push -1
        pop rax
        cmp ecx, -5242869
        jb dicty_LBB17_31
        mov r15, qword[voice]
        mov rax, qword[voice+16]
        mov qword[rbp - 64], rax
        lea ebx, [r12 - 8]
        mov qword[rbp - 72], 0
        push 1
        pop rax
        mov qword[rbp - 56], rax
        xor r13d, r13d
dicty_LBB17_2:
        cmp r13, rbx
        ja dicty_LBB17_30
        cmp r13, 2047
        ja dicty_LBB17_30
        mov eax, dword[r15 + r13]
        test rax, rax
        je dicty_LBB17_30
        cmp eax, r12d
        jae dicty_LBB17_6
        mov r14b, byte[r15 + rax]
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        call cp_lower
        add r13, 8
        cmp r14b, al
        jne dicty_LBB17_2
        mov r13d, dword[r15 + r13 - 4]
        test r13, r13
        je dicty_LBB17_30
        lea eax, [r12 - 3]
        mov dword[rbp - 56], eax
        xor esi, esi
dicty_LBB17_10:
        cmp esi, 255
        ja dicty_LBB17_6
        cmp r13, rbx
        ja dicty_LBB17_6
        movsxd rax, dword[r15 + r13]
        lea ecx, [rax - 1]
        cmp ecx, dword[rbp - 56]
        jae dicty_LBB17_6
        mov r14b, byte[r15 + rax + 1]
        cmp r14b, 1
        push 2
        pop rcx
        mov edx, ecx
        sbb edx, 0
        mov ecx, eax
        mov qword[rbp - 72], rdx
        add rcx, rdx
        cmp byte[r15 + rcx], 0
        jne dicty_LBB17_32
        mov al, byte[r15 + rax]
        mov byte[rbp - 41], al
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        mov dword[rbp - 48], esi
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp byte[rbp - 41], al
        jne dicty_LBB17_32
        test r14b, r14b
        je dicty_LBB17_17
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax + 1]
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp r14b, al
        je dicty_LBB17_17
dicty_LBB17_32:
        inc esi
        add r13, 8
        jmp dicty_LBB17_10
dicty_LBB17_17:
        mov esi, dword[r15 + r13 + 4]
        sub r12d, esi
        setb cl
        cmp r12d, 46
        setb dl
        or dl, cl
        je dicty_LBB17_18
dicty_LBB17_6:
        push -1
        pop rax
        jmp dicty_LBB17_31
dicty_LBB17_18:
        cmp dword[r15 + rsi], 1179011410
        push -1
        pop rax
        jne dicty_LBB17_31
        add r15, rsi
        cmp dword[r15 + 8], 1163280727
        jne dicty_LBB17_31
        cmp dword[r15 + 12], 544501094
        jne dicty_LBB17_31
        cmp dword[r15 + 16], 18
        jne dicty_LBB17_31
        cmp dword[r15 + 20], 65537
        jne dicty_LBB17_31
        cmp dword[r15 + 24], 22050
        jne dicty_LBB17_31
        cmp byte[r15 + 34], 16
        jne dicty_LBB17_31
        cmp byte[r15 + 35], 0
        jne dicty_LBB17_31
        cmp dword[r15 + 38], 1635017060
        jne dicty_LBB17_31
        mov edx, dword[r15 + 42]
        add r12d, -46
        lea ecx, [rdx - 1]
        cmp ecx, r12d
        jae dicty_LBB17_31
        cmp edx, 2000001
        setae cl
        or cl, dl
        test cl, 1
        jne dicty_LBB17_31
        add r15, 46
        mov qword[voice+8], r15
        shr edx, 1
        mov dword[voice+28], edx
        and dword[voice+32], 0
        mov eax, dword[rbp - 72]
        mov qword[rbp - 56], rax
dicty_LBB17_30:
        mov rax, qword[rbp - 64]
        add rax, qword[rbp - 56]
        mov qword[voice+16], rax
        mov rax, qword[rbp - 72]
dicty_LBB17_31:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dicty_L_str:
        db 83,112,101,101,99,104,32,112,108,97,121,98,97,99,107,32,117,110,97,118,97,105,108,97,98,108,101,0
dicty_L_str_1:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,82,85,83,95,69,78,71,46,68,73,67,84,0
dicty_L_str_2:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,69,78,71,95,82,85,83,46,68,73,67,84,0
dicty_L_str_3:
        db 82,85,83,26,69,78,71,0
dicty_L_str_4:
        db 69,78,71,26,82,85,83,0
dicty_L_str_5:
        db 68,105,99,116,105,111,110,97,114,121,32,117,110,97,118,97,105,108,97,98,108,101,0
dicty_L_str_6:
        db 68,105,99,116,105,111,110,97,114,121,32,108,111,97,100,101,100,0
dicty_L_str_7:
        db 87,111,114,100,32,105,115,110,39,116,32,102,111,117,110,100,32,105,110,32,116,104,101,32,100,105,99,116,105,111,110,97,114,121,0
dicty_L_str_8:
        db 26,0
dicty_L_str_9:
        db 82,85,83,32,32,32,32,32,69,78,71,0
dicty_L_str_10:
        db 69,78,71,32,32,32,32,32,82,85,83,0
dicty_L_str_11:
        db 47,75,79,76,73,66,82,73,79,83,47,83,80,69,69,67,72,47,77,65,82,65,84,46,83,77,80,0
dicty_L_str_12:
        db 83,112,101,101,99,104,32,100,97,116,97,32,117,110,97,118,97,105,108,97,98,108,101,0
        align 16
ru_key.table:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,169,230,227,170,165,173,163,232,233,167,229,234,0,0,228,235,162,160,175,224,174,171,164,166,237,241,0,0,239,231,225,172,168,226,236,161,238,46
virtual at dicty_bss
        align 8
mem:
        rb 8
        align 4
retry_resize:
        rb 1
        align 4
playing:
        rb 4
        align 4
lines:
        rb 4
        align 16
row_start:
        rb 16384
        align 4
scroll:
        rb 4
        align 4
client_height:
        rb 4
        align 4
left:
        rb 4
        align 16
query:
        rb 249
        align 4
client_width:
        rb 4
        align 8
voice:
        rb 2096
        align 8
problem:
        rb 8
        align 8
frame:
        dq 0
        align 4
caret:
        rb 4
        align 4
russian:
        rb 4
        align 4
anchor:
        rb 4
        align 4
found:
        rb 1
        align 4
ready:
        rb 8
        align 16
header:
        rb 249
        align 16
answer:
        rb 4096
        align 16
row_size:
        rb 16384
        align 4
voice_size:
        rb 4
assert $ <= 0x1007fc000
end virtual
