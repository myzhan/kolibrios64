; Generated native x86-64 assembly.
fs_free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je v2_LBB0_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp native_call
v2_LBB0_1:
        pop rbp
        ret
fs_get_full_path:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        mov edi, 4096
        call allocate
        test rax, rax
        je v2_LBB1_3
        mov rbx, rax
        mov rdi, r14
        mov rsi, rax
        call full_path
        test eax, eax
        jns v2_LBB1_4
        mov rdi, rbx
        call fs_free
v2_LBB1_3:
        xor ebx, ebx
v2_LBB1_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
full_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r15, rdi
        push -1
        pop r14
        test rdi, rdi
        je v2_LBB3_5
        mov rdi, r15
        call volume_path
        xor r12d, r12d
        test eax, eax
        jne v2_LBB3_11
        movzx eax, byte[r15]
        cmp eax, 47
        je v2_LBB3_11
        cmp eax, 46
        jne v2_LBB3_5
        cmp byte[r15 + 1], 47
        je v2_LBB3_11
v2_LBB3_5:
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        lea rcx, [rax - 1]
        cmp rcx, 4094
        ja v2_LBB3_17
v2_LBB3_6:
        mov r12, rax
        sub rax, 1
        jb v2_LBB3_7
        cmp byte[rbx + r12 - 1], 47
        jne v2_LBB3_6
        jmp v2_LBB3_9
v2_LBB3_7:
        xor r12d, r12d
v2_LBB3_9:
        test r15, r15
        je v2_LBB3_10
v2_LBB3_11:
        mov eax, r12d
v2_LBB3_12:
        mov cl, byte[r15]
        test cl, cl
        je v2_LBB3_15
        cmp rax, 4095
        je v2_LBB3_17
        inc r15
        mov byte[rbx + rax], cl
        inc rax
        jmp v2_LBB3_12
v2_LBB3_15:
        mov r14d, eax
        jmp v2_LBB3_16
v2_LBB3_10:
        mov rdi, rbx
        call volume_path
        lea eax, [2*rax + 1]
        cmp eax, r12d
        sbb r12d, 0
        mov r14d, r12d
v2_LBB3_16:
        mov eax, r14d
        mov byte[rbx + rax], 0
v2_LBB3_17:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fs_get_entries_count:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call fs_get_full_path
        mov rbx, rax
        test rax, rax
        je v2_LBB4_1
        mov rdi, rbx
        call count_entries
        mov r14, rax
        jmp v2_LBB4_3
v2_LBB4_1:
        push -1
        pop r14
v2_LBB4_3:
        mov rdi, rbx
        call fs_free
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
count_entries:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rdx, rdi
        push 11
        pop rdi
        push 33
        pop rsi
        lea rbx, [rbp - 40]
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov ecx, dword[rbx + 8]
        test rax, rax
        push -1
        pop rax
        cmovns rax, rcx
        add rsp, 40
        pop rbx
        pop rbp
        ret
fs_get_dir_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call fs_get_full_path
        test rax, rax
        je v2_LBB6_1
        mov rbx, rax
        mov rdi, rax
        call count_entries
        test rax, rax
        js v2_LBB6_8
        mov r15, rax
        imul rdi, rax, 304
        add rdi, 32
        call allocate
        test rax, rax
        je v2_LBB6_8
        mov r14, rax
        push 11
        pop rdi
        push 33
        pop rsi
        mov rdx, rbx
        mov rcx, rax
        mov r8, r15
        xor r9d, r9d
        call native_call
        test rax, rax
        js v2_LBB6_7
        mov eax, dword[r14 + 4]
        cmp r15, rax
        jne v2_LBB6_7
        mov eax, dword[r14 + 8]
        cmp r15, rax
        je v2_LBB6_9
v2_LBB6_7:
        mov rdi, r14
        call fs_free
v2_LBB6_8:
        xor r14d, r14d
v2_LBB6_9:
        mov rdi, rbx
        call fs_free
        jmp v2_LBB6_10
v2_LBB6_1:
        xor r14d, r14d
v2_LBB6_10:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fs_get_dir_position:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je v2_LBB7_1
        cmp esi, dword[rdi + 4]
        jae v2_LBB7_1
        mov eax, esi
        imul rax, rax, 304
        add rax, rdi
        add rax, 32
        jmp v2_LBB7_4
v2_LBB7_1:
        xor eax, eax
v2_LBB7_4:
        pop rbp
        ret
fs_get_file_name:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 40]
        test rdi, rdi
        cmove rax, rdi
        pop rbp
        ret
fs_walk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15, rdx
        mov rbx, rsi
        mov r12, rdi
        mov edi, 77856
        call allocate
        mov r14, rax
        xorps xmm0, xmm0
        movaps dqword[rbp - 48], xmm0
        test rax, rax
        je v2_LBB9_1
        lea rdx, [rbp - 48]
        mov rdi, r14
        mov rsi, r12
        mov rcx, r15
        xor r8d, r8d
        call traverse
        mov r15, rax
        jmp v2_LBB9_3
v2_LBB9_1:
        push -1
        pop r15
v2_LBB9_3:
        mov rdi, r14
        call fs_free
        test rbx, rbx
        je v2_LBB9_5
        movaps xmm0, dqword[rbp - 48]
        movups dqword[rbx], xmm0
v2_LBB9_5:
        mov rax, r15
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
traverse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        mov r15, r8
        mov qword[rbp - 88], rcx
        mov rbx, rdx
        mov r13, rdi
        mov rdi, rsi
        mov rsi, r13
        call full_path
        push -1
        pop r12
        test eax, eax
        jle v2_LBB10_44
        mov r14d, eax
        lea rsi, [rbp - 448]
        mov rdi, r13
        call metadata
        test eax, eax
        je v2_LBB10_44
        test byte[rbp - 448], 24
        je v2_LBB10_3
        mov rdi, r13
        call volume_path
        lea ecx, [2*rax + 1]
        mov eax, r14d
        cmp ecx, r14d
        cmovb r14d, ecx
v2_LBB10_6:
        cmp ecx, eax
        jge v2_LBB10_10
        cmp byte[r13 + rax - 1], 47
        jne v2_LBB10_9
        mov byte[r13 + rax - 1], 0
        dec rax
        jmp v2_LBB10_6
v2_LBB10_3:
        mov rax, qword[rbp - 416]
        test rax, rax
        js v2_LBB10_44
        mov qword[rbx], 1
        and qword[rbx + 8], 0
        mov r12, rax
        jmp v2_LBB10_44
v2_LBB10_9:
        mov r14d, eax
v2_LBB10_10:
        mov qword[rbp - 128], rbx
        mov dword[r13 + 12288], r14d
        xorps xmm0, xmm0
        movups dqword[r13 + 12292], xmm0
        movups dqword[r13 + 12304], xmm0
        lea r10, [r13 + 4096]
        lea eax, [r14 - 1]
        mov qword[rbp - 136], rax
        lea rax, [r15 + 12]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 88]
        or rax, r15
        setne al
        lea rcx, [r13 + 4120]
        mov qword[rbp - 144], rcx
        mov r9d, 12288
        xor al, 1
        mov byte[rbp - 41], al
        mov qword[rbp - 64], r14
        mov qword[rbp - 56], r15
v2_LBB10_11:
        lea r11, [r9 + r13]
        xor edi, edi
        xor r8d, r8d
        mov qword[rbp - 72], r9
v2_LBB10_12:
        cmp r8d, edi
        jne v2_LBB10_23
        mov r14, r11
        mov r9d, dword[r11 + 4]
        push 11
        pop rdi
        push 32
        pop rsi
        mov rdx, r13
        mov rbx, r10
        mov rcx, r10
        push 8
        pop r8
        call native_call
        test rax, rax
        js v2_LBB10_44
        mov rdi, rdx
        cmp rdx, 8
        mov r9, qword[rbp - 72]
        ja v2_LBB10_44
        test rdi, rdi
        je v2_LBB10_16
        xor r8d, r8d
        mov r10, rbx
        mov r11, r14
        mov r14, qword[rbp - 64]
v2_LBB10_23:
        inc dword[r11 + 4]
        je v2_LBB10_44
        mov eax, r8d
        shl rax, 10
        lea r15, [r10 + rax]
        test byte[r15], 16
        sete cl
        test byte[rbp - 41], cl
        jne v2_LBB10_68
        mov cl, byte[r15 + 32]
        test cl, cl
        je v2_LBB10_27
        lea rax, [r15 + 32]
        jmp v2_LBB10_39
v2_LBB10_27:
        xor ecx, ecx
v2_LBB10_28:
        cmp rcx, 8
        je v2_LBB10_29
        mov dl, byte[r15 + rcx + 16]
        cmp dl, 32
        je v2_LBB10_31
        mov byte[rbp + rcx - 105], dl
        inc rcx
        jmp v2_LBB10_28
v2_LBB10_29:
        push 8
        pop rcx
v2_LBB10_31:
        cmp byte[r15 + 24], 32
        je v2_LBB10_38
        mov r12d, r8d
        mov rbx, rdi
        mov edx, ecx
        lea rsi, [rdx + rbp]
        add rsi, -104
        mov byte[rsi - 1], 46
        add ecx, 4
        add rax, qword[rbp - 144]
        xor edi, edi
v2_LBB10_33:
        cmp rdi, 3
        je v2_LBB10_37
        mov r8b, byte[rax + rdi]
        cmp r8b, 32
        je v2_LBB10_36
        mov byte[rsi + rdi], r8b
        inc rdi
        jmp v2_LBB10_33
v2_LBB10_36:
        lea ecx, [rdx + rdi]
        inc ecx
v2_LBB10_37:
        mov rdi, rbx
        mov r8d, r12d
v2_LBB10_38:
        mov eax, ecx
        mov byte[rbp + rax - 105], 0
        mov cl, byte[rbp - 105]
        lea rax, [rbp - 105]
v2_LBB10_39:
        cmp cl, 46
        je v2_LBB10_41
        movzx ecx, cl
        jmp v2_LBB10_42
v2_LBB10_41:
        movzx ecx, byte[rax + 1]
        cmp ecx, 46
        je v2_LBB10_45
v2_LBB10_42:
        test ecx, ecx
        je v2_LBB10_43
        jmp v2_LBB10_46
v2_LBB10_45:
        cmp byte[rax + 2], 0
        je v2_LBB10_43
v2_LBB10_46:
        mov ecx, dword[r11]
        lea edx, [rcx - 1]
        cmp byte[r13 + rdx], 47
        je v2_LBB10_48
        mov byte[r13 + rcx], 47
        inc ecx
v2_LBB10_48:
        mov ecx, ecx
        xor edx, edx
v2_LBB10_49:
        cmp rcx, 4095
        ja v2_LBB10_43
        cmp rdx, 983
        ja v2_LBB10_43
        movzx esi, byte[rax + rdx]
        cmp esi, 47
        je v2_LBB10_43
        cmp esi, 92
        je v2_LBB10_43
        mov r12, rcx
        inc rcx
        mov byte[r13 + r12], sil
        inc rdx
        test sil, sil
        jne v2_LBB10_49
        cmp qword[rbp - 56], 0
        je v2_LBB10_64
        mov rdx, qword[rbp - 56]
        mov eax, dword[rdx + 8]
        test eax, eax
        mov qword[rbp - 80], rdi
        mov dword[rbp - 92], r8d
        je v2_LBB10_56
        xor esi, esi
        mov rdx, qword[rbp - 136]
        cmp byte[r13 + rdx], 47
        sete sil
        mov edx, r14d
        sub edx, esi
        sub ecx, edx
        mov esi, 4096
        sub esi, eax
        cmp ecx, esi
        ja v2_LBB10_43
        mov ecx, edx
v2_LBB10_59:
        cmp rcx, r12
        ja v2_LBB10_61
        mov dl, byte[r13 + rcx]
        mov esi, eax
        inc eax
        mov rdi, qword[rbp - 120]
        mov byte[rdi + rsi], dl
        inc rcx
        jmp v2_LBB10_59
v2_LBB10_61:
        mov r14, r11
        mov rbx, r10
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx]
        mov rsi, qword[rbp - 120]
        test eax, eax
        je v2_LBB10_62
        jmp v2_LBB10_63
v2_LBB10_56:
        mov r14, r11
        mov rbx, r10
        mov rcx, qword[rdx]
v2_LBB10_62:
        xor esi, esi
v2_LBB10_63:
        mov rdi, r13
        call rcx
        mov r10, rbx
        mov r9, qword[rbp - 72]
        mov r11, r14
        mov r14, qword[rbp - 64]
        mov rdi, qword[rbp - 80]
        mov r8d, dword[rbp - 92]
v2_LBB10_64:
        test byte[r15], 16
        jne v2_LBB10_65
        push -1
        pop r12
v2_LBB10_68:
        mov rsi, qword[r15 + 8]
        mov rax, qword[r11 + 8]
        mov rcx, 9223372036854775807
        sub rcx, rax
        cmp rsi, rcx
        ja v2_LBB10_44
        inc qword[r11 + 16]
        inc r8d
        add rax, rsi
        mov qword[r11 + 8], rax
        mov rax, qword[rbp - 88]
        test rax, rax
        je v2_LBB10_71
        mov qword[rbp - 80], rdi
        mov rdi, r13
        push 1
        pop rdx
        xor ecx, ecx
        mov r14, r11
        mov rbx, r10
        mov r15, r12
        mov r12d, r8d
        call rax
        mov r8d, r12d
        mov r12, r15
        mov rdi, qword[rbp - 80]
        mov r9, qword[rbp - 72]
        mov r10, rbx
        mov r11, r14
        mov r14, qword[rbp - 64]
        jmp v2_LBB10_72
v2_LBB10_71:
        mov r15, qword[rbp - 56]
        test r15, r15
        je v2_LBB10_12
v2_LBB10_72:
        mov eax, dword[r11]
        mov byte[r13 + rax], 0
        jmp v2_LBB10_12
v2_LBB10_16:
        cmp r9, 12288
        je v2_LBB10_17
        mov r10, rbx
        mov rax, qword[rbp - 88]
        test rax, rax
        je v2_LBB10_20
        mov rsi, qword[r14 + 8]
        mov rdx, qword[r14 + 16]
        mov rcx, qword[r14 + 24]
        mov rdi, r13
        call rax
        mov r9, qword[rbp - 72]
        mov r10, rbx
v2_LBB10_20:
        mov rax, qword[r13 + r9 - 24]
        mov rcx, qword[r13 + r9 + 8]
        mov rdx, 9223372036854775807
        sub rdx, rax
        cmp rcx, rdx
        ja v2_LBB10_44
        add r9, -32
        add rax, rcx
        mov qword[r13 + r9 + 8], rax
        mov rax, qword[r14 + 16]
        add qword[r13 + r9 + 16], rax
        mov rax, qword[r14 + 24]
        mov rcx, qword[r13 + r9 + 24]
        add rax, rcx
        inc rax
        mov qword[r13 + r9 + 24], rax
        mov eax, dword[r13 + r9]
        mov byte[r13 + rax], 0
        mov r14, qword[rbp - 64]
        jmp v2_LBB10_11
v2_LBB10_65:
        cmp r9, 77824
        je v2_LBB10_43
        mov dword[r13 + r9 + 32], r12d
        xorps xmm0, xmm0
        movups dqword[r13 + r9 + 36], xmm0
        movups dqword[r13 + r9 + 48], xmm0
        add r9, 32
        push -1
        pop r12
        jmp v2_LBB10_11
v2_LBB10_43:
        push -1
        pop r12
v2_LBB10_44:
        mov rax, r12
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
v2_LBB10_17:
        movups xmm0, dqword[r14 + 16]
        mov rax, qword[rbp - 128]
        movups dqword[rax], xmm0
        mov r12, qword[r14 + 8]
        jmp v2_LBB10_44
fs_get_size:
        push rbp
        mov rbp, rsp
        xor edx, edx
        pop rbp
        jmp fs_walk
fs_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        call fs_get_full_path
        mov r14, rax
        test rax, rax
        je v2_LBB12_1
        push 10
        pop rdi
        push 51
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r15, rax
        mov r12, rdx
        jmp v2_LBB12_3
v2_LBB12_1:
        push -1
        pop r15
        xor r12d, r12d
v2_LBB12_3:
        mov rdi, r14
        call fs_free
        test rbx, rbx
        je v2_LBB12_5
        xor eax, eax
        test r15, r15
        cmovg rax, r12
        mov qword[rbx], rax
v2_LBB12_5:
        xor eax, eax
        test r15, r15
        cmovns rax, r15
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fs_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        test rdi, rdi
        je v2_LBB13_6
        cmp byte[rdi], 0
        je v2_LBB13_6
        mov r14, rdx
        mov r12, rsi
        call fs_get_full_path
        mov rbx, rax
        test rax, rax
        je v2_LBB13_3
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rbx
        mov rcx, r12
        mov r8, r14
        xor r9d, r9d
        call native_call
        xor r15d, r15d
        test rax, rax
        sete r15b
        jmp v2_LBB13_5
v2_LBB13_3:
        xor r15d, r15d
v2_LBB13_5:
        mov rdi, rbx
        call fs_free
v2_LBB13_6:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fs_make_dir:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push -1
        pop r14
        test rdi, rdi
        je v2_LBB14_5
        cmp byte[rdi], 0
        je v2_LBB14_5
        call fs_get_full_path
        mov rbx, rax
        test rax, rax
        je v2_LBB14_4
        push 11
        pop rdi
        push 1
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r14, rax
v2_LBB14_4:
        mov rdi, rbx
        call fs_free
v2_LBB14_5:
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
fs_execute:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        call fs_get_full_path
        mov rbx, rax
        test rax, rax
        je v2_LBB15_1
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, rbx
        mov rcx, r14
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r14, rax
        jmp v2_LBB15_3
v2_LBB15_1:
        push -1
        pop r14
v2_LBB15_3:
        mov rdi, rbx
        call fs_free
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
fs_open:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call fs_get_full_path
        mov rbx, rax
        test rax, rax
        je v2_LBB16_1
        lea rdx, [v2_L_str]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r14, rax
        jmp v2_LBB16_3
v2_LBB16_1:
        push -1
        pop r14
v2_LBB16_3:
        mov rdi, rbx
        call fs_free
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
fs_copy:
        push rbp
        mov rbp, rsp
        mov rdx, rsi
        mov rsi, rdi
        mov rcx, qword[fs_pointer_callback_copy]
        push 4
        pop rdi
        pop rbp
        jmp change
change:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 360
        xor ebx, ebx
        test rsi, rsi
        je v2_LBB18_18
        cmp byte[rsi], 0
        je v2_LBB18_18
        mov r13, rcx
        mov r14, rdx
        mov r12, rdi
        cmp rdi, 2
        je v2_LBB18_5
        test r14, r14
        je v2_LBB18_18
        cmp byte[r14], 0
        je v2_LBB18_18
v2_LBB18_5:
        mov rdi, rsi
        call fs_get_full_path
        mov qword[rbp - 48], rax
        xor ebx, ebx
        test r14, r14
        je v2_LBB18_6
        mov rdi, r14
        call fs_get_full_path
        mov r15, rax
        jmp v2_LBB18_8
v2_LBB18_6:
        xor r15d, r15d
v2_LBB18_8:
        test r14, r14
        sete r14b
        call fs_generation
        mov qword[rbp - 64], rax
        test r15, r15
        setne al
        cmp qword[rbp - 48], 0
        mov qword[rbp - 56], r15
        je v2_LBB18_17
        or r14b, al
        je v2_LBB18_17
        lea rsi, [rbp - 392]
        mov rdi, qword[rbp - 48]
        call metadata
        test eax, eax
        je v2_LBB18_17
        mov rax, qword[rbp - 392]
        test al, 8
        jne v2_LBB18_17
        mov ecx, eax
        and ecx, 16
        shr ecx, 4
        cmp r12, 3
        sete dl
        test dl, cl
        je v2_LBB18_13
        push 12
        pop rbx
        mov esi, 844123478
        mov rdi, rbx
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r14, rax
        mov esi, 844123478
        mov rdi, rbx
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp r14, rax
        mov r15, qword[rbp - 64]
        jne v2_LBB18_21
        push -6
        pop rax
        jmp v2_LBB18_22
v2_LBB18_13:
        test al, 16
        mov r15, qword[rbp - 64]
        je v2_LBB18_14
v2_LBB18_21:
        xor eax, eax
        cmp r12, 3
        setne al
        add rax, 29
        cmp r12, 4
        push 26
        pop rdi
        cmovne rdi, rax
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, r15
        call fs_mutate
v2_LBB18_22:
        test rax, rax
        setg dl
        cmp rax, -6
        sete cl
        test r13, r13
        je v2_LBB18_36
        or dl, cl
        je v2_LBB18_36
        mov qword[rbp - 72], rax
        mov edi, 77856
        call allocate
        mov r14, rax
        mov edi, 4112
        call allocate
        mov rbx, rax
        mov qword[rbp - 64], r14
        test r14, r14
        setne al
        test rbx, rbx
        setne cl
        and cl, al
        xor r14d, r14d
        cmp cl, 1
        jne v2_LBB18_33
        mov qword[rbx], r13
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        mov rdi, qword[rbp - 64]
        je v2_LBB18_32
        push 1
        pop r14
v2_LBB18_27:
        lea eax, [r14 - 1]
        mov cl, byte[rdx + rax]
        test cl, cl
        je v2_LBB18_28
        mov byte[rbx + rax + 12], cl
        inc r14d
        jmp v2_LBB18_27
v2_LBB18_14:
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, r15
        call fs_mutate
        mov r14, rax
        test rax, rax
        setne al
        test r13, r13
        sete cl
        or cl, al
        jne v2_LBB18_16
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        call r13
        xor r14d, r14d
v2_LBB18_16:
        xor ebx, ebx
        test r14, r14
        sete bl
v2_LBB18_17:
        mov rdi, qword[rbp - 48]
        call fs_free
        mov rdi, qword[rbp - 56]
        call fs_free
v2_LBB18_18:
        mov eax, ebx
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
v2_LBB18_28:
        mov rcx, rax
v2_LBB18_29:
        sub rcx, 1
        jb v2_LBB18_30
        dec r14d
        cmp byte[rdx + rax - 1], 47
        mov rax, rcx
        je v2_LBB18_29
v2_LBB18_32:
        mov dword[rbx + 8], r14d
        lea rdx, [rbp - 88]
        mov rsi, qword[rbp - 48]
        xor ecx, ecx
        mov r8, rbx
        call traverse
        test rax, rax
        setns r14b
        jmp v2_LBB18_33
v2_LBB18_30:
        xor r14d, r14d
v2_LBB18_33:
        mov rdi, rbx
        call fs_free
        mov rdi, qword[rbp - 64]
        call fs_free
        test r14b, r14b
        push -1
        pop r14
        mov rax, r14
        mov rcx, qword[rbp - 72]
        cmovne rax, rcx
        jne v2_LBB18_36
        test rcx, rcx
        jle v2_LBB18_36
        push 28
        pop rdi
        xor esi, esi
        xor edx, edx
        mov rcx, r15
        call fs_mutate
        jmp v2_LBB18_38
v2_LBB18_36:
        mov r14, rax
        cmp rax, -6
        jne v2_LBB18_38
        cmp r12, 2
        push 10
        pop rdi
        cmovne rdi, r12
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, r15
        call fs_mutate
        mov r14, rax
v2_LBB18_38:
        push 27
        pop rbx
v2_LBB18_39:
        test r14, r14
        jle v2_LBB18_16
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov rcx, r15
        call fs_mutate
        mov r14, rax
        jmp v2_LBB18_39
fs_move:
        push rbp
        mov rbp, rsp
        mov rdx, rsi
        mov rsi, rdi
        mov rcx, qword[fs_pointer_callback_move]
        push 3
        pop rdi
        pop rbp
        jmp change
fs_remove:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        mov rcx, qword[fs_pointer_callback_remove]
        push 2
        pop rdi
        xor edx, edx
        pop rbp
        jmp change
fs_rename:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        test rdi, rdi
        je v2_LBB21_13
        mov r14, rsi
        test rsi, rsi
        je v2_LBB21_13
        cmp byte[rdi], 0
        je v2_LBB21_13
        mov cl, byte[r14]
        test cl, cl
        je v2_LBB21_13
        lea rax, [r14 + 1]
v2_LBB21_5:
        test cl, cl
        je v2_LBB21_9
        movzx ecx, cl
        cmp ecx, 47
        je v2_LBB21_13
        cmp ecx, 92
        je v2_LBB21_13
        mov cl, byte[rax]
        inc rax
        jmp v2_LBB21_5
v2_LBB21_9:
        call fs_get_full_path
        mov r15, rax
        test rax, rax
        je v2_LBB21_10
        call fs_generation
        push 37
        pop rdi
        mov rsi, r15
        mov rdx, r14
        mov rcx, rax
        call fs_mutate
        xor ebx, ebx
        test rax, rax
        sete bl
        jmp v2_LBB21_12
v2_LBB21_10:
        xor ebx, ebx
v2_LBB21_12:
        mov rdi, r15
        call fs_free
v2_LBB21_13:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fs_callback_copy:
        push rbp
        mov rbp, rsp
        mov qword[fs_pointer_callback_copy], rdx
        pop rbp
        jmp fs_copy
fs_callback_move:
        push rbp
        mov rbp, rsp
        mov qword[fs_pointer_callback_move], rdx
        pop rbp
        jmp fs_move
fs_callback_remove:
        push rbp
        mov rbp, rsp
        mov qword[fs_pointer_callback_remove], rsi
        pop rbp
        jmp fs_remove
volume_path:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, -48
        xor eax, eax
        cmp cl, 9
        ja v2_LBB25_3
        cmp byte[rdi + 1], 58
        jne v2_LBB25_3
        xor eax, eax
        cmp byte[rdi + 2], 47
        sete al
v2_LBB25_3:
        pop rbp
        ret
metadata:
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        mov rdx, rdi
        push 11
        pop rdi
        push 34
        pop rsi
        push 40
        pop r8
        xor r9d, r9d
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov eax, ecx
        pop rbp
        ret
v2_L_str:
        db 47,80,82,79,71,82,65,77,83,47,79,80,69,78,46,66,73,78,0
virtual at image_end
        align 8
fs_pointer_callback_copy:
        dq 0
        align 8
fs_pointer_callback_move:
        dq 0
        align 8
fs_pointer_callback_remove:
        dq 0
assert $ - image_end <= 4096
end virtual
