; Generated native x86-64 assembly.
_Z15LoadIniSettingsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        push 1
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[font_size], eax
        lea rsi, [cmm_L_str_3]
        push 6
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[user_encoding], eax
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        xor edx, edx
        call _ZNK4_ini6GetIntEPKci
        mov dword[curcol_scheme], eax
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        mov edx, 150
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+4], eax
        lea rsi, [cmm_L_str_6]
        push 50
        pop rdx
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+8], eax
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        mov edx, 640
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+12], eax
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        mov edx, 563
        call _ZNK4_ini6GetIntEPKci
        mov dword[Form+16], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini6GetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+24]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z15SaveIniSettingsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, dword[font_size]
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[user_encoding]
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[curcol_scheme]
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+4]
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+8]
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+12]
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[Form+16]
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZNK4_ini6SetIntEPKci
        align 2, 0x90
_ZNK4_ini6SetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+40]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z5clampiii:
        push rbp
        mov rbp, rsp
        mov eax, edx
        cmp edi, edx
        cmovl eax, edi
        cmp edi, esi
        cmovl eax, esi
        pop rbp
        ret
_Z4copyPcPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB5_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne cmm_LBB5_1
        pop rbp
        ret
_Z4foldh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 25
        jbe cmm_LBB6_1
        cmp al, -113
        jg cmm_LBB6_3
cmm_LBB6_1:
        or al, 32
cmm_LBB6_6:
        pop rbp
        ret
cmm_LBB6_3:
        mov ecx, eax
        and cl, -16
        cmp cl, -112
        jne cmm_LBB6_5
        add al, 80
        jmp cmm_LBB6_6
cmm_LBB6_5:
        cmp al, -16
        movzx ecx, al
        mov eax, 241
        cmovne eax, ecx
        jmp cmm_LBB6_6
_Z8find_allv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[found+8], 0
        or dword[match_index], -1
        lea rbx, [query]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov qword[rbp - 56], rax
        test eax, eax
        je cmm_LBB7_11
        mov r15d, dword[rbp - 56]
        xor eax, eax
cmm_LBB7_2:
        mov edx, dword[textbuf+8]
        mov rsi, qword[textbuf]
        mov ecx, eax
        mov dword[rbp - 44], edx
        mov qword[rbp - 72], rsi
cmm_LBB7_3:
        mov rax, qword[rbp - 56]
        add eax, ecx
        cmp eax, edx
        ja cmm_LBB7_11
        mov qword[rbp - 80], rax
        mov qword[rbp - 64], rcx
        mov r14d, ecx
        add r14, rsi
        xor r12d, r12d
cmm_LBB7_5:
        cmp r15, r12
        je cmm_LBB7_9
        movzx edi, byte[r14 + r12]
        call _Z4foldh
        mov r13d, eax
        movzx edi, byte[r12 + rbx]
        call _Z4foldh
        cmp r13b, al
        jne cmm_LBB7_8
        inc r12
        jmp cmm_LBB7_5
cmm_LBB7_8:
        cmp r15d, r12d
        je cmm_LBB7_9
        mov rcx, qword[rbp - 64]
        inc ecx
        mov edx, dword[rbp - 44]
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB7_3
cmm_LBB7_9:
        lea rdi, [found]
        mov rsi, qword[rbp - 64]
        call _ZN9CmmVectorIjE3addEj
        mov rax, qword[rbp - 80]
        jmp cmm_LBB7_2
cmm_LBB7_11:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIjE3addEj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        cmp ecx, dword[rdi + 12]
        jne cmm_LBB8_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 2
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB8_9
        mov rdx, qword[r14]
        xor esi, esi
cmm_LBB8_4:
        mov ecx, dword[r14 + 8]
        cmp rsi, rcx
        jae cmm_LBB8_5
        mov ecx, dword[rdx + 4*rsi]
        mov dword[rax + 4*rsi], ecx
        inc rsi
        jmp cmm_LBB8_4
cmm_LBB8_1:
        mov rax, qword[r14]
        jmp cmm_LBB8_8
cmm_LBB8_5:
        mov rdx, qword[r14]
        test rdx, rdx
        je cmm_LBB8_7
        mov esi, dword[rdx - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rsi]
        mov qword[rdx], r8
        mov qword[rdi + 8*rsi], rdx
cmm_LBB8_7:
        mov qword[r14], rax
cmm_LBB8_8:
        mov edx, ecx
        inc edx
        mov dword[r14 + 8], edx
        mov dword[rax + 4*rcx], ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB8_9:
        call _ZL11ExitProcessv
_Z6row_atj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[lines+8]
        xor eax, eax
        mov rdx, qword[lines]
        mov esi, ecx
cmm_LBB9_1:
        lea r8d, [rax + 1]
        cmp r8d, esi
        jge cmm_LBB9_7
        lea r8d, [rax + rsi]
        shr r8d, 1
        xor r9d, r9d
        cmp r8d, ecx
        jae cmm_LBB9_4
        mov r9d, r8d
        mov r9d, dword[rdx + 4*r9]
cmm_LBB9_4:
        cmp r9d, edi
        jbe cmm_LBB9_6
        mov esi, r8d
        mov r8d, eax
cmm_LBB9_6:
        mov eax, r8d
        jmp cmm_LBB9_1
cmm_LBB9_7:
        pop rbp
        ret
_Z7row_endi:
        push rbp
        mov rbp, rsp
        lea edx, [rdi + 1]
        mov ecx, dword[lines+8]
        cmp edx, ecx
        jge cmm_LBB10_3
        xor eax, eax
        cmp edx, ecx
        jae cmm_LBB10_4
        mov rax, qword[lines]
        mov edx, edx
        mov eax, dword[rax + 4*rdx]
        jmp cmm_LBB10_4
cmm_LBB10_3:
        mov eax, dword[textbuf+8]
cmm_LBB10_4:
        xor edx, edx
        cmp edi, ecx
        jae cmm_LBB10_6
        mov rcx, qword[lines]
        mov edx, edi
        mov edx, dword[rcx + 4*rdx]
cmm_LBB10_6:
        cmp eax, edx
        jbe cmm_LBB10_8
        mov rcx, qword[textbuf]
        mov edx, eax
        xor esi, esi
        cmp byte[rdx + rcx - 1], 10
        sete sil
        sub eax, esi
cmm_LBB10_8:
        pop rbp
        ret
_Z6revealv:
        push rbp
        mov rbp, rsp
        mov edi, dword[caret]
        call _Z6row_atj
        mov ecx, dword[first]
        cmp ecx, eax
        jle cmm_LBB11_2
        mov dword[first], eax
        mov ecx, eax
cmm_LBB11_2:
        mov edx, dword[visible]
        add ecx, edx
        cmp ecx, eax
        jg cmm_LBB11_4
        sub eax, edx
        inc eax
        mov dword[first], eax
cmm_LBB11_4:
        pop rbp
        ret
_Z5Parsev:
        mov ecx, dword[font_size]
        test cl, 1
        jne cmm_LBB12_2
        sar ecx, 1
        lea edx, [rcx + 128]
        push 6
        pop rsi
        push 9
        jmp cmm_LBB12_3
cmm_LBB12_2:
        push 2
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        mov edx, eax
        add edx, 144
        push 8
        pop rsi
        push 16
cmm_LBB12_3:
        pop rax
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov dword[style], edx
        inc ecx
        imul esi, ecx
        mov dword[cw], esi
        imul ecx, eax
        add ecx, 2
        mov dword[ch], ecx
        mov eax, dword[Form+16]
        mov edx, dword[bar]
        test edx, edx
        push -34
        pop rdi
        cmove edi, edx
        add eax, edi
        add eax, -58
        cdq
        idiv ecx
        mov dword[visible], eax
        mov eax, dword[Form+12]
        add eax, -24
        cdq
        idiv esi
        mov dword[cols], eax
        and dword[lines+8], 0
        lea rbx, [lines]
        xor r14d, r14d
        mov rdi, rbx
        xor esi, esi
        call _ZN9CmmVectorIjE3addEj
        xor eax, eax
cmm_LBB12_5:
        mov ecx, dword[textbuf+8]
        cmp r14, rcx
        jae cmm_LBB12_15
        mov rcx, qword[textbuf]
        mov r15b, byte[r14 + rcx]
        cmp r15b, 10
        jne cmm_LBB12_8
        lea esi, [r14 + 1]
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        xor ecx, ecx
        jmp cmm_LBB12_14
cmm_LBB12_8:
        mov ecx, dword[lines+8]
        test ecx, ecx
        je cmm_LBB12_10
        dec ecx
        mov rdx, qword[lines]
        mov ecx, dword[rdx + 4*rcx]
        jmp cmm_LBB12_11
cmm_LBB12_10:
        xor ecx, ecx
cmm_LBB12_11:
        mov edx, r14d
        sub edx, ecx
        cmp edx, dword[cols]
        jb cmm_LBB12_13
        test eax, eax
        mov esi, r14d
        cmovne esi, eax
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        xor eax, eax
cmm_LBB12_13:
        lea ecx, [r14 + 1]
        cmp r15b, 32
        cmovne ecx, eax
cmm_LBB12_14:
        inc r14
        mov eax, ecx
        jmp cmm_LBB12_5
cmm_LBB12_15:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z6revealv
_Z11EncodeToDosv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rax, qword[textbuf]
        mov rcx, qword[source]
        mov edx, dword[source_size]
        cmp rax, rcx
        jbe cmm_LBB13_1
        mov rsi, rdx
cmm_LBB13_5:
        sub rsi, 1
        jb cmm_LBB13_7
        mov dil, byte[rcx + rdx - 1]
        mov byte[rax + rdx - 1], dil
        mov rdx, rsi
        jmp cmm_LBB13_5
cmm_LBB13_1:
        xor esi, esi
cmm_LBB13_2:
        cmp rdx, rsi
        je cmm_LBB13_7
        mov dil, byte[rcx + rsi]
        mov byte[rax + rsi], dil
        inc rsi
        jmp cmm_LBB13_2
cmm_LBB13_7:
        mov rax, qword[textbuf]
        mov ecx, dword[source_size]
        mov byte[rax + rcx], 0
        mov r15d, dword[user_encoding]
        mov dword[real_encoding], r15d
        cmp r15d, 6
        jne cmm_LBB13_9
        mov rdi, qword[source]
        mov esi, dword[source_size]
        call _ZL18cmm_detect_charsetPKhj
        mov r15d, eax
        mov dword[real_encoding], eax
cmm_LBB13_9:
        mov rbx, qword[textbuf]
        test rbx, rbx
        sete al
        cmp r15d, 7
        setae cl
        or cl, al
        jne cmm_LBB13_29
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        test r15d, r15d
        je cmm_LBB13_17
        cmp r15d, 5
        je cmm_LBB13_29
        dec r15d
        mov eax, r14d
        xor ecx, ecx
        shl r15, 7
        lea rdx, [_ZZL13ChangeCharsetiimE5pages]
        add rdx, r15
cmm_LBB13_13:
        cmp rax, rcx
        je cmm_LBB13_29
        movzx esi, byte[rbx + rcx]
        test sil, sil
        jns cmm_LBB13_16
        and esi, 127
        mov sil, byte[rsi + rdx]
        mov byte[rbx + rcx], sil
cmm_LBB13_16:
        inc rcx
        jmp cmm_LBB13_13
cmm_LBB13_17:
        lea r15, [rbp - 44]
        and dword[r15], 0
        xor eax, eax
        xor r13d, r13d
cmm_LBB13_18:
        mov r12d, r13d
        cmp eax, r14d
        jae cmm_LBB13_28
        mov rdi, rbx
        mov esi, r14d
        mov rdx, r15
        call _ZL10cmm_scalarPKhjRj
        mov edx, eax
        xor edx, 65279
        xor ecx, ecx
        or edx, r13d
        je cmm_LBB13_27
        cmp eax, 128
        jb cmm_LBB13_26
        mov ecx, 128
        lea rdx, [_ZZL13ChangeCharsetiimE3oem]
        mov esi, 128
cmm_LBB13_22:
        sub rsi, 1
        jb cmm_LBB13_23
        movzx edi, word[rdx]
        cmp eax, edi
        je cmm_LBB13_25
        add rdx, 2
        mov rcx, rsi
        jmp cmm_LBB13_22
cmm_LBB13_23:
        mov al, 63
        jmp cmm_LBB13_26
cmm_LBB13_25:
        neg cl
        mov eax, ecx
cmm_LBB13_26:
        inc r13d
        mov byte[rbx + r12], al
        mov ecx, r13d
cmm_LBB13_27:
        mov eax, dword[rbp - 44]
        mov r13d, ecx
        jmp cmm_LBB13_18
cmm_LBB13_28:
        mov byte[rbx + r12], 0
cmm_LBB13_29:
        xor eax, eax
        mov rcx, qword[textbuf]
        xor edx, edx
cmm_LBB13_30:
        mov edx, edx
        movzx edi, byte[rcx + rdx]
        mov esi, eax
        cmp edi, 9
        je cmm_LBB13_35
        cmp edi, 13
        je cmm_LBB13_34
        test edi, edi
        je cmm_LBB13_33
        jmp cmm_LBB13_36
cmm_LBB13_34:
        mov dil, 10
        cmp byte[rcx + rdx + 1], 10
        jne cmm_LBB13_36
        jmp cmm_LBB13_37
cmm_LBB13_35:
        mov dil, 32
cmm_LBB13_36:
        inc eax
        mov byte[rcx + rsi], dil
        mov rcx, qword[textbuf]
cmm_LBB13_37:
        inc edx
        jmp cmm_LBB13_30
cmm_LBB13_33:
        mov byte[rcx + rsi], 0
        and dword[anchor], 0
        and dword[caret], 0
        mov dword[textbuf+8], eax
        and dword[first], 0
        call _Z5Parsev
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z8find_allv
_ZL18cmm_detect_charsetPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        lea r15, [rbp - 28]
        and dword[r15], 0
cmm_LBB14_1:
        cmp dword[rbp - 28], r14d
        jae cmm_LBB14_2
        mov rdi, rbx
        mov esi, r14d
        mov rdx, r15
        call _ZL10cmm_scalarPKhjRj
        test eax, eax
        jns cmm_LBB14_1
        mov ecx, r14d
        mov rdx, rcx
        neg rdx
        xor esi, esi
        push 1
        pop r8
        push 5
        pop rax
        push 2
        pop rdi
cmm_LBB14_5:
        lea r9, [rdx + r8]
        cmp r9, 1
        je cmm_LBB14_14
        movzx r9d, byte[rbx + r8 - 1]
        cmp r9d, 239
        je cmm_LBB14_11
        cmp r9d, 246
        jne cmm_LBB14_10
        cmp esi, 4
        ja cmm_LBB14_13
        inc esi
        jmp cmm_LBB14_10
cmm_LBB14_11:
        cmp r8, rcx
        jae cmm_LBB14_10
        cmp byte[rbx + r8], -16
        je cmm_LBB14_13
cmm_LBB14_10:
        inc r8
        jmp cmm_LBB14_5
cmm_LBB14_2:
        xor eax, eax
        jmp cmm_LBB14_14
cmm_LBB14_13:
        mov eax, edi
cmm_LBB14_14:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z8LoadFilePc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, rdi
        cmp byte[rdi], 0
        je cmm_LBB15_6
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea r12, [cmm_L_str_9]
        cmp eax, 4095
        ja cmm_LBB15_25
        push 34
        pop rdi
        lea rdx, [rbp - 72]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB15_25
        test byte[rbp - 72], 24
        jne cmm_LBB15_25
        mov r15, qword[rbp - 40]
        cmp r15, 2097152
        jbe cmm_LBB15_16
        lea r12, [cmm_L_str_10]
        jmp cmm_LBB15_25
cmm_LBB15_6:
        mov r15d, 275
        lea r14, [intro]
cmm_LBB15_7:
        lea edi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB15_13
        mov rcx, qword[source]
        test rcx, rcx
        sete dl
        lea rsi, [intro]
        cmp rcx, rsi
        sete sil
        or sil, dl
        jne cmm_LBB15_10
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB15_10:
        mov rcx, qword[textbuf]
        test rcx, rcx
        je cmm_LBB15_12
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB15_12:
        mov qword[textbuf], rax
        mov qword[source], r14
        mov dword[source_size], r15d
        lea rdi, [path]
        mov rsi, rbx
        call _Z4copyPcPKc
        and dword[bar], 0
        mov byte[query], 0
        call _Z11EncodeToDosv
        mov al, 1
        jmp cmm_LBB15_27
cmm_LBB15_13:
        cmp byte[rbx], 0
        je cmm_LBB15_15
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB15_15:
        lea rax, [cmm_L_str_13]
        mov qword[status], rax
        jmp cmm_LBB15_26
cmm_LBB15_16:
        lea rdi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB15_24
        mov r14, rax
        test r15, r15
        je cmm_LBB15_20
        push 31
        pop rdi
        mov rsi, rbx
        mov rdx, r14
        mov ecx, r15d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB15_20
        lea r12, [cmm_L_str_11]
        jmp cmm_LBB15_23
cmm_LBB15_20:
        lea r12, [cmm_L_str_12]
        mov rax, r14
        mov rcx, r15
cmm_LBB15_21:
        sub rcx, 1
        jb cmm_LBB15_7
        cmp byte[rax], 0
        lea rax, [rax + 1]
        jne cmm_LBB15_21
cmm_LBB15_23:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        jmp cmm_LBB15_25
cmm_LBB15_24:
        lea r12, [cmm_L_str_11]
cmm_LBB15_25:
        mov qword[status], r12
cmm_LBB15_26:
        xor eax, eax
cmm_LBB15_27:
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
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
cmm_LBB17_1:
        cmp rcx, rdi
        jae cmm_LBB17_4
        cmp ebx, 22
        je cmm_LBB17_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB17_1
cmm_LBB17_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB17_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB17_11
cmm_LBB17_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB17_7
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
        js cmm_LBB17_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB17_10
cmm_LBB17_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB17_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB17_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB17_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB17_11
_Z6prompti:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[bar], edi
        cmp edi, 2
        mov eax, 4095
        push 63
        pop rcx
        cmove ecx, eax
        mov dword[field+32], ecx
        lea rbx, [field]
        lea rax, [path]
        lea r14, [query]
        cmove r14, rax
        call _ZL10cmm_canvasv
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        mov rdx, r14
        call qword[_ZL7cmm_box+16]
        mov dword[field+56], 16390
        mov eax, dword[field+60]
        mov dword[field+64], eax
        and word[field+76], 0
        pop rbx
        pop r14
        pop rbp
        jmp _Z5Parsev
_Z11search_stepi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[bar], 3
        jne cmm_LBB19_7
        xor eax, eax
        lea rcx, [input]
        lea rdx, [query]
cmm_LBB19_2:
        mov sil, byte[rax + rcx]
        mov dil, byte[rax + rdx]
        test sil, sil
        je cmm_LBB19_5
        cmp sil, dil
        jne cmm_LBB19_5
        inc rax
        jmp cmm_LBB19_2
cmm_LBB19_5:
        cmp sil, dil
        je cmm_LBB19_7
        lea rdi, [query]
        lea rsi, [input]
        call _Z4copyPcPKc
        call _Z8find_allv
cmm_LBB19_7:
        cmp byte[query], 0
        je cmm_LBB19_15
        mov ecx, dword[found+8]
        test ecx, ecx
        je cmm_LBB19_16
        mov eax, dword[match_index]
        test eax, eax
        js cmm_LBB19_10
        add ebx, ecx
        add ebx, eax
        mov eax, ebx
        cdq
        idiv ecx
        jmp cmm_LBB19_12
cmm_LBB19_15:
        push 3
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z6prompti
cmm_LBB19_16:
        lea rax, [cmm_L_str_14]
        mov qword[status], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB19_10:
        lea eax, [rcx - 1]
        xor edx, edx
        test ebx, ebx
        cmovle edx, eax
cmm_LBB19_12:
        mov dword[match_index], edx
        xor eax, eax
        cmp edx, ecx
        jae cmm_LBB19_14
        mov rax, qword[found]
        mov ecx, edx
        mov eax, dword[rax + 4*rcx]
cmm_LBB19_14:
        mov dword[anchor], eax
        mov dword[caret], eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z6revealv
_Z9EventCopyv:
        mov eax, dword[anchor]
        mov ecx, dword[caret]
        mov esi, eax
        sub esi, ecx
        jne cmm_LBB20_2
        lea rax, [cmm_L_str_15]
        jmp cmm_LBB20_3
cmm_LBB20_2:
        push rbp
        mov rbp, rsp
        mov edx, ecx
        cmovb edx, eax
        add rdx, qword[textbuf]
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        lea rcx, [cmm_L_str_17]
        lea rax, [cmm_L_str_16]
        cmove rax, rcx
        pop rbp
cmm_LBB20_3:
        mov qword[status], rax
        ret
_Z6actioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rax, [cmm_L_str_18]
        mov qword[status], rax
        mov byte[menu], 0
        cmp edi, 1
        je cmm_LBB21_37
        mov ebx, edi
        mov r14d, edi
        and r14d, -2
        cmp r14d, 2
        jne cmm_LBB21_3
        mov edi, ebx
        call _Z6prompti
cmm_LBB21_3:
        cmp ebx, 13
        je cmm_LBB21_6
        cmp ebx, 14
        jne cmm_LBB21_8
        and dword[bar], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z5Parsev
cmm_LBB21_6:
        cmp dword[bar], 2
        jne cmm_LBB21_7
        lea rdi, [input]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z8LoadFilePc
cmm_LBB21_8:
        cmp r14d, 4
        jne cmm_LBB21_10
        xor eax, eax
        cmp ebx, 5
        sete al
        lea edi, [2*rax - 1]
        call _Z11search_stepi
cmm_LBB21_10:
        cmp ebx, 8
        je cmm_LBB21_15
        cmp ebx, 12
        je cmm_LBB21_17
        cmp ebx, 11
        je cmm_LBB21_16
        cmp ebx, 9
        jne cmm_LBB21_18
        xor byte[curcol_scheme], 1
        jmp cmm_LBB21_36
cmm_LBB21_7:
        push 1
        pop rdi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z11search_stepi
cmm_LBB21_17:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z9EventCopyv
cmm_LBB21_16:
        xor byte[details], 1
        jmp cmm_LBB21_36
cmm_LBB21_15:
        mov eax, dword[user_encoding]
        inc eax
        push 7
        pop rcx
        cdq
        idiv ecx
        mov dword[user_encoding], edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z11EncodeToDosv
cmm_LBB21_18:
        cmp r14d, 6
        jne cmm_LBB21_20
        xor eax, eax
        cmp ebx, 7
        sete al
        mov ecx, dword[font_size]
        lea eax, [rcx + 2*rax]
        dec eax
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        cmp ecx, 5
        push 5
        pop rax
        cmovl eax, ecx
        mov dword[font_size], eax
        call _Z5Parsev
        jmp cmm_LBB21_21
cmm_LBB21_20:
        mov r15b, 1
        cmp ebx, 29
        jg cmm_LBB21_24
cmm_LBB21_21:
        cmp ebx, 16
        ja cmm_LBB21_36
        mov eax, 99328
        bt eax, ebx
        jae cmm_LBB21_36
        xor r15d, r15d
cmm_LBB21_24:
        cmp byte[path], 0
        je cmm_LBB21_25
        cmp ebx, 16
        je cmm_LBB21_30
        cmp ebx, 15
        je cmm_LBB21_31
        cmp ebx, 10
        jne cmm_LBB21_32
        mov byte[menu], 1
        jmp cmm_LBB21_32
cmm_LBB21_25:
        lea rax, [cmm_L_str_19]
        jmp cmm_LBB21_35
cmm_LBB21_31:
        lea rdx, [cmm_L_str_21]
        lea rcx, [path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB21_32
cmm_LBB21_30:
        lea r14, [path]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov ecx, eax
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        mov rdx, r14
        call cmm_call
        lea rax, [cmm_L_str_20]
        mov qword[status], rax
cmm_LBB21_32:
        test r15b, r15b
        je cmm_LBB21_36
        cmp ebx, 31
        lea rax, [cmm_L_str_23]
        lea rcx, [cmm_L_str_22]
        cmove rcx, rax
        cmp ebx, 32
        lea rax, [cmm_L_str_24]
        cmovne rax, rcx
        cmp ebx, 33
        lea rcx, [cmm_L_str_25]
        cmovne rcx, rax
        cmp ebx, 34
        lea rdx, [cmm_L_str_26]
        cmovne rdx, rcx
        lea rcx, [path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jns cmm_LBB21_36
        lea rax, [cmm_L_str_27]
cmm_LBB21_35:
        mov qword[status], rax
cmm_LBB21_36:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB21_37:
        call _Z15SaveIniSettingsv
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
_Z6buttoniiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, r8
        mov r12d, ecx
        mov r13d, edx
        mov r15d, esi
        mov qword[rbp - 48], rdi
        mov r14d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        mov dword[rbp - 60], eax
        test ecx, ecx
        js cmm_LBB23_1
        test r13d, r13d
        jle cmm_LBB23_19
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB23_9:
        cmp rax, rcx
        je cmm_LBB23_12
        cmp dword[rdx], r12d
        je cmm_LBB23_13
        inc rcx
        add rdx, 20
        jmp cmm_LBB23_9
cmm_LBB23_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB23_2:
        cmp rax, rcx
        je cmm_LBB23_6
        mov edi, dword[rcx + rdx + 16]
        xor edi, r12d
        test edi, 16777215
        je cmm_LBB23_5
        lea rdi, [rdx + rcx]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB23_5:
        add rcx, 20
        jmp cmm_LBB23_2
cmm_LBB23_6:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB23_19
cmm_LBB23_12:
        mov ecx, eax
cmm_LBB23_13:
        cmp ecx, 512
        je cmm_LBB23_19
        cmp ecx, eax
        jne cmm_LBB23_16
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB23_16:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov rdx, qword[rbp - 48]
        mov dword[rax + rcx], edx
        mov dword[rax + rcx + 4], r15d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], 24
        mov dword[rax + rcx + 16], r12d
        cmp r12d, 1073741823
        ja cmm_LBB23_19
        push 24
        pop rcx
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        mov edx, r13d
        mov r8d, r14d
        call _ZL7DrawBariiiij
        cmp r12d, 536870911
        ja cmm_LBB23_19
        lea eax, [r13 - 1]
        mov dword[rbp - 56], eax
        push 1
        pop rcx
        mov r12, qword[rbp - 48]
        mov edi, r12d
        mov esi, r15d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea esi, [r15 + 1]
        mov dword[rbp - 52], esi
        push 22
        pop rcx
        mov edi, r12d
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r12 + r13]
        dec edi
        push 23
        pop rcx
        mov esi, dword[rbp - 52]
        push 1
        pop rdx
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r15 + 23]
        mov edi, r12d
        mov edx, dword[rbp - 56]
        push 1
        pop rcx
        mov r8d, 8421504
        call _ZL7DrawBariiiij
cmm_LBB23_19:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB23_20:
        cmp ecx, 23
        ja cmm_LBB23_22
        mov eax, r14d
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB23_20
cmm_LBB23_22:
        lea r14d, [r15 + 6]
        shl esi, 3
        sub r13d, esi
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        mov rcx, qword[rbp - 48]
        lea r12d, [rcx + rax]
        inc r12d
        lea edi, [rcx + rax]
        add edi, 2
        add r15d, 7
        mov esi, r15d
        mov edx, 144
        mov ecx, r8d
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        mov esi, r14d
        mov edx, 144
        mov ecx, dword[rbp - 60]
        mov r8, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z8page_topv:
        push rbp
        mov rbp, rsp
        cmp dword[bar], 0
        push 38
        pop rcx
        push 72
        pop rax
        cmove eax, ecx
        pop rbp
        ret
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        cmp byte[path], 0
        lea rax, [path]
        lea r14, [cmm_L_str_1]
        cmovne r14, rax
        mov r13d, dword[Form+12]
        mov eax, -65536
        lea ecx, [rax + r13]
        cmp ecx, -65535
        jb cmm_LBB25_57
        mov r15d, dword[Form+16]
        add eax, r15d
        cmp eax, -65535
        jb cmm_LBB25_57
        mov rax, r15
        imul rax, r13
        cmp rax, 480001
        jae cmm_LBB25_57
        movsxd rax, dword[curcol_scheme]
        imul rcx, rax, 24
        lea rax, [color_schemes]
        mov r12d, dword[Form+4]
        mov ebx, dword[Form+8]
        mov qword[rbp - 56], rax
        mov eax, dword[rcx + rax]
        mov dword[rbp - 64], eax
        cmp dword[frame_w], r13d
        jne cmm_LBB25_7
        cmp dword[frame_h], r15d
        jne cmm_LBB25_7
        cmp dword[_ZL8cmm_left], r12d
        jne cmm_LBB25_7
        cmp dword[_ZL7cmm_top], ebx
        je cmm_LBB25_9
cmm_LBB25_7:
        mov qword[rbp - 88], rcx
        mov rdx, r15
        shl rdx, 16
        or rdx, r13
        movzx eax, r12w
        mov ecx, ebx
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB25_57
        mov dword[_ZL8cmm_left], r12d
        mov dword[_ZL7cmm_top], ebx
        mov dword[frame_w], r13d
        mov dword[frame_h], r15d
        mov rcx, qword[rbp - 88]
cmm_LBB25_9:
        add qword[rbp - 56], rcx
        push -1
        pop rcx
cmm_LBB25_10:
        cmp byte[r14 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB25_10
        xor ebx, ebx
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r13d
        mov ecx, r15d
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
        mov edx, dword[Form+12]
        cmp dword[bar], 0
        push 38
        pop rax
        push 72
        pop rcx
        cmove ecx, eax
        mov r8d, dword[_ZL2sc+20]
        xor edi, edi
        xor esi, esi
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_28]
        push 6
        pop r14
        push 54
        pop r15
        push 2
        pop rcx
        mov edi, r14d
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_29]
        push 64
        pop rdi
        push 11
        pop rcx
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_30]
        push 122
        pop rdi
        push 32
        pop r12
        mov esi, r14d
        mov edx, r12d
        mov ecx, r14d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_31]
        push 7
        pop rcx
        mov edi, 158
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        lea r13, [cmm_L_str_32]
        push 60
        pop rdx
        push 3
        pop rcx
        mov edi, 194
        mov esi, r14d
        mov r8, r13
        call _Z6buttoniiiiPKc
        cmp dword[curcol_scheme], 0
        lea rax, [cmm_L_str_34]
        lea r8, [cmm_L_str_33]
        cmove r8, rax
        push 78
        pop r12
        push 9
        pop rcx
        mov edi, 258
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        movsxd rax, dword[user_encoding]
        imul r8, rax, 10
        lea rax, [_ZL8charsets]
        add r8, rax
        push 82
        pop rdx
        push 8
        pop rcx
        mov edi, 340
        mov esi, r14d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_35]
        push 10
        pop rcx
        mov edi, 426
        mov esi, r14d
        mov edx, r12d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_36]
        push 12
        pop rcx
        mov edi, 508
        mov esi, r14d
        mov edx, r15d
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_37]
        push 15
        pop rcx
        mov edi, 566
        mov esi, r14d
        push 64
        pop rdx
        call _Z6buttoniiiiPKc
        mov eax, dword[bar]
        test eax, eax
        je cmm_LBB25_15
        mov ecx, dword[_ZL2sc+32]
        cmp eax, 2
        lea rax, [cmm_L_str_38]
        cmove r13, rax
        push 9
        pop rdi
        push 46
        pop rsi
        mov edx, 144
        mov r8, r13
        call _ZL9WriteTextiiijPKc
        call _ZL10cmm_canvasv
        lea rdi, [field]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL7cmm_box+8]
        cmp dword[bar], 2
        lea r8, [cmm_L_str_39]
        lea rax, [cmm_L_str_28]
        cmove r8, rax
        push 42
        pop rsi
        push 60
        pop rdx
        push 13
        pop rcx
        mov edi, 474
        call _Z6buttoniiiiPKc
        cmp dword[bar], 3
        jne cmm_LBB25_14
        lea r8, [cmm_L_str_40]
        push 42
        pop rsi
        push 54
        pop rdx
        push 4
        pop rcx
        mov edi, 539
        call _Z6buttoniiiiPKc
cmm_LBB25_14:
        lea r8, [cmm_L_str_41]
        push 42
        pop rsi
        push 32
        pop rdx
        push 14
        pop rcx
        mov edi, 598
        call _Z6buttoniiiiPKc
cmm_LBB25_15:
        mov edi, dword[lines+8]
        mov ecx, dword[visible]
        mov eax, edi
        mov qword[rbp - 80], rcx
        sub eax, ecx
        test eax, eax
        mov edx, 0
        mov dword[rbp - 100], eax
        cmovg edx, eax
        mov eax, dword[first]
        cmp eax, edx
        cmovl edx, eax
        test eax, eax
        cmovs edx, ebx
        mov dword[first], edx
        mov eax, dword[anchor]
        mov dword[rbp - 68], eax
        mov eax, dword[caret]
        mov qword[rbp - 112], rax
        mov eax, dword[found+8]
        mov rcx, qword[found]
        mov qword[rbp - 96], rcx
        mov rcx, qword[lines]
        mov qword[rbp - 128], rcx
        mov dword[rbp - 120], eax
        mov r12, qword[rbp - 56]
        mov qword[rbp - 88], rdx
cmm_LBB25_16:
        cmp ebx, eax
        jae cmm_LBB25_24
        mov r14d, edi
        mov qword[rbp - 64], rax
        lea r15d, [rbx + rax]
        shr r15d, 1
        xor r12d, r12d
        mov r13d, 0
        cmp r15d, dword[rbp - 120]
        jae cmm_LBB25_19
        mov eax, r15d
        mov rcx, qword[rbp - 96]
        mov r13d, dword[rcx + 4*rax]
cmm_LBB25_19:
        lea rdi, [query]
        call _ZL10cmm_lengthPKc
        mov edi, r14d
        mov rdx, qword[rbp - 88]
        cmp edx, r14d
        jae cmm_LBB25_21
        mov rcx, qword[rbp - 128]
        mov r12d, dword[rcx + 4*rdx]
cmm_LBB25_21:
        add eax, r13d
        cmp eax, r12d
        ja cmm_LBB25_22
        inc r15d
        mov ebx, r15d
        mov r12, qword[rbp - 56]
        mov rax, qword[rbp - 64]
        jmp cmm_LBB25_16
cmm_LBB25_22:
        mov eax, r15d
        mov r12, qword[rbp - 56]
        jmp cmm_LBB25_16
cmm_LBB25_24:
        mov rax, qword[rbp - 112]
        mov esi, dword[rbp - 68]
        cmp esi, eax
        mov ecx, eax
        cmovb ecx, esi
        mov qword[rbp - 136], rcx
        cmova eax, esi
        mov qword[rbp - 112], rax
        lea rax, [rbp - 42]
        mov byte[rax + 1], 0
        mov r15d, edx
        mov rax, qword[rbp - 80]
cmm_LBB25_25:
        mov rcx, rax
        add eax, edx
        cmp r15d, eax
        jge cmm_LBB25_27
        cmp r15d, edi
        jge cmm_LBB25_27
        mov ecx, r15d
        sub ecx, edx
        imul ecx, dword[ch]
        lea eax, [rcx + 72]
        add ecx, 38
        cmp dword[bar], 0
        cmovne ecx, eax
        mov qword[rbp - 80], rcx
        xor r14d, r14d
        cmp r15d, edi
        jae cmm_LBB25_33
        mov rax, qword[lines]
        mov ecx, r15d
        mov r14d, dword[rax + 4*rcx]
cmm_LBB25_33:
        mov dword[rbp - 68], r15d
        mov edi, r15d
        call _Z7row_endi
        mov rcx, qword[rbp - 80]
        inc ecx
        mov dword[rbp - 128], ecx
        mov r15d, r14d
        mov eax, eax
        mov qword[rbp - 120], rax
        mov qword[rbp - 96], r15
cmm_LBB25_34:
        cmp r15, qword[rbp - 120]
        jae cmm_LBB25_35
        mov ecx, dword[cw]
        mov eax, r15d
        sub eax, dword[rbp - 96]
        mov dword[rbp - 88], ecx
        imul eax, ecx
        add eax, 5
        mov dword[rbp - 64], eax
        mov r13d, dword[found+8]
        mov r12, qword[found]
        mov ebx, ebx
cmm_LBB25_41:
        cmp rbx, r13
        jae cmm_LBB25_46
        mov r14d, dword[r12 + 4*rbx]
        lea rdi, [query]
        call _ZL10cmm_lengthPKc
        add eax, r14d
        cmp r15, rax
        jb cmm_LBB25_44
        inc rbx
        jmp cmm_LBB25_41
cmm_LBB25_46:
        cmp r15, qword[rbp - 136]
        setae al
        cmp r15, qword[rbp - 112]
        setb cl
        test al, cl
        jne cmm_LBB25_45
        mov r12, qword[rbp - 56]
        mov r14d, dword[rbp - 64]
        jmp cmm_LBB25_52
cmm_LBB25_44:
        cmp r15, qword[rbp - 136]
        setb al
        cmp r15, qword[rbp - 112]
        setae cl
        or cl, al
        jne cmm_LBB25_48
cmm_LBB25_45:
        mov r12, qword[rbp - 56]
        mov r14d, dword[rbp - 64]
        mov ecx, dword[ch]
        mov r8d, dword[r12 + 12]
cmm_LBB25_51:
        mov edi, r14d
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 88]
        call _ZL7DrawBariiiij
cmm_LBB25_52:
        mov rax, qword[textbuf]
        mov al, byte[rax + r15]
        mov byte[rbp - 42], al
        mov edx, dword[style]
        mov ecx, dword[r12 + 4]
        mov edi, r14d
        mov esi, dword[rbp - 128]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        inc r15
        jmp cmm_LBB25_34
cmm_LBB25_48:
        mov eax, ebx
        mov eax, dword[r12 + 4*rax]
        cmp r15, rax
        mov r14d, dword[rbp - 64]
        jae cmm_LBB25_50
        mov r12, qword[rbp - 56]
        jmp cmm_LBB25_52
cmm_LBB25_50:
        mov ecx, dword[ch]
        xor eax, eax
        cmp dword[match_index], ebx
        sete al
        mov r12, qword[rbp - 56]
        mov r8d, dword[r12 + 8*rax + 12]
        jmp cmm_LBB25_51
cmm_LBB25_35:
        mov r14d, dword[caret]
        cmp r14d, dword[rbp - 96]
        mov r15d, dword[rbp - 68]
        jb cmm_LBB25_39
        cmp r14d, dword[rbp - 120]
        ja cmm_LBB25_39
        mov edi, r14d
        call _Z6row_atj
        cmp eax, r15d
        jne cmm_LBB25_39
        sub r14d, dword[rbp - 96]
        imul r14d, dword[cw]
        add r14d, 3
        mov ecx, dword[ch]
        mov r8d, dword[r12 + 16]
        mov edi, r14d
        mov rsi, qword[rbp - 80]
        push 2
        pop rdx
        call _ZL7DrawBariiiij
cmm_LBB25_39:
        inc r15d
        mov edx, dword[first]
        mov eax, dword[visible]
        mov edi, dword[lines+8]
        jmp cmm_LBB25_25
cmm_LBB25_27:
        mov ebx, dword[Form+16]
        lea r14d, [rbx - 20]
        mov eax, dword[rbp - 100]
        test eax, eax
        jle cmm_LBB25_29
        cmp dword[bar], 0
        push 72
        pop rsi
        push 38
        pop rax
        cmove esi, eax
        mov r13d, r14d
        sub r13d, esi
        mov rax, rcx
        imul eax, r13d
        cdq
        idiv edi
        cmp eax, r13d
        mov r15d, r13d
        cmovl r15d, eax
        cmp eax, 10
        push 10
        pop rax
        cmovl r15d, eax
        mov edi, dword[Form+12]
        add edi, -15
        mov r8d, dword[_ZL2sc+20]
        push 15
        pop rdx
        mov ecx, r13d
        call _ZL7DrawBariiiij
        mov edi, dword[Form+12]
        add edi, -15
        movsxd rcx, dword[first]
        sub r13d, r15d
        movsxd rax, r13d
        imul rax, rcx
        mov ecx, dword[rbp - 100]
        cqo
        idiv rcx
        lea ecx, [rax + 72]
        cmp dword[bar], 0
        lea esi, [rax + 38]
        cmovne esi, ecx
        mov r8d, dword[r12 + 8]
        push 15
        pop rdx
        mov ecx, r15d
        call _ZL7DrawBariiiij
cmm_LBB25_29:
        mov edx, dword[Form+12]
        mov r8d, dword[_ZL2sc+20]
        push 20
        pop rcx
        xor edi, edi
        mov esi, r14d
        call _ZL7DrawBariiiij
        add ebx, -18
        mov ecx, dword[_ZL2sc+32]
        lea rax, [cmm_L_str_42]
        lea r8, [cmm_L_str_43]
        cmp byte[details], 0
        cmovne r8, rax
        push 6
        pop rdi
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov r14d, dword[_ZL2sc+32]
        cmp byte[details], 1
        jne cmm_LBB25_53
        mov edi, dword[source_size]
        jmp cmm_LBB25_54
cmm_LBB25_53:
        mov edi, dword[caret]
        call _Z6row_atj
        mov edi, eax
        inc edi
cmm_LBB25_54:
        call _ZL4itoai
        push 58
        pop rdi
        mov esi, ebx
        mov edx, 144
        mov ecx, r14d
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        movsxd rax, dword[real_encoding]
        imul rax, rax, 10
        lea r8, [_ZL8charsets]
        add r8, rax
        mov edi, 130
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_44]
        mov edi, 218
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov r14d, dword[_ZL2sc+32]
        mov edi, dword[found+8]
        call _ZL4itoai
        mov edi, 286
        mov esi, ebx
        mov edx, 144
        mov ecx, r14d
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[_ZL2sc+32]
        mov r8, qword[status]
        mov edi, 356
        mov esi, ebx
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        cmp byte[menu], 1
        jne cmm_LBB25_56
        lea r8, [cmm_L_str_45]
        push 35
        pop rsi
        push 110
        pop rbx
        push 30
        pop rcx
        mov edi, 424
        mov edx, ebx
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_46]
        push 59
        pop rsi
        push 31
        pop rcx
        mov edi, 424
        mov edx, ebx
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_47]
        push 83
        pop rsi
        push 32
        pop rcx
        mov edi, 424
        mov edx, ebx
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_48]
        push 107
        pop rsi
        push 33
        pop rcx
        mov edi, 424
        mov edx, ebx
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_49]
        push 34
        pop rcx
        mov edi, 424
        mov esi, 131
        mov edx, ebx
        call _Z6buttoniiiiPKc
        lea r8, [cmm_L_str_50]
        push 16
        pop rcx
        mov edi, 424
        mov esi, 155
        mov edx, ebx
        call _Z6buttoniiiiPKc
cmm_LBB25_56:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB25_57:
        call _ZL11ExitProcessv
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB26_4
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
cmm_LBB26_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB26_6
        jmp cmm_LBB26_3
cmm_LBB26_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB26_6:
        cmp r11, rdx
        jl cmm_LBB26_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB26_2
cmm_LBB26_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB26_4:
        ret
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
        jne cmm_LBB27_12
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
cmm_LBB27_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB27_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB27_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB27_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB27_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB27_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB27_8
        bt r14d, r15d
        jae cmm_LBB27_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB27_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB27_7
cmm_LBB27_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB27_5
cmm_LBB27_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB27_2
cmm_LBB27_12:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB28_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB28_1
        test edi, edi
        js cmm_LBB28_4
        inc rcx
        jmp cmm_LBB28_5
cmm_LBB28_4:
        mov byte[rcx], 45
cmm_LBB28_5:
        mov rax, rcx
        pop rbp
        ret
_Z14HandleKeyEventv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call cmm_box_event
        mov qword[_ZL7cmm_key], rax
        mov r12, rax
        shr r12, 32
        mov byte[_ZL12key_scancode], r12b
        test r12b, r12b
        jle cmm_LBB29_4
        cmp r12b, 1
        jne cmm_LBB29_5
        cmp byte[menu], 1
        jne cmm_LBB29_7
        mov byte[menu], 0
cmm_LBB29_4:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB29_5:
        mov rbx, rax
        shr rbx, 40
        cmp r12b, 61
        sete cl
        mov eax, dword[bar]
        cmp eax, 2
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB29_8
        and ebx, 3
        xor edi, edi
        cmp ebx, 1
        adc edi, 4
        jmp cmm_LBB29_10
cmm_LBB29_7:
        cmp dword[bar], 0
        push 1
        pop rax
        push 14
        pop rdi
        cmove edi, eax
        jmp cmm_LBB29_10
cmm_LBB29_8:
        test eax, eax
        sete cl
        cmp r12b, 28
        setne dl
        or dl, cl
        jne cmm_LBB29_11
        test bl, 3
        sete cl
        cmp eax, 3
        setne al
        or al, cl
        movzx eax, al
        lea edi, [rax + 8*rax]
        add edi, 4
        jmp cmm_LBB29_10
cmm_LBB29_11:
        movzx r13d, r12b
        test bl, 4
        je cmm_LBB29_23
        cmp r12b, 12
        je cmm_LBB29_31
        cmp r13d, 13
        je cmm_LBB29_32
        cmp r13d, 15
        je cmm_LBB29_51
        cmp r13d, 18
        je cmm_LBB29_47
        cmp r13d, 23
        je cmm_LBB29_49
        cmp r13d, 80
        je cmm_LBB29_31
        cmp r13d, 33
        je cmm_LBB29_50
        cmp r13d, 72
        je cmm_LBB29_32
        cmp r13d, 24
        jne cmm_LBB29_23
        push 2
        jmp cmm_LBB29_22
cmm_LBB29_23:
        test eax, eax
        je cmm_LBB29_25
        test byte[field+56], 2
        jne cmm_LBB29_29
cmm_LBB29_25:
        test bl, 4
        sete al
        cmp r12b, 30
        setne cl
        or cl, al
        jne cmm_LBB29_27
        and dword[anchor], 0
        mov eax, dword[textbuf+8]
        mov dword[caret], eax
        jmp cmm_LBB29_57
cmm_LBB29_27:
        test bl, 4
        sete al
        cmp r12b, 46
        setne cl
        or cl, al
        jne cmm_LBB29_33
        push 12
        jmp cmm_LBB29_22
cmm_LBB29_29:
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov edx, ecx
        and edx, 12
        cmp edx, 4
        setne sil
        mov rdx, qword[field+40]
        test rdx, rdx
        sete dil
        or dil, sil
        cmp dil, 1
        jne cmm_LBB29_37
        mov sil, byte[_ZL12key_scancode]
        jmp cmm_LBB29_74
cmm_LBB29_31:
        push 6
        jmp cmm_LBB29_22
cmm_LBB29_32:
        push 7
        jmp cmm_LBB29_22
cmm_LBB29_33:
        mov r14d, dword[caret]
        mov edi, r14d
        call _Z6row_atj
        mov ecx, dword[lines+8]
        xor edx, edx
        mov esi, eax
        cmp eax, ecx
        jae cmm_LBB29_35
        mov rdx, qword[lines]
        mov edx, dword[rdx + 4*rsi]
cmm_LBB29_35:
        cmp r12b, 75
        setne dil
        test r14d, r14d
        sete r8b
        or r8b, dil
        jne cmm_LBB29_52
        dec r14d
        jmp cmm_LBB29_54
cmm_LBB29_37:
        mov edi, dword[field+56]
        mov r8d, edi
        and r8d, 2050
        mov sil, byte[_ZL12key_scancode]
        cmp r8d, 2
        jne cmm_LBB29_74
        lea r8d, [rsi - 45]
        cmp r8b, 1
        ja cmm_LBB29_62
        test dil, 4
        je cmm_LBB29_4
        mov eax, dword[field+64]
        movzx ecx, word[field+76]
        cmp eax, ecx
        je cmm_LBB29_4
        mov esi, dword[field+60]
        cmp esi, ecx
        jb cmm_LBB29_4
        cmp eax, esi
        ja cmm_LBB29_4
        cmp esi, dword[field+32]
        ja cmm_LBB29_4
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        jne cmm_LBB29_4
        cmp byte[_ZL12key_scancode], 45
        jne cmm_LBB29_4
        mov rax, qword[_ZL7cmm_box+24]
        lea rdi, [field]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        xor edx, edx
        xor ecx, ecx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB29_47:
        lea rax, [cmm_L_str_18]
        mov qword[status], rax
        mov byte[menu], 0
        cmp byte[path], 0
        je cmm_LBB29_75
        mov byte[menu], 1
        jmp cmm_LBB29_4
cmm_LBB29_49:
        lea rax, [cmm_L_str_18]
        mov qword[status], rax
        mov byte[menu], 0
        xor byte[details], 1
        jmp cmm_LBB29_4
cmm_LBB29_50:
        push 3
        jmp cmm_LBB29_22
cmm_LBB29_51:
        push 8
cmm_LBB29_22:
        pop rdi
cmm_LBB29_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6actioni
cmm_LBB29_52:
        cmp r12b, 77
        sete dil
        mov r15d, dword[textbuf+8]
        cmp r14d, r15d
        setb r8b
        and r8b, dil
        cmp r8b, 1
        jne cmm_LBB29_58
        inc r14d
cmm_LBB29_54:
        mov r15d, r14d
cmm_LBB29_55:
        mov dword[caret], r15d
        test bl, 3
        jne cmm_LBB29_57
        mov dword[anchor], r15d
cmm_LBB29_57:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6revealv
cmm_LBB29_58:
        cmp r12b, 79
        je cmm_LBB29_76
        cmp r13d, 71
        jne cmm_LBB29_78
        cmp eax, ecx
        setae al
        mov ecx, ebx
        and ecx, 4
        shr ecx, 2
        xor r15d, r15d
        or cl, al
        jne cmm_LBB29_55
        mov rax, qword[lines]
        mov r15d, dword[rax + 4*rsi]
        jmp cmm_LBB29_55
cmm_LBB29_62:
        cmp sil, 47
        jne cmm_LBB29_74
        lea rdi, [rbp - 56]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB29_4
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB29_4
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r15, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB29_4
        cmp r15, 196605
        ja cmm_LBB29_4
        cmp dword[rbp - 48], 0
        jne cmm_LBB29_4
        lea rdi, [r15 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB29_4
        mov rbx, rax
        mov r14, rax
        add r14, 12
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        mov rsi, r14
        mov rdx, r15
        call cmm_clip_read
        cmp rax, r15
        jne cmm_LBB29_96
        lea eax, [r15 + 12]
        mov dword[rbx], eax
        mov eax, dword[rbp - 48]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rbx + 4], ecx
        jne cmm_LBB29_72
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
cmm_LBB29_72:
        mov byte[rbx + r15 + 12], 0
        mov ecx, dword[rbx]
        mov eax, ecx
        add eax, -12
        je cmm_LBB29_89
        add ecx, -13
        cmp byte[r14 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB29_90
cmm_LBB29_74:
        movzx r8d, cl
        mov r9, qword[_ZL7cmm_box+32]
        movzx ecx, sil
        lea rdi, [field]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov edx, eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp r9
cmm_LBB29_75:
        lea rax, [cmm_L_str_19]
        mov qword[status], rax
        jmp cmm_LBB29_4
cmm_LBB29_76:
        test bl, 4
        jne cmm_LBB29_55
        mov edi, eax
        call _Z7row_endi
        mov r15d, eax
        jmp cmm_LBB29_55
cmm_LBB29_78:
        mov esi, r12d
        and sil, 126
        cmp sil, 80
        je cmm_LBB29_80
        movzx esi, sil
        cmp esi, 72
        jne cmm_LBB29_4
cmm_LBB29_80:
        cmp r12b, 72
        je cmm_LBB29_83
        cmp r13d, 80
        jne cmm_LBB29_85
        push 1
        jmp cmm_LBB29_84
cmm_LBB29_83:
        push -1
cmm_LBB29_84:
        pop rsi
        jmp cmm_LBB29_86
cmm_LBB29_85:
        mov edi, dword[visible]
        mov esi, edi
        neg esi
        cmp r12b, 73
        cmovne esi, edi
cmm_LBB29_86:
        sub r14d, edx
        add esi, eax
        lea edi, [rcx - 1]
        cmp esi, edi
        cmovl edi, esi
        xor r15d, r15d
        test esi, esi
        cmovs edi, r15d
        cmp edi, ecx
        jae cmm_LBB29_88
        mov rax, qword[lines]
        mov ecx, edi
        mov r15d, dword[rax + 4*rcx]
cmm_LBB29_88:
        add r15d, r14d
        mov dword[caret], r15d
        call _Z7row_endi
        cmp r15d, eax
        cmovae r15d, eax
        jmp cmm_LBB29_55
cmm_LBB29_89:
        xor eax, eax
cmm_LBB29_90:
        mov r15d, eax
        test eax, eax
        je cmm_LBB29_94
        mov r13d, dword[rbx + 8]
        cmp r13d, 1
        je cmm_LBB29_94
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB29_96
        mov r12, rax
        mov rdi, r14
        mov rsi, rax
        mov edx, r15d
        mov ecx, r13d
        call cmm_clip_convert
        mov r15, rax
        mov eax, dword[r12 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r12], rdx
        mov qword[rcx + 8*rax], r12
cmm_LBB29_94:
        test r15, r15
        jle cmm_LBB29_96
        lea rdi, [field]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdx, r14
        mov ecx, r15d
        call qword[_ZL7cmm_box+24]
cmm_LBB29_96:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
        jmp cmm_LBB29_4
_Z16HandleMouseEventv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call _ZL13cmm_mouse_getv
        mov eax, dword[_ZL5mouse.3]
        test eax, eax
        je cmm_LBB30_3
        imul eax, eax, 7
        add dword[first], eax
cmm_LBB30_2:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB30_3:
        mov eax, dword[bar]
        test eax, eax
        je cmm_LBB30_5
        test byte[field+57], 1
        jne cmm_LBB30_10
cmm_LBB30_5:
        mov ebx, dword[_ZL5mouse.2]
        test bl, 1
        jne cmm_LBB30_7
        and dword[dragging], 0
        jmp cmm_LBB30_2
cmm_LBB30_7:
        bt ebx, 8
        jb cmm_LBB30_8
        mov ecx, dword[dragging]
cmm_LBB30_14:
        test ecx, ecx
        je cmm_LBB30_2
        cmp ecx, 2
        jne cmm_LBB30_17
        test eax, eax
        push -38
        pop rax
        push -72
        pop rcx
        cmove ecx, eax
        push -58
        pop rax
        push -92
        pop rdx
        cmove edx, eax
        add edx, dword[Form+16]
        add ecx, dword[_ZL5mouse.1]
        cmp ecx, edx
        movsxd rsi, edx
        cmovl edx, ecx
        xor eax, eax
        test ecx, ecx
        cmovns eax, edx
        movsxd rcx, eax
        mov eax, dword[lines+8]
        imul rax, rcx
        cqo
        idiv rsi
        mov rcx, rax
        mov eax, dword[visible]
        push -2
        pop rsi
        cdq
        idiv esi
        add eax, ecx
        mov dword[first], eax
        jmp cmm_LBB30_2
cmm_LBB30_8:
        test eax, eax
        mov byte[menu], 0
        mov ecx, dword[_ZL5mouse.1]
        push 38
        pop rdx
        push 72
        pop rsi
        cmove esi, edx
        cmp ecx, esi
        jge cmm_LBB30_11
        test eax, eax
        je cmm_LBB30_2
cmm_LBB30_10:
        pop rbx
        pop r14
        pop rbp
        jmp _ZL14edit_box_mousem
cmm_LBB30_11:
        mov edx, dword[Form+16]
        add edx, -20
        cmp ecx, edx
        jge cmm_LBB30_2
        and dword[field+56], 0
        mov edx, dword[Form+12]
        add edx, -15
        xor ecx, ecx
        cmp dword[_ZL5mouse.0], edx
        setge cl
        inc ecx
        mov dword[dragging], ecx
        jmp cmm_LBB30_14
cmm_LBB30_17:
        test eax, eax
        push -38
        pop rcx
        push -72
        pop rax
        cmove eax, ecx
        add eax, dword[_ZL5mouse.1]
        cdq
        idiv dword[ch]
        add eax, dword[first]
        mov ecx, dword[lines+8]
        lea edi, [rcx - 1]
        cmp eax, edi
        cmovl edi, eax
        xor esi, esi
        test eax, eax
        cmovs edi, esi
        mov r8d, 0
        cmp edi, ecx
        jae cmm_LBB30_19
        mov rax, qword[lines]
        mov ecx, edi
        mov r8d, dword[rax + 4*rcx]
cmm_LBB30_19:
        mov r9d, dword[_ZL5mouse.0]
        mov ecx, dword[cw]
        push 2
        pop r10
        mov eax, ecx
        cdq
        idiv r10d
        add eax, r9d
        add eax, -5
        cdq
        idiv ecx
        mov r14d, dword[cols]
        cmp eax, r14d
        cmovl r14d, eax
        test eax, eax
        cmovs r14d, esi
        add r14d, r8d
        mov dword[caret], r14d
        call _Z7row_endi
        cmp r14d, eax
        cmovae r14d, eax
        bt ebx, 8
        mov dword[caret], r14d
        jae cmm_LBB30_21
        mov dword[anchor], r14d
cmm_LBB30_21:
        pop rbx
        pop r14
        pop rbp
        jmp _Z6revealv
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB31_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB31_2:
        push rbp
        mov rbp, rsp
        and dword[_ZL5mouse.3], 0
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
_ZL14edit_box_mousem:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [field]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        pop rbp
        jmp rax
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_sc_getv
        call _Z15LoadIniSettingsv
        mov ecx, dword[font_size]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        cmp ecx, 5
        push 5
        pop rdx
        cmovl edx, ecx
        mov dword[font_size], edx
        mov ecx, dword[user_encoding]
        test ecx, ecx
        cmovle ecx, eax
        cmp ecx, 6
        push 6
        pop rdx
        cmovl edx, ecx
        mov dword[user_encoding], edx
        xor ecx, ecx
        cmp dword[curcol_scheme], eax
        setg cl
        mov edx, dword[Form+12]
        cmp edx, 641
        mov esi, 640
        cmovge esi, edx
        mov edx, 800
        cmp esi, edx
        cmovge esi, edx
        mov dword[Form+12], esi
        mov edx, dword[Form+16]
        cmp edx, 251
        mov esi, 250
        cmovge esi, edx
        mov edx, 600
        cmp esi, edx
        cmovge esi, edx
        mov dword[Form+16], esi
        mov edx, dword[Form+4]
        test edx, edx
        cmovle edx, eax
        mov esi, 400
        cmp edx, esi
        cmovge edx, esi
        mov dword[Form+4], edx
        mov edx, dword[Form+8]
        test edx, edx
        cmovg eax, edx
        mov edx, 300
        cmp eax, edx
        cmovge eax, edx
        mov dword[curcol_scheme], ecx
        mov dword[Form+8], eax
        lea rax, [cmm_L_str_18]
        mov qword[status], rax
        mov rdi, rbx
        call _Z8LoadFilePc
        test al, al
        jne cmm_LBB33_2
        lea rdi, [cmm_L_str_18]
        call _Z8LoadFilePc
        test al, al
        je cmm_LBB33_33
cmm_LBB33_2:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB33_3
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB33_7
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB33_7:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r14d, dword[_ZL5mouse.2]
        mov eax, r14d
        and eax, 7
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea rbx, [2*rcx - 1]
cmm_LBB33_8:
        push 15
        pop rdi
        mov esi, 2075
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14b, 7
        je cmm_LBB33_14
        test rax, rax
        jne cmm_LBB33_14
        mov r13d, dword[_ZL5mouse.0]
        mov r12d, dword[_ZL5mouse.1]
        mov r15d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB33_13
        cmp r12d, dword[_ZL5mouse.1]
        jne cmm_LBB33_13
        mov eax, dword[_ZL5mouse.2]
        xor r15d, eax
        and r15d, 7
        and eax, 1792
        or eax, r15d
        je cmm_LBB33_8
cmm_LBB33_13:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB33_19:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        jne cmm_LBB33_20
cmm_LBB33_27:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z16HandleMouseEventv
        jmp cmm_LBB33_32
cmm_LBB33_3:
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
cmm_LBB33_4:
        call _ZL10cmm_sc_getv
        jmp cmm_LBB33_32
cmm_LBB33_20:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB33_21:
        test rcx, rcx
        je cmm_LBB33_27
        lea rsi, [_ZL11cmm_buttons]
        mov edi, eax
        sub edi, dword[rcx + rsi - 20]
        cmp edi, dword[rcx + rsi - 12]
        jae cmm_LBB33_24
        mov edi, edx
        sub edi, dword[rcx + rsi - 16]
        cmp edi, dword[rcx + rsi - 8]
        jb cmm_LBB33_30
cmm_LBB33_24:
        add rcx, -20
        jmp cmm_LBB33_21
cmm_LBB33_14:
        test rax, rax
        js cmm_LBB33_33
        test al, 16
        jne cmm_LBB33_16
        bt eax, 11
        jb cmm_LBB33_4
        test al, 2
        jne cmm_LBB33_19
        test al, 8
        jne cmm_LBB33_26
        test al, 1
        je cmm_LBB33_2
        call _Z14HandleKeyEventv
        jmp cmm_LBB33_32
cmm_LBB33_16:
        push 1
        pop rdi
        jmp cmm_LBB33_31
cmm_LBB33_30:
        movzx edi, word[rcx + rsi - 4]
cmm_LBB33_31:
        call _Z6actioni
cmm_LBB33_32:
        call _Z11draw_windowv
        jmp cmm_LBB33_2
cmm_LBB33_26:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.3], eax
        jmp cmm_LBB33_27
cmm_LBB33_33:
        call _ZL11ExitProcessv
_ZL10cmm_sc_getv:
        push rbp
        mov rbp, rsp
        lea rdx, [_ZL2sc]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB35_11
        lea rdx, [cmm_L_str_51]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB35_16
        mov rbx, rax
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_53]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_54]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB35_15
        lea rcx, [cmm_L_str_55]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_56]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB35_15
        lea rsi, [cmm_L_str_57]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB35_15
        lea rcx, [cmm_L_str_58]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_59]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB35_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB35_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB35_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB35_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB35_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB35_16:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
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
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB37_1
        push -1
        pop rax
cmm_LBB37_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB37_3
        jmp cmm_LBB37_4
cmm_LBB37_1:
        xor eax, eax
cmm_LBB37_4:
        pop rbp
        ret
_ZL10cmm_scalarPKhjRj:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdx]
        lea r9d, [rax + 1]
        mov dword[rdx], r9d
        movzx r8d, byte[rdi + rax]
        test r8b, r8b
        js cmm_LBB38_2
        mov eax, r8d
        jmp cmm_LBB38_13
cmm_LBB38_2:
        lea ecx, [r8 + 11]
        push -1
        pop rax
        cmp cl, -51
        jb cmm_LBB38_13
        cmp r8b, -16
        push 3
        pop r10
        sbb r10d, 0
        cmp r8b, -32
        push 1
        pop rcx
        cmovae ecx, r10d
        sub esi, r9d
        cmp ecx, esi
        ja cmm_LBB38_13
        push 63
        pop rsi
        shr esi, cl
        and esi, r8d
        mov r10d, ecx
cmm_LBB38_5:
        sub r10d, 1
        jb cmm_LBB38_8
        mov r11d, r9d
        cmp byte[rdi + r11], -65
        jg cmm_LBB38_13
        shl esi, 6
        inc r9d
        mov dword[rdx], r9d
        movzx r11d, byte[rdi + r11]
        and r11d, 63
        or esi, r11d
        jmp cmm_LBB38_5
cmm_LBB38_8:
        and r8b, -16
        cmp r8b, -32
        jne cmm_LBB38_10
        cmp esi, 2048
        jl cmm_LBB38_13
cmm_LBB38_10:
        cmp ecx, 3
        jne cmm_LBB38_12
        cmp esi, 65536
        jl cmm_LBB38_13
cmm_LBB38_12:
        mov eax, esi
        and eax, -2048
        cmp eax, 55296
        push -1
        pop rcx
        mov eax, esi
        cmove eax, ecx
        cmp esi, 1114112
        cmovge eax, ecx
cmm_LBB38_13:
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB39_10
        lea rdx, [cmm_L_str_60]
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
        lea rcx, [cmm_L_str_61]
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
        lea rcx, [cmm_L_str_62]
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
        lea rcx, [cmm_L_str_63]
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
        lea rcx, [cmm_L_str_64]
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
        lea rcx, [cmm_L_str_65]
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
        lea rsi, [cmm_L_str_66]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB39_11
        lea rsi, [cmm_L_str_67]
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
cmm_L_str:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_1:
        db 81,117,97,114,107,0
cmm_L_str_2:
        db 70,111,110,116,83,105,122,101,0
cmm_L_str_3:
        db 69,110,99,111,100,105,110,103,0
cmm_L_str_4:
        db 67,111,108,111,114,83,99,104,101,109,101,0
cmm_L_str_5:
        db 87,105,110,88,0
cmm_L_str_6:
        db 87,105,110,89,0
cmm_L_str_7:
        db 87,105,110,87,0
cmm_L_str_8:
        db 87,105,110,72,0
cmm_L_str_9:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
cmm_L_str_10:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,50,32,77,105,66,0
cmm_L_str_11:
        db 82,101,97,100,32,102,97,105,108,101,100,0
cmm_L_str_12:
        db 78,111,116,32,97,32,116,101,120,116,32,102,105,108,101,0
cmm_L_str_13:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_14:
        db 78,111,32,109,97,116,99,104,101,115,0
cmm_L_str_15:
        db 78,111,32,115,101,108,101,99,116,105,111,110,0
cmm_L_str_16:
        db 67,111,112,121,32,102,97,105,108,101,100,0
cmm_L_str_17:
        db 67,111,112,105,101,100,0
cmm_L_str_18:
        db 1 dup 0
cmm_L_str_19:
        db 79,112,101,110,32,97,32,102,105,108,101,32,102,105,114,115,116,0
cmm_L_str_20:
        db 80,97,116,104,32,99,111,112,105,101,100,0
cmm_L_str_21:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
cmm_L_str_22:
        db 47,80,82,79,71,82,65,77,83,47,84,95,69,68,73,84,46,66,73,78,0
cmm_L_str_23:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
cmm_L_str_24:
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
cmm_L_str_25:
        db 47,80,82,79,71,82,65,77,83,47,70,66,50,82,69,65,68,46,66,73,78,0
cmm_L_str_26:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
cmm_L_str_27:
        db 67,97,110,110,111,116,32,108,97,117,110,99,104,0
cmm_L_str_28:
        db 79,112,101,110,0
cmm_L_str_29:
        db 73,110,102,111,0
cmm_L_str_30:
        db 45,0
cmm_L_str_31:
        db 43,0
cmm_L_str_32:
        db 70,105,110,100,0
cmm_L_str_33:
        db 68,97,105,114,121,0
cmm_L_str_34:
        db 67,111,115,109,111,115,0
        align 16
_ZL8charsets:
        db 85,84,70,45,56,0,32,32,32,32,75,79,73,56,45,82,0,32,32,32,67,80,49,50,53,49,0,32,32,32,67,80,49,50,53,50,0,32,32,32,73,83,79,56,56,53,57,45,53,0,67,80,56,54,54,0,32,32,32,32,65,85,84,79,0
cmm_L_str_35:
        db 82,101,111,112,101,110,0
cmm_L_str_36:
        db 67,111,112,121,0
cmm_L_str_37:
        db 70,111,108,100,101,114,0
cmm_L_str_38:
        db 80,97,116,104,0
cmm_L_str_39:
        db 78,101,120,116,0
cmm_L_str_40:
        db 80,114,101,118,0
cmm_L_str_41:
        db 88,0
cmm_L_str_42:
        db 66,121,116,101,115,0
cmm_L_str_43:
        db 76,105,110,101,0
cmm_L_str_44:
        db 77,97,116,99,104,101,115,0
cmm_L_str_45:
        db 84,95,69,100,105,116,0
cmm_L_str_46:
        db 67,69,100,105,116,0
cmm_L_str_47:
        db 87,101,98,86,105,101,119,0
cmm_L_str_48:
        db 70,66,50,82,101,97,100,0
cmm_L_str_49:
        db 72,69,69,68,0
cmm_L_str_50:
        db 67,111,112,121,32,112,97,116,104,0
cmm_L_str_51:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_52:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_53:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_54:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_55:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_56:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_57:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_58:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_59:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
        align 16
_ZZL13ChangeCharsetiimE5pages:
        db 196,179,218,191,192,217,195,180,194,193,197,223,220,219,221,222,176,177,178,63,254,249,251,63,63,63,255,63,248,63,250,63,205,186,213,241,214,201,184,183,187,212,211,200,190,189,188,198,199,204,181,240,182,185,209,210,203,207,208,202,216,215,206,63,238,160,161,230,164,165,228,163,229,168,169,170,171,172,173,174,175,239,224,225,226,227,166,162,236,235,167,232,237,233,231,234,158,128,129,150,132,133,148,131,149,136,137,138,139,140,141,142,143,159,144,145,146,147,134,130,156,155,135,152,157,153,151,154
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,246,247,63,253,63,63,63,240,63,242,63,63,63,63,244,248,63,63,63,63,63,63,250,241,252,243,63,63,63,63,245,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,63,63,63,253,63,63,63,63,63,63,63,63,63,63,63,248,63,63,63,63,63,63,250,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63
        db 63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,255,240,63,63,242,63,63,244,63,63,63,63,63,63,246,63,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,252,241,63,63,243,63,63,245,63,63,63,63,63,63,247,63
        align 16
_ZZL13ChangeCharsetiimE3oem:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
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
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_60:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_61:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_62:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_63:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_64:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_65:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_66:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_67:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
align 16
cmm_initial:
        align 16
        intro = cmm_rw + ($ - cmm_initial)
        db 32,81,117,97,114,107,32,105,115,32,97,32,115,105,109,112,108,101,32,116,101,120,116,32,118,105,101,119,101,114,46,10,84,114,121,32,116,111,32,111,112,101,110,32,115,111,109,101,32,116,101,120,116,32,102,105,108,101,46,10,10,72,111,116,107,101,121,115,58,10,67,116,114,108,43,79,32,45,32,111,112,101,110,32,102,105,108,101,10,67,116,114,108,43,73,32,45,32,115,104,111,119,32,102,105,108,101,32,112,114,111,112,101,114,116,105,101,115,10,67,116,114,108,43,80,108,117,115,32,45,32,98,105,103,103,101,114,32,102,111,110,116,10,67,116,114,108,43,68,111,119,110,32,45,32,115,109,97,108,108,101,114,32,102,111,110,116,10,67,116,114,108,43,84,97,98,32,45,32,115,101,108,101,99,116,32,99,104,97,114,115,101,116,10,67,116,114,108,43,69,32,45,32,114,101,111,112,101,110,32,99,117,114,114,101,110,116,32,102,105,108,101,32,105,110,32,97,110,111,116,104,101,114,32,97,112,112,10,67,116,114,108,43,70,32,45,32,111,112,101,110,32,115,101,97,114,99,104,10,70,51,32,45,32,115,101,97,114,99,104,32,110,101,120,116,0
        align 16
        color_schemes = cmm_rw + ($ - cmm_initial)
        dd 16576730
        dd 1512705
        dd 11709600
        dd 14207655
        dd 16711680
        dd 16696634
        dd 2631971
        dd 14211282
        dd 5592401
        dd 5920586
        dd 16777215
        dd 10321408
        align 8
        ini = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
        align 8
        field = cmm_rw + ($ - cmm_initial)
        dd 390
        dd 75
        dd 43
        dd 16777215
        dd 9744078
        dd 16777215
        dd 7829367
        dd 0
        dd 4095
        db 4 dup 0
        dq input
        dq 0
        dd 0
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
        align 4
Form:
        rb 20
        align 4
font_size:
        dd 0
        align 4
user_encoding:
        dd 0
        align 4
real_encoding:
        dd 0
        align 4
curcol_scheme:
        dd 0
        align 16
path:
        rb 4096
        align 16
input:
        rb 4096
        align 16
query:
        rb 64
        align 8
source:
        dq 0
        align 4
source_size:
        dd 0
        align 8
textbuf:
        rb 16
        align 8
lines:
        rb 16
        align 8
found:
        rb 16
        align 4
first:
        dd 0
        align 4
visible:
        dd 0
        align 4
cols:
        dd 0
        align 4
cw:
        dd 0
        align 4
ch:
        dd 0
        align 4
style:
        dd 0
        align 4
bar:
        dd 0
        align 4
match_index:
        dd 0
        align 4
dragging:
        dd 0
        align 4
caret:
        dd 0
        align 4
anchor:
        dd 0
        align 8
status:
        dq 0
details:
        db 0
menu:
        db 0
        align 4
_ZL2sc:
        rb 40
        align 1
_ZL12key_scancode:
        rb 1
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
        align 4
_ZL5mouse.3:
        rb 4
        align 8
_ZL7cmm_ini:
        rb 80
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
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 4
_ZL9cmm_dirty:
        rb 1
        align 8
_ZL7cmm_box:
        rb 64
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
