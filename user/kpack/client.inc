; Generated native x86-64 assembly.
kpack_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15, rsi
        mov rsi, rdi
        test edx, edx
        lea rax, [pack_file]
        lea rbx, [unpack_file]
        cmove rbx, rax
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_client_LBB0_1
        mov r14, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r12, rax
        dec rax
        lea r13, [kp_client_L_str_2]
        cmp rax, 268435455
        ja kp_client_LBB0_6
        push 7
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_client_LBB0_4
kp_client_LBB0_6:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
kp_client_LBB0_18:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp kp_client_LBB0_19
kp_client_LBB0_1:
        lea r13, [kp_client_L_str_1]
kp_client_LBB0_19:
        mov rax, r13
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_client_LBB0_4:
        mov qword[rbp - 72], rbx
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 56], rax
        test rax, rax
        jle kp_client_LBB0_5
        mov qword[rbp - 64], r15
        mov r15d, 32768
kp_client_LBB0_8:
        mov r13d, ebx
        cmp r12d, ebx
        jbe kp_client_LBB0_10
        mov ecx, r12d
        sub ecx, r13d
        mov rax, qword[rbp - 56]
        lea rdx, [rax + r13]
        cmp ecx, r15d
        cmovae ecx, r15d
        push 5
        pop rdi
        mov rsi, r14
        xor r8d, r8d
        call native_call
        lea ebx, [rax + r13]
        test rax, rax
        jg kp_client_LBB0_8
kp_client_LBB0_10:
        cmp r12, r13
        jne kp_client_LBB0_13
        push 5
        pop rdi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        mov r13, rax
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13, r13
        jne kp_client_LBB0_14
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call qword[rbp - 72]
        mov r13, rax
        jmp kp_client_LBB0_15
kp_client_LBB0_5:
        lea r13, [kp_client_L_str_3]
        jmp kp_client_LBB0_6
kp_client_LBB0_13:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_client_LBB0_14:
        lea r13, [kp_client_L_str_2]
kp_client_LBB0_15:
        mov rdx, qword[scratch]
        test rdx, rdx
        je kp_client_LBB0_17
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_client_LBB0_17:
        and qword[scratch], 0
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 56]
        jmp kp_client_LBB0_18
unpack_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rbx, [kp_client_L_str_4]
        cmp esi, 16
        jb kp_client_LBB1_21
        mov r12, rdi
        cmp dword[rdi], 1262702667
        jne kp_client_LBB1_21
        mov eax, dword[r12 + 4]
        lea rbx, [kp_client_L_str_5]
        test rax, rax
        je kp_client_LBB1_21
        mov r14, rdx
        mov r13d, esi
        mov qword[rbp - 64], rax
        mov r15d, dword[r12 + 8]
        cmp r15d, 1
        je kp_client_LBB1_6
        cmp r15d, 129
        je kp_client_LBB1_6
        cmp r15d, 65
        jne kp_client_LBB1_21
kp_client_LBB1_6:
        xor eax, eax
        cmp r15d, 1
        setne al
        sete cl
        lea eax, [rax + 4*rax]
        add eax, 16
        lea rbx, [kp_client_L_str_6]
        cmp r13d, eax
        jb kp_client_LBB1_21
        mov rdi, qword[rbp - 64]
        cmp edi, 268435456
        jbe kp_client_LBB1_9
        lea rbx, [kp_client_L_str_7]
        jmp kp_client_LBB1_21
kp_client_LBB1_9:
        mov byte[rbp - 56], cl
        call workspace
        test rax, rax
        je kp_client_LBB1_10
        xor ecx, ecx
        mov dl, byte[rbp - 56]
        mov cl, dl
        lea ecx, [rcx + 4*rcx]
        add ecx, -5
        mov qword[rbp - 56], rcx
        lea rdi, [r12 + 12]
        mov esi, dword[r12 + 12]
        bswap esi
        mov qword[rbp - 72], rax
        call store32
        lea rdx, [r12 + 11]
        mov rax, qword[rbp - 56]
        lea ecx, [rax + r13]
        add ecx, -11
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 64]
        call decode_kp
        test eax, eax
        je kp_client_LBB1_21
        cmp r15d, 1
        jne kp_client_LBB1_13
kp_client_LBB1_20:
        mov rdi, r14
        mov rsi, qword[rbp - 72]
        mov rdx, qword[rbp - 64]
        call save
        test eax, eax
        lea rax, [kp_client_L_str_9]
        lea rbx, [kp_client_L_str_8]
        cmove rbx, rax
        jmp kp_client_LBB1_21
kp_client_LBB1_10:
        lea rbx, [kp_client_L_str_3]
kp_client_LBB1_21:
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_client_LBB1_13:
        xor eax, eax
        cmp r15d, 129
        sete al
        mov dword[rbp - 56], eax
        mov eax, r13d
        mov eax, dword[r12 + rax - 5]
        dec r13d
        mov cl, byte[r12 + r13]
        mov byte[rbp - 41], cl
        xor r12d, r12d
        mov r15, qword[rbp - 64]
        mov r13, qword[rbp - 72]
kp_client_LBB1_14:
        sub eax, 1
        jb kp_client_LBB1_20
        mov dword[rbp - 76], eax
kp_client_LBB1_16:
        mov rdi, r13
        mov esi, r15d
        mov edx, r12d
        mov ecx, dword[rbp - 56]
        call next_operand
        mov r12d, eax
        mov eax, r15d
        sub eax, r12d
        cmp eax, 4
        jb kp_client_LBB1_21
        mov edi, r12d
        mov al, byte[rbp - 41]
        cmp byte[r13 + rdi], al
        jne kp_client_LBB1_16
        lea eax, [r12 + 1]
        movzx eax, byte[r13 + rax]
        shl eax, 16
        lea ecx, [r12 + 2]
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        lea eax, [r12 + 3]
        movzx esi, byte[r13 + rax]
        or esi, ecx
        cmp esi, r15d
        jae kp_client_LBB1_21
        add rdi, r13
        add r12d, 4
        sub esi, r12d
        call store32
        mov eax, dword[rbp - 76]
        jmp kp_client_LBB1_14
pack_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov r15d, esi
        lea rsi, [kp_client_L_str_10]
        cmp r15d, 17
        jb kp_client_LBB2_46
        mov r12, rdi
        mov ecx, 1048576
        cmp r15d, ecx
        cmovb ecx, r15d
        mov eax, 4096
        push 12
        pop r14
kp_client_LBB2_2:
        cmp eax, ecx
        jae kp_client_LBB2_4
        add eax, eax
        inc r14d
        jmp kp_client_LBB2_2
kp_client_LBB2_4:
        mov qword[rbp - 112], rdx
        lea r13d, [r15 + 15]
        and r13d, -16
        mov ecx, r15d
        shr ecx, 3
        add ecx, r15d
        add ecx, 1039
        and ecx, -16
        mov eax, eax
        imul rax, rax, 19
        shr rax, 1
        mov qword[rbp - 64], rcx
        lea rcx, [2*rcx]
        add rcx, r13
        lea rdi, [rax + rcx]
        add rdi, 5279744
        call workspace
        test rax, rax
        je kp_client_LBB2_5
        mov rbx, rax
        add r13, rax
        mov rcx, qword[rbp - 64]
        lea rax, [rcx + r13]
        mov qword[rbp - 96], rax
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov edi, r14d
        call lzma_set_dict_size
        mov eax, r15d
        mov qword[rbp - 104], rax
        mov qword[rbp - 80], 0
        mov dword[rbp - 68], 0
        xor ecx, ecx
        mov r8, qword[rbp - 64]
kp_client_LBB2_7:
        cmp ecx, 3
        je kp_client_LBB2_8
        mov qword[rbp - 88], r13
        test ecx, ecx
        mov dword[rbp - 52], ecx
        je kp_client_LBB2_12
        xor r14d, r14d
        cmp ecx, 2
        sete r14b
        xor r13d, r13d
        xor eax, eax
        push 64
        pop rcx
        lea rdi, [rbp - 384]
        rep stosd
        mov dword[rbp - 44], 0
        xor eax, eax
kp_client_LBB2_16:
        cmp eax, 2
        je kp_client_LBB2_35
        mov dword[rbp - 48], eax
        test eax, eax
        je kp_client_LBB2_19
        mov rdi, rbx
        mov rsi, r12
        mov rdx, qword[rbp - 104]
        call memcpy
kp_client_LBB2_19:
        xor edx, edx
kp_client_LBB2_20:
        cmp edx, r15d
        jae kp_client_LBB2_27
        mov rdi, r12
        mov esi, r15d
        mov ecx, r14d
        call next_operand
        mov ecx, r15d
        sub ecx, eax
        cmp ecx, 4
        jb kp_client_LBB2_27
        mov esi, eax
        mov edx, dword[r12 + rsi]
        lea ecx, [rdx + rax]
        add ecx, 4
        cmp ecx, r15d
        setb dil
        cmp ecx, 16777216
        setb r8b
        test dil, r8b
        jne kp_client_LBB2_24
        movzx ecx, dl
        mov byte[rbp + rcx - 384], 1
        mov edx, eax
        jmp kp_client_LBB2_20
kp_client_LBB2_24:
        lea edx, [rax + 4]
        cmp dword[rbp - 48], 0
        je kp_client_LBB2_26
        mov byte[rbx + rsi], r13b
        mov esi, ecx
        shr esi, 16
        lea edi, [rax + 1]
        mov byte[rbx + rdi], sil
        lea esi, [rax + 2]
        mov byte[rbx + rsi], ch
        add eax, 3
        mov byte[rbx + rax], cl
        jmp kp_client_LBB2_20
kp_client_LBB2_26:
        inc dword[rbp - 44]
        jmp kp_client_LBB2_20
kp_client_LBB2_27:
        mov eax, dword[rbp - 48]
        test eax, eax
        jne kp_client_LBB2_33
        xor r13d, r13d
kp_client_LBB2_29:
        cmp r13, 256
        je kp_client_LBB2_34
        cmp byte[rbp + r13 - 384], 0
        je kp_client_LBB2_32
        inc r13
        jmp kp_client_LBB2_29
kp_client_LBB2_32:
        cmp dword[rbp - 44], 0
        je kp_client_LBB2_34
kp_client_LBB2_33:
        inc eax
        jmp kp_client_LBB2_16
kp_client_LBB2_34:
        mov r13, qword[rbp - 88]
        mov r8, qword[rbp - 64]
        jmp kp_client_LBB2_41
kp_client_LBB2_12:
        xor r13d, r13d
        mov rdi, r12
        mov dword[rbp - 44], 0
kp_client_LBB2_13:
        mov r14, qword[rbp - 96]
        lea rsi, [r14 + 11]
        mov edx, r15d
        mov rcx, r8
        call lzma_compress
        mov qword[rbp - 120], rax
        add eax, 11
        mov dword[rbp - 48], eax
        lea rdi, [r14 + 12]
        mov esi, dword[r14 + 12]
        bswap esi
        call store32
        cmp dword[rbp - 52], 0
        je kp_client_LBB2_14
        mov edi, dword[rbp - 48]
        add rdi, r14
        mov esi, dword[rbp - 44]
        call store32
        mov rcx, qword[rbp - 120]
        lea eax, [rcx + 15]
        mov byte[r14 + rax], r13b
        add ecx, 16
        mov esi, ecx
        jmp kp_client_LBB2_38
kp_client_LBB2_14:
        mov esi, dword[rbp - 48]
kp_client_LBB2_38:
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, esi
        mov rcx, qword[rbp - 88]
        mov r8, qword[rbp - 64]
        jae kp_client_LBB2_40
        mov r13, rcx
        jmp kp_client_LBB2_41
kp_client_LBB2_40:
        xor eax, eax
        mov edx, dword[rbp - 52]
        cmp edx, 2
        sete al
        shl eax, 7
        inc eax
        cmp edx, 1
        push 65
        pop rdx
        cmove eax, edx
        mov dword[rbp - 68], eax
        mov r13, r14
        mov qword[rbp - 96], rcx
        mov ecx, esi
        mov qword[rbp - 80], rcx
kp_client_LBB2_41:
        mov ecx, dword[rbp - 52]
        inc ecx
        jmp kp_client_LBB2_7
kp_client_LBB2_35:
        mov rdi, rbx
        cmp dword[rbp - 44], 0
        mov r8, qword[rbp - 64]
        jne kp_client_LBB2_13
        mov r13, qword[rbp - 88]
        jmp kp_client_LBB2_41
kp_client_LBB2_8:
        mov rbx, qword[rbp - 80]
        cmp ebx, r15d
        lea rsi, [kp_client_L_str_10]
        jae kp_client_LBB2_46
        mov rdi, r13
        mov esi, 1262702667
        call store32
        lea rdi, [r13 + 4]
        mov esi, r15d
        call store32
        lea rdi, [r13 + 8]
        mov esi, dword[rbp - 68]
        call store32
        mov rdi, qword[rbp - 112]
        mov rsi, r13
        mov edx, ebx
        call save
        test eax, eax
        je kp_client_LBB2_10
        xor eax, eax
        lea rcx, [kp_client_L_str_11]
        lea rsi, [ratio_message]
kp_client_LBB2_43:
        cmp rax, 23
        je kp_client_LBB2_45
        mov dl, byte[rax + rcx]
        mov byte[rax + rsi], dl
        inc rax
        jmp kp_client_LBB2_43
kp_client_LBB2_5:
        lea rsi, [kp_client_L_str_3]
        jmp kp_client_LBB2_46
kp_client_LBB2_45:
        mov eax, ebx
        imul rax, rax, 100
        xor edx, edx
        div qword[rbp - 104]
        push 10
        pop rcx
        xor edx, edx
        div ecx
        add al, 48
        mov byte[ratio_message+23], al
        or dl, 48
        mov byte[ratio_message+24], dl
        mov word[ratio_message+25], 37
        jmp kp_client_LBB2_46
kp_client_LBB2_10:
        lea rsi, [kp_client_L_str_9]
kp_client_LBB2_46:
        mov rax, rsi
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kpack_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [fields+8192]
        lea rsi, [kp_client_L_str]
        mov edx, 4096
        call copy
        call draw
        cmp byte[rbx], 0
        je kp_client_LBB3_2
        mov rdi, rbx
        call select_path
        xor edi, edi
        call run
kp_client_LBB3_2:
        push 15
        pop r15
kp_client_LBB3_3:
        push -1
        pop r14
kp_client_LBB3_4:
        call picker_pid
        test rax, rax
        je kp_client_LBB3_7
        call pick_result
        test rax, rax
        je kp_client_LBB3_7
        mov rdi, rax
        call select_path
        call draw
kp_client_LBB3_7:
        call picker_pid
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 3
        mov rdi, r15
        mov rdx, r14
        xor ecx, ecx
        mov r8, rax
        call native_call
        mov r12, rax
        test r12b, 2
        je kp_client_LBB3_21
        call click_event
        mov ecx, eax
        sar ecx, 16
        test eax, eax
        sets dl
        cmp ecx, 3
        setl sil
        or sil, dl
        jne kp_client_LBB3_4
        movzx eax, ax
        lea edx, [rax - 75]
        cmp edx, 302
        setae dl
        cmp ecx, 73
        setae sil
        or sil, dl
        jne kp_client_LBB3_11
        add cl, -3
        movzx eax, cl
        mov cl, 25
        div cl
        movzx eax, al
        mov dword[editing], eax
        jmp kp_client_LBB3_20
kp_client_LBB3_11:
        lea edx, [rax - 382]
        cmp edx, 103
        setae sil
        cmp ecx, 23
        setae dil
        or dil, sil
        jne kp_client_LBB3_14
        xor edi, edi
        jmp kp_client_LBB3_13
kp_client_LBB3_14:
        cmp edx, 103
        setae dl
        lea esi, [rcx - 28]
        cmp esi, 20
        setae sil
        or sil, dl
        jne kp_client_LBB3_16
        push 1
        pop rdi
kp_client_LBB3_13:
        call run
kp_client_LBB3_20:
        call draw
kp_client_LBB3_21:
        test r12b, 1
        je kp_client_LBB3_4
        call key_event
        mov ebx, eax
        test bx, bx
        js kp_client_LBB3_4
        jmp kp_client_LBB3_23
kp_client_LBB3_16:
        lea edx, [rax - 465]
        cmp edx, 18
        setae dl
        add ecx, -53
        cmp ecx, 20
        setae sil
        or sil, dl
        jne kp_client_LBB3_18
        xor eax, eax
        cmp dword[help], 0
        sete al
        mov dword[help], eax
        jmp kp_client_LBB3_20
kp_client_LBB3_18:
        cmp ecx, 20
        setae cl
        add eax, -6
        cmp eax, 64
        setae al
        or al, cl
        jne kp_client_LBB3_20
        call open_file_dialog
        jmp kp_client_LBB3_20
kp_client_LBB3_23:
        mov r14, r15
        mov r12d, ebx
        sar r12d, 8
        mov r13d, dword[editing]
        mov r15, r13
        shl r15, 12
        lea rax, [fields]
        add r15, rax
        mov rdi, r15
        call length
        cmp r12d, 15
        je kp_client_LBB3_27
        cmp r12d, 1
        je kp_client_LBB3_39
        cmp r12d, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne kp_client_LBB3_29
        dec eax
        mov byte[r15 + rax], 0
        jmp kp_client_LBB3_28
kp_client_LBB3_27:
        inc r13d
        mov eax, r13d
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[editing], edx
        jmp kp_client_LBB3_28
kp_client_LBB3_29:
        cmp r12d, 28
        je kp_client_LBB3_34
        cmp r12d, 63
        je kp_client_LBB3_34
        cmp r12d, 64
        je kp_client_LBB3_36
        cmp r12d, 339
        jne kp_client_LBB3_37
        mov byte[r15], 0
        jmp kp_client_LBB3_28
kp_client_LBB3_34:
        xor edi, edi
        jmp kp_client_LBB3_35
kp_client_LBB3_36:
        push 1
        pop rdi
kp_client_LBB3_35:
        call run
kp_client_LBB3_28:
        call draw
        mov r15, r14
        jmp kp_client_LBB3_3
kp_client_LBB3_37:
        movzx ecx, bl
        add ecx, -32
        cmp ecx, 95
        setb cl
        cmp eax, 4095
        setb dl
        and dl, cl
        cmp dl, 1
        jne kp_client_LBB3_28
        mov eax, eax
        mov byte[r15 + rax], bl
        mov byte[r15 + rax + 1], 0
        jmp kp_client_LBB3_28
kp_client_LBB3_39:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call length
        xor ecx, ecx
        cmp eax, r15d
        jae kp_client_LBB4_2
        inc eax
        mov rdi, r14
        mov rsi, rbx
        mov rdx, rax
        call memcpy
        push 1
        pop rcx
kp_client_LBB4_2:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r12d, r12d
        xor edi, edi
        xor esi, esi
        mov edx, 490
        mov ecx, 350
        mov r8d, 15132390
        call box
        lea r13, [draw.labels.rel]
        push -75
        pop r15
        lea rbx, [fields]
        push 75
        pop r14
kp_client_LBB5_1:
        test r15, r15
        je kp_client_LBB5_2
        cmp r15, -25
        jne kp_client_LBB5_6
        push 6
        pop rdi
        mov qword[rbp - 48], rbx
        mov rbx, r13
        mov r13, r12
        mov r12d, r14d
        push 53
        pop r14
        mov esi, r14d
        push 64
        pop rdx
        lea rcx, [kp_client_L_str_14]
        call button
        mov esi, r14d
        mov r14d, r12d
        mov r12, r13
        mov r13, rbx
        mov rbx, qword[rbp - 48]
        jmp kp_client_LBB5_7
kp_client_LBB5_6:
        movsxd rdx, dword[r13]
        lea rax, [draw.labels.rel]
        add rdx, rax
        lea esi, [r15 + 82]
        push 8
        pop rcx
        mov edi, ecx
        mov r8d, 3355443
        call text
        lea esi, [r15 + 78]
kp_client_LBB5_7:
        mov eax, dword[editing]
        mov r8d, 3368601
        cmp r12, rax
        je kp_client_LBB5_9
        mov r8d, 10798308
kp_client_LBB5_9:
        mov edi, r14d
        mov edx, 302
        push 20
        pop rcx
        call box
        lea esi, [r15 + 79]
        push 76
        pop rdi
        mov edx, 300
        push 18
        pop rcx
        mov r8d, 16777215
        call box
        mov rdi, rbx
        call length
        cmp eax, 49
        push 48
        pop rcx
        cmovl eax, ecx
        lea rdx, [rbx + rax - 48]
        lea esi, [r15 + 83]
        push 79
        pop rdi
        xor r8d, r8d
        call text
        inc r12
        add r13, 4
        add r15, 25
        add rbx, 4096
        jmp kp_client_LBB5_1
kp_client_LBB5_2:
        lea rcx, [kp_client_L_str_15]
        push 3
        pop rsi
        push 103
        pop rbx
        mov edi, 382
        mov edx, ebx
        call button
        lea rcx, [kp_client_L_str_16]
        push 28
        pop rsi
        mov edi, 382
        mov edx, ebx
        call button
        lea rcx, [kp_client_L_str_17]
        push 53
        pop rsi
        push 18
        pop rdx
        mov edi, 465
        call button
        push 5
        pop rdi
        push 80
        pop rsi
        mov edx, 478
        mov ecx, 261
        mov r8d, 7829367
        call box
        push 7
        pop rdi
        push 82
        pop rsi
        mov edx, 474
        mov ecx, 257
        mov r8d, 16777215
        call box
        lea rdx, [kp_client_L_str_18]
        push 12
        pop rbx
        push 89
        pop rsi
        push 76
        pop r14
        mov edi, ebx
        mov ecx, r14d
        xor r8d, r8d
        call text
        lea rdx, [kp_client_L_str_19]
        push 102
        pop rsi
        mov edi, ebx
        mov ecx, r14d
        xor r8d, r8d
        call text
        cmp dword[help], 0
        je kp_client_LBB5_10
        lea rdx, [kp_client_L_str_20]
        mov edi, ebx
        mov esi, 128
        mov ecx, r14d
        xor r8d, r8d
        call text
        lea rdx, [kp_client_L_str_21]
        mov edi, ebx
        mov esi, 141
        mov ecx, r14d
        xor r8d, r8d
        call text
        lea rdx, [kp_client_L_str_22]
        mov edi, ebx
        mov esi, 167
        mov ecx, r14d
        jmp kp_client_LBB5_12
kp_client_LBB5_10:
        mov rdx, qword[message]
        test rdx, rdx
        je kp_client_LBB5_13
        push 12
        pop rdi
        push 76
        pop rcx
        mov esi, 128
kp_client_LBB5_12:
        xor r8d, r8d
        call text
kp_client_LBB5_13:
        mov edi, 490
        mov esi, 350
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
select_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        call length
        cmp eax, 4095
        jbe kp_client_LBB6_1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kp_client_LBB6_1:
        lea rax, [r14 + 1]
        mov rbx, r14
kp_client_LBB6_2:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je kp_client_LBB6_7
        test ecx, ecx
        je kp_client_LBB6_4
        jmp kp_client_LBB6_8
kp_client_LBB6_7:
        mov rbx, rax
kp_client_LBB6_8:
        inc rax
        jmp kp_client_LBB6_2
kp_client_LBB6_4:
        cmp rbx, r14
        je kp_client_LBB6_6
        mov r15d, r14d
        not r15d
        lea eax, [rbx + r15]
        cmp eax, 1
        adc r15d, ebx
        lea rdi, [fields+8192]
        mov rsi, r14
        mov rdx, r15
        call memcpy
        lea rax, [fields]
        mov byte[r15 + rax + 8192], 0
kp_client_LBB6_6:
        lea rdi, [fields]
        mov rsi, rbx
        mov edx, 4096
        call copy
        lea rdi, [fields+4096]
        mov rsi, rbx
        mov edx, 4096
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp copy
run:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        and dword[help], 0
        lea rdi, [path_in]
        lea rsi, [fields]
        call join_path
        lea r14, [kp_client_L_str_23]
        test eax, eax
        je kp_client_LBB7_3
        lea rdi, [path_out]
        lea rsi, [fields+4096]
        call join_path
        test eax, eax
        je kp_client_LBB7_3
        test ebx, ebx
        lea rax, [kp_client_L_str_25]
        lea rcx, [kp_client_L_str_24]
        cmove rcx, rax
        mov qword[message], rcx
        call draw
        lea rdi, [path_in]
        lea rsi, [path_out]
        mov edx, ebx
        call kpack_file
        mov r14, rax
kp_client_LBB7_3:
        mov qword[message], r14
        pop rbx
        pop r14
        pop rbp
        jmp draw
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kp_client_LBB8_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne kp_client_LBB8_1
        pop rbp
        ret
workspace:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        mov qword[scratch], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
store32:
        push rbp
        mov rbp, rsp
        xor eax, eax
kp_client_LBB10_1:
        cmp rax, 4
        je kp_client_LBB10_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp kp_client_LBB10_1
kp_client_LBB10_2:
        pop rbp
        ret
save:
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
        mov rdx, rdi
        xor r15d, r15d
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_client_LBB11_7
        push 11
        pop r15
        push 7
        pop r12
kp_client_LBB11_2:
        test ebx, ebx
        je kp_client_LBB11_5
        mov eax, 32768
        cmp ebx, eax
        mov r13d, 32768
        cmovb r13d, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call native_call
        add r14, r13
        sub ebx, r13d
        test rax, rax
        jns kp_client_LBB11_2
        jmp kp_client_LBB11_4
kp_client_LBB11_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_client_LBB11_6
kp_client_LBB11_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_client_LBB11_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_client_LBB11_6:
        push 1
        pop r15
        jmp kp_client_LBB11_7
next_operand:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov edx, esi
kp_client_LBB12_1:
        cmp eax, esi
        jae kp_client_LBB12_2
        mov r9d, eax
        movzx r8d, byte[rdi + r9]
        test ecx, ecx
        je kp_client_LBB12_4
        inc r9
        mov rax, r9
kp_client_LBB12_7:
        cmp r8d, 15
        jne kp_client_LBB12_5
        cmp rax, rdx
        jae kp_client_LBB12_5
        movzx r8d, byte[rdi + rax]
        inc rax
        cmp r8b, -112
        jge kp_client_LBB12_7
        jmp kp_client_LBB12_10
kp_client_LBB12_4:
        inc eax
kp_client_LBB12_5:
        and r8d, -2
        cmp r8d, 232
        jne kp_client_LBB12_1
        jmp kp_client_LBB12_10
kp_client_LBB12_2:
        mov eax, esi
kp_client_LBB12_10:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1960
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
kp_client_LBB13_1:
        cmp rsi, rax
        je kp_client_LBB13_6
        xor edi, edi
kp_client_LBB13_3:
        cmp rcx, rdi
        je kp_client_LBB13_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp kp_client_LBB13_3
kp_client_LBB13_4:
        inc rsi
        add rdx, 1960
        jmp kp_client_LBB13_1
kp_client_LBB13_6:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 20
        pop rcx
        mov r8d, 8947848
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        lea edx, [r12 - 2]
        push 18
        pop rcx
        mov r8d, 13421772
        call box
        add r15d, 5
        add r14d, 5
        add r12b, -7
        movzx eax, r12b
        mov cl, 6
        div cl
        movzx ecx, al
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        mov r8d, 3355443
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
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
        imul rcx, rcx, 1960
        lea rdx, [rcx + 4*rdx]
        mov rcx, 4301258752
        add rcx, rdx
kp_client_LBB15_1:
        movzx edx, byte[r15]
        test rdx, rdx
        je kp_client_LBB15_11
        test r14d, r14d
        jle kp_client_LBB15_11
        dec r14d
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
kp_client_LBB15_4:
        cmp rdi, 9
        je kp_client_LBB15_12
        xor r8d, r8d
kp_client_LBB15_6:
        cmp r8, 5
        je kp_client_LBB15_7
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae kp_client_LBB15_10
        mov dword[rsi + 4*r8], ebx
kp_client_LBB15_10:
        inc r8
        jmp kp_client_LBB15_6
kp_client_LBB15_7:
        inc rdi
        add rsi, 1960
        jmp kp_client_LBB15_4
kp_client_LBB15_12:
        inc r15
        add rcx, 24
        jmp kp_client_LBB15_1
kp_client_LBB15_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
join_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movzx r12d, byte[rsi]
        test r12d, r12d
        je kp_client_LBB16_11
        mov rbx, rsi
        mov r14, rdi
        cmp r12d, 47
        jne kp_client_LBB16_2
kp_client_LBB16_4:
        mov rdi, r14
        mov rsi, rbx
        mov edx, 4096
kp_client_LBB16_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp copy
kp_client_LBB16_2:
        cmp byte[rbx + 1], 58
        jne kp_client_LBB16_6
        cmp byte[rbx + 2], 47
        je kp_client_LBB16_4
kp_client_LBB16_6:
        lea rdi, [fields+8192]
        call length
        xor r12d, r12d
        test eax, eax
        je kp_client_LBB16_11
        mov r15d, eax
        mov rdi, rbx
        call length
        add eax, r15d
        lea r13d, [r15 - 1]
        lea rcx, [fields]
        xor edx, edx
        cmp byte[r13 + rcx + 8192], 47
        setne dl
        add edx, eax
        cmp edx, 4095
        jbe kp_client_LBB16_8
kp_client_LBB16_11:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_client_LBB16_8:
        lea rsi, [fields+8192]
        mov r12d, 4096
        mov rdi, r14
        mov edx, 4096
        call copy
        cmp byte[r14 + r13], 47
        je kp_client_LBB16_10
        mov eax, r15d
        inc r15d
        mov byte[r14 + rax], 47
kp_client_LBB16_10:
        mov eax, r15d
        add r14, rax
        sub r12d, r15d
        mov rdi, r14
        mov rsi, rbx
        mov edx, r12d
        jmp kp_client_LBB16_5
kp_client_L_str:
        db 47,0
kp_client_L_str_1:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,32,102,105,108,101,46,0
kp_client_L_str_2:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,102,105,108,101,46,0
kp_client_L_str_3:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,46,0
kp_client_L_str_4:
        db 70,105,108,101,32,105,115,32,110,111,116,32,112,97,99,107,101,100,46,0
kp_client_L_str_5:
        db 85,110,107,110,111,119,110,32,112,97,99,107,105,110,103,32,109,101,116,104,111,100,46,0
kp_client_L_str_6:
        db 70,105,108,101,32,105,115,32,100,97,109,97,103,101,100,46,0
kp_client_L_str_7:
        db 85,110,112,97,99,107,101,100,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,46,0
kp_client_L_str_8:
        db 85,110,112,97,99,107,101,100,32,115,117,99,99,101,115,115,102,117,108,0
kp_client_L_str_9:
        db 67,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,32,102,105,108,101,46,0
kp_client_L_str_10:
        db 80,97,99,107,101,100,32,102,105,108,101,32,119,111,117,108,100,32,98,101,32,108,97,114,103,101,114,46,0
kp_client_L_str_11:
        db 79,75,33,32,67,111,109,112,114,101,115,115,105,111,110,32,114,97,116,105,111,58,32,0
        align 4
draw.labels.rel:
        dd kp_client_L_str_12-draw.labels.rel
        dd kp_client_L_str_13-draw.labels.rel
        dd kp_client_L_str_14-draw.labels.rel
kp_client_L_str_12:
        db 32,73,110,70,105,108,101,58,0
kp_client_L_str_13:
        db 79,117,116,70,105,108,101,58,0
kp_client_L_str_14:
        db 32,32,32,80,97,116,104,58,0
kp_client_L_str_15:
        db 32,67,111,109,112,114,101,115,115,0
kp_client_L_str_16:
        db 68,101,99,111,109,112,114,101,115,115,0
kp_client_L_str_17:
        db 63,0
kp_client_L_str_18:
        db 75,80,97,99,107,32,45,32,75,111,108,105,98,114,105,32,80,97,99,107,101,114,44,32,118,101,114,115,105,111,110,32,48,46,50,50,0
kp_client_L_str_19:
        db 85,115,101,115,32,76,90,77,65,32,118,52,46,51,50,32,99,111,109,112,114,101,115,115,105,111,110,32,108,105,98,114,97,114,121,0
kp_client_L_str_20:
        db 87,114,105,116,116,101,110,32,98,121,32,100,105,97,109,111,110,100,32,105,110,32,50,48,48,54,45,50,48,48,57,32,115,112,101,99,105,97,108,108,121,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
kp_client_L_str_21:
        db 76,90,77,65,32,105,115,32,99,111,112,121,114,105,103,104,116,32,40,99,41,32,49,57,57,57,45,50,48,48,53,32,98,121,32,73,103,111,114,32,80,97,118,108,111,118,0
kp_client_L_str_22:
        db 83,101,108,101,99,116,32,105,110,112,117,116,32,119,105,116,104,32,80,97,116,104,44,32,101,110,116,101,114,32,97,110,32,111,117,116,112,117,116,32,110,97,109,101,32,97,110,100,32,99,104,111,111,115,101,32,97,110,32,111,112,101,114,97,116,105,111,110,46,0
kp_client_L_str_23:
        db 69,110,116,101,114,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,102,105,108,101,110,97,109,101,115,46,0
kp_client_L_str_24:
        db 68,101,99,111,109,112,114,101,115,115,105,110,103,46,46,46,0
kp_client_L_str_25:
        db 67,111,109,112,114,101,115,115,105,110,103,46,46,46,0
align 16
kp_client_initial:
kp_client_initial_end:
align 8
kp_client_constructors:
kp_client_constructors_end:
virtual at kp_decode_end
        align 16
fields:
        rb 12288
        align 4
editing:
        rb 4
        align 4
help:
        rb 4
        align 8
scratch:
        rb 8
        align 16
ratio_message:
        rb 38
        align 8
message:
        rb 8
        align 16
path_in:
        rb 4096
        align 16
path_out:
        rb 4096
align 16
kp_client_rw:
        rb kp_client_initial_end - kp_client_initial
kp_client_end = $
end virtual
