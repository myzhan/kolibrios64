; Generated native x86-64 assembly.
_Z18draw_window_searchv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        pop rbp
        jmp _Z5painti
_Z9save_pathPKcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov rax, qword[paths]
        test rax, rax
        je cmm_LBB1_2
        mov ecx, ebx
        mov r15d, dword[rax + 8]
        mov edx, 65520
        sub rdx, r15
        cmp rdx, rcx
        jae cmm_LBB1_4
cmm_LBB1_2:
        xor r15d, r15d
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 65536
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB1_5
        mov rcx, qword[paths]
        mov qword[rax], rcx
        and dword[rax + 8], 0
        mov qword[paths], rax
cmm_LBB1_4:
        mov ecx, r15d
        lea r15, [rax + rcx]
        add r15, 12
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call _ZL6memmovmmj
        mov rax, qword[paths]
        add dword[rax + 8], ebx
cmm_LBB1_5:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB2_1
        mov rdx, rcx
cmm_LBB2_5:
        sub rdx, 1
        jb cmm_LBB2_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB2_5
cmm_LBB2_1:
        xor edx, edx
cmm_LBB2_2:
        cmp rcx, rdx
        je cmm_LBB2_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB2_2
cmm_LBB2_7:
        pop rbp
        ret
_Z11visit_entryPKcPKN7CmmDisk6DirentE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4120
        mov r15, rsi
        mov rbx, rdi
        cmp byte[rsi + 32], 0
        je cmm_LBB3_2
        lea r14, [r15 + 32]
        jmp cmm_LBB3_14
cmm_LBB3_2:
        xor ecx, ecx
        push 8
        pop rax
cmm_LBB3_3:
        cmp rcx, 8
        je cmm_LBB3_6
        mov dl, byte[r15 + rcx + 16]
        cmp dl, 32
        je cmm_LBB3_5
        mov byte[rbp + rcx - 61], dl
        inc rcx
        jmp cmm_LBB3_3
cmm_LBB3_5:
        mov eax, ecx
cmm_LBB3_6:
        cmp byte[r15 + 24], 32
        je cmm_LBB3_12
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -60
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
cmm_LBB3_8:
        cmp rsi, 3
        je cmm_LBB3_12
        mov dil, byte[r15 + rsi + 24]
        cmp dil, 32
        je cmm_LBB3_11
        mov byte[rdx + rsi], dil
        inc rsi
        jmp cmm_LBB3_8
cmm_LBB3_11:
        lea eax, [rcx + rsi]
        inc eax
cmm_LBB3_12:
        mov eax, eax
        mov byte[rbp + rax - 61], 0
        cmp byte[rbp - 61], 0
        je cmm_LBB3_43
        lea r14, [rbp - 61]
cmm_LBB3_14:
        lea rsi, [cmm_L_str]
        mov rdi, r14
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB3_43
        lea rsi, [cmm_L_str_1]
        mov rdi, r14
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB3_43
        mov r10b, byte[r15]
        and r10b, 16
        cmp byte[needle], 0
        mov byte[rbp - 42], r10b
        je cmm_LBB3_24
        mov dl, 1
        lea rax, [needle]
        mov rcx, r14
cmm_LBB3_18:
        test dl, dl
        je cmm_LBB3_26
        xor edx, edx
cmm_LBB3_20:
        mov sil, byte[rdx + rax]
        test sil, sil
        je cmm_LBB3_24
        mov dil, byte[rcx + rdx]
        test dil, dil
        je cmm_LBB3_25
        lea r8d, [rdi - 65]
        lea r9d, [rdi + 32]
        cmp r8b, 26
        movzx edi, dil
        movzx r8d, r9b
        cmovae r8d, edi
        lea edi, [rsi - 65]
        lea r9d, [rsi + 32]
        cmp dil, 26
        movzx esi, sil
        movzx edi, r9b
        cmovae edi, esi
        cmp r8b, dil
        jne cmm_LBB3_25
        inc rdx
        jmp cmm_LBB3_20
cmm_LBB3_25:
        mov dl, byte[rcx + 1]
        inc rcx
        jmp cmm_LBB3_18
cmm_LBB3_24:
        test r10b, r10b
        setne byte[rbp - 41]
        mov al, 1
        mov dword[rbp - 48], eax
cmm_LBB3_28:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        test r15d, r15d
        je cmm_LBB3_30
        mov r12d, eax
        lea r13d, [r15 - 1]
        xor eax, eax
        cmp byte[rbx + r13], 47
        lea ecx, [r12 + r15]
        setne al
        add eax, ecx
        cmp eax, 4096
        jb cmm_LBB3_31
cmm_LBB3_30:
        mov dword[incomplete], 1
cmm_LBB3_43:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB3_31:
        lea rdi, [rbp - 4160]
        mov rsi, rbx
        mov edx, r15d
        call _ZL6memmovmmj
        cmp byte[rbp + r13 - 4160], 47
        je cmm_LBB3_33
        mov eax, r15d
        inc r15d
        mov byte[rbp + rax - 4160], 47
cmm_LBB3_33:
        mov edi, r15d
        lea rax, [rbp - 4160]
        add rdi, rax
        inc r12d
        mov rsi, r14
        mov edx, r12d
        call _ZL6memmovmmj
        mov eax, dword[match_count]
        movsxd rbx, eax
        mov eax, dword[folder_write]
        cmp eax, 4096
        sete cl
        cmp ebx, 512
        sete dl
        mov r13d, dword[rbp - 48]
        test r13b, dl
        mov r14b, byte[rbp - 42]
        jne cmm_LBB3_35
        and cl, byte[rbp - 41]
        je cmm_LBB3_36
cmm_LBB3_35:
        mov dword[incomplete], 1
cmm_LBB3_36:
        cmp ebx, 512
        sete cl
        cmp eax, 4096
        sete al
        test r14b, r14b
        sete dl
        or dl, al
        xor r13b, 1
        or r13b, cl
        cmp dl, 1
        jne cmm_LBB3_38
        test r13b, r13b
        jne cmm_LBB3_43
cmm_LBB3_38:
        add r12d, r15d
        lea rdi, [rbp - 4160]
        mov esi, r12d
        call _Z9save_pathPKcj
        test rax, rax
        je cmm_LBB3_30
        mov ecx, dword[folder_write]
        cmp ecx, 4096
        setl dl
        mov sil, byte[rbp - 41]
        and sil, dl
        cmp sil, 1
        jne cmm_LBB3_41
        movsxd rdx, ecx
        inc ecx
        mov dword[folder_write], ecx
        lea rcx, [folders]
        mov qword[rcx + 8*rdx], rax
cmm_LBB3_41:
        test r13b, r13b
        jne cmm_LBB3_43
        mov rcx, rbx
        shl rcx, 4
        lea rdx, [results]
        mov qword[rcx + rdx], rax
        mov byte[rcx + rdx + 8], r14b
        lea eax, [rbx + 1]
        mov dword[match_count], eax
        jmp cmm_LBB3_43
cmm_LBB3_26:
        test r10b, r10b
        je cmm_LBB3_43
        mov byte[rbp - 41], 1
        mov dword[rbp - 48], 0
        jmp cmm_LBB3_28
_ZL9cmm_equalPKcS0_:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne cmm_LBB4_7
        xor ecx, ecx
cmm_LBB4_2:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je cmm_LBB4_5
        cmp al, dl
        jne cmm_LBB4_5
        inc rcx
        jmp cmm_LBB4_2
cmm_LBB4_5:
        movzx ecx, dl
        sub eax, ecx
        jmp cmm_LBB4_6
cmm_LBB4_7:
        xor eax, eax
        test rdi, rdi
        setne al
        cmp rsi, 1
        adc eax, -1
cmm_LBB4_6:
        test eax, eax
        sete al
        pop rbp
        ret
_Z14scan_directoryPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        mov rbx, rdi
        xor r12d, r12d
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_9
        mov r14, rax
        xor r13d, r13d
cmm_LBB5_2:
        mov eax, dword[cancelled]
        test eax, eax
        jne cmm_LBB5_8
        mov r8d, 4096
        push 13
        pop rdi
        push 105
        pop rsi
        mov rdx, r14
        lea rcx, [rbp - 4144]
        call cmm_call
        mov r13, rax
        test rax, rax
        jle cmm_LBB5_8
        mov r15, r13
        shr r15, 10
        xor eax, eax
cmm_LBB5_5:
        mov r12d, eax
        cmp r15, r12
        jbe cmm_LBB5_2
        mov eax, dword[cancelled]
        test eax, eax
        jne cmm_LBB5_2
        mov rax, r12
        shl rax, 10
        lea rsi, [rax + rbp]
        add rsi, -4144
        mov rdi, rbx
        call _Z11visit_entryPKcPKN7CmmDisk6DirentE
        lea eax, [r12 + 1]
        jmp cmm_LBB5_5
cmm_LBB5_8:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor r12d, r12d
        test r13, r13
        setns r12b
cmm_LBB5_9:
        mov eax, r12d
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scan_worker:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rbx, [folders]
        xor r14d, r14d
cmm_LBB6_1:
        movsxd rax, dword[folder_write]
        cmp r14, rax
        jge cmm_LBB6_8
        mov eax, dword[cancelled]
        test eax, eax
        jne cmm_LBB6_8
        mov rdi, qword[rbx]
        call _Z14scan_directoryPKc
        test eax, eax
        jne cmm_LBB6_7
        test r14, r14
        jne cmm_LBB6_6
        mov dword[root_error], 1
cmm_LBB6_6:
        mov dword[incomplete], 1
cmm_LBB6_7:
        inc r14
        add rbx, 8
        jmp cmm_LBB6_1
cmm_LBB6_8:
        mov dword[running], 0
        pop rbx
        pop r14
        pop rbp
        ret
_Z12begin_searchv:
        mov ecx, dword[running]
        xor eax, eax
        test ecx, ecx
        je cmm_LBB7_1
cmm_LBB7_6:
        ret
cmm_LBB7_1:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[page], 0
        and dword[selection], 0
        and dword[root_error], 0
        and dword[incomplete], 0
        mov dword[has_run], 1
        and qword[open_error], 0
        mov dword[cancelled], 0
        mov dword[match_count], 0
        push 10
        pop rbx
        push 49
        pop r14
cmm_LBB7_2:
        mov rdx, qword[paths]
        test rdx, rdx
        je cmm_LBB7_4
        mov rax, qword[rdx]
        mov qword[paths], rax
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB7_2
cmm_LBB7_4:
        lea rax, [root]
        mov qword[folders], rax
        mov dword[folder_write], 1
        mov dword[running], 1
        call start_worker
        mov rcx, rax
        push 1
        pop rax
        test rcx, rcx
        pop rbx
        pop r14
        pop rbp
        jns cmm_LBB7_6
        mov dword[incomplete], 1
        mov dword[running], 0
        ret
_Z10select_rowi:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovle edi, eax
        mov ecx, dword[match_count]
        cmp edi, ecx
        jge cmm_LBB8_3
        mov dword[selection], edi
        mov ecx, dword[page]
        cmp edi, ecx
        setge sil
        cmovl ecx, edi
        lea edx, [rcx + 10]
        cmp edi, edx
        setl r8b
        push 1
        pop rax
        test sil, r8b
        jne cmm_LBB8_3
        lea esi, [rdi - 9]
        cmp edi, edx
        cmovge ecx, esi
        mov dword[page], ecx
cmm_LBB8_3:
        pop rbp
        ret
_Z11focus_fieldi:
        push rbp
        mov rbp, rsp
        mov dword[active_field], edi
        mov ecx, -259
        mov eax, dword[query+56]
        and eax, ecx
        mov dword[query+56], eax
        and ecx, dword[folder+56]
        lea edx, [rcx + 2]
        cmp edi, 1
        cmovne edx, ecx
        mov dword[folder+56], edx
        test edi, edi
        jne cmm_LBB9_2
        or eax, 2
        mov dword[query+56], eax
cmm_LBB9_2:
        pop rbp
        ret
_Z23EventChooseSearchInPathv:
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB10_1
        ret
cmm_LBB10_1:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov byte[chosen_path], 0
        cmp byte[root], 0
        je cmm_LBB10_2
        lea rbx, [root]
        push 11
        pop rdi
        push 41
        pop rsi
        lea rcx, [rbp - 48]
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call cmm_call_at
        test eax, eax
        lea rsi, [cmm_L_str_2]
        cmove rsi, rbx
        jmp cmm_LBB10_4
cmm_LBB10_2:
        lea rsi, [cmm_L_str_2]
cmm_LBB10_4:
        xor ebx, ebx
cmm_LBB10_5:
        cmp rbx, 4096
        je cmm_LBB10_9
        cmp byte[rsi + rbx], 0
        je cmm_LBB10_8
        inc rbx
        jmp cmm_LBB10_5
cmm_LBB10_8:
        lea r14, [chosen_dir]
        mov rdi, r14
        mov edx, ebx
        call _ZL6memmovmmj
        mov byte[rbx + r14], 0
cmm_LBB10_9:
        and qword[open_error], 0
        and dword[open_folder_dialog+72], 0
        mov rsi, qword[open_folder_dialog+80]
        test rsi, rsi
        je cmm_LBB10_17
        mov eax, dword[open_folder_dialog]
        cmp eax, 2
        ja cmm_LBB10_17
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB10_17
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB10_13
cmm_LBB10_19:
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[open_folder_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rdx, qword[open_folder_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB10_17
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB10_17
        mov rsi, qword[open_folder_dialog+32]
        test rsi, rsi
        je cmm_LBB10_23
        mov rdx, qword[open_folder_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB10_17
cmm_LBB10_23:
        mov rax, qword[open_folder_dialog+96]
        test rax, rax
        je cmm_LBB10_27
        mov rdx, qword[open_folder_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
        lea rsi, [_ZL8cmm_proc]
cmm_LBB10_25:
        cmp rcx, rdx
        je cmm_LBB10_17
        mov dil, byte[rax + rdx]
        mov byte[rdx + rsi + 8232], dil
        inc rdx
        test dil, dil
        jne cmm_LBB10_25
cmm_LBB10_27:
        mov rax, qword[open_folder_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB10_37
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB10_37
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB10_17
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB10_17
        push 1
        pop rdx
        mov rsi, rax
        add rsi, 4
        add ecx, -4
cmm_LBB10_32:
        cmp rcx, 2
        jb cmm_LBB10_36
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB10_35
        dec rcx
        jmp cmm_LBB10_32
cmm_LBB10_13:
        lea rdx, [cmm_L_str_21]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB10_17
        mov rbx, rax
        lea rcx, [cmm_L_str_22]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB10_16
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_23]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB10_16
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], rbx
        mov eax, dword[open_folder_dialog]
        mov rsi, qword[open_folder_dialog+80]
        jmp cmm_LBB10_19
cmm_LBB10_16:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB10_17:
        lea rax, [cmm_L_str_3]
        mov qword[open_error], rax
cmm_LBB10_43:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB10_35:
        mov edx, ecx
cmm_LBB10_36:
        mov dword[_ZL8cmm_proc+9280], edx
        lea rbx, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], rbx
cmm_LBB10_37:
        mov rax, qword[open_folder_dialog+64]
        mov qword[_ZL8cmm_proc+24], rax
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+9272], rcx
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 2
        je cmm_LBB10_17
        cmp eax, 1
        jne cmm_LBB10_43
        mov rdi, qword[open_folder_dialog+80]
        mov rsi, qword[open_folder_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB10_17
        mov rbx, qword[open_folder_dialog+32]
        mov rsi, qword[open_folder_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, rbx
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB10_17
        mov rdi, qword[open_folder_dialog+96]
        mov rsi, qword[open_folder_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB10_17
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, rbx
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov dword[open_folder_dialog+72], 1
        lea rbx, [folder]
        mov rdi, rbx
        call _ZL11edit_canvasm
        lea rdx, [chosen_path]
        mov rdi, rbx
        mov rsi, rax
        call qword[_ZL7cmm_box+16]
        push 1
        pop rdi
        call _Z11focus_fieldi
        jmp cmm_LBB10_43
_Z21EventShowFileInFolderv:
        mov eax, dword[match_count]
        cmp dword[selection], eax
        jge cmm_LBB11_2
        push rbp
        mov rbp, rsp
        movsxd rax, dword[selection]
        shl rax, 4
        lea rcx, [results]
        mov rcx, qword[rax + rcx]
        lea rdx, [cmm_L_str_4]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        sar rax, 63
        lea rcx, [cmm_L_str_5]
        and rcx, rax
        mov qword[open_error], rcx
        pop rbp
cmm_LBB11_2:
        ret
_Z12EventRunFilev:
        mov eax, dword[match_count]
        cmp dword[selection], eax
        jge cmm_LBB12_2
        push rbp
        mov rbp, rsp
        movsxd rax, dword[selection]
        shl rax, 4
        lea rcx, [results]
        mov rcx, qword[rax + rcx]
        lea rdx, [cmm_L_str_6]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        sar rax, 63
        lea rcx, [cmm_L_str_7]
        and rcx, rax
        mov qword[open_error], rcx
        pop rbp
cmm_LBB12_2:
        ret
_Z8keypressv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        call cmm_box_event
        mov r14, rax
        mov qword[_ZL7cmm_key], rax
        mov r15, rax
        shr r15, 32
        mov edi, 255
        mov ebx, r15d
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
        mov ecx, ebx
        shl ecx, 16
        or ecx, eax
        mov dword[_ZL11key_editbox], ecx
        test r15b, r15b
        js cmm_LBB13_32
        cmp ebx, 81
        je cmm_LBB13_15
        cmp ebx, 15
        je cmm_LBB13_22
        cmp ebx, 28
        je cmm_LBB13_20
        cmp ebx, 61
        je cmm_LBB13_12
        cmp ebx, 67
        je cmm_LBB13_14
        cmp ebx, 72
        je cmm_LBB13_17
        cmp ebx, 73
        je cmm_LBB13_16
        cmp ebx, 80
        je cmm_LBB13_13
        cmp ebx, 1
        jne cmm_LBB13_26
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB13_88
        mov dword[cancelled], 1
        jmp cmm_LBB13_32
cmm_LBB13_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z23EventChooseSearchInPathv
cmm_LBB13_13:
        mov edi, dword[selection]
        inc edi
        jmp cmm_LBB13_19
cmm_LBB13_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z21EventShowFileInFolderv
cmm_LBB13_15:
        mov eax, dword[match_count]
        dec eax
        mov edi, dword[selection]
        add edi, 10
        cmp edi, eax
        cmovge edi, eax
        jmp cmm_LBB13_19
cmm_LBB13_16:
        mov edi, dword[selection]
        add edi, -10
        jmp cmm_LBB13_19
cmm_LBB13_17:
        mov edi, dword[selection]
cmm_LBB13_18:
        dec edi
cmm_LBB13_19:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10select_rowi
cmm_LBB13_20:
        cmp dword[active_field], 2
        jne cmm_LBB13_30
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12EventRunFilev
cmm_LBB13_22:
        mov eax, dword[active_field]
        cmp eax, 1
        je cmm_LBB13_33
        test eax, eax
        jne cmm_LBB13_35
        push 1
        jmp cmm_LBB13_25
cmm_LBB13_26:
        cmp dword[active_field], 2
        jne cmm_LBB13_31
        cmp ebx, 79
        je cmm_LBB13_41
        cmp ebx, 71
        jne cmm_LBB13_32
        xor edi, edi
        jmp cmm_LBB13_19
cmm_LBB13_30:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB13_31:
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB13_37
cmm_LBB13_32:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB13_33:
        mov eax, dword[match_count]
        test eax, eax
        je cmm_LBB13_35
        push 2
cmm_LBB13_25:
        pop rdi
        jmp cmm_LBB13_36
cmm_LBB13_35:
        xor edi, edi
cmm_LBB13_36:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11focus_fieldi
cmm_LBB13_37:
        cmp dword[active_field], 0
        lea rax, [query]
        lea rbx, [folder]
        cmove rbx, rax
        cmp dword[_ZL12key_scancode], 83
        jne cmm_LBB13_39
        mov rax, 72057594037927936
        test qword[_ZL7cmm_key], rax
        jne cmm_LBB13_54
cmm_LBB13_39:
        mov r14d, dword[_ZL11key_editbox]
        mov r15d, r14d
        shr r15d, 16
        mov r12d, r14d
        shr r12d, 8
        mov r13d, r12d
        and r13d, 255
        je cmm_LBB13_42
        xor edi, edi
        mov esi, r15d
        call _ZL17cmm_key_characterhh
        cmp al, r12b
        mov eax, 0
        cmove r13d, eax
        jmp cmm_LBB13_43
cmm_LBB13_41:
        mov edi, dword[match_count]
        jmp cmm_LBB13_18
cmm_LBB13_42:
        xor r13d, r13d
cmm_LBB13_43:
        mov rdi, rbx
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_key]
        mov rsi, rcx
        shr rsi, 40
        mov edi, dword[rbx + 56]
        mov r12d, edi
        and r12d, 65536
        shr ecx, 8
        and ecx, 2097151
        cmove ecx, r13d
        cmp r14d, dword[_ZL11key_editbox]
        cmovne ecx, r13d
        test r12d, r12d
        cmove ecx, r13d
        mov r14, rax
        mov eax, esi
        and eax, 12
        cmp eax, 4
        jne cmm_LBB13_67
        mov rdx, qword[rbx + 40]
        test rdx, rdx
        setne al
        mov r8d, edi
        and r8d, 2050
        cmp r8d, 2
        sete r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB13_67
        lea eax, [r15 - 45]
        cmp eax, 1
        ja cmm_LBB13_55
        test dil, 4
        je cmm_LBB13_32
        mov eax, dword[rbx + 64]
        movzx ecx, word[rbx + 76]
        cmp eax, ecx
        je cmm_LBB13_32
        mov esi, dword[rbx + 60]
        cmp esi, ecx
        jb cmm_LBB13_32
        cmp eax, esi
        ja cmm_LBB13_32
        cmp esi, dword[rbx + 32]
        ja cmm_LBB13_32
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
        jne cmm_LBB13_32
        test rax, rax
        jne cmm_LBB13_32
        mov rax, qword[_ZL7cmm_box+24]
        mov rdi, rbx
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
cmm_LBB13_54:
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL17edit_box_set_textIPKcEvmT_
cmm_LBB13_55:
        cmp r15d, 47
        jne cmm_LBB13_67
        lea rdi, [rbp - 72]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB13_32
        mov r15, rax
        sub r15d, 1
        jb cmm_LBB13_32
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB13_32
        cmp r13, 196605
        ja cmm_LBB13_32
        cmp dword[rbp - 56], 0
        jne cmm_LBB13_32
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB13_32
        mov qword[rbp - 64], rbx
        mov rsi, qword[rbp - 48]
        add rsi, 12
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r15d
        mov rbx, rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB13_84
        lea eax, [r13 + 12]
        mov rdx, qword[rbp - 48]
        mov dword[rdx], eax
        mov eax, dword[rbp - 56]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rdx + 4], ecx
        jne cmm_LBB13_65
        mov eax, dword[rbp - 52]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 8], eax
cmm_LBB13_65:
        mov rax, qword[rbp - 48]
        mov byte[rax + r13 + 12], 0
        mov eax, dword[rax]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB13_68
        add eax, -13
        cmp byte[rbx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB13_69
cmm_LBB13_67:
        movzx r8d, sil
        mov rax, qword[_ZL7cmm_box+32]
        mov rdi, rbx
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
cmm_LBB13_68:
        xor r13d, r13d
cmm_LBB13_69:
        mov rax, qword[rbp - 48]
        mov r15d, dword[rax + 8]
        test r12d, r12d
        je cmm_LBB13_77
        test r15d, r15d
        je cmm_LBB13_81
        test r13d, r13d
        je cmm_LBB13_84
        mov rax, qword[rbp - 64]
        cmp r13d, dword[rax + 32]
        ja cmm_LBB13_84
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_84
        mov r15, rax
        xor eax, eax
cmm_LBB13_75:
        cmp r12, rax
        je cmm_LBB13_85
        mov cl, byte[rbx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB13_75
cmm_LBB13_77:
        mov ecx, r13d
        test r13d, r13d
        je cmm_LBB13_82
        cmp r15d, 1
        je cmm_LBB13_82
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_84
        mov r12, rax
        mov rdi, rbx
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
        jmp cmm_LBB13_82
cmm_LBB13_81:
        mov ecx, r13d
cmm_LBB13_82:
        test rcx, rcx
        jle cmm_LBB13_84
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, rbx
        call qword[_ZL7cmm_box+24]
cmm_LBB13_84:
        mov rsi, qword[rbp - 48]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB13_32
cmm_LBB13_85:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB13_87
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB13_87:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
        jmp cmm_LBB13_84
cmm_LBB13_88:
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
_ZL17edit_box_set_textIPKcEvmT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        mov rdi, r14
        mov rsi, rax
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp rcx
_Z7pointerv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call _ZL13cmm_mouse_getv
        mov ecx, dword[_ZL5mouse.0]
        lea eax, [rcx - 24]
        cmp eax, 592
        setb sil
        mov eax, dword[_ZL5mouse.1]
        lea edx, [rax - 102]
        cmp edx, 180
        setb dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB16_8
        mov esi, dword[_ZL5mouse.19]
        test esi, esi
        je cmm_LBB16_2
        lea eax, [rsi + 2*rsi]
        add eax, dword[selection]
        mov edi, dword[match_count]
        dec edi
        cmp eax, edi
        cmovl edi, eax
        pop rbx
        pop r14
        pop rbp
        jmp _Z10select_rowi
cmm_LBB16_2:
        cmp dword[_ZL5mouse.7], 0
        je cmm_LBB16_8
        mov ebx, dword[_ZL5mouse.5]
        mov esi, dword[_ZL5mouse.4]
        or esi, ebx
        je cmm_LBB16_8
        movzx eax, dl
        mov cl, 18
        div cl
        movzx edi, al
        add edi, dword[page]
        mov eax, dword[active_field]
        xor eax, 2
        mov ecx, edi
        xor ecx, dword[selection]
        or ecx, eax
        sete r14b
        call _Z10select_rowi
        test eax, eax
        je cmm_LBB16_19
        push 2
        pop rdi
        call _Z11focus_fieldi
        test ebx, ebx
        je cmm_LBB16_6
        pop rbx
        pop r14
        pop rbp
        jmp _Z21EventShowFileInFolderv
cmm_LBB16_8:
        test byte[_ZL5mouse.2+1], 1
        je cmm_LBB16_17
        add ecx, -500
        lea edx, [rax - 38]
        cmp ecx, 115
        ja cmm_LBB16_13
        cmp edx, 21
        ja cmm_LBB16_11
        xor edi, edi
        call _Z11focus_fieldi
        pop rbx
        pop r14
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB16_13:
        xor edi, edi
        cmp edx, 22
        jb cmm_LBB16_16
        add eax, -65
        cmp eax, 21
        ja cmm_LBB16_17
        push 1
        pop rdi
cmm_LBB16_16:
        call _Z11focus_fieldi
        jmp cmm_LBB16_17
cmm_LBB16_11:
        add eax, -65
        cmp eax, 21
        ja cmm_LBB16_17
        pop rbx
        pop r14
        pop rbp
        jmp _Z23EventChooseSearchInPathv
cmm_LBB16_17:
        cmp dword[active_field], 2
        je cmm_LBB16_19
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB16_23
cmm_LBB16_19:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB16_23:
        cmp dword[active_field], 0
        lea rax, [query]
        lea rbx, [folder]
        cmove rbx, rax
        mov rdi, rbx
        call _ZL11edit_canvasm
        mov r9, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        mov rdi, rbx
        mov rsi, rax
        pop rbx
        pop r14
        pop rbp
        jmp r9
cmm_LBB16_6:
        test r14b, r14b
        je cmm_LBB16_19
        pop rbx
        pop r14
        pop rbp
        jmp _Z12EventRunFilev
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB17_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB17_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[_ZL5mouse.19], 0
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        movsx r15d, bx
        mov r12d, ebx
        sar r12d, 16
        mov rdi, rax
        shr rdi, 40
        shr rbx, 32
        mov r13d, ebx
        or r13d, edi
        and r13d, 7
        mov ecx, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        mov esi, dword[_ZL5mouse.14]
        test esi, esi
        setne al
        test r13d, r13d
        sete r8b
        and r8b, al
        mov eax, r13d
        cmovne eax, esi
        mov r9d, eax
        mov dword[_ZL5mouse.3], eax
        mov r10d, eax
        and r10d, 1
        shr r9d, 1
        and r9d, 1
        xor r11d, r11d
        movzx eax, r8b
        mov dword[_ZL5mouse.8], eax
        mov dword[_ZL5mouse.4], r10d
        mov dword[_ZL5mouse.5], r9d
        test dil, 7
        setne r11b
        mov dword[_ZL5mouse.7], r11d
        je cmm_LBB17_4
        mov byte[_ZL5mouse.10], 0
        mov cl, 1
        jmp cmm_LBB17_8
cmm_LBB17_4:
        xor ecx, r15d
        xor edx, r12d
        or edx, ecx
        setne cl
        test esi, esi
        je cmm_LBB17_6
        test cl, cl
        je cmm_LBB17_6
        mov byte[_ZL5mouse.10], 1
        xor ecx, ecx
        jmp cmm_LBB17_8
cmm_LBB17_6:
        mov cl, byte[_ZL5mouse.10]
        xor cl, 1
cmm_LBB17_8:
        mov byte[_ZL5mouse.12], 0
        test eax, eax
        je cmm_LBB17_16
        test cl, 1
        je cmm_LBB17_16
        call cmm_ticks
        mov r14, rax
        push 13
        pop rdi
        push 49
        pop rsi
        push 2
        pop rdx
        push -1
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov ecx, dword[_ZL5mouse.3]
        cmp dword[_ZL5mouse.15], ecx
        jne cmm_LBB17_15
        cmp r15d, dword[_ZL5mouse.16]
        jne cmm_LBB17_15
        cmp r12d, dword[_ZL5mouse.17]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB17_15
        mov rdx, r14
        sub rdx, qword[_ZL5mouse.18]
        cmp rdx, rax
        ja cmm_LBB17_15
        mov byte[_ZL5mouse.12], 1
cmm_LBB17_15:
        mov qword[_ZL5mouse.18], r14
        mov dword[_ZL5mouse.16], r15d
        mov dword[_ZL5mouse.17], r12d
        cmp byte[_ZL5mouse.12], 0
        mov eax, 0
        cmovne ecx, eax
        mov dword[_ZL5mouse.15], ecx
        mov eax, dword[_ZL5mouse.8]
cmm_LBB17_16:
        test eax, eax
        je cmm_LBB17_18
        mov byte[_ZL5mouse.10], 0
cmm_LBB17_18:
        mov dword[_ZL5mouse.14], r13d
        mov dword[_ZL5mouse.0], r15d
        mov dword[_ZL5mouse.1], r12d
        mov dword[_ZL5mouse.2], ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z11status_texti:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB18_2
        lea rax, [cmm_L_str_9]
        jmp cmm_LBB18_10
cmm_LBB18_2:
        mov rax, qword[open_error]
        test rax, rax
        jne cmm_LBB18_10
        cmp dword[root_error], 0
        je cmm_LBB18_5
        lea rax, [cmm_L_str_10]
        jmp cmm_LBB18_10
cmm_LBB18_5:
        cmp dword[incomplete], 0
        je cmm_LBB18_7
        lea rax, [cmm_L_str_11]
        jmp cmm_LBB18_10
cmm_LBB18_7:
        mov eax, dword[cancelled]
        test eax, eax
        je cmm_LBB18_9
        lea rax, [cmm_L_str_12]
        jmp cmm_LBB18_10
cmm_LBB18_9:
        cmp dword[active_field], 2
        lea rcx, [cmm_L_str_13]
        lea rax, [cmm_L_str_14]
        cmove rax, rcx
cmm_LBB18_10:
        pop rbp
        ret
_Z5painti:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4184
        mov dword[rbp - 44], edi
        mov ebx, dword[match_count]
        cmp dword[cmm_frame_pixels], 204799
        jbe cmm_LBB19_33
        cmp dword[frame_w], 640
        jne cmm_LBB19_5
        cmp dword[frame_h], 320
        jne cmm_LBB19_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB19_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB19_7
cmm_LBB19_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20972160
        mov ecx, 13107392
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB19_33
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 640
        mov dword[frame_h], 320
cmm_LBB19_7:
        mov dword[rbp - 48], ebx
        movsxd rax, ebx
        mov qword[rbp - 64], rax
        lea r14, [cmm_L_str_15]
        push 13
        pop rdi
        push 35
        pop rsi
        push 6
        pop rcx
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 320
        mov r8d, 1582386
        call _ZL7DrawBariiiij
        push 24
        pop rbx
        push 14
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11397364
        mov r8, r14
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_16]
        push 42
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_17]
        push 69
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        mov eax, dword[active_field]
        test eax, eax
        mov r15d, 3561074
        mov r14d, 2505548
        mov ecx, 2505548
        cmove ecx, r15d
        mov dword[query+12], ecx
        lea rdi, [query]
        cmp eax, 1
        mov eax, 2505548
        cmove eax, r15d
        mov dword[folder+12], eax
        lea rbx, [folder]
        call _ZL13edit_box_drawm
        mov rdi, rbx
        call _ZL13edit_box_drawm
        push 38
        pop rsi
        push 116
        pop rbx
        push 22
        pop r12
        mov edi, 500
        mov edx, ebx
        mov ecx, r12d
        mov r8d, 3561074
        call _ZL7DrawBariiiij
        push 41
        pop rsi
        mov r13d, 15330802
        mov edi, 514
        mov edx, 144
        mov ecx, 15330802
        lea r8, [cmm_L_str_15]
        call _ZL9WriteTextiiijPKc
        cmp dword[rbp - 44], 0
        cmove r14d, r15d
        mov eax, 11320525
        cmovne r13d, eax
        push 65
        pop rsi
        mov edi, 500
        mov edx, ebx
        mov ecx, r12d
        mov r8d, r14d
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_18]
        push 68
        pop rsi
        mov edi, 514
        mov edx, 144
        mov ecx, r13d
        call _ZL9WriteTextiiijPKc
        mov r13d, dword[page]
        movsxd r12, r13d
        imul r15d, r12d, 18
        add r15d, 103
        mov rax, r12
        shl rax, 4
        lea rcx, [results]
        lea r14, [rax + rcx]
        add r14, 8
        mov ebx, r13d
cmm_LBB19_8:
        cmp r12, qword[rbp - 64]
        jge cmm_LBB19_10
        lea eax, [rbx + 10]
        cdqe
        cmp r12, rax
        jge cmm_LBB19_10
        cmp r13d, dword[selection]
        jne cmm_LBB19_18
        imul eax, ebx, -18
        lea esi, [r15 + rax]
        dec esi
        push 24
        pop rdi
        mov edx, 592
        push 17
        pop rcx
        mov r8d, 3561074
        call _ZL7DrawBariiiij
cmm_LBB19_18:
        imul ebx, ebx, -18
        mov rax, qword[r14 - 8]
        test rax, rax
        je cmm_LBB19_26
        mov dword[rbp - 120], 1
        lea ecx, [r15 + rbx]
        mov word[rbp - 116], cx
        mov dword[rbp - 114], 524318
        mov word[rbp - 110], 568
        mov qword[rbp - 108], 1
        mov qword[rbp - 100], 15330802
        mov qword[rbp - 88], rax
        lea rax, [rbp - 4224]
        mov qword[rbp - 80], rax
        mov rax, 17592186044416
        mov qword[rbp - 72], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB19_22
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_33]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB19_33
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB19_22:
        mov dword[rbp - 52], r13d
        lea r13, [rbp - 120]
        mov rdi, r13
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB19_25
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_34]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB19_33
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB19_25:
        cmp dword[rbp - 120], 1
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        cmove rsi, rcx
        mov rdi, r13
        call rax
        mov r13d, dword[rbp - 52]
cmm_LBB19_26:
        cmp byte[r14], 0
        je cmm_LBB19_28
        add ebx, r15d
        mov edi, 602
        mov esi, ebx
        mov edx, 144
        mov ecx, 11320525
        lea r8, [cmm_L_str_2]
        call _ZL9WriteTextiiijPKc
cmm_LBB19_28:
        inc r12
        mov ebx, dword[page]
        inc r13d
        add r15d, 18
        add r14, 16
        jmp cmm_LBB19_8
cmm_LBB19_10:
        cmp dword[has_run], 0
        jne cmm_LBB19_12
        cmp qword[open_error], 0
        jne cmm_LBB19_12
        lea r8, [cmm_L_str_20]
        push 24
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        jmp cmm_LBB19_32
cmm_LBB19_12:
        mov edi, dword[rbp - 48]
        mov ecx, edi
        neg ecx
        cmovs ecx, edi
        lea r8, [_ZZL4itoaiE3buf+10]
        push 10
        pop rsi
cmm_LBB19_13:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[r8], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB19_13
        test edi, edi
        js cmm_LBB19_29
        inc r8
        jmp cmm_LBB19_30
cmm_LBB19_29:
        mov byte[r8], 45
cmm_LBB19_30:
        push 24
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11397364
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_19]
        push 60
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        mov edi, dword[rbp - 44]
        call _Z11status_texti
        mov edi, 169
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        mov r8, rax
cmm_LBB19_32:
        call _ZL9WriteTextiiijPKc
        add rsp, 4184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB19_33:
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
        jne cmm_LBB20_43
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
cmm_LBB20_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB20_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB20_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB20_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB20_44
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
cmm_LBB20_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB20_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB20_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB20_11:
        inc ebx
        jmp cmm_LBB20_7
cmm_LBB20_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB20_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB20_14:
        cmp edi, 1
        jg cmm_LBB20_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB20_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB20_42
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
cmm_LBB20_18:
        cmp r13d, 1
        jg cmm_LBB20_42
        cmp ebx, 7
        ja cmm_LBB20_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB20_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB20_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB20_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB20_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB20_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB20_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB20_34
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
        jne cmm_LBB20_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB20_34
cmm_LBB20_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB20_34
cmm_LBB20_26:
        test dword[rbp - 132], eax
        jne cmm_LBB20_27
        jmp cmm_LBB20_34
cmm_LBB20_24:
        test dword[rbp - 52], ecx
        je cmm_LBB20_25
cmm_LBB20_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB20_18
cmm_LBB20_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB20_26
        jmp cmm_LBB20_34
cmm_LBB20_32:
        mov bl, cl
        inc ebx
cmm_LBB20_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB20_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB20_27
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
cmm_LBB20_37:
        sub ebx, 1
        jb cmm_LBB20_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB20_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB20_41:
        inc r15d
        dec r14d
        jmp cmm_LBB20_37
cmm_LBB20_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB20_35
cmm_LBB20_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB20_14
cmm_LBB20_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB20_5
cmm_LBB20_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB20_2
cmm_LBB20_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13edit_box_drawm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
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
        jne cmm_LBB22_4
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
cmm_LBB22_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB22_6
        jmp cmm_LBB22_3
cmm_LBB22_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB22_6:
        cmp r11, rdx
        jl cmm_LBB22_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB22_2
cmm_LBB22_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB22_4:
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je cmm_LBB23_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB23_2:
        cmp eax, 4095
        je cmm_LBB23_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB23_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB23_2
cmm_LBB23_3:
        mov eax, 4095
cmm_LBB23_4:
        mov byte[rax + rcx], 0
cmm_LBB23_5:
        cmp byte[_ZL5param], 45
        jne cmm_LBB23_16
        cmp byte[_ZL5param+1], 45
        jne cmm_LBB23_16
        cmp byte[_ZL5param+2], 114
        jne cmm_LBB23_16
        cmp byte[_ZL5param+3], 111
        jne cmm_LBB23_16
        cmp byte[_ZL5param+4], 111
        jne cmm_LBB23_16
        cmp byte[_ZL5param+5], 116
        jne cmm_LBB23_16
        cmp byte[_ZL5param+6], 32
        jne cmm_LBB23_16
        cmp byte[_ZL5param+7], 0
        je cmm_LBB23_16
        lea rdi, [query]
        lea rsi, [cmm_L_str_8]
        call _ZL17edit_box_set_textIPKcEvmT_
        lea rdi, [folder]
        lea rsi, [_ZL5param+7]
        call _ZL17edit_box_set_textIPcEvmT_
        jmp cmm_LBB23_17
cmm_LBB23_16:
        lea rdi, [query]
        lea rsi, [_ZL5param]
        call _ZL17edit_box_set_textIPcEvmT_
        lea rdi, [folder]
        lea rsi, [cmm_L_str_2]
        call _ZL17edit_box_set_textIPKcEvmT_
cmm_LBB23_17:
        xor r12d, r12d
cmm_LBB23_18:
        cmp r12d, 1
        mov r13d, 0
        sbb r13, r13
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB23_19
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB23_22
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB23_22:
        or r13, 10
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse.14]
cmm_LBB23_23:
        mov r15, r13
        test r13, r13
        mov rdx, r13
        push 1
        pop rax
        cmovne rdx, rax
        test r12d, r12d
        cmove rdx, r13
        mov esi, 33557023
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12d, r12d
        je cmm_LBB23_32
        test rax, rax
        jne cmm_LBB23_32
        mov ebx, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov r13d, dword[_ZL5mouse.14]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp ebx, dword[_ZL5mouse.0]
        jne cmm_LBB23_29
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB23_29
        mov eax, dword[_ZL5mouse.2]
        mov ecx, eax
        and ecx, 7
        cmp r13d, ecx
        jne cmm_LBB23_29
        and eax, 1792
        jne cmm_LBB23_29
        push -1
        pop r13
        test r15, r15
        js cmm_LBB23_23
        lea r13, [r15 - 1]
        cmp r15, 2
        jae cmm_LBB23_23
        jmp cmm_LBB23_46
cmm_LBB23_19:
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
        jmp cmm_LBB23_46
cmm_LBB23_29:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
        jmp cmm_LBB23_36
cmm_LBB23_32:
        test rax, rax
        js cmm_LBB23_47
        test al, 16
        jne cmm_LBB23_47
        bt eax, 25
        jae cmm_LBB23_36
        and dword[_ZL5mouse.2], 0
        and dword[_ZL5mouse.15], 0
        mov byte[_ZL5mouse.10], 0
        and dword[_ZL5mouse.14], 0
cmm_LBB23_36:
        mov rcx, rax
        or rcx, 2
        test eax, 67108868
        cmove rcx, rax
        mov eax, ecx
        and eax, 514
        cmp eax, 512
        jne cmm_LBB23_38
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB23_41:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
        jmp cmm_LBB23_46
cmm_LBB23_38:
        bt ecx, 11
        jb cmm_LBB23_46
        test cl, 2
        jne cmm_LBB23_40
        test cl, 8
        jne cmm_LBB23_43
        test cl, 1
        je cmm_LBB23_46
        call _Z8keypressv
cmm_LBB23_46:
        mov r12d, dword[running]
        mov edi, r12d
        call _Z5painti
        jmp cmm_LBB23_18
cmm_LBB23_40:
        call _ZL13cmm_mouse_getv
        jmp cmm_LBB23_41
cmm_LBB23_43:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.19], eax
        jmp cmm_LBB23_41
cmm_LBB23_47:
        call _ZL11ExitProcessv
_ZL17edit_box_set_textIPcEvmT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        mov rdi, r14
        mov rsi, rax
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp rcx
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB25_1
        push -1
        pop rax
cmm_LBB25_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB25_3
        jmp cmm_LBB25_4
cmm_LBB25_1:
        xor eax, eax
cmm_LBB25_4:
        pop rbp
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB26_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB26_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB26_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB26_4
cmm_LBB26_6:
        pop rbp
        ret
cmm_LBB26_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB27_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB27_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB28_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rbx, rax
        seta al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB28_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB29_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB29_1:
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB30_1
cmm_LBB30_22:
        pop rbp
        ret
cmm_LBB30_1:
        cmp sil, 71
        je cmm_LBB30_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB30_13
        cmp eax, 73
        je cmm_LBB30_17
        cmp eax, 75
        je cmm_LBB30_5
        cmp eax, 83
        je cmm_LBB30_19
        cmp eax, 79
        je cmm_LBB30_16
        cmp eax, 80
        je cmm_LBB30_14
        cmp eax, 81
        je cmm_LBB30_18
        cmp eax, 82
        je cmm_LBB30_20
        cmp eax, 77
        jne cmm_LBB30_21
        mov al, -77
        jmp cmm_LBB30_22
cmm_LBB30_14:
        mov al, -79
        jmp cmm_LBB30_22
cmm_LBB30_13:
        mov al, -78
        jmp cmm_LBB30_22
cmm_LBB30_20:
        mov al, -71
        jmp cmm_LBB30_22
cmm_LBB30_18:
        mov al, -73
        jmp cmm_LBB30_22
cmm_LBB30_5:
        mov al, -80
        jmp cmm_LBB30_22
cmm_LBB30_21:
        xor eax, eax
        jmp cmm_LBB30_22
cmm_LBB30_16:
        mov al, -75
        jmp cmm_LBB30_22
cmm_LBB30_19:
        mov al, -74
        jmp cmm_LBB30_22
cmm_LBB30_15:
        mov al, -76
        jmp cmm_LBB30_22
cmm_LBB30_17:
        mov al, -72
        jmp cmm_LBB30_22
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
cmm_LBB32_1:
        cmp rcx, rdi
        jae cmm_LBB32_4
        cmp ebx, 22
        je cmm_LBB32_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB32_1
cmm_LBB32_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB32_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB32_11
cmm_LBB32_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB32_7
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
        js cmm_LBB32_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB32_10
cmm_LBB32_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB32_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB32_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB32_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB32_11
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
        mov dword[rbp - 68], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB34_55
        mov r10d, dword[rbp - 52]
        mov eax, r10d
        and eax, 16
        and r10d, 15
        inc r10d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 84], ecx
        xor ecx, ecx
        test eax, eax
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 92], edx
        inc ecx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 48], r10d
cmm_LBB34_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB34_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB34_55
        test sil, sil
        js cmm_LBB34_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB34_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB34_18
cmm_LBB34_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB34_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB34_8:
        cmp rdi, rcx
        jae cmm_LBB34_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB34_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB34_8
cmm_LBB34_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB34_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB34_18
cmm_LBB34_14:
        cmp ecx, 4
        jne cmm_LBB34_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB34_18
cmm_LBB34_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        je cmm_LBB34_17
        jmp cmm_LBB34_18
cmm_LBB34_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB34_18:
        lea r8d, [r12 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, r14d
        mov dword[rbp - 60], ecx
        cmp ecx, eax
        jg cmm_LBB34_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB34_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB34_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB34_22
cmm_LBB34_31:
        cmp r12d, 128
        jb cmm_LBB34_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB34_33
cmm_LBB34_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB34_30
        mov edx, 917504
        lea rdi, [cmm_L_str_32]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB34_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB34_22:
        test rcx, rcx
        je cmm_LBB34_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB34_33:
        test r11, r11
        je cmm_LBB34_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB34_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB34_2
        test byte[rbp - 52], 16
        jne cmm_LBB34_56
        cmp r8d, 28672
        jae cmm_LBB34_39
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
        jmp cmm_LBB34_40
cmm_LBB34_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB34_40
cmm_LBB34_39:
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
cmm_LBB34_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB34_41:
        cmp rcx, rax
        jae cmm_LBB34_42
        cmp r8d, 28671
        ja cmm_LBB34_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB34_48
cmm_LBB34_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB34_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB34_41
cmm_LBB34_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB34_43:
        cmp r9d, ebx
        je cmm_LBB34_44
        cmp r8d, 28671
        ja cmm_LBB34_51
        lea eax, [r15 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r15d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB34_52
cmm_LBB34_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB34_52:
        test edx, r13d
        je cmm_LBB34_54
        mov edi, r14d
        mov esi, dword[rbp - 100]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 68]
        mov r12d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r12d
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB34_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB34_43
cmm_LBB34_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB34_35
cmm_LBB34_27:
        test rcx, rcx
        je cmm_LBB34_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB34_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB34_30:
        cmp r12d, 128
        push 63
        pop rax
        cmovae r12d, eax
        mov byte[rbp - 42], r12b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 68]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 48]
        jmp cmm_LBB34_2
cmm_LBB34_55:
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
        jne cmm_LBB35_10
        lea rdx, [cmm_L_str_24]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB35_12
        mov rbx, rax
        lea rcx, [cmm_L_str_25]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_26]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_27]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_28]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_29]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_30]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB35_11
        lea rsi, [cmm_L_str_31]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB35_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB35_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB35_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB35_12:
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
        jle cmm_LBB36_2
        mov qword[rbx], rax
cmm_LBB36_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 46,0
cmm_L_str_1:
        db 46,46,0
cmm_L_str_2:
        db 47,0
cmm_L_str_3:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,102,111,108,100,101,114,32,100,105,97,108,111,103,46,0
cmm_L_str_4:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
cmm_L_str_5:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,70,105,108,101,115,46,0
cmm_L_str_6:
        db 47,83,89,83,47,64,79,80,69,78,0
cmm_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,79,112,101,110,46,0
cmm_L_str_8:
        db 1 dup 0
cmm_L_str_9:
        db 83,101,97,114,99,104,105,110,103,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
cmm_L_str_10:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,115,116,97,114,116,105,110,103,32,100,105,114,101,99,116,111,114,121,46,0
cmm_L_str_11:
        db 83,111,109,101,32,114,101,115,117,108,116,115,32,111,114,32,100,105,114,101,99,116,111,114,105,101,115,32,119,101,114,101,32,111,109,105,116,116,101,100,46,0
cmm_L_str_12:
        db 83,101,97,114,99,104,32,99,97,110,99,101,108,108,101,100,46,0
cmm_L_str_13:
        db 69,110,116,101,114,32,111,112,101,110,115,46,32,70,57,32,115,104,111,119,115,32,105,110,32,70,105,108,101,115,46,32,84,97,98,32,101,100,105,116,115,46,0
cmm_L_str_14:
        db 70,57,32,111,112,101,110,115,32,116,104,101,32,114,101,115,117,108,116,32,105,110,32,70,105,108,101,115,46,0
cmm_L_str_15:
        db 83,101,97,114,99,104,0
cmm_L_str_16:
        db 70,105,108,101,32,110,97,109,101,0
cmm_L_str_17:
        db 83,101,97,114,99,104,32,105,110,0
cmm_L_str_18:
        db 66,114,111,119,115,101,32,70,51,0
cmm_L_str_19:
        db 114,101,115,117,108,116,40,115,41,0
cmm_L_str_20:
        db 69,110,116,101,114,32,115,101,97,114,99,104,101,115,46,32,84,97,98,32,115,119,105,116,99,104,101,115,32,102,105,101,108,100,115,46,0
cmm_L_str_21:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_22:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_23:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_24:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_25:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_26:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_27:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_28:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_29:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_30:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_31:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_32:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_33:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_34:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
align 16
cmm_initial:
        align 8
        query = cmm_rw + ($ - cmm_initial)
        dd 372
        dd 119
        dd 39
        dd 2505548
        dd 5803442
        dd 3561074
        dd 2505548
        dd 283766258
        dd 1023
        db 4 dup 0
        dq needle
        dq 0
        dd 81922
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
        folder = cmm_rw + ($ - cmm_initial)
        dd 372
        dd 119
        dd 66
        dd 2505548
        dd 5803442
        dd 3561074
        dd 2505548
        dd 283766258
        dd 4095
        db 4 dup 0
        dq root
        dq 0
        dd 81920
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
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        open_folder_dialog = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq 0
        dq 0
        dq 0
        dq chosen_dir
        dq 4096
        dq 0
        dq _ZL16open_dialog_path
        dq _Z18draw_window_searchv
        dd 0
        db 4 dup 0
        dq chosen_path
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
needle:
        rb 1024
        align 16
root:
        rb 4096
        align 4
active_field:
        dd 0
        align 4
selection:
        dd 0
        align 4
page:
        dd 0
        align 4
has_run:
        dd 0
        align 8
open_error:
        dq 0
        align 16
chosen_path:
        rb 4096
        align 16
chosen_dir:
        rb 4096
        align 16
folders:
        rb 32768
        align 4
folder_write:
        dd 0
        align 16
results:
        rb 8192
        align 4
running:
        dd 0
        align 4
cancelled:
        dd 0
        align 4
match_count:
        dd 0
        align 4
root_error:
        dd 0
        align 4
incomplete:
        dd 0
        align 8
paths:
        dq 0
        align 4
_ZL12key_scancode:
        rb 4
        align 8
_ZL7cmm_key:
        rb 8
        align 8
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 8
_ZL5mouse.2:
        rb 4
        align 4
_ZL5mouse.3:
        rb 4
        align 8
_ZL5mouse.4:
        rb 4
        align 4
_ZL5mouse.5:
        rb 4
        align 4
_ZL5mouse.7:
        rb 4
        align 8
_ZL5mouse.8:
        rb 4
        align 8
_ZL5mouse.10:
        rb 1
        align 8
_ZL5mouse.12:
        rb 1
        align 8
_ZL5mouse.14:
        rb 4
        align 4
_ZL5mouse.15:
        rb 4
        align 8
_ZL5mouse.16:
        rb 4
        align 4
_ZL5mouse.17:
        rb 4
        align 8
_ZL5mouse.18:
        rb 8
        align 8
_ZL5mouse.19:
        rb 4
        align 16
_ZL5param:
        rb 4096
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL11key_editbox:
        rb 4
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
