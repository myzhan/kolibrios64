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
        lea eax, [rbx - 65521]
        cmp eax, -65520
        jae cmm_LBB1_2
        xor r15d, r15d
        jmp cmm_LBB1_7
cmm_LBB1_2:
        mov r14, rdi
        mov rax, qword[paths]
        test rax, rax
        je cmm_LBB1_4
        mov ecx, ebx
        mov r15d, dword[rax + 8]
        mov edx, 65520
        sub rdx, r15
        cmp rdx, rcx
        jae cmm_LBB1_6
cmm_LBB1_4:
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
        jle cmm_LBB1_7
        mov rcx, qword[paths]
        mov qword[rax], rcx
        and dword[rax + 8], 0
        mov qword[paths], rax
cmm_LBB1_6:
        mov ecx, r15d
        lea r15, [rax + rcx]
        add r15, 12
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call _ZL6memmovmmj
        mov rax, qword[paths]
        add dword[rax + 8], ebx
cmm_LBB1_7:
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
        lea rsi, [rcx + rbp]
        add rsi, -60
        mov byte[rsi - 1], 46
        add eax, 4
        xor edx, edx
cmm_LBB3_8:
        cmp rdx, 3
        je cmm_LBB3_12
        mov dil, byte[r15 + rdx + 24]
        cmp dil, 32
        je cmm_LBB3_11
        mov byte[rsi + rdx], dil
        inc rdx
        jmp cmm_LBB3_8
cmm_LBB3_11:
        lea eax, [rcx + rdx]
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
        mov ebx, dword[match_count]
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
        movsxd rcx, dword[folder_write]
        cmp rcx, 4096
        setl dl
        mov sil, byte[rbp - 41]
        and sil, dl
        cmp sil, 1
        jne cmm_LBB3_41
        lea edx, [rcx + 1]
        mov dword[folder_write], edx
        lea rdx, [folders]
        mov qword[rdx + 8*rcx], rax
cmm_LBB3_41:
        test r13b, r13b
        jne cmm_LBB3_43
        movsxd rcx, ebx
        shl rcx, 4
        lea rdx, [results]
        mov qword[rcx + rdx], rax
        mov byte[rcx + rdx + 8], r14b
        inc ebx
        mov dword[match_count], ebx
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
        je cmm_LBB4_8
        test rsi, rsi
        je cmm_LBB4_8
        xor ecx, ecx
cmm_LBB4_3:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je cmm_LBB4_6
        cmp al, dl
        jne cmm_LBB4_6
        inc rcx
        jmp cmm_LBB4_3
cmm_LBB4_8:
        xor eax, eax
        test rdi, rdi
        setne al
        cmp rsi, 1
        adc eax, -1
        jmp cmm_LBB4_7
cmm_LBB4_6:
        movzx ecx, dl
        sub eax, ecx
cmm_LBB4_7:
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
        and word[scroll1+46], 0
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
        jge cmm_LBB8_5
        mov dword[selection], edi
        mov ecx, dword[page]
        cmp edi, ecx
        jge cmm_LBB8_3
        mov dword[page], edi
        mov ecx, edi
cmm_LBB8_3:
        mov edx, dword[visible]
        add ecx, edx
        push 1
        pop rax
        cmp edi, ecx
        jl cmm_LBB8_5
        sub edi, edx
        inc edi
        mov dword[page], edi
cmm_LBB8_5:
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
        push 41
        pop rdi
        lea rdx, [rbp - 48]
        mov rsi, rbx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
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
        cmp dword[_ZL8cmm_proc+32], 0
        jne cmm_LBB10_38
        mov rax, qword[open_folder_dialog+112]
        test rax, rax
        je cmm_LBB10_38
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB10_38
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB10_17
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB10_17
        push 1
        pop rdx
        lea rsi, [rax + 4]
        add ecx, -4
cmm_LBB10_33:
        cmp rcx, 2
        jb cmm_LBB10_37
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB10_36
        dec rcx
        jmp cmm_LBB10_33
cmm_LBB10_13:
        lea rdx, [cmm_L_str_28]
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
        lea rcx, [cmm_L_str_29]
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
        lea rcx, [cmm_L_str_30]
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
cmm_LBB10_44:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB10_36:
        mov edx, ecx
cmm_LBB10_37:
        mov dword[_ZL8cmm_proc+9280], edx
        lea rbx, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], rbx
cmm_LBB10_38:
        mov rax, qword[open_folder_dialog+64]
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+24], rax
        mov qword[_ZL8cmm_proc+9272], rcx
        lea rdi, [_ZL8cmm_proc+32]
        mov byte[_ZL8cmm_proc+9376], 1
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 2
        je cmm_LBB10_17
        cmp eax, 1
        jne cmm_LBB10_44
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
        jmp cmm_LBB10_44
_Z21EventShowFileInFolderv:
        mov eax, dword[match_count]
        cmp dword[selection], eax
        jge cmm_LBB11_2
        push rbp
        mov rbp, rsp
        mov rax, qword[manager]
        test rax, rax
        lea rdx, [cmm_L_str_4]
        cmovne rdx, rax
        movsxd rax, dword[selection]
        shl rax, 4
        lea rcx, [results]
        mov rcx, qword[rax + rcx]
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
        js cmm_LBB13_33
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
        je cmm_LBB13_93
        mov dword[cancelled], 1
        jmp cmm_LBB13_33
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
        mov edi, dword[visible]
        add edi, dword[selection]
        cmp edi, eax
        cmovge edi, eax
        jmp cmm_LBB13_19
cmm_LBB13_16:
        mov edi, dword[selection]
        sub edi, dword[visible]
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
        jne cmm_LBB13_31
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
        je cmm_LBB13_34
        test eax, eax
        jne cmm_LBB13_36
        push 1
        jmp cmm_LBB13_25
cmm_LBB13_26:
        cmp dword[active_field], 2
        jne cmm_LBB13_32
        cmp ebx, 71
        jne cmm_LBB13_29
        xor edi, edi
        call _Z10select_rowi
        mov ebx, dword[_ZL12key_scancode]
cmm_LBB13_29:
        cmp ebx, 79
        jne cmm_LBB13_33
        mov edi, dword[match_count]
        jmp cmm_LBB13_18
cmm_LBB13_31:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB13_32:
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB13_38
cmm_LBB13_33:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB13_34:
        mov eax, dword[match_count]
        test eax, eax
        je cmm_LBB13_36
        push 2
cmm_LBB13_25:
        pop rdi
        jmp cmm_LBB13_37
cmm_LBB13_36:
        xor edi, edi
cmm_LBB13_37:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11focus_fieldi
cmm_LBB13_38:
        cmp dword[active_field], 0
        lea rax, [query]
        lea rbx, [folder]
        cmove rbx, rax
        cmp dword[_ZL12key_scancode], 83
        jne cmm_LBB13_40
        mov rax, 72057594037927936
        test qword[_ZL7cmm_key], rax
        jne cmm_LBB13_55
cmm_LBB13_40:
        mov r14d, dword[_ZL11key_editbox]
        mov r12d, r14d
        shr r12d, 16
        mov r15d, r14d
        shr r15d, 8
        mov r13d, r15d
        and r13d, 255
        je cmm_LBB13_42
        movzx esi, r12b
        xor edi, edi
        call _ZL17cmm_key_characterhh
        cmp al, r15b
        mov eax, 0
        cmove r13d, eax
        jmp cmm_LBB13_43
cmm_LBB13_42:
        xor r13d, r13d
cmm_LBB13_43:
        mov rdi, rbx
        call _ZL11edit_canvasm
        mov r9, qword[_ZL7cmm_key]
        mov rcx, r9
        shr rcx, 40
        mov esi, dword[rbx + 56]
        mov r15d, esi
        and r15d, 65536
        shr r9d, 8
        and r9d, 2097151
        cmove r9d, r13d
        cmp dword[_ZL11key_editbox], r14d
        cmovne r9d, r13d
        test r15d, r15d
        cmove r9d, r13d
        mov r14, rax
        mov eax, ecx
        and eax, 12
        cmp eax, 4
        jne cmm_LBB13_68
        mov rdx, qword[rbx + 40]
        test rdx, rdx
        je cmm_LBB13_68
        mov eax, esi
        and eax, 2050
        cmp eax, 2
        jne cmm_LBB13_68
        movzx r13d, r12b
        lea eax, [r13 - 45]
        cmp eax, 1
        ja cmm_LBB13_56
        test sil, 4
        je cmm_LBB13_33
        mov eax, dword[rbx + 64]
        movzx ecx, word[rbx + 76]
        cmp eax, ecx
        je cmm_LBB13_33
        mov esi, dword[rbx + 60]
        cmp esi, ecx
        jb cmm_LBB13_33
        cmp eax, esi
        ja cmm_LBB13_33
        cmp esi, dword[rbx + 32]
        ja cmm_LBB13_33
        cmp eax, ecx
        mov esi, ecx
        cmovb ecx, eax
        add rdx, rcx
        mov eax, eax
        sub rax, rsi
        mov rcx, rax
        neg rcx
        cmovs rcx, rax
        mov ecx, ecx
        shr r15d, 16
        xor r15, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r15
        call cmm_call
        cmp r13d, 45
        jne cmm_LBB13_33
        test rax, rax
        jne cmm_LBB13_33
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
cmm_LBB13_55:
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
cmm_LBB13_56:
        cmp r13d, 47
        jne cmm_LBB13_68
        lea rdi, [rbp - 72]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB13_33
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB13_33
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        test rax, rax
        jle cmm_LBB13_33
        mov r13, rax
        mov eax, dword[rbp - 56]
        cmp eax, 1
        mov ecx, 67108864
        mov edx, 8388608
        cmove rdx, rcx
        cmp r13, rdx
        ja cmm_LBB13_33
        cmp r13, 196605
        ja cmm_LBB13_33
        and eax, -5
        jne cmm_LBB13_33
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB13_33
        mov qword[rbp - 64], rbx
        mov rsi, qword[rbp - 48]
        add rsi, 12
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r12d
        mov rbx, rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB13_89
        lea eax, [r13 + 12]
        mov rcx, qword[rbp - 48]
        mov dword[rcx], eax
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        je cmm_LBB13_69
        cmp ecx, 4
        jne cmm_LBB13_70
        push 1
        pop rax
        jmp cmm_LBB13_71
cmm_LBB13_68:
        movzx r8d, cl
        mov rax, qword[_ZL7cmm_box+32]
        movzx ecx, r12b
        mov rdi, rbx
        mov rsi, r14
        mov edx, r9d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB13_69:
        xor eax, eax
        jmp cmm_LBB13_71
cmm_LBB13_70:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB13_71:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        mov eax, dword[rbp - 52]
        mov dword[rcx + 8], eax
        mov byte[rcx + r13 + 12], 0
        mov eax, dword[rcx]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB13_73
        add eax, -13
        cmp byte[rbx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB13_74
cmm_LBB13_73:
        xor r13d, r13d
cmm_LBB13_74:
        mov rax, qword[rbp - 48]
        mov r12d, dword[rax + 8]
        test r15d, r15d
        je cmm_LBB13_82
        test r12d, r12d
        je cmm_LBB13_86
        test r13d, r13d
        je cmm_LBB13_89
        mov rax, qword[rbp - 64]
        cmp r13d, dword[rax + 32]
        ja cmm_LBB13_89
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_89
        mov r15, rax
        xor eax, eax
cmm_LBB13_80:
        cmp r12, rax
        je cmm_LBB13_90
        mov cl, byte[rbx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB13_80
cmm_LBB13_82:
        mov ecx, r13d
        test r13d, r13d
        je cmm_LBB13_87
        cmp r12d, 1
        je cmm_LBB13_87
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB13_89
        mov r15, rax
        mov rdi, rbx
        mov rsi, rax
        mov edx, r13d
        mov ecx, r12d
        call cmm_clip_convert
        mov rcx, rax
        mov eax, dword[r15 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r15], rsi
        mov qword[rdx + 8*rax], r15
        jmp cmm_LBB13_87
cmm_LBB13_86:
        mov ecx, r13d
cmm_LBB13_87:
        test rcx, rcx
        jle cmm_LBB13_89
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, rbx
        call qword[_ZL7cmm_box+24]
cmm_LBB13_89:
        mov rsi, qword[rbp - 48]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB13_33
cmm_LBB13_90:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB13_92
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB13_92:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
        jmp cmm_LBB13_89
cmm_LBB13_93:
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
_Z15SelectList_Initi:
        push rbp
        mov rbp, rsp
        mov eax, -140
        add eax, dword[frame_h]
        push 18
        pop rcx
        cdq
        idiv ecx
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        cmp ecx, dword[visible]
        jne cmm_LBB16_2
        movzx eax, word[scroll1+2]
        mov edx, dword[frame_w]
        movzx esi, word[scroll1]
        sub edx, esi
        add edx, -24
        cmp edx, eax
        je cmm_LBB16_3
cmm_LBB16_2:
        and word[scroll1+46], 0
cmm_LBB16_3:
        mov dword[visible], ecx
        mov edx, dword[selection]
        mov eax, dword[page]
        cmp edx, eax
        jge cmm_LBB16_5
        mov dword[page], edx
        mov eax, edx
cmm_LBB16_5:
        lea esi, [rax + rcx]
        cmp edx, esi
        jl cmm_LBB16_7
        mov eax, edx
        sub eax, ecx
        inc eax
        mov dword[page], eax
        inc edx
        mov esi, edx
cmm_LBB16_7:
        mov edx, edi
        sub edx, ecx
        cmp esi, edi
        cmovle edx, eax
        jg cmm_LBB16_9
        test edx, edx
        jns cmm_LBB16_10
cmm_LBB16_9:
        xor eax, eax
        test edx, edx
        cmovg eax, edx
        mov dword[page], eax
cmm_LBB16_10:
        movzx edx, word[frame_w]
        sub dx, word[scroll1]
        add edx, -24
        mov word[scroll1+2], dx
        mov word[scroll1+6], 101
        imul edx, ecx, 18
        add edx, 2
        mov word[scroll1+4], dx
        mov dword[scroll1+16], edi
        mov dword[scroll1+20], ecx
        mov dword[scroll1+24], eax
        pop rbp
        ret
_Z23SelectList_DrawScrollerv:
        mov eax, dword[scroll1+16]
        cmp eax, dword[scroll1+20]
        jbe cmm_LBB17_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[scroll1+80], 1
        lea rbx, [scroll1]
        call _ZL13scroll_canvasv
        mov rax, qword[_ZL10cmm_scroll]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_LBB17_1:
        and word[scroll1+46], 0
        ret
_Z23SelectList_ProcessMousev:
        mov ecx, dword[scroll1+16]
        xor eax, eax
        cmp ecx, dword[scroll1+20]
        jbe cmm_LBB18_15
        mov edx, dword[_ZL5mouse.0]
        movzx esi, word[scroll1+2]
        xor eax, eax
        mov ecx, 0
        cmp edx, esi
        jl cmm_LBB18_6
        mov ecx, dword[frame_w]
        add ecx, -24
        cmp edx, ecx
        jge cmm_LBB18_3
        mov ecx, dword[_ZL5mouse.1]
        movzx edx, word[scroll1+6]
        cmp ecx, edx
        jge cmm_LBB18_5
cmm_LBB18_3:
        xor ecx, ecx
        jmp cmm_LBB18_6
cmm_LBB18_5:
        movzx esi, word[scroll1+4]
        add esi, edx
        cmp ecx, esi
        setb cl
cmm_LBB18_6:
        test cl, cl
        jne cmm_LBB18_8
        cmp word[scroll1+46], 0
        jne cmm_LBB18_8
cmm_LBB18_15:
        ret
cmm_LBB18_8:
        push rbp
        mov rbp, rsp
        cmp dword[_ZL5mouse.7], 0
        setne al
        cmp dword[_ZL5mouse.4], 0
        setne dl
        and dl, al
        and cl, dl
        cmp cl, 1
        jne cmm_LBB18_10
        push 2
        pop rdi
        call _Z11focus_fieldi
cmm_LBB18_10:
        call _ZL13scroll_canvasv
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [scroll1]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL10cmm_scroll+16]
        mov ecx, dword[scroll1+24]
        push 1
        pop rax
        cmp dword[page], ecx
        pop rbp
        je cmm_LBB18_15
        mov dword[page], ecx
        mov edx, dword[selection]
        cmp edx, ecx
        jge cmm_LBB18_13
        mov dword[selection], ecx
        mov edx, ecx
cmm_LBB18_13:
        add ecx, dword[visible]
        cmp edx, ecx
        jl cmm_LBB18_15
        dec ecx
        mov dword[selection], ecx
        ret
_Z7pointerv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _ZL13cmm_mouse_getv
        mov eax, dword[_ZL5mouse.0]
        cmp eax, 24
        jl cmm_LBB19_1
        mov ecx, dword[frame_w]
        add ecx, -24
        xor ebx, ebx
        cmp eax, ecx
        jge cmm_LBB19_6
        mov eax, dword[_ZL5mouse.1]
        cmp eax, 102
        jl cmm_LBB19_6
        imul ecx, dword[visible], 18
        add ecx, 102
        cmp eax, ecx
        setl bl
        jge cmm_LBB19_6
        mov eax, dword[_ZL5mouse.19]
        test eax, eax
        je cmm_LBB19_6
        lea eax, [rax + 2*rax]
        add eax, dword[selection]
        mov edi, dword[match_count]
        dec edi
        cmp eax, edi
        cmovl edi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10select_rowi
cmm_LBB19_1:
        xor ebx, ebx
cmm_LBB19_6:
        call _Z23SelectList_ProcessMousev
        test eax, eax
        je cmm_LBB19_7
cmm_LBB19_25:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB19_7:
        cmp dword[_ZL5mouse.7], 0
        setne al
        and bl, al
        cmp bl, 1
        jne cmm_LBB19_13
        mov eax, dword[_ZL5mouse.4]
        or eax, dword[_ZL5mouse.5]
        je cmm_LBB19_13
        mov eax, dword[_ZL5mouse.1]
        add eax, -102
        push 18
        pop rcx
        cdq
        idiv ecx
        add eax, dword[page]
        mov ecx, dword[active_field]
        xor ecx, 2
        mov edx, dword[selection]
        xor edx, eax
        or edx, ecx
        sete bl
        mov edi, eax
        call _Z10select_rowi
        test eax, eax
        je cmm_LBB19_25
        push 2
        pop rdi
        call _Z11focus_fieldi
        cmp dword[_ZL5mouse.5], 0
        je cmm_LBB19_11
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z21EventShowFileInFolderv
cmm_LBB19_13:
        test byte[_ZL5mouse.2+1], 1
        je cmm_LBB19_23
        mov ecx, dword[_ZL5mouse.0]
        mov esi, dword[frame_w]
        lea edi, [rsi - 140]
        mov eax, dword[_ZL5mouse.1]
        lea edx, [rax - 38]
        cmp ecx, edi
        jl cmm_LBB19_19
        add esi, -24
        cmp ecx, esi
        jge cmm_LBB19_19
        cmp edx, 21
        ja cmm_LBB19_17
        xor edi, edi
        call _Z11focus_fieldi
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB19_19:
        cmp edx, 21
        ja cmm_LBB19_21
        xor edi, edi
        call _Z11focus_fieldi
        mov eax, dword[_ZL5mouse.1]
        jmp cmm_LBB19_21
cmm_LBB19_17:
        lea ecx, [rax - 65]
        cmp ecx, 21
        ja cmm_LBB19_21
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z23EventChooseSearchInPathv
cmm_LBB19_21:
        add eax, -65
        cmp eax, 21
        ja cmm_LBB19_23
        push 1
        pop rdi
        call _Z11focus_fieldi
cmm_LBB19_23:
        cmp dword[active_field], 2
        je cmm_LBB19_25
        mov eax, dword[running]
        test eax, eax
        jne cmm_LBB19_25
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
        add rsp, 8
        pop rbx
        pop rbp
        jmp r9
cmm_LBB19_11:
        test bl, bl
        je cmm_LBB19_25
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z12EventRunFilev
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB20_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB20_2:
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
        je cmm_LBB20_4
        mov byte[_ZL5mouse.10], 0
        mov cl, 1
        jmp cmm_LBB20_8
cmm_LBB20_4:
        xor ecx, r15d
        xor edx, r12d
        or edx, ecx
        setne cl
        test esi, esi
        je cmm_LBB20_6
        test cl, cl
        je cmm_LBB20_6
        mov byte[_ZL5mouse.10], 1
        xor ecx, ecx
        jmp cmm_LBB20_8
cmm_LBB20_6:
        mov cl, byte[_ZL5mouse.10]
        xor cl, 1
cmm_LBB20_8:
        mov byte[_ZL5mouse.12], 0
        test eax, eax
        je cmm_LBB20_17
        test cl, 1
        je cmm_LBB20_17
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
        jne cmm_LBB20_16
        cmp r15d, dword[_ZL5mouse.16]
        jne cmm_LBB20_16
        cmp r12d, dword[_ZL5mouse.17]
        jne cmm_LBB20_16
        test rax, rax
        jle cmm_LBB20_16
        mov rdx, r14
        sub rdx, qword[_ZL5mouse.18]
        cmp rdx, rax
        ja cmm_LBB20_16
        mov byte[_ZL5mouse.12], 1
cmm_LBB20_16:
        mov qword[_ZL5mouse.18], r14
        mov dword[_ZL5mouse.16], r15d
        mov dword[_ZL5mouse.17], r12d
        cmp byte[_ZL5mouse.12], 0
        mov eax, 0
        cmovne ecx, eax
        mov dword[_ZL5mouse.15], ecx
        mov eax, dword[_ZL5mouse.8]
cmm_LBB20_17:
        test eax, eax
        je cmm_LBB20_19
        mov byte[_ZL5mouse.10], 0
cmm_LBB20_19:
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
        je cmm_LBB21_2
        lea rax, [cmm_L_str_9]
        jmp cmm_LBB21_13
cmm_LBB21_2:
        mov rax, qword[open_error]
        test rax, rax
        jne cmm_LBB21_13
        cmp dword[root_error], 0
        je cmm_LBB21_5
        lea rax, [cmm_L_str_10]
        jmp cmm_LBB21_13
cmm_LBB21_5:
        cmp dword[incomplete], 0
        je cmm_LBB21_7
        lea rax, [cmm_L_str_11]
        jmp cmm_LBB21_13
cmm_LBB21_7:
        mov eax, dword[cancelled]
        test eax, eax
        je cmm_LBB21_9
        lea rax, [cmm_L_str_12]
        jmp cmm_LBB21_13
cmm_LBB21_9:
        cmp qword[manager], 0
        mov eax, dword[active_field]
        je cmm_LBB21_11
        cmp eax, 2
        lea rcx, [cmm_L_str_13]
        lea rax, [cmm_L_str_14]
        jmp cmm_LBB21_12
cmm_LBB21_11:
        cmp eax, 2
        lea rcx, [cmm_L_str_15]
        lea rax, [cmm_L_str_16]
cmm_LBB21_12:
        cmove rax, rcx
cmm_LBB21_13:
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
        sub rsp, 4200
        mov dword[rbp - 44], edi
        mov r14d, dword[match_count]
        mov r15d, dword[frame_w]
        test r15d, r15d
        je cmm_LBB22_2
        mov ebx, dword[frame_h]
        jmp cmm_LBB22_7
cmm_LBB22_2:
        cmp byte[_ZL12cmm_min_size], 1
        jne cmm_LBB22_45
        mov edi, 204800
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB22_45
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20972160
        mov ecx, 13107392
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB22_45
        xor eax, eax
        cmp byte[_ZL12cmm_min_size], 0
        mov r8d, 14811506
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        xor ecx, ecx
        call cmm_call
        test rax, rax
        js cmm_LBB22_45
        mov dword[frame_w], 640
        mov dword[frame_h], 320
        mov r15d, 640
        mov ebx, 320
cmm_LBB22_7:
        mov dword[rbp - 48], r14d
        movsxd r14, r14d
        mov qword[rbp - 72], r14
        lea r12, [cmm_L_str_17]
        push 13
        pop rdi
        push 35
        pop rsi
        push 6
        pop rcx
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, r15d
        mov ecx, ebx
        mov r8d, 1582386
        call _ZL7DrawBariiiij
        mov edi, r14d
        call _Z15SelectList_Initi
        mov eax, -268
        add eax, dword[frame_w]
        mov dword[folder], eax
        mov dword[query], eax
        lea r13, [query]
        push 24
        pop rbx
        push 14
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11397364
        mov r8, r12
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_18]
        push 42
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_19]
        push 69
        pop rsi
        mov edi, ebx
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        mov eax, dword[active_field]
        test eax, eax
        mov r14d, 3561074
        mov r15d, 2505548
        mov ecx, 2505548
        cmove ecx, r14d
        mov dword[query+12], ecx
        cmp eax, 1
        mov eax, 2505548
        cmove eax, r14d
        mov dword[folder+12], eax
        mov rdi, r13
        call _ZL13edit_box_drawm
        lea rdi, [folder]
        call _ZL13edit_box_drawm
        mov r12d, -140
        mov edi, dword[frame_w]
        add edi, r12d
        push 38
        pop rsi
        push 116
        pop r13
        push 22
        pop rcx
        mov edx, r13d
        mov r8d, 3561074
        call _ZL7DrawBariiiij
        mov edi, dword[frame_w]
        add edi, -126
        push 41
        pop rsi
        mov ebx, 15330802
        mov edx, 144
        mov ecx, 15330802
        lea r8, [cmm_L_str_17]
        call _ZL9WriteTextiiijPKc
        add r12d, dword[frame_w]
        cmp dword[rbp - 44], 0
        cmove r15d, r14d
        mov eax, 11320525
        cmovne ebx, eax
        push 65
        pop rsi
        mov edi, r12d
        mov edx, r13d
        push 22
        pop rcx
        mov r8d, r15d
        call _ZL7DrawBariiiij
        mov edi, dword[frame_w]
        add edi, -126
        lea r8, [cmm_L_str_20]
        push 68
        pop rsi
        mov edx, 144
        mov ecx, ebx
        call _ZL9WriteTextiiijPKc
        mov eax, dword[frame_w]
        add eax, -24
        mov rcx, qword[rbp - 72]
        cmp ecx, dword[visible]
        movzx ecx, word[scroll1+2]
        cmovle ecx, eax
        mov ebx, dword[page]
        lea eax, [rcx - 24]
        mov dword[rbp - 56], eax
        lea eax, [rcx - 48]
        mov dword[rbp - 52], eax
        mov qword[rbp - 80], rcx
        lea eax, [rcx - 14]
        mov dword[rbp - 60], eax
        movsxd r13, ebx
        imul r14d, r13d, 18
        add r14d, 103
        mov rax, r13
        shl rax, 4
        lea rcx, [results]
        lea r12, [rax + rcx]
        add r12, 8
cmm_LBB22_8:
        cmp r13, qword[rbp - 72]
        jge cmm_LBB22_10
        movsxd r15, dword[page]
        movsxd rax, dword[visible]
        add rax, r15
        cmp r13, rax
        jge cmm_LBB22_10
        cmp ebx, dword[selection]
        jne cmm_LBB22_18
        imul eax, r15d, -18
        lea esi, [r14 + rax]
        dec esi
        push 24
        pop rdi
        mov edx, dword[rbp - 56]
        push 17
        pop rcx
        mov r8d, 3561074
        call _ZL7DrawBariiiij
cmm_LBB22_18:
        imul r15d, r15d, -18
        cmp dword[rbp - 80], 49
        jl cmm_LBB22_27
        mov rax, qword[r12 - 8]
        test rax, rax
        je cmm_LBB22_27
        mov dword[rbp - 136], 1
        lea ecx, [r14 + r15]
        mov word[rbp - 132], cx
        mov dword[rbp - 130], 524318
        mov ecx, dword[rbp - 52]
        mov word[rbp - 126], cx
        mov qword[rbp - 124], 1
        mov qword[rbp - 116], 15330802
        mov qword[rbp - 104], rax
        lea rax, [rbp - 4240]
        mov qword[rbp - 96], rax
        mov rax, 17592186044416
        mov qword[rbp - 88], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB22_23
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_44]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB22_45
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB22_23:
        mov dword[rbp - 64], ebx
        lea rbx, [rbp - 136]
        mov rdi, rbx
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB22_26
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_45]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB22_45
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB22_26:
        cmp dword[rbp - 136], 1
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        cmove rsi, rcx
        mov rdi, rbx
        call rax
        mov ebx, dword[rbp - 64]
cmm_LBB22_27:
        cmp byte[r12], 0
        je cmm_LBB22_29
        add r15d, r14d
        mov edi, dword[rbp - 60]
        mov esi, r15d
        mov edx, 144
        mov ecx, 11320525
        lea r8, [cmm_L_str_2]
        call _ZL9WriteTextiiijPKc
cmm_LBB22_29:
        inc r13
        inc ebx
        add r14d, 18
        add r12, 16
        jmp cmm_LBB22_8
cmm_LBB22_10:
        call _Z23SelectList_DrawScrollerv
        cmp dword[has_run], 0
        mov esi, dword[frame_h]
        jne cmm_LBB22_12
        cmp qword[open_error], 0
        jne cmm_LBB22_12
        add esi, -26
        lea r8, [cmm_L_str_25]
        push 24
        pop rdi
        mov edx, 144
        mov ecx, 11320525
        jmp cmm_LBB22_44
cmm_LBB22_12:
        mov r9d, dword[rbp - 48]
        mov ecx, r9d
        neg ecx
        cmovs ecx, r9d
        lea r8, [_ZZL4itoaiE3buf+10]
        push 10
        pop rdi
cmm_LBB22_13:
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[r8], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB22_13
        add esi, -26
        test r9d, r9d
        js cmm_LBB22_30
        inc r8
        jmp cmm_LBB22_31
cmm_LBB22_30:
        mov byte[r8], 45
cmm_LBB22_31:
        push 24
        pop rdi
        mov edx, 144
        mov ecx, 11397364
        call _ZL9WriteTextiiijPKc
        cmp dword[frame_w], 528
        jb cmm_LBB22_33
        mov esi, dword[frame_h]
        add esi, -26
        lea r8, [cmm_L_str_21]
        push 60
        pop rdi
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        mov ebx, dword[frame_h]
        add ebx, -26
        mov edi, dword[rbp - 44]
        call _Z11status_texti
        mov edi, 169
        mov esi, ebx
        jmp cmm_LBB22_42
cmm_LBB22_33:
        mov ebx, dword[rbp - 44]
        mov edi, ebx
        call _Z11status_texti
        test ebx, ebx
        jne cmm_LBB22_41
        cmp qword[open_error], 0
        jne cmm_LBB22_41
        cmp dword[root_error], 0
        jne cmm_LBB22_41
        mov ecx, dword[cancelled]
        test ecx, ecx
        jne cmm_LBB22_41
        cmp dword[incomplete], 0
        je cmm_LBB22_39
        lea rax, [cmm_L_str_22]
        jmp cmm_LBB22_41
cmm_LBB22_39:
        cmp dword[active_field], 2
        jne cmm_LBB22_41
        cmp qword[manager], 0
        lea rcx, [cmm_L_str_24]
        lea rax, [cmm_L_str_23]
        cmove rax, rcx
cmm_LBB22_41:
        mov esi, dword[frame_h]
        add esi, -26
        push 60
        pop rdi
cmm_LBB22_42:
        mov edx, 144
        mov ecx, 11320525
        mov r8, rax
cmm_LBB22_44:
        call _ZL9WriteTextiiijPKc
        add rsp, 4200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB22_45:
        call _ZL11ExitProcessv
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov dword[rbp - 92], ecx
        mov qword[rbp - 152], rsi
        mov dword[rbp - 52], edi
        test r8, r8
        je cmm_LBB23_49
        mov rax, qword[rbp - 152]
        cmp dword[frame_h], eax
        jle cmm_LBB23_49
        mov eax, dword[frame_w]
        cmp eax, dword[rbp - 52]
        jle cmm_LBB23_49
        mov rbx, r8
        mov r14d, edx
        and r14d, 15
        lea esi, [r14 + 1]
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
        lea r8, [cmm_font8]
        cmove r8, rcx
        mov qword[rbp - 160], r8
        mov qword[rbp - 72], rdx
        mov ecx, edx
        imul ecx, esi
        mov dword[rbp - 144], ecx
        mov dword[rbp - 128], edi
        mov dword[rbp - 56], esi
        imul edi, esi
        mov dword[rbp - 124], edi
        mov qword[rbp - 184], r14
cmm_LBB23_4:
        movzx edx, byte[rbx]
        test edx, edx
        je cmm_LBB23_49
        cmp dword[rbp - 52], eax
        jge cmm_LBB23_49
        mov rcx, rdx
        imul ecx, dword[rbp - 72]
        add rcx, qword[rbp - 160]
        mov qword[rbp - 104], rcx
        xor eax, eax
        mov qword[rbp - 168], rbx
cmm_LBB23_7:
        cmp rax, qword[rbp - 72]
        je cmm_LBB23_50
        mov rcx, rax
        mov rax, qword[rbp - 104]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 76], eax
        mov eax, dword[rbp - 56]
        mov edx, eax
        mov qword[rbp - 112], rcx
        imul edx, ecx
        mov rax, qword[rbp - 152]
        mov rcx, rdx
        mov qword[rbp - 192], rdx
        add eax, edx
        mov dword[rbp - 96], eax
        xor r15d, r15d
cmm_LBB23_9:
        cmp r15d, dword[rbp - 128]
        je cmm_LBB23_10
        push 1
        pop rdx
        mov ecx, r15d
        shl edx, cl
        mov eax, dword[rbp - 76]
        bt eax, r15d
        jae cmm_LBB23_14
        mov edi, r15d
        mov ecx, dword[rbp - 56]
        imul edi, ecx
        add edi, dword[rbp - 52]
        mov esi, dword[rbp - 96]
        mov edx, ecx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB23_13:
        inc r15d
        jmp cmm_LBB23_9
cmm_LBB23_14:
        mov dword[rbp - 88], edx
        test r14d, r14d
        je cmm_LBB23_13
        mov eax, r15d
        imul eax, dword[rbp - 56]
        add eax, dword[rbp - 52]
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov qword[rbp - 176], r15
cmm_LBB23_16:
        cmp eax, 1
        jg cmm_LBB23_13
        mov qword[rbp - 120], rax
        add eax, r15d
        mov dword[rbp - 84], eax
        cmp eax, 7
        ja cmm_LBB23_48
        push 1
        pop rax
        mov ecx, dword[rbp - 84]
        shl eax, cl
        mov dword[rbp - 64], eax
        mov eax, dword[rbp - 76]
        bt eax, ecx
        jae cmm_LBB23_48
        mov ecx, r15d
        sub ecx, dword[rbp - 120]
        push 1
        pop rax
        mov dword[rbp - 60], ecx
        shl eax, cl
        mov dword[rbp - 80], eax
        push -1
        pop rax
        mov r12d, eax
cmm_LBB23_20:
        cmp r12d, 1
        jg cmm_LBB23_48
        cmp r15d, 7
        ja cmm_LBB23_33
        mov rax, qword[rbp - 112]
        add eax, r12d
        cmp eax, dword[rbp - 72]
        jae cmm_LBB23_33
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 88], eax
        je cmm_LBB23_33
        mov rcx, qword[rbp - 112]
        mov esi, ecx
        sub esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 84]
        shr edx, cl
        cmp esi, dword[rbp - 72]
        jae cmm_LBB23_29
        mov ecx, esi
        mov rsi, qword[rbp - 104]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB23_26
        mov dword[rbp - 48], 0
        test dword[rbp - 64], ecx
        mov edx, dword[rbp - 88]
        je cmm_LBB23_30
        push 1
        pop rax
        mov dword[rbp - 44], eax
        and ecx, edx
        jne cmm_LBB23_40
        mov rax, qword[rbp - 112]
        sub eax, r12d
        sub eax, r12d
        mov cl, 1
        mov dword[rbp - 48], ecx
        push 2
        pop rcx
        mov dword[rbp - 44], ecx
        cmp eax, dword[rbp - 72]
        jae cmm_LBB23_40
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        xor edx, edx
        mov ecx, dword[rbp - 64]
        test ecx, eax
        sete dl
        mov dword[rbp - 48], edx
        inc edx
        mov dword[rbp - 44], edx
        test ecx, eax
        jne cmm_LBB23_40
        cmp dword[rbp - 60], 7
        ja cmm_LBB23_40
        xor ecx, ecx
        and eax, dword[rbp - 80]
        sete cl
        mov dword[rbp - 48], ecx
        inc ecx
        mov dword[rbp - 44], ecx
        jmp cmm_LBB23_40
cmm_LBB23_29:
        mov dword[rbp - 48], 0
        test dl, 1
        je cmm_LBB23_30
        push 1
        pop rcx
        mov dword[rbp - 44], ecx
        cmp dword[rbp - 60], 8
        jae cmm_LBB23_40
cmm_LBB23_32:
        test dword[rbp - 80], eax
        jne cmm_LBB23_33
        jmp cmm_LBB23_28
cmm_LBB23_26:
        test dword[rbp - 64], ecx
        je cmm_LBB23_27
cmm_LBB23_33:
        add r12d, 2
        mov rbx, qword[rbp - 168]
        mov r15, qword[rbp - 176]
        jmp cmm_LBB23_20
cmm_LBB23_27:
        cmp dword[rbp - 60], 7
        jbe cmm_LBB23_32
cmm_LBB23_28:
        mov dword[rbp - 48], 0
cmm_LBB23_30:
        push 1
        pop rax
        mov dword[rbp - 44], eax
cmm_LBB23_40:
        xor ebx, ebx
cmm_LBB23_41:
        mov r13d, r14d
        sub r13d, ebx
        je cmm_LBB23_33
        mov dword[rbp - 136], ebx
        mov ecx, dword[rbp - 48]
        shl ebx, cl
        mov ecx, dword[rbp - 56]
        sub ecx, r13d
        cmp dword[rbp - 120], 0
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 132]
        mov dword[rbp - 140], ecx
        sub r14d, ebx
        mov r15d, dword[rbp - 44]
cmm_LBB23_43:
        sub r15d, 1
        jb cmm_LBB23_44
        test r12d, r12d
        mov esi, r14d
        cmovs esi, ebx
        mov rax, qword[rbp - 192]
        add eax, esi
        cmp eax, dword[rbp - 144]
        jae cmm_LBB23_47
        add esi, dword[rbp - 96]
        mov edi, dword[rbp - 140]
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB23_47:
        inc ebx
        dec r14d
        jmp cmm_LBB23_43
cmm_LBB23_44:
        mov ebx, dword[rbp - 136]
        inc ebx
        mov r14, qword[rbp - 184]
        jmp cmm_LBB23_41
cmm_LBB23_48:
        mov rax, qword[rbp - 120]
        add eax, 2
        jmp cmm_LBB23_16
cmm_LBB23_10:
        mov rax, qword[rbp - 112]
        inc rax
        jmp cmm_LBB23_7
cmm_LBB23_50:
        inc rbx
        mov eax, dword[rbp - 124]
        add dword[rbp - 52], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB23_4
cmm_LBB23_49:
        add rsp, 152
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
        jle cmm_LBB25_11
        test ecx, ecx
        jle cmm_LBB25_11
        push rbp
        mov rbp, rsp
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
cmm_LBB25_3:
        cmp rcx, rsi
        jle cmm_LBB25_10
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB25_10
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB25_6:
        cmp rdx, r9
        jle cmm_LBB25_8
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB25_8
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB25_6
cmm_LBB25_8:
        inc rsi
        jmp cmm_LBB25_3
cmm_LBB25_10:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB25_11:
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je cmm_LBB26_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB26_2:
        cmp eax, 4095
        je cmm_LBB26_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB26_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB26_2
cmm_LBB26_3:
        mov eax, 4095
cmm_LBB26_4:
        mov byte[rax + rcx], 0
cmm_LBB26_5:
        cmp dword[frame_w], 0
        jne cmm_LBB26_7
        mov byte[_ZL12cmm_min_size], 1
cmm_LBB26_7:
        mov cl, byte[_ZL5param]
        mov al, byte[_ZL5param+1]
        cmp cl, 47
        jne cmm_LBB26_11
        mov r14b, 1
        mov dl, byte[_ZL5param+2]
        jmp cmm_LBB26_12
cmm_LBB26_11:
        lea edx, [rcx - 48]
        cmp dl, 10
        setb sil
        mov edi, eax
        xor dil, 58
        mov dl, byte[_ZL5param+2]
        mov r8d, edx
        xor r8b, 47
        or r8b, dil
        sete r14b
        and r14b, sil
cmm_LBB26_12:
        xor r15d, r15d
        cmp cl, 45
        jne cmm_LBB26_20
        cmp al, 45
        jne cmm_LBB26_20
        cmp dl, 114
        jne cmm_LBB26_20
        cmp byte[_ZL5param+3], 111
        jne cmm_LBB26_20
        cmp byte[_ZL5param+4], 111
        jne cmm_LBB26_20
        cmp byte[_ZL5param+5], 116
        jne cmm_LBB26_20
        cmp byte[_ZL5param+6], 32
        jne cmm_LBB26_20
        cmp byte[_ZL5param+7], 0
        setne r15b
cmm_LBB26_20:
        test r14b, r14b
        jne cmm_LBB26_22
        lea rdi, [cmm_L_str_4]
        call _ZL11file_existsIPKcEbT_
        test al, al
        jne cmm_LBB26_25
cmm_LBB26_22:
        lea rbx, [cmm_L_str_26]
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        test al, al
        jne cmm_LBB26_24
        lea rbx, [cmm_L_str_27]
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        test al, al
        je cmm_LBB26_25
cmm_LBB26_24:
        mov qword[manager], rbx
cmm_LBB26_25:
        or r15b, r14b
        lea rdi, [query]
        cmp r15b, 1
        jne cmm_LBB26_27
        lea rsi, [cmm_L_str_8]
        call _ZL17edit_box_set_textIPKcEvmT_
        lea rax, [_ZL5param]
        lea rsi, [_ZL5param+7]
        test r14b, r14b
        cmovne rsi, rax
        lea rdi, [folder]
        call _ZL17edit_box_set_textIPcEvmT_
        jmp cmm_LBB26_28
cmm_LBB26_27:
        lea rsi, [_ZL5param]
        call _ZL17edit_box_set_textIPcEvmT_
        lea rdi, [folder]
        lea rsi, [cmm_L_str_2]
        call _ZL17edit_box_set_textIPKcEvmT_
cmm_LBB26_28:
        xor r12d, r12d
cmm_LBB26_29:
        push -4
        pop r10
        cmp r12d, 1
        mov r14d, 0
        sbb r14, r14
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB26_30
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB26_40
        cmp dword[frame_w], 0
        je cmm_LBB26_39
        xor eax, eax
        push -2
        pop rcx
cmm_LBB26_34:
        cmp eax, 3
        je cmm_LBB26_39
        xor edx, edx
        mov rsi, qword[frame]
        mov edi, r10d
cmm_LBB26_36:
        mov r8d, edx
        xor r8d, eax
        cmp r8d, 3
        je cmm_LBB26_37
        mov r8d, dword[frame_h]
        add r8d, ecx
        imul r8d, dword[frame_w]
        lea r9d, [rdi + r8]
        add r8d, edi
        inc r8d
        mov dword[rsi + 4*r8], 7898768
        mov dword[rsi + 4*r9], 12634319
        inc edx
        add edi, -3
        jmp cmm_LBB26_36
cmm_LBB26_37:
        inc eax
        add ecx, -3
        jmp cmm_LBB26_34
cmm_LBB26_30:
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
        jmp cmm_LBB26_79
cmm_LBB26_39:
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB26_40:
        or r14, 10
        mov eax, 33557023
        mov qword[rbp - 48], rax
        cmp dword[frame_w], 0
        je cmm_LBB26_44
        call cmm_ticks
        mov rcx, qword[_ZL12cmm_retry_at]
        sub rcx, rax
        jbe cmm_LBB26_42
        cmp rcx, r14
        cmovl r14, rcx
        test r12d, r12d
        cmove r14, rcx
        jmp cmm_LBB26_44
cmm_LBB26_42:
        mov eax, 33561119
        mov qword[rbp - 48], rax
cmm_LBB26_44:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse.14]
        mov rax, r14
cmm_LBB26_45:
        add rax, -1
        mov qword[rbp - 56], rax
        mov rcx, r14
        push 1
        pop rax
        cmovb rcx, rax
        test r12d, r12d
        cmove rcx, r14
        mov qword[rbp - 64], rcx
cmm_LBB26_46:
        push 15
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12d, r12d
        je cmm_LBB26_55
        test rax, rax
        jne cmm_LBB26_55
        mov rbx, r14
        mov r15d, dword[_ZL5mouse.0]
        mov r13d, dword[_ZL5mouse.1]
        mov r14d, dword[_ZL5mouse.14]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r15d, dword[_ZL5mouse.0]
        jne cmm_LBB26_52
        cmp r13d, dword[_ZL5mouse.1]
        jne cmm_LBB26_52
        mov eax, dword[_ZL5mouse.2]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB26_52
        and eax, 1792
        jne cmm_LBB26_52
        mov r14, rbx
        test rbx, rbx
        js cmm_LBB26_46
        cmp r14, 2
        mov rax, qword[rbp - 56]
        mov r14, rax
        jae cmm_LBB26_45
        jmp cmm_LBB26_79
cmm_LBB26_52:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
        jmp cmm_LBB26_59
cmm_LBB26_55:
        test rax, rax
        js cmm_LBB26_80
        test al, 16
        jne cmm_LBB26_80
        bt eax, 25
        jae cmm_LBB26_59
        and dword[_ZL5mouse.2], 0
        and dword[_ZL5mouse.15], 0
        mov byte[_ZL5mouse.10], 0
        and dword[_ZL5mouse.14], 0
cmm_LBB26_59:
        mov r13, rax
        or r13, 2
        test eax, 67108868
        cmove r13, rax
        mov eax, r13d
        and eax, 514
        cmp eax, 512
        jne cmm_LBB26_61
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB26_72:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
        jmp cmm_LBB26_79
cmm_LBB26_61:
        bt r13d, 12
        jae cmm_LBB26_69
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[_ZL12cmm_retry_at], 0
        test rax, rax
        jle cmm_LBB26_69
        mov r12, rax
        mov ebx, r12d
        shr ebx, 16
        mov eax, dword[frame_w]
        movsxd rcx, dword[frame_h]
        imul rcx, rax
        movzx eax, r12w
        mov r15, rbx
        imul r15, rax
        mov qword[rbp - 48], rcx
        cmp r15, rcx
        jle cmm_LBB26_65
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        push 25
        pop r14
        test eax, eax
        je cmm_LBB26_68
cmm_LBB26_65:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call cmm_call
        cmp rax, r12
        jne cmm_LBB26_66
        movzx eax, r12w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r15, qword[rbp - 48]
        jge cmm_LBB26_79
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        jmp cmm_LBB26_79
cmm_LBB26_66:
        push 5
        pop r14
        cmp r15, qword[rbp - 48]
        jle cmm_LBB26_68
        mov rdi, qword[rbp - 48]
        call _ZL18cmm_reserve_canvasl
cmm_LBB26_68:
        call cmm_ticks
        add rax, r14
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB26_69:
        bt r13d, 11
        jb cmm_LBB26_79
        test r13b, 2
        jne cmm_LBB26_71
        test r13b, 8
        jne cmm_LBB26_76
        test r13b, 1
        je cmm_LBB26_79
        call _Z8keypressv
cmm_LBB26_79:
        mov r12d, dword[running]
        mov edi, r12d
        call _Z5painti
        jmp cmm_LBB26_29
cmm_LBB26_71:
        call _ZL13cmm_mouse_getv
        jmp cmm_LBB26_72
cmm_LBB26_76:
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
        jmp cmm_LBB26_72
cmm_LBB26_80:
        call _ZL11ExitProcessv
_ZL11file_existsIPKcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov rsi, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 40]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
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
        je cmm_LBB29_1
        push -1
        pop rax
cmm_LBB29_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB29_3
        jmp cmm_LBB29_4
cmm_LBB29_1:
        xor eax, eax
cmm_LBB29_4:
        pop rbp
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB30_1
        push rbp
        mov rbp, rsp
        mov eax, 4096
        cmp rdx, rax
        cmovb rax, rdx
        xor edx, edx
cmm_LBB30_4:
        mov rcx, rdx
        cmp rax, rdx
        je cmm_LBB30_6
        mov r8b, byte[rsi + rcx]
        mov byte[rdi + rcx], r8b
        lea rdx, [rcx + 1]
        test r8b, r8b
        jne cmm_LBB30_4
cmm_LBB30_6:
        cmp rcx, rax
        setb al
        pop rbp
        ret
cmm_LBB30_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB31_2
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB31_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB32_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rax, rbx
        setb al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB32_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB33_1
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
cmm_LBB33_1:
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB34_1
cmm_LBB34_22:
        pop rbp
        ret
cmm_LBB34_1:
        cmp sil, 71
        je cmm_LBB34_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB34_13
        cmp eax, 73
        je cmm_LBB34_17
        cmp eax, 75
        je cmm_LBB34_5
        cmp eax, 83
        je cmm_LBB34_19
        cmp eax, 79
        je cmm_LBB34_16
        cmp eax, 80
        je cmm_LBB34_14
        cmp eax, 81
        je cmm_LBB34_18
        cmp eax, 82
        je cmm_LBB34_20
        cmp eax, 77
        jne cmm_LBB34_21
        mov al, -77
        jmp cmm_LBB34_22
cmm_LBB34_14:
        mov al, -79
        jmp cmm_LBB34_22
cmm_LBB34_13:
        mov al, -78
        jmp cmm_LBB34_22
cmm_LBB34_20:
        mov al, -71
        jmp cmm_LBB34_22
cmm_LBB34_18:
        mov al, -73
        jmp cmm_LBB34_22
cmm_LBB34_5:
        mov al, -80
        jmp cmm_LBB34_22
cmm_LBB34_21:
        xor eax, eax
        jmp cmm_LBB34_22
cmm_LBB34_16:
        mov al, -75
        jmp cmm_LBB34_22
cmm_LBB34_19:
        mov al, -74
        jmp cmm_LBB34_22
cmm_LBB34_15:
        mov al, -76
        jmp cmm_LBB34_22
cmm_LBB34_17:
        mov al, -72
        jmp cmm_LBB34_22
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
cmm_LBB36_1:
        cmp rcx, rdi
        jae cmm_LBB36_4
        cmp ebx, 22
        je cmm_LBB36_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB36_1
cmm_LBB36_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB36_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB36_11
cmm_LBB36_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB36_7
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
        js cmm_LBB36_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB36_10
cmm_LBB36_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB36_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB36_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB36_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB36_11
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
        je cmm_LBB38_56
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
cmm_LBB38_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx edx, byte[rax]
        test edx, edx
        je cmm_LBB38_56
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB38_56
        test dl, dl
        js cmm_LBB38_6
        mov r12d, edx
cmm_LBB38_17:
        push 1
        pop rdi
        jmp cmm_LBB38_18
cmm_LBB38_6:
        lea ecx, [rdx + 11]
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB38_18
        cmp dl, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp dl, -32
        push 2
        pop rsi
        cmovb ecx, esi
        push 127
        pop rsi
        shr esi, cl
        and esi, edx
        push 1
        pop rdi
cmm_LBB38_8:
        cmp rdi, rcx
        jae cmm_LBB38_11
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB38_16
        shl esi, 6
        and r8d, 63
        or esi, r8d
        inc rdi
        jmp cmm_LBB38_8
cmm_LBB38_11:
        and dl, -16
        cmp dl, -32
        jne cmm_LBB38_13
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp esi, 2048
        jb cmm_LBB38_18
cmm_LBB38_13:
        cmp ecx, 4
        jne cmm_LBB38_15
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp esi, 65536
        jb cmm_LBB38_18
cmm_LBB38_15:
        mov edx, esi
        and edx, -2048
        cmp edx, 55296
        sete dl
        cmp esi, 1114112
        setae dil
        or dil, dl
        push 63
        pop rdx
        cmovne esi, edx
        push 1
        pop rdx
        cmovne ecx, edx
        mov r12d, esi
        mov edi, ecx
cmm_LBB38_18:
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
        jg cmm_LBB38_56
        mov eax, edi
        add qword[rbp - 80], rax
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB38_22
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB38_24
        mov r11, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB38_27
cmm_LBB38_22:
        cmp r12d, 128
        jb cmm_LBB38_55
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB38_29
cmm_LBB38_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB38_55
        mov edx, 917504
        lea rdi, [cmm_L_str_39]
        mov rsi, rax
        call load_bounded
        mov r11, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB38_52
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB38_27:
        test r11, r11
        je cmm_LBB38_55
        mov eax, r12d
        shl eax, 5
        add eax, -393216
        add r11, rax
cmm_LBB38_29:
        test r11, r11
        je cmm_LBB38_55
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB38_31:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB38_2
        test byte[rbp - 52], 16
        jne cmm_LBB38_35
        cmp r8d, 28672
        jae cmm_LBB38_36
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
        jmp cmm_LBB38_37
cmm_LBB38_35:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB38_37
cmm_LBB38_36:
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
cmm_LBB38_37:
        mov ecx, ecx
        mov eax, eax
        xor r13d, r13d
cmm_LBB38_38:
        cmp rcx, rax
        jae cmm_LBB38_43
        cmp r8d, 28671
        ja cmm_LBB38_41
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB38_42
cmm_LBB38_41:
        movzx edx, byte[r11 + rcx]
cmm_LBB38_42:
        or r13d, edx
        inc rcx
        jmp cmm_LBB38_38
cmm_LBB38_43:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB38_44:
        cmp r9d, ebx
        je cmm_LBB38_51
        cmp r8d, 28671
        ja cmm_LBB38_47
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
        jmp cmm_LBB38_48
cmm_LBB38_47:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB38_48:
        test edx, r13d
        je cmm_LBB38_50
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
cmm_LBB38_50:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB38_44
cmm_LBB38_51:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB38_31
cmm_LBB38_16:
        push 63
        pop rcx
        mov r12d, ecx
        jmp cmm_LBB38_17
cmm_LBB38_52:
        test r11, r11
        je cmm_LBB38_54
        mov eax, dword[r11 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r11], rcx
        mov qword[rdx + 8*rax], r11
cmm_LBB38_54:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB38_55:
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
        jmp cmm_LBB38_2
cmm_LBB38_56:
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
        jne cmm_LBB39_10
        lea rdx, [cmm_L_str_31]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB39_12
        mov rbx, rax
        lea rcx, [cmm_L_str_32]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_33]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_34]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_35]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_36]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_37]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB39_11
        lea rsi, [cmm_L_str_38]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB39_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB39_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB39_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB39_12:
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
        jle cmm_LBB40_2
        mov qword[rbx], rax
cmm_LBB40_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL13scroll_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _ZL10cmm_canvasv
        cmp qword[_ZL10cmm_scroll], 0
        jne cmm_LBB41_5
        mov rbx, qword[_ZL7cmm_box]
        lea rsi, [cmm_L_str_40]
        lea rdx, [_ZL10cmm_scroll]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB41_6
        lea rsi, [cmm_L_str_41]
        lea rdx, [_ZL10cmm_scroll+8]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB41_6
        lea rsi, [cmm_L_str_42]
        lea rdx, [_ZL10cmm_scroll+16]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB41_6
        lea rsi, [cmm_L_str_43]
        lea rdx, [_ZL10cmm_scroll+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB41_6
cmm_LBB41_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB41_6:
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
        jle cmm_LBB42_2
        mov qword[rbx], rax
cmm_LBB42_2:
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
        jle cmm_LBB43_2
        mov qword[rbx], rax
cmm_LBB43_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL18cmm_reserve_canvasl:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[frame]
        lea rcx, [4*rdi]
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB44_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB44_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,102,105,108,101,32,109,97,110,97,103,101,114,46,0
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
        db 69,110,116,101,114,32,111,112,101,110,115,46,32,70,57,32,115,104,111,119,115,32,105,110,32,102,111,108,100,101,114,46,32,84,97,98,32,101,100,105,116,115,46,0
cmm_L_str_14:
        db 70,57,32,115,104,111,119,115,32,116,104,101,32,114,101,115,117,108,116,32,105,110,32,105,116,115,32,102,111,108,100,101,114,46,0
cmm_L_str_15:
        db 69,110,116,101,114,32,111,112,101,110,115,46,32,70,57,32,115,104,111,119,115,32,105,110,32,70,105,108,101,115,46,32,84,97,98,32,101,100,105,116,115,46,0
cmm_L_str_16:
        db 70,57,32,111,112,101,110,115,32,116,104,101,32,114,101,115,117,108,116,32,105,110,32,70,105,108,101,115,46,0
cmm_L_str_17:
        db 83,101,97,114,99,104,0
cmm_L_str_18:
        db 70,105,108,101,32,110,97,109,101,0
cmm_L_str_19:
        db 83,101,97,114,99,104,32,105,110,0
cmm_L_str_20:
        db 66,114,111,119,115,101,32,70,51,0
cmm_L_str_21:
        db 114,101,115,117,108,116,40,115,41,0
cmm_L_str_22:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,111,109,105,116,116,101,100,46,0
cmm_L_str_23:
        db 69,110,116,101,114,32,111,112,101,110,115,46,32,70,57,32,115,104,111,119,115,32,105,110,32,102,111,108,100,101,114,46,0
cmm_L_str_24:
        db 69,110,116,101,114,32,111,112,101,110,115,46,32,70,57,32,115,104,111,119,115,32,105,110,32,70,105,108,101,115,46,0
cmm_L_str_25:
        db 69,110,116,101,114,32,115,101,97,114,99,104,101,115,46,32,84,97,98,32,115,119,105,116,99,104,101,115,32,102,105,101,108,100,115,46,0
cmm_L_str_26:
        db 47,83,89,83,47,70,73,76,69,32,77,65,78,65,71,69,82,83,47,69,79,76,73,84,69,0
cmm_L_str_27:
        db 47,83,89,83,47,70,73,76,69,32,77,65,78,65,71,69,82,83,47,75,70,77,50,0
cmm_L_str_28:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_29:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_30:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_31:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_32:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_33:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_34:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_35:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_36:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_37:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_38:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_39:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_40:
        db 115,99,114,111,108,108,98,97,114,95,118,95,100,114,97,119,0
cmm_L_str_41:
        db 115,99,114,111,108,108,98,97,114,95,104,95,100,114,97,119,0
cmm_L_str_42:
        db 115,99,114,111,108,108,98,97,114,95,118,95,109,111,117,115,101,0
cmm_L_str_43:
        db 115,99,114,111,108,108,98,97,114,95,104,95,109,111,117,115,101,0
cmm_L_str_44:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_45:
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
        align 4
        visible = cmm_rw + ($ - cmm_initial)
        dd 10
        align 4
        scroll1 = cmm_rw + ($ - cmm_initial)
        dw 18
        dw 0
        dw 0
        dw 0
        dd 18
        dd 0
        dd 0
        dd 0
        dd 0
        dd 2505548
        dd 3561074
        dd 11320525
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
        align 8
manager:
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
        align 8
_ZL5mouse.1:
        rb 4
        align 8
_ZL5mouse.2:
        rb 4
        align 8
_ZL5mouse.3:
        rb 4
        align 8
_ZL5mouse.4:
        rb 4
        align 8
_ZL5mouse.5:
        rb 4
        align 8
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
        align 8
_ZL5mouse.15:
        rb 4
        align 8
_ZL5mouse.16:
        rb 4
        align 8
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
        align 8
_ZL10cmm_scroll:
        rb 32
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL12cmm_min_size:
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
        align 8
_ZL12cmm_retry_at:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
