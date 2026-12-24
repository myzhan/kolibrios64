; Generated native x86-64 assembly.
        align 16
control_LCPI0_0:
        dq 0x4065c00000000000
        dq 0x4067a00000000000
control_LCPI0_1:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
control_LCPI0_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
control_LCPI0_7:
        dd 4294967294
        dd 4294967294
        dd 4294967295
        dd 4294967295
control_LCPI0_8:
        dd 4294967092
        dd 4294967072
        db 4 dup 0
        db 4 dup 0
        align 8
control_LCPI0_3:
        dq 0x412e848000000000
control_LCPI0_4:
        dq 0x3fe0000000000000
control_LCPI0_5:
        dq 0x4077f00000000000
control_LCPI0_6:
        dq 0x4075d00000000000
control_LCPI0_9:
        dq 0x3ff428a2f994abf4
control_LCPI0_10:
        dq 0x3ff0000000000000
control_LCPI0_11:
        dq 0x40b0000000000000
control_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 3145744
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r13
        test rax, rax
        jle control_LBB0_164
        mov qword[mem], rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 27525895
        mov ecx, 1310740
        xor r8d, r8d
        call native_call
        test rax, rax
        js control_LBB0_164
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [control_L_str]
        push 35
        pop rsi
        push 20
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call native_call
        lea rax, [control_L_str_1]
        mov qword[message], rax
        test rbx, rbx
        je control_LBB0_5
        cmp byte[rbx], 0
        je control_LBB0_5
        mov rdi, rbx
        call cnc_load_file
control_LBB0_5:
        push 15
        pop rbx
        push 18
        pop r13
        push 10
        pop r14
control_LBB0_6:
        xor edi, edi
        xor esi, esi
        mov edx, 775
        mov ecx, 420
        mov r8d, 15395562
        call rect
        mov edi, ebx
        push 13
        pop r15
        mov esi, r15d
        lea rdx, [control_L_str_6]
        push 20
        pop r12
        mov ecx, r12d
        xor r8d, r8d
        call text
        mov edi, 424
        mov esi, r15d
        lea rdx, [control_L_str_7]
        mov ecx, r12d
        xor r8d, r8d
        call text
        mov edi, ebx
        push 50
        pop rsi
        mov edx, 384
        mov ecx, 350
        mov r8d, 16777168
        call rect
        cmp dword[total], 0
        je control_LBB0_42
        mov rbx, qword[mem]
        movsd xmm2, qword[pany]
        movhpd xmm2, qword[panx]
        addpd xmm2, dqword[control_LCPI0_0]
        movapd xmm1, dqword[low]
        movapd xmm3, dqword[span]
        mulpd xmm3, dqword[control_LCPI0_1]
        mov r8d, dword[printed]
        movsd xmm4, qword[scale]
        unpcklpd xmm4, xmm4
        movsd xmm5, qword[zoom]
        unpcklpd xmm5, xmm5
        lea r9, [rbx + 48]
        xorpd xmm0, xmm0
        mov al, 1
        xor r15d, r15d
        xor r10d, r10d
control_LBB0_8:
        mov ecx, dword[rbx + 8]
        movsxd rdx, ecx
control_LBB0_9:
        mov rdi, r15
        mov rsi, r15
        shl rsi, 6
        add rsi, r9
control_LBB0_10:
        cmp rdi, rdx
        jge control_LBB0_23
        mov r15, rdi
        cmp dword[rsi + 16], 0
        jne control_LBB0_15
        lea rdi, [r15 + 1]
        cmp rcx, rdi
        je control_LBB0_14
        cmp dword[rsi + 80], 0
        lea rsi, [rsi + 64]
        mov al, 1
        jne control_LBB0_10
control_LBB0_14:
        inc r10d
        inc r15
        mov al, 1
        jmp control_LBB0_9
control_LBB0_15:
        mov qword[rbp - 184], rbx
        mov dword[rbp - 72], r8d
        mov ebx, r10d
        cmp r10d, r8d
        mov r13d, 128
        mov ecx, 16711680
        cmovl r13d, ecx
        test al, 1
        cmovne r13d, ecx
        and qword[rbp - 128], 0
        mov rcx, 4607182418800017408
        mov qword[rbp - 80], rcx
        movupd xmm6, dqword[rsi]
        movapd dqword[rbp - 144], xmm1
        subpd xmm6, xmm1
        movapd dqword[rbp - 64], xmm3
        subpd xmm6, xmm3
        movapd dqword[rbp - 272], xmm4
        mulpd xmm6, xmm4
        shufpd xmm6, xmm6, 1
        movapd dqword[rbp - 256], xmm5
        mulpd xmm6, xmm5
        movapd xmm1, xmm2
        subpd xmm1, xmm6
        movapd dqword[rbp - 96], xmm2
        addpd xmm6, xmm2
        movsd xmm6, xmm1
        movzx eax, al
        movd xmm1, eax
        pshufd xmm2, xmm1, 0
        pslld xmm2, 31
        psrad xmm2, 31
        movapd xmm1, xmm6
        andpd xmm1, xmm2
        andnpd xmm2, xmm0
        orpd xmm2, xmm1
        movapd dqword[rbp - 240], xmm6
        subpd xmm6, xmm2
        movapd dqword[rbp - 160], xmm6
        movapd xmm0, xmm6
        unpckhpd xmm0, xmm6
        movapd dqword[rbp - 224], xmm0
        xorpd xmm0, dqword[control_LCPI0_2]
        movapd dqword[rbp - 176], xmm2
        pshufd xmm1, xmm2, 238
        movdqa dqword[rbp - 208], xmm1
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 80]
        mov r12, r9
        call clip
        mov r9, r12
        test eax, eax
        je control_LBB0_22
        movsd xmm1, qword[control_LCPI0_5]
        subsd xmm1, qword[rbp - 208]
        movapd xmm0, dqword[rbp - 224]
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 80]
        call clip
        mov r9, r12
        test eax, eax
        je control_LBB0_22
        movapd xmm0, dqword[rbp - 160]
        xorpd xmm0, dqword[control_LCPI0_2]
        movdqa xmm1, dqword[rbp - 176]
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 80]
        call clip
        mov r9, r12
        test eax, eax
        je control_LBB0_22
        movsd xmm1, qword[control_LCPI0_6]
        subsd xmm1, qword[rbp - 176]
        movapd xmm0, dqword[rbp - 160]
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 80]
        call clip
        mov r9, r12
        test eax, eax
        je control_LBB0_22
        movsd xmm0, qword[rbp - 128]
        unpcklpd xmm0, xmm0
        movapd xmm4, dqword[rbp - 160]
        mulpd xmm0, xmm4
        movapd xmm3, dqword[rbp - 176]
        addpd xmm0, xmm3
        movapd xmm2, dqword[control_LCPI0_1]
        addpd xmm0, xmm2
        cvttpd2dq xmm0, xmm0
        movsd xmm1, qword[rbp - 80]
        unpcklpd xmm1, xmm1
        mulpd xmm1, xmm4
        addpd xmm1, xmm3
        addpd xmm1, xmm2
        cvttpd2dq xmm1, xmm1
        movapd xmm2, xmm1
        psubd xmm2, xmm0
        movdqa xmm3, xmm2
        psrad xmm3, 31
        pxor xmm2, xmm3
        psubd xmm2, xmm3
        movd eax, xmm2
        pshufd xmm2, xmm2, 85
        movd ecx, xmm2
        mov edx, ecx
        sub edx, eax
        mov esi, eax
        neg esi
control_LBB0_20:
        movd edi, xmm0
        imul edi, edi, 775
        pshufd xmm3, xmm0, 85
        movd r8d, xmm3
        add edi, r8d
        add edi, 38765
        movsxd rdi, edi
        lea r8, [frame]
        mov dword[r8 + 4*rdi], r13d
        movdqa xmm3, xmm0
        pcmpeqd xmm3, xmm1
        pshufd xmm3, xmm3, 80
        movmskpd edi, xmm3
        cmp edi, 3
        je control_LBB0_22
        movd xmm3, edx
        pslld xmm3, 1
        movd xmm4, esi
        movdqa xmm5, xmm2
        punpckldq xmm5, xmm3
        punpckldq xmm3, xmm4
        pcmpgtd xmm5, xmm3
        movdqa xmm3, xmm1
        pcmpgtd xmm3, xmm0
        pand xmm3, dqword[control_LCPI0_7]
        pandn xmm3, xmm5
        pextrw edi, xmm5, 2
        test dil, 1
        mov edi, 0
        cmovne edi, eax
        sub edx, edi
        paddd xmm0, xmm3
        movd edi, xmm5
        test dil, 1
        mov edi, 0
        cmovne edi, ecx
        add edx, edi
        jmp control_LBB0_20
control_LBB0_22:
        mov r10d, ebx
        inc r10d
        inc r15
        xor eax, eax
        push 18
        pop r13
        mov rbx, qword[rbp - 184]
        movapd xmm2, dqword[rbp - 96]
        movapd xmm1, dqword[rbp - 144]
        movapd xmm3, dqword[rbp - 64]
        mov r8d, dword[rbp - 72]
        movapd xmm4, dqword[rbp - 272]
        movapd xmm5, dqword[rbp - 256]
        movapd xmm0, dqword[rbp - 240]
        jmp control_LBB0_8
control_LBB0_23:
        xor r12d, r12d
        push 15
        pop rbx
control_LBB0_24:
        cmp r12, 4
        je control_LBB0_42
        mov rax, r12
        sub rax, 2
        lea rcx, [low]
        lea rcx, [rcx + 8*r12]
        lea rdx, [span]
        lea rax, [rdx + 8*rax]
        cmovb rax, rcx
        movsd xmm0, qword[rax]
        movapd xmm1, xmm0
        xorpd xmm1, dqword[control_LCPI0_2]
        xor edi, edi
        ucomisd xmm1, xmm0
        maxsd xmm1, xmm0
        mulsd xmm1, qword[control_LCPI0_3]
        addsd xmm1, qword[control_LCPI0_4]
        cvttsd2si rcx, xmm1
        jbe control_LBB0_28
        test rcx, rcx
        je control_LBB0_28
        mov byte[rbp - 128], 45
        push 1
        pop rdi
control_LBB0_28:
        mov esi, 1000000
control_LBB0_29:
        mov rax, rcx
        cqo
        idiv rsi
        cmp rax, 9
        jle control_LBB0_32
        imul rsi, rsi, 10
        jmp control_LBB0_29
control_LBB0_31:
        mov rax, rsi
        cqo
        idiv r14
        mov rsi, rax
control_LBB0_32:
        cmp rsi, 100000
        je control_LBB0_34
        test rsi, rsi
        je control_LBB0_37
        jmp control_LBB0_35
control_LBB0_34:
        movsxd rax, edi
        inc edi
        mov byte[rbp + rax - 128], 46
control_LBB0_35:
        mov rax, rcx
        cqo
        idiv rsi
        add al, 48
        movsxd rcx, edi
        inc edi
        mov byte[rbp + rcx - 128], al
        mov rcx, rdx
        cmp rsi, 1000000
        jg control_LBB0_31
        test rcx, rcx
        jne control_LBB0_31
control_LBB0_37:
        movsxd rax, edi
        mov byte[rbp + rax - 128], 0
        lea rdx, [control_L_str_15]
        test r12d, r12d
        je control_LBB0_41
        cmp r12d, 1
        jne control_LBB0_40
        lea rdx, [control_L_str_16]
        jmp control_LBB0_41
control_LBB0_40:
        cmp r12, 2
        lea rdx, [control_L_str_18]
        lea rax, [control_L_str_17]
        cmove rdx, rax
control_LBB0_41:
        imul r15d, r12d, 10
        add r15d, 53
        mov edi, r13d
        mov esi, r15d
        push 8
        pop rcx
        xor r8d, r8d
        call text
        cmp r12, 2
        push 66
        pop rdi
        push 60
        pop rax
        cmovb edi, eax
        mov esi, r15d
        lea rdx, [rbp - 128]
        push 24
        pop rcx
        xor r8d, r8d
        call text
        inc r12
        jmp control_LBB0_24
control_LBB0_42:
        mov edi, ebx
        push 27
        pop rsi
        push 20
        pop rdx
        push 1
        pop rcx
        xor r8d, r8d
        call button
        push 50
        pop rdi
        push 30
        pop rsi
        mov edx, 350
        push 17
        pop rcx
        mov r8d, 4219253
        call rect
        push 51
        pop r15
        mov edi, r15d
        push 31
        pop r12
        mov esi, r12d
        mov edx, 348
        mov ecx, ebx
        mov r8d, 13160660
        call rect
        mov ecx, dword[total]
        test ecx, ecx
        je control_LBB0_44
        imul eax, dword[printed], 348
        cdq
        idiv ecx
        mov edi, r15d
        mov esi, r12d
        mov edx, eax
        mov ecx, ebx
        mov r8d, 7518187
        call rect
control_LBB0_44:
        cmp dword[port], 0
        lea r12, [control_L_str_8]
        mov r8, r12
        lea rax, [control_L_str_9]
        cmove r8, rax
        mov edi, 433
        push 27
        pop r15
        mov esi, r15d
        push 95
        pop rdx
        push -1
        pop r13
        mov ecx, r13d
        call button
        mov edi, 538
        mov esi, r15d
        push 20
        pop rbx
        mov edx, ebx
        push 2
        pop rcx
        xor r8d, r8d
        call button
        mov edi, 563
        mov esi, r15d
        mov edx, ebx
        push 3
        pop rcx
        xor r8d, r8d
        call button
        xor edi, edi
        push 78
        pop rsi
        mov edx, 270
        lea rcx, [control_L_str_10]
        call field
        push 1
        pop rdi
        push 121
        pop rsi
        mov edx, 150
        lea rcx, [control_L_str_11]
        call field
        mov edi, 731
        push 75
        pop rsi
        mov edx, ebx
        xor ecx, ecx
        xor r8d, r8d
        call button
        mov edi, 437
        mov esi, 378
        push 86
        pop rdx
        mov ecx, r13d
        lea r8, [control_L_str_12]
        call button
        mov edi, 616
        mov esi, 378
        mov edx, 136
        push 4
        pop rcx
        lea r8, [control_L_str_13]
        call button
        mov rdx, qword[message]
        mov edi, 433
        mov esi, 354
        push 54
        pop rcx
        mov r8d, 4219253
        call text
        cmp byte[menu], 1
        push 93
        pop r13
        jne control_LBB0_50
        mov edi, 433
        push 47
        pop rsi
        push 95
        pop rdx
        push 39
        pop rcx
        mov r8d, 6780545
        call rect
        xor ebx, ebx
        push 53
        pop rax
        mov r15d, eax
control_LBB0_46:
        cmp ebx, 2
        je control_LBB0_50
        mov r8d, 13887217
        cmp ebx, dword[port_choice]
        je control_LBB0_49
        mov r8d, 16777215
control_LBB0_49:
        lea esi, [r15 - 5]
        mov edi, 434
        mov edx, r13d
        push 18
        pop rcx
        call rect
        test ebx, ebx
        mov rdx, r12
        lea rax, [control_L_str_14]
        cmove rdx, rax
        mov edi, 438
        mov esi, r15d
        push 14
        pop rcx
        xor r8d, r8d
        call text
        inc ebx
        add r15d, 18
        jmp control_LBB0_46
control_LBB0_50:
        mov edi, 775
        mov esi, 420
        call present
        xor r13d, r13d
        lea rbx, [dialog_pid]
        cmp qword[rbx], 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
        cmp byte[dragging], 0
        push 1
        pop rax
        cmovne rdx, rax
        mov esi, 2075
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne control_LBB0_164
        cmp qword[rbx], 0
        je control_LBB0_54
        call poll_file_dialog
        cmp rax, 1
        jne control_LBB0_54
        lea rdi, [dialog_path]
        call cnc_load_file
control_LBB0_54:
        test r12b, 1
        push 15
        pop rbx
        je control_LBB0_59
        call key_event
        mov r15d, eax
        test r15w, r15w
        js control_LBB0_59
        mov ecx, r15d
        shr ecx, 8
        mov eax, 255
        and ecx, eax
        mov al, byte[menu]
        cmp ecx, 1
        jne control_LBB0_82
        test al, 1
        je control_LBB0_164
control_LBB0_58:
        mov byte[menu], 0
control_LBB0_59:
        test r12b, 8
        jne control_LBB0_65
control_LBB0_60:
        test r12b, 2
        push 18
        pop r13
        jne control_LBB0_62
        test byte[dragging], 1
        je control_LBB0_6
control_LBB0_62:
        call pointer
        movzx edi, ax
        mov r12d, eax
        shr r12d, 16
        mov r15, rax
        shr r15, 32
        bt r15d, 8
        jb control_LBB0_79
control_LBB0_63:
        cmp byte[dragging], 1
        jne control_LBB0_6
        lea eax, [r12 - 400]
        cmp eax, -350
        setb al
        jmp control_LBB0_98
control_LBB0_65:
        call scroll_sample
        movsd xmm6, qword[control_LCPI0_10]
        movsd xmm5, qword[control_LCPI0_9]
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cx
        lea edx, [rcx - 15]
        cmp edx, 383
        ja control_LBB0_60
        mov rdx, rax
        shr rdx, 48
        lea esi, [rdx - 50]
        cmp esi, 349
        ja control_LBB0_60
        cmp dword[total], 0
        je control_LBB0_60
        movsd xmm2, qword[zoom]
        movd xmm0, edx
        movd xmm1, ecx
        punpckldq xmm1, xmm0
        paddd xmm1, dqword[control_LCPI0_8]
        cvtdq2pd xmm0, xmm1
        movsd xmm1, qword[panx]
        movhpd xmm1, qword[pany]
        xor ecx, ecx
control_LBB0_69:
        cmp ecx, 31
        ja control_LBB0_60
        test eax, eax
        je control_LBB0_60
        movapd xmm3, xmm2
        js control_LBB0_73
        divsd xmm3, xmm5
        jmp control_LBB0_74
control_LBB0_73:
        mulsd xmm3, xmm5
control_LBB0_74:
        ucomisd xmm6, xmm3
        jae control_LBB0_77
        ucomisd xmm3, qword[control_LCPI0_11]
        ja control_LBB0_60
        movapd xmm4, xmm3
        divsd xmm4, xmm2
        movapd xmm2, xmm6
        subsd xmm2, xmm4
        unpcklpd xmm4, xmm4
        mulpd xmm1, xmm4
        unpcklpd xmm2, xmm2
        mulpd xmm2, xmm0
        addpd xmm1, xmm2
        movlpd qword[panx], xmm1
        movhpd qword[pany], xmm1
        movsd qword[zoom], xmm3
        jmp control_LBB0_78
control_LBB0_77:
        and qword[pany], 0
        and qword[panx], 0
        mov rdx, 4607182418800017408
        mov qword[zoom], rdx
        xorpd xmm1, xmm1
        movapd xmm3, xmm6
control_LBB0_78:
        inc ecx
        xor edx, edx
        test eax, eax
        setle dl
        lea eax, [rax + 2*rdx]
        dec eax
        movapd xmm2, xmm3
        jmp control_LBB0_69
control_LBB0_79:
        cmp byte[menu], 1
        jne control_LBB0_87
        mov byte[menu], 0
        lea eax, [rdi - 433]
        cmp eax, 95
        setb cl
        lea eax, [r12 - 48]
        cmp eax, 36
        setb dl
        and dl, cl
        cmp dl, 1
        jne control_LBB0_63
        xor ecx, ecx
        cmp eax, 18
        setae cl
        mov dword[port], ecx
        jmp control_LBB0_63
control_LBB0_82:
        test al, 1
        je control_LBB0_91
        cmp ecx, 28
        je control_LBB0_105
        cmp ecx, 80
        je control_LBB0_86
        cmp ecx, 72
        jne control_LBB0_59
control_LBB0_86:
        xor eax, eax
        cmp dword[port_choice], 0
        sete al
        mov dword[port_choice], eax
        jmp control_LBB0_59
control_LBB0_87:
        lea ecx, [rdi - 15]
        cmp ecx, 384
        setae dl
        lea esi, [r12 - 400]
        cmp esi, -350
        setb sil
        or sil, dl
        je control_LBB0_97
        lea edx, [r12 - 27]
        cmp edx, 19
        mov esi, 720
        ja control_LBB0_126
        cmp ecx, 19
        ja control_LBB0_106
        and qword[pany], 0
        mov rcx, 4607182418800017408
        mov qword[zoom], rcx
        and qword[panx], 0
        jmp control_LBB0_126
control_LBB0_91:
        mov qword[rbp - 96], rcx
        mov eax, dword[focus]
        imul r13, rax, 4104
        lea rax, [fields]
        lea rdi, [rax + r13]
        mov qword[rbp - 64], rdi
        call length
        mov dword[rbp - 144], eax
        mov qword[rbp - 72], r13
        lea rax, [fields]
        mov r13d, dword[r13 + rax + 4096]
        call modifiers
        mov esi, dword[rbp - 144]
        movsxd r8, esi
        test al, 4
        jne control_LBB0_102
        cmp dword[selected], 0
        mov rdx, qword[rbp - 96]
        je control_LBB0_95
        cmp edx, 83
        je control_LBB0_113
        cmp edx, 14
        je control_LBB0_113
control_LBB0_95:
        mov eax, r15d
        mov ecx, 255
        and eax, ecx
        add eax, -32
        cmp eax, 94
        ja control_LBB0_118
        mov byte[rbp - 128], r15b
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 128]
        push 1
        pop rdx
        jmp control_LBB0_114
control_LBB0_97:
        mov byte[dragging], 1
        mov dword[dx], edi
        mov dword[dy], r12d
        xor eax, eax
control_LBB0_98:
        lea ecx, [rdi - 399]
        cmp ecx, -384
        setb cl
        or cl, al
        test cl, 1
        jne control_LBB0_100
        mov eax, edi
        sub eax, dword[dx]
        cvtsi2sd xmm0, eax
        addsd xmm0, qword[panx]
        mov eax, r12d
        sub eax, dword[dy]
        cvtsi2sd xmm1, eax
        addsd xmm1, qword[pany]
        movsd qword[panx], xmm0
        movsd qword[pany], xmm1
        mov dword[dx], edi
        mov dword[dy], r12d
control_LBB0_100:
        test r15b, 1
        jne control_LBB0_6
        mov byte[dragging], 0
        jmp control_LBB0_6
control_LBB0_102:
        mov rcx, qword[rbp - 96]
        cmp ecx, 30
        je control_LBB0_108
        cmp ecx, 24
        jne control_LBB0_109
        mov r15, r8
        call choose_file
        mov r8, r15
        mov rcx, qword[rbp - 96]
        jmp control_LBB0_109
control_LBB0_105:
        mov eax, dword[port_choice]
        mov dword[port], eax
        jmp control_LBB0_58
control_LBB0_106:
        lea ecx, [rdi - 433]
        cmp ecx, 94
        ja control_LBB0_124
        mov byte[menu], 1
        mov ecx, dword[port]
        mov dword[port_choice], ecx
        jmp control_LBB0_126
control_LBB0_108:
        xor eax, eax
        test esi, esi
        setne al
        mov dword[selected], eax
        mov rax, qword[rbp - 64]
        mov dword[rax + 4096], esi
control_LBB0_109:
        lea eax, [rcx - 45]
        cmp eax, 1
        ja control_LBB0_115
        cmp dword[selected], 0
        je control_LBB0_115
        push 13
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 64]
        mov rcx, r8
        xor r8d, r8d
        call native_call
        test rax, rax
        js control_LBB0_138
        cmp dword[rbp - 96], 45
        jne control_LBB0_59
control_LBB0_113:
        mov rdi, qword[rbp - 64]
        lea rsi, [control_L_str_1]
        xor edx, edx
control_LBB0_114:
        call insert_text
        jmp control_LBB0_59
control_LBB0_115:
        cmp ecx, 47
        jne control_LBB0_59
        lea r15, [paste]
        mov rdi, r15
        call latest_text
        mov edx, -4097
        lea ecx, [rax + rdx]
        cmp ecx, edx
        ja control_LBB0_143
        lea rax, [control_L_str_20]
        jmp control_LBB0_139
control_LBB0_118:
        cmp edx, 54
        ja control_LBB0_120
        mov eax, edx
        mov rcx, 18018797092864000
        bt rcx, rax
        jb control_LBB0_122
control_LBB0_120:
        and dword[selected], 0
        cmp edx, 15
        jne control_LBB0_122
        xor eax, eax
        cmp dword[focus], 0
        sete al
        mov dword[focus], eax
        jmp control_LBB0_59
control_LBB0_122:
        mov eax, edx
        xor eax, 28
        or eax, dword[focus]
        sete al
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        jne control_LBB0_140
        mov rdi, qword[rbp - 64]
        call cnc_load_file
        jmp control_LBB0_59
control_LBB0_124:
        lea ecx, [rdi - 538]
        cmp ecx, 44
        ja control_LBB0_126
        lea rcx, [control_L_str_4]
        mov qword[message], rcx
control_LBB0_126:
        lea ecx, [rdi - 731]
        cmp ecx, 20
        setb cl
        lea edx, [r12 - 75]
        cmp edx, 20
        setb dl
        test cl, dl
        mov qword[rbp - 96], rdi
        je control_LBB0_128
        call choose_file
        mov rdi, qword[rbp - 96]
        jmp control_LBB0_63
control_LBB0_128:
        mov qword[rbp - 64], r15
        add eax, -451
        xor r15d, r15d
        xor edx, edx
        mov cx, 6
        div cx
        movzx eax, ax
        mov dword[rbp - 144], eax
        mov qword[rbp - 72], r12
        mov r13d, r12d
        push 96
        pop rbx
        lea r12, [fields]
control_LBB0_129:
        cmp rbx, 182
        je control_LBB0_135
        cmp edi, 433
        jb control_LBB0_134
        cmp rbx, 96
        mov eax, 600
        cmove eax, esi
        cmp edi, eax
        setb al
        lea rcx, [rbx - 32]
        cmp rcx, r13
        setbe cl
        cmp rbx, r13
        seta dl
        and dl, cl
        and dl, al
        cmp dl, 1
        jne control_LBB0_134
        cmp edi, 454
        setae al
        and dword[selected], 0
        lea rcx, [rbx - 18]
        mov dword[focus], r15d
        cmp rcx, r13
        setbe cl
        and cl, al
        cmp cl, 1
        jne control_LBB0_134
        mov rdi, r12
        call length
        mov rdi, qword[rbp - 96]
        mov esi, 720
        mov ecx, dword[r12 + 4100]
        add ecx, dword[rbp - 144]
        cmp ecx, eax
        cmovge ecx, eax
        mov dword[r12 + 4096], ecx
control_LBB0_134:
        add r12, 4104
        inc r15d
        add rbx, 43
        jmp control_LBB0_129
control_LBB0_135:
        mov r12, qword[rbp - 72]
        lea eax, [r12 - 378]
        cmp eax, 20
        push 15
        pop rbx
        push 18
        pop r13
        mov r15, qword[rbp - 64]
        jae control_LBB0_63
        lea eax, [rdi - 437]
        cmp eax, 86
        setae cl
        lea eax, [rdi - 616]
        cmp eax, 136
        setae dl
        test cl, dl
        jne control_LBB0_63
        cmp eax, 136
        lea rax, [control_L_str_1]
        lea rcx, [control_L_str_4]
        cmovb rax, rcx
        mov qword[message], rax
        jmp control_LBB0_63
control_LBB0_138:
        lea rax, [control_L_str_19]
        jmp control_LBB0_139
control_LBB0_140:
        cmp edx, 79
        je control_LBB0_149
        cmp edx, 71
        jne control_LBB0_150
        mov rax, qword[rbp - 64]
        and dword[rax + 4096], 0
        jmp control_LBB0_59
control_LBB0_143:
        lea ecx, [rax - 1]
        cmp byte[rcx + r15], 0
        cmove eax, ecx
        xor ecx, ecx
control_LBB0_144:
        cmp rax, rcx
        je control_LBB0_147
        mov dl, byte[rcx + r15]
        add dl, -127
        inc rcx
        cmp dl, -96
        ja control_LBB0_144
        lea rax, [control_L_str_21]
control_LBB0_139:
        mov qword[message], rax
        jmp control_LBB0_59
control_LBB0_147:
        test rax, rax
        je control_LBB0_59
        mov rdi, qword[rbp - 64]
        lea rsi, [paste]
        mov edx, eax
        jmp control_LBB0_114
control_LBB0_149:
        mov rax, qword[rbp - 64]
        mov dword[rax + 4096], esi
        jmp control_LBB0_59
control_LBB0_150:
        cmp edx, 75
        jne control_LBB0_153
        test r13d, r13d
        je control_LBB0_153
        mov rax, qword[rbp - 64]
        dec dword[rax + 4096]
        jmp control_LBB0_59
control_LBB0_153:
        cmp edx, 77
        jne control_LBB0_156
        cmp r13d, esi
        jge control_LBB0_156
        mov rax, qword[rbp - 64]
        inc dword[rax + 4096]
        jmp control_LBB0_59
control_LBB0_156:
        cmp edx, 14
        jne control_LBB0_159
        test r13d, r13d
        je control_LBB0_159
        mov rax, qword[rbp - 64]
        mov r13d, dword[rax + 4096]
        dec r13d
        mov dword[rax + 4096], r13d
        jmp control_LBB0_161
control_LBB0_159:
        cmp edx, 83
        jne control_LBB0_59
        cmp r13d, esi
        jge control_LBB0_59
control_LBB0_161:
        movsxd rcx, r13d
        lea rax, [fields]
        mov rdx, qword[rbp - 72]
        add rax, rdx
        inc rax
control_LBB0_162:
        cmp rcx, r8
        jge control_LBB0_59
        mov dl, byte[rax + rcx]
        mov byte[rax + rcx - 1], dl
        inc rcx
        jmp control_LBB0_162
control_LBB0_164:
        mov eax, r13d
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
control_LCPI1_0:
        dq 0x4024000000000000
control_LCPI1_1:
        dq 0x412e848000000000
control_LCPI1_2:
        dq 0x3fb999999999999a
control_LCPI1_4:
        dq 0x4077400000000000
control_LCPI1_5:
        dq 0x3ff0000000000000
control_LCPI1_6:
        dq 0x4074600000000000
control_LCPI1_7:
        dq 0x426d1a94a2000000
        align 16
control_LCPI1_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
cnc_load_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 104], rdi
        call length
        cmp eax, 4095
        jle control_LBB1_2
        lea r11, [control_L_str_2]
        jmp control_LBB1_91
control_LBB1_2:
        movsxd r8, eax
        xor ecx, ecx
        lea rdx, [fields]
        mov rdi, qword[rbp - 104]
control_LBB1_3:
        cmp rcx, r8
        jg control_LBB1_4
        mov sil, byte[rdi + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp control_LBB1_3
control_LBB1_4:
        and dword[selected], 0
        mov dword[rbp - 52], eax
        mov dword[fields+4096], eax
        mov esi, 2097168
        add rsi, qword[mem]
        mov edx, 1048576
        call load_bounded
        lea r11, [control_L_str_3]
        test rax, rax
        js control_LBB1_91
        cmp eax, 1048576
        jbe control_LBB1_6
control_LBB1_91:
        mov qword[message], r11
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
control_LBB1_6:
        mov rcx, qword[mem]
        lea rsi, [rcx + 2097168]
        mov r12d, eax
        and r12d, 2097151
        xor r10d, r10d
        xor edi, edi
control_LBB1_7:
        cmp edi, eax
        jge control_LBB1_17
        cmp r10d, 32768
        je control_LBB1_91
        inc r10
        movsxd r8, edi
        neg edi
        mov edx, edi
control_LBB1_10:
        cmp r12, r8
        je control_LBB1_11
        movzx edi, byte[rsi + r8]
        cmp edi, 10
        je control_LBB1_15
        cmp edi, 13
        je control_LBB1_15
        inc r8
        dec edx
        test dil, dil
        jne control_LBB1_10
        jmp control_LBB1_91
control_LBB1_15:
        xor r8d, r8d
        cmp dil, 13
        sete r8b
        mov edi, r8d
        sub edi, edx
        cmp edi, eax
        jge control_LBB1_7
        movsxd r9, edi
        xor edi, edi
        cmp byte[rsi + r9], 10
        sete dil
        add edi, r8d
        sub edi, edx
        jmp control_LBB1_7
control_LBB1_11:
        mov edi, eax
        jmp control_LBB1_7
control_LBB1_17:
        mov r13, 4294967296
        mov qword[rcx], rsi
        mov dword[rcx + 8], r10d
        lea r11, [rcx + 16]
        mov qword[rbp - 88], r10
        mov edx, r10d
        mov qword[rbp - 96], rdx
        lea rdx, [rcx + 2097169]
        mov qword[rbp - 136], rdx
        xor edx, edx
        xorpd xmm0, xmm0
        movsd xmm1, qword[control_LCPI1_2]
        movsd xmm2, qword[control_LCPI1_0]
        movsd xmm3, qword[control_LCPI1_1]
        movapd xmm4, dqword[control_LCPI1_3]
        xor edi, edi
        mov qword[rbp - 72], rax
        mov qword[rbp - 64], r12
        mov qword[rbp - 144], r11
control_LBB1_18:
        cmp rdx, qword[rbp - 96]
        je control_LBB1_77
        mov qword[rbp - 152], rdx
        shl rdx, 6
        lea r8, [r11 + rdx]
        mov qword[rbp - 48], r8
        add rdx, r11
        add rdx, 4
        mov dword[rdx - 4], edi
        movupd dqword[rdx], xmm0
        movupd dqword[rdx + 16], xmm0
        movupd dqword[rdx + 32], xmm0
        movupd dqword[rdx + 44], xmm0
        movsxd r9, edi
        cmp r9, r12
        mov r10, r12
        cmovg r10, r9
        mov r8d, r9d
        neg r8d
control_LBB1_20:
        cmp r10, r9
        je control_LBB1_25
        movzx r11d, byte[rsi + r9]
        cmp r11d, 10
        je control_LBB1_24
        cmp r11d, 13
        je control_LBB1_24
        inc r9
        dec r8d
        jmp control_LBB1_20
control_LBB1_24:
        mov r10d, r8d
        neg r10d
        mov dword[rdx], r10d
        cmp byte[rsi + r9], 13
        mov r9d, 0
        sete r9b
        sub r9d, r8d
        jmp control_LBB1_26
control_LBB1_25:
        mov dword[rdx], r10d
        mov r9d, r10d
control_LBB1_26:
        cmp r9d, eax
        jge control_LBB1_28
        movsxd rdx, r9d
        xor r8d, r8d
        cmp byte[rsi + rdx], 10
        sete r8b
        add r9d, r8d
control_LBB1_28:
        mov rdx, qword[rbp - 48]
        mov dword[rbp - 76], r9d
        mov dword[rdx + 8], r9d
        movsxd r9, r10d
        xor r8d, r8d
control_LBB1_29:
        cmp r8, 2
        je control_LBB1_71
        movsxd rdx, edi
        cmp edx, r10d
        cmovle edi, r10d
control_LBB1_31:
        cmp rdx, r9
        jge control_LBB1_36
        movzx r11d, byte[rsi + rdx]
        cmp r11d, 32
        je control_LBB1_34
        cmp r11d, 9
        jne control_LBB1_35
control_LBB1_34:
        inc rdx
        jmp control_LBB1_31
control_LBB1_35:
        mov edi, edx
control_LBB1_36:
        xor r14d, r14d
        cmp edi, r10d
        je control_LBB1_76
        movsxd rdx, edi
        movsx r11, byte[rsi + rdx]
        or r11, 32
        mov r15, r8
        or r15, 120
        cmp r15, r11
        jne control_LBB1_76
        lea r14, [rdx + 1]
        cmp r14, r9
        cmovle r14, r9
        mov r11, rdx
        shl r11, 32
        add r11, r13
        inc edi
control_LBB1_39:
        lea r15, [rdx + 1]
        cmp r15, r9
        jge control_LBB1_43
        movzx r12d, byte[rcx + rdx + 2097169]
        cmp r12d, 32
        je control_LBB1_42
        cmp r12d, 9
        jne control_LBB1_44
control_LBB1_42:
        add r11, r13
        inc edi
        inc rdx
        jmp control_LBB1_39
control_LBB1_43:
        mov rax, qword[rbp - 48]
        mov dword[rax + 4*r8 + 12], r14d
        xor eax, eax
        jmp control_LBB1_48
control_LBB1_44:
        mov rax, qword[rbp - 48]
        mov dword[rax + 4*r8 + 12], edi
        sar r11, 32
        movzx edi, byte[rsi + r11]
        cmp edi, 43
        je control_LBB1_47
        cmp edi, 45
        jne control_LBB1_46
control_LBB1_47:
        cmp dil, 45
        sete al
        add rdx, 2
        mov r14, rdx
        jmp control_LBB1_48
control_LBB1_46:
        xor eax, eax
        mov r14, r15
control_LBB1_48:
        movsxd r15, r14d
        cmp r15, r9
        mov rdi, r9
        cmovg rdi, r15
        xorpd xmm5, xmm5
        xor edx, edx
        mov r13, r15
        xor r11d, r11d
control_LBB1_49:
        cmp r13, r9
        jge control_LBB1_61
        movzx r12d, byte[rsi + r13]
        lea ebx, [r12 - 58]
        cmp bl, -10
        jb control_LBB1_54
        movapd xmm6, xmm5
        add r12d, -48
        cvtsi2sd xmm5, r12d
        mulsd xmm6, xmm2
        addsd xmm5, xmm6
        ucomisd xmm5, xmm3
        ja control_LBB1_52
        inc r13
        inc r11d
        inc rdx
        jmp control_LBB1_49
control_LBB1_61:
        mov dword[rbp - 56], eax
        jmp control_LBB1_56
control_LBB1_54:
        mov dword[rbp - 56], eax
        cmp r12d, 46
        jne control_LBB1_55
        mov rax, qword[rbp - 136]
        lea rdi, [rax + r15]
        inc r15
        movapd xmm6, xmm1
        mov rax, qword[rbp - 72]
        mov r12, qword[rbp - 64]
        mov r13, 4294967296
control_LBB1_58:
        lea r11, [r15 + rdx]
        cmp r11, r9
        jge control_LBB1_63
        movzx r11d, byte[rdi + rdx]
        lea ebx, [r11 - 58]
        cmp bl, -10
        jb control_LBB1_62
        add r11d, -48
        cvtsi2sd xmm7, r11d
        mulsd xmm7, xmm6
        addsd xmm5, xmm7
        mulsd xmm6, xmm1
        inc rdx
        jmp control_LBB1_58
control_LBB1_55:
        add r14d, r11d
        mov edi, r14d
control_LBB1_56:
        mov rax, qword[rbp - 72]
        mov r12, qword[rbp - 64]
        mov r13, 4294967296
        jmp control_LBB1_65
control_LBB1_63:
        mov edi, r10d
        jmp control_LBB1_64
control_LBB1_62:
        lea edi, [r14 + rdx]
        inc edi
control_LBB1_64:
        mov r11d, edx
control_LBB1_65:
        xor r14d, r14d
        test r11d, r11d
        je control_LBB1_76
        ucomisd xmm5, xmm3
        ja control_LBB1_76
        cmp byte[rbp - 56], 0
        je control_LBB1_69
        xorpd xmm5, xmm4
control_LBB1_69:
        mov rdx, qword[rbp - 48]
        movsd qword[rdx + 8*r8 + 32], xmm5
        test edi, edi
        js control_LBB1_76
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 4*r8 + 20], edi
        inc r8
        jmp control_LBB1_29
control_LBB1_52:
        xor r14d, r14d
        mov rax, qword[rbp - 72]
        mov r12, qword[rbp - 64]
        mov r13, 4294967296
control_LBB1_76:
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 48], r14d
        mov rdx, qword[rbp - 152]
        inc rdx
        mov r11, qword[rbp - 144]
        mov edi, dword[rbp - 76]
        jmp control_LBB1_18
control_LBB1_71:
        push 1
        pop r14
        cmp edi, r10d
        je control_LBB1_76
        movsxd rdx, edi
        movzx edx, byte[rsi + rdx]
        cmp rdx, 59
        ja control_LBB1_74
        mov rdi, 576461856110019072
        bt rdi, rdx
        jb control_LBB1_76
control_LBB1_74:
        or dl, 32
        xor r14d, r14d
        cmp dl, 97
        jl control_LBB1_76
        cmp dl, 123
        setb r14b
        jmp control_LBB1_76
control_LBB1_77:
        xorpd xmm0, xmm0
        and dword[printed], 0
        movapd dqword[rbp - 128], xmm0
        and dword[total], 0
        lea rax, [rcx + 48]
        xor esi, esi
        lea rdi, [low]
        xor edx, edx
        mov r9d, dword[rbp - 52]
        mov r10, qword[rbp - 88]
control_LBB1_78:
        cmp rsi, qword[rbp - 96]
        je control_LBB1_79
        mov r8, rsi
        shl r8, 6
        cmp dword[r11 + r8 + 48], 0
        je control_LBB1_96
        xor r8d, r8d
control_LBB1_94:
        cmp r8, 16
        je control_LBB1_95
        movsd xmm0, qword[rax + r8]
        test edx, edx
        je control_LBB1_98
        movsd xmm1, qword[r8 + rdi]
        ucomisd xmm1, xmm0
        jbe control_LBB1_101
        movsd qword[r8 + rdi], xmm0
control_LBB1_101:
        ucomisd xmm0, qword[rbp + r8 - 128]
        ja control_LBB1_102
        jmp control_LBB1_103
control_LBB1_98:
        movsd qword[r8 + rdi], xmm0
control_LBB1_102:
        movsd qword[rbp + r8 - 128], xmm0
control_LBB1_103:
        add r8, 8
        jmp control_LBB1_94
control_LBB1_95:
        inc edx
        mov dword[total], edx
control_LBB1_96:
        inc rsi
        add rax, 64
        jmp control_LBB1_78
control_LBB1_79:
        mov rax, 4607182418800017408
        mov qword[zoom], rax
        and qword[pany], 0
        and qword[panx], 0
        test edx, edx
        je control_LBB1_90
        movapd xmm1, dqword[rbp - 128]
        subpd xmm1, dqword[low]
        movapd dqword[span], xmm1
        movsd xmm3, qword[control_LCPI1_4]
        divsd xmm3, xmm1
        xorpd xmm2, xmm2
        movapd xmm0, xmm1
        cmpneqsd xmm0, xmm2
        andpd xmm3, xmm0
        movsd xmm4, qword[control_LCPI1_5]
        andnpd xmm0, xmm4
        orpd xmm0, xmm3
        movlpd qword[scale], xmm0
        movapd xmm3, xmm1
        unpckhpd xmm3, xmm1
        ucomisd xmm3, xmm2
        jne control_LBB1_81
        jnp control_LBB1_84
control_LBB1_81:
        ucomisd xmm1, xmm2
        movsd xmm1, qword[control_LCPI1_6]
        divsd xmm1, xmm3
        jne control_LBB1_82
        jnp control_LBB1_83
control_LBB1_82:
        ucomisd xmm0, xmm1
        jbe control_LBB1_84
control_LBB1_83:
        movsd qword[scale], xmm1
        movapd xmm0, xmm1
control_LBB1_84:
        ucomisd xmm0, qword[control_LCPI1_7]
        jbe control_LBB1_86
        mov rax, 4786511204640096256
        mov qword[scale], rax
control_LBB1_86:
        and dword[total], 0
        sub rcx, -128
        xor edx, edx
        xor eax, eax
control_LBB1_87:
        mov rsi, rdx
        lea rdi, [rdx + 1]
        mov r8, rdx
        shl r8, 6
        add r8, rcx
        mov r9, r10
        mov r10, rdi
control_LBB1_88:
        cmp rsi, r9
        je control_LBB1_89
        mov rdx, r10
        cmp dword[r8 - 64], 0
        jne control_LBB1_107
        cmp rdi, r9
        je control_LBB1_107
        lea r10, [rdx + 1]
        dec r9
        cmp dword[r8], 0
        lea r8, [r8 + 64]
        jne control_LBB1_88
control_LBB1_107:
        inc eax
        mov dword[total], eax
        mov r10, qword[rbp - 88]
        jmp control_LBB1_87
control_LBB1_89:
        shr eax, 2
        mov dword[printed], eax
        mov r9d, dword[rbp - 52]
control_LBB1_90:
        cmp r9d, 63
        push 63
        pop rax
        cmovl eax, r9d
        movsxd rcx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, qword[rbp - 104]
        xor r8d, r8d
        call native_call
        cmp dword[total], 0
        lea rcx, [control_L_str_5]
        lea r11, [control_L_str_4]
        cmove r11, rcx
        jmp control_LBB1_91
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
control_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne control_LBB2_1
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        mov esi, esi
        imul rdi, rsi, 3100
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
control_LBB3_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jae control_LBB3_5
        jmp control_LBB3_2
control_LBB3_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
control_LBB3_2:
        cmp r10, rdx
        jl control_LBB3_4
        inc rsi
        add rdi, 3100
        jmp control_LBB3_1
control_LBB3_5:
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
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rcx, r12d
        mov edx, r13d
        imul rcx, rcx, 3100
        lea rdx, [rcx + 4*rdx]
        lea rcx, [frame]
        add rcx, rdx
control_LBB4_1:
        movzx edx, byte[r15]
        test rdx, rdx
        je control_LBB4_11
        sub r14d, 1
        jb control_LBB4_11
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
control_LBB4_4:
        cmp rdi, 9
        je control_LBB4_12
        xor r8d, r8d
control_LBB4_6:
        cmp r8, 6
        je control_LBB4_7
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae control_LBB4_10
        mov dword[rsi + 4*r8], ebx
control_LBB4_10:
        inc r8
        jmp control_LBB4_6
control_LBB4_7:
        inc rdi
        add rsi, 3100
        jmp control_LBB4_4
control_LBB4_12:
        inc r15
        add rcx, 24
        jmp control_LBB4_1
control_LBB4_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13, r8
        mov r12d, ecx
        mov r14d, edx
        mov r15d, esi
        mov ebx, edi
        push 20
        pop rcx
        mov r8d, 6780545
        call rect
        lea edi, [rbx + 1]
        lea esi, [r15 + 1]
        lea edx, [r14 - 2]
        push 18
        pop rcx
        mov r8d, 13160660
        call rect
        test r13, r13
        je control_LBB5_2
        lea edi, [rbx + 4]
        lea esi, [r15 + 6]
        push 14
        pop rcx
        mov rdx, r13
        xor r8d, r8d
        call text
control_LBB5_2:
        test r12d, r12d
        js control_LBB5_9
        call toolbar_pixels
        shl r12d, 8
        lea rax, [rax + 4*r12]
        add ebx, r14d
        mov ecx, r15d
        imul rdx, rcx, 3100
        lea esi, [4*rbx + 6128]
        lea rcx, [frame]
        add rcx, rsi
        add rcx, rdx
        xor edx, edx
control_LBB5_4:
        cmp rdx, 16
        je control_LBB5_9
        xor esi, esi
control_LBB5_6:
        cmp rsi, 16
        je control_LBB5_7
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp control_LBB5_6
control_LBB5_7:
        inc rdx
        add rax, 64
        add rcx, 3100
        jmp control_LBB5_4
control_LBB5_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rcx
        mov r12d, edx
        mov ebx, esi
        mov r14d, edi
        mov eax, edi
        imul rcx, rax, 4104
        lea rsi, [fields]
        lea r15, [rsi + rcx]
        lea eax, [r12 - 8]
        mov di, 6
        xor edx, edx
        div di
        movzx edi, ax
        mov eax, dword[rcx + rsi + 4096]
        mov esi, dword[rcx + rsi + 4100]
        cmp eax, esi
        mov ecx, esi
        cmovl ecx, eax
        lea edx, [rcx + rdi]
        cmp eax, esi
        jl control_LBB6_2
        cmp eax, edx
        jle control_LBB6_3
control_LBB6_2:
        mov esi, eax
        sub esi, edi
        cmp eax, edx
        cmovg ecx, esi
        mov dword[r15 + 4100], ecx
control_LBB6_3:
        mov qword[rbp - 56], rdi
        lea esi, [rbx - 14]
        push 11
        pop rcx
        mov edi, 433
        mov edx, ecx
        mov r8d, 6583424
        call rect
        lea r13d, [rbx - 13]
        push 9
        pop rcx
        mov edi, 434
        mov esi, r13d
        mov edx, ecx
        mov r8d, 16777215
        call rect
        cmp dword[focus], r14d
        jne control_LBB6_5
        lea esi, [rbx - 11]
        push 5
        pop rcx
        mov edi, 436
        mov edx, ecx
        mov r8d, 18841
        call rect
control_LBB6_5:
        push 40
        pop rcx
        mov edi, 450
        mov esi, r13d
        mov rdx, qword[rbp - 48]
        xor r8d, r8d
        call text
        mov r13d, dword[focus]
        cmp r13d, r14d
        mov eax, 4219253
        mov r8d, 11189196
        cmove r8d, eax
        push 18
        pop rcx
        mov edi, 450
        mov esi, ebx
        mov edx, r12d
        call rect
        lea esi, [rbx + 1]
        add r12d, -2
        push 16
        pop rcx
        mov edi, 451
        mov edx, r12d
        mov r8d, 16777215
        call rect
        cmp r13d, r14d
        jne control_LBB6_8
        cmp dword[selected], 0
        je control_LBB6_8
        lea esi, [rbx + 3]
        mov eax, dword[r15 + 4096]
        sub eax, dword[r15 + 4100]
        imul edx, eax, 6
        push 12
        pop rcx
        mov edi, 454
        mov r8d, 11785215
        call rect
control_LBB6_8:
        lea esi, [rbx + 5]
        movsxd rdx, dword[r15 + 4100]
        add rdx, r15
        mov edi, 454
        mov rcx, qword[rbp - 56]
        xor r8d, r8d
        call text
        cmp dword[focus], r14d
        jne control_LBB6_9
        mov eax, dword[r15 + 4096]
        sub eax, dword[r15 + 4100]
        imul edi, eax, 6
        add edi, 454
        add ebx, 3
        push 1
        pop rdx
        push 12
        pop rcx
        mov esi, ebx
        mov r8d, 18841
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
control_LBB6_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clip:
        push rbp
        mov rbp, rsp
        xorpd xmm2, xmm2
        ucomisd xmm0, xmm2
        jne control_LBB7_2
        jnp control_LBB7_1
control_LBB7_2:
        divsd xmm1, xmm0
        ucomisd xmm2, xmm0
        jbe control_LBB7_7
        ucomisd xmm1, qword[rsi]
        ja control_LBB7_4
        push 1
        pop rax
        ucomisd xmm1, qword[rdi]
        jbe control_LBB7_10
        movsd qword[rdi], xmm1
        jmp control_LBB7_10
control_LBB7_1:
        xor eax, eax
        ucomisd xmm1, xmm2
        setae al
        jmp control_LBB7_10
control_LBB7_7:
        movsd xmm0, qword[rdi]
        ucomisd xmm0, xmm1
        jbe control_LBB7_8
control_LBB7_4:
        xor eax, eax
control_LBB7_10:
        pop rbp
        ret
control_LBB7_8:
        movsd xmm0, qword[rsi]
        push 1
        pop rax
        ucomisd xmm0, xmm1
        jbe control_LBB7_10
        movsd qword[rsi], xmm1
        jmp control_LBB7_10
choose_file:
        push rbp
        mov rbp, rsp
        and dword[focus], 0
        mov byte[menu], 0
        and dword[selected], 0
        call open_file_dialog
        test rax, rax
        jns control_LBB8_2
        lea rax, [control_L_str_22]
        mov qword[message], rax
control_LBB8_2:
        pop rbp
        ret
insert_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        mov r12d, dword[selected]
        xor eax, eax
        mov ecx, 0
        test r12d, r12d
        jne control_LBB9_2
        mov rdi, r14
        call length
        mov ecx, dword[r14 + 4096]
control_LBB9_2:
        cmp dword[focus], 0
        mov edx, 4095
        mov esi, 511
        cmove esi, edx
        sub esi, eax
        cmp ebx, esi
        jle control_LBB9_4
        lea rax, [control_L_str_23]
        mov qword[message], rax
        jmp control_LBB9_11
control_LBB9_4:
        test r12d, r12d
        je control_LBB9_6
        mov byte[r14], 0
control_LBB9_6:
        movsxd rsi, eax
        movsxd rax, ecx
        mov edx, ebx
        lea rdi, [r14 + rdx]
control_LBB9_7:
        cmp rsi, rax
        jl control_LBB9_8
        mov r8b, byte[r14 + rsi]
        mov byte[rdi + rsi], r8b
        dec rsi
        jmp control_LBB9_7
control_LBB9_8:
        add rax, r14
        xor esi, esi
control_LBB9_9:
        cmp rdx, rsi
        je control_LBB9_10
        mov dil, byte[r15 + rsi]
        mov byte[rax + rsi], dil
        inc rsi
        jmp control_LBB9_9
control_LBB9_10:
        add ecx, ebx
        mov dword[r14 + 4096], ecx
        and dword[selected], 0
control_LBB9_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
control_L_str:
        db 67,78,67,32,67,111,110,116,114,111,108,32,49,56,46,49,50,46,50,48,0
control_L_str_1:
        db 1 dup 0
control_L_str_2:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,0
control_L_str_3:
        db 67,97,110,110,111,116,32,114,101,97,100,32,78,67,32,102,105,108,101,0
control_L_str_4:
        db 80,114,101,118,105,101,119,32,111,110,108,121,46,32,78,111,32,109,97,99,104,105,110,101,32,99,111,110,110,101,99,116,101,100,46,0
control_L_str_5:
        db 78,111,32,88,47,89,32,99,111,110,116,111,117,114,115,32,105,110,32,102,105,108,101,0
control_L_str_6:
        db 80,114,101,118,105,101,119,58,0
control_L_str_7:
        db 80,111,114,116,58,0
control_L_str_8:
        db 85,83,66,32,112,111,114,116,0
control_L_str_9:
        db 67,79,77,32,49,50,0
control_L_str_10:
        db 70,117,108,108,32,102,105,108,101,32,110,97,109,101,32,40,112,97,116,104,41,58,0
control_L_str_11:
        db 67,111,109,109,97,110,100,58,0
control_L_str_12:
        db 67,97,110,99,101,108,0
control_L_str_13:
        db 82,117,110,0
control_L_str_14:
        db 67,79,77,32,112,111,114,116,32,49,50,0
control_L_str_15:
        db 109,105,110,32,120,58,32,0
control_L_str_16:
        db 109,105,110,32,121,58,32,0
control_L_str_17:
        db 115,105,122,101,32,120,58,32,0
control_L_str_18:
        db 115,105,122,101,32,121,58,32,0
control_L_str_19:
        db 67,111,112,121,32,102,97,105,108,101,100,0
control_L_str_20:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,101,120,116,0
control_L_str_21:
        db 69,120,112,101,99,116,101,100,32,115,105,110,103,108,101,45,108,105,110,101,32,65,83,67,73,73,32,116,101,120,116,0
control_L_str_22:
        db 67,97,110,110,111,116,32,111,112,101,110,32,70,105,108,101,115,0
control_L_str_23:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,0
virtual at app_data
        align 8
mem:
        rb 8
        align 8
message:
        rb 8
        align 4
dragging:
        rb 1
        align 4
dx:
        rb 4
        align 8
panx:
        rb 8
        align 4
dy:
        rb 4
        align 8
pany:
        rb 8
        align 16
frame:
        rb 1302000
        align 16
fields:
        rb 8208
        align 4
selected:
        rb 4
        align 4
total:
        rb 4
        align 4
printed:
        rb 4
        align 16
low:
        rb 16
        align 16
span:
        rb 16
        align 8
scale:
        rb 8
        align 8
zoom:
        rb 8
        align 4
port:
        rb 4
        align 4
menu:
        rb 1
        align 4
port_choice:
        rb 4
        align 4
focus:
        rb 4
        align 16
paste:
        rb 4096
assert $ <= 0x1007ef000
end virtual
