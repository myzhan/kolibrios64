; Generated native x86-64 assembly.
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
        je cmm_LBB0_2
        mov ecx, ebx
        mov r15d, dword[rax + 8]
        mov edx, 65520
        sub rdx, r15
        cmp rdx, rcx
        jae cmm_LBB0_4
cmm_LBB0_2:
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
        jle cmm_LBB0_5
        mov rcx, qword[paths]
        mov qword[rax], rcx
        and dword[rax + 8], 0
        mov qword[paths], rax
cmm_LBB0_4:
        mov ecx, r15d
        lea r15, [rax + rcx]
        add r15, 12
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        call _ZL6memmovmmj
        mov rax, qword[paths]
        add dword[rax + 8], ebx
cmm_LBB0_5:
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
        jbe cmm_LBB1_1
        mov rdx, rcx
cmm_LBB1_5:
        sub rdx, 1
        jb cmm_LBB1_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB1_5
cmm_LBB1_1:
        xor edx, edx
cmm_LBB1_2:
        cmp rcx, rdx
        je cmm_LBB1_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB1_2
cmm_LBB1_7:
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
        je cmm_LBB2_2
        lea r14, [r15 + 32]
        jmp cmm_LBB2_14
cmm_LBB2_2:
        xor ecx, ecx
        push 8
        pop rax
cmm_LBB2_3:
        cmp rcx, 8
        je cmm_LBB2_6
        mov dl, byte[r15 + rcx + 16]
        cmp dl, 32
        je cmm_LBB2_5
        mov byte[rbp + rcx - 61], dl
        inc rcx
        jmp cmm_LBB2_3
cmm_LBB2_5:
        mov eax, ecx
cmm_LBB2_6:
        cmp byte[r15 + 24], 32
        je cmm_LBB2_12
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -60
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
cmm_LBB2_8:
        cmp rsi, 3
        je cmm_LBB2_12
        mov dil, byte[r15 + rsi + 24]
        cmp dil, 32
        je cmm_LBB2_11
        mov byte[rdx + rsi], dil
        inc rsi
        jmp cmm_LBB2_8
cmm_LBB2_11:
        lea eax, [rcx + rsi]
        inc eax
cmm_LBB2_12:
        mov eax, eax
        mov byte[rbp + rax - 61], 0
        cmp byte[rbp - 61], 0
        je cmm_LBB2_43
        lea r14, [rbp - 61]
cmm_LBB2_14:
        lea rsi, [cmm_L_str]
        mov rdi, r14
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB2_43
        lea rsi, [cmm_L_str_1]
        mov rdi, r14
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB2_43
        mov r10b, byte[r15]
        and r10b, 16
        cmp byte[needle], 0
        mov byte[rbp - 42], r10b
        je cmm_LBB2_24
        mov dl, 1
        lea rax, [needle]
        mov rcx, r14
cmm_LBB2_18:
        test dl, dl
        je cmm_LBB2_26
        xor edx, edx
cmm_LBB2_20:
        mov sil, byte[rdx + rax]
        test sil, sil
        je cmm_LBB2_24
        mov dil, byte[rcx + rdx]
        test dil, dil
        je cmm_LBB2_25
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
        jne cmm_LBB2_25
        inc rdx
        jmp cmm_LBB2_20
cmm_LBB2_25:
        mov dl, byte[rcx + 1]
        inc rcx
        jmp cmm_LBB2_18
cmm_LBB2_24:
        test r10b, r10b
        setne byte[rbp - 41]
        mov al, 1
        mov dword[rbp - 48], eax
cmm_LBB2_28:
        mov rdi, rbx
        call _ZL6strlenPKc
        mov r15d, eax
        mov rdi, r14
        call _ZL6strlenPKc
        test r15d, r15d
        je cmm_LBB2_30
        mov r12d, eax
        lea r13d, [r15 - 1]
        xor eax, eax
        cmp byte[rbx + r13], 47
        lea ecx, [r12 + r15]
        setne al
        add eax, ecx
        cmp eax, 4096
        jb cmm_LBB2_31
cmm_LBB2_30:
        mov dword[incomplete], 1
cmm_LBB2_43:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_31:
        lea rdi, [rbp - 4160]
        mov rsi, rbx
        mov edx, r15d
        call _ZL6memmovmmj
        cmp byte[rbp + r13 - 4160], 47
        je cmm_LBB2_33
        mov eax, r15d
        inc r15d
        mov byte[rbp + rax - 4160], 47
cmm_LBB2_33:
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
        jne cmm_LBB2_35
        and cl, byte[rbp - 41]
        je cmm_LBB2_36
cmm_LBB2_35:
        mov dword[incomplete], 1
cmm_LBB2_36:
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
        jne cmm_LBB2_38
        test r13b, r13b
        jne cmm_LBB2_43
cmm_LBB2_38:
        add r12d, r15d
        lea rdi, [rbp - 4160]
        mov esi, r12d
        call _Z9save_pathPKcj
        test rax, rax
        je cmm_LBB2_30
        mov ecx, dword[folder_write]
        cmp ecx, 4096
        setl dl
        mov sil, byte[rbp - 41]
        and sil, dl
        cmp sil, 1
        jne cmm_LBB2_41
        movsxd rdx, ecx
        inc ecx
        mov dword[folder_write], ecx
        lea rcx, [folders]
        mov qword[rcx + 8*rdx], rax
cmm_LBB2_41:
        test r13b, r13b
        jne cmm_LBB2_43
        mov rcx, rbx
        shl rcx, 4
        lea rdx, [results]
        mov qword[rcx + rdx], rax
        mov byte[rcx + rdx + 8], r14b
        lea eax, [rbx + 1]
        mov dword[match_count], eax
        jmp cmm_LBB2_43
cmm_LBB2_26:
        test r10b, r10b
        je cmm_LBB2_43
        mov byte[rbp - 41], 1
        mov dword[rbp - 48], 0
        jmp cmm_LBB2_28
_ZL9cmm_equalPKcS0_:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne cmm_LBB3_7
        xor ecx, ecx
cmm_LBB3_2:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je cmm_LBB3_5
        cmp al, dl
        jne cmm_LBB3_5
        inc rcx
        jmp cmm_LBB3_2
cmm_LBB3_5:
        movzx ecx, dl
        sub eax, ecx
        jmp cmm_LBB3_6
cmm_LBB3_7:
        xor eax, eax
        test rdi, rdi
        setne al
        cmp rsi, 1
        adc eax, -1
cmm_LBB3_6:
        test eax, eax
        sete al
        pop rbp
        ret
_ZL6strlenPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB4_1
        push -1
        pop rax
cmm_LBB4_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB4_3
        jmp cmm_LBB4_4
cmm_LBB4_1:
        xor eax, eax
cmm_LBB4_4:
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
        and dword[open_error], 0
        and dword[root_error], 0
        mov dword[has_run], 1
        and dword[incomplete], 0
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
        mov eax, -259
        mov ecx, dword[query+56]
        and ecx, eax
        mov dword[query+56], ecx
        and eax, dword[folder+56]
        mov dword[folder+56], eax
        test edi, edi
        je cmm_LBB9_2
        or eax, 2
        mov dword[folder+56], eax
        jmp cmm_LBB9_3
cmm_LBB9_2:
        or ecx, 2
        mov dword[query+56], ecx
cmm_LBB9_3:
        pop rbp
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
        js cmm_LBB10_68
        cmp ebx, 81
        je cmm_LBB10_18
        cmp ebx, 15
        je cmm_LBB10_19
        cmp ebx, 28
        je cmm_LBB10_11
        cmp ebx, 67
        je cmm_LBB10_12
        cmp ebx, 72
        je cmm_LBB10_14
        cmp ebx, 73
        je cmm_LBB10_17
        cmp ebx, 80
        je cmm_LBB10_16
        cmp ebx, 1
        jne cmm_LBB10_20
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB10_69
        mov dword[cancelled], 1
        jmp cmm_LBB10_68
cmm_LBB10_14:
        mov edi, dword[selection]
        dec edi
        jmp cmm_LBB10_15
cmm_LBB10_16:
        mov edi, dword[selection]
        inc edi
        jmp cmm_LBB10_15
cmm_LBB10_17:
        mov edi, dword[selection]
        add edi, -10
        jmp cmm_LBB10_15
cmm_LBB10_19:
        xor edi, edi
        cmp dword[active_field], 0
        sete dil
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11focus_fieldi
cmm_LBB10_20:
        mov eax, dword[running]
        test eax, eax
        jne cmm_LBB10_68
        cmp dword[active_field], 0
        lea rax, [query]
        lea rbx, [folder]
        cmove rbx, rax
        cmp dword[_ZL12key_scancode], 83
        jne cmm_LBB10_23
        mov rax, 72057594037927936
        test qword[_ZL7cmm_key], rax
        jne cmm_LBB10_70
cmm_LBB10_23:
        mov r14d, dword[_ZL11key_editbox]
        mov r15d, r14d
        shr r15d, 16
        mov r12d, r14d
        shr r12d, 8
        mov r13d, r12d
        and r13d, 255
        je cmm_LBB10_24
        xor edi, edi
        mov esi, r15d
        call _ZL17cmm_key_characterhh
        cmp al, r12b
        mov eax, 0
        cmove r13d, eax
        jmp cmm_LBB10_26
cmm_LBB10_12:
        mov eax, dword[match_count]
        cmp dword[selection], eax
        jge cmm_LBB10_68
        movsxd rax, dword[selection]
        shl rax, 4
        lea rcx, [results]
        mov rcx, qword[rax + rcx]
        lea rdx, [cmm_L_str_2]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        shr rax, 63
        mov dword[open_error], eax
cmm_LBB10_68:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB10_11:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB10_18:
        mov edi, dword[selection]
        add edi, 10
cmm_LBB10_15:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10select_rowi
cmm_LBB10_24:
        xor r13d, r13d
cmm_LBB10_26:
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
        jne cmm_LBB10_72
        mov rdx, qword[rbx + 40]
        test rdx, rdx
        setne al
        mov r8d, edi
        and r8d, 2050
        cmp r8d, 2
        sete r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB10_72
        lea eax, [r15 - 45]
        cmp eax, 1
        ja cmm_LBB10_37
        test dil, 4
        je cmm_LBB10_68
        mov eax, dword[rbx + 64]
        movzx ecx, word[rbx + 76]
        cmp eax, ecx
        je cmm_LBB10_68
        mov esi, dword[rbx + 60]
        cmp esi, ecx
        jb cmm_LBB10_68
        cmp eax, esi
        ja cmm_LBB10_68
        cmp esi, dword[rbx + 32]
        ja cmm_LBB10_68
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
        jne cmm_LBB10_68
        test rax, rax
        jne cmm_LBB10_68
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
cmm_LBB10_70:
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL17edit_box_set_textIPKcEvmT_
cmm_LBB10_37:
        cmp r15d, 47
        jne cmm_LBB10_72
        lea rdi, [rbp - 72]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB10_68
        mov r15, rax
        sub r15d, 1
        jb cmm_LBB10_68
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB10_68
        cmp r13, 196605
        ja cmm_LBB10_68
        cmp dword[rbp - 56], 0
        jne cmm_LBB10_68
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB10_68
        mov qword[rbp - 64], rbx
        mov rbx, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 56]
        mov edi, r15d
        mov qword[rbp - 48], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB10_67
        lea eax, [r13 + 12]
        mov dword[rbx], eax
        mov eax, dword[rbp - 56]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rbx + 4], ecx
        jne cmm_LBB10_47
        mov eax, dword[rbp - 52]
        mov dword[rbx + 8], eax
cmm_LBB10_47:
        mov byte[rbx + r13 + 12], 0
        mov eax, dword[rbx]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB10_48
        add eax, -13
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB10_50
cmm_LBB10_72:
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
cmm_LBB10_48:
        xor r13d, r13d
cmm_LBB10_50:
        mov r15d, dword[rbx + 8]
        test r12d, r12d
        je cmm_LBB10_61
        test r15d, r15d
        je cmm_LBB10_60
        test r13d, r13d
        je cmm_LBB10_67
        mov rax, qword[rbp - 64]
        cmp r13d, dword[rax + 32]
        ja cmm_LBB10_67
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB10_67
        mov r15, rax
        xor eax, eax
cmm_LBB10_56:
        cmp r12, rax
        je cmm_LBB10_57
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB10_56
cmm_LBB10_61:
        mov ecx, r13d
        test r13d, r13d
        je cmm_LBB10_65
        cmp r15d, 1
        je cmm_LBB10_65
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB10_67
        mov r12, rax
        mov rdi, qword[rbp - 48]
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
        jmp cmm_LBB10_65
cmm_LBB10_60:
        mov ecx, r13d
cmm_LBB10_65:
        test rcx, rcx
        jle cmm_LBB10_67
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, qword[rbp - 48]
        call qword[_ZL7cmm_box+24]
cmm_LBB10_67:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB10_68
cmm_LBB10_57:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov ecx, dword[rbx + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB10_59
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB10_59:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
        jmp cmm_LBB10_67
cmm_LBB10_69:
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
        push rbx
        push rax
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        jne cmm_LBB13_1
cmm_LBB13_7:
        mov eax, dword[running]
        test eax, eax
        je cmm_LBB13_11
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB13_1:
        mov eax, dword[_ZL5mouse.1]
        lea ecx, [rax - 38]
        cmp ecx, 22
        setb sil
        mov edx, dword[_ZL5mouse.0]
        cmp edx, 499
        setge dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB13_2
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z12begin_searchv
cmm_LBB13_2:
        add edx, -24
        cmp edx, 592
        setae sil
        lea edx, [rax - 102]
        cmp edx, 180
        setae dil
        or dil, sil
        jne cmm_LBB13_3
        movzx eax, dl
        mov cl, 18
        div cl
        movzx edi, al
        add edi, dword[page]
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10select_rowi
cmm_LBB13_11:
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
cmm_LBB13_3:
        xor edi, edi
        cmp ecx, 22
        jb cmm_LBB13_6
        add eax, -65
        cmp eax, 21
        ja cmm_LBB13_7
        push 1
        pop rdi
cmm_LBB13_6:
        call _Z11focus_fieldi
        jmp cmm_LBB13_7
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB14_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB14_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_Z11status_texti:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB15_2
        lea rax, [cmm_L_str_4]
        jmp cmm_LBB15_9
cmm_LBB15_2:
        cmp dword[root_error], 0
        je cmm_LBB15_4
        lea rax, [cmm_L_str_5]
        jmp cmm_LBB15_9
cmm_LBB15_4:
        cmp dword[incomplete], 0
        je cmm_LBB15_6
        lea rax, [cmm_L_str_6]
        jmp cmm_LBB15_9
cmm_LBB15_6:
        mov eax, dword[cancelled]
        test eax, eax
        je cmm_LBB15_8
        lea rax, [cmm_L_str_7]
        jmp cmm_LBB15_9
cmm_LBB15_8:
        cmp dword[open_error], 0
        lea rcx, [cmm_L_str_9]
        lea rax, [cmm_L_str_8]
        cmove rax, rcx
cmm_LBB15_9:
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
        mov r14d, dword[match_count]
        cmp dword[cmm_frame_pixels], 204799
        jbe cmm_LBB16_32
        mov ebx, edi
        cmp dword[frame_w], 640
        jne cmm_LBB16_5
        cmp dword[frame_h], 320
        jne cmm_LBB16_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB16_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB16_7
cmm_LBB16_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20972160
        mov ecx, 13107392
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB16_32
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 640
        mov dword[frame_h], 320
cmm_LBB16_7:
        mov dword[rbp - 48], ebx
        mov dword[rbp - 44], r14d
        movsxd rax, r14d
        mov qword[rbp - 64], rax
        lea rbx, [cmm_L_str_10]
        push 13
        pop rdi
        push 35
        pop rsi
        push 6
        pop rcx
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 320
        mov r8d, 1582386
        call _ZL7DrawBariiiij
        push 24
        pop r14
        push 14
        pop rsi
        mov edi, r14d
        mov edx, 144
        mov ecx, 11397364
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_11]
        push 42
        pop rsi
        mov edi, r14d
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_12]
        push 69
        pop rsi
        mov edi, r14d
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        cmp dword[active_field], 0
        mov eax, 3561074
        mov ecx, 2505548
        mov edx, 2505548
        cmove edx, eax
        mov dword[query+12], edx
        lea rdi, [query]
        cmovne ecx, eax
        mov dword[folder+12], ecx
        lea r14, [folder]
        call _ZL13edit_box_drawm
        mov rdi, r14
        call _ZL13edit_box_drawm
        push 38
        pop rsi
        push 116
        pop rdx
        push 22
        pop rcx
        mov edi, 500
        mov r8d, 3561074
        call _ZL7DrawBariiiij
        push 41
        pop rsi
        mov edi, 514
        mov edx, 144
        mov ecx, 15330802
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov r15d, dword[page]
        movsxd r12, r15d
        imul r14d, r12d, 18
        add r14d, 103
        mov rax, r12
        shl rax, 4
        lea rcx, [results]
        lea r13, [rax + rcx]
        add r13, 8
        mov ebx, r15d
cmm_LBB16_8:
        cmp r12, qword[rbp - 64]
        jge cmm_LBB16_10
        lea eax, [rbx + 10]
        cdqe
        cmp r12, rax
        jge cmm_LBB16_10
        cmp r15d, dword[selection]
        jne cmm_LBB16_17
        imul eax, ebx, -18
        lea esi, [r14 + rax]
        dec esi
        push 24
        pop rdi
        mov edx, 592
        push 17
        pop rcx
        mov r8d, 3561074
        call _ZL7DrawBariiiij
cmm_LBB16_17:
        imul ebx, ebx, -18
        mov rax, qword[r13 - 8]
        test rax, rax
        je cmm_LBB16_25
        mov dword[rbp - 120], 1
        lea ecx, [r14 + rbx]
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
        jne cmm_LBB16_21
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_25]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB16_32
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB16_21:
        mov dword[rbp - 52], r15d
        lea r15, [rbp - 120]
        mov rdi, r15
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB16_24
        mov rdx, qword[_ZL7cmm_box]
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [cmm_L_str_26]
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB16_32
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB16_24:
        cmp dword[rbp - 120], 1
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        cmove rsi, rcx
        mov rdi, r15
        call rax
        mov r15d, dword[rbp - 52]
cmm_LBB16_25:
        cmp byte[r13], 0
        je cmm_LBB16_27
        add ebx, r14d
        mov edi, 602
        mov esi, ebx
        mov edx, 144
        mov ecx, 11320525
        lea r8, [cmm_L_str_13]
        call _ZL9WriteTextiiijPKc
cmm_LBB16_27:
        inc r12
        mov ebx, dword[page]
        inc r15d
        add r14d, 18
        add r13, 16
        jmp cmm_LBB16_8
cmm_LBB16_10:
        cmp dword[has_run], 0
        je cmm_LBB16_30
        mov edi, dword[rbp - 44]
        mov ecx, edi
        neg ecx
        cmovs ecx, edi
        lea r8, [_ZZL4itoaiE3buf+10]
        push 10
        pop rsi
cmm_LBB16_12:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[r8], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB16_12
        test edi, edi
        mov ebx, dword[rbp - 48]
        js cmm_LBB16_28
        inc r8
        jmp cmm_LBB16_29
cmm_LBB16_30:
        lea r8, [cmm_L_str_15]
        push 24
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        jmp cmm_LBB16_31
cmm_LBB16_28:
        mov byte[r8], 45
cmm_LBB16_29:
        push 24
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11397364
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_14]
        push 60
        pop rdi
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        call _ZL9WriteTextiiijPKc
        mov edi, ebx
        call _Z11status_texti
        mov edi, 169
        mov esi, 294
        mov edx, 144
        mov ecx, 11320525
        mov r8, rax
cmm_LBB16_31:
        call _ZL9WriteTextiiijPKc
        add rsp, 4184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB16_32:
        call _ZL11ExitProcessv
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], ecx
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB17_12
        mov r13d, edx
        and r13d, 15
        inc r13d
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        mov qword[rbp - 72], rdx
        lea rcx, [cmm_font6]
        lea rdx, [cmm_font8]
        cmove rdx, rcx
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        imul esi, r13d
        mov dword[rbp - 48], esi
cmm_LBB17_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB17_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB17_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB17_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB17_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB17_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB17_8
        bt r14d, r15d
        jae cmm_LBB17_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB17_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB17_7
cmm_LBB17_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB17_5
cmm_LBB17_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB17_2
cmm_LBB17_12:
        add rsp, 72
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
        jne cmm_LBB19_4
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
cmm_LBB19_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB19_6
        jmp cmm_LBB19_3
cmm_LBB19_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB19_6:
        cmp r11, rdx
        jl cmm_LBB19_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB19_2
cmm_LBB19_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB19_4:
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
        je cmm_LBB20_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB20_2:
        cmp eax, 4095
        je cmm_LBB20_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB20_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB20_2
cmm_LBB20_3:
        mov eax, 4095
cmm_LBB20_4:
        mov byte[rax + rcx], 0
cmm_LBB20_5:
        cmp byte[_ZL5param], 45
        jne cmm_LBB20_16
        cmp byte[_ZL5param+1], 45
        jne cmm_LBB20_16
        cmp byte[_ZL5param+2], 114
        jne cmm_LBB20_16
        cmp byte[_ZL5param+3], 111
        jne cmm_LBB20_16
        cmp byte[_ZL5param+4], 111
        jne cmm_LBB20_16
        cmp byte[_ZL5param+5], 116
        jne cmm_LBB20_16
        cmp byte[_ZL5param+6], 32
        jne cmm_LBB20_16
        cmp byte[_ZL5param+7], 0
        je cmm_LBB20_16
        lea rdi, [query]
        lea rsi, [cmm_L_str_3]
        call _ZL17edit_box_set_textIPKcEvmT_
        lea rdi, [folder]
        lea rsi, [_ZL5param+7]
        call _ZL17edit_box_set_textIPcEvmT_
        jmp cmm_LBB20_17
cmm_LBB20_16:
        lea rdi, [query]
        lea rsi, [_ZL5param]
        call _ZL17edit_box_set_textIPcEvmT_
        lea rdi, [folder]
        lea rsi, [cmm_L_str_13]
        call _ZL17edit_box_set_textIPKcEvmT_
cmm_LBB20_17:
        xor r13d, r13d
cmm_LBB20_18:
        cmp r13d, 1
        mov r15d, 0
        sbb r15, r15
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB20_19
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB20_22
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB20_22:
        or r15, 10
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r13d, dword[_ZL5mouse.2]
cmm_LBB20_23:
        mov r12, r15
        test r15, r15
        mov rdx, r15
        push 1
        pop rax
        cmovne rdx, rax
        test r13b, 7
        cmove rdx, r15
        mov esi, 2067
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r13b, 7
        je cmm_LBB20_31
        test rax, rax
        jne cmm_LBB20_31
        mov ebx, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov r15d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp ebx, dword[_ZL5mouse.0]
        jne cmm_LBB20_28
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB20_28
        mov eax, dword[_ZL5mouse.2]
        xor r15d, eax
        and r15d, 7
        and eax, 1792
        or eax, r15d
        jne cmm_LBB20_28
        push -1
        pop r15
        test r12, r12
        js cmm_LBB20_23
        lea r15, [r12 - 1]
        cmp r12, 2
        jae cmm_LBB20_23
        jmp cmm_LBB20_38
cmm_LBB20_19:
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
        jmp cmm_LBB20_38
cmm_LBB20_28:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB20_35:
        call _ZL13cmm_mouse_getv
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
cmm_LBB20_38:
        mov r13d, dword[running]
        mov edi, r13d
        call _Z5painti
        jmp cmm_LBB20_18
cmm_LBB20_31:
        test rax, rax
        js cmm_LBB20_39
        test al, 16
        jne cmm_LBB20_39
        bt eax, 11
        jb cmm_LBB20_38
        test al, 2
        jne cmm_LBB20_35
        test al, 1
        je cmm_LBB20_38
        call _Z8keypressv
        jmp cmm_LBB20_38
cmm_LBB20_39:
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
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB22_1
cmm_LBB22_22:
        pop rbp
        ret
cmm_LBB22_1:
        cmp sil, 71
        je cmm_LBB22_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB22_13
        cmp eax, 73
        je cmm_LBB22_17
        cmp eax, 75
        je cmm_LBB22_5
        cmp eax, 83
        je cmm_LBB22_19
        cmp eax, 79
        je cmm_LBB22_16
        cmp eax, 80
        je cmm_LBB22_14
        cmp eax, 81
        je cmm_LBB22_18
        cmp eax, 82
        je cmm_LBB22_20
        cmp eax, 77
        jne cmm_LBB22_21
        mov al, -77
        jmp cmm_LBB22_22
cmm_LBB22_14:
        mov al, -79
        jmp cmm_LBB22_22
cmm_LBB22_13:
        mov al, -78
        jmp cmm_LBB22_22
cmm_LBB22_20:
        mov al, -71
        jmp cmm_LBB22_22
cmm_LBB22_18:
        mov al, -73
        jmp cmm_LBB22_22
cmm_LBB22_5:
        mov al, -80
        jmp cmm_LBB22_22
cmm_LBB22_21:
        xor eax, eax
        jmp cmm_LBB22_22
cmm_LBB22_16:
        mov al, -75
        jmp cmm_LBB22_22
cmm_LBB22_19:
        mov al, -74
        jmp cmm_LBB22_22
cmm_LBB22_15:
        mov al, -76
        jmp cmm_LBB22_22
cmm_LBB22_17:
        mov al, -72
        jmp cmm_LBB22_22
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
cmm_LBB24_1:
        cmp rcx, rdi
        jae cmm_LBB24_4
        cmp ebx, 22
        je cmm_LBB24_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB24_1
cmm_LBB24_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB24_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB24_11
cmm_LBB24_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB24_7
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
        js cmm_LBB24_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB24_10
cmm_LBB24_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB24_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB24_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB24_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB24_11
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
        je cmm_LBB26_55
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
cmm_LBB26_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB26_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB26_55
        test sil, sil
        js cmm_LBB26_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB26_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB26_18
cmm_LBB26_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB26_18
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
cmm_LBB26_8:
        cmp rdi, rcx
        jae cmm_LBB26_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB26_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB26_8
cmm_LBB26_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB26_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB26_18
cmm_LBB26_14:
        cmp ecx, 4
        jne cmm_LBB26_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB26_18
cmm_LBB26_16:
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
        je cmm_LBB26_17
        jmp cmm_LBB26_18
cmm_LBB26_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB26_18:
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
        jg cmm_LBB26_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB26_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB26_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB26_22
cmm_LBB26_31:
        cmp r12d, 128
        jb cmm_LBB26_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB26_33
cmm_LBB26_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB26_30
        mov edx, 917504
        lea rdi, [cmm_L_str_24]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB26_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB26_22:
        test rcx, rcx
        je cmm_LBB26_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB26_33:
        test r11, r11
        je cmm_LBB26_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB26_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB26_2
        test byte[rbp - 52], 16
        jne cmm_LBB26_56
        cmp r8d, 28672
        jae cmm_LBB26_39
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
        jmp cmm_LBB26_40
cmm_LBB26_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB26_40
cmm_LBB26_39:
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
cmm_LBB26_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB26_41:
        cmp rcx, rax
        jae cmm_LBB26_42
        cmp r8d, 28671
        ja cmm_LBB26_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB26_48
cmm_LBB26_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB26_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB26_41
cmm_LBB26_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB26_43:
        cmp r9d, ebx
        je cmm_LBB26_44
        cmp r8d, 28671
        ja cmm_LBB26_51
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
        jmp cmm_LBB26_52
cmm_LBB26_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB26_52:
        test edx, r13d
        je cmm_LBB26_54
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
cmm_LBB26_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB26_43
cmm_LBB26_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB26_35
cmm_LBB26_27:
        test rcx, rcx
        je cmm_LBB26_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB26_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB26_30:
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
        jmp cmm_LBB26_2
cmm_LBB26_55:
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
        jne cmm_LBB27_10
        lea rdx, [cmm_L_str_16]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB27_12
        mov rbx, rax
        lea rcx, [cmm_L_str_17]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_18]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_19]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_20]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_22]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB27_11
        lea rsi, [cmm_L_str_23]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB27_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB27_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB27_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB27_12:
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
        jle cmm_LBB28_2
        mov qword[rbx], rax
cmm_LBB28_2:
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
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
cmm_L_str_3:
        db 1 dup 0
cmm_L_str_4:
        db 83,101,97,114,99,104,105,110,103,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
cmm_L_str_5:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,101,32,115,116,97,114,116,105,110,103,32,100,105,114,101,99,116,111,114,121,46,0
cmm_L_str_6:
        db 83,111,109,101,32,114,101,115,117,108,116,115,32,111,114,32,100,105,114,101,99,116,111,114,105,101,115,32,119,101,114,101,32,111,109,105,116,116,101,100,46,0
cmm_L_str_7:
        db 83,101,97,114,99,104,32,99,97,110,99,101,108,108,101,100,46,0
cmm_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,70,105,108,101,115,46,0
cmm_L_str_9:
        db 70,57,32,111,112,101,110,115,32,116,104,101,32,114,101,115,117,108,116,32,105,110,32,70,105,108,101,115,46,0
cmm_L_str_10:
        db 83,101,97,114,99,104,0
cmm_L_str_11:
        db 70,105,108,101,32,110,97,109,101,0
cmm_L_str_12:
        db 83,101,97,114,99,104,32,105,110,0
cmm_L_str_13:
        db 47,0
cmm_L_str_14:
        db 114,101,115,117,108,116,40,115,41,0
cmm_L_str_15:
        db 69,110,116,101,114,32,115,101,97,114,99,104,101,115,46,32,84,97,98,32,115,119,105,116,99,104,101,115,32,102,105,101,108,100,115,46,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_16:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_17:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_18:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_19:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_20:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_21:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_22:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_23:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_24:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_25:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_26:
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
        dd 496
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
        align 4
open_error:
        dd 0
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
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 16
_ZL5param:
        rb 4096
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
        align 4
_ZL9cmm_dirty:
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
