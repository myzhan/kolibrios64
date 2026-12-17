; Generated native x86-64 assembly.
        align 4
uxn_LCPI0_0:
        dd 0x3f800000
uxn_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 5447680
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle uxn_LBB0_119
        mov qword[ram], rax
        lea rcx, [rax + 1048576]
        mov qword[layer], rcx
        lea rcx, [rax + 1781760]
        mov qword[layer+8], rcx
        add rax, 2514944
        mov qword[pixels], rax
        mov dword[width], 512
        mov dword[height], 320
        mov dword[scale], 1
        lea rax, [uxn_L_str]
        mov qword[message], rax
        test rbx, rbx
        je uxn_LBB0_6
        cmp byte[rbx], 0
        je uxn_LBB0_6
        mov rdi, rbx
        call load_rom
        mov dword[running], eax
        test eax, eax
        jne uxn_LBB0_8
        cmp byte[rbx], 0
        je uxn_LBB0_7
        lea rax, [uxn_L_str_1]
        mov qword[message], rax
        jmp uxn_LBB0_7
uxn_LBB0_6:
        and dword[running], 0
uxn_LBB0_7:
        call prompt
uxn_LBB0_8:
        call clock_ticks
        mov rbx, rax
        lea r13, [audio]
        mov r14d, -32767
        mov r12d, 32767
        lea r15, [voices]
        xor ecx, ecx
uxn_LBB0_9:
        mov dword[rbp - 48], ecx
        call uxn_picker
        test rax, rax
        je uxn_LBB0_12
        mov rdi, rax
        call load_rom
        mov dword[running], eax
        test eax, eax
        jne uxn_LBB0_12
        lea rax, [uxn_L_str_1]
        mov qword[message], rax
        push 13
        pop rdi
        push 87
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call prompt
uxn_LBB0_12:
        cmp dword[exit_state], 0
        jne uxn_LBB0_122
        mov qword[rbp - 56], rbx
        mov eax, dword[fault]
        test eax, eax
        je uxn_LBB0_15
        cmp eax, 4
        lea rax, [uxn_L_str_3]
        lea rcx, [uxn_L_str_2]
        cmove rax, rcx
        and dword[fault], 0
        mov qword[message], rax
        and dword[running], 0
        push 13
        pop rdi
        push 87
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call prompt
uxn_LBB0_15:
        mov dword[cycles_remaining], 200000
uxn_LBB0_16:
        call key_event
        test eax, eax
        je uxn_LBB0_52
        mov ebx, eax
        shr eax, 8
        cmp eax, 60
        je uxn_LBB0_20
        cmp eax, 1
        je uxn_LBB0_120
        mov ecx, dword[running]
        mov edx, eax
        xor edx, 28
        or edx, ecx
        jne uxn_LBB0_21
uxn_LBB0_20:
        call open_file_dialog
        jmp uxn_LBB0_16
uxn_LBB0_21:
        test ecx, ecx
        je uxn_LBB0_16
        and eax, 383
        push 1
        pop rdx
        mov ecx, edx
        cmp eax, 29
        je uxn_LBB0_44
        cmp eax, 42
        je uxn_LBB0_34
        cmp eax, 336
        je uxn_LBB0_42
        cmp eax, 56
        je uxn_LBB0_35
        cmp eax, 59
        je uxn_LBB0_36
        mov ecx, edx
        cmp eax, 285
        je uxn_LBB0_44
        cmp eax, 312
        je uxn_LBB0_35
        cmp eax, 327
        je uxn_LBB0_41
        cmp eax, 328
        je uxn_LBB0_38
        cmp eax, 331
        je uxn_LBB0_39
        cmp eax, 333
        je uxn_LBB0_40
        cmp eax, 54
        jne uxn_LBB0_49
uxn_LBB0_34:
        push 2
        jmp uxn_LBB0_43
uxn_LBB0_35:
        push 4
        jmp uxn_LBB0_43
uxn_LBB0_36:
        test bx, bx
        js uxn_LBB0_16
        mov eax, dword[scale]
        xor edx, edx
        push 3
        pop rcx
        div ecx
        inc edx
        mov dword[scale], edx
        mov byte[dirty], 1
        jmp uxn_LBB0_16
uxn_LBB0_38:
        push 16
        jmp uxn_LBB0_43
uxn_LBB0_39:
        push 64
        jmp uxn_LBB0_43
uxn_LBB0_40:
        mov ecx, 128
        jmp uxn_LBB0_44
uxn_LBB0_41:
        push 8
        jmp uxn_LBB0_43
uxn_LBB0_42:
        push 32
uxn_LBB0_43:
        pop rcx
uxn_LBB0_44:
        xor edx, edx
        test bx, bx
        cmovs ecx, edx
        mov eax, eax
        lea rsi, [held]
        mov dword[rsi + 4*rax], ecx
        mov rcx, rsi
        xor eax, eax
uxn_LBB0_45:
        cmp rdx, 1536
        je uxn_LBB0_47
        or eax, dword[rdx + rcx]
        add rdx, 4
        jmp uxn_LBB0_45
uxn_LBB0_47:
        movzx ecx, byte[dev+130]
        cmp eax, ecx
        je uxn_LBB0_16
        mov byte[dev+130], al
        movzx eax, word[dev+128]
        rol ax, 8
        movzx edi, ax
        call evaluate
        jmp uxn_LBB0_16
uxn_LBB0_49:
        test bx, bx
        sets al
        test bl, bl
        sete cl
        or cl, al
        jne uxn_LBB0_16
        mov byte[dev+131], bl
        movzx eax, word[dev+128]
        rol ax, 8
        movzx edi, ax
        call evaluate
        mov byte[dev+131], 0
        movzx eax, word[dev+16]
        rol ax, 8
        movzx edi, ax
        test di, di
        je uxn_LBB0_16
        mov byte[dev+18], bl
        mov byte[dev+23], 1
        call evaluate
        jmp uxn_LBB0_16
uxn_LBB0_52:
        call clock_ticks
        mov rbx, rax
        cmp dword[running], 0
        je uxn_LBB0_56
        mov qword[rbp - 72], rbx
        sub rbx, qword[rbp - 56]
        cmp rbx, 4
        push 4
        pop rax
        cmovae rbx, rax
        mov qword[rbp - 56], rbx
        call uxn_pointer
        cmp eax, -1
        mov ebx, -32768
        jne uxn_LBB0_57
        cmp byte[dev+150], 0
        je uxn_LBB0_63
        mov byte[dev+150], 0
        movzx eax, word[dev+144]
        rol ax, 8
        movzx edi, ax
        call evaluate
        jmp uxn_LBB0_63
uxn_LBB0_56:
        mov eax, dword[rbp - 48]
        mov qword[rbp - 48], rax
        jmp uxn_LBB0_118
uxn_LBB0_57:
        mov r14, rax
        shr r14, 32
        mov qword[rbp - 64], rax
        call current_scale
        mov r8, qword[rbp - 64]
        mov esi, eax
        mov eax, r8d
        xor edx, edx
        div si
        mov ecx, eax
        movzx edi, ax
        mov eax, r8d
        shr eax, 16
        xor edx, edx
        div si
        mov edx, r14d
        and edx, 1
        and r14d, 2
        lea edx, [rdx + 2*r14]
        shr r8, 33
        and r8d, 2
        movzx esi, word[dev+146]
        rol si, 8
        or r8d, edx
        movzx edx, si
        cmp edx, edi
        jne uxn_LBB0_60
        movzx edx, ax
        movzx esi, word[dev+148]
        rol si, 8
        movzx esi, si
        cmp esi, edx
        jne uxn_LBB0_60
        movzx edx, byte[dev+150]
        cmp r8d, edx
        je uxn_LBB0_61
uxn_LBB0_60:
        mov byte[dev+146], ch
        mov byte[dev+147], cl
        mov byte[dev+148], ah
        mov byte[dev+149], al
        mov byte[dev+150], r8b
        movzx eax, word[dev+144]
        rol ax, 8
        movzx edi, ax
        call evaluate
uxn_LBB0_61:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        sete cl
        lea rdx, [rax + 127]
        cmp rdx, 255
        setae dl
        or dl, cl
        mov r14d, -32767
        jne uxn_LBB0_63
        neg eax
        rol ax, 8
        mov word[dev+156], ax
        movzx eax, word[dev+144]
        rol ax, 8
        movzx edi, ax
        call evaluate
        and word[dev+156], 0
uxn_LBB0_63:
        mov eax, dword[rbp - 48]
uxn_LBB0_64:
        mov edx, eax
        mov rax, qword[rbp - 56]
        add eax, -1
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rdx
        jae uxn_LBB0_102
        cmp dword[fault], 0
        jne uxn_LBB0_102
        cmp dword[exit_state], 0
        jne uxn_LBB0_102
        xor eax, eax
        push 32
        pop rcx
uxn_LBB0_68:
        cmp rcx, 256
        je uxn_LBB0_70
        or eax, dword[rcx + r15]
        add rcx, 56
        jmp uxn_LBB0_68
uxn_LBB0_70:
        test eax, eax
        je uxn_LBB0_93
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movss xmm4, dword[uxn_LCPI0_0]
        xorps xmm3, xmm3
        mov rcx, qword[ram]
        xor edx, edx
uxn_LBB0_72:
        cmp rdx, 480
        je uxn_LBB0_91
        xor r8d, r8d
        xor edi, edi
        xor esi, esi
uxn_LBB0_74:
        cmp r8, 224
        je uxn_LBB0_90
        mov r9d, dword[r8 + r15 + 32]
        test r9d, r9d
        je uxn_LBB0_89
        mov r10d, r9d
        cvtsi2ss xmm1, r10
        movss xmm0, dword[r8 + r15]
        ucomiss xmm0, xmm1
        jb uxn_LBB0_79
        cmp dword[r8 + r15 + 40], 0
        je uxn_LBB0_88
        movaps xmm2, xmm0
        divss xmm2, xmm1
        cvttss2si r10, xmm2
        imul r9d, r10d
        cvtsi2ss xmm1, r9
        subss xmm0, xmm1
        movss dword[r8 + r15], xmm0
uxn_LBB0_79:
        cvttss2si r9, xmm0
        add r9d, dword[r8 + r15 + 28]
        movzx r9d, byte[rcx + r9]
        add r9d, -128
        cvtsi2ss xmm2, r9d
        movss xmm1, dword[r8 + r15 + 8]
        mulss xmm2, xmm1
        cvttss2si r9d, xmm2
        mov r10d, dword[r8 + r15 + 36]
        mov r11d, r10d
        shr r11d, 2
        and r11d, -4
        imul r11d, r9d
        add edi, r11d
        shl r10d, 2
        and r10d, 60
        imul r10d, r9d
        addss xmm0, dword[r8 + r15 + 4]
        add esi, r10d
        movss dword[r8 + r15], xmm0
        mov r9d, dword[r8 + r15 + 44]
        cmp r9d, 3
        je uxn_LBB0_86
        cmp r9d, 1
        je uxn_LBB0_84
        test r9d, r9d
        jne uxn_LBB0_89
        addss xmm1, dword[r8 + r15 + 16]
        movss dword[r8 + r15 + 8], xmm1
        ucomiss xmm1, xmm4
        jb uxn_LBB0_89
        mov dword[r8 + r15 + 8], 1065353216
        mov dword[r8 + r15 + 44], 1
        jmp uxn_LBB0_89
uxn_LBB0_84:
        subss xmm1, dword[r8 + r15 + 20]
        movss dword[r8 + r15 + 8], xmm1
        movss xmm0, dword[r8 + r15 + 12]
        ucomiss xmm0, xmm1
        jb uxn_LBB0_89
        movss dword[r8 + r15 + 8], xmm0
        mov dword[r8 + r15 + 44], 2
        jmp uxn_LBB0_89
uxn_LBB0_86:
        subss xmm1, dword[r8 + r15 + 24]
        movss dword[r8 + r15 + 8], xmm1
        ucomiss xmm3, xmm1
        jb uxn_LBB0_89
        and dword[r8 + r15 + 8], 0
uxn_LBB0_88:
        and dword[r8 + r15 + 32], 0
uxn_LBB0_89:
        add r8, 56
        jmp uxn_LBB0_74
uxn_LBB0_90:
        cmp edi, r14d
        cmovl edi, ebx
        cmp edi, r12d
        cmovge edi, r12d
        mov word[r13 + 4*rdx], di
        cmp esi, r14d
        cmovl esi, ebx
        cmp esi, r12d
        cmovge esi, r12d
        mov word[r13 + 4*rdx + 2], si
        inc rdx
        jmp uxn_LBB0_72
uxn_LBB0_91:
        cmp rax, 4
        mov rdx, qword[rbp - 48]
        jae uxn_LBB0_93
        mov ecx, 1920
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r13
        push 2
        pop r8
        call native_call
        mov rdx, qword[rbp - 48]
uxn_LBB0_93:
        mov rbx, r13
        lea r14, [voices+48]
        xor r13d, r13d
uxn_LBB0_94:
        cmp r13, 64
        je uxn_LBB0_100
        cmp dword[r14 + 4], 0
        je uxn_LBB0_99
        mov eax, dword[r14]
        cmp eax, 480
        ja uxn_LBB0_98
        and qword[r14], 0
        lea rax, [dev]
        movzx eax, word[r13 + rax + 48]
        rol ax, 8
        movzx edi, ax
        call evaluate
        mov rdx, qword[rbp - 48]
        jmp uxn_LBB0_99
uxn_LBB0_98:
        add eax, -480
        mov dword[r14], eax
uxn_LBB0_99:
        add r13, 16
        add r14, 56
        jmp uxn_LBB0_94
uxn_LBB0_100:
        lea eax, [rdx + 3]
        cmp eax, 5
        mov r13, rbx
        mov r14d, -32767
        mov ebx, -32768
        jb uxn_LBB0_64
        add edx, -2
        mov qword[rbp - 48], rdx
        movzx eax, word[dev+32]
        rol ax, 8
        movzx edi, ax
        call evaluate
        mov rax, qword[rbp - 48]
        jmp uxn_LBB0_64
uxn_LBB0_102:
        cmp byte[dirty], 1
        jne uxn_LBB0_117
        call current_scale
        mov ebx, eax
        mov edi, dword[width]
        imul edi, eax
        mov dword[rbp - 64], edi
        mov esi, dword[height]
        imul esi, eax
        mov dword[rbp - 56], esi
        call window
        mov eax, dword[rbp - 64]
        cmp eax, dword[applied_w]
        jne uxn_LBB0_117
        mov eax, dword[rbp - 56]
        cmp eax, dword[applied_h]
        jne uxn_LBB0_117
        movzx eax, word[dev+8]
        rol ax, 8
        movzx ecx, word[dev+10]
        rol cx, 8
        movzx eax, ax
        movzx esi, word[dev+12]
        rol si, 8
        movzx edx, cx
        movzx esi, si
        push 12
        pop rcx
        xor edi, edi
uxn_LBB0_106:
        cmp rdi, 4
        je uxn_LBB0_108
        mov r8d, eax
        shr r8d, cl
        mov r9d, edx
        shr r9d, cl
        and r8d, 15
        imul r8d, r8d, 1114112
        and r9d, 15
        mov r10d, esi
        shr r10d, cl
        imul r9d, r9d, 4352
        or r9d, r8d
        and r10d, 15
        imul r8d, r10d, 17
        or r8d, r9d
        mov dword[rbp + 4*rdi - 96], r8d
        inc rdi
        add ecx, -4
        jmp uxn_LBB0_106
uxn_LBB0_108:
        mov r9d, dword[width]
        mov r10, qword[layer+8]
        mov r11, qword[layer]
        mov rdi, qword[pixels]
        mov r13d, dword[rbp - 64]
        xor r14d, r14d
        xor ecx, ecx
uxn_LBB0_109:
        cmp ecx, dword[rbp - 56]
        je uxn_LBB0_116
        xor esi, esi
uxn_LBB0_111:
        cmp r13, rsi
        je uxn_LBB0_115
        mov eax, ecx
        xor edx, edx
        div ebx
        mov r8d, eax
        imul r8d, r9d
        mov eax, esi
        xor edx, edx
        div ebx
        add eax, r8d
        mov dl, byte[r10 + rax]
        test dl, dl
        jne uxn_LBB0_114
        mov dl, byte[r11 + rax]
uxn_LBB0_114:
        movzx eax, dl
        mov eax, dword[rbp + 4*rax - 96]
        lea edx, [r14 + rsi]
        mov dword[rdi + 4*rdx], eax
        inc rsi
        jmp uxn_LBB0_111
uxn_LBB0_115:
        inc ecx
        add r14, r13
        jmp uxn_LBB0_109
uxn_LBB0_116:
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 56]
        call uxn_blit
        mov byte[dirty], 0
        lea r13, [audio]
        mov r14d, -32767
uxn_LBB0_117:
        mov rbx, qword[rbp - 72]
uxn_LBB0_118:
        xor eax, eax
        cmp dword[running], 0
        sete al
        lea rdx, [4*rax + 1]
        push 15
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[rbp - 48]
        test rax, rax
        jns uxn_LBB0_9
uxn_LBB0_119:
        push 1
        pop rax
        jmp uxn_LBB0_121
uxn_LBB0_120:
        call flush_log
        xor eax, eax
uxn_LBB0_121:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
uxn_LBB0_122:
        call flush_log
        mov eax, dword[exit_state]
        and eax, 127
        jmp uxn_LBB0_121
load_rom:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js uxn_LBB1_17
        mov r14, rax
        mov rdi, qword[ram]
        xor r15d, r15d
        mov edx, 1048576
        xor esi, esi
        call memset
uxn_LBB1_2:
        mov r13d, r15d
        cmp r15d, 1048319
        ja uxn_LBB1_5
        mov rax, qword[ram]
        mov ecx, r13d
        lea rdx, [rax + rcx]
        add rdx, 256
        mov ecx, 1048320
        sub ecx, r13d
        xor r12d, r12d
        push 5
        pop rdi
        mov rsi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js uxn_LBB1_8
        lea r15d, [rax + r13]
        mov r12d, r13d
        test rax, rax
        jne uxn_LBB1_2
        jmp uxn_LBB1_8
uxn_LBB1_5:
        cmp r13d, 1048320
        jne uxn_LBB1_6
        xor r15d, r15d
        push 5
        pop rdi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        mov r12d, 1048320
        cmovne r12d, r15d
        jmp uxn_LBB1_8
uxn_LBB1_6:
        push 1
        pop r12
uxn_LBB1_8:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12d, r12d
        je uxn_LBB1_17
        xor ecx, ecx
        xor eax, eax
uxn_LBB1_10:
        mov dl, byte[rbx + rcx]
        test dl, dl
        je uxn_LBB1_12
        cmp ecx, 4095
        jae uxn_LBB1_12
        inc rcx
        cmp dl, 47
        cmove eax, ecx
        jmp uxn_LBB1_10
uxn_LBB1_12:
        mov ecx, eax
        xor edx, edx
        lea rsi, [base]
uxn_LBB1_13:
        cmp rcx, rdx
        je uxn_LBB1_14
        mov dil, byte[rbx + rdx]
        mov byte[rdx + rsi], dil
        inc rdx
        jmp uxn_LBB1_13
uxn_LBB1_14:
        mov byte[rcx + rsi], 0
        test eax, eax
        jne uxn_LBB1_16
        mov word[base], 47
uxn_LBB1_16:
        lea rdi, [dev]
        mov edx, 256
        xor esi, esi
        call memset
        lea rdi, [voices]
        mov edx, 224
        xor esi, esi
        call memset
        lea rdi, [held]
        mov edx, 1536
        xor esi, esi
        call memset
        and dword[exit_state], 0
        and dword[fault], 0
        and dword[return_stack+256], 0
        and dword[work+256], 0
        mov dword[dev+34], 1073807362
        push 35
        pop rdi
        call screen_resize
        push 37
        pop rdi
        call screen_resize
        mov rdi, qword[layer]
        mov edx, dword[height]
        imul edx, dword[width]
        xor esi, esi
        call memset
        mov rdi, qword[layer+8]
        mov edx, dword[height]
        imul edx, dword[width]
        xor esi, esi
        call memset
        mov dword[dev+8], -15728881
        mov word[dev+12], -241
        xorps xmm0, xmm0
        movaps dqword[file_offset], xmm0
        push 13
        pop rbx
        push 81
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[dirty], 1
        mov dword[cycles_remaining], 200000
        mov edi, 256
        call evaluate
        lea rdx, [invisible_cursor]
        push 87
        pop rsi
        mov ecx, 65537
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 1
        pop r15
uxn_LBB1_17:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prompt:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, 512
        mov esi, 320
        call window
        xor eax, eax
        lea rcx, [frame]
uxn_LBB2_1:
        cmp rax, 655360
        je uxn_LBB2_3
        mov dword[rax + rcx], 1582386
        add rax, 4
        jmp uxn_LBB2_1
uxn_LBB2_3:
        mov rcx, qword[message]
        push 16
        pop rbx
        mov edi, ebx
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        lea rcx, [uxn_L_str_4]
        push 42
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        lea rcx, [uxn_L_str_5]
        push 64
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        lea rdi, [frame]
        mov esi, 512
        mov edx, 320
        add rsp, 8
        pop rbx
        pop rbp
        jmp uxn_blit
flush_log:
        mov ecx, dword[log_length]
        test rcx, rcx
        je uxn_LBB3_2
        push rbp
        mov rbp, rsp
        lea rdx, [log_line]
        push 13
        pop rdi
        push 39
        pop rsi
        xor r8d, r8d
        call native_call
        pop rbp
uxn_LBB3_2:
        and dword[log_length], 0
        ret
evaluate:
        test edi, edi
        je uxn_LBB4_134
        cmp dword[exit_state], 0
        jne uxn_LBB4_134
        cmp dword[fault], 0
        jne uxn_LBB4_134
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, edi
        lea rax, [work]
        lea rcx, [return_stack]
        mov edx, 256
        add rcx, rdx
        mov qword[rbp - 64], rcx
        add rdx, rax
        mov qword[rbp - 72], rdx
        xor eax, eax
        mov dword[rbp - 44], 0
uxn_LBB4_4:
        mov ecx, dword[cycles_remaining]
        test ecx, ecx
        je uxn_LBB4_131
        test eax, eax
        jne uxn_LBB4_131
        dec ecx
        mov dword[cycles_remaining], ecx
        mov r11, qword[ram]
        lea r14d, [r15 + 1]
        movzx r10d, r15w
        movzx r9d, byte[r11 + r10]
        mov eax, r9d
        and eax, 31
        bt r9d, 5
        mov r8d, 0
        adc r8d, 1
        test r9b, 64
        lea rcx, [return_stack]
        mov rdi, rcx
        lea r13, [work]
        cmove rdi, r13
        cmove r13, rcx
        mov rbx, qword[rbp - 64]
        cmove rbx, qword[rbp - 72]
        mov r12d, dword[rdi + 256]
        mov dword[rbp - 56], r12d
        test r9b, r9b
        lea rcx, [rbp - 56]
        cmovs rbx, rcx
        cmp eax, 31
        mov dword[rbp - 52], r9d
        mov qword[rbp - 80], r10
        je uxn_LBB4_67
        cmp eax, 1
        je uxn_LBB4_82
        cmp eax, 2
        je uxn_LBB4_90
        cmp eax, 3
        je uxn_LBB4_88
        cmp eax, 4
        je uxn_LBB4_38
        cmp eax, 5
        je uxn_LBB4_91
        cmp eax, 6
        je uxn_LBB4_54
        cmp eax, 7
        je uxn_LBB4_55
        cmp eax, 8
        je uxn_LBB4_86
        cmp eax, 9
        je uxn_LBB4_83
        cmp eax, 10
        je uxn_LBB4_72
        cmp eax, 11
        je uxn_LBB4_70
        cmp eax, 12
        je uxn_LBB4_84
        cmp eax, 13
        je uxn_LBB4_76
        movzx esi, r14w
        cmp eax, 14
        je uxn_LBB4_69
        cmp eax, 15
        je uxn_LBB4_39
        cmp eax, 16
        je uxn_LBB4_58
        cmp eax, 17
        je uxn_LBB4_40
        cmp eax, 18
        je uxn_LBB4_73
        cmp eax, 19
        je uxn_LBB4_47
        cmp eax, 20
        je uxn_LBB4_42
        mov r13d, r8d
        cmp eax, 21
        je uxn_LBB4_79
        cmp eax, 22
        je uxn_LBB4_49
        cmp eax, 23
        je uxn_LBB4_80
        cmp eax, 24
        mov edx, r13d
        je uxn_LBB4_61
        cmp eax, 25
        je uxn_LBB4_75
        cmp eax, 26
        je uxn_LBB4_71
        cmp eax, 27
        je uxn_LBB4_45
        cmp eax, 28
        je uxn_LBB4_60
        cmp eax, 29
        je uxn_LBB4_57
        cmp eax, 30
        jne uxn_LBB4_62
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        xor r15d, eax
        jmp uxn_LBB4_89
uxn_LBB4_38:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        mov ebx, eax
        jmp uxn_LBB4_56
uxn_LBB4_39:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        call pull
        mov rdi, r13
        jmp uxn_LBB4_107
uxn_LBB4_40:
        mov eax, dword[rbx]
        test eax, eax
        je uxn_LBB4_94
        dec eax
        mov dword[rbx], eax
        movzx r15d, byte[rdi + rax]
        jmp uxn_LBB4_95
uxn_LBB4_42:
        mov r15, rdi
        mov rsi, rbx
        push 2
        pop rdx
        mov ebx, r8d
        mov r12, r11
        call pull
        mov edx, ebx
        mov ecx, eax
        movzx esi, byte[r12 + rcx]
        cmp ebx, 2
        jne uxn_LBB4_44
        shl esi, 8
        inc eax
        movzx eax, ax
        movzx eax, byte[r12 + rax]
        or esi, eax
uxn_LBB4_44:
        mov rdi, r15
        jmp uxn_LBB4_114
uxn_LBB4_45:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        test r15d, r15d
        je uxn_LBB4_96
        xor edx, edx
        div r15w
        movzx esi, ax
        mov rdi, r13
        jmp uxn_LBB4_93
uxn_LBB4_47:
        mov eax, dword[rbx]
        test eax, eax
        je uxn_LBB4_98
        dec eax
        mov dword[rbx], eax
        movsx r15d, byte[rdi + rax]
        jmp uxn_LBB4_99
uxn_LBB4_49:
        mov eax, dword[rbx]
        push 1
        pop rcx
        test eax, eax
        je uxn_LBB4_97
        dec eax
        mov dword[rbx], eax
        mov ebx, dword[fault]
        test ebx, ebx
        jne uxn_LBB4_116
        mov r12, rdi
        movzx r15d, byte[rdi + rax]
        mov edi, r15d
        call input
        mov ebx, eax
        mov edx, r13d
        cmp r13d, 2
        jne uxn_LBB4_53
        shl ebx, 8
        inc r15d
        movzx edi, r15b
        call input
        mov edx, r13d
        add ebx, eax
uxn_LBB4_53:
        mov rdi, r12
        mov esi, ebx
        jmp uxn_LBB4_114
uxn_LBB4_54:
        mov rsi, rbx
        mov edx, r8d
        mov r15d, r8d
        mov r12, rdi
        call pull
        mov ebx, eax
        mov rdi, r12
        mov esi, eax
        mov edx, r15d
        call stack_push
        mov rdi, r12
        mov esi, ebx
        mov edx, r15d
        jmp uxn_LBB4_114
uxn_LBB4_55:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        mov ebx, eax
        mov rdi, r13
        mov esi, eax
        mov edx, r12d
        call stack_push
uxn_LBB4_56:
        mov rdi, r13
        mov esi, r15d
        mov edx, r12d
        call stack_push
        mov rdi, r13
        jmp uxn_LBB4_92
uxn_LBB4_57:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        or r15d, eax
        jmp uxn_LBB4_89
uxn_LBB4_58:
        mov eax, dword[rbx]
        test eax, eax
        je uxn_LBB4_102
        dec eax
        mov dword[rbx], eax
        movzx eax, byte[rdi + rax]
        jmp uxn_LBB4_103
uxn_LBB4_60:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        and r15d, eax
        jmp uxn_LBB4_89
uxn_LBB4_61:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        add r15d, eax
        jmp uxn_LBB4_89
uxn_LBB4_62:
        mov eax, r9d
        rol eax, 27
        lea ecx, [rax - 1]
        cmp ecx, 3
        jae uxn_LBB4_125
        mov r13d, r9d
        mov rbx, rdi
        mov edi, esi
        call load16
        mov r14d, r15d
        add r14d, 3
        cmp r13d, 96
        je uxn_LBB4_129
        cmp r13d, 32
        jne uxn_LBB4_130
        push 1
        pop rcx
        test r12d, r12d
        je uxn_LBB4_97
        dec r12d
        mov dword[rbx + 256], r12d
        cmp byte[rbx + r12], 0
        je uxn_LBB4_115
        jmp uxn_LBB4_130
uxn_LBB4_67:
        mov eax, dword[rbx]
        test eax, eax
        je uxn_LBB4_105
        dec eax
        mov dword[rbx], eax
        movzx r15d, byte[rdi + rax]
        jmp uxn_LBB4_106
uxn_LBB4_69:
        mov r12, rsi
        mov rsi, rbx
        mov edx, r8d
        mov r15d, r8d
        call pull
        mov ebx, eax
        mov rdi, r13
        mov esi, r12d
        push 2
        pop rdx
        call stack_push
        movsx r14d, bl
        add r14d, r12d
        cmp r15d, 2
        cmove r14d, ebx
        jmp uxn_LBB4_115
uxn_LBB4_70:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        xor esi, esi
        cmp eax, r15d
        setb sil
        jmp uxn_LBB4_87
uxn_LBB4_71:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        imul r15d, eax
        jmp uxn_LBB4_89
uxn_LBB4_72:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        xor esi, esi
        cmp eax, r15d
        seta sil
        jmp uxn_LBB4_87
uxn_LBB4_73:
        mov eax, dword[rbx]
        test eax, eax
        je uxn_LBB4_109
        dec eax
        mov dword[rbx], eax
        movsx eax, byte[rdi + rax]
        jmp uxn_LBB4_110
uxn_LBB4_75:
        mov rsi, rbx
        mov r12d, edx
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        sub eax, r15d
        mov rdi, r13
        mov esi, eax
        jmp uxn_LBB4_93
uxn_LBB4_76:
        mov rsi, rbx
        mov r15d, r8d
        mov edx, r8d
        mov r12, rdi
        call pull
        mov edx, dword[rbx]
        push 1
        pop rcx
        test edx, edx
        je uxn_LBB4_97
        dec edx
        mov dword[rbx], edx
        cmp byte[r12 + rdx], 0
        je uxn_LBB4_115
        movsx ecx, al
        add ecx, r14d
        cmp r15d, 2
        jmp uxn_LBB4_85
uxn_LBB4_79:
        mov rsi, rbx
        push 2
        pop rdx
        mov r12, rdi
        call pull
        mov r15d, eax
        mov rdi, r12
        mov rsi, rbx
        mov edx, r13d
        call pull
        mov edi, r15d
        mov esi, eax
        mov edx, r13d
        jmp uxn_LBB4_100
uxn_LBB4_80:
        mov eax, dword[rbx]
        test eax, eax
        mov edx, r13d
        je uxn_LBB4_120
        dec eax
        mov dword[rbx], eax
        movzx r15d, byte[rdi + rax]
        jmp uxn_LBB4_121
uxn_LBB4_82:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        mov r15, rdi
        call pull
        lea esi, [rax + 1]
        mov rdi, r15
        jmp uxn_LBB4_108
uxn_LBB4_83:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        xor esi, esi
        cmp eax, r15d
        setne sil
        jmp uxn_LBB4_87
uxn_LBB4_84:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        call pull
        movsx ecx, al
        add ecx, r14d
        cmp ebx, 2
uxn_LBB4_85:
        cmove ecx, eax
        mov r14d, ecx
        jmp uxn_LBB4_115
uxn_LBB4_86:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
        xor esi, esi
        cmp eax, r15d
        sete sil
uxn_LBB4_87:
        mov rdi, r13
        push 1
        pop rdx
        jmp uxn_LBB4_114
uxn_LBB4_88:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r13, rdi
        call pull
        mov r15d, eax
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        call pull
uxn_LBB4_89:
        mov rdi, r13
        mov esi, r15d
        jmp uxn_LBB4_93
uxn_LBB4_90:
        mov rsi, rbx
        mov edx, r8d
        call pull
        jmp uxn_LBB4_115
uxn_LBB4_91:
        mov rsi, rbx
        mov edx, r8d
        mov r12d, r8d
        mov r15, rdi
        call pull
        mov dword[rbp - 48], eax
        mov rdi, r15
        mov rsi, rbx
        mov edx, r12d
        call pull
        mov r13d, eax
        mov rdi, r15
        mov rsi, rbx
        mov edx, r12d
        call pull
        mov ebx, eax
        mov rdi, r15
        mov esi, r13d
        mov edx, r12d
        call stack_push
        mov rdi, r15
        mov esi, dword[rbp - 48]
        mov edx, r12d
        call stack_push
        mov rdi, r15
uxn_LBB4_92:
        mov esi, ebx
uxn_LBB4_93:
        mov edx, r12d
        jmp uxn_LBB4_114
uxn_LBB4_94:
        mov dword[fault], 1
        xor r15d, r15d
uxn_LBB4_95:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        call pull
        mov edi, r15d
        mov esi, eax
        mov edx, ebx
        mov ecx, 255
        jmp uxn_LBB4_101
uxn_LBB4_96:
        mov ebx, dword[fault]
        push 3
        pop rcx
        test ebx, ebx
        jne uxn_LBB4_116
uxn_LBB4_97:
        mov dword[fault], ecx
        mov ebx, ecx
        jmp uxn_LBB4_116
uxn_LBB4_98:
        mov dword[fault], 1
        xor r15d, r15d
uxn_LBB4_99:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        call pull
        movsx ecx, r15w
        add ecx, r14d
        movzx edi, cx
        mov esi, eax
        mov edx, ebx
uxn_LBB4_100:
        mov ecx, 65535
uxn_LBB4_101:
        call mem_set
        jmp uxn_LBB4_115
uxn_LBB4_102:
        mov dword[fault], 1
        xor eax, eax
uxn_LBB4_103:
        mov ecx, eax
        movzx esi, byte[r11 + rcx]
        cmp r8d, 2
        jne uxn_LBB4_113
        shl esi, 8
        inc eax
        movzx eax, al
        jmp uxn_LBB4_112
uxn_LBB4_105:
        mov dword[fault], 1
        xor r15d, r15d
uxn_LBB4_106:
        mov rsi, rbx
        mov edx, r8d
        mov ebx, r8d
        mov r12, rdi
        call pull
        mov ecx, r15d
        and cl, 15
        shr eax, cl
        shr r15d, 4
        mov ecx, r15d
        shl eax, cl
        mov rdi, r12
uxn_LBB4_107:
        mov esi, eax
uxn_LBB4_108:
        mov edx, ebx
        jmp uxn_LBB4_114
uxn_LBB4_109:
        mov dword[fault], 1
        xor eax, eax
uxn_LBB4_110:
        cwde
        add eax, r14d
        movzx ecx, ax
        movzx esi, byte[r11 + rcx]
        cmp r8d, 2
        jne uxn_LBB4_113
        shl esi, 8
        inc eax
        movzx eax, ax
uxn_LBB4_112:
        movzx eax, byte[r11 + rax]
        or esi, eax
uxn_LBB4_113:
        mov edx, r8d
uxn_LBB4_114:
        call stack_push
uxn_LBB4_115:
        mov ebx, dword[fault]
        test ebx, ebx
        je uxn_LBB4_119
uxn_LBB4_116:
        movzx r14d, word[dev]
        rol r14w, 8
        test r14w, r14w
        je uxn_LBB4_133
        cmp dword[rbp - 44], 0
        jne uxn_LBB4_133
        and dword[fault], 0
        and dword[return_stack+256], 0
        and dword[work+256], 0
        lea r15, [work]
        mov rdi, r15
        mov rsi, qword[rbp - 80]
        push 2
        pop rdx
        call stack_push
        mov rdi, r15
        mov esi, dword[rbp - 52]
        push 1
        pop r12
        mov edx, r12d
        call stack_push
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call stack_push
        mov dword[rbp - 44], r12d
uxn_LBB4_119:
        mov eax, dword[exit_state]
        mov r15d, r14d
        jmp uxn_LBB4_4
uxn_LBB4_120:
        mov dword[fault], 1
        xor r15d, r15d
uxn_LBB4_121:
        mov rsi, rbx
        call pull
        mov ebx, dword[fault]
        test ebx, ebx
        jne uxn_LBB4_116
        mov r12d, eax
        cmp r13d, 2
        jne uxn_LBB4_124
        lea ebx, [r15 + 1]
        mov esi, r12d
        shr esi, 8
        mov edi, r15d
        call output
        mov r15d, ebx
uxn_LBB4_124:
        mov eax, 255
        and r15d, eax
        and r12d, eax
        mov edi, r15d
        mov esi, r12d
        call output
        jmp uxn_LBB4_115
uxn_LBB4_125:
        test eax, eax
        je uxn_LBB4_133
        movzx esi, byte[r11 + rsi]
        cmp edx, 2
        jne uxn_LBB4_128
        shl esi, 8
        add r15d, 2
        movzx eax, r15w
        movzx eax, byte[r11 + rax]
        or esi, eax
uxn_LBB4_128:
        add r14d, edx
        jmp uxn_LBB4_114
uxn_LBB4_129:
        movzx esi, r14w
        lea rdi, [return_stack]
        push 2
        pop rdx
        mov ebx, eax
        call stack_push
        mov eax, ebx
uxn_LBB4_130:
        add r14d, eax
        jmp uxn_LBB4_115
uxn_LBB4_131:
        test eax, eax
        jne uxn_LBB4_133
        mov dword[fault], 4
uxn_LBB4_133:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
uxn_LBB4_134:
        ret
screen_resize:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 35
        jne uxn_LBB5_2
        movzx eax, word[dev+34]
        rol ax, 8
        movzx edx, ax
        mov eax, dword[width]
        jmp uxn_LBB5_4
uxn_LBB5_2:
        mov eax, dword[width]
        cmp edi, 37
        jne uxn_LBB5_3
        movzx ecx, word[dev+36]
        rol cx, 8
        movzx ebx, cx
        mov ecx, dword[height]
        mov edx, eax
        jmp uxn_LBB5_5
uxn_LBB5_3:
        mov edx, eax
uxn_LBB5_4:
        mov ecx, dword[height]
        mov ebx, ecx
uxn_LBB5_5:
        lea esi, [rdx - 1]
        cmp esi, 1023
        ja uxn_LBB5_10
        lea esi, [rbx - 1]
        cmp esi, 715
        ja uxn_LBB5_10
        cmp eax, edx
        jne uxn_LBB5_9
        cmp ecx, ebx
        je uxn_LBB5_10
uxn_LBB5_9:
        mov dword[width], edx
        mov dword[height], ebx
        mov rdi, qword[layer]
        imul ebx, edx
        xor esi, esi
        mov rdx, rbx
        call memset
        mov rdi, qword[layer+8]
        xor esi, esi
        mov rdx, rbx
        call memset
        mov byte[dirty], 1
        mov eax, dword[width]
        mov ecx, dword[height]
uxn_LBB5_10:
        mov byte[dev+34], ah
        mov byte[dev+35], al
        mov byte[dev+36], ch
        mov byte[dev+37], cl
        add rsp, 8
        pop rbx
        pop rbp
        ret
window:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        cmp edi, dword[applied_w]
        jne uxn_LBB6_2
        cmp ebx, dword[applied_h]
        je uxn_LBB6_4
uxn_LBB6_2:
        mov eax, 1024
        sub eax, r14d
        shr eax, 1
        mov edx, ebx
        shl edx, 16
        or edx, r14d
        mov esi, ebx
        shl esi, 15
        mov ecx, 23461888
        sub ecx, esi
        and ecx, -65536
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jne uxn_LBB6_4
        mov dword[applied_w], r14d
        mov dword[applied_h], ebx
uxn_LBB6_4:
        pop rbx
        pop r14
        pop rbp
        ret
current_scale:
        push rbp
        mov rbp, rsp
        mov esi, dword[scale]
        mov eax, 1024
        xor edx, edx
        div dword[width]
        mov ecx, eax
        mov eax, 716
        xor edx, edx
        div dword[height]
        cmp ecx, eax
        cmovb eax, ecx
        cmp esi, eax
        cmovb eax, esi
        pop rbp
        ret
load16:
        push rbp
        mov rbp, rsp
        mov rax, qword[ram]
        mov ecx, 65535
        mov edx, edi
        and edx, ecx
        movzx edx, byte[rax + rdx]
        shl edx, 8
        inc edi
        and edi, ecx
        movzx eax, byte[rax + rdi]
        or eax, edx
        pop rbp
        ret
pull:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rsi]
        cmp ecx, edx
        jae uxn_LBB9_2
        mov dword[fault], 1
        xor eax, eax
        jmp uxn_LBB9_4
uxn_LBB9_2:
        lea eax, [rcx - 1]
        mov dword[rsi], eax
        movzx eax, byte[rdi + rax]
        cmp edx, 2
        jne uxn_LBB9_4
        add ecx, -2
        mov dword[rsi], ecx
        movzx ecx, byte[rdi + rcx]
        shl ecx, 8
        or eax, ecx
uxn_LBB9_4:
        pop rbp
        ret
stack_push:
        push rbp
        mov rbp, rsp
        cmp dword[fault], 0
        jne uxn_LBB10_6
        mov eax, esi
        mov ecx, dword[rdi + 256]
        lea esi, [rcx + rdx]
        cmp esi, 256
        jb uxn_LBB10_3
        mov dword[fault], 2
        jmp uxn_LBB10_6
uxn_LBB10_3:
        cmp edx, 2
        jne uxn_LBB10_5
        mov edx, ecx
        inc edx
        mov dword[rdi + 256], edx
        mov byte[rdi + rcx], ah
        mov ecx, dword[rdi + 256]
uxn_LBB10_5:
        lea edx, [rcx + 1]
        mov dword[rdi + 256], edx
        mov ecx, ecx
        mov byte[rdi + rcx], al
uxn_LBB10_6:
        pop rbp
        ret
mem_set:
        cmp dword[fault], 0
        je uxn_LBB11_1
        ret
uxn_LBB11_1:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov rsi, qword[ram]
        cmp edx, 2
        jne uxn_LBB11_3
        mov edx, edi
        mov byte[rsi + rdx], ah
        inc edi
        and edi, ecx
uxn_LBB11_3:
        mov ecx, edi
        mov byte[rsi + rcx], al
        pop rbp
        ret
        align 4
uxn_LCPI12_0:
        dd 0x41700000
input:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        cmp bx, 5
        je uxn_LBB12_3
        cmp ebx, 4
        jne uxn_LBB12_4
        mov eax, dword[work+256]
        jmp uxn_LBB12_12
uxn_LBB12_3:
        mov eax, dword[return_stack+256]
        jmp uxn_LBB12_12
uxn_LBB12_4:
        mov eax, ebx
        shr eax, 4
        cmp eax, 12
        jne uxn_LBB12_6
        push 13
        pop r14
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, r15d
        shr ecx, 24
        mov byte[dev+192], cl
        mov ecx, r15d
        shr ecx, 16
        mov byte[dev+193], cl
        mov ecx, r15d
        shr ecx, 8
        dec cl
        mov byte[dev+194], cl
        mov byte[dev+195], r15b
        mov ecx, eax
        shr ecx, 16
        mov byte[dev+196], cl
        mov byte[dev+197], ah
        mov byte[dev+198], al
        jmp uxn_LBB12_11
uxn_LBB12_6:
        lea ecx, [rbx - 48]
        cmp ecx, 63
        ja uxn_LBB12_11
        add eax, -3
        imul rsi, rax, 56
        lea rdx, [voices]
        cvttss2si rdi, dword[rsi + rdx]
        mov eax, ebx
        and eax, 112
        rol di, 8
        lea rcx, [dev]
        mov word[rax + rcx + 2], di
        cmp dword[rsi + rdx + 32], 0
        je uxn_LBB12_8
        add rdx, rsi
        movss xmm0, dword[rdx + 8]
        mulss xmm0, dword[uxn_LCPI12_0]
        cvttss2si rdx, xmm0
        imul edx, edx, 17
        jmp uxn_LBB12_10
uxn_LBB12_8:
        xor edx, edx
uxn_LBB12_10:
        mov eax, eax
        mov byte[rax + rcx + 4], dl
uxn_LBB12_11:
        mov eax, ebx
        lea rcx, [dev]
        movzx eax, byte[rax + rcx]
uxn_LBB12_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 4
uxn_LCPI13_0:
        dd 0x473b8000
uxn_LCPI13_1:
        dd 0x42306666
uxn_LCPI13_2:
        dd 0x3f800000
uxn_LCPI13_3:
        dd 0x3b088889
uxn_LCPI13_5:
        dd 0x3d800000
        align 16
uxn_LCPI13_4:
        db 15
        db 15
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
uxn_LCPI13_6:
        dw 3072
        dw 0
        dw 3072
        dw 0
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
uxn_LCPI13_7:
        dd 0x3f800000
        dd 0x3f800000
        db 4 dup 0
        db 4 dup 0
uxn_LCPI13_8:
        dd 0x3b088889
        dd 0x3b088889
        db 4 dup 0
        db 4 dup 0
output:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4248
        mov r15d, esi
        mov eax, edi
        lea r11, [dev]
        mov byte[rax + r11], r15b
        cmp di, 5
        je uxn_LBB13_14
        cmp edi, 4
        je uxn_LBB13_13
        cmp edi, 3
        jne uxn_LBB13_15
        movzx eax, word[dev+2]
        rol ax, 8
        movzx r15d, ax
        mov r13, qword[ram]
        mov bl, byte[r13 + r15]
        lea edi, [r15 + 3]
        call load16
        cmp eax, 16
        setae dl
        cmp bl, 3
        setae cl
        or cl, dl
        jne uxn_LBB13_103
        lea edi, [r15 + 5]
        mov r14, rax
        call load16
        mov r12d, eax
        lea edi, [r15 + 1]
        call load16
        mov rcx, r14
        shl ecx, 16
        lea r14, [rcx + r13]
        mov esi, r12d
        mov edx, r12d
        add r14, rdx
        mov r12d, 65536
        sub r12d, esi
        cmp eax, r12d
        cmovb r12d, eax
        lea edi, [r15 + 7]
        test bl, bl
        je uxn_LBB13_104
        mov qword[rbp - 80], rdx
        mov qword[rbp - 56], rcx
        call load16
        cmp eax, 15
        ja uxn_LBB13_103
        add r15d, 9
        mov edi, r15d
        mov r15, rax
        call load16
        mov rsi, r15
        shl esi, 16
        mov edx, eax
        mov ecx, 65536
        sub ecx, eax
        cmp r12d, ecx
        cmovb ecx, r12d
        cmp bl, 1
        jne uxn_LBB13_7
        add r13, rsi
        add r13, rdx
        xor eax, eax
uxn_LBB13_11:
        cmp rcx, rax
        je uxn_LBB13_103
        mov dl, byte[r14 + rax]
        mov byte[r13 + rax], dl
        inc rax
        jmp uxn_LBB13_11
uxn_LBB13_13:
        mov dword[work+256], r15d
        jmp uxn_LBB13_103
uxn_LBB13_14:
        mov dword[return_stack+256], r15d
        jmp uxn_LBB13_103
uxn_LBB13_15:
        lea eax, [rdi - 8]
        cmp eax, 5
        ja uxn_LBB13_17
uxn_LBB13_16:
        mov byte[dirty], 1
        jmp uxn_LBB13_103
uxn_LBB13_17:
        cmp edi, 15
        jne uxn_LBB13_19
        mov dword[exit_state], r15d
uxn_LBB13_103:
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
uxn_LBB13_19:
        mov eax, edi
        and eax, 65534
        cmp eax, 24
        jne uxn_LBB13_22
        mov eax, dword[log_length]
        lea ecx, [rax + 1]
        mov dword[log_length], ecx
        lea rdx, [log_line]
        mov byte[rax + rdx], r15b
        cmp r15d, 10
        setne al
        cmp ecx, 128
        setne cl
        test al, cl
        jne uxn_LBB13_103
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp flush_log
uxn_LBB13_104:
        movzx eax, di
        movzx esi, byte[r13 + rax]
        mov edx, r12d
        mov rdi, r14
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp memset
uxn_LBB13_22:
        cmp di, 37
        je uxn_LBB13_105
        movzx ecx, di
        cmp ecx, 35
        jne uxn_LBB13_24
uxn_LBB13_105:
        add rsp, 4248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp screen_resize
uxn_LBB13_7:
        add rsi, rdx
        lea rax, [rsi + r13]
        dec rax
        mov rdx, qword[rbp - 56]
        add rdx, qword[rbp - 80]
        add rdx, r13
        dec rdx
        mov rsi, rcx
uxn_LBB13_8:
        sub rsi, 1
        jb uxn_LBB13_103
        mov dil, byte[rdx + rcx]
        mov byte[rax + rcx], dil
        mov rcx, rsi
        jmp uxn_LBB13_8
uxn_LBB13_24:
        cmp eax, 46
        jne uxn_LBB13_50
        mov eax, r15d
        shr eax, 3
        and eax, 8
        lea rcx, [layer]
        mov rax, qword[rax + rcx]
        mov qword[rbp - 56], rax
        movzx edx, byte[dev+40]
        shl edx, 8
        movzx ecx, byte[dev+41]
        movzx eax, word[dev+42]
        rol ax, 8
        lea esi, [rdx + rcx]
        mov qword[rbp - 64], rsi
        movzx eax, ax
        mov dword[rbp - 44], eax
        movzx eax, byte[dev+38]
        cmp edi, 46
        jne uxn_LBB13_34
        cmp r15d, 128
        jae uxn_LBB13_27
        mov ecx, dword[width]
        cmp dword[rbp - 64], ecx
        mov edx, dword[rbp - 44]
        jae uxn_LBB13_33
        cmp edx, dword[height]
        jae uxn_LBB13_33
        and r15b, 3
        imul ecx, edx
        mov edx, dword[rbp - 64]
        add rdx, rcx
        mov rcx, qword[rbp - 56]
        mov byte[rcx + rdx], r15b
        mov edx, dword[rbp - 44]
uxn_LBB13_33:
        mov ecx, eax
        and ecx, 1
        add ecx, dword[rbp - 64]
        mov byte[dev+40], ch
        mov byte[dev+41], cl
        bt eax, 1
        adc edx, 0
        mov byte[dev+42], dh
        mov byte[dev+43], dl
        jmp uxn_LBB13_16
uxn_LBB13_50:
        lea eax, [rdi - 63]
        cmp eax, 49
        setae cl
        mov eax, edi
        and eax, 15
        cmp eax, 15
        setne dl
        or dl, cl
        jne uxn_LBB13_63
        mov eax, edi
        shr eax, 4
        add eax, -3
        imul rax, rax, 56
        lea rdx, [voices]
        and edi, 112
        movzx ecx, word[rdi + r11 + 5]
        rol cx, 8
        add rdx, rax
        mov eax, r15d
        movzx r8d, cx
        and eax, 127
        je uxn_LBB13_52
        mov r9d, edi
        movzx ecx, word[r9 + r11 + 10]
        rol cx, 8
        test cx, cx
        je uxn_LBB13_103
        movzx esi, word[rdi + r11 + 12]
        rol si, 8
        movzx r10d, si
        mov sil, byte[rdi + r11 + 9]
        movq xmm0, qword[rdi + r11 + 8]
        mov r14, r11
        movzx edi, byte[rdi + r11 + 8]
        movzx ecx, cx
        mov r11d, 65536
        sub r11d, r10d
        cmp ecx, r11d
        cmovb r11d, ecx
        cmp eax, 21
        push 20
        pop rcx
        cmovae ecx, eax
        movzx eax, cl
        mov cl, 12
        div cl
        push 1
        pop rbx
        mov ecx, eax
        shl ebx, cl
        cvtsi2ss xmm1, ebx
        movzx eax, ah
        lea rcx, [start_voice.note]
        mulss xmm1, dword[rcx + 4*rax]
        and dword[rdx], 0
        cvtsi2ss xmm2, r11d
        mulss xmm1, xmm2
        divss xmm1, dword[uxn_LCPI13_0]
        cmp r11d, 257
        jb uxn_LBB13_57
        divss xmm1, dword[uxn_LCPI13_1]
uxn_LBB13_57:
        movss dword[rdx + 4], xmm1
        mov dword[rdx + 28], r10d
        mov dword[rdx + 32], r11d
        movzx eax, byte[r9 + r14 + 14]
        mov dword[rdx + 36], eax
        xor eax, eax
        cmp r15d, 128
        setb al
        mov dword[rdx + 40], eax
        imul eax, r8d, 48
        test r8d, r8d
        divss xmm2, xmm1
        cvttss2si rcx, xmm2
        cmovne ecx, eax
        mov dword[rdx + 48], ecx
        mov dword[rdx + 52], 1
        mov eax, edi
        shr eax, 4
        imul r8d, eax, 3072
        shr sil, 4
        xor eax, eax
        movss xmm1, dword[uxn_LCPI13_2]
        cmp dil, 16
        setb cl
        jb uxn_LBB13_58
        cvtsi2ss xmm3, r8d
        movaps xmm2, xmm1
        divss xmm2, xmm3
        jmp uxn_LBB13_60
uxn_LBB13_34:
        mov esi, r15d
        and esi, 16
        mov edi, eax
        and edi, 1
        neg edi
        push 8
        pop r11
        sub r11d, esi
        mov r9d, eax
        shl r9d, 30
        sar r9d, 31
        xor r10d, r10d
        test r15b, 32
        sete r10b
        shl r10d, 4
        add r10d, -8
        mov ebx, r15d
        and ebx, 15
        movzx r8d, word[dev+44]
        rol r8w, 8
        mov r14d, eax
        shr r14d, 4
        mov dword[rbp - 92], r9d
        mov dword[rbp - 84], r11d
        and r9d, r11d
        mov dword[rbp - 108], r9d
        mov dword[rbp - 96], edi
        mov dword[rbp - 88], r10d
        and edi, r10d
        mov dword[rbp - 104], edi
        xor edi, edi
        cmp r15d, 127
        seta dil
        shl eax, 29
        sar eax, 31
        lea edi, [8*rdi + 8]
        and edi, eax
        mov dword[rbp - 100], edi
        mov rax, qword[ram]
        mov qword[rbp - 128], rax
        add edx, ecx
        mov qword[rbp - 80], rbx
        movzx eax, bl
        mov cl, 5
        div cl
        movzx edi, ah
        movzx eax, r8w
        mov qword[rbp - 72], rax
        inc r14d
        mov dword[rbp - 112], r14d
        mov r14d, dword[width]
        mov r11d, dword[height]
        xor eax, eax
        mov qword[rbp - 144], r15
uxn_LBB13_35:
        cmp eax, dword[rbp - 112]
        je uxn_LBB13_36
        mov dword[rbp - 116], eax
        imul eax, dword[rbp - 104]
        add eax, dword[rbp - 44]
        mov dword[rbp - 120], eax
        mov rax, qword[rbp - 72]
        add eax, 8
        mov qword[rbp - 136], rax
        xor ebx, ebx
uxn_LBB13_38:
        cmp ebx, 8
        je uxn_LBB13_39
        xor eax, eax
        mov r10d, 0
        cmp r15d, 128
        jb uxn_LBB13_42
        mov rcx, qword[rbp - 136]
        add ecx, ebx
        movzx ecx, cx
        mov r8, qword[rbp - 128]
        movzx r10d, byte[r8 + rcx]
uxn_LBB13_42:
        mov rcx, qword[rbp - 72]
        add ecx, ebx
        movzx ecx, cx
        mov r8, qword[rbp - 128]
        movzx r12d, byte[r8 + rcx]
        push 7
        pop r9
        mov ecx, r9d
        sub ecx, ebx
        test r15b, 32
        mov qword[rbp - 152], rbx
        cmove ecx, ebx
        add ecx, dword[rbp - 120]
        movzx r8d, cx
        mov ecx, r8d
        imul ecx, r14d
        mov r13d, ecx
        mov r15d, r9d
uxn_LBB13_43:
        cmp r15d, -1
        je uxn_LBB13_44
        test esi, esi
        mov ecx, eax
        cmove ecx, r15d
        xor r9d, r9d
        bt r12d, ecx
        setb r9b
        mov ebx, r10d
        shr ebx, cl
        and ebx, 1
        lea ecx, [r9 + 2*rbx]
        mov r9d, ecx
        or r9d, edi
        je uxn_LBB13_49
        lea r9d, [rdx + rax]
        movzx r9d, r9w
        cmp r9d, r14d
        jae uxn_LBB13_49
        cmp r8d, r11d
        jae uxn_LBB13_49
        shl ecx, 4
        lea rbx, [screen_draw.blend]
        add rcx, rbx
        mov rbx, qword[rbp - 80]
        mov cl, byte[rbx + rcx]
        mov r9d, r9d
        add r9, r13
        mov rbx, qword[rbp - 56]
        mov byte[rbx + r9], cl
uxn_LBB13_49:
        inc eax
        dec r15d
        jmp uxn_LBB13_43
uxn_LBB13_44:
        mov rbx, qword[rbp - 152]
        inc ebx
        mov r15, qword[rbp - 144]
        jmp uxn_LBB13_38
uxn_LBB13_39:
        mov rax, qword[rbp - 72]
        add eax, dword[rbp - 100]
        mov qword[rbp - 72], rax
        mov eax, dword[rbp - 116]
        inc eax
        add edx, dword[rbp - 108]
        jmp uxn_LBB13_35
uxn_LBB13_63:
        mov ecx, edi
        and ecx, 65504
        cmp ecx, 160
        jne uxn_LBB13_103
        mov r13d, edi
        shr r13d, 4
        add r13d, -10
        mov ecx, edi
        and ecx, 176
        cmp eax, 9
        jne uxn_LBB13_66
        mov eax, r13d
        lea rdx, [file_offset]
        and qword[rdx + 8*rax], 0
        mov eax, ecx
        mov byte[rax + r11 + 2], 0
        mov byte[rax + r11 + 3], 1
        jmp uxn_LBB13_103
uxn_LBB13_36:
        mov eax, dword[rbp - 96]
        and eax, dword[rbp - 84]
        add eax, dword[rbp - 64]
        mov byte[dev+40], ah
        mov byte[dev+41], al
        mov eax, dword[rbp - 92]
        and eax, dword[rbp - 88]
        add eax, dword[rbp - 44]
        mov byte[dev+42], ah
        mov byte[dev+43], al
        mov rax, qword[rbp - 72]
        mov byte[dev+44], ah
        mov byte[dev+45], al
        jmp uxn_LBB13_16
uxn_LBB13_27:
        mov eax, dword[width]
        mov r12, qword[rbp - 64]
        cmp r12d, eax
        cmovae r12d, eax
        xor ebx, ebx
        test r15b, 16
        mov ecx, 0
        cmove ecx, r12d
        cmove r12d, eax
        mov eax, dword[height]
        mov edx, dword[rbp - 44]
        cmp edx, eax
        cmovae edx, eax
        test r15b, 32
        cmove ebx, edx
        cmove edx, eax
        add qword[rbp - 56], rcx
        and r15d, 3
        sub r12d, ecx
uxn_LBB13_28:
        cmp ebx, edx
        jae uxn_LBB13_16
        mov edi, dword[width]
        imul edi, ebx
        add rdi, qword[rbp - 56]
        mov esi, r15d
        mov r14d, edx
        mov rdx, r12
        call memset
        mov edx, r14d
        inc ebx
        jmp uxn_LBB13_28
uxn_LBB13_52:
        mov dword[rdx + 44], 3
        test r8d, r8d
        je uxn_LBB13_103
        imul eax, r8d, 48
        mov dword[rdx + 48], eax
        jmp uxn_LBB13_103
uxn_LBB13_66:
        lea edx, [rax - 7]
        cmp edx, -2
        setb dl
        mov esi, edi
        not esi
        test sil, 13
        setne sil
        test sil, dl
        jne uxn_LBB13_103
        dec edi
        mov edx, ecx
        or ecx, 4
        cmp eax, 5
        cmovne ecx, edi
        movzx r14d, byte[rcx + r11]
        shl r14d, 8
        mov r9d, r14d
        mov rbx, r15
        or r9d, r15d
        movzx ecx, word[rdx + r11 + 10]
        rol cx, 8
        movzx ecx, cx
        mov r12d, 65536
        sub r12d, r9d
        cmp ecx, r12d
        cmovb r12d, ecx
        mov qword[rbp - 56], rdx
        movzx ecx, word[rdx + r11 + 8]
        rol cx, 8
        movzx ecx, cx
        mov r15, qword[ram]
        mov sil, byte[r15 + rcx]
        cmp sil, 47
        jne uxn_LBB13_74
        xor edx, edx
        jmp uxn_LBB13_69
uxn_LBB13_58:
        movss xmm2, dword[uxn_LCPI13_3]
uxn_LBB13_60:
        pand xmm0, dqword[uxn_LCPI13_4]
        movzx esi, sil
        cvtsi2ss xmm3, esi
        movss dword[rdx + 16], xmm2
        mulss xmm3, dword[uxn_LCPI13_5]
        movss dword[rdx + 12], xmm3
        movdqa xmm2, xmm0
        punpcklbw xmm2, xmm0
        punpcklwd xmm2, xmm2
        xorps xmm3, xmm3
        punpcklbw xmm0, xmm3
        punpcklwd xmm0, xmm3
        pmaddwd xmm0, dqword[uxn_LCPI13_6]
        pcmpeqb xmm2, xmm3
        cvtdq2ps xmm0, xmm0
        movaps xmm3, dqword[uxn_LCPI13_7]
        divps xmm3, xmm0
        movdqa xmm0, xmm2
        pandn xmm0, xmm3
        pand xmm2, dqword[uxn_LCPI13_8]
        por xmm2, xmm0
        movq qword[rdx + 20], xmm2
        mov al, cl
        mov dword[rdx + 44], eax
        jb uxn_LBB13_62
        xorps xmm1, xmm1
uxn_LBB13_62:
        movss dword[rdx + 8], xmm1
        jmp uxn_LBB13_103
uxn_LBB13_74:
        cmp ecx, 65533
        ja uxn_LBB13_80
        cmp byte[r15 + rcx + 1], 58
        jne uxn_LBB13_80
        cmp byte[r15 + rcx + 2], 47
        jne uxn_LBB13_80
        xor edx, edx
uxn_LBB13_78:
        test sil, sil
        je uxn_LBB13_79
uxn_LBB13_69:
        xor edi, edi
uxn_LBB13_70:
        cmp rdx, 4095
        ja uxn_LBB13_102
        cmp rcx, 65535
        ja uxn_LBB13_102
        mov sil, byte[r15 + rcx]
        mov byte[rbp + rdx - 4288], sil
        test sil, sil
        je uxn_LBB13_83
        inc rdx
        inc rcx
        jmp uxn_LBB13_70
uxn_LBB13_80:
        xor edx, edx
        lea rdi, [base]
uxn_LBB13_81:
        mov edx, edx
        mov r8b, byte[rdx + rdi]
        test r8b, r8b
        je uxn_LBB13_78
        mov byte[rbp + rdx - 4288], r8b
        inc edx
        jmp uxn_LBB13_81
uxn_LBB13_83:
        cmp eax, 5
        jne uxn_LBB13_91
        xor r13d, r13d
        push 8
        pop rdi
        lea rsi, [rbp - 4288]
        lea rdx, [rbp - 184]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js uxn_LBB13_101
        cmp r12d, 4
        jb uxn_LBB13_101
        mov cl, byte[rbp - 176]
        and cl, 16
        shr cl, 4
        mov rax, qword[rbp - 184]
        cmp rax, 65536
        setae dl
        or dl, cl
        test cl, cl
        push 45
        pop rcx
        push 63
        pop rsi
        cmovne esi, ecx
        add ebx, r14d
        add r15, rbx
        push 12
        pop rcx
        push 4
        pop r13
        lea rdi, [uxn_L_str_6]
uxn_LBB13_87:
        cmp rcx, -4
        je uxn_LBB13_101
        mov r8d, esi
        test dl, dl
        jne uxn_LBB13_90
        mov r8, rax
        shr r8, cl
        and r8d, 15
        mov r8b, byte[r8 + rdi]
uxn_LBB13_90:
        mov byte[r15], r8b
        inc r15
        add rcx, -4
        jmp uxn_LBB13_87
uxn_LBB13_91:
        mov r14d, r9d
        cmp eax, 15
        je uxn_LBB13_94
        cmp eax, 6
        jne uxn_LBB13_95
        push 11
        pop rdi
        push 2
        pop rsi
        lea rdx, [rbp - 4288]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
uxn_LBB13_79:
        xor edi, edi
        jmp uxn_LBB13_102
uxn_LBB13_94:
        xor edx, edx
        lea rax, [dev]
        mov rcx, qword[rbp - 56]
        test byte[rcx + rax + 7], 1
        push 14
        pop rsi
        cmove rsi, rdx
        mov eax, r14d
        add r15, rax
        mov ebx, r12d
        push 11
        pop rdi
        lea rdx, [rbp - 4288]
        mov rcx, r15
        mov r8, rbx
        call native_call
        xor edi, edi
        test rax, rax
        cmove rdi, rbx
        jmp uxn_LBB13_102
uxn_LBB13_95:
        push 4
        pop rdi
        lea rsi, [rbp - 4288]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor edi, edi
        test rax, rax
        js uxn_LBB13_102
        mov rbx, rax
        mov eax, r13d
        lea rcx, [file_offset]
        mov qword[rbp - 80], rax
        mov r15, qword[rcx + 8*rax]
        test r15, r15
        je uxn_LBB13_98
        xor r13d, r13d
        push 7
        pop rdi
        mov rsi, rbx
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r15
        jne uxn_LBB13_100
uxn_LBB13_98:
        mov edx, r14d
        add rdx, qword[ram]
        mov ecx, r12d
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r13, rax
        test rax, rax
        jle uxn_LBB13_100
        mov rax, qword[rbp - 80]
        lea rcx, [file_offset]
        add qword[rcx + 8*rax], r13
uxn_LBB13_100:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
uxn_LBB13_101:
        mov rdi, r13
uxn_LBB13_102:
        xor eax, eax
        test rdi, rdi
        cmovg rax, rdi
        lea rcx, [dev]
        mov rdx, qword[rbp - 56]
        mov byte[rdx + rcx + 2], ah
        mov byte[rdx + rcx + 3], al
        jmp uxn_LBB13_103
uxn_L_str:
        db 85,120,110,32,47,32,86,97,114,118,97,114,97,0
uxn_L_str_1:
        db 85,110,97,98,108,101,32,116,111,32,111,112,101,110,32,85,120,110,32,82,79,77,0
uxn_L_str_2:
        db 85,120,110,32,118,101,99,116,111,114,32,101,120,99,101,101,100,101,100,32,105,116,115,32,101,120,101,99,117,116,105,111,110,32,98,117,100,103,101,116,0
uxn_L_str_3:
        db 85,120,110,32,115,116,97,99,107,32,111,114,32,97,114,105,116,104,109,101,116,105,99,32,102,97,117,108,116,0
        align 4
invisible_cursor:
        dd 0
uxn_L_str_4:
        db 69,110,116,101,114,32,111,114,32,70,50,32,116,111,32,111,112,101,110,32,97,32,46,82,79,77,32,102,105,108,101,0
uxn_L_str_5:
        db 70,49,32,115,99,97,108,101,32,32,32,32,69,115,99,32,99,108,111,115,101,0
        align 16
screen_draw.blend:
        db 0,0,0,0,1,0,1,1,2,2,0,2,3,3,3,0
        db 0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3
        db 1,2,3,1,1,2,3,1,1,2,3,1,1,2,3,1
        db 2,3,1,2,2,3,1,2,2,3,1,2,2,3,1,2
        align 16
start_voice.note:
        dd 0x4102d013
        dd 0x410a9760
        dd 0x4112d517
        dd 0x411b9041
        dd 0x4124d054
        dd 0x412e9d36
        dd 0x4138ff4a
        dd 0x4143ff6a
        dd 0x414fa701
        dd 0x415c0000
        dd 0x416914f7
        dd 0x4176f110
uxn_L_str_6:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
virtual at uxn_bss
        align 8
ram:
        rb 8
        align 16
layer:
        rb 16
        align 8
pixels:
        rb 8
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 4
scale:
        rb 4
        align 8
message:
        rb 8
        align 4
running:
        rb 4
        align 4
exit_state:
        rb 4
        align 4
fault:
        rb 4
        align 4
cycles_remaining:
        rb 4
        align 16
base:
        rb 4096
        align 16
dev:
        rb 256
        align 16
voices:
        rb 224
        align 16
held:
        rb 1536
        align 4
return_stack:
        rb 260
        align 4
work:
        rb 260
        align 16
file_offset:
        rb 16
        align 4
dirty:
        rb 1
        align 4
applied_w:
        rb 4
        align 4
applied_h:
        rb 4
        align 4
log_length:
        rb 4
        align 16
log_line:
        rb 128
        align 16
audio:
        rb 1920
end virtual
