; MiniUnz 1.01e by Gilles Vollant, adapted by tools/gen-miniunz.py
; Generated native x86-64 assembly.
do_extract_currentfile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4584
        mov r15, rcx
        mov r14, rdx
        mov r13, rsi
        mov r12, rdi
        lea rsi, [rbp - 520]
        lea rdx, [rbp - 4624]
        call unzGetCurrentFileInfo
        mov r9d, eax
        test eax, eax
        je mini_driver_LBB0_1
mini_driver_LBB0_110:
        mov eax, r9d
        add rsp, 4584
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB0_1:
        mov qword[rbp - 64], r13
        lea rax, [members]
        mov rdi, qword[rax]
        mov eax, dword[r12]
        imul r8, rax, 8232
        movzx r13d, word[rdi + r8 + 22]
        push -103
        pop r9
        test r13d, r13d
        je mini_driver_LBB0_110
        movzx eax, word[rdi + r8 + 16]
        test ax, -2064
        jne mini_driver_LBB0_110
        movzx ecx, word[rdi + r8 + 24]
        test ecx, ecx
        je mini_driver_LBB0_6
        cmp ecx, 32768
        je mini_driver_LBB0_6
        cmp ecx, 16384
        jne mini_driver_LBB0_110
mini_driver_LBB0_6:
        movzx ebx, word[rdi + r8 + 18]
        test rbx, rbx
        jne mini_driver_LBB0_8
        mov ecx, dword[rdi + r8 + 4]
        mov edx, dword[rdi + r8 + 8]
        lea rsi, [rdx + 12]
        test al, 1
        cmove rsi, rdx
        cmp rsi, rcx
        jne mini_driver_LBB0_110
mini_driver_LBB0_8:
        mov qword[rbp - 48], r8
        mov qword[rbp - 56], rdi
        lea r12, [output_path]
        mov rdi, r12
        call length
        test eax, eax
        je mini_driver_LBB0_21
        lea ecx, [rax - 1]
        xor edx, edx
        cmp byte[r12 + rcx], 47
        setne dl
        add eax, r13d
        add eax, edx
        cmp eax, 4095
        jbe mini_driver_LBB0_10
mini_driver_LBB0_21:
        push -103
        pop r9
        jmp mini_driver_LBB0_110
mini_driver_LBB0_10:
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 48]
        lea r10, [r8 + r9]
        lea r12, [r8 + r9]
        add r12, 16
        mov eax, r13d
        lea rcx, [r9 + r8]
        add rcx, 4130
        lea rdx, [rax - 1]
        xor esi, esi
mini_driver_LBB0_11:
        cmp rax, rsi
        je mini_driver_LBB0_25
        mov dil, byte[rcx + rsi - 1]
        cmp dil, 32
        jb mini_driver_LBB0_21
        je mini_driver_LBB0_22
        movzx edi, dil
        cmp edi, 46
        je mini_driver_LBB0_22
        cmp edi, 47
        je mini_driver_LBB0_19
        cmp edi, 58
        je mini_driver_LBB0_21
        cmp edi, 92
        je mini_driver_LBB0_21
        cmp edi, 127
        jne mini_driver_LBB0_24
        jmp mini_driver_LBB0_21
mini_driver_LBB0_22:
        cmp rdx, rsi
        je mini_driver_LBB0_21
        cmp byte[rcx + rsi], 47
        jne mini_driver_LBB0_24
        jmp mini_driver_LBB0_21
mini_driver_LBB0_19:
        test rsi, rsi
        je mini_driver_LBB0_21
        cmp byte[rcx + rsi - 2], 47
        je mini_driver_LBB0_21
mini_driver_LBB0_24:
        inc rsi
        jmp mini_driver_LBB0_11
mini_driver_LBB0_25:
        lea rax, [rbp - 168]
        lea rdi, [rbp - 384]
        mov qword[rdi + 8], rax
        lea rcx, [dir_begin]
        mov ecx, dword[rcx]
        mov qword[rdi], rcx
        mov rcx, 128849018880
        and qword[rdi + 32], 0
        mov qword[rax], rcx
        mov qword[rbp - 80], r10
        mov eax, dword[r10]
        mov qword[rdi + 208], rax
        mov qword[rdi + 96], rbx
        mov eax, dword[r8 + r9 + 12]
        mov qword[rdi + 112], rax
        movsd xmm0, qword[r8 + r9 + 4]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rdi + 120], xmm0
        movzx eax, word[r8 + r9 + 20]
        mov qword[rdi + 136], rax
        lea rsi, [rbp - 120]
        lea rdx, [rbp - 160]
        lea rcx, [rbp - 116]
        call unzlocal_CheckCurrentFileCoherencyHeader
        test eax, eax
        push -103
        pop r9
        jne mini_driver_LBB0_110
        cmp dword[rbp - 168], 30
        jne mini_driver_LBB0_110
        lea rbx, [header]
        movzx eax, word[rbx + 6]
        cmp ax, word[r12]
        jne mini_driver_LBB0_110
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        lea r11, [rax + rcx]
        add r11, 4
        mov rax, qword[rbp - 80]
        mov esi, dword[rax]
        mov eax, dword[rbp - 120]
        lea r10, [rsi + rax]
        add r10, 30
        mov r8d, dword[r11]
        add r8, r10
        lea rax, [dir_begin]
        mov eax, dword[rax]
        cmp r8, rax
        ja mini_driver_LBB0_110
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        lea r13, [rax + rcx]
        add r13, 20
        add rsi, 30
        mov rcx, qword[rbp - 160]
        movzx edx, word[r13]
        lea rax, [rsi + rdx]
        mov qword[rbp - 88], rcx
        cmp rcx, rax
        jne mini_driver_LBB0_110
        mov eax, dword[rbp - 116]
        mov qword[rbp - 112], rax
        mov rcx, qword[rbp - 88]
        add rax, rcx
        cmp rax, r10
        jne mini_driver_LBB0_110
        lea rdi, [local_name]
        mov qword[rbp - 72], r8
        mov qword[rbp - 104], r10
        mov qword[rbp - 152], r11
        call zip_read_at
        lea r8, [local_name]
        push -103
        pop r9
        test eax, eax
        jne mini_driver_LBB0_110
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        lea rax, [rcx + rdx]
        add rax, 12
        mov qword[rbp - 96], rax
        movzx eax, word[r13]
        add rcx, rdx
        add rcx, 33
        xor edx, edx
mini_driver_LBB0_33:
        cmp rax, rdx
        je mini_driver_LBB0_35
        mov sil, byte[r8 + rdx]
        lea rdi, [rdx + 1]
        cmp sil, byte[rcx + rdx]
        mov rdx, rdi
        je mini_driver_LBB0_33
        jmp mini_driver_LBB0_110
mini_driver_LBB0_35:
        cmp dword[rbx + 18], -1
        je mini_driver_LBB0_37
        cmp dword[rbx + 22], -1
        je mini_driver_LBB0_37
        movzx eax, word[r12]
        lea rcx, [stream_at]
        mov rdx, qword[rbp - 104]
        mov dword[rcx], edx
        lea rcx, [stream_end]
        mov rdx, qword[rbp - 72]
        mov dword[rcx], edx
        test al, 8
        jne mini_driver_LBB0_49
mini_driver_LBB0_58:
        lea rcx, [password]
        mov qword[rcx], r15
        test al, 1
        lea rbx, [rbp - 4624]
        je mini_driver_LBB0_60
        mov rdi, qword[rbp - 80]
        call mini_begin_input
        push -103
        pop r9
        test eax, eax
        jne mini_driver_LBB0_110
mini_driver_LBB0_60:
        lea rax, [rbp - 4623]
        mov rdx, rbx
mini_driver_LBB0_61:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je mini_driver_LBB0_68
        cmp ecx, 92
        je mini_driver_LBB0_68
        test ecx, ecx
        jne mini_driver_LBB0_69
        jmp mini_driver_LBB0_64
mini_driver_LBB0_68:
        mov rdx, rax
mini_driver_LBB0_69:
        inc rax
        jmp mini_driver_LBB0_61
mini_driver_LBB0_37:
        cmp dword[rbp - 112], 0
        push -103
        pop r9
        je mini_driver_LBB0_110
        lea rdi, [zip_extra]
        mov rsi, qword[rbp - 88]
        mov rdx, qword[rbp - 112]
        call zip_read_at
        push -103
        pop r9
        test eax, eax
        jne mini_driver_LBB0_110
        lea rax, [zip_extra_len]
        mov rcx, qword[rbp - 112]
        mov dword[rax], ecx
        push 1
        pop rbx
        lea rsi, [rbp - 144]
        mov edi, ebx
        call find_extra
        test rax, rax
        je mini_driver_LBB0_21
        cmp dword[rbp - 144], 16
        jb mini_driver_LBB0_21
        mov rcx, qword[rax]
        mov rdx, rcx
        shr rdx, 32
        jne mini_driver_LBB0_21
        mov rdx, qword[rax + 8]
        mov rax, rdx
        shr rax, 32
        jne mini_driver_LBB0_21
        movzx eax, word[r12]
        test al, 8
        jne mini_driver_LBB0_47
        mov rsi, qword[rbp - 96]
        mov esi, dword[rsi - 4]
        cmp rcx, rsi
        jne mini_driver_LBB0_21
        mov rcx, qword[rbp - 152]
        mov ecx, dword[rcx]
        cmp rdx, rcx
        jne mini_driver_LBB0_21
        lea rcx, [stream_at]
        mov rdx, qword[rbp - 104]
        mov dword[rcx], edx
        lea rcx, [stream_end]
        mov rdx, qword[rbp - 72]
        mov dword[rcx], edx
        jmp mini_driver_LBB0_58
mini_driver_LBB0_49:
        xor ebx, ebx
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        cmp byte[rax + rcx + 28], 0
        setne bl
        lea ecx, [8*rbx + 12]
mini_driver_LBB0_50:
        lea rax, [dir_begin]
        mov r13d, dword[rax]
        sub r13d, dword[rbp - 72]
        cmp r13d, ecx
        jb mini_driver_LBB0_21
        add ecx, 4
        cmp r13d, ecx
        mov dword[rbp - 88], ecx
        mov edx, ecx
        cmovb edx, r13d
        mov esi, dword[rbp - 72]
        lea rdi, [rbp - 144]
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB0_21
        lea rdi, [rbp - 144]
        mov rsi, qword[rbp - 80]
        mov edx, ebx
        call descriptor_matches
        test eax, eax
        jne mini_driver_LBB0_56
        cmp r13d, dword[rbp - 88]
        jb mini_driver_LBB0_56
        cmp dword[rbp - 144], 134695760
        jne mini_driver_LBB0_21
        lea rdi, [rbp - 140]
        mov rsi, qword[rbp - 80]
        mov edx, ebx
        call descriptor_matches
mini_driver_LBB0_56:
        test eax, eax
        je mini_driver_LBB0_21
        movzx eax, word[r12]
        jmp mini_driver_LBB0_58
mini_driver_LBB0_64:
        cmp byte[rdx], 0
        je mini_driver_LBB0_66
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        cmp byte[rax + rcx + 26], 0
        je mini_driver_LBB0_70
mini_driver_LBB0_66:
        xor r9d, r9d
        mov rax, qword[rbp - 64]
        cmp dword[rax], 0
        jne mini_driver_LBB0_110
        lea rdi, [rbp - 4624]
        call makedir
        xor r9d, r9d
        cmp eax, 1
        sbb r9d, r9d
        jmp mini_driver_LBB0_110
mini_driver_LBB0_70:
        mov r15, rdx
        mov rax, qword[rbp - 64]
        cmp dword[rax], 0
        lea rax, [rbp - 4624]
        mov rsi, rdx
        mov r13, rax
        cmove rsi, rax
        lea rbx, [target]
        mov rdi, rbx
        call join_path
        lea rsi, [archive_path]
        mov rdi, rbx
        call strcmpcasenosensitive_internal
        push -1
        pop rbx
        test eax, eax
        je mini_driver_LBB0_109
        lea rsi, [target]
        push 8
        pop rdi
        lea rdx, [rbp - 384]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mini_driver_LBB0_72
        test byte[rbp - 376], 16
        jne mini_driver_LBB0_109
        cmp dword[r14], 0
        je mini_driver_LBB0_93
mini_driver_LBB0_92:
        xor r14d, r14d
        jmp mini_driver_LBB0_73
mini_driver_LBB0_47:
        lea rax, [stream_at]
        mov rcx, qword[rbp - 104]
        mov dword[rax], ecx
        lea rax, [stream_end]
        mov rcx, qword[rbp - 72]
        mov dword[rax], ecx
        push 20
        pop rcx
        jmp mini_driver_LBB0_50
mini_driver_LBB0_72:
        push 1
        pop r14
mini_driver_LBB0_73:
        cmp r15, r13
        setne al
        mov rcx, qword[rbp - 64]
        cmp dword[rcx], 0
        jne mini_driver_LBB0_77
        test al, al
        je mini_driver_LBB0_77
        mov r13b, byte[r15 - 1]
        mov byte[r15 - 1], 0
        lea rdi, [rbp - 4624]
        call makedir
        test eax, eax
        mov r9d, ebx
        je mini_driver_LBB0_110
        mov byte[r15 - 1], r13b
mini_driver_LBB0_77:
        lea rdx, [target]
        push 11
        pop rdi
        push 6
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        push -1
        pop rbx
        test rax, rax
        jne mini_driver_LBB0_109
        mov rax, qword[rbp - 96]
        mov r15d, dword[rax - 4]
        lea rax, [buffer_end]
        and dword[rax], 0
        lea rax, [buffer_at]
        and dword[rax], 0
        cmp word[r12 + 2], 0
        je mini_driver_LBB0_80
        call inflate_start
        test eax, eax
        jne mini_driver_LBB0_89
mini_driver_LBB0_80:
        xor r13d, r13d
        push -1
        pop r14
mini_driver_LBB0_81:
        cmp word[r12 + 2], 0
        mov eax, r13d
        mov qword[rbp - 64], rax
        jne mini_driver_LBB0_83
        test r15d, r15d
        je mini_driver_LBB0_103
mini_driver_LBB0_83:
        mov rdi, qword[rbp - 80]
        call mini_next_byte
        cmp word[r12 + 2], 0
        je mini_driver_LBB0_85
        cmp eax, -2
        je mini_driver_LBB0_102
mini_driver_LBB0_85:
        add r15d, -1
        setb cl
        test eax, eax
        js mini_driver_LBB0_89
        test cl, cl
        je mini_driver_LBB0_89
        mov ecx, eax
        xor ecx, r14d
        shr r14d, 8
        movzx ecx, cl
        lea rdx, [crc32_table]
        xor r14d, dword[rdx + 4*rcx]
        inc r13d
        mov rcx, qword[rbp - 64]
        lea rdx, [zip_output]
        mov byte[rdx + rcx], al
        cmp r13d, 4096
        jne mini_driver_LBB0_81
        xor r13d, r13d
        mov ecx, 4096
        push 11
        pop rdi
        push 7
        pop rsi
        lea rdx, [zip_output]
        xor r8d, r8d
        call native_call
        test rax, rax
        je mini_driver_LBB0_81
        jmp mini_driver_LBB0_89
mini_driver_LBB0_93:
        lea rdi, [mini_driver_L_str_14]
        call send_text
        lea rdi, [target]
        call show_path
        lea rdi, [mini_driver_L_str_15]
        call send_text
mini_driver_LBB0_94:
        push 14
        pop rdi
        xor esi, esi
        lea rdx, [rbp - 144]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne mini_driver_LBB0_109
        mov cl, byte[rbp - 144]
        cmp cl, 27
        je mini_driver_LBB0_109
        movzx eax, cl
        or cl, 32
        mov byte[rbp - 144], cl
        add eax, -65
        cmp eax, 56
        ja mini_driver_LBB0_94
        mov rcx, 72092782721769473
        bt rcx, rax
        jae mini_driver_LBB0_94
        lea rdi, [mini_driver_L_str_16]
        call send_text
        movzx eax, byte[rbp - 144]
        cmp eax, 110
        je mini_driver_LBB0_101
        cmp eax, 97
        jne mini_driver_LBB0_92
        mov dword[r14], 1
        jmp mini_driver_LBB0_92
mini_driver_LBB0_102:
        test r15d, r15d
        jne mini_driver_LBB0_89
mini_driver_LBB0_103:
        mov rax, qword[rbp - 96]
        xor r14d, dword[rax]
        cmp r14d, -1
        jne mini_driver_LBB0_89
        lea rax, [stream_at]
        mov eax, dword[rax]
        lea rcx, [buffer_at]
        mov ecx, dword[rcx]
        add rcx, rax
        lea rax, [stream_end]
        mov eax, dword[rax]
        lea rdx, [buffer_end]
        mov edx, dword[rdx]
        add rdx, rax
        cmp rcx, rdx
        jne mini_driver_LBB0_89
        test r13d, r13d
        je mini_driver_LBB0_107
        lea rdx, [zip_output]
        push 11
        pop rdi
        push 7
        pop rsi
        mov rcx, qword[rbp - 64]
        xor r8d, r8d
        call native_call
        test rax, rax
        jne mini_driver_LBB0_89
mini_driver_LBB0_107:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je mini_driver_LBB0_108
mini_driver_LBB0_89:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mini_driver_LBB0_109:
        mov r9d, ebx
        jmp mini_driver_LBB0_110
mini_driver_LBB0_101:
        xor r9d, r9d
        jmp mini_driver_LBB0_110
mini_driver_LBB0_108:
        xorps xmm0, xmm0
        lea rcx, [rbp - 384]
        movaps dqword[rcx + 48], xmm0
        movaps dqword[rcx + 32], xmm0
        movaps dqword[rcx + 16], xmm0
        movaps dqword[rcx], xmm0
        mov rax, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        mov eax, dword[rax + rdx + 29]
        mov dword[rcx + 12], eax
        lea rbx, [target]
        push 11
        pop rdi
        push 12
        pop rsi
        push 8
        pop r8
        mov rdx, rbx
        call native_call
        lea rdi, [mini_driver_L_str_17]
        call send_text
        mov rdi, rbx
        call show_path
        lea rdi, [mini_driver_L_str_16]
        call send_text
        xor ebx, ebx
        jmp mini_driver_LBB0_109
unzGetCurrentFileInfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        mov eax, dword[rdi]
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB1_5
        mov rbx, rdx
        lea rcx, [members]
        mov rcx, qword[rcx]
        imul rax, rax, 8232
        lea r15, [rcx + rax]
        add r15, 4129
        movsd xmm0, qword[r15 - 4125]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rsi + 48], xmm0
        movzx eax, word[r15 - 4113]
        mov qword[rsi + 16], rax
        movzx eax, word[r15 - 4111]
        mov qword[rsi + 24], rax
        mov eax, dword[r15 - 4117]
        mov qword[rsi + 40], rax
        mov edi, dword[r15 - 4100]
        add rsi, 112
        call unzlocal_DosDateToTmuDate
        xor eax, eax
mini_driver_LBB1_2:
        cmp rax, 4096
        je mini_driver_LBB1_5
        mov cl, byte[r15 + rax]
        mov byte[rbx + rax], cl
        inc rax
        test cl, cl
        jne mini_driver_LBB1_2
        xor eax, eax
        jmp mini_driver_LBB1_6
mini_driver_LBB1_5:
        mov dword[r14 + 4], 1
        push -103
        pop rax
mini_driver_LBB1_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
makedir:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        call length
        xor ebx, ebx
        test eax, eax
        jle mini_driver_LBB2_5
        mov eax, eax
        cmp byte[r14 + rax - 1], 47
        jne mini_driver_LBB2_3
        mov byte[r14 + rax - 1], 0
mini_driver_LBB2_3:
        mov rdi, r14
        call mymkdir
        push 1
        pop r15
        test eax, eax
        je mini_driver_LBB2_4
        lea r12, [r14 + 1]
mini_driver_LBB2_7:
        movzx r13d, byte[r12]
        test r13d, r13d
        je mini_driver_LBB2_11
        cmp r13d, 47
        je mini_driver_LBB2_11
        cmp r13d, 92
        jne mini_driver_LBB2_10
mini_driver_LBB2_11:
        mov byte[r12], 0
        mov rdi, r14
        call mymkdir
        cmp eax, -1
        je mini_driver_LBB2_5
        test r13b, r13b
        je mini_driver_LBB2_4
        mov byte[r12], r13b
mini_driver_LBB2_10:
        inc r12
        jmp mini_driver_LBB2_7
mini_driver_LBB2_4:
        mov ebx, r15d
mini_driver_LBB2_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
do_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4440
        mov qword[rbp - 48], rdi
        lea rax, [entry_count]
        mov ebx, dword[rax]
        lea rdi, [mini_driver_L_str_1]
        call status_line
        lea rdi, [mini_driver_L_str_2]
        call status_line
        xor r12d, r12d
        lea r13, [rbp - 4480]
        mov qword[rbp - 64], rbx
mini_driver_LBB3_1:
        cmp r12, rbx
        je mini_driver_LBB3_21
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 248]
        mov rdx, r13
        call unzGetCurrentFileInfo
        test eax, eax
        jne mini_driver_LBB3_3
        mov rsi, qword[rbp - 192]
        test rsi, rsi
        je mini_driver_LBB3_5
        imul rax, qword[rbp - 200], 100
        xor edx, edx
        div rsi
        jmp mini_driver_LBB3_7
mini_driver_LBB3_5:
        xor eax, eax
mini_driver_LBB3_7:
        mov qword[rbp - 56], rax
        mov rbx, qword[rbp - 232]
        mov rax, qword[rbp - 224]
        lea r15, [mini_driver_L_str_4]
        test rax, rax
        je mini_driver_LBB3_14
        cmp rax, 8
        jne mini_driver_LBB3_13
        mov eax, ebx
        shr eax, 1
        lea r15, [mini_driver_L_str_5]
        and eax, 3
        je mini_driver_LBB3_14
        cmp eax, 1
        jne mini_driver_LBB3_12
        lea r15, [mini_driver_L_str_6]
        jmp mini_driver_LBB3_14
mini_driver_LBB3_13:
        lea r15, [mini_driver_L_str_8]
        jmp mini_driver_LBB3_14
mini_driver_LBB3_12:
        test bl, 4
        lea rax, [mini_driver_L_str_7]
        cmovne r14, rax
        mov r15, r14
mini_driver_LBB3_14:
        mov qword[rbp - 112], r12
        mov rax, qword[rbp - 208]
        mov qword[rbp - 104], rax
        mov r13, qword[rbp - 200]
        mov r14d, dword[rbp - 120]
        mov eax, dword[rbp - 124]
        mov qword[rbp - 80], rax
        mov r12d, dword[rbp - 116]
        mov eax, dword[rbp - 128]
        mov qword[rbp - 88], rax
        mov eax, dword[rbp - 132]
        mov qword[rbp - 96], rax
        lea rdi, [rbp - 384]
        push 10
        pop rdx
        push 7
        pop rcx
        push 32
        pop r8
        call number
        mov rdi, rax
        mov word[rax], 8224
        add rdi, 3
        mov rax, r15
mini_driver_LBB3_15:
        mov cl, byte[rax]
        test cl, cl
        je mini_driver_LBB3_17
        inc rax
        mov byte[rdi - 1], cl
        inc rdi
        jmp mini_driver_LBB3_15
mini_driver_LBB3_17:
        mov qword[rbp - 72], r15
        inc r14d
        mov eax, r12d
        xor edx, edx
        push 100
        pop rcx
        div ecx
        mov r12d, edx
        test bl, 1
        push 42
        pop rax
        push 32
        pop r15
        cmove eax, r15d
        mov byte[rdi - 1], al
        mov rsi, r13
        push 10
        pop rbx
        mov edx, ebx
        push 7
        pop rcx
        mov r8d, r15d
        call number
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 56]
        mov edx, ebx
        push 3
        pop rcx
        mov r8d, r15d
        call number
        mov word[rax], 8229
        lea rdi, [rax + 2]
        mov rsi, r14
        mov edx, ebx
        push 2
        pop r14
        mov ecx, r14d
        push 48
        pop r13
        mov r8d, r13d
        call number
        mov r15b, 45
        mov byte[rax], r15b
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 80]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        call number
        mov byte[rax], r15b
        lea rdi, [rax + 1]
        mov rsi, r12
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        call number
        mov r15w, 8224
        mov word[rax], r15w
        lea rdi, [rax + 2]
        mov rsi, qword[rbp - 88]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        call number
        mov byte[rax], 58
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 96]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        call number
        mov word[rax], r15w
        lea rdi, [rax + 2]
        mov rsi, qword[rbp - 104]
        push 16
        pop rdx
        push 8
        pop rcx
        mov r8d, r13d
        call number
        mov dword[rax], 2105376
        lea rdi, [rbp - 384]
        call send_text
        lea r13, [rbp - 4480]
        mov rdi, r13
        call show_path
        lea rdi, [mini_driver_L_str_16]
        call send_text
        mov r12, qword[rbp - 112]
        inc r12
        mov rbx, qword[rbp - 64]
        cmp r12, rbx
        jae mini_driver_LBB3_22
        mov rcx, qword[rbp - 48]
        mov eax, dword[rcx]
        inc eax
        mov dword[rcx], eax
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB3_19
mini_driver_LBB3_22:
        mov r14, qword[rbp - 72]
        jmp mini_driver_LBB3_1
mini_driver_LBB3_3:
        lea rdi, [mini_driver_L_str_3]
        jmp mini_driver_LBB3_20
mini_driver_LBB3_19:
        mov rax, qword[rbp - 48]
        mov dword[rax + 4], 1
        lea rdi, [mini_driver_L_str_10]
mini_driver_LBB3_20:
        call status_line
mini_driver_LBB3_21:
        xor eax, eax
        add rsp, 4440
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
status_line:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 32
        jne mini_driver_LBB4_2
        cmp byte[rdi + 1], 45
        jne mini_driver_LBB4_3
mini_driver_LBB4_2:
        pop rbp
        ret
mini_driver_LBB4_3:
        pop rbp
        jmp send_text
do_extract:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdi
        lea rax, [rbp - 48]
        mov dword[rax], esi
        lea rax, [rbp - 44]
        mov dword[rax], edx
        lea rax, [entry_count]
        mov r15d, dword[rax]
        mov r13, r15
        neg r13
        push 1
        pop r12
mini_driver_LBB5_1:
        lea rax, [r12 + r13]
        cmp rax, 1
        je mini_driver_LBB5_7
        mov rdi, r14
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        mov rcx, rbx
        call extract_checked
        test eax, eax
        jne mini_driver_LBB5_7
        cmp r12, r15
        jae mini_driver_LBB5_5
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB5_6
mini_driver_LBB5_5:
        inc r12
        jmp mini_driver_LBB5_1
mini_driver_LBB5_6:
        mov dword[r14 + 4], 1
        lea rdi, [mini_driver_L_str_10]
        call status_line
mini_driver_LBB5_7:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
extract_checked:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov r15, rdx
        mov r12, rsi
        mov rbx, rdi
        lea rax, [filter_count]
        cmp dword[rax], 0
        je mini_driver_LBB6_4
        call mini_destination
        test eax, eax
        je mini_driver_LBB6_4
        push -1
        pop rax
        jmp mini_driver_LBB6_3
mini_driver_LBB6_4:
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        mov rcx, r14
        call do_extract_currentfile
        test eax, eax
        je mini_driver_LBB6_5
mini_driver_LBB6_3:
        mov dword[rbx + 4], 1
        jmp mini_driver_LBB6_6
mini_driver_LBB6_5:
        xor eax, eax
mini_driver_LBB6_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
do_extract_onefile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r8
        mov dword[rbp - 48], edx
        mov dword[rbp - 44], ecx
        lea rax, [filter_count]
        cmp dword[rax], 1
        jne mini_driver_LBB7_7
        mov r15, rsi
        lea rax, [cli_filters]
        cmp qword[rax], rsi
        je mini_driver_LBB7_2
mini_driver_LBB7_7:
        lea rdi, [mini_driver_L_str_11]
        call status_line
        push 2
        pop rax
mini_driver_LBB7_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB7_2:
        mov r14, rdi
        lea rax, [entry_count]
        mov r13d, dword[rax]
        lea rax, [members]
        mov r12d, 4129
        add r12, qword[rax]
        xor ebx, ebx
mini_driver_LBB7_3:
        cmp r13, rbx
        je mini_driver_LBB7_7
        cmp word[r12 - 4107], 0
        je mini_driver_LBB7_6
        mov rdi, r12
        mov rsi, r15
        call strcmpcasenosensitive_internal
        test eax, eax
        je mini_driver_LBB7_8
mini_driver_LBB7_6:
        inc rbx
        add r12, 8232
        jmp mini_driver_LBB7_3
mini_driver_LBB7_8:
        mov dword[r14], ebx
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rcx, qword[rbp - 56]
        call extract_checked
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
        jmp mini_driver_LBB7_9
miniunz_start:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        test rdi, rdi
        lea rax, [mini_driver_L_str_12]
        cmove rdi, rax
        call miniunz_options
        test eax, eax
        js mini_driver_LBB8_1
        mov ebx, eax
        cmp eax, 2
        jne mini_driver_LBB8_18
        call mini_open
        test eax, eax
        je mini_driver_LBB8_7
        lea rbx, [archive_path]
        mov rdi, rbx
        call length
        cmp eax, 4092
        jae mini_driver_LBB8_5
        mov eax, eax
        mov byte[rbx + rax + 4], 0
        mov dword[rbx + rax], 1885960750
        call mini_open
        test eax, eax
        je mini_driver_LBB8_7
mini_driver_LBB8_5:
        lea rdi, [bad_archive]
        jmp mini_driver_LBB8_17
mini_driver_LBB8_1:
        lea rdi, [help]
mini_driver_LBB8_17:
        call send_text
        push 1
        pop rbx
mini_driver_LBB8_18:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
mini_driver_LBB8_7:
        and qword[rbp - 24], 0
        lea rax, [list_only]
        cmp byte[rax], 0
        je mini_driver_LBB8_9
        lea rdi, [rbp - 24]
        call do_list
mini_driver_LBB8_14:
        xor r14d, r14d
        jmp mini_driver_LBB8_15
mini_driver_LBB8_9:
        lea rax, [filter_count]
        cmp dword[rax], 0
        je mini_driver_LBB8_11
        lea rax, [cli_filters]
        mov rsi, qword[rax]
        lea rax, [flatten]
        movzx edx, byte[rax]
        lea rax, [overwrite]
        movzx ecx, byte[rax]
        lea rax, [password]
        mov r8, qword[rax]
        lea rdi, [rbp - 24]
        call do_extract_onefile
        mov r14d, eax
        jmp mini_driver_LBB8_15
mini_driver_LBB8_11:
        call mini_destination
        test eax, eax
        je mini_driver_LBB8_13
        push 1
        pop r14
mini_driver_LBB8_15:
        lea rax, [archive_fd]
        movsxd rsi, dword[rax]
        xor ebx, ebx
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[rbp - 20]
        or eax, r14d
        je mini_driver_LBB8_18
        cmp r14d, 2
        lea rax, [missing]
        lea rdi, [failed_msg]
        cmove rdi, rax
        jmp mini_driver_LBB8_17
mini_driver_LBB8_13:
        lea rax, [flatten]
        movzx esi, byte[rax]
        lea rax, [overwrite]
        movzx edx, byte[rax]
        lea rax, [password]
        mov rcx, qword[rax]
        lea rdi, [rbp - 24]
        call do_extract
        jmp mini_driver_LBB8_14
send_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        call length
        movsxd r14, eax
        push 14
        pop r15
        push 1
        pop r12
mini_driver_LBB9_1:
        test r14, r14
        je mini_driver_LBB9_4
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle mini_driver_LBB9_5
        add rbx, rax
        sub r14, rax
        jmp mini_driver_LBB9_1
mini_driver_LBB9_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB9_5:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mini_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        lea rax, [entry_count]
        and dword[rax], 0
        lea rsi, [archive_path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rcx, [archive_fd]
        mov dword[rcx], eax
        push -1
        pop rcx
        test eax, eax
        js mini_driver_LBB10_113
        mov esi, eax
        push 7
        pop rdi
        push 2
        pop rcx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -4294967296
        lea rcx, [r14 + rax]
        or rax, 22
        cmp rcx, rax
        jb mini_driver_LBB10_112
        mov r15d, 65557
        cmp r14, r15
        cmovl r15, r14
        mov rsi, r14
        sub rsi, r15
        lea r12, [tail]
        mov rdi, r12
        mov rdx, r15
        call zip_read_at
        test eax, eax
        je mini_driver_LBB10_3
mini_driver_LBB10_112:
        lea rbx, [archive_fd]
        movsxd rsi, dword[rbx]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or dword[rbx], -1
        push -1
        pop rcx
mini_driver_LBB10_113:
        mov eax, ecx
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB10_3:
        lea ebx, [r15 - 22]
        add r12, r15
        add r12, -22
        neg rbx
        push 1
        pop r15
        xor r13d, r13d
mini_driver_LBB10_4:
        cmp rbx, r15
        je mini_driver_LBB10_112
        cmp dword[r12 + r15 - 1], 101010256
        jne mini_driver_LBB10_114
        movzx eax, word[r12 + r15 + 19]
        cmp r13, rax
        jne mini_driver_LBB10_114
        lea rsi, [r14 + r15]
        add rsi, -23
        movzx r10d, word[r12 + r15 + 3]
        movzx r9d, word[r12 + r15 + 5]
        movzx ecx, word[r12 + r15 + 7]
        movzx r8d, word[r12 + r15 + 9]
        mov edi, dword[r12 + r15 + 11]
        mov edx, dword[r12 + r15 + 15]
        mov eax, r10d
        or ax, r9w
        jne mini_driver_LBB10_12
        cmp cx, r8w
        jne mini_driver_LBB10_12
        cmp r8w, 2048
        ja mini_driver_LBB10_12
        lea rax, [rdx + rdi]
        cmp rsi, rax
        je mini_driver_LBB10_11
mini_driver_LBB10_12:
        mov dword[rbp - 72], r10d
        mov dword[rbp - 64], r9d
        mov qword[rbp - 120], r8
        mov qword[rbp - 88], rdi
        mov qword[rbp - 144], rdx
        mov dword[rbp - 44], ecx
        cmp rsi, 76
        jae mini_driver_LBB10_13
mini_driver_LBB10_114:
        inc r13
        dec r15
        jmp mini_driver_LBB10_4
mini_driver_LBB10_13:
        lea rsi, [r14 + r15]
        add rsi, -43
        lea rdi, [rbp - 336]
        push 20
        pop rdx
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB10_114
        cmp dword[rbp - 336], 117853008
        jne mini_driver_LBB10_114
        cmp dword[rbp - 332], 0
        jne mini_driver_LBB10_114
        cmp dword[rbp - 320], 1
        jne mini_driver_LBB10_114
        mov rsi, qword[rbp - 328]
        lea rax, [r14 + r15]
        add rax, -99
        cmp rsi, rax
        ja mini_driver_LBB10_114
        lea rdi, [rbp - 336]
        push 56
        pop rdx
        mov qword[rbp - 56], rsi
        call zip_read_at
        mov rdx, qword[rbp - 56]
        test eax, eax
        jne mini_driver_LBB10_114
        cmp dword[rbp - 336], 101075792
        jne mini_driver_LBB10_114
        lea rax, [r14 + r15]
        sub rax, rdx
        add rax, -55
        cmp rax, qword[rbp - 332]
        jne mini_driver_LBB10_114
        cmp qword[rbp - 320], 0
        jne mini_driver_LBB10_114
        mov rax, qword[rbp - 304]
        cmp rax, 2048
        ja mini_driver_LBB10_114
        cmp rax, qword[rbp - 312]
        jne mini_driver_LBB10_114
        mov rcx, qword[rbp - 288]
        sub rdx, rcx
        jb mini_driver_LBB10_114
        cmp rdx, qword[rbp - 296]
        jne mini_driver_LBB10_114
        mov esi, dword[rbp - 72]
        dec esi
        cmp si, -2
        jb mini_driver_LBB10_114
        mov esi, dword[rbp - 64]
        dec esi
        cmp si, -2
        jb mini_driver_LBB10_114
        cmp dword[rbp - 44], 65535
        je mini_driver_LBB10_30
        mov esi, dword[rbp - 44]
        cmp rax, rsi
        jne mini_driver_LBB10_114
mini_driver_LBB10_30:
        cmp dword[rbp - 120], 65535
        je mini_driver_LBB10_32
        cmp rax, qword[rbp - 120]
        jne mini_driver_LBB10_114
mini_driver_LBB10_32:
        cmp dword[rbp - 88], -1
        je mini_driver_LBB10_34
        cmp rdx, qword[rbp - 88]
        jne mini_driver_LBB10_114
mini_driver_LBB10_34:
        cmp dword[rbp - 144], -1
        je mini_driver_LBB10_36
        cmp rcx, qword[rbp - 144]
        jne mini_driver_LBB10_114
mini_driver_LBB10_36:
        mov ebx, ecx
        mov ecx, eax
        jmp mini_driver_LBB10_37
mini_driver_LBB10_11:
        mov qword[rbp - 56], rsi
        mov rbx, rdx
mini_driver_LBB10_37:
        mov dword[rbp - 44], ecx
        mov eax, ecx
        mov qword[rbp - 144], rax
        imul rdx, rax, 8232
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mini_driver_LBB10_112
        lea rcx, [members]
        mov qword[rcx], rax
        lea rax, [dir_begin]
        mov dword[rax], ebx
        mov rax, 197568495616
        lea r14, [rbp - 168]
        mov qword[r14], rax
        mov eax, dword[rbp - 56]
        mov qword[rbp - 120], rax
        mov ecx, ebx
        push 33
        pop rax
        mov qword[rbp - 200], rax
        mov eax, 4129
        mov qword[rbp - 176], rax
        xor edx, edx
        mov qword[rbp - 192], rcx
        mov qword[rbp - 72], rcx
        mov ecx, dword[rbp - 44]
mini_driver_LBB10_39:
        cmp rdx, qword[rbp - 144]
        je mini_driver_LBB10_110
        mov qword[rbp - 88], rdx
        test rdx, rdx
        je mini_driver_LBB10_41
        inc qword[rbp - 184]
        cmp ecx, 65535
        je mini_driver_LBB10_44
        mov rcx, qword[rbp - 184]
        cmp rcx, qword[rbp - 144]
        je mini_driver_LBB10_112
mini_driver_LBB10_44:
        mov rcx, qword[rbp - 64]
        add rcx, r10
        add rcx, qword[rbp - 160]
        lea rbx, [rax + rcx]
        add rbx, 46
        lea r14, [rbp - 168]
        jmp mini_driver_LBB10_45
mini_driver_LBB10_41:
        mov rbx, qword[rbp - 192]
        xor eax, eax
        mov qword[rbp - 184], rax
mini_driver_LBB10_45:
        mov rdi, r14
        mov rsi, rbx
        mov rdx, qword[rbp - 120]
        call header_seek
        test eax, eax
        mov qword[rbp - 96], rbx
        jne mini_driver_LBB10_46
        mov rdi, r14
        lea rsi, [rbp - 344]
        call unzlocal_getLong
        test eax, eax
        je mini_driver_LBB10_48
mini_driver_LBB10_46:
        mov dword[rbp - 136], 0
mini_driver_LBB10_49:
        mov rdi, r14
        lea rsi, [rbp - 336]
        call unzlocal_getShort
        mov dword[rbp - 56], eax
        mov rdi, r14
        lea rsi, [rbp - 328]
        call unzlocal_getShort
        mov dword[rbp - 112], eax
        mov rdi, r14
        lea rsi, [rbp - 320]
        call unzlocal_getShort
        mov ebx, eax
        mov rdi, r14
        lea rsi, [rbp - 312]
        call unzlocal_getShort
        mov dword[rbp - 160], eax
        mov rdi, r14
        lea rsi, [rbp - 304]
        call unzlocal_getLong
        mov r12d, eax
        mov rdi, qword[rbp - 304]
        lea rsi, [rbp - 224]
        call unzlocal_DosDateToTmuDate
        mov rdi, r14
        lea rsi, [rbp - 296]
        call unzlocal_getLong
        mov dword[rbp - 152], eax
        mov rdi, r14
        lea rsi, [rbp - 288]
        call unzlocal_getLong
        mov dword[rbp - 80], eax
        mov rdi, r14
        lea rsi, [rbp - 280]
        call unzlocal_getLong
        mov dword[rbp - 104], eax
        mov rdi, r14
        lea rsi, [rbp - 272]
        call unzlocal_getShort
        mov r15d, eax
        mov rdi, r14
        lea rsi, [rbp - 264]
        call unzlocal_getShort
        mov r13d, eax
        or r13d, r15d
        mov rdi, r14
        lea rsi, [rbp - 256]
        call unzlocal_getShort
        mov dword[rbp - 64], eax
        mov rdi, r14
        lea rsi, [rbp - 248]
        call unzlocal_getShort
        mov r15d, eax
        or r15d, dword[rbp - 64]
        or r15d, r13d
        mov rdi, r14
        lea rsi, [rbp - 240]
        call unzlocal_getShort
        mov dword[rbp - 64], eax
        mov rdi, r14
        lea rsi, [rbp - 232]
        call unzlocal_getLong
        mov r13d, eax
        or r13d, dword[rbp - 64]
        or r13d, r15d
        mov rdi, r14
        lea rsi, [rbp - 128]
        call unzlocal_getLong
        or eax, r13d
        jne mini_driver_LBB10_112
        mov eax, dword[rbp - 112]
        or eax, dword[rbp - 56]
        or ebx, dword[rbp - 160]
        or ebx, eax
        or r12d, dword[rbp - 152]
        or r12d, dword[rbp - 80]
        or r12d, ebx
        or r12d, dword[rbp - 104]
        jne mini_driver_LBB10_112
        cmp byte[rbp - 136], 0
        je mini_driver_LBB10_112
        mov rax, qword[rbp - 96]
        cmp rax, qword[rbp - 72]
        jne mini_driver_LBB10_112
        cmp dword[rbp - 168], 46
        jne mini_driver_LBB10_112
        mov rax, qword[rbp - 272]
        mov qword[rbp - 64], rax
        add rax, -4096
        cmp rax, -4095
        jb mini_driver_LBB10_112
        mov rdi, qword[rbp - 264]
        mov rdx, qword[rbp - 256]
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 64]
        lea rsi, [rcx + rax]
        add rsi, 46
        mov qword[rbp - 160], rdx
        lea rax, [rdi + rdx]
        add rax, rsi
        mov qword[rbp - 152], rax
        cmp rax, qword[rbp - 120]
        ja mini_driver_LBB10_112
        mov rax, qword[rbp - 320]
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 312]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 304]
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 296]
        mov qword[rbp - 104], rax
        mov r12, qword[rbp - 288]
        mov r13, qword[rbp - 280]
        mov rbx, qword[rbp - 248]
        mov r14, qword[rbp - 232]
        mov r15, qword[rbp - 128]
        lea rax, [zip_extra_len]
        mov dword[rax], edi
        test edi, edi
        mov qword[rbp - 112], rdi
        je mini_driver_LBB10_58
        mov edx, edi
        lea rdi, [zip_extra]
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB10_112
mini_driver_LBB10_58:
        mov qword[rbp - 336], r13
        mov qword[rbp - 328], r12
        mov qword[rbp - 320], r15
        mov eax, 4294967295
        cmp r13, rax
        mov r13d, 4294967295
        sete al
        cmp r12, r13
        sete cl
        or cl, al
        cmp r15, r13
        sete al
        cmp rbx, 65535
        sete r12b
        or r12b, al
        or r12b, cl
        cmp r12b, 1
        jne mini_driver_LBB10_72
        push 1
        pop rdi
        lea rsi, [rbp - 128]
        call find_extra
        test rax, rax
        je mini_driver_LBB10_112
        mov ecx, dword[rbp - 128]
        xor edx, edx
mini_driver_LBB10_61:
        cmp rdx, 3
        je mini_driver_LBB10_67
        cmp qword[rbp + 8*rdx - 336], r13
        jne mini_driver_LBB10_66
        cmp ecx, 8
        jb mini_driver_LBB10_112
        mov rsi, qword[rax]
        mov rdi, rsi
        shr rdi, 32
        jne mini_driver_LBB10_112
        mov qword[rbp + 8*rdx - 336], rsi
        add rax, 8
        add ecx, -8
mini_driver_LBB10_66:
        inc rdx
        jmp mini_driver_LBB10_61
mini_driver_LBB10_72:
        test rbx, rbx
        je mini_driver_LBB10_73
        jmp mini_driver_LBB10_112
mini_driver_LBB10_67:
        mov dword[rbp - 128], ecx
        cmp rbx, 65535
        jne mini_driver_LBB10_70
        cmp ecx, 4
        jb mini_driver_LBB10_112
        mov ebx, dword[rax]
mini_driver_LBB10_70:
        test rbx, rbx
        jne mini_driver_LBB10_112
        mov r15, qword[rbp - 320]
mini_driver_LBB10_73:
        cmp r15, qword[rbp - 192]
        jae mini_driver_LBB10_112
        mov rax, qword[rbp - 72]
        lea rsi, [rax + 46]
        lea rax, [members]
        mov r13, qword[rax]
        imul rbx, qword[rbp - 88], 8232
        lea rdi, [rbx + r13]
        add rdi, 33
        mov byte[rdi - 5], r12b
        mov rcx, qword[rbp - 64]
        mov word[rdi - 13], cx
        mov byte[rdi - 6], 0
        mov eax, dword[rbp - 328]
        mov dword[rdi - 29], eax
        mov eax, dword[rbp - 336]
        mov dword[rdi - 25], eax
        mov dword[rdi - 33], r15d
        movzx edx, cx
        mov qword[rbp - 96], rdi
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB10_112
        lea rdx, [rbx + r13]
        add rdx, 20
        movzx r8d, word[rdx]
        movzx r12d, r8w
        lea rsi, [r13 + rbx]
        mov byte[r12 + rsi + 33], 0
        mov rax, qword[rbp - 136]
        mov dword[rdx + 9], eax
        mov rax, qword[rbp - 104]
        mov dword[rdx - 8], eax
        mov rax, qword[rbp - 56]
        mov word[rdx - 4], ax
        mov rax, qword[rbp - 80]
        mov word[rdx - 2], ax
        mov eax, r14d
        shr eax, 16
        and eax, 61440
        mov word[rdx + 4], ax
        and r14b, 16
        cmp byte[r12 + rsi + 32], 47
        movzx eax, r14b
        push 16
        pop rcx
        cmove eax, ecx
        mov byte[rdx + 6], al
        and word[rdx + 2], 0
        mov rax, qword[rbp - 200]
        lea r15, [rax + r13]
        xor eax, eax
        mov rcx, rbx
mini_driver_LBB10_76:
        cmp r12, rax
        je mini_driver_LBB10_80
        cmp byte[r15 + rax], 0
        lea rax, [rax + 1]
        jne mini_driver_LBB10_76
        jmp mini_driver_LBB10_78
mini_driver_LBB10_80:
        mov r14, r13
        mov rbx, rsi
        mov qword[rbp - 104], rcx
        mov qword[rbp - 80], rdx
        bt dword[rbp - 56], 11
        jb mini_driver_LBB10_81
        mov edi, 28789
        lea rsi, [rbp - 128]
        call find_extra
        test rax, rax
        je mini_driver_LBB10_88
        mov r13, rax
        mov eax, dword[rbp - 128]
        cmp eax, 5
        jbe mini_driver_LBB10_88
        lea esi, [rax - 5]
        cmp esi, 4095
        ja mini_driver_LBB10_88
        cmp byte[r13], 1
        jne mini_driver_LBB10_88
        mov ecx, r12d
        dec ecx
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], 47
        sete cl
        cmp byte[r13 + rax - 1], 47
        setne al
        cmp cl, al
        je mini_driver_LBB10_88
        mov rdi, r13
        add rdi, 5
        mov qword[rbp - 96], rdi
        mov dword[rbp - 56], esi
        call mini_utf8
        test eax, eax
        jne mini_driver_LBB10_88
        xor eax, eax
        push -1
        pop rcx
mini_driver_LBB10_98:
        cmp r12, rax
        je mini_driver_LBB10_99
        mov edx, ecx
        shr edx, 8
        xor cl, byte[r15 + rax]
        movzx ecx, cl
        lea rsi, [crc32_table]
        xor edx, dword[rsi + 4*rcx]
        inc rax
        mov ecx, edx
        jmp mini_driver_LBB10_98
mini_driver_LBB10_81:
        mov rdi, qword[rbp - 96]
        mov esi, r12d
        mov r15d, r8d
        call mini_utf8
        mov r8d, r15d
        test eax, eax
        mov r10, qword[rbp - 112]
        mov rsi, qword[rbp - 80]
        mov rcx, qword[rbp - 104]
        mov r13, r14
        jne mini_driver_LBB10_78
mini_driver_LBB10_82:
        add r13, qword[rbp - 176]
        xor eax, eax
        mov rdx, qword[rbp - 88]
        mov rdi, qword[rbp - 96]
mini_driver_LBB10_83:
        cmp r12, rax
        je mini_driver_LBB10_84
        mov cl, byte[rdi + rax]
        mov byte[r13 + rax], cl
        inc rax
        jmp mini_driver_LBB10_83
mini_driver_LBB10_48:
        cmp qword[rbp - 344], 33639248
        sete al
        mov dword[rbp - 136], eax
        jmp mini_driver_LBB10_49
mini_driver_LBB10_84:
        mov byte[r12 + rbx + 4129], 0
        mov word[rsi + 2], r8w
        jmp mini_driver_LBB10_85
mini_driver_LBB10_99:
        xor ecx, dword[r13 + 1]
        cmp ecx, -1
        mov r8d, dword[rbp - 56]
        je mini_driver_LBB10_100
mini_driver_LBB10_88:
        xor eax, eax
        xor ecx, ecx
        mov r10, qword[rbp - 112]
mini_driver_LBB10_89:
        mov esi, ecx
        cmp r12, rax
        je mini_driver_LBB10_108
        mov dl, byte[r15 + rax]
        test dl, dl
        js mini_driver_LBB10_102
        cmp ecx, 4094
        jbe mini_driver_LBB10_107
        jmp mini_driver_LBB10_92
mini_driver_LBB10_102:
        movzx edx, dl
        and edx, 127
        lea rdi, [cp437]
        movzx edx, word[rdi + 2*rdx]
        cmp dx, 2048
        mov edi, ecx
        sbb edi, -1
        add edi, 2
        cmp edi, 4095
        ja mini_driver_LBB10_92
        lea edi, [rcx + 1]
        cmp dx, 2048
        jb mini_driver_LBB10_105
        movzx r9d, dx
        mov r8d, r9d
        shr r8d, 12
        or r8b, -32
        shr r9d, 6
        and r9b, 63
        or r9b, -128
        add ecx, 2
        mov edi, edi
        mov byte[rdi + rbx + 4129], r9b
        mov edi, ecx
        jmp mini_driver_LBB10_106
mini_driver_LBB10_105:
        mov r8d, edx
        shr r8d, 6
        or r8b, -64
mini_driver_LBB10_106:
        lea rcx, [rsi + rbx]
        add rcx, 4129
        mov byte[rcx], r8b
        and dl, 63
        or dl, -128
        mov ecx, edi
mini_driver_LBB10_107:
        mov esi, ecx
        mov byte[rsi + rbx + 4129], dl
        inc ecx
        inc rax
        jmp mini_driver_LBB10_89
mini_driver_LBB10_108:
        mov byte[rsi + rbx + 4129], 0
        mov rax, qword[rbp - 80]
        mov word[rax + 2], cx
        jmp mini_driver_LBB10_79
mini_driver_LBB10_92:
        mov rcx, qword[rbp - 104]
        mov r13, r14
mini_driver_LBB10_78:
        lea rdi, [rcx + r13]
        add rdi, 4129
        lea rsi, [mini_driver_L_str_19]
        call mini_copy
        mov r10, qword[rbp - 112]
mini_driver_LBB10_79:
        mov rdx, qword[rbp - 88]
mini_driver_LBB10_85:
        inc rdx
        mov eax, 8232
        add qword[rbp - 200], rax
        add qword[rbp - 176], rax
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 152]
        mov qword[rbp - 72], rcx
        mov ecx, dword[rbp - 44]
        lea r14, [rbp - 168]
        jmp mini_driver_LBB10_39
mini_driver_LBB10_100:
        mov r12d, r8d
        mov r10, qword[rbp - 112]
        mov rsi, qword[rbp - 80]
        mov r13, r14
        jmp mini_driver_LBB10_82
mini_driver_LBB10_110:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 120]
        jne mini_driver_LBB10_112
        lea rax, [entry_count]
        mov ecx, dword[rbp - 44]
        mov dword[rax], ecx
        xor ecx, ecx
        jmp mini_driver_LBB10_113
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
mini_driver_LBB11_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne mini_driver_LBB11_1
        pop rbp
        ret
mini_destination:
        lea rcx, [output_path]
        cmp byte[rcx], 47
        je mini_driver_LBB12_3
        cmp byte[rcx + 1], 58
        push 1
        pop rax
        jne mini_driver_LBB12_4
        cmp byte[rcx + 2], 47
        jne mini_driver_LBB12_4
mini_driver_LBB12_3:
        push rbp
        mov rbp, rsp
        lea rdi, [output_path]
        call directory_exists
        xor eax, 1
        pop rbp
mini_driver_LBB12_4:
        ret
unzlocal_DosDateToTmuDate:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shr eax, 16
        and eax, 31
        mov dword[rsi + 12], eax
        mov eax, edi
        shr eax, 21
        and eax, 15
        dec eax
        mov dword[rsi + 16], eax
        mov eax, edi
        shr eax, 25
        add eax, 1980
        mov dword[rsi + 20], eax
        mov eax, edi
        shr eax, 11
        and eax, 31
        mov dword[rsi + 8], eax
        mov eax, edi
        shr eax, 5
        and eax, 63
        mov dword[rsi + 4], eax
        add edi, edi
        and edi, 62
        mov dword[rsi], edi
        pop rbp
        ret
unzlocal_CheckCurrentFileCoherencyHeader:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rcx
        mov r15, rdx
        mov r14, rsi
        and dword[rsi], 0
        mov r12, rdi
        and qword[rdx], 0
        and dword[rcx], 0
        mov rdx, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov rsi, qword[r12 + 32]
        add rsi, qword[r12 + 208]
        call header_seek
        test eax, eax
        je mini_driver_LBB14_2
        push -1
        pop rax
        jmp mini_driver_LBB14_28
mini_driver_LBB14_2:
        mov qword[rbp - 88], r15
        mov qword[rbp - 96], r14
        mov qword[rbp - 104], rbx
        mov rdi, qword[r12 + 8]
        lea rbx, [rbp - 120]
        mov rsi, rbx
        call unzlocal_getLong
        mov dword[rbp - 60], eax
        mov rax, qword[rbx]
        mov qword[rbp - 80], rax
        mov rdi, qword[r12 + 8]
        lea r13, [rbp - 48]
        mov rsi, r13
        call unzlocal_getShort
        mov ebx, eax
        mov rdi, qword[r12 + 8]
        lea rsi, [rbp - 56]
        call unzlocal_getShort
        mov r15d, eax
        mov rdi, qword[r12 + 8]
        mov rsi, r13
        call unzlocal_getShort
        push -1
        pop r14
        push -103
        pop rcx
        mov r13d, r14d
        test eax, eax
        je mini_driver_LBB14_3
mini_driver_LBB14_7:
        mov rdi, qword[r12 + 8]
        lea r15, [rbp - 48]
        mov rsi, r15
        call unzlocal_getLong
        mov ebx, eax
        mov rdi, qword[r12 + 8]
        mov rsi, r15
        call unzlocal_getLong
        mov r15d, r14d
        test eax, eax
        jne mini_driver_LBB14_11
        xor r15d, r15d
        neg ebx
        sbb r15d, r15d
        or r15d, r13d
        jne mini_driver_LBB14_11
        mov rax, qword[rbp - 48]
        mov r15d, 0
        cmp rax, qword[r12 + 112]
        je mini_driver_LBB14_11
        xor r15d, r15d
        test byte[rbp - 56], 8
        push -103
        pop rax
        cmove r15d, eax
mini_driver_LBB14_11:
        mov rdi, qword[r12 + 8]
        lea rsi, [rbp - 48]
        call unzlocal_getLong
        mov ebx, r14d
        test eax, eax
        je mini_driver_LBB14_12
mini_driver_LBB14_17:
        mov rdi, qword[r12 + 8]
        lea rsi, [rbp - 48]
        call unzlocal_getLong
        test eax, eax
        je mini_driver_LBB14_18
mini_driver_LBB14_23:
        mov rdi, qword[r12 + 8]
        lea rsi, [rbp - 72]
        call unzlocal_getShort
        test eax, eax
        je mini_driver_LBB14_25
        push -1
        pop r14
        mov r15, qword[rbp - 72]
        jmp mini_driver_LBB14_27
mini_driver_LBB14_3:
        xor eax, eax
        mov rdx, qword[rbp - 80]
        cmp rdx, 67324752
        cmovne eax, ecx
        or ebx, dword[rbp - 60]
        or ebx, r15d
        push -1
        pop r13
        cmove r13d, eax
        jne mini_driver_LBB14_7
        cmp rdx, 67324752
        jne mini_driver_LBB14_7
        mov rax, qword[rbp - 48]
        mov r13d, ecx
        cmp rax, qword[r12 + 96]
        jne mini_driver_LBB14_7
        xor ecx, ecx
        test rax, -9
        push -103
        pop r13
        cmove r13d, ecx
        jmp mini_driver_LBB14_7
mini_driver_LBB14_12:
        test r15d, r15d
        jne mini_driver_LBB14_13
        mov rax, qword[rbp - 48]
        mov ecx, 4294967295
        mov ebx, r15d
        cmp rax, rcx
        je mini_driver_LBB14_17
        xor ebx, ebx
        cmp rax, qword[r12 + 120]
        je mini_driver_LBB14_17
        xor ebx, ebx
        test byte[rbp - 56], 8
        push -103
        pop rax
        cmove ebx, eax
        jmp mini_driver_LBB14_17
mini_driver_LBB14_18:
        test ebx, ebx
        jne mini_driver_LBB14_19
        mov rax, qword[rbp - 48]
        mov ecx, 4294967295
        mov r14d, ebx
        cmp rax, rcx
        je mini_driver_LBB14_23
        xor r14d, r14d
        cmp rax, qword[r12 + 128]
        je mini_driver_LBB14_23
        xor r14d, r14d
        test byte[rbp - 56], 8
        push -103
        pop rax
        cmove r14d, eax
        jmp mini_driver_LBB14_23
mini_driver_LBB14_25:
        mov r15, qword[rbp - 72]
        test r14d, r14d
        jne mini_driver_LBB14_27
        xor eax, eax
        cmp r15, qword[r12 + 136]
        push -103
        pop r14
        cmove r14d, eax
mini_driver_LBB14_27:
        mov r13, qword[rbp - 96]
        add dword[r13], r15d
        mov rdi, qword[r12 + 8]
        lea rbx, [rbp - 112]
        mov rsi, rbx
        call unzlocal_getShort
        mov ecx, eax
        xor eax, eax
        neg ecx
        sbb eax, eax
        or eax, r14d
        mov rcx, qword[r12 + 208]
        add rcx, r15
        add rcx, 30
        mov rdx, qword[rbp - 88]
        mov qword[rdx], rcx
        mov ecx, dword[rbx]
        mov rdx, qword[rbp - 104]
        mov dword[rdx], ecx
        add dword[r13], ecx
mini_driver_LBB14_28:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB14_13:
        mov ebx, r15d
        jmp mini_driver_LBB14_17
mini_driver_LBB14_19:
        mov r14d, ebx
        jmp mini_driver_LBB14_23
find_extra:
        push rbp
        mov rbp, rsp
        lea rax, [zip_extra_len]
        mov edx, dword[rax]
        lea rcx, [zip_extra]
        xor eax, eax
mini_driver_LBB15_1:
        cmp edx, 4
        jb mini_driver_LBB15_5
        movzx r8d, word[rcx + 2]
        lea r9d, [rdx - 4]
        cmp r9d, r8d
        jb mini_driver_LBB15_5
        cmp word[rcx], di
        je mini_driver_LBB15_4
        add rcx, r8
        add rcx, 4
        add r8, 4
        sub edx, r8d
        jmp mini_driver_LBB15_1
mini_driver_LBB15_4:
        mov dword[rsi], r8d
        add rcx, 4
        mov rax, rcx
mini_driver_LBB15_5:
        pop rbp
        ret
header_seek:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, rdx
        mov edx, dword[rdi + 4]
        mov dword[rdi], edx
        push -1
        pop rbx
        sub rax, rsi
        jb mini_driver_LBB16_5
        cmp edx, 46
        ja mini_driver_LBB16_5
        cmp rax, rdx
        jb mini_driver_LBB16_5
        mov r14, rdi
        lea rdi, [header]
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB16_5
        and dword[r14], 0
        xor ebx, ebx
mini_driver_LBB16_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
unzlocal_getLong:
        mov r10d, dword[rdi]
        mov r11d, dword[rdi + 4]
        push -1
        pop rax
        cmp r11d, r10d
        jne mini_driver_LBB17_3
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        xor edi, edi
        jmp mini_driver_LBB17_2
mini_driver_LBB17_3:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea r8d, [r10 + 1]
        mov dword[rdi], r8d
        lea rbx, [header]
        mov cl, byte[rbx + r10]
        cmp r11d, r8d
        jne mini_driver_LBB17_5
        xor edx, edx
        xor r8d, r8d
        jmp mini_driver_LBB17_7
mini_driver_LBB17_5:
        lea edx, [r10 + 2]
        mov dword[rdi], edx
        mov r8d, r8d
        mov r8b, byte[rbx + r8]
        cmp r11d, edx
        jne mini_driver_LBB17_8
        xor edx, edx
mini_driver_LBB17_7:
        xor r9d, r9d
mini_driver_LBB17_9:
        xor edi, edi
mini_driver_LBB17_11:
        pop rbx
        pop r14
        pop rbp
mini_driver_LBB17_2:
        movzx r8d, r8b
        shl r8d, 8
        movzx ecx, cl
        or rcx, r8
        movzx edx, dl
        shl edx, 16
        or rdx, rcx
        or rdx, r9
        xor ecx, ecx
        test dil, dil
        cmovne rcx, rdx
        mov qword[rsi], rcx
        ret
mini_driver_LBB17_8:
        lea r14d, [r10 + 3]
        mov dword[rdi], r14d
        mov edx, edx
        mov dl, byte[rbx + rdx]
        xor r9d, r9d
        cmp r11d, r14d
        je mini_driver_LBB17_9
        add r10d, 4
        mov dword[rdi], r10d
        mov eax, r14d
        movzx r9d, byte[rbx + rax]
        shl r9d, 24
        mov dil, 1
        xor eax, eax
        jmp mini_driver_LBB17_11
unzlocal_getShort:
        mov edx, dword[rdi]
        mov r9d, dword[rdi + 4]
        push -1
        pop rax
        cmp r9d, edx
        jne mini_driver_LBB18_3
        xor ecx, ecx
        jmp mini_driver_LBB18_2
mini_driver_LBB18_3:
        lea r8d, [rdx + 1]
        mov dword[rdi], r8d
        xor ecx, ecx
        cmp r9d, r8d
        je mini_driver_LBB18_2
        push rbp
        mov rbp, rsp
        lea rax, [header]
        movzx r9d, byte[rax + rdx]
        lea ecx, [rdx + 2]
        mov dword[rdi], ecx
        mov ecx, r8d
        movzx ecx, byte[rax + rcx]
        shl ecx, 8
        or rcx, r9
        xor eax, eax
        pop rbp
mini_driver_LBB18_2:
        mov qword[rsi], rcx
        ret
descriptor_matches:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, dword[rsi + 12]
        jne mini_driver_LBB19_1
        mov eax, dword[rsi + 4]
        test edx, edx
        je mini_driver_LBB19_5
        cmp qword[rdi + 4], rax
        jne mini_driver_LBB19_1
        mov eax, dword[rsi + 8]
        cmp qword[rdi + 12], rax
        jmp mini_driver_LBB19_7
mini_driver_LBB19_5:
        cmp dword[rdi + 4], eax
        jne mini_driver_LBB19_1
        mov eax, dword[rdi + 8]
        cmp eax, dword[rsi + 8]
mini_driver_LBB19_7:
        sete al
        jmp mini_driver_LBB19_8
mini_driver_LBB19_1:
        xor eax, eax
mini_driver_LBB19_8:
        movzx eax, al
        pop rbp
        ret
mymkdir:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rsi, rdi
        lea rbx, [local_name]
        mov rdi, rbx
        call join_path
        mov rdi, rbx
        call directory_exists
        xor ebx, ebx
        test eax, eax
        jne mini_driver_LBB20_3
        lea rdx, [local_name]
        xor ebx, ebx
        push 11
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je mini_driver_LBB20_3
        lea rdi, [local_name]
        call directory_exists
        mov ebx, eax
        dec ebx
mini_driver_LBB20_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
join_path:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        lea rsi, [output_path]
        call mini_copy
        mov rdi, r14
        call length
        cdqe
        cmp byte[r14 + rax - 1], 47
        je mini_driver_LBB21_2
        lea ecx, [rax + 1]
        mov byte[r14 + rax], 47
        movsxd rax, ecx
mini_driver_LBB21_2:
        add r14, rax
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp mini_copy
directory_exists:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rsi, rdi
        push 8
        pop rdi
        lea rbx, [rbp - 80]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        sete al
        mov ecx, dword[rbx + 8]
        and ecx, 16
        shr ecx, 4
        and cl, al
        movzx eax, cl
        add rsp, 72
        pop rbx
        pop rbp
        ret
mini_copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
mini_driver_LBB23_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne mini_driver_LBB23_1
        pop rbp
        ret
strcmpcasenosensitive_internal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
        push -1
        pop rdx
mini_driver_LBB24_1:
        movzx r9d, byte[rdi + rcx]
        lea r8d, [r9 - 97]
        lea r10d, [r9 - 32]
        cmp r8b, 26
        movzx r8d, r10b
        cmovae r8d, r9d
        movzx r10d, byte[rsi + rcx]
        lea r9d, [r10 - 97]
        lea r11d, [r10 - 32]
        cmp r9b, 26
        movzx r9d, r11b
        cmovae r9d, r10d
        test r8b, r8b
        je mini_driver_LBB24_2
        test r9b, r9b
        je mini_driver_LBB24_7
        cmp r8b, r9b
        jl mini_driver_LBB24_5
        inc rcx
        cmp r8b, r9b
        jle mini_driver_LBB24_1
        jmp mini_driver_LBB24_7
mini_driver_LBB24_2:
        xor eax, eax
        neg r9b
        sbb eax, eax
        jmp mini_driver_LBB24_7
mini_driver_LBB24_5:
        mov eax, edx
mini_driver_LBB24_7:
        pop rbp
        ret
show_path:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 63
        pop rdx
        lea rax, [local_name]
mini_driver_LBB25_1:
        cmp rcx, 4095
        je mini_driver_LBB25_4
        mov sil, byte[rdi + rcx]
        test sil, sil
        je mini_driver_LBB25_4
        cmp sil, 127
        movzx r8d, sil
        cmove r8d, edx
        cmp sil, 32
        cmovb r8d, edx
        mov byte[rax + rcx], r8b
        inc rcx
        jmp mini_driver_LBB25_1
mini_driver_LBB25_4:
        mov byte[rax + rcx], 0
        mov rdi, rax
        pop rbp
        jmp send_text
number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r10d, edx
        xor r9d, r9d
        lea r11, [mini_driver_L_str_18]
mini_driver_LBB26_1:
        mov rax, rsi
        xor edx, edx
        div r10
        mov dl, byte[rdx + r11]
        mov ebx, r9d
        inc r9d
        mov byte[rbp + rbx - 32], dl
        cmp rsi, r10
        mov rsi, rax
        jae mini_driver_LBB26_1
        jmp mini_driver_LBB26_2
mini_driver_LBB26_7:
        mov byte[rdi], r8b
        inc rdi
        dec ecx
mini_driver_LBB26_2:
        cmp ecx, r9d
        ja mini_driver_LBB26_7
        mov ecx, r9d
        mov rax, rcx
mini_driver_LBB26_4:
        sub rax, 1
        jb mini_driver_LBB26_6
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp mini_driver_LBB26_4
mini_driver_LBB26_6:
        mov rax, rdi
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16
bad_archive:
        db 77,105,110,105,85,110,122,58,32,99,97,110,110,111,116,32,111,112,101,110,32,90,73,80,32,97,114,99,104,105,118,101,46,10,0
mini_driver_L_str_1:
        db 32,76,101,110,103,116,104,32,32,77,101,116,104,111,100,32,32,32,83,105,122,101,32,32,82,97,116,105,111,32,32,32,68,97,116,101,32,32,32,32,84,105,109,101,32,32,32,67,82,67,45,51,50,32,32,32,32,32,78,97,109,101,10,0
mini_driver_L_str_2:
        db 32,45,45,45,45,45,45,32,32,45,45,45,45,45,45,32,32,32,45,45,45,45,32,32,45,45,45,45,45,32,32,32,45,45,45,45,32,32,32,32,45,45,45,45,32,32,32,45,45,45,45,45,45,32,32,32,32,32,45,45,45,45,10,0
mini_driver_L_str_3:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,101,116,67,117,114,114,101,110,116,70,105,108,101,73,110,102,111,10,0
mini_driver_L_str_4:
        db 83,116,111,114,101,100,0
mini_driver_L_str_5:
        db 68,101,102,108,58,78,0
mini_driver_L_str_6:
        db 68,101,102,108,58,88,0
mini_driver_L_str_7:
        db 68,101,102,108,58,70,0
mini_driver_L_str_8:
        db 85,110,107,110,46,32,0
mini_driver_L_str_10:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,111,84,111,78,101,120,116,70,105,108,101,10,0
mini_driver_L_str_11:
        db 102,105,108,101,32,37,115,32,110,111,116,32,102,111,117,110,100,32,105,110,32,116,104,101,32,122,105,112,102,105,108,101,10,0
mini_driver_L_str_12:
        db 1 dup 0
        align 16
help:
        db 85,115,97,103,101,58,32,109,105,110,105,117,110,122,32,91,45,101,120,118,108,111,93,32,91,45,112,32,112,97,115,115,119,111,114,100,93,32,102,105,108,101,46,122,105,112,32,91,109,101,109,98,101,114,93,32,91,45,100,32,100,105,114,101,99,116,111,114,121,93,10,45,101,32,102,108,97,116,116,101,110,32,112,97,116,104,115,44,32,45,120,32,114,101,116,97,105,110,32,112,97,116,104,115,44,32,45,118,47,45,108,32,108,105,115,116,44,32,45,111,32,111,118,101,114,119,114,105,116,101,10,0
mini_driver_L_str_13:
        db 46,122,105,112,0
        align 16
missing:
        db 77,105,110,105,85,110,122,58,32,109,101,109,98,101,114,32,110,111,116,32,102,111,117,110,100,46,10,0
        align 16
failed_msg:
        db 77,105,110,105,85,110,122,58,32,101,120,116,114,97,99,116,105,111,110,32,102,97,105,108,101,100,46,32,67,104,101,99,107,32,109,101,109,98,101,114,44,32,112,97,115,115,119,111,114,100,32,97,110,100,32,100,101,115,116,105,110,97,116,105,111,110,46,10,0
mini_driver_L_str_14:
        db 82,101,112,108,97,99,101,32,0
mini_driver_L_str_15:
        db 63,32,91,121,93,101,115,44,32,91,110,93,111,44,32,91,97,93,108,108,58,32,0
mini_driver_L_str_16:
        db 10,0
mini_driver_L_str_17:
        db 69,120,116,114,97,99,116,105,110,103,32,0
mini_driver_L_str_18:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
        align 16
cp437:
        dw 199
        dw 252
        dw 233
        dw 226
        dw 228
        dw 224
        dw 229
        dw 231
        dw 234
        dw 235
        dw 232
        dw 239
        dw 238
        dw 236
        dw 196
        dw 197
        dw 201
        dw 230
        dw 198
        dw 244
        dw 246
        dw 242
        dw 251
        dw 249
        dw 255
        dw 214
        dw 220
        dw 162
        dw 163
        dw 165
        dw 8359
        dw 402
        dw 225
        dw 237
        dw 243
        dw 250
        dw 241
        dw 209
        dw 170
        dw 186
        dw 191
        dw 8976
        dw 172
        dw 189
        dw 188
        dw 161
        dw 171
        dw 187
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 945
        dw 223
        dw 915
        dw 960
        dw 931
        dw 963
        dw 181
        dw 964
        dw 934
        dw 920
        dw 937
        dw 948
        dw 8734
        dw 966
        dw 949
        dw 8745
        dw 8801
        dw 177
        dw 8805
        dw 8804
        dw 8992
        dw 8993
        dw 247
        dw 8776
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8319
        dw 178
        dw 9632
        dw 160
mini_driver_L_str_19:
        db 91,78,97,109,101,32,117,110,97,118,97,105,108,97,98,108,101,93,0
virtual at ZIP_CLI_BSS

end virtual

; Shared input adapter from user/unz/extract.inc.
inflate_source_byte:
        mov     eax, [buffer_at]
        cmp     eax, [buffer_end]
        jb      .buffered
        mov     esi, [stream_at]
        mov     edx, [stream_end]
        sub     edx, esi
        jz      zip_error
        mov     eax, CHUNK_BYTES
        cmp     edx, eax
        cmova   edx, eax
        add     [stream_at], edx
        mov     [buffer_end], edx
        lea     rdi, [zip_input]
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
if defined ZIP_PASSWORD
        test    byte [rbp+member_flags],1
        jz      .buffered
        call    mini_decrypt_buffer
end if
.buffered:
        lea     rdx, [zip_input]
        movzx   ecx, byte [rdx + rax]
        inc     eax
        mov     [buffer_at], eax
        mov     eax, ecx
        ret
