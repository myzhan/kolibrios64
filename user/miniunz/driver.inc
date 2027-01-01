; MiniUnz 1.01e by Gilles Vollant, adapted by tools/gen-miniunz.py
; Generated native x86-64 assembly.
mini_prepare_target:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        lea r13, [replace_this]
        mov byte[r13], 0
        lea rax, [flatten]
        cmp byte[rax], 0
        je mini_driver_LBB0_9
        cmp byte[rdi + 26], 0
        je mini_driver_LBB0_3
        push 1
        jmp mini_driver_LBB0_16
mini_driver_LBB0_3:
        mov rcx, rdx
mini_driver_LBB0_4:
        cmp rcx, rsi
        jbe mini_driver_LBB0_9
        lea rax, [rcx - 1]
        cmp byte[rcx - 1], 47
        mov rcx, rax
        jne mini_driver_LBB0_4
        push 1
        pop rcx
mini_driver_LBB0_7:
        lea r8, [rax + rcx]
        cmp r8, rdx
        ja mini_driver_LBB0_9
        mov r8b, byte[rax + rcx]
        mov byte[rsi + rcx - 1], r8b
        inc rcx
        jmp mini_driver_LBB0_7
mini_driver_LBB0_9:
        xor ebx, ebx
        cmp byte[rdi + 26], 0
        jne mini_driver_LBB0_17
        lea rdi, [target]
        lea rsi, [archive_path]
        call strcmpcasenosensitive_internal
        test eax, eax
        je mini_driver_LBB0_15
        lea rsi, [target]
        xor ebx, ebx
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mini_driver_LBB0_17
        test byte[rbp - 104], 16
        jne mini_driver_LBB0_15
        lea rax, [overwrite]
        cmp byte[rax], 0
        je mini_driver_LBB0_18
mini_driver_LBB0_14:
        mov byte[r13], 1
        jmp mini_driver_LBB0_17
mini_driver_LBB0_15:
        push -1
mini_driver_LBB0_16:
        pop rbx
mini_driver_LBB0_17:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB0_18:
        lea rdi, [mini_driver_L_str]
        call send_text
        lea rdi, [target]
        call show_path
        lea rdi, [mini_driver_L_str_1]
        call send_text
        push 14
        pop r14
        lea r15, [rbp - 41]
        push 1
        pop r12
mini_driver_LBB0_19:
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        mov rcx, r12
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne mini_driver_LBB0_27
        mov cl, byte[rbp - 41]
        cmp cl, 27
        je mini_driver_LBB0_27
        movzx eax, cl
        or cl, 32
        mov byte[rbp - 41], cl
        add eax, -65
        cmp eax, 56
        ja mini_driver_LBB0_19
        mov rcx, 72092782721769473
        bt rcx, rax
        jae mini_driver_LBB0_19
        lea rdi, [mini_driver_L_str_2]
        call send_text
        movzx eax, byte[rbp - 41]
        cmp eax, 110
        je mini_driver_LBB0_26
        cmp eax, 97
        jne mini_driver_LBB0_14
        lea rax, [overwrite]
        mov byte[rax], 1
        jmp mini_driver_LBB0_14
mini_driver_LBB0_26:
        push 1
        jmp mini_driver_LBB0_28
mini_driver_LBB0_27:
        push -1
mini_driver_LBB0_28:
        pop rax
        mov ebx, eax
        jmp mini_driver_LBB0_17
strcmpcasenosensitive_internal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
        push -1
        pop rdx
mini_driver_LBB1_1:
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
        je mini_driver_LBB1_2
        test r9b, r9b
        je mini_driver_LBB1_7
        cmp r8b, r9b
        jl mini_driver_LBB1_5
        inc rcx
        cmp r8b, r9b
        jle mini_driver_LBB1_1
        jmp mini_driver_LBB1_7
mini_driver_LBB1_2:
        xor eax, eax
        neg r9b
        sbb eax, eax
        jmp mini_driver_LBB1_7
mini_driver_LBB1_5:
        mov eax, edx
mini_driver_LBB1_7:
        pop rbp
        ret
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
mini_driver_LBB2_1:
        test r14, r14
        je mini_driver_LBB2_4
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle mini_driver_LBB2_5
        add rbx, rax
        sub r14, rax
        jmp mini_driver_LBB2_1
mini_driver_LBB2_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB2_5:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
show_path:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 63
        pop rdx
        lea rax, [local_name]
mini_driver_LBB3_1:
        cmp rcx, 4095
        je mini_driver_LBB3_4
        mov sil, byte[rdi + rcx]
        test sil, sil
        je mini_driver_LBB3_4
        cmp sil, 127
        movzx r8d, sil
        cmove r8d, edx
        cmp sil, 32
        cmovb r8d, edx
        mov byte[rax + rcx], r8b
        inc rcx
        jmp mini_driver_LBB3_1
mini_driver_LBB3_4:
        mov byte[rax + rcx], 0
        mov rdi, rax
        pop rbp
        jmp send_text
mini_committed:
        push rbp
        mov rbp, rsp
        lea rdi, [mini_driver_L_str_3]
        call send_text
        lea rdi, [target]
        call show_path
        lea rdi, [mini_driver_L_str_2]
        call send_text
        xor eax, eax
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
        mov r15, rdi
        lea r14, [entry_count]
        mov r13d, dword[r14]
        lea rdi, [mini_driver_L_str_5]
        call status_line
        lea rdi, [mini_driver_L_str_6]
        call status_line
        lea rsi, [rbp - 136]
        xor r12d, r12d
        lea rcx, [members]
        xorps xmm1, xmm1
mini_driver_LBB5_1:
        cmp r12, r13
        je mini_driver_LBB5_24
        mov eax, dword[r15]
        cmp eax, dword[r14]
        jae mini_driver_LBB5_3
        mov rcx, qword[rcx]
        imul rax, rax, 8232
        lea r14, [rcx + rax]
        add r14, 4129
        movsd xmm0, qword[r14 - 4125]
        unpcklps xmm0, xmm1
        movups dqword[rbp - 200], xmm0
        movzx eax, word[r14 - 4113]
        mov qword[rbp - 232], rax
        movzx eax, word[r14 - 4111]
        mov qword[rbp - 224], rax
        mov eax, dword[r14 - 4117]
        mov qword[rbp - 208], rax
        mov edi, dword[r14 - 4100]
        call unzlocal_DosDateToTmuDate
        xor eax, eax
mini_driver_LBB5_5:
        cmp rax, 4096
        je mini_driver_LBB5_3
        mov cl, byte[r14 + rax]
        mov byte[rbp + rax - 4480], cl
        inc rax
        test cl, cl
        jne mini_driver_LBB5_5
        mov rsi, qword[rbp - 192]
        test rsi, rsi
        mov qword[rbp - 104], r13
        je mini_driver_LBB5_8
        imul rax, qword[rbp - 200], 100
        xor edx, edx
        div rsi
        jmp mini_driver_LBB5_10
mini_driver_LBB5_8:
        xor eax, eax
mini_driver_LBB5_10:
        mov qword[rbp - 48], rax
        mov r14, qword[rbp - 232]
        mov rax, qword[rbp - 224]
        lea rcx, [mini_driver_L_str_8]
        test rax, rax
        je mini_driver_LBB5_17
        cmp rax, 8
        jne mini_driver_LBB5_16
        mov eax, r14d
        shr eax, 1
        lea rcx, [mini_driver_L_str_9]
        and eax, 3
        je mini_driver_LBB5_17
        cmp eax, 1
        jne mini_driver_LBB5_15
        lea rcx, [mini_driver_L_str_10]
        jmp mini_driver_LBB5_17
mini_driver_LBB5_16:
        lea rcx, [mini_driver_L_str_12]
        jmp mini_driver_LBB5_17
mini_driver_LBB5_15:
        test r14b, 4
        lea rax, [mini_driver_L_str_11]
        cmovne rbx, rax
        mov rcx, rbx
mini_driver_LBB5_17:
        mov qword[rbp - 112], r15
        mov rax, qword[rbp - 208]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 200]
        mov qword[rbp - 64], rax
        mov r15d, dword[rbp - 120]
        mov eax, dword[rbp - 124]
        mov qword[rbp - 72], rax
        mov ebx, dword[rbp - 116]
        mov eax, dword[rbp - 128]
        mov qword[rbp - 80], rax
        mov eax, dword[rbp - 132]
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 384]
        push 10
        pop rdx
        mov r13, rcx
        push 7
        pop rcx
        push 32
        pop r8
        call number
        mov rdi, rax
        mov word[rax], 8224
        add rdi, 3
        mov qword[rbp - 56], r13
mini_driver_LBB5_18:
        mov cl, byte[r13]
        test cl, cl
        je mini_driver_LBB5_20
        inc r13
        mov byte[rdi - 1], cl
        inc rdi
        jmp mini_driver_LBB5_18
mini_driver_LBB5_20:
        inc r15d
        mov eax, ebx
        xor edx, edx
        push 100
        pop rcx
        div ecx
        mov ebx, edx
        test r14b, 1
        push 42
        pop rax
        push 32
        pop r13
        cmove eax, r13d
        mov byte[rdi - 1], al
        mov rsi, qword[rbp - 64]
        push 10
        pop r14
        mov edx, r14d
        push 7
        pop rcx
        mov r8d, r13d
        call number
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        push 3
        pop rcx
        mov r8d, r13d
        call number
        mov word[rax], 8229
        lea rdi, [rax + 2]
        mov rsi, r15
        mov edx, r14d
        push 2
        pop r15
        mov ecx, r15d
        mov qword[rbp - 48], r12
        push 48
        pop r12
        mov r8d, r12d
        call number
        mov r13b, 45
        mov byte[rax], r13b
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 72]
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov byte[rax], r13b
        lea rdi, [rax + 1]
        mov rsi, rbx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov bx, 8224
        mov word[rax], bx
        lea rdi, [rax + 2]
        mov rsi, qword[rbp - 80]
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov byte[rax], 58
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 88]
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov word[rax], bx
        lea rdi, [rax + 2]
        mov rsi, qword[rbp - 96]
        push 16
        pop rdx
        push 8
        pop rcx
        mov r8d, r12d
        mov r12, qword[rbp - 48]
        call number
        mov dword[rax], 2105376
        lea rdi, [rbp - 384]
        call send_text
        lea rdi, [rbp - 4480]
        call show_path
        lea rdi, [mini_driver_L_str_2]
        call send_text
        inc r12
        mov r13, qword[rbp - 104]
        cmp r12, r13
        mov r15, qword[rbp - 112]
        lea r14, [entry_count]
        jae mini_driver_LBB5_25
        mov eax, dword[r15]
        inc eax
        mov dword[r15], eax
        cmp eax, dword[r14]
        jae mini_driver_LBB5_22
mini_driver_LBB5_25:
        mov rbx, qword[rbp - 56]
        lea rsi, [rbp - 136]
        lea rcx, [members]
        xorps xmm1, xmm1
        jmp mini_driver_LBB5_1
mini_driver_LBB5_3:
        lea rdi, [mini_driver_L_str_7]
mini_driver_LBB5_23:
        mov dword[r15 + 4], 1
        call status_line
mini_driver_LBB5_24:
        xor eax, eax
        add rsp, 4440
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB5_22:
        lea rdi, [mini_driver_L_str_14]
        jmp mini_driver_LBB5_23
status_line:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 32
        jne mini_driver_LBB6_2
        cmp byte[rdi + 1], 45
        jne mini_driver_LBB6_3
mini_driver_LBB6_2:
        pop rbp
        ret
mini_driver_LBB6_3:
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
mini_driver_LBB7_1:
        lea rax, [r12 + r13]
        cmp rax, 1
        je mini_driver_LBB7_7
        mov rdi, r14
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        mov rcx, rbx
        call do_extract_currentfile
        test eax, eax
        jne mini_driver_LBB7_7
        cmp r12, r15
        jae mini_driver_LBB7_5
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB7_6
mini_driver_LBB7_5:
        inc r12
        jmp mini_driver_LBB7_1
mini_driver_LBB7_6:
        mov dword[r14 + 4], 1
        lea rdi, [mini_driver_L_str_14]
        call status_line
mini_driver_LBB7_7:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
do_extract_currentfile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rdi
        mov al, byte[rsi]
        lea rdx, [flatten]
        mov byte[rdx], al
        mov al, byte[rbx]
        lea r15, [overwrite]
        mov byte[r15], al
        lea rax, [password]
        mov qword[rax], rcx
        mov eax, dword[rdi]
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB8_5
        lea rcx, [filter_count]
        cmp dword[rcx], 0
        je mini_driver_LBB8_4
        call mini_destination
        test eax, eax
        jne mini_driver_LBB8_5
        mov eax, dword[r14]
mini_driver_LBB8_4:
        lea rcx, [members]
        mov eax, eax
        imul rdi, rax, 8232
        add rdi, qword[rcx]
        call mini_extract
        test eax, eax
        je mini_driver_LBB8_6
mini_driver_LBB8_5:
        mov dword[r14 + 4], 1
        push -1
        pop rax
mini_driver_LBB8_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB8_6:
        movzx eax, byte[r15]
        mov dword[rbx], eax
        xor eax, eax
        jmp mini_driver_LBB8_7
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
        jne mini_driver_LBB9_7
        mov r15, rsi
        lea rax, [cli_filters]
        cmp qword[rax], rsi
        je mini_driver_LBB9_2
mini_driver_LBB9_7:
        lea rdi, [mini_driver_L_str_15]
        call status_line
        push 2
        pop rax
mini_driver_LBB9_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB9_2:
        mov r14, rdi
        lea rax, [entry_count]
        mov r13d, dword[rax]
        lea rax, [members]
        mov r12d, 4129
        add r12, qword[rax]
        xor ebx, ebx
mini_driver_LBB9_3:
        cmp r13, rbx
        je mini_driver_LBB9_7
        cmp word[r12 - 4107], 0
        je mini_driver_LBB9_6
        mov rdi, r12
        mov rsi, r15
        call strcmpcasenosensitive_internal
        test eax, eax
        je mini_driver_LBB9_8
mini_driver_LBB9_6:
        inc rbx
        add r12, 8232
        jmp mini_driver_LBB9_3
mini_driver_LBB9_8:
        mov dword[r14], ebx
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rcx, qword[rbp - 56]
        call do_extract_currentfile
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
        jmp mini_driver_LBB9_9
miniunz_start:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        lea rax, [mini_driver_L_str_16]
        cmove rdi, rax
        call miniunz_options
        test eax, eax
        js mini_driver_LBB10_1
        cmp eax, 2
        jne mini_driver_LBB10_18
        lea rax, [output_explicit]
        mov byte[rax], 1
        call mini_open
        test eax, eax
        je mini_driver_LBB10_7
        lea rbx, [archive_path]
        mov rdi, rbx
        call length
        cmp eax, 4092
        jae mini_driver_LBB10_5
        mov eax, eax
        mov byte[rbx + rax + 4], 0
        mov dword[rbx + rax], 1885960750
        call mini_open
        test eax, eax
        je mini_driver_LBB10_7
mini_driver_LBB10_5:
        lea rdi, [bad_archive]
        jmp mini_driver_LBB10_17
mini_driver_LBB10_1:
        lea rdi, [help]
mini_driver_LBB10_17:
        call send_text
        push 1
        pop rax
mini_driver_LBB10_18:
        add rsp, 8
        pop rbx
        pop rbp
        ret
mini_driver_LBB10_7:
        and qword[rbp - 16], 0
        lea rax, [list_only]
        cmp byte[rax], 0
        je mini_driver_LBB10_9
        lea rdi, [rbp - 16]
        call do_list
mini_driver_LBB10_14:
        xor ecx, ecx
        jmp mini_driver_LBB10_15
mini_driver_LBB10_9:
        lea rax, [filter_count]
        cmp dword[rax], 0
        je mini_driver_LBB10_11
        lea rax, [cli_filters]
        mov rsi, qword[rax]
        lea rax, [flatten]
        movzx edx, byte[rax]
        lea rax, [overwrite]
        movzx ecx, byte[rax]
        lea rax, [password]
        mov r8, qword[rax]
        lea rdi, [rbp - 16]
        call do_extract_onefile
        mov ecx, eax
        jmp mini_driver_LBB10_15
mini_driver_LBB10_11:
        call mini_destination
        test eax, eax
        je mini_driver_LBB10_13
        push 1
        pop rcx
mini_driver_LBB10_15:
        xor eax, eax
        mov edx, dword[rbp - 12]
        or edx, ecx
        je mini_driver_LBB10_18
        cmp ecx, 2
        lea rax, [missing]
        lea rdi, [failed_msg]
        cmove rdi, rax
        jmp mini_driver_LBB10_17
mini_driver_LBB10_13:
        lea rax, [flatten]
        movzx esi, byte[rax]
        lea rax, [overwrite]
        movzx edx, byte[rax]
        lea rax, [password]
        mov rcx, qword[rax]
        lea rdi, [rbp - 16]
        call do_extract
        jmp mini_driver_LBB10_14
mini_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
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
        js mini_driver_LBB11_81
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
        jb mini_driver_LBB11_80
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
        je mini_driver_LBB11_3
mini_driver_LBB11_80:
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
mini_driver_LBB11_81:
        mov eax, ecx
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB11_3:
        lea ebx, [r15 - 22]
        add r15, r12
        add r15, -22
        neg rbx
        push 1
        pop r12
        xor r13d, r13d
mini_driver_LBB11_4:
        cmp rbx, r12
        je mini_driver_LBB11_80
        cmp dword[r15 + r12 - 1], 101010256
        jne mini_driver_LBB11_82
        movzx eax, word[r15 + r12 + 19]
        cmp r13, rax
        jne mini_driver_LBB11_82
        lea rsi, [r14 + r12]
        add rsi, -23
        movzx r10d, word[r15 + r12 + 3]
        movzx r9d, word[r15 + r12 + 5]
        movzx ecx, word[r15 + r12 + 7]
        movzx r8d, word[r15 + r12 + 9]
        mov edi, dword[r15 + r12 + 11]
        mov edx, dword[r15 + r12 + 15]
        mov eax, r10d
        or ax, r9w
        jne mini_driver_LBB11_12
        cmp cx, r8w
        jne mini_driver_LBB11_12
        cmp r8w, 2048
        ja mini_driver_LBB11_12
        lea rax, [rdx + rdi]
        cmp rsi, rax
        je mini_driver_LBB11_11
mini_driver_LBB11_12:
        mov dword[rbp - 72], r10d
        mov dword[rbp - 56], r9d
        mov qword[rbp - 88], r8
        mov qword[rbp - 104], rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 44], ecx
        cmp rsi, 76
        jae mini_driver_LBB11_13
mini_driver_LBB11_82:
        inc r13
        dec r12
        jmp mini_driver_LBB11_4
mini_driver_LBB11_13:
        lea rsi, [r14 + r12]
        add rsi, -43
        lea rdi, [rbp - 320]
        push 20
        pop rdx
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB11_82
        cmp dword[rbp - 320], 117853008
        jne mini_driver_LBB11_82
        cmp dword[rbp - 316], 0
        jne mini_driver_LBB11_82
        cmp dword[rbp - 304], 1
        jne mini_driver_LBB11_82
        mov rsi, qword[rbp - 312]
        lea rax, [r14 + r12]
        add rax, -99
        cmp rsi, rax
        ja mini_driver_LBB11_82
        lea rdi, [rbp - 320]
        push 56
        pop rdx
        mov qword[rbp - 80], rsi
        call zip_read_at
        mov rdx, qword[rbp - 80]
        test eax, eax
        jne mini_driver_LBB11_82
        cmp dword[rbp - 320], 101075792
        jne mini_driver_LBB11_82
        lea rax, [r14 + r12]
        sub rax, rdx
        add rax, -55
        cmp rax, qword[rbp - 316]
        jne mini_driver_LBB11_82
        cmp qword[rbp - 304], 0
        jne mini_driver_LBB11_82
        mov rax, qword[rbp - 288]
        cmp rax, 2048
        ja mini_driver_LBB11_82
        cmp rax, qword[rbp - 296]
        jne mini_driver_LBB11_82
        mov rcx, qword[rbp - 272]
        sub rdx, rcx
        jb mini_driver_LBB11_82
        cmp rdx, qword[rbp - 280]
        jne mini_driver_LBB11_82
        mov esi, dword[rbp - 72]
        dec esi
        cmp si, -2
        jb mini_driver_LBB11_82
        mov esi, dword[rbp - 56]
        dec esi
        cmp si, -2
        jb mini_driver_LBB11_82
        cmp dword[rbp - 44], 65535
        je mini_driver_LBB11_30
        mov esi, dword[rbp - 44]
        cmp rax, rsi
        jne mini_driver_LBB11_82
mini_driver_LBB11_30:
        cmp dword[rbp - 88], 65535
        je mini_driver_LBB11_32
        cmp rax, qword[rbp - 88]
        jne mini_driver_LBB11_82
mini_driver_LBB11_32:
        cmp dword[rbp - 104], -1
        je mini_driver_LBB11_34
        cmp rdx, qword[rbp - 104]
        jne mini_driver_LBB11_82
mini_driver_LBB11_34:
        cmp dword[rbp - 96], -1
        je mini_driver_LBB11_36
        cmp rcx, qword[rbp - 96]
        jne mini_driver_LBB11_82
mini_driver_LBB11_36:
        mov ebx, ecx
        mov ecx, eax
        jmp mini_driver_LBB11_37
mini_driver_LBB11_11:
        mov qword[rbp - 80], rsi
        mov rbx, rdx
mini_driver_LBB11_37:
        mov dword[rbp - 44], ecx
        mov eax, ecx
        mov qword[rbp - 96], rax
        imul rdx, rax, 8232
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mini_driver_LBB11_80
        lea rcx, [members]
        mov qword[rcx], rax
        lea rax, [dir_begin]
        mov dword[rax], ebx
        lea rax, [dir_end]
        mov rcx, qword[rbp - 80]
        mov dword[rax], ecx
        mov eax, ecx
        mov qword[rbp - 88], rax
        mov ecx, ebx
        xor edx, edx
        mov qword[rbp - 184], rcx
        mov qword[rbp - 72], rcx
mini_driver_LBB11_39:
        cmp rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 44]
        je mini_driver_LBB11_78
        mov qword[rbp - 104], rdx
        test rdx, rdx
        je mini_driver_LBB11_41
        inc qword[rbp - 176]
        cmp ecx, 65535
        je mini_driver_LBB11_44
        mov rcx, qword[rbp - 176]
        cmp rcx, qword[rbp - 96]
        je mini_driver_LBB11_80
mini_driver_LBB11_44:
        mov rcx, qword[rbp - 56]
        add rcx, rdi
        add rcx, qword[rbp - 168]
        lea r14, [rax + rcx]
        add r14, 46
        jmp mini_driver_LBB11_45
mini_driver_LBB11_41:
        mov r14, qword[rbp - 184]
        xor eax, eax
        mov qword[rbp - 176], rax
mini_driver_LBB11_45:
        mov dword[rbp - 60], 46
        xor ecx, ecx
        mov rax, qword[rbp - 88]
        sub rax, r14
        jb mini_driver_LBB11_51
        cmp rax, 46
        jb mini_driver_LBB11_51
        lea rdi, [header]
        mov rsi, r14
        push 46
        pop rdx
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB11_48
        and dword[rbp - 60], 0
        lea rdi, [rbp - 60]
        lea rsi, [rbp - 328]
        call unzlocal_getLong
        test eax, eax
        je mini_driver_LBB11_50
mini_driver_LBB11_48:
        xor ecx, ecx
mini_driver_LBB11_51:
        mov dword[rbp - 128], ecx
        mov qword[rbp - 120], r14
        lea r12, [rbp - 60]
        mov rdi, r12
        lea rsi, [rbp - 320]
        call unzlocal_getShort
        mov dword[rbp - 80], eax
        mov rdi, r12
        lea rsi, [rbp - 312]
        call unzlocal_getShort
        mov ebx, eax
        mov rdi, r12
        lea rsi, [rbp - 304]
        call unzlocal_getShort
        mov dword[rbp - 168], eax
        mov rdi, r12
        lea rsi, [rbp - 296]
        call unzlocal_getShort
        mov dword[rbp - 160], eax
        mov rdi, r12
        lea rsi, [rbp - 288]
        call unzlocal_getLong
        mov r15d, eax
        mov rdi, qword[rbp - 288]
        lea rsi, [rbp - 208]
        call unzlocal_DosDateToTmuDate
        mov rdi, r12
        lea rsi, [rbp - 280]
        call unzlocal_getLong
        mov dword[rbp - 152], eax
        mov rdi, r12
        lea rsi, [rbp - 272]
        call unzlocal_getLong
        mov dword[rbp - 144], eax
        mov rdi, r12
        lea rsi, [rbp - 264]
        call unzlocal_getLong
        mov dword[rbp - 136], eax
        mov rdi, r12
        lea rsi, [rbp - 256]
        call unzlocal_getShort
        mov r13d, eax
        mov rdi, r12
        lea rsi, [rbp - 248]
        call unzlocal_getShort
        mov r14d, eax
        or r14d, r13d
        mov rdi, r12
        lea rsi, [rbp - 240]
        call unzlocal_getShort
        mov dword[rbp - 56], eax
        mov rdi, r12
        lea rsi, [rbp - 232]
        call unzlocal_getShort
        mov r13d, eax
        or r13d, dword[rbp - 56]
        or r13d, r14d
        mov rdi, r12
        lea rsi, [rbp - 224]
        call unzlocal_getShort
        mov dword[rbp - 56], eax
        mov rdi, r12
        lea rsi, [rbp - 216]
        call unzlocal_getLong
        mov r14d, eax
        or r14d, dword[rbp - 56]
        or r14d, r13d
        mov rdi, r12
        lea rsi, [rbp - 112]
        call unzlocal_getLong
        or eax, r14d
        jne mini_driver_LBB11_80
        or ebx, dword[rbp - 80]
        mov eax, dword[rbp - 168]
        or eax, dword[rbp - 160]
        or eax, ebx
        or r15d, dword[rbp - 152]
        or r15d, dword[rbp - 144]
        or r15d, eax
        or r15d, dword[rbp - 136]
        jne mini_driver_LBB11_80
        cmp byte[rbp - 128], 0
        je mini_driver_LBB11_80
        mov rax, qword[rbp - 120]
        cmp rax, qword[rbp - 72]
        mov r14d, 4294967295
        jne mini_driver_LBB11_80
        cmp dword[rbp - 60], 46
        jne mini_driver_LBB11_80
        mov rax, qword[rbp - 256]
        mov qword[rbp - 56], rax
        add rax, -4096
        cmp rax, -4095
        jb mini_driver_LBB11_80
        mov rdi, qword[rbp - 248]
        mov rdx, qword[rbp - 240]
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 56]
        lea rsi, [rcx + rax]
        add rsi, 46
        mov qword[rbp - 168], rdx
        lea r15, [rdi + rdx]
        add r15, rsi
        cmp r15, qword[rbp - 88]
        ja mini_driver_LBB11_80
        mov rax, qword[rbp - 304]
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 296]
        mov qword[rbp - 144], rax
        mov rax, qword[rbp - 288]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 280]
        mov qword[rbp - 128], rax
        mov rbx, qword[rbp - 272]
        mov r13, qword[rbp - 264]
        mov rax, qword[rbp - 232]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 216]
        mov qword[rbp - 152], rax
        mov r12, qword[rbp - 112]
        lea rax, [zip_extra_len]
        mov dword[rax], edi
        test edi, edi
        mov qword[rbp - 160], rdi
        je mini_driver_LBB11_60
        mov edx, edi
        lea rdi, [zip_extra]
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB11_80
mini_driver_LBB11_60:
        mov qword[rbp - 320], r13
        mov qword[rbp - 312], rbx
        mov qword[rbp - 304], r12
        cmp r13, r14
        sete al
        cmp rbx, r14
        sete cl
        or cl, al
        cmp r12, r14
        sete al
        mov r13, qword[rbp - 80]
        cmp r13, 65535
        sete bl
        or bl, al
        or bl, cl
        cmp bl, 1
        jne mini_driver_LBB11_74
        lea rdi, [rbp - 112]
        call mini_zip64_extra
        test rax, rax
        je mini_driver_LBB11_80
        mov ecx, dword[rbp - 112]
        xor edx, edx
mini_driver_LBB11_63:
        cmp rdx, 3
        je mini_driver_LBB11_69
        cmp qword[rbp + 8*rdx - 320], r14
        jne mini_driver_LBB11_68
        cmp ecx, 8
        jb mini_driver_LBB11_80
        mov rsi, qword[rax]
        mov rdi, rsi
        shr rdi, 32
        jne mini_driver_LBB11_80
        mov qword[rbp + 8*rdx - 320], rsi
        add rax, 8
        add ecx, -8
        mov dword[rbp - 112], ecx
mini_driver_LBB11_68:
        inc rdx
        jmp mini_driver_LBB11_63
mini_driver_LBB11_74:
        test r13, r13
        je mini_driver_LBB11_75
        jmp mini_driver_LBB11_80
mini_driver_LBB11_69:
        cmp r13, 65535
        jne mini_driver_LBB11_72
        cmp ecx, 4
        jb mini_driver_LBB11_80
        mov r13d, dword[rax]
mini_driver_LBB11_72:
        test r13, r13
        jne mini_driver_LBB11_80
        mov r12, qword[rbp - 304]
mini_driver_LBB11_75:
        cmp r12, qword[rbp - 184]
        jae mini_driver_LBB11_80
        mov rax, qword[rbp - 72]
        lea rsi, [rax + 46]
        lea rax, [members]
        mov r13, qword[rax]
        imul r14, qword[rbp - 104], 8232
        lea rdi, [r14 + r13]
        add rdi, 33
        mov byte[rdi - 5], bl
        mov rcx, qword[rbp - 56]
        mov word[rdi - 13], cx
        mov byte[rdi - 6], 0
        mov eax, dword[rbp - 312]
        mov dword[rdi - 29], eax
        mov eax, dword[rbp - 320]
        mov dword[rdi - 25], eax
        mov dword[rdi - 33], r12d
        movzx edx, cx
        call zip_read_at
        test eax, eax
        jne mini_driver_LBB11_80
        lea rdi, [r14 + r13]
        lea rax, [r14 + r13]
        add rax, 20
        movzx ecx, word[rax]
        mov byte[rcx + rdi + 33], 0
        mov rdx, qword[rbp - 120]
        mov dword[rax + 9], edx
        mov rdx, qword[rbp - 128]
        mov dword[rax - 8], edx
        mov rdx, qword[rbp - 136]
        mov word[rax - 4], dx
        mov rdx, qword[rbp - 144]
        mov word[rax - 2], dx
        mov rsi, qword[rbp - 152]
        mov edx, esi
        shr edx, 16
        and edx, 61440
        mov word[rax + 4], dx
        and sil, 16
        cmp byte[rcx + rdi + 32], 47
        movzx ecx, sil
        push 16
        pop rdx
        cmove ecx, edx
        mov byte[rax + 6], cl
        call mini_decode
        mov rdx, qword[rbp - 104]
        inc rdx
        mov rax, qword[rbp - 72]
        mov qword[rbp - 72], r15
        mov rdi, qword[rbp - 160]
        jmp mini_driver_LBB11_39
mini_driver_LBB11_50:
        cmp qword[rbp - 328], 33639248
        sete cl
        jmp mini_driver_LBB11_51
mini_driver_LBB11_78:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 88]
        jne mini_driver_LBB11_80
        lea rax, [entry_count]
        mov ecx, dword[rbp - 44]
        mov dword[rax], ecx
        xor ecx, ecx
        jmp mini_driver_LBB11_81
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
mini_driver_LBB12_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne mini_driver_LBB12_1
        pop rbp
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
number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r10d, edx
        xor r9d, r9d
        lea r11, [mini_driver_L_str_18]
mini_driver_LBB14_1:
        mov rax, rsi
        xor edx, edx
        div r10
        mov dl, byte[rdx + r11]
        mov ebx, r9d
        inc r9d
        mov byte[rbp + rbx - 32], dl
        cmp rsi, r10
        mov rsi, rax
        jae mini_driver_LBB14_1
        jmp mini_driver_LBB14_2
mini_driver_LBB14_7:
        mov byte[rdi], r8b
        inc rdi
        dec ecx
mini_driver_LBB14_2:
        cmp ecx, r9d
        ja mini_driver_LBB14_7
        mov ecx, r9d
        mov rax, rcx
mini_driver_LBB14_4:
        sub rax, 1
        jb mini_driver_LBB14_6
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp mini_driver_LBB14_4
mini_driver_LBB14_6:
        mov rax, rdi
        add rsp, 24
        pop rbx
        pop rbp
        ret
unzlocal_getLong:
        mov r10d, dword[rdi]
        push -1
        pop rax
        cmp r10, 46
        jne mini_driver_LBB15_3
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        xor edi, edi
        jmp mini_driver_LBB15_2
mini_driver_LBB15_3:
        push rbp
        mov rbp, rsp
        push rbx
        lea r8d, [r10 + 1]
        mov dword[rdi], r8d
        lea r11, [header]
        mov cl, byte[r11 + r10]
        cmp r8d, 46
        jne mini_driver_LBB15_5
        xor edx, edx
        xor r8d, r8d
        jmp mini_driver_LBB15_7
mini_driver_LBB15_5:
        lea edx, [r10 + 2]
        mov dword[rdi], edx
        mov r8d, r8d
        mov r8b, byte[r11 + r8]
        cmp edx, 46
        jne mini_driver_LBB15_8
        xor edx, edx
mini_driver_LBB15_7:
        xor r9d, r9d
mini_driver_LBB15_9:
        xor edi, edi
mini_driver_LBB15_11:
        pop rbx
        pop rbp
mini_driver_LBB15_2:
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
mini_driver_LBB15_8:
        lea ebx, [r10 + 3]
        mov dword[rdi], ebx
        mov edx, edx
        mov dl, byte[r11 + rdx]
        xor r9d, r9d
        cmp ebx, 46
        je mini_driver_LBB15_9
        add r10d, 4
        mov dword[rdi], r10d
        mov eax, ebx
        movzx r9d, byte[r11 + rax]
        shl r9d, 24
        mov dil, 1
        xor eax, eax
        jmp mini_driver_LBB15_11
unzlocal_getShort:
        mov edx, dword[rdi]
        push -1
        pop rax
        cmp rdx, 46
        jne mini_driver_LBB16_3
        xor ecx, ecx
        jmp mini_driver_LBB16_2
mini_driver_LBB16_3:
        lea r8d, [rdx + 1]
        mov dword[rdi], r8d
        xor ecx, ecx
        cmp r8d, 46
        je mini_driver_LBB16_2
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
mini_driver_LBB16_2:
        mov qword[rsi], rcx
        ret
        align 16
bad_archive:
        db 77,105,110,105,85,110,122,58,32,99,97,110,110,111,116,32,111,112,101,110,32,90,73,80,32,97,114,99,104,105,118,101,46,10,0
mini_driver_L_str:
        db 82,101,112,108,97,99,101,32,0
mini_driver_L_str_1:
        db 63,32,91,121,93,101,115,44,32,91,110,93,111,44,32,91,97,93,108,108,58,32,0
mini_driver_L_str_2:
        db 10,0
mini_driver_L_str_3:
        db 69,120,116,114,97,99,116,105,110,103,32,0
mini_driver_L_str_5:
        db 32,76,101,110,103,116,104,32,32,77,101,116,104,111,100,32,32,32,83,105,122,101,32,32,82,97,116,105,111,32,32,32,68,97,116,101,32,32,32,32,84,105,109,101,32,32,32,67,82,67,45,51,50,32,32,32,32,32,78,97,109,101,10,0
mini_driver_L_str_6:
        db 32,45,45,45,45,45,45,32,32,45,45,45,45,45,45,32,32,32,45,45,45,45,32,32,45,45,45,45,45,32,32,32,45,45,45,45,32,32,32,32,45,45,45,45,32,32,32,45,45,45,45,45,45,32,32,32,32,32,45,45,45,45,10,0
mini_driver_L_str_7:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,101,116,67,117,114,114,101,110,116,70,105,108,101,73,110,102,111,10,0
mini_driver_L_str_8:
        db 83,116,111,114,101,100,0
mini_driver_L_str_9:
        db 68,101,102,108,58,78,0
mini_driver_L_str_10:
        db 68,101,102,108,58,88,0
mini_driver_L_str_11:
        db 68,101,102,108,58,70,0
mini_driver_L_str_12:
        db 85,110,107,110,46,32,0
mini_driver_L_str_14:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,111,84,111,78,101,120,116,70,105,108,101,10,0
mini_driver_L_str_15:
        db 102,105,108,101,32,37,115,32,110,111,116,32,102,111,117,110,100,32,105,110,32,116,104,101,32,122,105,112,102,105,108,101,10,0
mini_driver_L_str_16:
        db 1 dup 0
        align 16
help:
        db 85,115,97,103,101,58,32,109,105,110,105,117,110,122,32,91,45,101,120,118,108,111,93,32,91,45,112,32,112,97,115,115,119,111,114,100,93,32,102,105,108,101,46,122,105,112,32,91,109,101,109,98,101,114,93,32,91,45,100,32,100,105,114,101,99,116,111,114,121,93,10,45,101,32,102,108,97,116,116,101,110,32,112,97,116,104,115,44,32,45,120,32,114,101,116,97,105,110,32,112,97,116,104,115,44,32,45,118,47,45,108,32,108,105,115,116,44,32,45,111,32,111,118,101,114,119,114,105,116,101,10,0
mini_driver_L_str_17:
        db 46,122,105,112,0
        align 16
missing:
        db 77,105,110,105,85,110,122,58,32,109,101,109,98,101,114,32,110,111,116,32,102,111,117,110,100,46,10,0
        align 16
failed_msg:
        db 77,105,110,105,85,110,122,58,32,101,120,116,114,97,99,116,105,111,110,32,102,97,105,108,101,100,46,32,67,104,101,99,107,32,109,101,109,98,101,114,44,32,112,97,115,115,119,111,114,100,32,97,110,100,32,100,101,115,116,105,110,97,116,105,111,110,46,10,0
mini_driver_L_str_18:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
virtual at ZIP_CLI_BSS

end virtual
