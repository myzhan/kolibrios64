; Generated native x86-64 assembly.
editor_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 10519332
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle tese_LBB0_305
        mov qword[doc], rax
        lea rcx, [rax + 3145728]
        mov qword[previous], rcx
        lea rcx, [rax + 6291456]
        mov qword[workspace], rcx
        lea rcx, [rax + 9437184]
        mov qword[packed], rcx
        lea rcx, [rax + 9847184]
        mov qword[plain], rcx
        mov rcx, rax
        add rcx, 10257184
        mov qword[line], rcx
        and dword[rax + 10257184], 0
        call index_lines
        call scan
        lea r13, [output]
        lea rsi, [tese_L_str]
        mov rdi, r13
        call copy
        mov rdi, r13
        call length
        mov dword[path_pos], eax
        lea rax, [tese_L_str_1]
        mov qword[message], rax
        test rbx, rbx
        je tese_LBB0_8
        mov r14b, byte[rbx]
        test r14b, r14b
        je tese_LBB0_8
        mov rdi, rbx
        call length
        cmp eax, 2
        setl cl
        cmp r14b, 34
        setne dl
        or dl, cl
        jne tese_LBB0_6
        mov ecx, eax
        cmp byte[rbx + rcx - 1], 34
        jne tese_LBB0_6
        inc rbx
        add eax, -2
tese_LBB0_6:
        lea ecx, [rax - 1]
        cmp ecx, 4094
        ja tese_LBB0_8
        mov r14d, eax
        lea r15, [candidate]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov byte[r14 + r15], 0
        call open_source
tese_LBB0_8:
        push 8
        pop r15
tese_LBB0_9:
        xor edi, edi
        xor esi, esi
        mov edx, 744
        mov ecx, 452
        mov r8d, 13948116
        call box
        mov edi, r15d
        push 6
        pop rbx
        mov esi, ebx
        mov edx, 180
        mov ecx, 218
        mov r8d, 8421631
        call box
        cmp dword[focus], 0
        mov r8d, 4803024
        mov eax, 255
        cmove r8d, eax
        mov edi, r15d
        mov esi, ebx
        mov edx, 180
        push 20
        pop rcx
        call box
        push 14
        pop rdi
        mov esi, r15d
        mov edx, 16777215
        lea rcx, [tese_L_str_24]
        call draw_text
        mov edx, dword[count]
        mov edi, 146
        mov esi, r15d
        push 3
        pop rcx
        call digits
        xor ebx, ebx
tese_LBB0_10:
        cmp ebx, 11
        mov r8d, 16777215
        mov r9, 4301258804
        je tese_LBB0_20
        movsxd rax, dword[list_top]
        movsxd r14, ebx
        add r14, rax
        cmp r14d, dword[count]
        jge tese_LBB0_20
        imul r12d, ebx, 18
        cmp dword[selected], r14d
        jne tese_LBB0_14
        lea esi, [r12 + 26]
        mov edi, r15d
        mov edx, 180
        push 18
        pop rcx
        mov r8d, 3355568
        call box
        mov r9, 4301258804
        mov r8d, 16777215
tese_LBB0_14:
        add r12d, 27
        lea rax, [book]
        xor ecx, ecx
tese_LBB0_15:
        cmp rcx, 256
        je tese_LBB0_19
        mov edx, dword[rax]
        and edx, r8d
        cmp edx, 8421631
        je tese_LBB0_18
        mov esi, ecx
        shr esi, 4
        add esi, r12d
        imul esi, esi, 744
        mov edi, ecx
        and edi, 15
        add edi, esi
        mov dword[r9 + 4*rdi], edx
tese_LBB0_18:
        inc rcx
        add rax, 4
        jmp tese_LBB0_15
tese_LBB0_19:
        shl r14, 10
        lea rax, [files]
        add r14, rax
        mov rdi, r14
        call length
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        cmp eax, 18
        push 18
        pop rcx
        cmovge eax, ecx
        push 34
        pop rdi
        mov esi, r12d
        mov rdx, r14
        mov ecx, eax
        mov r8d, 16777215
        call slice
        inc ebx
        jmp tese_LBB0_10
tese_LBB0_20:
        mov edi, r15d
        mov esi, 230
        push 87
        pop rbx
        mov edx, ebx
        lea rcx, [tese_L_str_25]
        xor r8d, r8d
        call button
        push 101
        pop rdi
        mov esi, 230
        mov edx, ebx
        lea rcx, [tese_L_str_26]
        push 1
        pop r8
        call button
        mov edi, r15d
        mov esi, 260
        mov edx, 180
        lea rcx, [tese_L_str_27]
        xor r8d, r8d
        call button
        push 10
        pop rbx
        mov edi, ebx
        mov esi, 299
        mov edx, 1184274
        lea rcx, [tese_L_str_28]
        call draw_text
        mov edi, ebx
        mov esi, 319
        mov edx, 1184274
        lea rcx, [tese_L_str_29]
        call draw_text
        mov edi, ebx
        mov esi, 339
        mov edx, 1184274
        lea rcx, [tese_L_str_30]
        call draw_text
        cmp dword[focus], 3
        mov r8d, 10066329
        mov eax, 33988
        cmove r8d, eax
        mov edi, r15d
        mov esi, 360
        mov edx, 180
        push 22
        pop rcx
        call box
        push 9
        pop rdi
        mov esi, 361
        mov edx, 178
        push 20
        pop rcx
        mov r8d, 16777215
        call box
        push 12
        pop rdi
        mov esi, 363
        mov edx, 1184274
        lea rcx, [query]
        call draw_text
        cmp dword[focus], 3
        jne tese_LBB0_22
        lea rdi, [query]
        call length
        lea edi, [8*rax + 12]
        mov esi, 363
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 1184274
        call box
tese_LBB0_22:
        mov edi, r15d
        mov esi, 392
        mov edx, 180
        lea rcx, [tese_L_str_31]
        xor r8d, r8d
        call button
        mov edi, 198
        push 9
        pop r14
        mov esi, r14d
        mov edx, 1184274
        lea rcx, [tese_L_str_32]
        call draw_text
        mov edi, 198
        push 35
        pop r15
        mov esi, r15d
        mov edx, 1184274
        lea rcx, [tese_L_str_33]
        call draw_text
        mov edi, 256
        push 6
        pop rsi
        mov edx, 480
        push 22
        pop rbx
        mov ecx, ebx
        mov r8d, 16777215
        call box
        cmp dword[focus], 1
        mov r8d, 10066329
        mov eax, 33988
        cmove r8d, eax
        mov edi, 256
        push 32
        pop rsi
        mov edx, 480
        mov ecx, ebx
        call box
        mov edi, 257
        push 33
        pop rsi
        mov edx, 478
        push 20
        pop rcx
        mov r8d, 16777215
        call box
        lea rbx, [input]
        mov rdi, rbx
        call length
        lea ecx, [rax - 58]
        or eax, ecx
        mov eax, 0
        cmovs ecx, eax
        add rcx, rbx
        mov edi, 261
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        mov rdi, r13
        call length
        mov r14d, eax
        mov eax, dword[path_first]
        mov ebx, dword[path_pos]
        cmp eax, ebx
        setle cl
        cmovge eax, ebx
        mov edx, ebx
        sub edx, eax
        add ebx, -57
        cmp edx, 58
        setl dl
        cmovl ebx, eax
        test cl, dl
        jne tese_LBB0_24
        mov dword[path_first], ebx
tese_LBB0_24:
        cmp dword[focus], 1
        mov r8d, 1184274
        jne tese_LBB0_27
        cmp dword[path_selected], 0
        je tese_LBB0_27
        mov edi, 260
        mov esi, r15d
        mov edx, 468
        push 16
        pop rcx
        mov r8d, 33988
        call box
        mov r8d, 16777215
tese_LBB0_27:
        movsxd rdx, ebx
        add rdx, r13
        sub r14d, ebx
        test r14d, r14d
        mov eax, 0
        cmovle r14d, eax
        cmp r14d, 58
        push 58
        pop rax
        cmovge r14d, eax
        mov edi, 261
        mov esi, r15d
        mov ecx, r14d
        call slice
        cmp dword[focus], 1
        jne tese_LBB0_30
        cmp dword[path_selected], 0
        jne tese_LBB0_30
        mov eax, dword[path_pos]
        sub eax, dword[path_first]
        lea edi, [8*rax + 261]
        mov esi, r15d
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 1184274
        call box
tese_LBB0_30:
        mov edi, 194
        push 60
        pop rsi
        mov edx, 542
        mov ecx, 366
        mov r8d, 33988
        call box
        mov edi, 201
        push 62
        pop rbx
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [tese_L_str_34]
        call draw_text
        mov edx, dword[row]
        inc edx
        mov edi, 236
        mov esi, ebx
        push 5
        pop r14
        mov ecx, r14d
        call digits
        mov edx, dword[doc+12]
        mov rax, qword[line]
        movsxd rcx, dword[row]
        sub edx, dword[rax + 4*rcx]
        inc edx
        mov edi, 334
        mov esi, ebx
        push 7
        pop rcx
        call digits
        mov edx, dword[rows]
        mov edi, 446
        mov esi, ebx
        mov ecx, r14d
        call digits
        cmp dword[doc+20], 0
        je tese_LBB0_32
        mov edi, 645
        mov esi, ebx
        mov edx, 16776960
        lea rcx, [tese_L_str_35]
        call draw_text
tese_LBB0_32:
        mov edi, 244
        push 80
        pop r13
        mov esi, r13d
        mov edx, 480
        mov ecx, 336
        xor r8d, r8d
        call box
        mov eax, dword[doc+12]
        mov ecx, dword[doc+16]
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        mov dword[rbp - 72], edx
        cmovg ecx, eax
        mov dword[rbp - 44], ecx
        xor ebx, ebx
tese_LBB0_33:
        mov r15d, dword[rows]
        cmp ebx, 21
        je tese_LBB0_53
        mov r14d, dword[top]
        lea rdx, [rbx + r14]
        cmp edx, r15d
        jge tese_LBB0_53
        movsxd rax, r14d
        mov rcx, qword[line]
        mov qword[rbp - 64], rbx
        add rax, rbx
        mov r12d, dword[rcx + 4*rax + 4]
        movsxd rbx, dword[rcx + 4*rax]
        movsxd r15, dword[left]
        mov qword[rbp - 56], rdx
        cmp edx, dword[row]
        jne tese_LBB0_37
        mov edi, 194
        mov esi, r13d
        push 50
        pop rdx
        push 16
        pop rcx
        mov r8d, 21893
        call box
tese_LBB0_37:
        add r15, rbx
        mov rbx, qword[rbp - 64]
        lea edx, [rbx + r14]
        inc edx
        mov edi, 200
        mov esi, r13d
        push 5
        pop rcx
        call digits
        cmp r12d, r15d
        jle tese_LBB0_52
        mov eax, dword[rbp - 72]
        sub eax, r15d
        xor ecx, ecx
        test eax, eax
        jg tese_LBB0_40
        xor eax, eax
tese_LBB0_40:
        cmp eax, 60
        jl tese_LBB0_42
        push 60
        pop rax
tese_LBB0_42:
        mov edx, r15d
        not edx
        add r12d, edx
        push 60
        pop rdx
        cmp r12d, edx
        jl tese_LBB0_44
        push 60
        pop r12
tese_LBB0_44:
        mov esi, dword[rbp - 44]
        sub esi, r15d
        cmp esi, r12d
        mov edx, r12d
        cmovl edx, esi
        or esi, r12d
        cmovs edx, ecx
        sub edx, eax
        jbe tese_LBB0_46
        lea edi, [8*rax + 244]
        shl edx, 3
        mov esi, r13d
        push 16
        pop rcx
        mov r8d, 3626636
        call box
tese_LBB0_46:
        mov rdx, r15
        add rdx, qword[doc]
        test r12d, r12d
        jg tese_LBB0_48
        xor r12d, r12d
tese_LBB0_48:
        mov edi, 244
        mov esi, r13d
        mov ecx, r12d
        mov r8d, 65535
        call slice
        mov rax, qword[rbp - 56]
        cmp eax, dword[row]
        jne tese_LBB0_52
        cmp dword[focus], 2
        jne tese_LBB0_52
        mov eax, dword[doc+12]
        sub eax, r15d
        cmp eax, 59
        ja tese_LBB0_52
        lea edi, [8*rax + 244]
        mov esi, r13d
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 16776960
        call box
tese_LBB0_52:
        add r13d, 16
        inc rbx
        jmp tese_LBB0_33
tese_LBB0_53:
        cmp r15d, 22
        push 21
        pop rax
        cmovl r15d, eax
        mov eax, 65557
        cmp r15d, eax
        cmovge r15d, eax
        call widest
        mov r14d, eax
        add r15d, -21
        je tese_LBB0_55
        mov ecx, dword[top]
        cmp ecx, r15d
        mov eax, r15d
        cmovl eax, ecx
        imul eax, eax, 316
        or ecx, r15d
        mov ecx, 0
        cmovs eax, ecx
        xor edx, edx
        div r15d
        mov esi, eax
        add esi, 80
        push 20
        pop rcx
        jmp tese_LBB0_56
tese_LBB0_55:
        mov ecx, 336
        push 80
        pop rsi
tese_LBB0_56:
        push 8
        pop r15
        lea rbx, [extension_text]
        mov edi, 725
        push 10
        pop rdx
        mov r8d, 16777215
        call box
        test r14d, r14d
        lea r13, [output]
        je tese_LBB0_58
        mov ecx, dword[left]
        cmp ecx, r14d
        mov eax, r14d
        cmovl eax, ecx
        imul eax, eax, 448
        test ecx, ecx
        mov ecx, 0
        cmovs eax, ecx
        xor edx, edx
        div r14d
        mov edi, eax
        add edi, 244
        push 32
        pop rdx
        jmp tese_LBB0_59
tese_LBB0_58:
        mov edi, 244
        mov edx, 480
tese_LBB0_59:
        mov esi, 417
        mov ecx, r15d
        mov r8d, 16777215
        call box
        cmp dword[mapping], 0
        je tese_LBB0_65
        push 92
        pop rdi
        push 100
        pop rsi
        mov edx, 560
        mov ecx, 224
        mov r8d, 1184274
        call box
        push 94
        pop r14
        mov edi, r14d
        push 102
        pop r12
        mov esi, r12d
        mov edx, 556
        mov ecx, 220
        mov r8d, 13948116
        call box
        mov edi, r14d
        mov esi, r12d
        mov edx, 556
        push 26
        pop rcx
        mov r8d, 33988
        call box
        push 108
        pop r14
        mov edi, r14d
        push 107
        pop rsi
        mov edx, 16777215
        lea rcx, [tese_L_str_36]
        call draw_text
        mov edi, r14d
        mov esi, 140
        mov edx, 1184274
        lea rcx, [tese_L_str_37]
        call draw_text
        lea r12, [map_name]
        mov rdi, r12
        call length
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        cmp eax, 65
        push 65
        pop rcx
        cmovge eax, ecx
        mov edi, r14d
        mov esi, 160
        mov rdx, r12
        mov ecx, eax
        mov r8d, 1184274
        call slice
        cmp dword[mapping], 1
        jne tese_LBB0_62
        mov edi, r14d
        mov esi, 191
        mov edx, 1184274
        lea rcx, [tese_L_str_38]
        call draw_text
        mov edi, r14d
        mov esi, 213
        mov edx, 274
        push 22
        pop rcx
        mov r8d, 16777215
        call box
        push 113
        pop rdi
        mov esi, 216
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        mov rdi, rbx
        call length
        lea edi, [8*rax + 113]
        mov esi, 216
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 1184274
        call box
        jmp tese_LBB0_64
tese_LBB0_62:
        mov edi, r14d
        mov esi, 191
        mov edx, 1184274
        lea rcx, [map_details]
        call draw_text
        cmp byte[old_name], 0
        lea rcx, [tese_L_str_39]
        lea rax, [tese_L_str_40]
        cmove rcx, rax
        mov edi, r14d
        mov esi, 215
        mov edx, 1184274
        call draw_text
        cmp byte[old_name], 0
        je tese_LBB0_64
        lea r12, [old_name]
        mov rdi, r12
        call length
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        cmp eax, 65
        push 65
        pop rcx
        cmovge eax, ecx
        mov edi, r14d
        mov esi, 235
        mov rdx, r12
        mov ecx, eax
        mov r8d, 1184274
        call slice
tese_LBB0_64:
        mov eax, dword[mapping]
        cmp eax, 1
        lea rcx, [tese_L_str_42]
        lea rdx, [tese_L_str_41]
        cmove rcx, rdx
        xor r8d, r8d
        cmp eax, 2
        sete r8b
        mov edi, r14d
        mov esi, 279
        mov edx, 180
        call button
        mov edi, 456
        mov esi, 279
        mov edx, 180
        lea rcx, [tese_L_str_43]
        xor r8d, r8d
        call button
tese_LBB0_65:
        mov rcx, qword[message]
        push 10
        pop rdi
        mov esi, 431
        mov edx, 1184274
        call draw_text
        mov edi, 744
        mov esi, 452
        call present
        mov esi, 2075
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js tese_LBB0_305
        mov r14, rax
        test r14b, 16
        je tese_LBB0_70
        cmp dword[mapping], 0
        je tese_LBB0_69
        xor edi, edi
        call map_action
        jmp tese_LBB0_70
tese_LBB0_69:
        call close_editor
        test eax, eax
        jne tese_LBB0_305
tese_LBB0_70:
        test r14b, 1
        je tese_LBB0_76
        call syntax_key
        test ax, ax
        js tese_LBB0_76
        mov r12d, eax
        shr r12d, 8
        movzx r10d, r12w
        movzx r9d, al
        mov edx, dword[mapping]
        test edx, edx
        je tese_LBB0_87
        cmp r12w, 28
        je tese_LBB0_75
        movzx ecx, r12w
        cmp ecx, 1
        jne tese_LBB0_93
tese_LBB0_75:
        xor edi, edi
        cmp r10d, 28
        sete dil
        call map_action
tese_LBB0_76:
        test r14b, 2
        je tese_LBB0_79
        call click_event
        test eax, eax
        js tese_LBB0_79
        cmp dword[confirm], 0
        je tese_LBB0_83
tese_LBB0_79:
        test r14b, 8
        je tese_LBB0_9
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[mapping]
        or ecx, dword[confirm]
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne tese_LBB0_9
        xor ecx, ecx
        test rax, rax
        setle cl
        lea edi, [2*rcx - 1]
        cmp dword[focus], 0
        je tese_LBB0_92
        lea eax, [rdi + 2*rdi]
        add eax, dword[top]
        mov ecx, dword[rows]
        add ecx, -21
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov dword[top], edx
        jmp tese_LBB0_9
tese_LBB0_83:
        movzx ebx, ax
        mov ecx, eax
        shr ecx, 16
        cmp dword[mapping], 0
        je tese_LBB0_96
        add ecx, -279
        cmp ecx, 23
        ja tese_LBB0_79
        lea eax, [rbx - 108]
        cmp eax, 179
        ja tese_LBB0_110
        push 1
        pop rdi
        jmp tese_LBB0_112
tese_LBB0_87:
        mov ecx, dword[confirm]
        movzx esi, r12w
        test ecx, ecx
        je tese_LBB0_100
        cmp r12w, 28
        je tese_LBB0_107
        cmp esi, 1
        jne tese_LBB0_76
        and dword[confirm], 0
        lea rax, [tese_L_str_71]
tese_LBB0_91:
        mov qword[message], rax
        jmp tese_LBB0_76
tese_LBB0_92:
        add edi, dword[selected]
        call move_list
        jmp tese_LBB0_9
tese_LBB0_93:
        cmp edx, 1
        jne tese_LBB0_76
        mov dword[rbp - 64], eax
        mov qword[rbp - 56], r9
        mov rdi, rbx
        mov r12, r10
        call length
        cmp r12d, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        movsxd rcx, eax
        cmp dl, 1
        jne tese_LBB0_113
        mov byte[rcx + rbx - 1], 0
        jmp tese_LBB0_76
tese_LBB0_96:
        and dword[path_selected], 0
        lea edx, [rbx - 8]
        cmp edx, 179
        ja tese_LBB0_105
        lea eax, [rcx - 26]
        cmp eax, 197
        ja tese_LBB0_115
        movzx eax, al
        mov cl, 18
        div cl
        movzx edi, al
        add edi, dword[list_top]
        cmp edi, dword[count]
        jge tese_LBB0_79
        call move_list
        and dword[focus], 0
        jmp tese_LBB0_79
tese_LBB0_100:
        cmp r12w, 60
        je tese_LBB0_127
        mov ebx, eax
        shr ebx, 24
        cmp esi, 15
        je tese_LBB0_123
        cmp esi, 1
        jne tese_LBB0_126
        mov eax, dword[focus]
        and eax, -3
        cmp eax, 1
        jne tese_LBB0_136
tese_LBB0_104:
        mov dword[focus], 2
        and dword[path_selected], 0
        jmp tese_LBB0_76
tese_LBB0_105:
        lea edx, [rbx - 256]
        cmp edx, 480
        setb dl
        lea esi, [rcx - 32]
        cmp esi, 22
        setb sil
        and sil, dl
        cmp sil, 1
        jne tese_LBB0_118
        mov dword[focus], 1
        add eax, -257
        cwd
        mov cx, 8
        idiv cx
        movzx ebx, ax
        add ebx, dword[path_first]
        mov rdi, r13
        call length
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        or ebx, eax
        mov eax, 0
        cmovs ecx, eax
        mov dword[path_pos], ecx
        jmp tese_LBB0_79
tese_LBB0_107:
        cmp ecx, 1
        je tese_LBB0_121
        cmp ecx, 4
        je tese_LBB0_305
        xor edi, edi
        cmp ecx, 3
        sete dil
        call write_source
        jmp tese_LBB0_122
tese_LBB0_110:
        add ebx, -456
        cmp ebx, 179
        ja tese_LBB0_79
        xor edi, edi
tese_LBB0_112:
        call map_action
        jmp tese_LBB0_79
tese_LBB0_113:
        cmp r12d, 339
        jne tese_LBB0_129
        mov byte[extension_text], 0
        jmp tese_LBB0_76
tese_LBB0_115:
        lea eax, [rcx - 230]
        cmp eax, 23
        ja tese_LBB0_132
        cmp ebx, 94
        ja tese_LBB0_140
        call load_selected
        jmp tese_LBB0_79
tese_LBB0_118:
        lea eax, [rbx - 194]
        cmp eax, 542
        setb al
        lea edi, [rcx - 80]
        cmp edi, 336
        setb dl
        and dl, al
        cmp dl, 1
        jne tese_LBB0_134
        mov dword[focus], 2
        cmp ebx, 724
        jb tese_LBB0_143
        mov eax, dword[rows]
        cmp eax, 22
        push 21
        pop rcx
        cmovl eax, ecx
        mov ecx, 65557
        cmp eax, ecx
        cmovge eax, ecx
        add eax, -21
        imul eax, edi
        xor edx, edx
        mov ecx, 335
        div ecx
        mov dword[top], eax
        jmp tese_LBB0_79
tese_LBB0_121:
        call load_selected
tese_LBB0_122:
        and dword[confirm], 0
        jmp tese_LBB0_76
tese_LBB0_123:
        mov eax, dword[focus]
        push 2
        pop rdx
        cmp eax, 3
        je tese_LBB0_125
        and ebx, 3
        cmp ebx, 1
        sbb eax, 0
        add eax, 2
        xor edx, edx
        push 3
        pop rcx
        div ecx
tese_LBB0_125:
        mov dword[focus], edx
        xor eax, eax
        cmp edx, 1
        sete al
        mov dword[path_selected], eax
        jmp tese_LBB0_76
tese_LBB0_126:
        test bl, 4
        sete dl
        cmp r10d, 31
        setne cl
        or cl, dl
        jne tese_LBB0_137
tese_LBB0_127:
        xor edi, edi
tese_LBB0_128:
        call write_source
        jmp tese_LBB0_76
tese_LBB0_129:
        cmp eax, 30
        mov rdi, qword[rbp - 56]
        mov r8d, dword[rbp - 64]
        jg tese_LBB0_76
        lea edx, [rdi - 48]
        lea eax, [rdi - 65]
        cmp edx, 9
        ja tese_LBB0_146
        add edi, 32
        mov edx, edi
        jmp tese_LBB0_156
tese_LBB0_132:
        lea eax, [rcx - 260]
        cmp eax, 23
        ja tese_LBB0_144
        push 1
        pop rdi
        jmp tese_LBB0_142
tese_LBB0_134:
        add ebx, -244
        cmp ebx, 480
        setb al
        add ecx, -416
        cmp ecx, 10
        setb cl
        and cl, al
        cmp cl, 1
        jne tese_LBB0_79
        mov dword[focus], 2
        call widest
        imul eax, ebx
        xor edx, edx
        mov ecx, 479
        div ecx
        mov dword[left], eax
        jmp tese_LBB0_79
tese_LBB0_136:
        call close_editor
        test eax, eax
        je tese_LBB0_76
        jmp tese_LBB0_305
tese_LBB0_137:
        cmp r12w, 62
        je tese_LBB0_151
        cmp esi, 67
        jne tese_LBB0_150
        push 1
        pop rdi
        jmp tese_LBB0_128
tese_LBB0_140:
        cmp ebx, 101
        jb tese_LBB0_79
        xor edi, edi
tese_LBB0_142:
        call write_source
        jmp tese_LBB0_79
tese_LBB0_143:
        lea esi, [rbx - 244]
        shr esi, 3
        add esi, dword[left]
        cmp ebx, 244
        mov eax, 0
        cmovb esi, eax
        shr edi, 4
        add edi, dword[top]
        call position_at
        mov dword[doc+16], eax
        mov dword[doc+12], eax
        call reveal
        jmp tese_LBB0_79
tese_LBB0_144:
        lea eax, [rcx - 360]
        cmp eax, 21
        ja tese_LBB0_152
        mov dword[focus], 3
        jmp tese_LBB0_79
tese_LBB0_146:
        lea edx, [rdi + 32]
        cmp eax, 26
        mov esi, edi
        cmovb esi, edx
        cmp esi, 97
        jb tese_LBB0_154
        cmp esi, 123
        setb sil
        cmp edi, 95
        sete dil
        or dil, sil
        jne tese_LBB0_156
        cmp r8b, 45
        je tese_LBB0_156
        movzx esi, r8b
        cmp esi, 43
        jne tese_LBB0_76
        jmp tese_LBB0_156
tese_LBB0_150:
        test bl, 4
        sete dl
        cmp r10d, 24
        setne cl
        or cl, dl
        jne tese_LBB0_157
tese_LBB0_151:
        call load_selected
        jmp tese_LBB0_76
tese_LBB0_152:
        add ecx, -392
        cmp ecx, 23
        ja tese_LBB0_79
        call start_map
        jmp tese_LBB0_79
tese_LBB0_154:
        movzx esi, r8b
        add esi, -43
        cmp esi, 52
        ja tese_LBB0_76
        mov rdi, 4503599627370501
        bt rdi, rsi
        jae tese_LBB0_76
tese_LBB0_156:
        cmp eax, 26
        cmovb r8d, edx
        mov byte[rcx + rbx], r8b
        mov byte[rcx + rbx + 1], 0
        jmp tese_LBB0_76
tese_LBB0_157:
        cmp r12w, 64
        je tese_LBB0_160
        cmp esi, 63
        jne tese_LBB0_161
        call scan
        and dword[focus], 0
        lea rax, [tese_L_str_72]
        jmp tese_LBB0_91
tese_LBB0_160:
        call start_map
        jmp tese_LBB0_76
tese_LBB0_161:
        test bl, 4
        sete dl
        cmp r10d, 33
        setne cl
        or cl, dl
        jne tese_LBB0_163
        mov byte[query], 0
        mov dword[focus], 3
        jmp tese_LBB0_76
tese_LBB0_163:
        cmp r10d, 61
        jne tese_LBB0_165
tese_LBB0_164:
        call find_next
        jmp tese_LBB0_76
tese_LBB0_165:
        mov ecx, dword[focus]
        cmp ecx, 3
        je tese_LBB0_176
        cmp ecx, 1
        je tese_LBB0_179
        test ecx, ecx
        jne tese_LBB0_184
        cmp r12w, 337
        je tese_LBB0_206
        mov r12, r9
        cmp esi, 327
        je tese_LBB0_207
        cmp esi, 328
        je tese_LBB0_208
        cmp esi, 329
        je tese_LBB0_209
        cmp esi, 335
        je tese_LBB0_210
        cmp esi, 336
        je tese_LBB0_212
        cmp esi, 28
        jne tese_LBB0_214
        call load_selected
        jmp tese_LBB0_214
tese_LBB0_176:
        mov dword[rbp - 64], eax
        mov rbx, r9
        lea rdi, [query]
        mov r12, r10
        call length
        mov rcx, r12
        cmp ecx, 28
        je tese_LBB0_164
        cmp ecx, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        movsxd rcx, eax
        cmp dl, 1
        jne tese_LBB0_199
        lea rax, [query]
        mov byte[rcx + rax - 1], 0
        jmp tese_LBB0_76
tese_LBB0_179:
        cmp r10d, 28
        je tese_LBB0_104
        mov dword[rbp - 44], esi
        mov dword[rbp - 64], eax
        mov qword[rbp - 56], r9
        mov dword[rbp - 76], ebx
        and ebx, 4
        shr ebx, 2
        mov rdi, r13
        mov qword[rbp - 72], r10
        call length
        cmp dword[rbp - 72], 30
        sete cl
        push 1
        pop rdx
        test cl, bl
        jne tese_LBB0_236
        cmp r12w, 335
        je tese_LBB0_219
        cmp dword[rbp - 44], 327
        jne tese_LBB0_220
        and dword[path_pos], 0
        jmp tese_LBB0_234
tese_LBB0_184:
        mov dword[rbp - 44], esi
        mov ecx, dword[doc+12]
        mov edx, dword[doc+16]
        cmp ecx, edx
        mov r11d, edx
        cmovl r11d, ecx
        mov eax, edx
        cmovg eax, ecx
        mov dword[rbp - 64], eax
        mov r8, qword[line]
        movsxd rdi, dword[row]
        mov eax, dword[r8 + 4*rdi]
        mov esi, ecx
        sub esi, eax
        test bl, 4
        jne tese_LBB0_196
        cmp r12w, 14
        je tese_LBB0_195
        mov dword[rbp - 56], r11d
        mov r11d, dword[rbp - 44]
        cmp r11d, 327
        je tese_LBB0_260
        cmp r11d, 328
        je tese_LBB0_251
        cmp r11d, 329
        je tese_LBB0_252
        cmp r11d, 331
        je tese_LBB0_253
        cmp r11d, 333
        je tese_LBB0_255
        cmp r11d, 335
        je tese_LBB0_227
        cmp dword[rbp - 44], 336
        je tese_LBB0_257
        cmp dword[rbp - 44], 337
        je tese_LBB0_258
        cmp dword[rbp - 44], 339
        lea r13, [output]
        mov r11d, dword[rbp - 56]
        jne tese_LBB0_228
tese_LBB0_195:
        mov eax, r10d
        xor eax, 339
        xor r10d, 14
        xor ecx, edx
        test r11d, r11d
        setne dl
        or ecx, r10d
        sete cl
        and cl, dl
        movzx ecx, cl
        sub r11d, ecx
        mov ecx, r11d
        mov edx, dword[rbp - 64]
        xor ecx, edx
        or ecx, eax
        sete al
        cmp edx, dword[doc+8]
        setl cl
        and cl, al
        movzx esi, cl
        add esi, edx
        mov edi, r11d
        xor edx, edx
        xor ecx, ecx
        jmp tese_LBB0_303
tese_LBB0_196:
        cmp r10d, 30
        jne tese_LBB0_201
        and dword[doc+16], 0
        mov eax, dword[doc+8]
        mov dword[doc+12], eax
tese_LBB0_198:
        call reveal
        jmp tese_LBB0_76
tese_LBB0_199:
        add ebx, -32
        cmp ebx, 95
        setb dl
        cmp eax, 20
        setl al
        and al, dl
        cmp al, 1
        mov edx, dword[rbp - 64]
        jne tese_LBB0_76
        lea rax, [query]
        mov byte[rcx + rax], dl
        mov byte[rcx + rax + 1], 0
        jmp tese_LBB0_76
tese_LBB0_201:
        mov dword[rbp - 56], r11d
        cmp r12w, 44
        je tese_LBB0_203
        cmp dword[rbp - 44], 21
        jne tese_LBB0_222
tese_LBB0_203:
        cmp byte[undo_ready], 1
        lea r13, [output]
        jne tese_LBB0_76
        xor ecx, ecx
        cmp r10d, 21
        sete cl
        mov eax, dword[redo]
        cmp eax, ecx
        jne tese_LBB0_76
        mov rcx, qword[doc+16]
        mov qword[rbp - 96], rcx
        movups xmm0, dqword[doc]
        movaps dqword[rbp - 112], xmm0
        movups xmm1, dqword[previous]
        movups dqword[doc], xmm1
        mov rdx, qword[previous+16]
        mov qword[doc+16], rdx
        movups dqword[previous], xmm0
        mov qword[previous+16], rcx
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[redo], ecx
        lea rax, [tese_L_str_94]
        lea rcx, [tese_L_str_93]
        cmove rax, rcx
        mov qword[message], rax
        call index_lines
        jmp tese_LBB0_198
tese_LBB0_206:
        mov r12, r9
        mov edi, dword[selected]
        add edi, 11
        jmp tese_LBB0_213
tese_LBB0_207:
        xor edi, edi
        jmp tese_LBB0_213
tese_LBB0_208:
        mov edi, dword[selected]
        jmp tese_LBB0_211
tese_LBB0_209:
        mov edi, dword[selected]
        add edi, -11
        jmp tese_LBB0_213
tese_LBB0_210:
        mov edi, dword[count]
tese_LBB0_211:
        dec edi
        jmp tese_LBB0_213
tese_LBB0_212:
        mov edi, dword[selected]
        inc edi
tese_LBB0_213:
        call move_list
tese_LBB0_214:
        test bl, 4
        sete al
        lea ecx, [r12 - 32]
        cmp ecx, 95
        setb cl
        and cl, al
        cmp cl, 1
        jne tese_LBB0_76
        mov esi, dword[count]
        mov ecx, dword[selected]
        lea eax, [r12 - 65]
        lea edi, [r12 + 32]
        cmp eax, 26
        cmovae edi, r12d
        test esi, esi
        mov r8d, 0
        cmovg r8d, esi
        inc ecx
tese_LBB0_216:
        sub r8d, 1
        jb tese_LBB0_76
        mov eax, ecx
        cdq
        idiv esi
        movsxd rax, edx
        shl rax, 10
        lea r9, [files]
        movsx eax, byte[rax + r9]
        lea r9d, [rax - 65]
        lea r10d, [rax + 32]
        cmp r9d, 26
        cmovae r10d, eax
        inc ecx
        cmp r10d, edi
        jne tese_LBB0_216
        mov edi, edx
        call move_list
        jmp tese_LBB0_76
tese_LBB0_219:
        mov dword[path_pos], eax
        jmp tese_LBB0_234
tese_LBB0_220:
        cmp dword[rbp - 72], 331
        sete dl
        mov ecx, dword[path_pos]
        test ecx, ecx
        setg sil
        and sil, dl
        cmp sil, 1
        jne tese_LBB0_231
        dec ecx
        jmp tese_LBB0_233
tese_LBB0_222:
        mov qword[rbp - 72], r10
        lea eax, [r10 - 45]
        cmp eax, 1
        ja tese_LBB0_237
        mov eax, dword[rbp - 64]
        mov ecx, eax
        sub ecx, dword[rbp - 56]
        lea r13, [output]
        jle tese_LBB0_76
        movsxd rdx, dword[rbp - 56]
        add rdx, qword[doc]
        push 13
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        mov rcx, qword[rbp - 72]
        test rax, rax
        js tese_LBB0_76
        cmp ecx, 45
        jne tese_LBB0_278
        mov edi, dword[rbp - 56]
        mov esi, dword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        call replace
        jmp tese_LBB0_280
tese_LBB0_227:
        mov eax, dword[r8 + 4*rdi + 4]
        dec eax
        jmp tese_LBB0_260
tese_LBB0_228:
        push 10
        pop rax
        cmp r10d, 28
        je tese_LBB0_230
        lea ecx, [r9 - 32]
        mov eax, r9d
        cmp ecx, 94
        ja tese_LBB0_76
tese_LBB0_230:
        mov byte[rbp - 112], al
        mov edi, dword[rbp - 56]
        mov esi, dword[rbp - 64]
        lea rdx, [rbp - 112]
        push 1
        pop rcx
tese_LBB0_303:
        call replace
        jmp tese_LBB0_76
tese_LBB0_231:
        cmp dword[rbp - 72], 333
        sete dl
        cmp ecx, eax
        setl sil
        and sil, dl
        cmp sil, 1
        jne tese_LBB0_265
        inc ecx
tese_LBB0_233:
        mov dword[path_pos], ecx
tese_LBB0_234:
        xor edx, edx
tese_LBB0_235:
        lea r13, [output]
tese_LBB0_236:
        mov dword[path_selected], edx
        jmp tese_LBB0_76
tese_LBB0_237:
        cmp r12w, 14
        lea r13, [output]
        mov r10, qword[rbp - 72]
        mov r11d, dword[rbp - 56]
        je tese_LBB0_195
        cmp dword[rbp - 44], 339
        je tese_LBB0_195
        cmp dword[rbp - 44], 327
        je tese_LBB0_286
        mov eax, dword[rbp - 44]
        cmp eax, 328
        je tese_LBB0_251
        cmp eax, 329
        je tese_LBB0_252
        cmp eax, 331
        je tese_LBB0_253
        cmp eax, 333
        je tese_LBB0_255
        cmp eax, 335
        je tese_LBB0_287
        cmp dword[rbp - 44], 336
        je tese_LBB0_257
        cmp dword[rbp - 44], 337
        je tese_LBB0_258
        cmp dword[rbp - 44], 47
        lea r13, [output]
        jne tese_LBB0_76
        push 13
        pop rdi
        push 4
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle tese_LBB0_250
        dec rax
        mov edx, 4096
        mov rdi, rax
        lea rsi, [paste]
        call read_clipboard
        lea rcx, [rax - 4097]
        cmp rcx, -4096
        jae tese_LBB0_290
tese_LBB0_250:
        lea rax, [tese_L_str_96]
        jmp tese_LBB0_279
tese_LBB0_251:
        dec edi
        jmp tese_LBB0_259
tese_LBB0_252:
        add edi, -21
        jmp tese_LBB0_259
tese_LBB0_253:
        test bl, 3
        sete al
        mov edx, dword[rbp - 64]
        cmp edx, dword[rbp - 56]
        setg dl
        test al, dl
        jne tese_LBB0_256
        dec ecx
        jmp tese_LBB0_264
tese_LBB0_255:
        test bl, 3
        sete al
        mov esi, dword[rbp - 64]
        cmp esi, dword[rbp - 56]
        setg dl
        mov dword[rbp - 56], esi
        test al, dl
        je tese_LBB0_263
tese_LBB0_256:
        mov eax, dword[rbp - 56]
        mov dword[doc+12], eax
        jmp tese_LBB0_261
tese_LBB0_257:
        inc edi
        jmp tese_LBB0_259
tese_LBB0_258:
        add edi, 21
tese_LBB0_259:
        call position_at
tese_LBB0_260:
        mov dword[doc+12], eax
        test bl, 3
        jne tese_LBB0_262
tese_LBB0_261:
        mov dword[doc+16], eax
tese_LBB0_262:
        call reveal
tese_LBB0_280:
        lea r13, [output]
        jmp tese_LBB0_76
tese_LBB0_263:
        inc ecx
tese_LBB0_264:
        mov edx, dword[doc+8]
        cmp ecx, edx
        mov eax, edx
        cmovl eax, ecx
        or ecx, edx
        mov ecx, 0
        cmovs eax, ecx
        jmp tese_LBB0_260
tese_LBB0_265:
        cmp r12w, 14
        lea r13, [output]
        mov rsi, qword[rbp - 56]
        je tese_LBB0_268
        cmp dword[rbp - 44], 339
        je tese_LBB0_268
        test byte[rbp - 76], 4
        sete dl
        add esi, -32
        cmp esi, 95
        setb sil
        and sil, dl
        cmp sil, 1
        jne tese_LBB0_76
tese_LBB0_268:
        cmp dword[path_selected], 0
        je tese_LBB0_270
        and dword[path_pos], 0
        mov byte[output], 0
        xor ecx, ecx
        xor eax, eax
tese_LBB0_270:
        cmp r12w, 339
        je tese_LBB0_272
        cmp dword[rbp - 44], 14
        jne tese_LBB0_281
tese_LBB0_272:
        mov rsi, qword[rbp - 72]
        mov edx, esi
        xor edx, 14
        or edx, ecx
        lea r13, [output]
        je tese_LBB0_76
        cmp esi, 14
        jne tese_LBB0_275
        dec ecx
        mov dword[path_pos], ecx
tese_LBB0_275:
        movsxd rcx, ecx
        cdqe
tese_LBB0_276:
        cmp rcx, rax
        jge tese_LBB0_285
        lea rsi, [output]
        mov dl, byte[rcx + rsi + 1]
        mov byte[rcx + rsi], dl
        inc rcx
        jmp tese_LBB0_276
tese_LBB0_278:
        lea rax, [tese_L_str_95]
tese_LBB0_279:
        mov qword[message], rax
        jmp tese_LBB0_280
tese_LBB0_281:
        xor edx, edx
        cmp eax, 1022
        jg tese_LBB0_235
        movsxd rsi, eax
        movsxd rax, ecx
tese_LBB0_283:
        cmp rsi, rax
        jl tese_LBB0_288
        lea r8, [output]
        mov dil, byte[rsi + r8]
        mov byte[rsi + r8 + 1], dil
        dec rsi
        jmp tese_LBB0_283
tese_LBB0_285:
        xor edx, edx
        lea r13, [output]
        jmp tese_LBB0_289
tese_LBB0_286:
        xor eax, eax
        jmp tese_LBB0_260
tese_LBB0_287:
        mov eax, dword[doc+8]
        jmp tese_LBB0_260
tese_LBB0_288:
        inc ecx
        mov dword[path_pos], ecx
        lea r13, [output]
        mov ecx, dword[rbp - 64]
        mov byte[rax + r13], cl
tese_LBB0_289:
        push 8
        pop r15
        jmp tese_LBB0_236
tese_LBB0_290:
        mov rdx, rax
        neg rdx
        xor esi, esi
        xor ecx, ecx
tese_LBB0_291:
        inc rsi
        mov r8, rsi
tese_LBB0_292:
        mov rsi, r8
        add r8, rdx
        cmp r8, 1
        je tese_LBB0_301
        lea rdi, [paste]
        mov dil, byte[rsi + rdi - 1]
        cmp dil, 13
        jne tese_LBB0_296
        mov dil, 10
        cmp rax, rsi
        jbe tese_LBB0_298
        lea r8, [rsi + 1]
        lea r9, [paste]
        cmp byte[rsi + r9], 10
        je tese_LBB0_292
        jmp tese_LBB0_298
tese_LBB0_296:
        test dil, dil
        jne tese_LBB0_298
        test r8, r8
        je tese_LBB0_301
tese_LBB0_298:
        cmp dil, 32
        setb r8b
        lea r9d, [rdi - 11]
        cmp r9b, -2
        setb r9b
        cmp dil, 126
        ja tese_LBB0_304
        and r8b, r9b
        jne tese_LBB0_304
        mov r8d, ecx
        inc ecx
        lea r9, [paste]
        mov byte[r8 + r9], dil
        jmp tese_LBB0_291
tese_LBB0_301:
        test ecx, ecx
        lea r13, [output]
        push 8
        pop r15
        je tese_LBB0_76
        mov edi, dword[rbp - 56]
        mov esi, dword[rbp - 64]
        lea rdx, [paste]
        jmp tese_LBB0_303
tese_LBB0_304:
        lea rax, [tese_L_str_97]
        mov qword[message], rax
        lea r13, [output]
        push 8
        pop r15
        jmp tese_LBB0_76
tese_LBB0_305:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
index_lines:
        push rbp
        mov rbp, rsp
        push rbx
        mov dword[rows], 1
        mov eax, dword[doc+8]
        mov rdx, qword[doc]
        mov rcx, qword[line]
        xor esi, esi
        test eax, eax
        mov edi, 0
        cmovg edi, eax
        neg rdi
        push 1
        pop r8
tese_LBB1_1:
        lea r11, [rdi + rsi]
        lea rbx, [rdx + rsi]
        xor r10d, r10d
tese_LBB1_2:
        mov r9d, r8d
        cmp r11, r10
        je tese_LBB1_5
        dec r10
        cmp byte[rbx], 10
        lea rbx, [rbx + 1]
        jne tese_LBB1_2
        inc r8d
        mov dword[rows], r8d
        sub rsi, r10
        mov dword[rcx + 4*r9], esi
        jmp tese_LBB1_1
tese_LBB1_5:
        inc eax
        mov dword[rcx + 4*r9], eax
        pop rbx
        pop rbp
        ret
scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1048
        and dword[list_top], 0
        and dword[selected], 0
        and dword[count], 0
        lea rsi, [tese_L_str_2]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js tese_LBB2_23
        mov rbx, rax
        lea r14, [rbp - 1056]
        push 13
        pop r15
        push 105
        pop r12
        lea r13, [rbp - 1088]
        mov qword[rbp - 64], rax
tese_LBB2_2:
        cmp dword[count], 127
        jg tese_LBB2_22
        mov r8d, 1024
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r13
        call native_call
        cmp rax, 1024
        jne tese_LBB2_22
        test byte[rbp - 1088], 16
        jne tese_LBB2_2
        mov al, byte[rbp - 1056]
        mov r13, r14
        test al, al
        jne tese_LBB2_9
        xor ecx, ecx
        push -11
        pop rax
tese_LBB2_7:
        movsxd rsi, ecx
        test rax, rax
        je tese_LBB2_8
        mov dl, byte[rbp + rax - 1061]
        cmp dl, 32
        je tese_LBB2_19
        cmp rax, -3
        jne tese_LBB2_18
        lea ecx, [rsi + 1]
        mov byte[rbp + rsi - 53], 46
tese_LBB2_18:
        movsxd rsi, ecx
        inc ecx
        mov byte[rbp + rsi - 53], dl
tese_LBB2_19:
        inc rax
        jmp tese_LBB2_7
tese_LBB2_8:
        mov byte[rbp + rsi - 53], 0
        mov al, byte[rbp - 53]
        lea r13, [rbp - 53]
tese_LBB2_9:
        cmp al, 46
        je tese_LBB2_21
        mov rdi, r13
        lea rsi, [tese_L_str_3]
        call extension
        test eax, eax
        je tese_LBB2_21
        movsxd r12, dword[count]
        lea eax, [r12 + 1]
        mov dword[count], eax
        mov r14, r12
        shl r14, 32
        mov rbx, r12
        shl rbx, 10
        lea rax, [files]
        add rbx, rax
tese_LBB2_12:
        sub r12, 1
        jb tese_LBB2_20
        lea r15, [rbx - 1024]
        mov rdi, r13
        mov rsi, r15
        call compare
        test eax, eax
        jns tese_LBB2_20
        mov rdi, rbx
        mov rsi, r15
        call copy
        mov rax, -4294967296
        add r14, rax
        mov rbx, r15
        jmp tese_LBB2_12
tese_LBB2_20:
        sar r14, 22
        lea rax, [files]
        add r14, rax
        mov rdi, r14
        mov rsi, r13
        call copy
        mov rbx, qword[rbp - 64]
        lea r14, [rbp - 1056]
        push 13
        pop r15
        push 105
        pop r12
tese_LBB2_21:
        lea r13, [rbp - 1088]
        jmp tese_LBB2_2
tese_LBB2_22:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
tese_LBB2_23:
        add rsp, 1048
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
        mov rax, rdi
tese_LBB3_1:
        mov cl, byte[rsi]
        test cl, cl
        je tese_LBB3_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp tese_LBB3_1
tese_LBB3_3:
        mov byte[rax], 0
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
tese_LBB4_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne tese_LBB4_1
        pop rbp
        ret
open_source:
        push rbp
        mov rbp, rsp
        call load_source
        test eax, eax
        je tese_LBB5_1
        mov rcx, qword[doc]
        mov rdx, qword[workspace]
        mov qword[doc], rdx
        mov dword[doc+8], eax
        and qword[doc+12], 0
        and dword[doc+20], 0
        mov qword[workspace], rcx
        lea rdi, [input]
        lea rsi, [candidate]
        call copy
        and dword[left], 0
        mov byte[undo_ready], 0
        and dword[top], 0
        call index_lines
        call reveal
        mov dword[focus], 2
        lea rax, [tese_L_str_5]
        jmp tese_LBB5_3
tese_LBB5_1:
        lea rax, [tese_L_str_4]
tese_LBB5_3:
        mov qword[message], rax
        pop rbp
        ret
map_action:
        test edi, edi
        je tese_LBB6_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 696
        cmp dword[mapping], 1
        jne tese_LBB6_113
        xor edx, edx
        lea rdi, [rbp - 352]
        mov ecx, 240
        xor eax, eax
        rep stosb
        cmp byte[extension_text], 0
        je tese_LBB6_5
        mov r10d, dword[ini_size]
        movsxd rax, r10d
        mov qword[rbp - 88], rax
        test eax, eax
        mov eax, 0
        cmovg eax, r10d
        lea rbx, [original]
        lea rcx, [tese_L_str_51]
tese_LBB6_8:
        cmp rax, rdx
        je tese_LBB6_10
        cmp byte[rdx + rbx], 0
        lea rdx, [rdx + 1]
        je tese_LBB6_6
        jmp tese_LBB6_8
tese_LBB6_1:
        and dword[mapping], 0
        lea rax, [tese_L_str_44]
        mov qword[message], rax
        ret
tese_LBB6_113:
        and dword[mapping], 0
        call valid_table
        test eax, eax
        je tese_LBB6_111
        lea rdi, [tese_L_str_46]
        lea rbx, [latest]
        mov edx, 4096
        mov rsi, rbx
        call load_bounded
        movsxd rcx, dword[ini_size]
        cmp rax, rcx
        jne tese_LBB6_118
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        lea rdx, [original]
tese_LBB6_116:
        cmp rcx, rax
        je tese_LBB6_119
        mov sil, byte[rax + rdx]
        cmp sil, byte[rax + rbx]
        lea rax, [rax + 1]
        je tese_LBB6_116
tese_LBB6_118:
        lea rax, [tese_L_str_47]
tese_LBB6_110:
        mov qword[message], rax
        jmp tese_LBB6_111
tese_LBB6_5:
        lea rcx, [tese_L_str_50]
        jmp tese_LBB6_6
tese_LBB6_10:
        mov r15, -4294967296
        cmp r10d, 3
        setge al
        mov cl, byte[original]
        xor cl, -17
        mov dl, byte[original+1]
        xor dl, -69
        or dl, cl
        mov cl, byte[original+2]
        xor cl, -65
        or cl, dl
        sete cl
        and cl, al
        movzx eax, cl
        lea edx, [rax + 2*rax]
        push -1
        pop rax
        mov dword[rbp - 44], eax
        xor r11d, r11d
        mov dword[rbp - 68], 0
        xor ecx, ecx
        mov qword[rbp - 64], r10
tese_LBB6_11:
        cmp edx, r10d
        jge tese_LBB6_76
        movsxd r14, edx
        mov r13, r14
        shl r13, 32
        mov rsi, qword[rbp - 88]
        sub rsi, r14
        xor eax, eax
        mov r8, 4294967296
tese_LBB6_13:
        cmp rsi, rax
        je tese_LBB6_14
        lea rdi, [r14 + rax]
        movzx edi, byte[rbx + rdi]
        cmp edi, 10
        je tese_LBB6_18
        cmp edi, 13
        je tese_LBB6_18
        add r13, r8
        inc rax
        jmp tese_LBB6_13
tese_LBB6_18:
        mov esi, edx
        lea r12, [rsi + rax]
        inc r12
        sar r13, 32
        cmp byte[r13 + rbx], 13
        jne tese_LBB6_21
        cmp r12d, r10d
        jge tese_LBB6_21
        movsxd r12, r12d
        cmp byte[r12 + rbx], 10
        lea edi, [rdx + rax + 2]
        cmove r12d, edi
tese_LBB6_21:
        add rsi, rax
        test r11d, r11d
        sete dil
        test ecx, ecx
        setne r8b
        or r8b, dil
        mov edi, r12d
        sub edi, edx
        sub edi, eax
        test r8b, r8b
        cmovne r11d, edi
        mov eax, dword[rbp - 68]
        cmovne eax, esi
        mov dword[rbp - 68], eax
        jmp tese_LBB6_22
tese_LBB6_14:
        mov r13, qword[rbp - 88]
        mov esi, r10d
        mov r12d, r10d
tese_LBB6_22:
        cmp edx, esi
        cmovle edx, esi
tese_LBB6_23:
        cmp r14, r13
        jge tese_LBB6_24
        movzx eax, byte[r14 + rbx]
        cmp eax, 32
        je tese_LBB6_44
        cmp eax, 9
        jne tese_LBB6_25
tese_LBB6_44:
        inc r14
        jmp tese_LBB6_23
tese_LBB6_24:
        mov r14d, edx
tese_LBB6_25:
        movsxd rdi, r14d
        cmp r13, rdi
        mov rdx, rdi
        cmovl rdx, r13
        lea r8d, [r13 - 1]
        dec esi
        mov rax, r13
        shl rax, 32
        add rax, r15
tese_LBB6_26:
        cmp r13, rdi
        jle tese_LBB6_27
        movzx r9d, byte[r13 + rbx - 1]
        cmp r9d, 32
        je tese_LBB6_47
        cmp r9d, 9
        jne tese_LBB6_48
tese_LBB6_47:
        dec r8d
        dec esi
        add rax, r15
        dec r13
        jmp tese_LBB6_26
tese_LBB6_27:
        mov r13, rdx
tese_LBB6_28:
        mov edx, r12d
        test ecx, ecx
        mov ecx, 0
        je tese_LBB6_11
        mov dword[rbp - 44], r12d
        push 1
        pop rcx
        mov edx, r12d
        cmp r14d, r13d
        je tese_LBB6_11
        movzx eax, byte[rdi + rbx]
        mov dword[rbp - 44], r12d
        mov edx, r12d
        cmp eax, 35
        je tese_LBB6_11
        mov dword[rbp - 44], r12d
        mov edx, r12d
        cmp eax, 59
        je tese_LBB6_11
        movsxd r8, r13d
        cmp r14d, r13d
        mov r9d, r13d
        cmovg r9d, r14d
        mov rax, rdi
tese_LBB6_33:
        cmp rax, r8
        jge tese_LBB6_36
        cmp byte[rax + rbx], 61
        je tese_LBB6_35
        inc rax
        jmp tese_LBB6_33
tese_LBB6_48:
        cmp byte[rdi + rbx], 91
        jne tese_LBB6_28
        mov ecx, 0
        mov edx, r12d
        cmp r9b, 93
        jne tese_LBB6_11
        sar rax, 32
        inc rdi
        movsxd rcx, r8d
        cmp rdi, rcx
        cmovg rcx, rdi
tese_LBB6_51:
        cmp rdi, rax
        jge tese_LBB6_52
        movzx edx, byte[rdi + rbx]
        cmp edx, 32
        je tese_LBB6_60
        cmp edx, 9
        jne tese_LBB6_53
tese_LBB6_60:
        inc rdi
        jmp tese_LBB6_51
tese_LBB6_52:
        mov rdi, rcx
tese_LBB6_53:
        movsxd rax, esi
        movsxd rcx, edi
        sub esi, ecx
tese_LBB6_54:
        cmp rcx, rax
        jge tese_LBB6_61
        movzx edx, byte[rax + rbx - 1]
        cmp edx, 32
        je tese_LBB6_57
        cmp edx, 9
        jne tese_LBB6_61
tese_LBB6_57:
        dec esi
        dec rax
        jmp tese_LBB6_54
tese_LBB6_61:
        lea rdx, [tese_L_str_52]
        mov r14, r11
        call equal_span
        mov r11, r14
        mov r10, qword[rbp - 64]
        mov ecx, 0
        mov edx, r12d
        test eax, eax
        je tese_LBB6_11
        push 1
        pop rcx
        mov edx, r12d
        cmp dword[rbp - 44], 0
        mov dword[rbp - 44], r12d
        js tese_LBB6_11
        jmp tese_LBB6_63
tese_LBB6_35:
        mov r9d, eax
tese_LBB6_36:
        mov dword[rbp - 44], r12d
        push 1
        pop rcx
        mov edx, r12d
        cmp r9d, r13d
        je tese_LBB6_11
        movsxd rdx, r9d
        cmp r9d, r14d
        mov esi, r14d
        cmovl esi, r9d
        mov rax, rdx
        mov qword[rbp - 80], r11
        mov dword[rbp - 52], r9d
        mov qword[rbp - 104], r8
        mov qword[rbp - 96], rdx
tese_LBB6_38:
        cmp rax, rdi
        jle tese_LBB6_66
        movzx ecx, byte[rax + rbx - 1]
        cmp ecx, 32
        je tese_LBB6_41
        cmp ecx, 9
        jne tese_LBB6_65
tese_LBB6_41:
        dec rax
        jmp tese_LBB6_38
tese_LBB6_65:
        mov esi, eax
tese_LBB6_66:
        sub esi, r14d
        mov dword[rbp - 44], esi
        mov edi, r14d
        lea rdx, [tese_L_str_54]
        call span_key
        mov edi, r14d
        mov r14d, eax
        mov esi, dword[rbp - 44]
        lea rdx, [tese_L_str_55]
        call span_key
        test r14d, r14d
        mov r10, qword[rbp - 64]
        mov r11, qword[rbp - 80]
        mov edi, dword[rbp - 52]
        mov r8, qword[rbp - 104]
        jns tese_LBB6_68
        mov dword[rbp - 44], r12d
        push 1
        pop rcx
        mov edx, r12d
        test eax, eax
        js tese_LBB6_11
tese_LBB6_68:
        movsxd rcx, r14d
        imul rcx, rcx, 24
        cdqe
        imul rdx, rax, 24
        test r14d, r14d
        lea rax, [rbp + rcx - 352]
        lea rdx, [rbp + rdx - 340]
        mov rcx, rax
        cmovs rcx, rdx
        cmp dword[rcx + 8], 0
        jne tese_LBB6_69
        inc edi
        cmp r13d, edi
        cmovg edi, r13d
        mov r9, qword[rbp - 96]
tese_LBB6_71:
        inc r9
        cmp r9, r8
        jge tese_LBB6_75
        movzx esi, byte[r9 + rbx]
        cmp esi, 32
        je tese_LBB6_71
        cmp esi, 9
        je tese_LBB6_71
        mov edi, r9d
tese_LBB6_75:
        sub r13d, edi
        test r14d, r14d
        mov dword[rcx], edi
        cmovs rax, rdx
        mov dword[rax + 4], r13d
        mov dword[rcx + 8], 1
        mov dword[rbp - 44], r12d
        push 1
        pop rcx
        mov edx, r12d
        jmp tese_LBB6_11
tese_LBB6_76:
        or dword[slot], -1
        push -1
        pop r14
        lea r12, [rbp - 332]
        xor r13d, r13d
        mov dword[rbp - 52], r14d
        mov qword[rbp - 80], r11
tese_LBB6_77:
        cmp r13, 10
        je tese_LBB6_89
        mov eax, dword[r12 - 12]
        mov r15d, dword[r12]
        test r14d, r14d
        mov ecx, r13d
        cmovns ecx, r14d
        mov edx, eax
        or edx, r15d
        cmove r14d, ecx
        test eax, eax
        je tese_LBB6_88
        mov eax, dword[r12 - 4]
        mov dword[rbp - 88], eax
        mov edi, dword[r12 - 20]
        mov esi, dword[r12 - 16]
        lea rdx, [extension_text]
        call equal_span
        test eax, eax
        je tese_LBB6_80
        cmp dword[rbp - 52], 0
        mov r10, qword[rbp - 64]
        jns tese_LBB6_82
        test r15d, r15d
        je tese_LBB6_84
        mov eax, dword[rbp - 88]
        add eax, -256
        cmp eax, -251
        jb tese_LBB6_84
        mov dword[slot], r13d
        mov dword[rbp - 52], r13d
        jmp tese_LBB6_87
tese_LBB6_80:
        mov r10, qword[rbp - 64]
tese_LBB6_87:
        mov r11, qword[rbp - 80]
tese_LBB6_88:
        inc r13
        add r12, 24
        jmp tese_LBB6_77
tese_LBB6_89:
        mov byte[old_name], 0
        mov eax, dword[rbp - 52]
        test eax, eax
        js tese_LBB6_95
        mov eax, eax
        imul rax, rax, 24
        movsxd rcx, dword[rbp + rax - 340]
        mov r13d, dword[rbp + rax - 336]
        mov qword[rbp - 64], rcx
        lea rsi, [rbx + rcx]
        movsxd r14, r13d
        lea r12, [old_name]
        mov rdi, r12
        mov rdx, r14
        call memcpy
        mov byte[r14 + r12], 0
        lea rsi, [tese_L_str_3]
        mov rdi, r12
        call extension
        test eax, eax
        je tese_LBB6_91
        lea rdi, [map_name]
        lea rsi, [old_name]
        call compare
        test eax, eax
        je tese_LBB6_93
        lea rsi, [map_name]
        lea rdi, [rbp - 736]
        call copy
        mov r15d, dword[ini_size]
        jmp tese_LBB6_108
tese_LBB6_119:
        movsxd r8, dword[proposed]
        lea rdx, [tese_L_str_46]
        lea rcx, [replacement]
        push 11
        pop rdi
        xor esi, esi
        call native_call
        test rax, rax
        lea rax, [tese_L_str_49]
        lea rcx, [tese_L_str_48]
        cmove rcx, rax
        jmp tese_LBB6_6
tese_LBB6_82:
        lea rcx, [tese_L_str_57]
        jmp tese_LBB6_6
tese_LBB6_95:
        test r14d, r14d
        js tese_LBB6_96
        mov dword[slot], r14d
        mov byte[rbp - 46], 0
        mov word[rbp - 48], 10
        test r11d, r11d
        je tese_LBB6_99
        movsxd rsi, dword[rbp - 68]
        add rsi, rbx
        movsxd r14, r11d
        lea rdi, [rbp - 48]
        mov rdx, r14
        call memcpy
        mov byte[rbp + r14 - 48], 0
        mov r10d, dword[ini_size]
tese_LBB6_99:
        mov r15d, dword[rbp - 44]
        test r15d, r15d
        cmovns r10d, r15d
        lea rdi, [rbp - 736]
        mov r14b, 1
        test r10d, r10d
        mov qword[rbp - 64], r10
        je tese_LBB6_103
        movsxd rax, r10d
        movzx eax, byte[rax + rbx - 1]
        cmp eax, 10
        je tese_LBB6_103
        cmp eax, 13
        je tese_LBB6_103
        lea rsi, [rbp - 48]
        call copy
        mov rdi, rax
        xor r14d, r14d
tese_LBB6_103:
        test r15d, r15d
        jns tese_LBB6_105
        lea rsi, [tese_L_str_62]
        call copy
        lea rsi, [rbp - 48]
        mov rdi, rax
        call copy
        mov rdi, rax
tese_LBB6_105:
        lea rsi, [tese_L_str_55]
        call copy
        mov r15b, byte[slot]
        add r15b, 48
        mov byte[rax], r15b
        mov r12b, 61
        mov byte[rax + 1], r12b
        lea rdi, [rax + 2]
        lea rsi, [map_name]
        call copy
        lea rsi, [rbp - 48]
        mov rdi, rax
        call copy
        lea rsi, [tese_L_str_54]
        mov rdi, rax
        call copy
        mov byte[rax], r15b
        mov byte[rax + 1], r12b
        lea rdi, [rax + 2]
        lea rsi, [extension_text]
        call copy
        mov r15d, dword[ini_size]
        cmp dword[rbp - 64], r15d
        setl cl
        or r14b, cl
        cmp r14b, 1
        jne tese_LBB6_107
        lea rsi, [rbp - 48]
        mov rdi, rax
        call copy
tese_LBB6_107:
        xor r13d, r13d
tese_LBB6_108:
        lea rdi, [rbp - 736]
        call length
        sub r15d, r13d
        add r15d, eax
        mov dword[proposed], r15d
        cmp r15d, 4096
        jle tese_LBB6_112
        lea rax, [tese_L_str_63]
        jmp tese_LBB6_110
tese_LBB6_84:
        lea rcx, [tese_L_str_58]
tese_LBB6_6:
        mov qword[message], rcx
tese_LBB6_111:
        add rsp, 696
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tese_LBB6_112:
        mov r12d, eax
        movsxd r15, dword[rbp - 64]
        lea r14, [replacement]
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        call memcpy
        add r14, r15
        movsxd r12, r12d
        lea rsi, [rbp - 736]
        mov rdi, r14
        mov rdx, r12
        call memcpy
        add r14, r12
        add rbx, r15
        movsxd rsi, r13d
        add rsi, rbx
        mov eax, dword[ini_size]
        add r15d, r13d
        sub eax, r15d
        movsxd rdx, eax
        mov rdi, r14
        call memcpy
        test r13d, r13d
        lea rax, [tese_L_str_65]
        lea rsi, [tese_L_str_64]
        cmove rsi, rax
        lea rdi, [map_details]
        call copy
        mov cl, byte[slot]
        add cl, 48
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [tese_L_str_66]
        call copy
        lea rsi, [extension_text]
        mov rdi, rax
        call copy
        mov dword[mapping], 2
        lea rax, [tese_L_str_45]
        jmp tese_LBB6_110
tese_LBB6_91:
        lea rax, [tese_L_str_59]
        jmp tese_LBB6_110
tese_LBB6_93:
        lea rax, [tese_L_str_60]
        jmp tese_LBB6_110
tese_LBB6_96:
        lea rax, [tese_L_str_61]
        jmp tese_LBB6_110
tese_LBB6_63:
        lea rcx, [tese_L_str_53]
        jmp tese_LBB6_6
tese_LBB6_69:
        lea rcx, [tese_L_str_56]
        jmp tese_LBB6_6
close_editor:
        push rbp
        mov rbp, rsp
        cmp dword[doc+20], 0
        push 1
        pop rax
        je tese_LBB7_3
        cmp dword[confirm], 4
        je tese_LBB7_3
        mov dword[confirm], 4
        lea rax, [tese_L_str_70]
        mov qword[message], rax
        xor eax, eax
tese_LBB7_3:
        pop rbp
        ret
move_list:
        push rbp
        mov rbp, rsp
        mov ecx, dword[count]
        dec ecx
        cmp edi, ecx
        mov edx, ecx
        cmovl edx, edi
        xor eax, eax
        or ecx, edi
        cmovns eax, edx
        mov dword[selected], eax
        mov ecx, dword[list_top]
        cmp eax, ecx
        setge sil
        cmovl ecx, eax
        lea edx, [rcx + 11]
        cmp eax, edx
        setl dil
        test sil, dil
        jne tese_LBB8_2
        lea esi, [rax - 10]
        cmp eax, edx
        cmovge ecx, esi
        mov dword[list_top], ecx
tese_LBB8_2:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call length
        mov ecx, eax
        xor eax, eax
        cmp ecx, 5
        jl tese_LBB9_2
        mov eax, ecx
        lea rdi, [r14 + rax]
        add rdi, -4
        mov rsi, rbx
        call compare
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        sete al
tese_LBB9_2:
        pop rbx
        pop r14
        pop rbp
        ret
compare:
        push rbp
        mov rbp, rsp
        xor eax, eax
tese_LBB10_1:
        movsx edx, byte[rdi + rax]
        movsx ecx, byte[rsi + rax]
        test edx, edx
        je tese_LBB10_2
        lea r8d, [rdx - 65]
        lea r10d, [rdx + 32]
        cmp r8d, 26
        cmovae r10d, edx
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        cmp r8d, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne tese_LBB10_3
        inc rax
        jmp tese_LBB10_1
tese_LBB10_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        xor edx, edx
tese_LBB10_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp esi, 26
        cmovae eax, edx
        cmp r8d, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
load_source:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rsi, qword[packed]
        lea rdi, [candidate]
        mov edx, 410000
        call load_bounded
        test rax, rax
        jle tese_LBB11_28
        mov r15, rax
        mov r14, qword[packed]
        cmp rax, 16
        jb tese_LBB11_3
        cmp dword[r14], 1262702667
        jne tese_LBB11_3
        mov r13d, dword[r14 + 4]
        lea eax, [r13 - 410001]
        cmp eax, -410000
        jb tese_LBB11_28
        mov r12d, dword[r14 + 8]
        cmp r12d, 1
        je tese_LBB11_9
        cmp r12d, 129
        je tese_LBB11_9
        cmp r12d, 65
        jne tese_LBB11_28
tese_LBB11_9:
        xor eax, eax
        cmp r12d, 1
        setne al
        lea rax, [rax + 4*rax]
        add rax, 16
        cmp r15, rax
        jb tese_LBB11_28
        xor eax, eax
        cmp r12d, 1
        sete al
        lea ebx, [rax + 4*rax]
        lea rdi, [r14 + 12]
        mov esi, dword[r14 + 12]
        bswap esi
        call store32
        mov rdi, qword[plain]
        add r14, 11
        lea ecx, [r15 + rbx]
        add ecx, -16
        mov esi, r13d
        mov rdx, r14
        call decode_kp
        test eax, eax
        je tese_LBB11_28
        mov r14, qword[plain]
        cmp r12d, 1
        jne tese_LBB11_12
tese_LBB11_27:
        mov rdx, qword[workspace]
        mov rdi, r14
        mov esi, r13d
        jmp tese_LBB11_4
tese_LBB11_3:
        mov rdx, qword[workspace]
        mov rdi, r14
        mov esi, r15d
tese_LBB11_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp convert
tese_LBB11_12:
        mov rax, qword[packed]
        mov r8d, dword[rax + r15 - 5]
        mov r15b, byte[rax + r15 - 1]
        xor eax, eax
tese_LBB11_13:
        sub r8d, 1
        jb tese_LBB11_27
tese_LBB11_14:
        mov ebx, r13d
        cmp eax, r13d
        jae tese_LBB11_23
        mov edx, eax
        movzx ecx, byte[r14 + rdx]
        cmp r12d, 129
        jne tese_LBB11_16
        inc rdx
        mov rax, rdx
tese_LBB11_19:
        cmp ecx, 15
        jne tese_LBB11_17
        cmp rax, r13
        jae tese_LBB11_17
        movzx ecx, byte[r14 + rax]
        inc rax
        cmp cl, -112
        jge tese_LBB11_19
        mov ebx, eax
        jmp tese_LBB11_23
tese_LBB11_16:
        inc eax
tese_LBB11_17:
        and ecx, -2
        mov ebx, eax
        cmp ecx, 232
        jne tese_LBB11_14
tese_LBB11_23:
        mov eax, r13d
        sub eax, ebx
        cmp eax, 4
        jb tese_LBB11_28
        mov edi, ebx
        mov eax, ebx
        cmp byte[r14 + rdi], r15b
        jne tese_LBB11_14
        lea eax, [rbx + 1]
        movzx eax, byte[r14 + rax]
        shl eax, 16
        lea ecx, [rbx + 2]
        movzx ecx, byte[r14 + rcx]
        shl ecx, 8
        or ecx, eax
        lea eax, [rbx + 3]
        movzx esi, byte[r14 + rax]
        or esi, ecx
        cmp esi, r13d
        jae tese_LBB11_28
        add rdi, r14
        add ebx, 4
        sub esi, ebx
        mov dword[rbp - 44], r8d
        call store32
        mov r8d, dword[rbp - 44]
        mov eax, ebx
        jmp tese_LBB11_13
tese_LBB11_28:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reveal:
        push rbp
        mov rbp, rsp
        movsxd rsi, dword[rows]
        mov rdx, qword[line]
        mov eax, dword[doc+12]
        xor edi, edi
tese_LBB12_1:
        mov rcx, rdi
        inc rdi
        cmp rdi, rsi
        jge tese_LBB12_3
        cmp dword[rdx + 4*rcx + 4], eax
        jle tese_LBB12_1
tese_LBB12_3:
        mov dword[row], ecx
        sub eax, dword[rdx + 4*rcx]
        mov edx, dword[top]
        cmp edx, ecx
        setle dil
        cmovge edx, ecx
        lea esi, [rdx + 21]
        cmp esi, ecx
        setg r8b
        test dil, r8b
        jne tese_LBB12_5
        mov edi, ecx
        add edi, -20
        cmp esi, ecx
        cmovle edx, edi
        mov dword[top], edx
tese_LBB12_5:
        mov ecx, dword[left]
        cmp ecx, eax
        setle sil
        cmovge ecx, eax
        lea edx, [rcx + 60]
        cmp eax, edx
        setl dil
        test sil, dil
        jne tese_LBB12_7
        lea esi, [rax - 59]
        cmp eax, edx
        cmovge ecx, esi
        mov dword[left], ecx
tese_LBB12_7:
        pop rbp
        ret
convert:
        lea eax, [rsi - 410001]
        xor ecx, ecx
        cmp eax, -409969
        jb tese_LBB13_29
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, dword[rdi]
        lea eax, [r14 - 257]
        cmp eax, -256
        jb tese_LBB13_28
        lea eax, [4*r14 + 32]
        cmp eax, esi
        ja tese_LBB13_28
        mov r11, rdx
        lea eax, [4*r14]
        mov r8d, dword[rdi + 4]
        sub esi, eax
        lea eax, [rsi - 32]
        xor ecx, ecx
        push 48
        pop r9
        xor edx, edx
        div r9d
        cmp r8d, eax
        jbe tese_LBB13_4
tese_LBB13_28:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
tese_LBB13_29:
        mov eax, ecx
        ret
tese_LBB13_4:
        imul eax, r8d, -48
        lea r12d, [rsi + rax]
        add r12d, -32
        add eax, esi
        add eax, -25
        shr eax, 3
        xor ecx, ecx
        lea rbx, [offsets]
tese_LBB13_5:
        cmp rax, rcx
        je tese_LBB13_6
        mov byte[rcx + rbx], 0
        inc rcx
        jmp tese_LBB13_5
tese_LBB13_6:
        lea rcx, [rdi + 4*r14]
        lea rax, [rdi + 4*r14]
        add rax, 32
        mov qword[rbp - 64], rax
        imul rax, r8, 48
        add rcx, rax
        add rcx, 32
        mov qword[rbp - 72], rcx
        mov ecx, r12d
        imul edx, r8d, 48
        sub esi, edx
        add esi, -31
        lea rdx, [rax + 4*r14]
        add rdx, rdi
        add rdx, 31
        mov r8, rcx
tese_LBB13_7:
        sub r8, 1
        jb tese_LBB13_8
        dec esi
        cmp byte[rdx + rcx], 0
        mov rcx, r8
        jne tese_LBB13_7
        jmp tese_LBB13_10
tese_LBB13_8:
        xor esi, esi
tese_LBB13_10:
        lea rdx, [rdi + 4*r14]
        add rdx, 79
        xor r8d, r8d
tese_LBB13_11:
        cmp rax, r8
        je tese_LBB13_18
        xor ecx, ecx
        cmp byte[rdx + r8 - 47], 0
        je tese_LBB13_28
        movzx r9d, byte[rdx + r8]
        cmp r14d, r9d
        jbe tese_LBB13_28
        mov r9d, dword[rdx + r8 - 7]
        test r9, r9
        je tese_LBB13_17
        cmp r9d, esi
        jae tese_LBB13_28
        mov ecx, r9d
        and cl, 7
        push 1
        pop r10
        shl r10d, cl
        shr r9d, 3
        or byte[r9 + rbx], r10b
tese_LBB13_17:
        add r8, 48
        jmp tese_LBB13_11
tese_LBB13_18:
        mov qword[rbp - 56], rdi
        mov qword[rbp - 48], r11
        mov qword[dest], r11
        and dword[source_used], 0
        lea rdi, [header]
        call text
        xor r14d, r14d
        lea r13, [names.rel]
        lea r15, [tese_L_str_6]
tese_LBB13_19:
        cmp r14, 24
        je tese_LBB13_20
        movsxd rdi, dword[r14 + r13]
        add rdi, r13
        call text
        mov rdi, r15
        call text
        mov rax, qword[rbp - 56]
        mov edi, dword[rax + r14 + 8]
        call print_color
        add r14, 4
        jmp tese_LBB13_19
tese_LBB13_20:
        lea rdi, [tese_L_str_7]
        call text
        xor r14d, r14d
        lea r15, [tese_L_str_8]
        mov r13, qword[rbp - 56]
tese_LBB13_21:
        mov eax, dword[r13]
        cmp r14, rax
        jae tese_LBB13_22
        mov rdi, r15
        call text
        mov edi, dword[r13 + 4*r14 + 32]
        call print_color
        inc r14
        jmp tese_LBB13_21
tese_LBB13_22:
        lea rdi, [macro_wo]
        call text
        xor r14d, r14d
        mov r15, qword[rbp - 48]
tese_LBB13_23:
        mov eax, dword[r13 + 4]
        cmp r14, rax
        jae tese_LBB13_24
        imul r13, r14, 48
        add r13, qword[rbp - 64]
        push 39
        pop rax
        push 41
        pop r15
tese_LBB13_31:
        cmp rax, -1
        je tese_LBB13_32
        mov ecx, eax
        dec r15d
        dec rax
        cmp byte[r13 + rcx], 0
        je tese_LBB13_31
        jmp tese_LBB13_34
tese_LBB13_32:
        xor r15d, r15d
tese_LBB13_34:
        lea rdi, [tese_L_str_9]
        call text
        mov rdi, r13
        mov esi, r15d
        call code_string
        lea rdi, [tese_L_str_10]
        call text
        cmp dword[r13 + 40], 0
        je tese_LBB13_36
        lea rdi, [tese_L_str_11]
        call text
        mov edi, dword[r13 + 40]
        call decimal
        lea rdi, [tese_L_str_12]
        call text
        mov eax, dword[source_used]
        mov r15, qword[rbp - 48]
        jmp tese_LBB13_38
tese_LBB13_36:
        movsxd rcx, dword[source_used]
        cmp rcx, 3145727
        mov r15, qword[rbp - 48]
        jg tese_LBB13_40
        lea eax, [rcx + 1]
        mov dword[source_used], eax
        mov byte[r15 + rcx], 48
tese_LBB13_38:
        cmp eax, 3145727
        jg tese_LBB13_40
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        cdqe
        mov byte[r15 + rax], 44
tese_LBB13_40:
        movzx edi, byte[r13 + 44]
        call decimal
        movsxd rax, dword[source_used]
        cmp rax, 3145727
        jg tese_LBB13_42
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        mov byte[r15 + rax], 44
tese_LBB13_42:
        movzx edi, word[r13 + 45]
        call decimal
        movsxd rax, dword[source_used]
        cmp rax, 3145727
        jg tese_LBB13_44
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        mov byte[r15 + rax], 44
tese_LBB13_44:
        movzx edi, byte[r13 + 47]
        call decimal
        movsxd rax, dword[source_used]
        cmp rax, 3145727
        jg tese_LBB13_46
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        mov byte[r15 + rax], 10
tese_LBB13_46:
        inc r14
        mov r13, qword[rbp - 56]
        jmp tese_LBB13_23
tese_LBB13_24:
        lea rdi, [tese_L_str_13]
        call text
        xor r13d, r13d
tese_LBB13_25:
        cmp r13d, r12d
        jae tese_LBB13_26
        mov eax, r13d
        shr eax, 3
        movzx eax, byte[rax + rbx]
        mov ecx, r13d
        and ecx, 7
        bt eax, ecx
        jae tese_LBB13_49
        lea rdi, [tese_L_str_11]
        call text
        mov edi, r13d
        call decimal
        lea rdi, [tese_L_str_14]
        call text
tese_LBB13_49:
        push 1
        pop rax
tese_LBB13_50:
        mov r15d, eax
        lea r14d, [r15 + r13]
        cmp r14d, r12d
        jae tese_LBB13_53
        cmp r15d, 55
        ja tese_LBB13_53
        mov eax, r14d
        shr eax, 3
        movzx ecx, byte[rax + rbx]
        mov edx, r14d
        and edx, 7
        lea eax, [r15 + 1]
        bt ecx, edx
        jae tese_LBB13_50
tese_LBB13_53:
        lea rdi, [tese_L_str_15]
        call text
        mov edi, r13d
        add rdi, qword[rbp - 72]
        mov esi, r15d
        call code_string
        movsxd rax, dword[source_used]
        mov r13d, r14d
        cmp rax, 3145727
        mov r15, qword[rbp - 48]
        jg tese_LBB13_25
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        mov byte[r15 + rax], 10
        mov r13d, r14d
        jmp tese_LBB13_25
tese_LBB13_26:
        movsxd rax, dword[source_used]
        xor ecx, ecx
        cmp rax, 3145727
        jg tese_LBB13_28
        mov byte[r15 + rax], 0
        mov ecx, eax
        jmp tese_LBB13_28
store32:
        push rbp
        mov rbp, rsp
        xor eax, eax
tese_LBB14_1:
        cmp rax, 4
        je tese_LBB14_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp tese_LBB14_1
tese_LBB14_2:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov ecx, dword[source_used]
        mov rax, qword[dest]
tese_LBB15_1:
        mov dl, byte[rdi]
        test dl, dl
        je tese_LBB15_4
        inc rdi
        cmp ecx, 3145727
        jg tese_LBB15_1
        movsxd rsi, ecx
        inc ecx
        mov dword[source_used], ecx
        mov byte[rax + rsi], dl
        jmp tese_LBB15_1
tese_LBB15_4:
        pop rbp
        ret
print_color:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        lea rdi, [tese_L_str_22]
        call text
        xor eax, eax
        cmp ebx, 16777216
        setae al
        lea ecx, [8*rax + 20]
        mov edx, dword[source_used]
        mov rax, qword[dest]
        lea rsi, [tese_L_str_23]
tese_LBB16_1:
        movsxd rdi, edx
        test ecx, ecx
        js tese_LBB16_2
        cmp edx, 3145727
        jg tese_LBB16_7
        mov r8d, ebx
        shr r8d, cl
        and r8d, 15
        mov r8b, byte[r8 + rsi]
        inc edx
        mov dword[source_used], edx
        mov byte[rax + rdi], r8b
tese_LBB16_7:
        add ecx, -4
        jmp tese_LBB16_1
tese_LBB16_2:
        cmp edx, 3145727
        jg tese_LBB16_4
        inc edx
        mov dword[source_used], edx
        mov byte[rax + rdi], 10
tese_LBB16_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
code_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        xor r12d, r12d
        mov r15, qword[dest]
tese_LBB17_1:
        cmp r12d, ebx
        jae tese_LBB17_21
        test r12d, r12d
        je tese_LBB17_5
        movsxd rax, dword[source_used]
        cmp rax, 3145727
        jg tese_LBB17_5
        lea ecx, [rax + 1]
        mov dword[source_used], ecx
        mov byte[r15 + rax], 44
tese_LBB17_5:
        mov eax, r12d
tese_LBB17_6:
        cmp ebx, eax
        je tese_LBB17_7
        mov ecx, eax
        mov cl, byte[r14 + rcx]
        cmp cl, 39
        je tese_LBB17_8
        add cl, -127
        cmp cl, -95
        jb tese_LBB17_8
        inc eax
        jmp tese_LBB17_6
tese_LBB17_7:
        mov eax, ebx
tese_LBB17_8:
        mov ecx, r12d
        cmp eax, r12d
        jne tese_LBB17_13
        inc r12d
        movzx edi, byte[r14 + rcx]
        call decimal
        jmp tese_LBB17_1
tese_LBB17_13:
        movsxd rdx, dword[source_used]
        cmp rdx, 3145727
        jg tese_LBB17_15
        lea esi, [rdx + 1]
        mov dword[source_used], esi
        mov byte[r15 + rdx], 39
        mov edx, esi
tese_LBB17_15:
        mov esi, eax
tese_LBB17_16:
        movsxd rdi, edx
        cmp rcx, rsi
        jae tese_LBB17_19
        inc rcx
        cmp edx, 3145727
        jg tese_LBB17_16
        mov r8b, byte[r14 + rcx - 1]
        inc edx
        mov dword[source_used], edx
        mov byte[r15 + rdi], r8b
        jmp tese_LBB17_16
tese_LBB17_19:
        mov r12d, eax
        cmp edx, 3145727
        jg tese_LBB17_1
        inc edx
        mov dword[source_used], edx
        mov byte[r15 + rdi], 39
        mov r12d, eax
        jmp tese_LBB17_1
tese_LBB17_21:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        push 10
        pop r14
        cmp edi, 10
        jb tese_LBB18_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov edi, eax
        call decimal
tese_LBB18_2:
        movsxd rcx, dword[source_used]
        cmp rcx, 3145727
        jg tese_LBB18_4
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        mov rax, qword[dest]
        lea esi, [rcx + 1]
        mov dword[source_used], esi
        mov byte[rax + rcx], dl
tese_LBB18_4:
        pop rbx
        pop r14
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        imul r9, rsi, 2976
        mov rdi, 4301258752
        add rdi, r9
tese_LBB19_1:
        mov r9, rax
        cmp rsi, rcx
        jge tese_LBB19_5
        jmp tese_LBB19_2
tese_LBB19_4:
        mov dword[rdi + 4*r9], r8d
        inc r9
tese_LBB19_2:
        cmp r9, rdx
        jl tese_LBB19_4
        inc rsi
        add rdi, 2976
        jmp tese_LBB19_1
tese_LBB19_5:
        pop rbp
        ret
digits:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, edx
        mov ecx, ecx
        mov byte[rbp + rcx - 12], 0
        push 10
        pop r8
        mov r9, rcx
tese_LBB20_1:
        sub r9, 1
        jb tese_LBB20_3
        cdq
        idiv r8d
        add dl, 48
        mov byte[rbp + rcx - 13], dl
        mov rcx, r9
        jmp tese_LBB20_1
tese_LBB20_3:
        lea rcx, [rbp - 12]
        mov edx, 16777215
        call draw_text
        add rsp, 16
        pop rbp
        ret
slice:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov eax, ecx
        xor ecx, ecx
        push 32
        pop r9
tese_LBB21_1:
        cmp rax, rcx
        je tese_LBB21_2
        movzx r10d, byte[rdx + rcx]
        cmp r10b, 9
        cmove r10d, r9d
        mov byte[rbp + rcx - 64], r10b
        inc rcx
        jmp tese_LBB21_1
tese_LBB21_2:
        mov byte[rbp + rax - 64], 0
        lea rcx, [rbp - 64]
        mov edx, r8d
        call draw_text
        add rsp, 64
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        test r8d, r8d
        mov eax, 11316396
        mov r8d, 13500416
        cmove r8d, eax
        mov eax, 15000804
        mov ebx, 13631488
        cmove ebx, eax
        mov eax, 1184274
        mov r13d, 16776960
        cmove r13d, eax
        push 24
        pop rcx
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r12d, -2
        push 22
        pop rcx
        mov edx, r12d
        mov r8d, ebx
        call box
        add r15d, 8
        add r14d, 4
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        mov rcx, qword[rbp - 48]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
widest:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[top]
        lea ecx, [rax + 21]
        mov esi, dword[rows]
        cmp ecx, esi
        cmovl esi, ecx
        mov rdx, qword[line]
        movsxd rsi, esi
        xor ecx, ecx
tese_LBB23_1:
        cmp rax, rsi
        jge tese_LBB23_2
        mov edi, dword[rdx + 4*rax]
        not edi
        add edi, dword[rdx + 4*rax + 4]
        cmp edi, ecx
        cmovg ecx, edi
        inc rax
        jmp tese_LBB23_1
tese_LBB23_2:
        cmp ecx, 60
        push 59
        pop rax
        cmovge eax, ecx
        mov ecx, 3145787
        cmp eax, ecx
        cmovge eax, ecx
        add eax, -59
        pop rbp
        ret
valid_table:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [candidate]
        lea rsi, [tese_L_str_67]
        mov rdi, rbx
        call copy
        lea rsi, [map_name]
        mov rdi, rax
        call copy
        mov rdi, rbx
        call exists
        test eax, eax
        je tese_LBB24_2
        lea rax, [tese_L_str_68]
tese_LBB24_5:
        mov qword[message], rax
        xor eax, eax
        jmp tese_LBB24_6
tese_LBB24_2:
        lea rdi, [candidate]
        lea rsi, [tese_L_str_2]
        call copy
        lea rsi, [map_name]
        mov rdi, rax
        call copy
        call load_source
        test eax, eax
        je tese_LBB24_4
        push 1
        pop rax
tese_LBB24_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tese_LBB24_4:
        lea rax, [tese_L_str_69]
        jmp tese_LBB24_5
equal_span:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rcx, edi
        xor edi, edi
        test esi, esi
        mov r8d, 0
        cmovg r8d, esi
        lea r9, [original]
tese_LBB25_1:
        cmp r8, rdi
        je tese_LBB25_4
        movsx r10d, byte[rdx + rdi]
        xor eax, eax
        test r10d, r10d
        je tese_LBB25_5
        lea r11d, [r10 - 65]
        lea ebx, [r10 + 32]
        cmp r11d, 26
        cmovae ebx, r10d
        lea r10, [rcx + rdi]
        movsx r10d, byte[r9 + r10]
        lea r11d, [r10 - 65]
        lea r14d, [r10 + 32]
        cmp r11d, 26
        cmovae r14d, r10d
        inc rdi
        cmp ebx, r14d
        je tese_LBB25_1
        jmp tese_LBB25_5
tese_LBB25_4:
        movsxd rcx, esi
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
tese_LBB25_5:
        pop rbx
        pop r14
        pop rbp
        ret
span_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push -1
        pop rbx
        cmp esi, 2
        jl tese_LBB26_3
        mov r14d, edi
        movsxd r15, esi
        dec r15
        mov esi, r15d
        call equal_span
        test eax, eax
        je tese_LBB26_3
        movsxd rax, r14d
        add r15, rax
        lea rax, [original]
        movsx eax, byte[rax + r15]
        add eax, -48
        cmp eax, 10
        cmovb ebx, eax
tese_LBB26_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
exists:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov rsi, rdi
        push 8
        pop rdi
        lea rdx, [rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        setns cl
        mov eax, ecx
        add rsp, 64
        pop rbp
        ret
load_selected:
        cmp dword[count], 0
        je tese_LBB28_1
        cmp dword[doc+20], 0
        je tese_LBB28_6
        cmp dword[confirm], 1
        je tese_LBB28_6
        mov dword[confirm], 1
        lea rax, [tese_L_str_74]
        jmp tese_LBB28_5
tese_LBB28_1:
        lea rax, [tese_L_str_73]
tese_LBB28_5:
        mov qword[message], rax
        ret
tese_LBB28_6:
        push rbp
        mov rbp, rsp
        and dword[confirm], 0
        lea rdi, [candidate]
        lea rsi, [tese_L_str_2]
        call copy
        mov ecx, dword[selected]
        shl rcx, 10
        lea rsi, [files]
        add rsi, rcx
        mov rdi, rax
        call copy
        pop rbp
        jmp open_source
write_source:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[input], 0
        lea rbx, [tese_L_str_75]
        je tese_LBB29_24
        cmp dword[doc+8], 0
        je tese_LBB29_24
        mov r12d, edi
        lea rdi, [output]
        lea rsi, [tese_L_str_76]
        call extension
        lea rbx, [tese_L_str_77]
        test eax, eax
        je tese_LBB29_24
        cmp byte[output], 47
        jne tese_LBB29_24
        mov cl, 47
        lea rax, [output+1]
tese_LBB29_5:
        test cl, cl
        je tese_LBB29_8
        movzx ecx, cl
        cmp ecx, 44
        je tese_LBB29_23
        mov cl, byte[rax]
        inc rax
        jmp tese_LBB29_5
tese_LBB29_23:
        lea rbx, [tese_L_str_78]
        jmp tese_LBB29_24
tese_LBB29_8:
        lea rdi, [command]
        lea r15, [output]
        mov rsi, r15
        call copy
        mov r14, rax
        mov byte[rax], 44
        inc r14
        mov rdi, r14
        mov rsi, r15
        call copy
        lea rdi, [rax - 3]
        lea rsi, [tese_L_str_79]
        call copy
        cmp r12d, 1
        push 3
        pop rbx
        sbb ebx, 0
        cmp dword[confirm], ebx
        jne tese_LBB29_9
tese_LBB29_13:
        and dword[confirm], 0
        mov r14, qword[doc]
        mov r15d, dword[doc+8]
        lea rdx, [output]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [tese_L_str_81]
        test rax, rax
        js tese_LBB29_24
        mov dword[rbp - 44], r12d
        push 7
        pop r12
tese_LBB29_15:
        test r15d, r15d
        je tese_LBB29_17
        mov eax, 32768
        cmp r15d, eax
        mov r13d, 32768
        cmovb r13d, r15d
        push 11
        pop rdi
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call native_call
        add r14, r13
        sub r15d, r13d
        test rax, rax
        jns tese_LBB29_15
        jmp tese_LBB29_18
tese_LBB29_9:
        lea rdi, [output]
        call exists
        test eax, eax
        je tese_LBB29_10
tese_LBB29_12:
        mov dword[confirm], ebx
        lea rbx, [tese_L_str_80]
        jmp tese_LBB29_24
tese_LBB29_17:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je tese_LBB29_19
tese_LBB29_18:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
tese_LBB29_24:
        mov qword[message], rbx
tese_LBB29_25:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tese_LBB29_10:
        test r12d, r12d
        je tese_LBB29_13
        mov rdi, r14
        call exists
        test eax, eax
        je tese_LBB29_13
        jmp tese_LBB29_12
tese_LBB29_19:
        and dword[doc+20], 0
        cmp byte[undo_ready], 1
        jne tese_LBB29_21
        mov dword[previous+20], 1
tese_LBB29_21:
        lea rax, [tese_L_str_82]
        mov qword[message], rax
        cmp dword[rbp - 44], 0
        je tese_LBB29_25
        lea rdx, [tese_L_str_83]
        lea rcx, [command]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        lea rax, [tese_L_str_84]
        lea rbx, [tese_L_str_85]
        cmovg rbx, rax
        jmp tese_LBB29_24
start_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[count]
        lea r14, [tese_L_str_86]
        test eax, eax
        je tese_LBB30_16
        mov r15d, dword[selected]
        cmp r15d, eax
        jge tese_LBB30_16
        shl r15, 10
        lea r12, [files]
        lea rbx, [r12 + r15]
        mov rdi, rbx
        call length
        lea r14, [tese_L_str_87]
        cmp eax, 255
        jg tese_LBB30_16
        lea rsi, [tese_L_str_3]
        mov rdi, rbx
        call extension
        test eax, eax
        je tese_LBB30_16
        movzx edx, byte[rbx]
        cmp edx, 9
        je tese_LBB30_16
        cmp edx, 32
        jne tese_LBB30_6
tese_LBB30_16:
        mov qword[message], r14
tese_LBB30_17:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tese_LBB30_6:
        lea rax, [r15 + r12]
        inc rax
        mov rcx, 35184372090881
tese_LBB30_7:
        test dl, dl
        je tese_LBB30_12
        cmp dl, 32
        jb tese_LBB30_16
        movzx edx, dl
        add edx, -47
        cmp edx, 45
        ja tese_LBB30_11
        bt rcx, rdx
        jb tese_LBB30_16
tese_LBB30_11:
        mov dl, byte[rax]
        inc rax
        jmp tese_LBB30_7
tese_LBB30_12:
        lea rdi, [map_name]
        mov rsi, rbx
        call copy
        call valid_table
        test eax, eax
        je tese_LBB30_17
        lea rdi, [tese_L_str_46]
        lea rsi, [original]
        mov edx, 4096
        call load_bounded
        test rax, rax
        js tese_LBB30_14
        mov dword[ini_size], eax
        mov byte[extension_text], 0
        mov dword[mapping], 1
        lea r14, [tese_L_str_89]
        jmp tese_LBB30_16
tese_LBB30_14:
        lea r14, [tese_L_str_88]
        jmp tese_LBB30_16
find_next:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rbx, [query]
        mov rdi, rbx
        call length
        test eax, eax
        je tese_LBB31_12
        mov ecx, eax
        mov eax, dword[doc+12]
        mov r14d, dword[doc+16]
        cmp eax, r14d
        cmovg r14d, eax
        mov r8d, dword[doc+8]
        mov rax, qword[doc]
        mov qword[rbp - 56], rax
        xor r10d, r10d
        test ecx, ecx
        mov r11d, 0
        cmovg r11d, ecx
        test r8d, r8d
        mov esi, 0
        cmovg esi, r8d
        mov dword[rbp - 44], esi
tese_LBB31_2:
        cmp r10d, esi
        je tese_LBB31_11
        lea eax, [r14 + r10]
        cdq
        idiv r8d
        lea eax, [rdx + rcx]
        cmp eax, r8d
        jg tese_LBB31_10
        movsxd r12, edx
        add r12, qword[rbp - 56]
        xor r15d, r15d
tese_LBB31_5:
        cmp r11, r15
        je tese_LBB31_8
        movsx r13d, byte[r12 + r15]
        lea esi, [r13 - 65]
        lea r9d, [r13 + 32]
        cmp esi, 26
        cmovae r9d, r13d
        movsx esi, byte[r15 + rbx]
        lea r13d, [rsi - 65]
        lea edi, [rsi + 32]
        cmp r13d, 26
        cmovae edi, esi
        cmp r9d, edi
        jne tese_LBB31_9
        inc r15
        jmp tese_LBB31_5
tese_LBB31_8:
        mov r15d, r11d
tese_LBB31_9:
        cmp r15d, ecx
        mov esi, dword[rbp - 44]
        je tese_LBB31_13
tese_LBB31_10:
        inc r10d
        jmp tese_LBB31_2
tese_LBB31_11:
        lea rcx, [tese_L_str_92]
        jmp tese_LBB31_16
tese_LBB31_12:
        lea rcx, [tese_L_str_90]
        push 3
        jmp tese_LBB31_14
tese_LBB31_13:
        mov dword[doc+16], edx
        mov dword[doc+12], eax
        call reveal
        lea rcx, [tese_L_str_91]
        push 2
tese_LBB31_14:
        pop rax
        mov dword[focus], eax
tese_LBB31_16:
        mov qword[message], rcx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
replace:
        mov eax, edi
        xor eax, esi
        or eax, ecx
        je tese_LBB32_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r13, rdx
        mov ecx, dword[doc+8]
        mov eax, dword[rows]
        mov r10, qword[doc]
        movsxd rdx, edi
        movsxd r12, esi
        mov r9, rdx
tese_LBB32_2:
        cmp r9, r12
        jge tese_LBB32_3
        xor r8d, r8d
        cmp byte[r10 + r9], 10
        sete r8b
        sub eax, r8d
        inc r9
        jmp tese_LBB32_2
tese_LBB32_3:
        xor r10d, r10d
        test ebx, ebx
        mov r9d, 0
        cmovg r9d, ebx
tese_LBB32_4:
        cmp r9, r10
        je tese_LBB32_5
        xor r8d, r8d
        cmp byte[r13 + r10], 10
        sete r8b
        add eax, r8d
        inc r10
        jmp tese_LBB32_4
tese_LBB32_5:
        mov r15d, edi
        sub r15d, esi
        add r15d, ebx
        add r15d, ecx
        lea rcx, [tese_L_str_98]
        cmp r15d, 3145727
        jg tese_LBB32_11
        cmp eax, 65536
        jg tese_LBB32_11
        mov dword[rbp - 44], esi
        mov dword[rbp - 48], edi
        mov r14, qword[previous]
        movups xmm0, dqword[doc]
        movups dqword[previous], xmm0
        mov rax, qword[doc+16]
        and dword[redo], 0
        mov qword[previous+16], rax
        mov byte[undo_ready], 1
        mov qword[doc], r14
        mov rsi, qword[previous]
        mov rdi, r14
        mov qword[rbp - 56], rdx
        call memcpy
        test ebx, ebx
        je tese_LBB32_8
        mov rax, qword[rbp - 56]
        lea rdi, [r14 + rax]
        movsxd rax, ebx
        mov rsi, r13
        mov r13, rax
        mov rdx, rax
        call memcpy
        jmp tese_LBB32_10
tese_LBB32_8:
        xor r13d, r13d
tese_LBB32_10:
        add r14, qword[rbp - 56]
        add r14, r13
        add r12, qword[previous]
        mov eax, dword[doc+8]
        sub eax, dword[rbp - 44]
        inc eax
        movsxd rdx, eax
        mov rdi, r14
        mov rsi, r12
        call memcpy
        mov dword[doc+8], r15d
        mov dword[doc+20], 1
        add ebx, dword[rbp - 48]
        mov dword[doc+16], ebx
        mov dword[doc+12], ebx
        call index_lines
        call reveal
        lea rcx, [tese_L_str_35]
tese_LBB32_11:
        mov qword[message], rcx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
tese_LBB32_12:
        ret
position_at:
        test edi, edi
        js tese_LBB33_1
        cmp edi, dword[rows]
        jge tese_LBB33_3
        push rbp
        mov rbp, rsp
        mov rax, qword[line]
        mov ecx, edi
        mov edx, dword[rax + 4*rcx]
        mov edi, edx
        not edi
        add edi, dword[rax + 4*rcx + 4]
        cmp esi, edi
        mov ecx, edi
        cmovl ecx, esi
        xor eax, eax
        or edi, esi
        cmovns eax, ecx
        add eax, edx
        pop rbp
        ret
tese_LBB33_1:
        xor eax, eax
        ret
tese_LBB33_3:
        mov eax, dword[doc+8]
        ret
tese_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,84,69,68,73,84,47,73,78,70,79,47,67,85,83,84,79,77,46,65,83,77,0
tese_L_str_1:
        db 83,101,108,101,99,116,32,97,32,83,89,78,32,102,105,108,101,32,97,110,100,32,112,114,101,115,115,32,69,110,116,101,114,0
tese_L_str_2:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,84,69,68,73,84,47,73,78,70,79,47,0
tese_L_str_3:
        db 46,115,121,110,0
tese_L_str_4:
        db 67,97,110,110,111,116,32,108,111,97,100,32,116,104,105,115,32,83,89,78,32,102,105,108,101,0
tese_L_str_5:
        db 83,111,117,114,99,101,32,114,101,97,100,121,0
        align 16
header:
        db 99,111,117,110,116,95,99,111,108,111,114,115,95,116,101,120,116,32,100,100,32,40,116,101,120,116,45,99,111,108,111,114,95,119,110,100,95,116,101,120,116,41,47,52,10,99,111,117,110,116,95,107,101,121,95,119,111,114,100,115,32,100,100,32,40,102,49,45,116,101,120,116,41,47,52,56,10,0
        align 4
names.rel:
        dd tese_L_str_16-names.rel
        dd tese_L_str_17-names.rel
        dd tese_L_str_18-names.rel
        dd tese_L_str_19-names.rel
        dd tese_L_str_20-names.rel
        dd tese_L_str_21-names.rel
tese_L_str_6:
        db 32,100,100,32,0
tese_L_str_7:
        db 99,111,108,111,114,95,119,110,100,95,116,101,120,116,58,10,0
tese_L_str_8:
        db 32,32,32,32,100,100,32,0
        align 16
macro_wo:
        db 10,109,97,99,114,111,32,119,111,32,116,120,116,42,44,108,102,49,42,44,112,49,42,44,112,50,42,44,112,51,42,10,32,32,32,32,108,111,99,97,108,32,115,116,97,114,116,10,32,32,32,32,115,116,97,114,116,58,32,100,98,32,116,120,116,10,32,32,32,32,114,98,32,115,116,97,114,116,43,52,48,45,36,10,32,32,32,32,100,100,32,108,102,49,10,32,32,32,32,100,98,32,112,49,10,32,32,32,32,100,119,32,112,50,10,32,32,32,32,100,98,32,112,51,10,101,110,100,32,109,97,99,114,111,10,59,32,119,111,114,100,44,32,104,101,108,112,44,32,102,108,97,103,115,44,32,101,115,99,97,112,101,42,50,53,54,43,101,110,100,44,32,99,111,108,111,114,10,116,101,120,116,58,10,0
tese_L_str_9:
        db 119,111,32,60,0
tese_L_str_10:
        db 62,44,0
tese_L_str_11:
        db 104,101,108,112,95,0
tese_L_str_12:
        db 45,102,49,0
tese_L_str_13:
        db 10,102,49,58,10,0
tese_L_str_14:
        db 58,10,0
tese_L_str_15:
        db 32,32,32,32,100,98,32,0
tese_L_str_16:
        db 99,111,108,111,114,95,99,117,114,115,111,114,0
tese_L_str_17:
        db 99,111,108,111,114,95,119,110,100,95,99,97,112,116,0
tese_L_str_18:
        db 99,111,108,111,114,95,119,110,100,95,119,111,114,107,0
tese_L_str_19:
        db 99,111,108,111,114,95,119,110,100,95,98,111,114,100,0
tese_L_str_20:
        db 99,111,108,111,114,95,115,101,108,101,99,116,0
tese_L_str_21:
        db 99,111,108,111,114,95,99,117,114,95,116,101,120,116,0
tese_L_str_22:
        db 48,120,0
tese_L_str_23:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
tese_L_str_24:
        db 83,121,110,116,97,120,32,102,105,108,101,115,0
tese_L_str_25:
        db 76,111,97,100,32,70,52,0
tese_L_str_26:
        db 83,97,118,101,32,70,50,0
tese_L_str_27:
        db 66,117,105,108,100,32,83,89,78,32,32,32,70,57,0
tese_L_str_28:
        db 70,53,32,32,32,82,101,102,114,101,115,104,32,108,105,115,116,0
tese_L_str_29:
        db 84,97,98,32,32,67,104,97,110,103,101,32,102,111,99,117,115,0
tese_L_str_30:
        db 67,116,114,108,43,70,32,32,32,70,105,110,100,32,32,70,51,0
tese_L_str_31:
        db 77,97,112,32,115,101,108,101,99,116,101,100,32,32,32,70,54,0
tese_L_str_32:
        db 73,110,112,117,116,0
tese_L_str_33:
        db 79,117,116,112,117,116,0
tese_L_str_34:
        db 82,111,119,32,32,32,32,32,32,32,32,32,67,111,108,32,32,32,32,32,32,32,32,32,76,105,110,101,115,0
tese_L_str_35:
        db 77,111,100,105,102,105,101,100,0
tese_L_str_36:
        db 84,95,69,100,105,116,32,102,105,108,101,32,101,120,116,101,110,115,105,111,110,32,109,97,112,112,105,110,103,0
tese_L_str_37:
        db 83,101,108,101,99,116,101,100,32,115,121,110,116,97,120,32,105,110,32,73,78,70,79,0
tese_L_str_38:
        db 69,120,116,101,110,115,105,111,110,32,119,105,116,104,111,117,116,32,116,104,101,32,100,111,116,0
tese_L_str_39:
        db 67,117,114,114,101,110,116,32,115,121,110,116,97,120,0
tese_L_str_40:
        db 85,110,117,115,101,100,32,115,108,111,116,0
tese_L_str_41:
        db 82,101,118,105,101,119,32,32,32,69,110,116,101,114,0
tese_L_str_42:
        db 83,97,118,101,32,32,32,32,32,69,110,116,101,114,0
tese_L_str_43:
        db 67,97,110,99,101,108,32,32,32,69,115,99,0
tese_L_str_44:
        db 77,97,112,112,105,110,103,32,99,97,110,99,101,108,101,100,0
tese_L_str_45:
        db 67,111,110,102,105,114,109,32,109,97,112,112,105,110,103,32,119,105,116,104,32,69,110,116,101,114,32,111,114,32,99,97,110,99,101,108,32,119,105,116,104,32,69,115,99,0
tese_L_str_46:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,84,69,68,73,84,47,84,95,69,68,73,84,46,73,78,73,0
tese_L_str_47:
        db 84,95,69,68,73,84,46,73,78,73,32,99,104,97,110,103,101,100,46,32,82,101,116,114,121,0
tese_L_str_48:
        db 67,97,110,110,111,116,32,119,114,105,116,101,32,84,95,69,68,73,84,46,73,78,73,0
tese_L_str_49:
        db 77,97,112,112,105,110,103,32,115,97,118,101,100,46,32,82,101,111,112,101,110,32,84,95,69,100,105,116,32,116,111,32,117,115,101,32,105,116,0
tese_L_str_50:
        db 69,110,116,101,114,32,97,32,102,105,108,101,32,101,120,116,101,110,115,105,111,110,32,119,105,116,104,111,117,116,32,97,32,100,111,116,0
tese_L_str_51:
        db 73,110,118,97,108,105,100,32,84,95,69,68,73,84,46,73,78,73,0
tese_L_str_52:
        db 79,112,116,105,111,110,115,0
tese_L_str_53:
        db 68,117,112,108,105,99,97,116,101,32,79,112,116,105,111,110,115,32,115,101,99,116,105,111,110,115,0
tese_L_str_54:
        db 101,120,116,95,0
tese_L_str_55:
        db 115,121,110,116,97,120,95,0
tese_L_str_56:
        db 68,117,112,108,105,99,97,116,101,32,84,95,69,100,105,116,32,109,97,112,112,105,110,103,32,107,101,121,115,0
tese_L_str_57:
        db 69,120,116,101,110,115,105,111,110,32,111,99,99,117,114,115,32,105,110,32,109,117,108,116,105,112,108,101,32,115,108,111,116,115,0
tese_L_str_58:
        db 73,110,99,111,109,112,108,101,116,101,32,101,120,105,115,116,105,110,103,32,109,97,112,112,105,110,103,0
tese_L_str_59:
        db 67,104,101,99,107,32,101,120,105,115,116,105,110,103,32,115,121,110,116,97,120,32,118,97,108,117,101,0
tese_L_str_60:
        db 84,104,105,115,32,109,97,112,112,105,110,103,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,0
tese_L_str_61:
        db 78,111,32,102,114,101,101,32,115,108,111,116,115,32,105,110,32,84,95,69,68,73,84,46,73,78,73,0
tese_L__const_prepare_change_nl:
        db 10,0,0
tese_L_str_62:
        db 91,79,112,116,105,111,110,115,93,0
tese_L_str_63:
        db 84,95,69,100,105,116,32,114,101,97,100,115,32,97,116,32,109,111,115,116,32,52,48,57,54,32,73,78,73,32,98,121,116,101,115,0
tese_L_str_64:
        db 82,101,112,108,97,99,101,32,115,108,111,116,32,0
tese_L_str_65:
        db 65,100,100,32,115,108,111,116,32,0
tese_L_str_66:
        db 32,102,111,114,32,46,0
tese_L_str_67:
        db 47,83,69,84,84,73,78,71,83,47,84,69,68,73,84,47,0
tese_L_str_68:
        db 65,32,83,101,116,116,105,110,103,115,32,111,118,101,114,114,105,100,101,32,115,104,97,100,111,119,115,32,116,104,105,115,32,102,105,108,101,0
tese_L_str_69:
        db 67,97,110,110,111,116,32,109,97,112,32,97,110,32,105,110,118,97,108,105,100,32,83,89,78,32,102,105,108,101,0
tese_L_str_70:
        db 68,105,115,99,97,114,100,32,101,100,105,116,115,32,97,110,100,32,99,108,111,115,101,63,32,69,110,116,101,114,32,99,111,110,102,105,114,109,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
tese_L_str_71:
        db 67,97,110,99,101,108,101,100,0
tese_L_str_72:
        db 70,105,108,101,32,108,105,115,116,32,114,101,102,114,101,115,104,101,100,0
tese_L_str_73:
        db 78,111,32,83,89,78,32,102,105,108,101,115,32,105,110,32,73,78,70,79,0
tese_L_str_74:
        db 68,105,115,99,97,114,100,32,101,100,105,116,115,32,97,110,100,32,108,111,97,100,63,32,69,110,116,101,114,32,99,111,110,102,105,114,109,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
tese_L_str_75:
        db 76,111,97,100,32,97,32,115,121,110,116,97,120,32,102,105,108,101,32,102,105,114,115,116,0
tese_L_str_76:
        db 46,97,115,109,0
tese_L_str_77:
        db 85,115,101,32,97,110,32,97,98,115,111,108,117,116,101,32,46,65,83,77,32,112,97,116,104,0
tese_L_str_78:
        db 82,101,109,111,118,101,32,99,111,109,109,97,115,32,102,114,111,109,32,112,97,116,104,0
tese_L_str_79:
        db 83,89,78,0
tese_L_str_80:
        db 82,101,112,108,97,99,101,32,101,120,105,115,116,105,110,103,32,111,117,116,112,117,116,63,32,69,110,116,101,114,32,99,111,110,102,105,114,109,115,44,32,69,115,99,32,99,97,110,99,101,108,115,46,0
tese_L_str_81:
        db 67,97,110,110,111,116,32,115,97,118,101,32,65,83,77,32,102,105,108,101,0
tese_L_str_82:
        db 65,83,77,32,115,97,118,101,100,0
tese_L_str_83:
        db 47,80,82,79,71,82,65,77,83,47,70,65,83,77,46,66,73,78,0
tese_L_str_84:
        db 65,83,77,32,115,97,118,101,100,46,32,83,101,101,32,70,65,83,77,32,102,111,114,32,98,117,105,108,100,32,114,101,115,117,108,116,115,0
tese_L_str_85:
        db 65,83,77,32,115,97,118,101,100,46,32,67,97,110,110,111,116,32,108,97,117,110,99,104,32,70,65,83,77,0
tese_L_str_86:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,105,110,32,73,78,70,79,32,102,105,114,115,116,0
tese_L_str_87:
        db 73,110,118,97,108,105,100,32,115,121,110,116,97,120,32,110,97,109,101,0
tese_L_str_88:
        db 67,97,110,110,111,116,32,114,101,97,100,32,84,95,69,68,73,84,46,73,78,73,32,40,52,48,57,54,32,98,121,116,101,115,32,109,97,120,41,0
tese_L_str_89:
        db 69,110,116,101,114,32,101,120,116,101,110,115,105,111,110,44,32,116,104,101,110,32,114,101,118,105,101,119,32,116,104,101,32,109,97,112,112,105,110,103,0
tese_L_str_90:
        db 69,110,116,101,114,32,116,101,120,116,32,116,111,32,102,105,110,100,0
tese_L_str_91:
        db 70,51,32,102,105,110,100,115,32,110,101,120,116,0
tese_L_str_92:
        db 84,101,120,116,32,110,111,116,32,102,111,117,110,100,0
tese_L_str_93:
        db 85,110,100,111,0
tese_L_str_94:
        db 82,101,100,111,0
tese_L_str_95:
        db 67,111,112,105,101,100,0
tese_L_str_96:
        db 80,97,115,116,101,32,117,112,32,116,111,32,52,48,57,54,32,116,101,120,116,32,98,121,116,101,115,0
tese_L_str_97:
        db 80,97,115,116,101,32,65,83,67,73,73,32,115,111,117,114,99,101,32,116,101,120,116,0
tese_L_str_98:
        db 68,111,99,117,109,101,110,116,32,116,111,111,32,108,97,114,103,101,0
virtual at syn_bss
        align 8
doc:
        rb 24
        align 8
previous:
        rb 24
        align 8
workspace:
        rb 8
        align 8
packed:
        rb 8
        align 8
plain:
        rb 8
        align 8
line:
        rb 8
        align 16
output:
        rb 1024
        align 4
path_pos:
        rb 4
        align 8
message:
        rb 8
        align 16
candidate:
        rb 4096
        align 4
mapping:
        rb 4
        align 4
confirm:
        rb 4
        align 4
focus:
        rb 4
        align 4
selected:
        rb 4
        align 4
top:
        rb 4
        align 4
rows:
        rb 4
        align 4
list_top:
        rb 4
        align 4
count:
        rb 4
        align 16
files:
        rb 131072
        align 16
input:
        rb 4096
        align 4
undo_ready:
        rb 1
        align 4
left:
        rb 4
        align 16
offsets:
        rb 51250
        align 8
dest:
        rb 8
        align 4
source_used:
        rb 4
        align 4
row:
        rb 4
        align 16
query:
        rb 21
        align 4
path_first:
        rb 4
        align 4
path_selected:
        rb 4
        align 16
map_name:
        rb 256
        align 16
extension_text:
        rb 32
        align 16
map_details:
        rb 96
        align 16
old_name:
        rb 256
        align 16
latest:
        rb 4096
        align 4
ini_size:
        rb 4
        align 16
original:
        rb 4096
        align 16
replacement:
        rb 4096
        align 4
proposed:
        rb 4
        align 4
slot:
        rb 4
        align 16
command:
        rb 2052
        align 4
redo:
        rb 4
        align 16
paste:
        rb 4096
kp_decode_bss = $
end virtual
