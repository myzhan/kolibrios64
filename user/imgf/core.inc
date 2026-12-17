; Generated native x86-64 assembly.
imgf_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        cmp byte[rdi], 0
        je imgf_LBB0_2
        call load_image_file
imgf_LBB0_2:
        call paint
        push 15
        pop rbx
        push -1
        pop r15
imgf_LBB0_3:
        call picker_pid
        mov r13, rax
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 3
        mov rdi, rbx
        mov rdx, r15
        xor ecx, ecx
        mov r8, rax
        call native_call
        mov r12, rax
        mov r14d, 0
        test r12b, 1
        je imgf_LBB0_58
        call key_event
        cmp eax, 256
        setb cl
        test ax, ax
        sets dl
        or dl, cl
        jne imgf_LBB0_58
        mov ecx, eax
        shr ecx, 8
        mov edx, dword[edit_mode]
        test edx, edx
        je imgf_LBB0_38
        cmp ecx, 1
        jne imgf_LBB0_8
        and dword[edit_mode], 0
        jmp imgf_LBB0_57
imgf_LBB0_38:
        cmp ecx, 15
        je imgf_LBB0_52
        cmp ecx, 28
        je imgf_LBB0_56
        cmp ecx, 57
        je imgf_LBB0_56
        cmp ecx, 60
        je imgf_LBB0_48
        cmp ecx, 61
        je imgf_LBB0_50
        cmp ecx, 62
        je imgf_LBB0_51
        cmp ecx, 328
        je imgf_LBB0_53
        cmp ecx, 336
        je imgf_LBB0_55
        cmp ecx, 1
        je imgf_LBB0_47
        jmp imgf_LBB0_58
imgf_LBB0_8:
        cmp ecx, 28
        sete dil
        mov esi, dword[length]
        test esi, esi
        setne r8b
        and r8b, dil
        cmp r8b, 1
        jne imgf_LBB0_34
        cmp edx, 1
        jne imgf_LBB0_11
        lea rdi, [edit_path]
        call load_image_file
        jmp imgf_LBB0_21
imgf_LBB0_34:
        mov edx, esi
        test edx, edx
        setne sil
        cmp ecx, 14
        sete cl
        and cl, sil
        cmp cl, 1
        jne imgf_LBB0_36
        lea eax, [rdx - 1]
        mov dword[length], eax
        lea rcx, [edit_path]
        mov byte[rax + rcx], 0
        jmp imgf_LBB0_57
imgf_LBB0_56:
        call apply
        jmp imgf_LBB0_57
imgf_LBB0_11:
        cmp dword[area], 0
        je imgf_LBB0_21
        lea rdi, [imgf_L_str_30]
        call has_extension
        mov r15d, eax
        test eax, eax
        jne imgf_LBB0_15
        lea rdi, [imgf_L_str_31]
        call has_extension
        test eax, eax
        je imgf_LBB0_14
imgf_LBB0_15:
        lea rax, [imgf_L_str_33]
        mov qword[status], rax
        push 11
        pop rdi
        push 6
        pop rsi
        lea rdx, [edit_path]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgf_LBB0_21
        mov r14d, dword[area]
        shl r14, 2
        add r14, qword[arena]
        mov esi, dword[width]
        mov edx, dword[height]
        test r15d, r15d
        je imgf_LBB0_22
        mov rdi, r14
        call encode_png
        test eax, eax
        je imgf_LBB0_18
        jmp imgf_LBB0_32
imgf_LBB0_36:
        movzx ecx, al
        add ecx, -32
        cmp ecx, 95
        setb cl
        cmp edx, 4095
        setb sil
        and sil, cl
        push 1
        pop r14
        cmp sil, 1
        jne imgf_LBB0_58
        lea rcx, [rdx + 1]
        mov dword[length], ecx
        lea rcx, [edit_path]
        mov byte[rdx + rcx], al
        mov byte[rdx + rcx + 1], 0
        jmp imgf_LBB0_58
imgf_LBB0_50:
        call browse
        jmp imgf_LBB0_57
imgf_LBB0_53:
        mov eax, dword[selected]
        dec eax
        jmp imgf_LBB0_54
imgf_LBB0_51:
        and dword[length], 0
        mov dword[edit_mode], 1
        mov byte[edit_path], 0
        jmp imgf_LBB0_57
imgf_LBB0_55:
        mov eax, dword[selected]
        inc eax
imgf_LBB0_54:
        and eax, 15
        mov dword[selected], eax
        jmp imgf_LBB0_57
imgf_LBB0_48:
        cmp dword[area], 0
        push 1
        pop r14
        je imgf_LBB0_58
        and dword[length], 0
        mov dword[edit_mode], 2
        mov byte[edit_path], 0
        jmp imgf_LBB0_58
imgf_LBB0_52:
        xor eax, eax
        cmp dword[chain], 0
        sete al
        mov dword[chain], eax
imgf_LBB0_57:
        push 1
        pop r14
imgf_LBB0_58:
        test r12b, 2
        je imgf_LBB0_78
        call click_event
        test eax, eax
        js imgf_LBB0_78
        xor ecx, ecx
        cmp dword[edit_mode], 0
        jne imgf_LBB0_77
        movzx edx, ax
        lea esi, [rax - 524288]
        cmp esi, 1572863
        ja imgf_LBB0_74
        lea eax, [rdx - 8]
        cmp eax, 87
        ja imgf_LBB0_64
        call browse
        jmp imgf_LBB0_76
imgf_LBB0_74:
        add edx, -434
        cmp edx, 196
        setb sil
        lea edi, [rax - 2818048]
        cmp edi, 11534336
        setb dil
        and dil, sil
        cmp dil, 1
        jne imgf_LBB0_77
        shr eax, 16
        xor ecx, ecx
        cmp edx, 98
        setae cl
        add eax, -43
        xor edx, edx
        push 22
        pop rsi
        div esi
        lea eax, [rax + 8*rcx]
        mov dword[selected], eax
imgf_LBB0_76:
        push 1
        pop rcx
imgf_LBB0_77:
        or r14d, ecx
imgf_LBB0_78:
        test r13, r13
        je imgf_LBB0_81
        call imgf_picker
        test rax, rax
        je imgf_LBB0_81
        mov rdi, rax
        call load_image_file
        jmp imgf_LBB0_82
imgf_LBB0_81:
        test r14d, r14d
        je imgf_LBB0_3
imgf_LBB0_82:
        call paint
        jmp imgf_LBB0_3
imgf_LBB0_64:
        lea eax, [rdx - 102]
        cmp eax, 87
        ja imgf_LBB0_67
        cmp dword[area], 0
        push 1
        pop rcx
        je imgf_LBB0_77
        and dword[length], 0
        mov dword[edit_mode], 2
        mov byte[edit_path], 0
        jmp imgf_LBB0_77
imgf_LBB0_67:
        lea eax, [rdx - 196]
        cmp eax, 87
        ja imgf_LBB0_69
        call apply
        jmp imgf_LBB0_76
imgf_LBB0_69:
        lea eax, [rdx - 290]
        cmp eax, 87
        ja imgf_LBB0_72
        mov edx, dword[area]
        push 1
        pop rcx
        test rdx, rdx
        je imgf_LBB0_77
        mov rsi, qword[arena]
        lea rdi, [rsi + 4*rdx]
        shl rdx, 2
        call memcpy
        lea rax, [imgf_L_str_35]
        mov qword[status], rax
        jmp imgf_LBB0_76
imgf_LBB0_72:
        add edx, -400
        cmp edx, 199
        ja imgf_LBB0_77
        xor eax, eax
        cmp dword[chain], 0
        sete al
        mov dword[chain], eax
        jmp imgf_LBB0_76
imgf_LBB0_22:
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        and qword[rbp - 82], 0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 112], xmm0
        lea ebx, [rsi + 2*rsi]
        add ebx, 3
        and ebx, -4
        mov word[rbp - 128], 19778
        mov r15d, ebx
        imul r15d, edx
        mov qword[rbp - 56], rsi
        lea esi, [r15 + 54]
        lea rdi, [rbp - 126]
        mov qword[rbp - 48], rdx
        call put32
        lea rdi, [rbp - 118]
        push 54
        pop rsi
        call put32
        lea rdi, [rbp - 114]
        push 40
        pop rsi
        call put32
        lea rdi, [rbp - 110]
        mov rsi, qword[rbp - 56]
        call put32
        lea rdi, [rbp - 106]
        mov rsi, qword[rbp - 48]
        call put32
        mov byte[rbp - 102], 1
        mov byte[rbp - 100], 24
        lea rdi, [rbp - 94]
        mov esi, r15d
        call put32
        push 11
        pop rdi
        push 7
        pop rsi
        lea rdx, [rbp - 128]
        push 54
        pop rcx
        xor r8d, r8d
        call native_call
        mov rdx, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test rax, rax
        js imgf_LBB0_31
        lea eax, [rcx + 2*rcx]
        mov r15d, ebx
        mov eax, eax
        mov qword[rbp - 136], rax
        lea esi, [rdx - 1]
        imul esi, ecx
        lea rbx, [rcx + 2*rcx]
imgf_LBB0_24:
        dec edx
        js imgf_LBB0_25
        mov qword[rbp - 48], rdx
        mov dword[rbp - 60], esi
        mov eax, esi
        xor ecx, ecx
        lea rdi, [row_bytes]
imgf_LBB0_27:
        cmp rbx, rcx
        je imgf_LBB0_28
        mov edx, eax
        mov edx, dword[r14 + 4*rdx]
        mov esi, ecx
        mov byte[rsi + rdi], dl
        mov byte[rsi + rdi + 1], dh
        shr edx, 16
        mov byte[rsi + rdi + 2], dl
        add rcx, 3
        inc eax
        jmp imgf_LBB0_27
imgf_LBB0_28:
        mov rax, qword[rbp - 136]
imgf_LBB0_29:
        cmp rax, r15
        jae imgf_LBB0_30
        mov byte[rax + rdi], 0
        inc rax
        jmp imgf_LBB0_29
imgf_LBB0_30:
        mov rdx, rdi
        push 11
        pop rdi
        push 7
        pop rsi
        mov rcx, r15
        xor r8d, r8d
        call native_call
        mov esi, dword[rbp - 60]
        sub esi, dword[rbp - 56]
        test rax, rax
        mov rdx, qword[rbp - 48]
        jns imgf_LBB0_24
imgf_LBB0_31:
        push 15
        pop rbx
        jmp imgf_LBB0_32
imgf_LBB0_14:
        lea rax, [imgf_L_str_32]
        jmp imgf_LBB0_20
imgf_LBB0_25:
        push 15
        pop rbx
imgf_LBB0_18:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je imgf_LBB0_19
imgf_LBB0_32:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp imgf_LBB0_21
imgf_LBB0_19:
        lea rax, [imgf_L_str_34]
imgf_LBB0_20:
        mov qword[status], rax
imgf_LBB0_21:
        and dword[edit_mode], 0
        push 1
        pop r14
        push -1
        pop r15
        jmp imgf_LBB0_58
imgf_LBB0_47:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_image_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r14, rdi
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js imgf_LBB1_4
        mov ebx, r15d
        and ebx, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r13, rax
        lea rax, [imgf_L_str_1]
        mov qword[status], rax
        cmp r13, 54
        jl imgf_LBB1_3
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je imgf_LBB1_6
imgf_LBB1_3:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp imgf_LBB1_5
imgf_LBB1_4:
        lea rax, [imgf_L_str]
        mov qword[status], rax
imgf_LBB1_5:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
imgf_LBB1_6:
        lea rsi, [rbp - 160]
        push 54
        pop rdx
        mov edi, r15d
        call read_exact
        test eax, eax
        je imgf_LBB1_3
        cmp word[rbp - 160], -9985
        jne imgf_LBB1_11
        mov eax, dword[area]
        imul r12, rax, 12
        lea rcx, [rbp - 208]
        mov edi, r15d
        mov rsi, r13
        mov rdx, r12
        mov r8d, 2048
        mov r9d, 1048576
        call k64_jpeg_file
        test eax, eax
        jne imgf_LBB1_3
        lea rdi, [rbp - 208]
        mov eax, dword[rdi + 16]
        mov ecx, dword[rdi + 20]
        imul rcx, rax
        imul rsi, rcx, 12
        mov rdx, r12
        call k64_install_image
        test eax, eax
        jne imgf_LBB1_3
        mov eax, dword[rbp - 192]
        mov dword[width], eax
        mov edx, dword[rbp - 188]
        mov dword[height], edx
        imul edx, eax
        mov dword[area], edx
        mov rsi, qword[rbp - 208]
        mov qword[arena], rsi
        lea rdi, [rsi + 4*rdx]
        shl rdx, 2
        call memcpy
        mov rdi, r14
        call copy_path
        lea rax, [imgf_L_str_2]
        jmp imgf_LBB1_19
imgf_LBB1_11:
        mov eax, dword[rbp - 160]
        mov ecx, dword[rbp - 156]
        mov edx, eax
        xor edx, 1196314761
        xor ecx, 169478669
        or ecx, edx
        sete r8b
        jne imgf_LBB1_13
        mov edx, dword[rbp - 144]
        mov r12d, dword[rbp - 140]
        bswap edx
        bswap r12d
        jmp imgf_LBB1_15
imgf_LBB1_13:
        cmp ax, 19778
        jne imgf_LBB1_3
        mov edx, dword[rbp - 142]
        mov r12d, dword[rbp - 138]
imgf_LBB1_15:
        mov edi, r12d
        neg edi
        cmovs edi, r12d
        test r8b, r8b
        mov esi, edi
        cmovne esi, r12d
        mov eax, -2049
        lea ecx, [rdx + rax]
        cmp ecx, -2048
        jb imgf_LBB1_18
        add eax, esi
        cmp eax, -2048
        jb imgf_LBB1_18
        mov ecx, esi
        imul ecx, edx
        cmp ecx, 1048577
        jb imgf_LBB1_20
imgf_LBB1_18:
        lea rax, [imgf_L_str_3]
imgf_LBB1_19:
        mov qword[status], rax
        jmp imgf_LBB1_3
imgf_LBB1_20:
        mov byte[rbp - 44], r8b
        mov dword[rbp - 64], edi
        mov dword[rbp - 48], esi
        mov qword[rbp - 72], rdx
        mov eax, dword[area]
        cmp eax, ecx
        cmovbe eax, ecx
        lea eax, [rax + 2*rax]
        mov qword[rbp - 176], rcx
        mov qword[rbp - 80], rax
        lea edx, [rax + rcx]
        shl rdx, 2
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgf_LBB1_24
        mov qword[arena], rax
        mov ecx, dword[rbp - 80]
        lea rdx, [rax + 4*rcx]
        cmp byte[rbp - 44], 0
        mov qword[rbp - 80], rdx
        je imgf_LBB1_25
        mov edi, r15d
        mov rsi, r13
        mov rcx, qword[rbp - 72]
        mov r8d, r12d
        call decode_png
        test eax, eax
        jne imgf_LBB1_26
imgf_LBB1_23:
        mov rax, qword[rbp - 72]
        mov dword[width], eax
        mov eax, dword[rbp - 48]
        mov dword[height], eax
        mov rdx, qword[rbp - 176]
        mov dword[area], edx
        mov rdi, qword[arena]
        shl edx, 2
        mov r15, qword[rbp - 80]
        mov rsi, r15
        call memcpy
        mov edx, dword[area]
        shl rdx, 2
        mov rdi, qword[arena]
        add rdi, rdx
        mov rsi, r15
        call memcpy
        mov rdi, r14
        call copy_path
        lea rax, [imgf_L_str_2]
        mov qword[status], rax
        jmp imgf_LBB1_26
imgf_LBB1_24:
        lea rax, [imgf_L_str_4]
        jmp imgf_LBB1_19
imgf_LBB1_25:
        mov edx, dword[rbp - 146]
        cmp rdx, 40
        jae imgf_LBB1_27
imgf_LBB1_26:
        imul edx, dword[area], 3
        shl rdx, 2
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp imgf_LBB1_3
imgf_LBB1_27:
        mov r12d, dword[rbp - 150]
        lea rax, [rdx + 14]
        cmp rax, r12
        ja imgf_LBB1_26
        cmp word[rbp - 134], 1
        jne imgf_LBB1_26
        cmp dword[rbp - 130], 0
        jne imgf_LBB1_26
        movzx esi, word[rbp - 132]
        movzx edi, si
        mov ecx, dword[rbp - 138]
        mov dword[rbp - 92], ecx
        mov ecx, edi
        and ecx, -17
        mov dword[rbp - 44], edi
        mov edi, edi
        cmp ecx, 8
        je imgf_LBB1_33
        cmp dword[rbp - 44], 32
        ja imgf_LBB1_26
        mov rcx, 4294967314
        bt rcx, rdi
        jae imgf_LBB1_26
imgf_LBB1_33:
        mov rcx, qword[rbp - 72]
        mov r8d, ecx
        imul r8d, dword[rbp - 44]
        add r8d, 31
        shr r8d, 3
        and r8d, 67108860
        mov ecx, dword[rbp - 64]
        mov qword[rbp - 168], r8
        imul rcx, r8
        add rcx, r12
        cmp rcx, r13
        ja imgf_LBB1_26
        mov qword[rbp - 64], 0
        cmp si, 8
        mov word[rbp - 50], si
        mov qword[rbp - 104], rdi
        ja imgf_LBB1_39
        mov edi, dword[rbp - 114]
        push 1
        pop rsi
        mov ecx, dword[rbp - 44]
        shl esi, cl
        test edi, edi
        cmove edi, esi
        mov qword[rbp - 64], rdi
        cmp edi, esi
        ja imgf_LBB1_26
        mov rcx, qword[rbp - 64]
        lea r13d, [4*rcx]
        add rax, r13
        cmp rax, r12
        ja imgf_LBB1_26
        add edx, 14
        push 7
        pop rdi
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgf_LBB1_26
        lea rsi, [palette]
        mov edi, r15d
        mov edx, r13d
        call read_exact
        test eax, eax
        je imgf_LBB1_26
imgf_LBB1_39:
        push 7
        pop rdi
        mov rsi, rbx
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgf_LBB1_26
        push -1
        pop rax
        mov ecx, dword[rbp - 44]
        shl eax, cl
        not eax
        mov dword[rbp - 96], eax
        mov r13d, ecx
        shr r13d, 3
        mov r12d, dword[rbp - 72]
        mov r10d, dword[rbp - 48]
        xor eax, eax
imgf_LBB1_41:
        mov qword[rbp - 88], rax
        cmp eax, r10d
        je imgf_LBB1_23
        mov edi, r15d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 168]
        call read_exact
        movzx r11d, word[rbp - 50]
        test eax, eax
        mov r10d, dword[rbp - 48]
        je imgf_LBB1_51
        mov rcx, qword[rbp - 88]
        mov eax, ecx
        not eax
        add eax, r10d
        cmp dword[rbp - 92], 0
        cmovle eax, ecx
        imul eax, dword[rbp - 72]
        mov rcx, qword[rbp - 80]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        lea rsi, [row_bytes+2]
        xor edi, edi
        mov r9, qword[rbp - 104]
imgf_LBB1_44:
        cmp r12, rdi
        je imgf_LBB1_50
        cmp r11w, 24
        jb imgf_LBB1_47
        movzx r8d, word[rsi - 2]
        movzx ecx, byte[rsi]
        shl ecx, 16
        or ecx, r8d
        jmp imgf_LBB1_49
imgf_LBB1_47:
        mov r9d, edx
        and r9d, 7
        add r9d, dword[rbp - 44]
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 96]
        cmp r8d, dword[rbp - 64]
        jae imgf_LBB1_51
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
        mov r9, qword[rbp - 104]
imgf_LBB1_49:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add rsi, r13
        add rdx, r9
        jmp imgf_LBB1_44
imgf_LBB1_50:
        mov rax, qword[rbp - 88]
        inc eax
        jmp imgf_LBB1_41
imgf_LBB1_51:
        cmp dword[rbp - 88], r10d
        jae imgf_LBB1_23
        jmp imgf_LBB1_26
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 320
        mov r8d, 1582386
        call imgf_box
        push 8
        pop rbx
        push 42
        pop rsi
        mov edi, ebx
        mov edx, 416
        mov ecx, 236
        mov r8d, 989474
        call imgf_box
        lea rsi, [imgf_L_str_5]
        mov edi, ebx
        call button
        lea rsi, [imgf_L_str_6]
        push 102
        pop rdi
        call button
        lea rsi, [imgf_L_str_7]
        mov edi, 196
        call button
        lea rsi, [imgf_L_str_8]
        mov edi, 290
        call button
        cmp dword[chain], 0
        mov eax, 11397364
        mov r8d, 2505548
        cmove r8d, eax
        push 13
        pop rsi
        push 14
        pop rcx
        mov edi, 400
        mov edx, ecx
        call imgf_box
        lea rcx, [imgf_L_str_9]
        push 12
        pop rsi
        mov edi, 421
        mov edx, 15330802
        call imgf_text
        mov edi, dword[area]
        test rdi, rdi
        je imgf_LBB2_1
        mov r8d, dword[width]
        mov r9d, dword[height]
        cmp r8d, 417
        setae al
        cmp r9d, 237
        setae cl
        or cl, al
        cmp cl, 1
        jne imgf_LBB2_10
        imul ecx, r8d, 236
        imul esi, r9d, 416
        cmp ecx, esi
        jbe imgf_LBB2_9
        mov eax, esi
        xor edx, edx
        div r8d
        cmp r8d, esi
        push 1
        pop rcx
        cmovbe ecx, eax
        mov edx, 416
        jmp imgf_LBB2_11
imgf_LBB2_1:
        lea rcx, [imgf_L_str_13]
        push 106
        pop rdi
        mov esi, 143
        mov edx, 11397364
        call imgf_text
imgf_LBB2_2:
        lea r13, [effects]
        xor ebx, ebx
        push 19
        pop r14
imgf_LBB2_3:
        cmp rbx, 16
        je imgf_LBB2_4
        mov eax, ebx
        shr eax, 3
        imul r15d, eax, 98
        lea edi, [r15 + 434]
        mov eax, ebx
        and eax, 7
        imul r12d, eax, 22
        lea esi, [r12 + 43]
        mov eax, dword[selected]
        cmp rbx, rax
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        push 95
        pop rdx
        mov ecx, r14d
        call imgf_box
        add r15d, 437
        add r12d, 44
        mov rcx, qword[r13]
        mov edi, r15d
        mov esi, r12d
        mov edx, 15330802
        call imgf_text
        inc rbx
        add r13, 8
        jmp imgf_LBB2_3
imgf_LBB2_4:
        mov eax, dword[edit_mode]
        test eax, eax
        je imgf_LBB2_18
        cmp eax, 1
        lea rax, [imgf_L_str_10]
        lea rcx, [imgf_L_str_11]
        cmove rcx, rax
        push 8
        pop rdi
        mov esi, 281
        mov edx, 11397364
        call imgf_text
        lea rdi, [edit_path]
        push 66
        pop rsi
        call path_tail
        push 97
        pop rdi
        mov esi, 281
        mov edx, 15330802
        mov rcx, rax
        call imgf_text
        lea rcx, [imgf_L_str_12]
        jmp imgf_LBB2_19
imgf_LBB2_18:
        lea rdi, [filename]
        push 77
        pop rsi
        call path_tail
        push 8
        pop rdi
        mov esi, 281
        mov edx, 15330802
        mov rcx, rax
        call imgf_text
        mov rcx, qword[status]
        test rcx, rcx
        je imgf_LBB2_20
imgf_LBB2_19:
        push 8
        pop rdi
        mov esi, 301
        mov edx, 11397364
        call imgf_text
imgf_LBB2_20:
        mov edi, 640
        mov esi, 320
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
imgf_LBB2_10:
        mov ax, 416
        xor edx, edx
        div r8w
        movzx edx, ax
        mov al, -20
        movzx eax, al
        div r9b
        movzx ecx, al
        cmp edx, ecx
        cmovb ecx, edx
        mov edx, ecx
        imul edx, r8d
        imul ecx, r9d
        jmp imgf_LBB2_11
imgf_LBB2_9:
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp r9d, ecx
        push 1
        pop rdx
        cmovbe edx, eax
        mov ecx, 236
imgf_LBB2_11:
        mov eax, 416
        sub eax, edx
        mov ebx, 236
        sub ebx, ecx
        shr ebx, 1
        shl rdi, 2
        add rdi, qword[arena]
        mov esi, ecx
        mov r10d, edx
        shr eax, 1
        lea rcx, [frame]
        lea r11, [rcx + 4*rax]
        add r11, 32
        imul ebx, ebx, 640
        add ebx, 26880
        xor r14d, r14d
imgf_LBB2_12:
        cmp r14, rsi
        je imgf_LBB2_2
        mov eax, ebx
        lea r15, [r11 + 4*rax]
        mov eax, r9d
        imul eax, r14d
        xor ecx, ecx
        xor edx, edx
        div esi
        imul eax, r8d
        lea r12, [rdi + 4*rax]
        xor r13d, r13d
imgf_LBB2_14:
        cmp r10, r13
        je imgf_LBB2_15
        mov eax, ecx
        xor edx, edx
        div r10d
        mov eax, dword[r12 + 4*rax]
        mov dword[r15 + 4*r13], eax
        inc r13
        add ecx, r8d
        jmp imgf_LBB2_14
imgf_LBB2_15:
        inc r14
        add ebx, 640
        jmp imgf_LBB2_12
read_exact:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        push 5
        pop r12
imgf_LBB3_1:
        test ebx, ebx
        je imgf_LBB3_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovb ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg imgf_LBB3_1
        jmp imgf_LBB3_4
imgf_LBB3_2:
        push 1
        pop rax
        mov r13d, eax
imgf_LBB3_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy_path:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [filename]
imgf_LBB4_1:
        cmp rax, 4095
        je imgf_LBB4_4
        mov dl, byte[rdi + rax]
        test dl, dl
        je imgf_LBB4_4
        mov byte[rax + rcx], dl
        inc rax
        jmp imgf_LBB4_1
imgf_LBB4_4:
        mov byte[rax + rcx], 0
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14d, edi
        push 8
        pop rsi
        push 88
        pop rdx
        push 24
        pop rcx
        mov r8d, 2505548
        call imgf_box
        add r14d, 6
        push 12
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp imgf_text
path_tail:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor edx, edx
        push -1
        pop rcx
imgf_LBB6_1:
        mov edi, edx
        inc edx
        inc ecx
        cmp byte[rax + rdi], 0
        jne imgf_LBB6_1
        xor edx, edx
        sub ecx, esi
        cmovb ecx, edx
        add rax, rcx
        pop rbp
        ret
browse:
        push rbp
        mov rbp, rsp
        call open_file_dialog
        test eax, eax
        jns imgf_LBB7_2
        mov dword[edit_mode], 1
        and dword[length], 0
        mov byte[edit_path], 0
imgf_LBB7_2:
        pop rbp
        ret
        align 8
imgf_LCPI8_0:
        dq 0x3fe0000000000000
imgf_LCPI8_2:
        dq 0x3fb0000000000000
imgf_LCPI8_3:
        dq 0x3fb921fb54442d18
imgf_LCPI8_4:
        dq 0x400921fb54442d18
imgf_LCPI8_5:
        dq 0xc01921fb54442d18
imgf_LCPI8_6:
        dq 0x3ff921fb54442d1a
imgf_LCPI8_7:
        dq 0x4012d97c7f3321d2
imgf_LCPI8_8:
        dq 0x3ff0000000000000
imgf_LCPI8_9:
        dq 0x3ff8000000000000
        align 8
imgf_LCPI8_1:
        dq 0x3fd999999999999a
        dq 0xbfd999999999999a
apply:
        mov eax, dword[area]
        test rax, rax
        je imgf_LBB8_50
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov rsi, qword[arena]
        lea rcx, [rsi + 4*rax]
        xor edx, edx
        cmp dword[chain], edx
        mov qword[rbp - 176], rax
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 168], rcx
        cmovne rsi, rcx
        movsxd rdi, dword[width]
        mov r8d, dword[height]
        mov r12d, dword[selected]
        xor eax, eax
        cmp r12d, 13
        sete al
        mov ecx, dword[sequence]
        inc ecx
        mov dword[rbp - 76], ecx
        mov dword[sequence], ecx
        cvtsi2sd xmm0, edi
        movsd xmm1, qword[imgf_LCPI8_0]
        movapd xmm2, xmm0
        mulsd xmm2, xmm1
        movsd qword[rbp - 136], xmm2
        cvtsi2sd xmm2, r8d
        mulsd xmm2, xmm1
        movsd qword[rbp - 128], xmm2
        lea rcx, [imgf_LCPI8_1]
        movsd xmm1, qword[rcx + 8*rax]
        movsd qword[rbp - 200], xmm1
        mulsd xmm0, qword[imgf_LCPI8_2]
        movsd qword[rbp - 208], xmm0
        test edi, edi
        mov eax, 0
        cmovg eax, edi
        mov qword[rbp - 256], rax
        test r8d, r8d
        mov eax, 0
        cmovg eax, r8d
        mov qword[rbp - 192], rax
        lea r9d, [rdi - 1]
        mov qword[rbp - 72], r8
        lea eax, [r8 - 1]
        imul eax, edi
        mov qword[rbp - 64], rdi
        shl rdi, 2
        mov qword[rbp - 184], rdi
        movsd xmm5, qword[imgf_LCPI8_8]
        mov qword[rbp - 56], rsi
        mov qword[rbp - 152], rsi
        mov qword[rbp - 160], rdx
        mov qword[rbp - 144], rdx
        xor edx, edx
imgf_LBB8_2:
        cmp rdx, qword[rbp - 192]
        je imgf_LBB8_49
        mov dword[rbp - 92], eax
        cdqe
        mov rcx, qword[rbp - 56]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 240], rax
        mov ecx, edx
        cvtsi2sd xmm1, edx
        addsd xmm1, qword[imgf_LCPI8_0]
        movsd xmm0, qword[rbp - 128]
        subsd xmm1, xmm0
        divsd xmm1, xmm0
        movsd qword[rbp - 112], xmm1
        mulsd xmm1, xmm1
        movsd qword[rbp - 248], xmm1
        mov eax, edx
        and eax, 63
        cvtsi2sd xmm0, eax
        mulsd xmm0, qword[imgf_LCPI8_3]
        movsd xmm1, qword[imgf_LCPI8_4]
        subsd xmm1, xmm0
        movsd xmm2, qword[imgf_LCPI8_6]
        cmpnltsd xmm2, xmm0
        movapd xmm3, xmm2
        andpd xmm2, xmm0
        movsd xmm4, qword[imgf_LCPI8_7]
        cmpltsd xmm4, xmm0
        addsd xmm0, qword[imgf_LCPI8_5]
        inc rdx
        mov qword[rbp - 120], rdx
        andnpd xmm3, xmm1
        orpd xmm2, xmm3
        movapd xmm1, xmm4
        andnpd xmm1, xmm2
        andpd xmm4, xmm0
        orpd xmm4, xmm1
        movapd dqword[rbp - 272], xmm4
        mov qword[rbp - 88], rcx
        lea eax, [rcx - 1]
        mov dword[rbp - 100], eax
        mov dword[rbp - 96], r9d
        mov r14d, r9d
        xor ebx, ebx
imgf_LBB8_4:
        cmp qword[rbp - 256], rbx
        je imgf_LBB8_48
        mov rax, qword[rbp - 152]
        mov r13d, dword[rax + 4*rbx]
        lea eax, [r12 - 12]
        cmp eax, 3
        jb imgf_LBB8_19
        cmp r12d, 15
        mov dword[rbp - 44], r14d
        je imgf_LBB8_25
        cmp r12d, 1
        je imgf_LBB8_22
        mov r15d, r13d
        shr r15d, 16
        mov r14d, r13d
        shr r14d, 8
        mov r8d, r14d
        mov eax, 255
        and r8d, eax
        mov ecx, r13d
        and ecx, eax
        cmp r12d, 2
        je imgf_LBB8_37
        cmp r12d, 3
        je imgf_LBB8_26
        cmp r12d, 4
        je imgf_LBB8_38
        cmp r12d, 5
        je imgf_LBB8_30
        cmp r12d, 6
        mov r14d, dword[rbp - 44]
        je imgf_LBB8_34
        cmp r12d, 7
        je imgf_LBB8_33
        cmp r12d, 8
        je imgf_LBB8_23
        cmp r12d, 9
        movsd xmm5, qword[imgf_LCPI8_8]
        je imgf_LBB8_29
        cmp r12d, 10
        je imgf_LBB8_27
        cmp r12d, 11
        jne imgf_LBB8_32
        movapd xmm0, dqword[rbp - 272]
        call sine
        mulsd xmm0, qword[rbp - 208]
        cvttsd2si ecx, xmm0
        add ecx, ebx
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov r8, qword[rbp - 88]
        jmp imgf_LBB8_42
imgf_LBB8_19:
        cvtsi2sd xmm1, ebx
        addsd xmm1, qword[imgf_LCPI8_0]
        movsd xmm0, qword[rbp - 136]
        subsd xmm1, xmm0
        divsd xmm1, xmm0
        movapd xmm2, xmm1
        mulsd xmm2, xmm1
        addsd xmm2, qword[rbp - 248]
        ucomisd xmm2, xmm5
        jae imgf_LBB8_44
        movapd xmm0, xmm5
        subsd xmm0, xmm2
        cmp r12d, 12
        jne imgf_LBB8_40
        mulsd xmm0, qword[imgf_LCPI8_9]
        movsd qword[rbp - 216], xmm0
        movsd qword[rbp - 224], xmm1
        call sine
        movsd qword[rbp - 232], xmm0
        movsd xmm0, qword[imgf_LCPI8_6]
        subsd xmm0, qword[rbp - 216]
        call sine
        movsd xmm5, qword[imgf_LCPI8_8]
        movsd xmm4, qword[rbp - 224]
        movapd xmm3, xmm4
        mulsd xmm3, xmm0
        movsd xmm2, qword[rbp - 112]
        movapd xmm1, xmm2
        movsd xmm6, qword[rbp - 232]
        mulsd xmm1, xmm6
        subsd xmm3, xmm1
        mulsd xmm4, xmm6
        mulsd xmm0, xmm2
        addsd xmm0, xmm4
        jmp imgf_LBB8_41
imgf_LBB8_22:
        xor r13d, 16777215
        jmp imgf_LBB8_44
imgf_LBB8_23:
        movsxd rax, r14d
        mov rcx, qword[rbp - 56]
        mov r13d, dword[rcx + 4*rax]
        jmp imgf_LBB8_24
imgf_LBB8_25:
        lea ecx, [rbx + 1]
        mov r15, qword[rbp - 56]
        mov rdi, r15
        mov r13, qword[rbp - 64]
        mov esi, r13d
        mov rdx, qword[rbp - 72]
        mov r8, qword[rbp - 120]
        call sample
        mov edi, eax
        call intensity
        mov r14d, eax
        lea ecx, [rbx - 1]
        mov rdi, r15
        mov esi, r13d
        mov rdx, qword[rbp - 72]
        mov r8d, dword[rbp - 100]
        call sample
        mov edi, eax
        call intensity
        sub r14d, eax
        sub r14d, -128
        mov edi, r14d
        mov esi, r14d
        mov edx, r14d
        mov r14d, dword[rbp - 44]
        jmp imgf_LBB8_28
imgf_LBB8_26:
        mov edi, r8d
        mov esi, ecx
        mov edx, r15d
        jmp imgf_LBB8_39
imgf_LBB8_27:
        mov eax, dword[rbp - 76]
        imul eax, eax, 1664525
        add eax, 1013904223
        mov dword[rbp - 76], eax
        shr eax, 27
        lea edi, [r15 + rax]
        add edi, -16
        lea esi, [r8 + rax]
        add esi, -16
        lea edx, [rcx + rax]
        add edx, -16
imgf_LBB8_28:
        call rgb
        jmp imgf_LBB8_43
imgf_LBB8_29:
        mov rax, qword[rbp - 240]
        mov r13d, dword[rax + 4*rbx]
        jmp imgf_LBB8_44
imgf_LBB8_30:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov ecx, ebx
        mov r8, qword[rbp - 88]
        call edge_value
        cmp eax, 55
        jbe imgf_LBB8_45
        xor r13d, r13d
        jmp imgf_LBB8_46
imgf_LBB8_32:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov ecx, ebx
        mov r8, qword[rbp - 88]
        call edge_value
        jmp imgf_LBB8_35
imgf_LBB8_33:
        imul edx, r15d, 393
        imul esi, r8d, 769
        imul eax, ecx, 189
        add eax, edx
        add eax, esi
        mov r9d, 500
        add eax, r9d
        xor edx, edx
        mov r10d, 1000
        div r10d
        mov edi, eax
        imul edx, r15d, 349
        imul esi, r8d, 686
        imul eax, ecx, 168
        add eax, edx
        add eax, esi
        add eax, r9d
        xor edx, edx
        div r10d
        mov esi, eax
        imul edx, r15d, 272
        imul r8d, r8d, 534
        imul eax, ecx, 131
        add eax, edx
        add eax, r8d
        add eax, r9d
        xor edx, edx
        div r10d
        jmp imgf_LBB8_36
imgf_LBB8_34:
        mov edi, r13d
        call intensity
imgf_LBB8_35:
        mov edi, eax
        mov esi, eax
imgf_LBB8_36:
        mov edx, eax
        call rgb
        mov r13d, eax
imgf_LBB8_24:
        movsd xmm5, qword[imgf_LCPI8_8]
        jmp imgf_LBB8_44
imgf_LBB8_37:
        mov edi, 255
        sub edi, r15d
        cmp r13d, 8388608
        cmovb edi, r15d
        mov esi, r8d
        xor esi, eax
        mov r9d, 128
        cmp r8d, r9d
        cmovb esi, r8d
        mov edx, ecx
        xor edx, eax
        cmp ecx, r9d
        cmovb edx, ecx
        jmp imgf_LBB8_39
imgf_LBB8_38:
        cmp r15d, r8d
        mov eax, r8d
        cmova eax, r15d
        cmp ecx, eax
        cmova eax, ecx
        mov edx, 0
        cmovb ecx, edx
        cmp r15d, eax
        cmovne r15d, edx
        cmp r8d, eax
        cmovne r8d, edx
        mov edi, r15d
        mov esi, r8d
        mov edx, ecx
imgf_LBB8_39:
        call rgb
        movsd xmm5, qword[imgf_LCPI8_8]
        mov r13d, eax
        jmp imgf_LBB8_47
imgf_LBB8_40:
        mulsd xmm0, qword[rbp - 200]
        addsd xmm0, xmm5
        mulsd xmm1, xmm0
        mulsd xmm0, qword[rbp - 112]
        movapd xmm3, xmm1
imgf_LBB8_41:
        addsd xmm3, xmm5
        mulsd xmm3, qword[rbp - 136]
        cvttsd2si ecx, xmm3
        addsd xmm0, xmm5
        mulsd xmm0, qword[rbp - 128]
        cvttsd2si r8d, xmm0
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
imgf_LBB8_42:
        call sample
imgf_LBB8_43:
        movsd xmm5, qword[imgf_LCPI8_8]
        mov r13d, eax
        jmp imgf_LBB8_44
imgf_LBB8_45:
        mov eax, 224
        and r15d, eax
        or r15d, 16
        and r14d, eax
        or r14d, 16
        and r13d, eax
        or r13d, 16
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        call rgb
        mov r13d, eax
imgf_LBB8_46:
        movsd xmm5, qword[imgf_LCPI8_8]
imgf_LBB8_47:
        mov r14d, dword[rbp - 44]
imgf_LBB8_44:
        mov rax, qword[rbp - 144]
        mov dword[rax + 4*rbx], r13d
        inc rbx
        dec r14d
        jmp imgf_LBB8_4
imgf_LBB8_48:
        mov rax, qword[rbp - 64]
        mov r9d, dword[rbp - 96]
        add r9d, eax
        mov ecx, dword[rbp - 92]
        sub ecx, eax
        mov eax, ecx
        mov rcx, qword[rbp - 184]
        add qword[rbp - 144], rcx
        add qword[rbp - 152], rcx
        mov rdx, qword[rbp - 120]
        jmp imgf_LBB8_2
imgf_LBB8_49:
        mov rdx, qword[rbp - 176]
        shl rdx, 2
        mov rdi, qword[rbp - 168]
        mov rsi, qword[rbp - 160]
        call memcpy
        mov eax, dword[selected]
        lea rcx, [effects]
        mov rax, qword[rcx + 8*rax]
        mov qword[status], rax
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
imgf_LBB8_50:
        ret
has_extension:
        push rbp
        mov rbp, rsp
        push -5
        pop rdx
        lea rcx, [edit_path]
imgf_LBB9_1:
        lea eax, [rdx + 5]
        inc edx
        cmp byte[rax + rcx], 0
        jne imgf_LBB9_1
        xor eax, eax
        mov esi, edx
        add esi, 4
        jb imgf_LBB9_7
        mov eax, edx
        xor esi, esi
imgf_LBB9_4:
        mov rdx, rsi
        cmp rsi, 4
        je imgf_LBB9_6
        lea rsi, [rax + rdx]
        mov r8b, byte[rcx + rsi]
        or r8b, 32
        lea rsi, [rdx + 1]
        cmp r8b, byte[rdi + rdx]
        je imgf_LBB9_4
imgf_LBB9_6:
        xor eax, eax
        cmp rdx, 4
        setae al
imgf_LBB9_7:
        pop rbp
        ret
put32:
        push rbp
        mov rbp, rsp
        xor eax, eax
imgf_LBB10_1:
        cmp rax, 4
        je imgf_LBB10_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp imgf_LBB10_1
imgf_LBB10_2:
        pop rbp
        ret
edge_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 72], r8
        lea r9d, [rcx - 1]
        mov dword[rbp - 44], r9d
        mov rbx, rcx
        mov qword[rbp - 96], rcx
        lea r13d, [r8 - 1]
        mov r12, rdi
        mov r15d, esi
        mov r14d, edx
        mov ecx, r9d
        mov r8d, r13d
        mov dword[rbp - 64], r13d
        call sample
        mov edi, eax
        call intensity
        mov qword[rbp - 88], rax
        lea ecx, [rbx + 1]
        mov dword[rbp - 56], ecx
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov r8d, r13d
        call sample
        mov edi, eax
        call intensity
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 72]
        lea ebx, [rax + 1]
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, dword[rbp - 44]
        mov r8d, ebx
        mov dword[rbp - 60], ebx
        call sample
        mov edi, eax
        call intensity
        mov qword[rbp - 80], rax
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov r13d, dword[rbp - 56]
        mov ecx, r13d
        mov r8d, ebx
        call sample
        mov edi, eax
        call intensity
        mov dword[rbp - 52], eax
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, r13d
        mov rbx, qword[rbp - 72]
        mov r8d, ebx
        call sample
        mov edi, eax
        call intensity
        mov r13d, eax
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, dword[rbp - 44]
        mov r8d, ebx
        call sample
        mov edi, eax
        call intensity
        sub r13d, eax
        mov rdx, qword[rbp - 88]
        mov rax, qword[rbp - 80]
        add eax, edx
        mov esi, dword[rbp - 48]
        mov ecx, esi
        sub ecx, eax
        add ecx, dword[rbp - 52]
        lea eax, [rcx + 2*r13]
        mov dword[rbp - 44], eax
        add esi, edx
        mov dword[rbp - 48], esi
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov rbx, qword[rbp - 96]
        mov ecx, ebx
        mov r8d, dword[rbp - 60]
        call sample
        mov edi, eax
        call intensity
        mov r13d, eax
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, dword[rbp - 64]
        call sample
        mov edi, eax
        call intensity
        sub r13d, eax
        mov rax, qword[rbp - 80]
        sub eax, dword[rbp - 48]
        add eax, dword[rbp - 52]
        lea ecx, [rax + 2*r13]
        mov eax, dword[rbp - 44]
        mov edx, eax
        neg edx
        cmovs edx, eax
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        add eax, edx
        shr eax, 2
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rgb:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovle edi, eax
        mov ecx, 255
        cmp edi, ecx
        cmovge edi, ecx
        shl edi, 16
        test esi, esi
        cmovle esi, eax
        cmp esi, ecx
        cmovge esi, ecx
        shl esi, 8
        or esi, edi
        test edx, edx
        cmovg eax, edx
        cmp eax, ecx
        cmovge eax, ecx
        or eax, esi
        pop rbp
        ret
intensity:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shr eax, 16
        imul eax, eax, 77
        mov ecx, edi
        shr ecx, 8
        mov edx, 255
        and ecx, edx
        imul ecx, ecx, 150
        and edi, edx
        imul edx, edi, 29
        add edx, eax
        lea eax, [rcx + rdx]
        add eax, 128
        shr eax, 8
        pop rbp
        ret
sample:
        push rbp
        mov rbp, rsp
        dec edx
        cmp r8d, edx
        cmovl edx, r8d
        xor eax, eax
        test r8d, r8d
        cmovs edx, eax
        imul edx, esi
        dec esi
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, eax
        add esi, edx
        movsxd rax, esi
        mov eax, dword[rdi + 4*rax]
        pop rbp
        ret
        align 8
imgf_LCPI15_0:
        dq 0xc0b3b00000000000
imgf_LCPI15_1:
        dq 0x3f81111111111111
imgf_LCPI15_2:
        dq 0x3fc5555555555555
imgf_LCPI15_3:
        dq 0x3ff0000000000000
sine:
        push rbp
        mov rbp, rsp
        movapd xmm1, xmm0
        mulsd xmm1, xmm0
        movapd xmm2, xmm1
        divsd xmm2, qword[imgf_LCPI15_0]
        addsd xmm2, qword[imgf_LCPI15_1]
        mulsd xmm2, xmm1
        movsd xmm3, qword[imgf_LCPI15_2]
        subsd xmm3, xmm2
        mulsd xmm3, xmm1
        movsd xmm1, qword[imgf_LCPI15_3]
        subsd xmm1, xmm3
        mulsd xmm0, xmm1
        pop rbp
        ret
imgf_L_str:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,46,0
imgf_L_str_1:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,100,97,109,97,103,101,100,32,105,109,97,103,101,46,0
imgf_L_str_2:
        db 73,109,97,103,101,32,108,111,97,100,101,100,46,0
imgf_L_str_3:
        db 73,109,97,103,101,32,101,120,99,101,101,100,115,32,50,48,52,56,32,112,105,120,101,108,115,32,112,101,114,32,115,105,100,101,32,111,114,32,111,110,101,32,109,101,103,97,112,105,120,101,108,46,0
imgf_L_str_4:
        db 78,111,116,32,101,110,111,117,103,104,32,105,109,97,103,101,32,109,101,109,111,114,121,46,0
imgf_L_str_5:
        db 79,112,101,110,32,70,51,0
imgf_L_str_6:
        db 83,97,118,101,32,70,50,0
imgf_L_str_7:
        db 70,105,108,116,101,114,0
imgf_L_str_8:
        db 82,101,115,101,116,0
imgf_L_str_9:
        db 82,101,115,101,116,32,98,101,102,111,114,101,32,102,105,108,116,101,114,105,110,103,0
        align 16
effects:
        dq imgf_L_str_14
        dq imgf_L_str_15
        dq imgf_L_str_16
        dq imgf_L_str_17
        dq imgf_L_str_18
        dq imgf_L_str_19
        dq imgf_L_str_20
        dq imgf_L_str_21
        dq imgf_L_str_22
        dq imgf_L_str_23
        dq imgf_L_str_24
        dq imgf_L_str_25
        dq imgf_L_str_26
        dq imgf_L_str_27
        dq imgf_L_str_28
        dq imgf_L_str_29
imgf_L_str_10:
        db 79,112,101,110,32,112,97,116,104,58,0
imgf_L_str_11:
        db 83,97,118,101,32,112,97,116,104,58,0
imgf_L_str_12:
        db 69,110,116,101,114,32,116,111,32,99,111,110,102,105,114,109,46,32,69,115,99,32,116,111,32,99,97,110,99,101,108,46,0
imgf_L_str_13:
        db 79,112,101,110,32,97,32,66,77,80,32,111,114,32,80,78,71,32,105,109,97,103,101,46,0
imgf_L_str_14:
        db 69,100,103,101,32,100,101,116,101,99,116,0
imgf_L_str_15:
        db 73,110,118,101,114,116,0
imgf_L_str_16:
        db 83,111,108,97,114,105,122,101,0
imgf_L_str_17:
        db 82,111,116,97,116,101,32,82,71,66,0
imgf_L_str_18:
        db 77,97,120,32,82,71,66,0
imgf_L_str_19:
        db 67,111,109,105,99,115,0
imgf_L_str_20:
        db 71,114,97,121,115,99,97,108,101,0
imgf_L_str_21:
        db 83,101,112,105,97,0
imgf_L_str_22:
        db 77,105,114,114,111,114,0
imgf_L_str_23:
        db 82,101,102,108,101,99,116,105,111,110,0
imgf_L_str_24:
        db 78,111,105,115,101,0
imgf_L_str_25:
        db 87,97,118,101,0
imgf_L_str_26:
        db 83,119,105,114,108,0
imgf_L_str_27:
        db 70,105,115,104,32,101,121,101,0
imgf_L_str_28:
        db 73,110,118,32,102,105,115,104,32,101,121,101,0
imgf_L_str_29:
        db 69,109,98,111,115,115,0
imgf_L_str_30:
        db 46,112,110,103,0
imgf_L_str_31:
        db 46,98,109,112,0
imgf_L_str_32:
        db 67,104,111,111,115,101,32,97,32,46,98,109,112,32,111,114,32,46,112,110,103,32,111,117,116,112,117,116,32,112,97,116,104,46,0
imgf_L_str_33:
        db 67,97,110,110,111,116,32,115,97,118,101,32,105,109,97,103,101,46,0
imgf_L_str_34:
        db 73,109,97,103,101,32,115,97,118,101,100,46,0
imgf_L_str_35:
        db 79,114,105,103,105,110,97,108,32,105,109,97,103,101,32,114,101,115,116,111,114,101,100,46,0
virtual at imgf_bss
        align 8
status:
        rb 8
        align 4
area:
        rb 4
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 8
arena:
        rb 8
        align 16
filename:
        rb 4096
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 8192
        align 4
chain:
        rb 4
        align 4
selected:
        rb 4
        align 4
edit_mode:
        rb 4
        align 16
edit_path:
        rb 4096
        align 4
length:
        rb 4
        align 4
sequence:
        rb 4
end virtual
