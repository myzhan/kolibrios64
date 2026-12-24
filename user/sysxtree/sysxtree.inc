; Generated native x86-64 assembly.
xtree_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        lea rdx, [xt_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 1
        pop rbx
        test rax, rax
        jle xt_LBB0_209
        mov r15, rax
        lea rcx, [xt_L_str_1]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[open_path], rax
        test rax, rax
        jle xt_LBB0_209
        lea rcx, [xt_L_str_2]
        push 10
        pop r12
        push 29
        pop rsi
        mov rdi, r12
        mov rdx, r15
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov qword[count_entries], rax
        test rax, rax
        jle xt_LBB0_209
        lea r15, [xt_L_str_3]
        mov rax, 9223372036854775806
        mov qword[rbp - 56], rax
        test r14, r14
        je xt_LBB0_26
        mov al, byte[r14]
        cmp al, 64
        jne xt_LBB0_23
        lea rax, [request.selectors]
        xor ecx, ecx
xt_LBB0_6:
        cmp rcx, 3
        je xt_LBB0_210
        xor edx, edx
xt_LBB0_8:
        cmp rdx, 6
        je xt_LBB0_11
        mov sil, byte[r14 + rdx]
        cmp sil, byte[rax + rdx]
        lea rdx, [rdx + 1]
        je xt_LBB0_8
        inc rcx
        add rax, 6
        jmp xt_LBB0_6
xt_LBB0_11:
        inc ecx
        mov dword[dialog], ecx
xt_LBB0_12:
        mov rsi, qword[writer]
        lea r13, [r14 + 7]
xt_LBB0_13:
        mov al, byte[r13 - 1]
        lea edx, [rax - 48]
        cmp dl, 9
        ja xt_LBB0_16
        movzx edi, dl
        mov rax, rdi
        mov rdx, 9223372036854775806
        xor rax, rdx
        xor edx, edx
        div r12
        cmp rsi, rax
        ja xt_LBB0_209
        imul rsi, rsi, 10
        add rsi, rdi
        mov qword[writer], rsi
        inc r13
        jmp xt_LBB0_13
xt_LBB0_16:
        test rsi, rsi
        je xt_LBB0_209
        test al, al
        je xt_LBB0_22
        cmp ecx, 1
        jne xt_LBB0_209
        cmp al, 32
        jne xt_LBB0_209
        mov rdi, r13
        call valid_filter
        test eax, eax
        js xt_LBB0_209
        mov qword[extensions], r13
xt_LBB0_22:
        mov al, byte[r14]
xt_LBB0_23:
        cmp al, 47
        je xt_LBB0_25
        mov rdi, r14
        call physical
        test eax, eax
        je xt_LBB0_26
xt_LBB0_25:
        mov r15, r14
xt_LBB0_26:
        lea rdi, [edit]
        lea rdx, [xt_L_str_4]
        mov rsi, r15
        call join
        test eax, eax
        je xt_LBB0_209
        call trim_path
        lea rdi, [edit]
        call read_folder
        test eax, eax
        jne xt_LBB0_29
        lea rdi, [xt_L_str_3]
        call read_folder
        test eax, eax
        je xt_LBB0_209
xt_LBB0_29:
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 31
        pop rsi
        mov edx, 30147200
        mov ecx, 7602336
        mov rdi, r14
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        js xt_LBB0_209
        mov eax, dword[dialog]
        cmp eax, 1
        je xt_LBB0_33
        cmp eax, 2
        jne xt_LBB0_34
        lea rbx, [xt_L_str_6]
        jmp xt_LBB0_35
xt_LBB0_33:
        lea rbx, [xt_L_str_5]
        jmp xt_LBB0_35
xt_LBB0_34:
        cmp eax, 3
        lea rax, [xt_L_str_7]
        lea rbx, [xt_L_str_8]
        cmove rbx, rax
xt_LBB0_35:
        mov rdi, rbx
        call length
        mov ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 1
        pop r12
        add qword[rbp - 56], 18
xt_LBB0_36:
        cmp byte[done], 0
        jne xt_LBB0_208
        test r12d, r12d
        push 22
        pop rbx
        je xt_LBB0_124
        mov ecx, dword[selected]
        mov eax, dword[top]
        cmp ecx, eax
        setae sil
        cmovb eax, ecx
        lea edx, [rax + 19]
        cmp ecx, edx
        setb dil
        test sil, dil
        jne xt_LBB0_40
        lea esi, [rcx - 18]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[top], eax
xt_LBB0_40:
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 460
        mov r8d, 13947080
        call box
        push 6
        pop rdi
        push 5
        pop rsi
        mov edx, 628
        mov ecx, ebx
        mov r8d, 16777215
        call box
        mov ebx, dword[editing]
        test ebx, ebx
        lea r14, [edit]
        lea rdi, [path]
        cmove r14, rdi
        je xt_LBB0_42
        mov eax, dword[cursor]
        jmp xt_LBB0_43
xt_LBB0_42:
        call length
xt_LBB0_43:
        sub eax, 75
        mov ecx, 0
        cmovb eax, ecx
xt_LBB0_44:
        mov r15d, eax
        inc eax
        cmp byte[r14 + r15], -64
        jl xt_LBB0_44
        add r14, r15
        test ebx, ebx
        mov eax, 10027008
        cmovne ebx, eax
        push 10
        pop rdi
        push 8
        pop rsi
        mov rdx, r14
        mov ecx, ebx
        push 76
        pop r8
        call text
        mov eax, dword[editing]
        test eax, eax
        je xt_LBB0_51
        cmp eax, 3
        je xt_LBB0_51
        mov ecx, dword[cursor]
        xor eax, eax
        lea rsi, [edit]
xt_LBB0_48:
        cmp r15, rcx
        jae xt_LBB0_50
        xor edx, edx
        cmp byte[r15 + rsi], -64
        setge dl
        add eax, edx
        inc r15
        jmp xt_LBB0_48
xt_LBB0_50:
        lea edi, [8*rax + 9]
        push 7
        pop rsi
        push 1
        pop rdx
        push 17
        pop rcx
        mov r8d, 10027008
        call box
xt_LBB0_51:
        cmp dword[mode], 0
        lea rdx, [xt_L_str_15]
        lea rax, [xt_L_str_14]
        cmove rdx, rax
        push 10
        pop rbx
        mov edi, ebx
        push 32
        pop r14
        mov esi, r14d
        xor ecx, ecx
        push 8
        pop r8
        call text
        cmp dword[mode], 2
        lea rdx, [xt_L_str_17]
        lea rax, [xt_L_str_16]
        cmove rdx, rax
        push 100
        pop rdi
        mov esi, r14d
        xor ecx, ecx
        push 11
        pop r8
        call text
        cmp dword[mode], 6
        lea rdx, [xt_L_str_19]
        lea rax, [xt_L_str_18]
        cmove rdx, rax
        mov edi, 404
        mov esi, r14d
        xor ecx, ecx
        mov r8d, ebx
        call text
        cmp dword[mode], 4
        lea rdx, [xt_L_str_21]
        lea rax, [xt_L_str_20]
        cmove rdx, rax
        mov edi, 535
        mov esi, r14d
        xor ecx, ecx
        mov r8d, ebx
        call text
        push 6
        pop rdi
        push 52
        pop rsi
        mov edx, 628
        mov ecx, 342
        mov r8d, 16777215
        call box
        mov r14d, dword[top]
        imul edx, r14d, 18
        add edx, 52
        mov r15, r14
xt_LBB0_52:
        mov eax, dword[total]
        cmp r15, rax
        jae xt_LBB0_92
        lea ecx, [r14 + 19]
        cmp r15, rcx
        jae xt_LBB0_92
        mov qword[rbp - 48], rdx
        mov r12d, dword[selected]
        mov rax, qword[order]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 64], rax
        test byte[rax], 16
        push 2
        pop r13
        jne xt_LBB0_75
        mov rax, qword[rbp - 64]
        lea rdi, [rax + 32]
        call sort_suffix
        cmp byte[rax], 0
        push 8
        pop r13
        je xt_LBB0_75
        mov rbx, rax
        mov rdi, rax
        lea rsi, [xt_L_str_36]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_37]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_38]
        call sort_text
        push 7
        pop r13
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_39]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_40]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_41]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_42]
        call sort_text
        push 6
        pop r13
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_43]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_44]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_45]
        call sort_text
        push 5
        pop r13
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_46]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_47]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_48]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_49]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_50]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_51]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_52]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_53]
        call sort_text
        test eax, eax
        je xt_LBB0_75
        mov rdi, rbx
        lea rsi, [xt_L_str_54]
        call sort_text
        xor ecx, ecx
        test eax, eax
        sete cl
        lea r13d, [2*rcx + 3]
xt_LBB0_75:
        cmp r15, r12
        jne xt_LBB0_77
        mov r12, r15
        imul esi, r14d, -18
        mov r15, qword[rbp - 48]
        add esi, r15d
        push 6
        pop rdi
        mov edx, 628
        push 18
        pop rcx
        mov r8d, 2379656
        call box
        mov ebx, 16777215
        jmp xt_LBB0_86
xt_LBB0_77:
        mov r12, r15
        cmp r13d, 2
        je xt_LBB0_82
        cmp r13d, 5
        je xt_LBB0_81
        cmp r13d, 8
        jne xt_LBB0_83
        mov ebx, 34918
        jmp xt_LBB0_85
xt_LBB0_81:
        mov ebx, 2254472
        jmp xt_LBB0_85
xt_LBB0_82:
        mov ebx, 26214
        jmp xt_LBB0_85
xt_LBB0_83:
        mov eax, r13d
        and eax, -2
        mov ebx, 4482662
        cmp eax, 6
        je xt_LBB0_85
        mov ebx, 8947848
xt_LBB0_85:
        mov r15, qword[rbp - 48]
xt_LBB0_86:
        imul r14d, r14d, -18
        lea esi, [r15 + r14]
        add esi, 4
        imul r8d, r13d, 324
        push 10
        pop rdi
        push 12
        pop rdx
        push 9
        pop rcx
        call image
        mov r13, qword[rbp - 64]
        test byte[r13], 16
        lea r14d, [r15 + r14 + 1]
        jne xt_LBB0_88
        mov rdx, qword[r13 + 8]
        mov edi, 483
        mov esi, r14d
        mov ecx, ebx
        call value
        jmp xt_LBB0_89
xt_LBB0_88:
        mov edi, 443
        mov esi, r14d
        lea rdx, [xt_L_str_22]
        mov ecx, ebx
        push 5
        pop r8
        call text
xt_LBB0_89:
        mov r15, r12
        lea rdx, [r13 + 32]
        push 30
        pop rdi
        mov esi, r14d
        mov ecx, ebx
        push 36
        pop r8
        call text
        mov r13d, dword[r13 + 28]
        cmp r13, 65536
        jb xt_LBB0_91
        mov r12d, r13d
        shr r12d, 16
        mov edx, r13d
        shr edx, 25
        add rdx, 1980
        mov edi, 553
        mov esi, r14d
        mov ecx, ebx
        call value
        mov edi, 554
        mov esi, r14d
        lea rdx, [xt_L_str_23]
        mov ecx, ebx
        push 4
        pop r8
        call text
        shr r13d, 21
        and r13d, 15
        mov edi, 578
        mov esi, r14d
        mov rdx, r13
        mov ecx, ebx
        call value
        and r12d, 31
        mov edi, 602
        mov esi, r14d
        mov rdx, r12
        mov ecx, ebx
        call value
xt_LBB0_91:
        inc r15
        mov r14d, dword[top]
        mov rdx, qword[rbp - 48]
        add edx, 18
        jmp xt_LBB0_52
xt_LBB0_92:
        cmp eax, 19
        jbe xt_LBB0_97
        mov edi, 625
        push 52
        pop r14
        mov esi, r14d
        push 8
        pop rbx
        mov edx, ebx
        mov ecx, 342
        mov r8d, 7833719
        call box
        mov edi, 625
        mov esi, r14d
        mov edx, ebx
        push 9
        pop r14
        mov ecx, r14d
        mov r8d, 2245666
        call box
        mov edi, 625
        mov esi, 385
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 2245666
        call box
        xor r15d, r15d
        mov ebx, 391
        push 1
        pop r14
xt_LBB0_94:
        cmp r14d, 9
        je xt_LBB0_96
        lea r12d, [rbx + 237]
        lea esi, [r15 + 54]
        mov edi, r12d
        mov edx, r14d
        push 1
        pop r13
        mov ecx, r13d
        mov r8d, 16777215
        call box
        mov edi, r12d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r13d
        mov r8d, 16777215
        call box
        inc r15d
        dec ebx
        add r14d, 2
        jmp xt_LBB0_94
xt_LBB0_96:
        call thumb_y
        mov esi, eax
        mov eax, 6156
        xor edx, edx
        div dword[total]
        cmp eax, 6
        push 5
        pop rcx
        cmovb eax, ecx
        mov edi, 625
        push 8
        pop rdx
        mov ecx, eax
        mov r8d, 3364147
        call box
xt_LBB0_97:
        mov ebx, 3240
        push 8
        pop r14
        push 22
        pop r15
xt_LBB0_98:
        cmp r14d, 206
        je xt_LBB0_100
        mov edi, r14d
        mov esi, 400
        mov edx, r15d
        push 16
        pop rcx
        mov r8d, ebx
        call image
        add ebx, 1056
        add r14d, 22
        jmp xt_LBB0_98
xt_LBB0_100:
        xor r15d, r15d
        mov ebx, 232
xt_LBB0_101:
        cmp r15d, 5
        je xt_LBB0_107
        mov r12d, dword[volume_start]
        add r12d, r15d
        mov eax, dword[volume_count]
        cmp r12d, eax
        jae xt_LBB0_108
        mov eax, r12d
        lea rcx, [volumes]
        lea r14, [rcx + 8*rax]
        mov rdi, r14
        call physical
        test eax, eax
        je xt_LBB0_105
        mov eax, dword[removable]
        mov cl, byte[r14]
        add cl, -48
        movzx ecx, cl
        xor edx, edx
        bt eax, ecx
        setb dl
        lea r13d, [rdx + 8*rdx]
        jmp xt_LBB0_106
xt_LBB0_105:
        xor r13d, r13d
        cmp byte[r14 + 1], 116
        sete r13b
xt_LBB0_106:
        cmp r12d, dword[current]
        lea edi, [rbx - 17]
        mov r8d, 15856113
        mov eax, 2379656
        cmove r8d, eax
        mov esi, 398
        push 76
        pop rdx
        push 21
        pop rcx
        call box
        lea edi, [rbx - 14]
        imul r8d, r13d, 324
        mov esi, 404
        push 12
        pop rdx
        push 9
        pop rcx
        call image
        cmp r12d, dword[current]
        mov ecx, 0
        mov eax, 16777215
        cmove ecx, eax
        mov edi, ebx
        mov esi, 401
        mov rdx, r14
        push 7
        pop r8
        call text
        inc r15d
        add ebx, 78
        jmp xt_LBB0_101
xt_LBB0_107:
        mov eax, dword[volume_count]
xt_LBB0_108:
        cmp eax, 5
        jbe xt_LBB0_110
        mov edi, 613
        mov esi, 401
        lea rdx, [xt_L_str_55]
        xor ecx, ecx
        push 1
        pop r8
        call text
xt_LBB0_110:
        cmp byte[disk_label], 0
        push 22
        pop r8
        je xt_LBB0_112
        mov edi, 200
        push 32
        pop rsi
        lea rdx, [disk_label]
        mov ecx, 4482662
        call text
xt_LBB0_112:
        mov eax, dword[editing]
        test eax, eax
        je xt_LBB0_116
        lea rdx, [xt_L_str_24]
        cmp eax, 3
        je xt_LBB0_122
        cmp eax, 2
        jne xt_LBB0_121
        mov rdx, qword[message]
        test rdx, rdx
        lea rax, [xt_L_str_25]
xt_LBB0_120:
        cmove rdx, rax
        jmp xt_LBB0_122
xt_LBB0_116:
        mov rdx, qword[message]
        test rdx, rdx
        jne xt_LBB0_122
        mov eax, dword[dialog]
        cmp eax, 1
        je xt_LBB0_160
        lea rdx, [xt_L_str_27]
        cmp eax, 2
        je xt_LBB0_122
        cmp eax, 3
        lea rdx, [xt_L_str_30]
        lea rax, [xt_L_str_29]
        jmp xt_LBB0_120
xt_LBB0_121:
        lea rdx, [xt_L_str_26]
xt_LBB0_122:
        push 8
        pop rdi
        mov esi, 431
        xor ecx, ecx
        push 78
        pop r8
        call text
        cmp byte[help], 1
        jne xt_LBB0_124
        push 90
        pop rdi
        mov esi, 130
        mov edx, 460
        mov ecx, 148
        mov r8d, 2379656
        call box
        push 92
        pop rdi
        mov esi, 132
        mov edx, 456
        mov ecx, 144
        mov r8d, 16777215
        call box
        push 108
        pop rdi
        mov esi, 148
        push 51
        pop rcx
        mov edx, ecx
        mov r8d, 12744
        call image
        mov edi, 178
        mov esi, 148
        lea rdx, [xt_L_str_31]
        mov ecx, 2379656
        push 42
        pop r8
        call text
        mov edi, 178
        mov esi, 173
        lea rdx, [xt_L_str_32]
        xor ecx, ecx
        push 44
        pop rbx
        mov r8d, ebx
        call text
        mov edi, 178
        mov esi, 194
        lea rdx, [xt_L_str_33]
        xor ecx, ecx
        mov r8d, ebx
        call text
        mov edi, 178
        mov esi, 215
        lea rdx, [xt_L_str_34]
        xor ecx, ecx
        mov r8d, ebx
        call text
        mov edi, 178
        mov esi, 245
        lea rdx, [xt_L_str_35]
        mov ecx, 2379656
        mov r8d, ebx
        call text
xt_LBB0_124:
        movzx edx, byte[dragging]
        dec rdx
        or rdx, 1
        xor ebx, ebx
        mov esi, 33556507
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test qword[rbp - 56], rax
        jne xt_LBB0_209
        mov r14, rax
        xor r12d, r12d
        test rax, rax
        setne r15b
        bt r14d, 25
        jae xt_LBB0_127
        mov byte[dragging], 0
xt_LBB0_127:
        test r14b, 8
        je xt_LBB0_130
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov ecx, edx
        and ecx, 65534
        cmp dword[editing], 0
        sete sil
        mov dil, byte[help]
        not dil
        add ecx, -6
        cmp ecx, 628
        setb cl
        and cl, dil
        and cl, sil
        add edx, -3407872
        cmp edx, 22413312
        setb dl
        and dl, cl
        cmp dl, 1
        jne xt_LBB0_130
        mov ecx, dword[top]
        cdqe
        lea rdi, [rax + 2*rax]
        add rdi, rcx
        call scroll_to
xt_LBB0_130:
        mov r12b, r15b
        test r14b, 2
        jne xt_LBB0_132
        test byte[dragging], 1
        je xt_LBB0_143
xt_LBB0_132:
        mov dword[rbp - 48], r12d
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r13, rax
        mov r12, rdx
        cmp byte[dragging], 1
        jne xt_LBB0_136
        mov eax, r12d
        and eax, 257
        cmp eax, 1
        jne xt_LBB0_135
        mov r15d, dword[top]
        mov edi, r13d
        sar edi, 16
        call drag_scroll
        cmp dword[top], r15d
        push 1
        pop rax
        mov ecx, dword[rbp - 48]
        cmovne ecx, eax
        mov dword[rbp - 48], ecx
        jmp xt_LBB0_136
xt_LBB0_135:
        mov byte[dragging], 0
xt_LBB0_136:
        bt r12d, 8
        jb xt_LBB0_138
xt_LBB0_137:
        mov r12d, dword[rbp - 48]
        jmp xt_LBB0_143
xt_LBB0_138:
        cmp byte[help], 1
        mov r12d, dword[rbp - 48]
        jne xt_LBB0_140
        mov byte[help], 0
        jmp xt_LBB0_143
xt_LBB0_140:
        mov eax, dword[editing]
        test eax, eax
        sete cl
        cmp r13d, 27852800
        setae dl
        and dl, cl
        mov ecx, dword[dialog]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne xt_LBB0_150
        cmp ecx, 1
        push 62
        pop rdi
        push 28
        pop rax
        cmove edi, eax
        jmp xt_LBB0_142
xt_LBB0_150:
        movzx ecx, r13w
        test eax, eax
        sete dl
        lea esi, [r13 - 26083328]
        cmp esi, 1376256
        setb sil
        and sil, dl
        cmp sil, 1
        jne xt_LBB0_157
        lea eax, [rcx - 8]
        cmp eax, 197
        ja xt_LBB0_167
        movzx eax, al
        mov dl, 22
        div dl
        movzx eax, al
        lea rdx, [xtree_main.scans]
        movzx eax, byte[rax + rdx]
        add ecx, -96
        lea edi, [rax + 256]
        cmp ecx, 44
        cmovae edi, eax
        jmp xt_LBB0_142
xt_LBB0_157:
        test eax, eax
        sete dl
        cmp r13d, 1835008
        setb sil
        and sil, dl
        cmp sil, 1
        jne xt_LBB0_169
        push 15
xt_LBB0_159:
        pop rdi
xt_LBB0_142:
        call action
xt_LBB0_143:
        test r14b, 1
        je xt_LBB0_36
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r13, rdx
        test r13b, r13b
        js xt_LBB0_36
        mov byte[dragging], 0
        cmp byte[help], 1
        jne xt_LBB0_147
        mov byte[help], 0
        jmp xt_LBB0_36
xt_LBB0_147:
        mov r14, rax
        mov eax, dword[editing]
        test eax, eax
        je xt_LBB0_153
        cmp r13d, 1
        jne xt_LBB0_155
        and dword[editing], 0
        and qword[message], 0
        jmp xt_LBB0_36
xt_LBB0_153:
        cmp r13d, 1
        je xt_LBB0_209
        mov edi, r13d
        call action
        jmp xt_LBB0_36
xt_LBB0_155:
        cmp r13d, 28
        setne cl
        cmp eax, 1
        sete dl
        or dl, cl
        jne xt_LBB0_161
        xor edi, edi
        cmp eax, 3
        sete dil
        call save_selection
        jmp xt_LBB0_36
xt_LBB0_160:
        lea rdx, [xt_L_str_28]
        jmp xt_LBB0_122
xt_LBB0_161:
        movzx r15d, r14b
        cmp eax, 3
        je xt_LBB0_36
        cmp r13d, 28
        jne xt_LBB0_178
        call trim_path
        lea rdi, [edit]
        call length
        mov dword[cursor], eax
        cmp byte[edit], 47
        je xt_LBB0_165
        lea rdi, [edit]
        call physical
        test eax, eax
        je xt_LBB0_36
xt_LBB0_165:
        lea rdi, [edit]
        call read_folder
        test eax, eax
        je xt_LBB0_36
        and dword[editing], 0
        jmp xt_LBB0_36
xt_LBB0_167:
        lea eax, [rcx - 215]
        cmp eax, 389
        ja xt_LBB0_172
        xor edx, edx
        mov cx, 78
        div cx
        movzx edi, ax
        add edi, dword[volume_start]
        call select_volume
        jmp xt_LBB0_143
xt_LBB0_169:
        test eax, eax
        sete dl
        cmp r13d, 3407872
        setb sil
        and sil, dl
        cmp sil, 1
        jne xt_LBB0_174
        lea eax, [rcx - 385]
        cmp eax, -191
        ja xt_LBB0_143
        xor eax, eax
        cmp ecx, 95
        setae al
        add eax, eax
        xor edx, edx
        cmp ecx, 505
        setb dl
        cmp ecx, 195
        lea ecx, [rdx + rdx + 4]
        cmovb ecx, eax
        mov dword[mode], ecx
        call sort
        jmp xt_LBB0_143
xt_LBB0_172:
        cmp ecx, 605
        setae cl
        mov eax, dword[volume_count]
        cmp eax, 6
        setae dl
        and dl, cl
        cmp dl, 1
        jne xt_LBB0_143
        mov ecx, dword[volume_start]
        add ecx, 5
        cmp ecx, eax
        mov eax, 0
        cmovae ecx, eax
        mov dword[volume_start], ecx
        jmp xt_LBB0_143
xt_LBB0_174:
        mov r15d, r13d
        shr r15d, 16
        test eax, eax
        sete dl
        mov esi, dword[total]
        cmp esi, 20
        setae dil
        and dil, dl
        add ecx, -625
        cmp ecx, 8
        setb cl
        cmp r13d, 25821184
        setb dl
        and dl, cl
        and dl, dil
        cmp dl, 1
        jne xt_LBB0_185
        cmp r13d, 3997695
        ja xt_LBB0_189
        mov edi, dword[top]
        dec rdi
        jmp xt_LBB0_177
xt_LBB0_178:
        lea rdi, [edit]
        call length
        mov ebx, eax
        cmp r13d, 14
        je xt_LBB0_202
        cmp r13d, 327
        je xt_LBB0_201
        cmp r13d, 339
        je xt_LBB0_194
        cmp r13d, 333
        je xt_LBB0_196
        cmp r13d, 335
        je xt_LBB0_195
        cmp r13d, 331
        jne xt_LBB0_197
        mov edi, dword[cursor]
        call previous_char
        mov dword[cursor], eax
        jmp xt_LBB0_36
xt_LBB0_185:
        cmp r13d, 25821184
        setb cl
        test eax, eax
        sete al
        and al, cl
        cmp al, 1
        jne xt_LBB0_143
        add r15d, -52
        mov eax, r15d
        xor edx, edx
        push 18
        pop rcx
        div ecx
        add eax, dword[top]
        cmp eax, esi
        jae xt_LBB0_143
        cmp eax, dword[selected]
        jne xt_LBB0_206
        push 28
        jmp xt_LBB0_159
xt_LBB0_189:
        cmp r13d, 25231360
        jb xt_LBB0_191
        mov edi, dword[top]
        inc edi
xt_LBB0_177:
        call scroll_to
        jmp xt_LBB0_143
xt_LBB0_191:
        mov eax, 6156
        xor edx, edx
        div esi
        mov r12d, eax
        cmp eax, 6
        push 5
        pop rax
        cmovb r12d, eax
        call thumb_y
        mov ecx, r15d
        sub ecx, eax
        mov dword[grab], ecx
        setns al
        cmp ecx, r12d
        setl cl
        test al, cl
        jne xt_LBB0_193
        shr r12d, 1
        mov dword[grab], r12d
        mov edi, r15d
        call drag_scroll
xt_LBB0_193:
        mov byte[dragging], 1
        jmp xt_LBB0_137
xt_LBB0_194:
        mov r15d, r12d
        mov r12d, dword[cursor]
        mov edi, r12d
        call next_char
        mov r14d, eax
        jmp xt_LBB0_204
xt_LBB0_195:
        mov dword[cursor], ebx
        jmp xt_LBB0_36
xt_LBB0_196:
        mov edi, dword[cursor]
        call next_char
        mov dword[cursor], eax
        jmp xt_LBB0_36
xt_LBB0_197:
        add r15d, -32
        cmp r15d, 95
        setb al
        cmp ebx, 4095
        setb cl
        and cl, al
        cmp cl, 1
        jne xt_LBB0_36
        inc ebx
        mov eax, dword[cursor]
xt_LBB0_199:
        cmp rbx, rax
        jbe xt_LBB0_207
        lea rcx, [rbx - 1]
        mov edx, ecx
        lea rsi, [edit]
        mov dl, byte[rdx + rsi]
        mov byte[rbx + rsi], dl
        mov rbx, rcx
        jmp xt_LBB0_199
xt_LBB0_201:
        and dword[cursor], 0
        jmp xt_LBB0_36
xt_LBB0_202:
        mov r15d, r12d
        mov r14d, dword[cursor]
        mov edi, r14d
        call previous_char
        mov r12d, eax
        mov dword[cursor], eax
        jmp xt_LBB0_204
xt_LBB0_203:
        mov eax, r14d
        lea rdx, [edit]
        mov al, byte[rax + rdx]
        mov ecx, r12d
        mov byte[rcx + rdx], al
        inc r12d
        inc r14d
xt_LBB0_204:
        cmp r14d, ebx
        jbe xt_LBB0_203
        mov r12d, r15d
        jmp xt_LBB0_36
xt_LBB0_206:
        mov dword[selected], eax
        jmp xt_LBB0_143
xt_LBB0_207:
        lea ecx, [rax + 1]
        mov dword[cursor], ecx
        lea rcx, [edit]
        mov byte[rax + rcx], r14b
        jmp xt_LBB0_36
xt_LBB0_208:
        xor ebx, ebx
xt_LBB0_209:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xt_LBB0_210:
        mov ecx, dword[dialog]
        test ecx, ecx
        jne xt_LBB0_12
        jmp xt_LBB0_209
join:
        xor eax, eax
xt_LBB1_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je xt_LBB1_6
        cmp rax, 4095
        je xt_LBB1_3
        mov byte[rdi + rax], cl
        inc rax
        jmp xt_LBB1_1
xt_LBB1_6:
        test rax, rax
        je xt_LBB1_11
        cmp byte[rdx], 0
        je xt_LBB1_11
        cmp byte[rdi + rax - 1], 47
        je xt_LBB1_11
        cmp rax, 4094
        jbe xt_LBB1_10
xt_LBB1_3:
        xor eax, eax
        ret
xt_LBB1_10:
        mov byte[rdi + rax], 47
        inc rax
xt_LBB1_11:
        push rbp
        mov rbp, rsp
        mov eax, eax
xt_LBB1_12:
        mov cl, byte[rdx]
        test cl, cl
        je xt_LBB1_16
        cmp rax, 4094
        ja xt_LBB1_14
        inc rdx
        mov byte[rdi + rax], cl
        inc rax
        jmp xt_LBB1_12
xt_LBB1_16:
        mov byte[rdi + rax], 0
        push 1
        pop rax
        jmp xt_LBB1_17
xt_LBB1_14:
        xor eax, eax
xt_LBB1_17:
        pop rbp
        ret
physical:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, -48
        xor eax, eax
        cmp cl, 9
        ja xt_LBB2_3
        cmp byte[rdi + 1], 58
        jne xt_LBB2_3
        xor eax, eax
        cmp byte[rdi + 2], 47
        sete al
xt_LBB2_3:
        pop rbp
        ret
trim_path:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rbx, [edit]
        mov rdi, rbx
        call length
        mov r14d, eax
        mov rdi, rbx
        call root_length
        mov ecx, r14d
        mov eax, eax
xt_LBB3_1:
        cmp rcx, rax
        jbe xt_LBB3_4
        cmp byte[rcx + rbx - 1], 47
        jne xt_LBB3_4
        mov byte[rcx + rbx - 1], 0
        dec rcx
        jmp xt_LBB3_1
xt_LBB3_4:
        pop rbx
        pop r14
        pop rbp
        ret
read_folder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        lea rax, [xt_L_str_9]
        mov qword[message], rax
        call media_generation
        mov r14, rax
        mov qword[rbp - 72], rbx
        mov rdi, rbx
        call qword[count_entries]
        xor r15d, r15d
        cmp rax, 65027
        ja xt_LBB4_52
        mov r12, rax
        test rax, rax
        je xt_LBB4_2
        imul rdx, r12, 1032
        xor r15d, r15d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jle xt_LBB4_8
        mov r10, rax
        mov qword[rbp - 80], r14
        mov rax, r12
        shl rax, 10
        add rax, r10
        mov qword[rbp - 64], rax
        lea rax, [r10 + 32]
        mov qword[rbp - 112], rax
        lea rax, [r10 + 24]
        mov qword[rbp - 104], rax
        mov dword[rbp - 44], 0
        mov qword[rbp - 56], r10
        mov qword[rbp - 88], r12
xt_LBB4_11:
        mov r9d, r15d
        sub r12, r9
        jbe xt_LBB4_12
        cmp r12, 8
        push 8
        pop rax
        cmovge r12, rax
        mov rcx, r9
        shl rcx, 10
        add rcx, r10
        push 11
        pop rdi
        push 32
        pop rsi
        mov rdx, qword[rbp - 72]
        mov r8, r12
        call native_call
        test rax, rax
        js xt_LBB4_53
        lea rax, [rdx - 1]
        cmp rax, r12
        jae xt_LBB4_53
        xor ebx, ebx
        mov r10, qword[rbp - 56]
        mov r11, qword[rbp - 64]
        mov qword[rbp - 96], rdx
xt_LBB4_16:
        mov ecx, r15d
        mov r8, rcx
        shl r8, 10
        mov rax, qword[rbp - 104]
        add rax, r8
        add r8, qword[rbp - 112]
        mov esi, ebx
        cmp rdx, rsi
        jbe xt_LBB4_17
        shl rcx, 10
        lea r13, [r10 + rcx]
        lea rdi, [r10 + rcx]
        add rdi, 32
        cmp byte[r10 + rcx + 32], 0
        jne xt_LBB4_30
        xor ecx, ecx
xt_LBB4_20:
        cmp rcx, 8
        je xt_LBB4_21
        mov sil, byte[r8 + rcx - 16]
        cmp sil, 32
        je xt_LBB4_23
        mov byte[r8 + rcx], sil
        inc rcx
        jmp xt_LBB4_20
xt_LBB4_21:
        push 8
        pop rcx
xt_LBB4_23:
        cmp byte[r13 + 24], 32
        je xt_LBB4_29
        mov r9d, ecx
        mov byte[rdi + r9], 46
        add ecx, 4
        xor esi, esi
xt_LBB4_25:
        cmp rsi, -3
        je xt_LBB4_29
        mov r8b, byte[rax]
        cmp r8b, 32
        je xt_LBB4_28
        mov byte[rax + r9 + 9], r8b
        inc rax
        dec rsi
        jmp xt_LBB4_25
xt_LBB4_28:
        sub r9d, esi
        inc r9d
        mov ecx, r9d
xt_LBB4_29:
        mov eax, ecx
        mov byte[rdi + rax], 0
xt_LBB4_30:
        mov r12, r15
        test byte[r13], 16
        jne xt_LBB4_47
        cmp dword[dialog], 3
        je xt_LBB4_48
        mov r15, qword[extensions]
        test r15, r15
        je xt_LBB4_47
        mov r14b, byte[r15]
        test r14b, r14b
        je xt_LBB4_47
        call sort_suffix
        mov r11, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        mov cl, 1
xt_LBB4_36:
        test cl, cl
        je xt_LBB4_48
        xor esi, esi
xt_LBB4_38:
        mov edx, esi
        movzx ecx, byte[r15 + rdx]
        test ecx, ecx
        je xt_LBB4_41
        cmp ecx, 44
        je xt_LBB4_41
        movsx esi, cl
        lea edi, [rsi - 65]
        lea r8d, [rsi + 32]
        cmp edi, 26
        cmovae r8d, esi
        movzx esi, byte[rax + rdx]
        lea edi, [rsi - 65]
        lea r9d, [rsi + 32]
        cmp dil, 26
        cmovae r9d, esi
        lea esi, [rdx + 1]
        cmp r8d, r9d
        je xt_LBB4_38
xt_LBB4_41:
        cmp byte[rax + rdx], 0
        jne xt_LBB4_44
        test cl, cl
        je xt_LBB4_47
        movzx ecx, cl
        cmp ecx, 44
        je xt_LBB4_47
xt_LBB4_44:
        test r14b, r14b
        je xt_LBB4_35
        movzx ecx, r14b
        cmp ecx, 44
        je xt_LBB4_35
        mov r14b, byte[r15 + 1]
        inc r15
        jmp xt_LBB4_44
xt_LBB4_35:
        cmp r14b, 1
        sbb r15, -1
        mov r14b, byte[r15]
        mov ecx, r14d
        jmp xt_LBB4_36
xt_LBB4_47:
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        inc ecx
        mov dword[rbp - 44], ecx
        mov qword[r11 + 8*rax], r13
xt_LBB4_48:
        inc ebx
        mov r15, r12
        inc r15d
        mov rdx, qword[rbp - 96]
        jmp xt_LBB4_16
xt_LBB4_17:
        mov r12, qword[rbp - 88]
        jmp xt_LBB4_11
xt_LBB4_2:
        mov qword[rbp - 64], 0
        mov qword[rbp - 56], 0
        xor ebx, ebx
        jmp xt_LBB4_3
xt_LBB4_8:
        lea rax, [xt_L_str_10]
        jmp xt_LBB4_9
xt_LBB4_12:
        mov r14, qword[rbp - 80]
        mov ebx, dword[rbp - 44]
xt_LBB4_3:
        call media_generation
        cmp r14, rax
        jne xt_LBB4_4
        mov qword[generation], r14
        mov rdx, qword[items]
        test rdx, rdx
        je xt_LBB4_51
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
xt_LBB4_51:
        mov rax, qword[rbp - 56]
        mov qword[items], rax
        mov rax, qword[rbp - 64]
        mov qword[order], rax
        and dword[top], 0
        mov dword[total], ebx
        and dword[selected], 0
        lea rdi, [path]
        lea rdx, [xt_L_str_4]
        mov rsi, qword[rbp - 72]
        call join
        call discover
        call sort
        and dword[selected], 0
        and qword[message], 0
        push 1
        pop r15
        jmp xt_LBB4_52
xt_LBB4_4:
        mov rdx, qword[rbp - 56]
        test rdx, rdx
        je xt_LBB4_6
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
xt_LBB4_6:
        lea rax, [xt_L_str_11]
xt_LBB4_9:
        mov qword[message], rax
        xor r15d, r15d
        jmp xt_LBB4_52
xt_LBB4_53:
        xor r15d, r15d
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
xt_LBB4_52:
        mov eax, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
xt_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne xt_LBB5_1
        pop rbp
        ret
scroll_to:
        push rbp
        mov rbp, rsp
        mov eax, dword[total]
        cmp eax, 20
        jb xt_LBB6_2
        xor ecx, ecx
        test rdi, rdi
        cmovg rcx, rdi
        add eax, -19
        cmp rdi, rax
        cmovg ecx, eax
        mov eax, dword[selected]
        add eax, ecx
        sub eax, dword[top]
        mov dword[selected], eax
        mov dword[top], ecx
xt_LBB6_2:
        pop rbp
        ret
drag_scroll:
        push rbp
        mov rbp, rsp
        mov esi, dword[total]
        mov eax, 6156
        xor edx, edx
        div esi
        cmp eax, 6
        push 5
        pop rdx
        cmovae edx, eax
        mov ecx, 324
        sub ecx, edx
        sub edi, dword[grab]
        add edi, -61
        movsxd rax, edi
        add esi, -19
        imul rsi, rax
        mov di, 2
        mov eax, ecx
        cwd
        idiv di
        movsx rax, ax
        add rax, rsi
        movsxd rcx, ecx
        cqo
        idiv rcx
        mov rdi, rax
        pop rbp
        jmp scroll_to
action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, edi
        mov eax, dword[dialog]
        test eax, eax
        setne cl
        lea edx, [r14 - 63]
        cmp edx, 2
        setb dl
        test dl, cl
        jne xt_LBB8_3
        mov ecx, r14d
        xor ecx, 62
        mov edx, eax
        xor edx, 2
        or edx, ecx
        jne xt_LBB8_4
        mov dword[editing], 2
        and dword[cursor], 0
        mov byte[edit], 0
        and qword[message], 0
xt_LBB8_3:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xt_LBB8_4:
        xor eax, 3
        or ecx, eax
        jne xt_LBB8_7
        lea rdi, [path]
xt_LBB8_6:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp choose
xt_LBB8_7:
        cmp r14d, 14
        je xt_LBB8_50
        cmp r14d, 15
        je xt_LBB8_16
        cmp r14d, 88
        je xt_LBB8_48
        cmp r14d, 60
        je xt_LBB8_45
        cmp r14d, 64
        je xt_LBB8_17
        cmp r14d, 65
        je xt_LBB8_39
        cmp r14d, 87
        je xt_LBB8_16
        cmp r14d, 59
        jne xt_LBB8_41
        mov byte[help], 1
        jmp xt_LBB8_3
xt_LBB8_16:
        lea rbx, [edit]
        lea rsi, [path]
        lea rdx, [xt_L_str_4]
        mov rdi, rbx
        call join
        mov rdi, rbx
        call length
        mov dword[cursor], eax
        mov dword[editing], 1
        jmp xt_LBB8_3
xt_LBB8_17:
        call media_generation
        mov r15, rax
        call ft_allocate
        test eax, eax
        je xt_LBB8_56
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov r14, rax
        add rax, -1048577
        lea rbx, [xt_L_str_65]
        cmp rax, -1048552
        jb xt_LBB8_57
        mov r12, qword[transfer]
        cmp dword[r12], 826690635
        jne xt_LBB8_57
        mov r13d, dword[r12 + 4]
        lea eax, [r13 - 3]
        cmp eax, 1
        ja xt_LBB8_57
        mov eax, dword[r12 + 16]
        test eax, eax
        je xt_LBB8_57
        cmp qword[r12 + 8], r15
        jne xt_LBB8_82
        mov dword[rbp - 64], eax
        mov dword[ft_used], r14d
        lea esi, [r14 - 24]
        lea rdi, [r12 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 48], esi
        call ft_length
        lea rbx, [xt_L_str_67]
        test eax, eax
        je xt_LBB8_57
        mov r15d, eax
        cmp eax, dword[rbp - 48]
        sete al
        cmp r15d, 4096
        setae cl
        or cl, al
        jne xt_LBB8_57
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call ft_directory
        test eax, eax
        je xt_LBB8_57
        and r15d, 4088
        add r15d, 32
        cmp r15d, dword[r12 + 20]
        jne xt_LBB8_57
        lea rbx, [xt_L_str_68]
        sub r14d, r15d
        jb xt_LBB8_57
        push 24
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        cmp dword[rbp - 64], eax
        ja xt_LBB8_57
        cmp r13d, 3
        lea rax, [xt_L_str_69]
        lea rsi, [xt_L_str_70]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r12 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r12 + 16], 1
        lea rcx, [xt_L_str_71]
        lea rsi, [xt_L_str_72]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        cmp dword[r12 + 4], 4
        jne xt_LBB8_110
        mov rbx, qword[generation]
        call media_generation
        cmp rbx, rax
        jne xt_LBB8_111
        mov r14, qword[generation]
        and dword[ft_done], 0
        call ft_revision
        lea rbx, [xt_L_str_73]
        cmp rax, qword[ft_seen]
        jne xt_LBB8_113
        mov rax, qword[transfer]
        cmp r14, qword[rax + 8]
        jne xt_LBB8_112
        xor edi, edi
        call ft_walk
        test rax, rax
        je xt_LBB8_114
xt_LBB8_34:
        mov rbx, rax
        mov r14d, dword[ft_done]
        test r14d, r14d
        je xt_LBB8_113
        lea rsi, [xt_L_str_74]
        xor r15d, r15d
xt_LBB8_36:
        lea rbx, [ft_message]
        mov rdi, rbx
        call ft_append
        mov rdi, rax
        mov esi, r14d
        call ft_number
        test r15b, r15b
        jne xt_LBB8_38
        lea rsi, [xt_L_str_77]
        mov rdi, rax
        call ft_append
        mov rcx, qword[transfer]
        mov esi, dword[rcx + 16]
        mov rdi, rax
        call ft_number
xt_LBB8_38:
        cmp r14d, 1
        lea rsi, [xt_L_str_78]
        lea rcx, [xt_L_str_79]
        cmovne rsi, rcx
        test r15b, r15b
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        jmp xt_LBB8_113
xt_LBB8_39:
        call discover
        mov eax, dword[volume_count]
        test eax, eax
        je xt_LBB8_3
        mov ecx, dword[current]
        inc ecx
        xor edi, edi
        cmp ecx, eax
        cmovb edi, ecx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp select_volume
xt_LBB8_41:
        mov eax, dword[total]
        test eax, eax
        je xt_LBB8_3
        mov ecx, r14d
        and ecx, -2
        cmp ecx, 336
        je xt_LBB8_62
        cmp ecx, 328
        jne xt_LBB8_63
        cmp r14d, 328
        push 1
        pop rax
        push 19
        pop rcx
        cmove ecx, eax
        mov eax, dword[selected]
        xor edx, edx
        sub eax, ecx
        cmovb eax, edx
        jmp xt_LBB8_67
xt_LBB8_45:
        mov ecx, dword[mode]
        test ecx, ecx
        je xt_LBB8_58
        cmp ecx, 2
        jne xt_LBB8_60
        push 6
        jmp xt_LBB8_59
xt_LBB8_48:
        lea rdi, [path]
        call read_folder
        test eax, eax
        jne xt_LBB8_3
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp discover
xt_LBB8_50:
        lea rbx, [target]
        lea rsi, [path]
        lea rdx, [xt_L_str_4]
        mov rdi, rbx
        call join
        mov rdi, rbx
        call length
        mov r14d, eax
        mov rdi, rbx
        call root_length
        mov edx, r14d
        mov ecx, eax
        cmp r14d, eax
        cmovb eax, r14d
        inc r14d
xt_LBB8_51:
        mov rsi, rdx
        cmp rdx, rcx
        jbe xt_LBB8_53
        lea rdx, [rsi - 1]
        dec r14d
        cmp byte[rsi + rbx - 1], 47
        jne xt_LBB8_51
        jmp xt_LBB8_54
xt_LBB8_53:
        mov r14d, eax
xt_LBB8_54:
        cmp rcx, rsi
        sbb r14d, 0
        mov byte[r14 + rbx], 0
        mov rdi, rbx
xt_LBB8_55:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp read_folder
xt_LBB8_56:
        lea rbx, [xt_L_str_64]
xt_LBB8_57:
        mov qword[message], rbx
        jmp xt_LBB8_3
xt_LBB8_58:
        push 2
xt_LBB8_59:
        pop rax
        jmp xt_LBB8_61
xt_LBB8_60:
        xor eax, eax
        cmp ecx, 6
        sete al
        shl eax, 2
xt_LBB8_61:
        mov dword[mode], eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp sort
xt_LBB8_62:
        cmp r14d, 336
        push 1
        pop rcx
        push 19
        pop rdx
        cmove edx, ecx
        add edx, dword[selected]
        mov dword[selected], edx
        cmp edx, eax
        jb xt_LBB8_3
        jmp xt_LBB8_66
xt_LBB8_63:
        cmp r14d, 335
        je xt_LBB8_66
        cmp r14d, 327
        jne xt_LBB8_68
        and dword[selected], 0
        jmp xt_LBB8_3
xt_LBB8_66:
        dec eax
xt_LBB8_67:
        mov dword[selected], eax
        jmp xt_LBB8_3
xt_LBB8_68:
        cmp r14d, 63
        ja xt_LBB8_3
        mov eax, r14d
        mov rcx, -6917529027372646400
        bt rcx, rax
        jae xt_LBB8_3
        mov rax, qword[order]
        mov ecx, dword[selected]
        mov r13, qword[rax + 8*rcx]
        lea rbx, [r13 + 32]
        lea rdi, [target]
        lea rsi, [path]
        mov rdx, rbx
        call join
        test eax, eax
        je xt_LBB8_83
        mov r15, qword[generation]
        call media_generation
        cmp r15, rax
        jne xt_LBB8_84
        cmp r14d, 63
        jne xt_LBB8_85
        mov rax, qword[generation]
        mov qword[rbp - 48], rax
        lea rdi, [path]
        mov esi, 4096
        call ft_length
        mov r15d, eax
        lea eax, [r15 - 4096]
        cmp eax, -4095
        jb xt_LBB8_88
        lea r12, [path]
        mov rdi, r12
        mov esi, r15d
        call ft_directory
        test eax, eax
        je xt_LBB8_88
        call ft_allocate
        test eax, eax
        je xt_LBB8_88
        mov r14, qword[transfer]
        mov rax, 18006559819
        mov qword[r14], rax
        mov rax, qword[rbp - 48]
        mov qword[r14 + 8], rax
        and dword[r14 + 16], 0
        mov eax, r15d
        and r15d, 4088
        lea ecx, [r15 + 8]
        lea rdx, [r15 + 32]
        mov dword[ft_used], edx
        mov qword[rbp - 56], rdx
        mov dword[r14 + 20], edx
        lea rdx, [r14 + 24]
        mov qword[rbp - 48], rdx
        xor edx, edx
xt_LBB8_77:
        cmp rcx, rdx
        je xt_LBB8_93
        cmp rdx, rax
        jae xt_LBB8_80
        mov sil, byte[rdx + r12]
        jmp xt_LBB8_81
xt_LBB8_80:
        xor esi, esi
xt_LBB8_81:
        mov byte[r14 + rdx + 24], sil
        inc rdx
        jmp xt_LBB8_77
xt_LBB8_82:
        lea rbx, [xt_L_str_66]
        jmp xt_LBB8_57
xt_LBB8_83:
        lea rax, [xt_L_str_57]
        jmp xt_LBB8_89
xt_LBB8_84:
        lea rax, [xt_L_str_11]
        jmp xt_LBB8_89
xt_LBB8_85:
        test byte[r13], 16
        jne xt_LBB8_90
        mov eax, r14d
        xor eax, 28
        mov ecx, dword[dialog]
        mov edx, ecx
        xor edx, 1
        or edx, eax
        jne xt_LBB8_91
        lea rdi, [target]
        jmp xt_LBB8_6
xt_LBB8_88:
        lea rax, [xt_L_str_58]
xt_LBB8_89:
        mov qword[message], rax
        jmp xt_LBB8_3
xt_LBB8_90:
        lea rdi, [target]
        jmp xt_LBB8_55
xt_LBB8_91:
        xor ecx, 2
        or eax, ecx
        jne xt_LBB8_98
        lea r14, [edit]
        lea rdx, [xt_L_str_4]
        mov rdi, r14
        mov rsi, rbx
        call join
        mov rdi, r14
        call length
        mov dword[cursor], eax
        xor edi, edi
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp save_selection
xt_LBB8_93:
        mov rax, qword[r13 + 8]
        mov qword[rbp - 64], rax
        mov eax, dword[r13 + 28]
        mov dword[rbp - 72], eax
        mov eax, dword[r13]
        mov dword[rbp - 68], eax
        mov rdi, rbx
        mov esi, 4096
        call ft_name
        lea r13, [xt_L_str_87]
        test eax, eax
        je xt_LBB8_97
        mov r12d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 48]
        mov rdx, rbx
        mov ecx, eax
        call ft_join
        test eax, eax
        je xt_LBB8_97
        mov eax, r12d
        and eax, -8
        lea esi, [rax + 24]
        mov ecx, 1048544
        sub ecx, r15d
        cmp esi, ecx
        jbe xt_LBB8_103
        lea r13, [xt_L_str_88]
xt_LBB8_97:
        mov qword[message], r13
        jmp xt_LBB8_3
xt_LBB8_98:
        cmp r14d, 61
        jne xt_LBB8_100
        lea rdx, [xt_L_str_61]
        lea rcx, [target]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        jmp xt_LBB8_101
xt_LBB8_100:
        lea rdi, [target]
        call qword[open_path]
xt_LBB8_101:
        test rax, rax
        jns xt_LBB8_3
        lea rax, [xt_L_str_62]
        jmp xt_LBB8_89
xt_LBB8_103:
        add eax, 8
        mov rdx, qword[rbp - 56]
        lea rcx, [r14 + rdx]
        mov rdi, qword[rbp - 64]
        mov qword[r14 + rdx], rdi
        mov edi, dword[rbp - 72]
        mov dword[r14 + rdx + 8], edi
        mov edi, dword[rbp - 68]
        mov dword[r14 + rdx + 12], edi
        mov edx, r12d
        xor edi, edi
xt_LBB8_104:
        cmp rax, rdi
        je xt_LBB8_109
        cmp rdi, rdx
        jae xt_LBB8_107
        mov r8b, byte[rbx + rdi]
        jmp xt_LBB8_108
xt_LBB8_107:
        xor r8d, r8d
xt_LBB8_108:
        mov byte[rcx + rdi + 16], r8b
        inc rdi
        jmp xt_LBB8_104
xt_LBB8_109:
        add esi, dword[rbp - 56]
        mov dword[ft_used], esi
        inc dword[r14 + 16]
        and qword[message], 0
        mov rdi, r14
        call ft_push
        test rax, rax
        lea rax, [xt_L_str_60]
        lea rcx, [xt_L_str_59]
        cmove rcx, rax
        mov qword[message], rcx
        jmp xt_LBB8_3
xt_LBB8_110:
        lea rbx, [xt_L_str_56]
        jmp xt_LBB8_57
xt_LBB8_111:
        lea rbx, [xt_L_str_11]
        jmp xt_LBB8_57
xt_LBB8_112:
        lea rbx, [xt_L_str_66]
xt_LBB8_113:
        lea rdi, [path]
        call read_folder
        test eax, eax
        je xt_LBB8_3
        jmp xt_LBB8_57
xt_LBB8_114:
        call ft_revision
        cmp rax, qword[ft_seen]
        jne xt_LBB8_113
        push 1
        pop rdi
        call ft_walk
        test rax, rax
        jne xt_LBB8_34
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        jne xt_LBB8_118
        mov rdi, qword[ft_seen]
        call ft_pop_at
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [xt_L_str_75]
        lea rsi, [xt_L_str_76]
        cmove rsi, rax
        jmp xt_LBB8_119
xt_LBB8_118:
        lea rsi, [xt_L_str_76]
xt_LBB8_119:
        mov r15b, 1
        mov r14d, dword[ft_done]
        jmp xt_LBB8_36
select_volume:
        cmp edi, dword[volume_count]
        jae xt_LBB9_2
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [volumes]
        lea rdi, [rcx + 8*rax]
        call read_folder
        test eax, eax
        pop rbp
        je discover
xt_LBB9_2:
        ret
sort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov eax, dword[total]
        mov rdx, qword[order]
        mov qword[rbp - 64], rax
        test rax, rax
        je xt_LBB10_1
        mov eax, dword[selected]
        mov rax, qword[rdx + 8*rax]
        mov qword[rbp - 80], rax
        jmp xt_LBB10_3
xt_LBB10_1:
        mov qword[rbp - 80], 0
xt_LBB10_3:
        mov esi, dword[mode]
        mov eax, esi
        and eax, 6
        mov dword[rbp - 68], eax
        mov rax, qword[rbp - 64]
        mov edi, eax
        mov qword[rbp - 88], rdx
        mov dword[rbp - 44], esi
xt_LBB10_4:
        cmp edi, 1
        jbe xt_LBB10_5
        shr edi, 1
        mov eax, edi
        mov r8d, edi
        neg r8d
        mov dword[rbp - 52], edi
        mov dword[rbp - 48], r8d
xt_LBB10_9:
        cmp rax, qword[rbp - 64]
        jae xt_LBB10_4
        mov rbx, qword[rdx + 8*rax]
        lea rcx, [rbx + 32]
        mov qword[rbp - 96], rcx
        mov qword[rbp - 104], rax
        mov r12d, eax
xt_LBB10_11:
        mov r15d, eax
        sub r12d, edi
        jb xt_LBB10_26
        add eax, r8d
        mov r13, qword[rdx + 8*rax]
        mov ecx, dword[rbx]
        mov eax, dword[r13]
        xor eax, ecx
        test al, 16
        jne xt_LBB10_13
        lea r14, [r13 + 32]
        cmp esi, 6
        jne xt_LBB10_16
        mov rcx, qword[rbx + 8]
        mov rax, qword[r13 + 8]
xt_LBB10_20:
        cmp rax, rcx
        seta al
        sbb al, 0
        movsx eax, al
        jmp xt_LBB10_21
xt_LBB10_13:
        and ecx, 16
        jmp xt_LBB10_24
xt_LBB10_16:
        cmp dword[rbp - 68], 2
        jne xt_LBB10_18
        mov rdi, qword[rbp - 96]
        call sort_suffix
        mov qword[rbp - 112], rax
        mov rdi, r14
        call sort_suffix
        mov rdi, qword[rbp - 112]
        mov rsi, rax
        call sort_text
        mov r8d, dword[rbp - 48]
        mov edi, dword[rbp - 52]
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 88]
xt_LBB10_21:
        test eax, eax
        je xt_LBB10_22
        jmp xt_LBB10_23
xt_LBB10_18:
        cmp esi, 4
        jb xt_LBB10_22
        mov eax, dword[r13 + 28]
        mov ecx, dword[rbx + 28]
        jmp xt_LBB10_20
xt_LBB10_22:
        mov rdi, qword[rbp - 96]
        mov rsi, r14
        call sort_text
        mov r8d, dword[rbp - 48]
        mov edi, dword[rbp - 52]
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 88]
xt_LBB10_23:
        mov ecx, eax
        neg ecx
        test sil, 1
        cmove ecx, eax
        shr ecx, 31
xt_LBB10_24:
        test ecx, ecx
        je xt_LBB10_26
        mov qword[rdx + 8*r15], r13
        mov eax, r12d
        jmp xt_LBB10_11
xt_LBB10_26:
        mov qword[rdx + 8*r15], rbx
        mov rax, qword[rbp - 104]
        inc rax
        jmp xt_LBB10_9
xt_LBB10_5:
        xor eax, eax
        mov rcx, qword[rbp - 80]
xt_LBB10_6:
        cmp qword[rbp - 64], rax
        je xt_LBB10_7
        cmp qword[rdx + 8*rax], rcx
        jne xt_LBB10_29
        mov dword[selected], eax
xt_LBB10_29:
        inc rax
        jmp xt_LBB10_6
xt_LBB10_7:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
save_selection:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov ebx, edi
        lea r14, [edit]
        mov rdi, r14
        mov esi, 4096
        call ft_name
        test eax, eax
        je xt_LBB11_11
        cmp byte[edit], 32
        je xt_LBB11_11
        mov r15d, eax
        lea eax, [r15 - 1]
        movzx eax, byte[rax + r14]
        cmp eax, 32
        je xt_LBB11_11
        cmp eax, 46
        je xt_LBB11_11
        lea rdi, [target]
        lea rsi, [path]
        lea r14, [edit]
        mov rdx, r14
        call join
        test eax, eax
        je xt_LBB11_11
        mov eax, r15d
        xor ecx, ecx
        mov rdx, -3458760098594160640
xt_LBB11_6:
        cmp rax, rcx
        je xt_LBB11_12
        movzx esi, byte[rcx + r14]
        cmp rsi, 63
        ja xt_LBB11_8
        bt rdx, rsi
        jb xt_LBB11_11
xt_LBB11_8:
        cmp esi, 124
        je xt_LBB11_11
        inc rcx
        jmp xt_LBB11_6
xt_LBB11_11:
        lea rax, [xt_L_str_89]
        mov qword[message], rax
        mov dword[editing], 2
xt_LBB11_19:
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
xt_LBB11_12:
        lea rdi, [target]
        lea rsi, [rbp - 96]
        call ft_stat
        test rax, rax
        je xt_LBB11_15
        cmp rax, -3
        jne xt_LBB11_16
xt_LBB11_14:
        lea rdi, [target]
        call choose
        jmp xt_LBB11_19
xt_LBB11_15:
        test byte[rbp - 88], 17
        je xt_LBB11_17
xt_LBB11_16:
        mov dword[editing], 2
        lea rax, [xt_L_str_90]
        mov qword[message], rax
        jmp xt_LBB11_19
xt_LBB11_17:
        test ebx, ebx
        jne xt_LBB11_14
        mov dword[editing], 3
        jmp xt_LBB11_19
root_length:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call physical
        test eax, eax
        je xt_LBB12_2
        push 3
        jmp xt_LBB12_17
xt_LBB12_2:
        cmp byte[rbx], 47
        jne xt_LBB12_16
        movzx eax, byte[rbx + 1]
        cmp eax, 118
        je xt_LBB12_10
        cmp eax, 116
        jne xt_LBB12_16
        cmp byte[rbx + 2], 109
        jne xt_LBB12_16
        cmp byte[rbx + 3], 112
        jne xt_LBB12_16
        mov al, byte[rbx + 4]
        add al, -48
        cmp al, 9
        ja xt_LBB12_16
        cmp byte[rbx + 5], 47
        jne xt_LBB12_16
        push 6
        jmp xt_LBB12_17
xt_LBB12_10:
        cmp byte[rbx + 2], 100
        jne xt_LBB12_16
        mov al, byte[rbx + 3]
        and al, -8
        cmp al, 48
        jne xt_LBB12_16
        cmp byte[rbx + 4], 47
        jne xt_LBB12_16
        mov al, byte[rbx + 5]
        add al, -49
        cmp al, 3
        ja xt_LBB12_16
        cmp byte[rbx + 6], 47
        jne xt_LBB12_16
        push 7
        jmp xt_LBB12_17
xt_LBB12_16:
        push 1
xt_LBB12_17:
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
discover:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rdi, [removable]
        call physical_volumes
        mov r12d, eax
        xor r13d, r13d
        push 13
        pop rbx
        push 73
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r15, rax
        push 74
        pop rsi
        push 4
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        and dword[volume_count], 0
        lea rbx, [volumes]
        xor edi, edi
xt_LBB13_1:
        cmp edi, 10
        je xt_LBB13_2
        bt r12d, edi
        jae xt_LBB13_13
        mov ecx, r13d
        lea edx, [r13 + 1]
        mov dword[volume_count], edx
        lea esi, [rdi + 48]
        mov byte[rbx + 8*rcx], sil
        mov word[rbx + 8*rcx + 1], 12090
        mov byte[rbx + 8*rcx + 3], 0
        mov r13d, edx
xt_LBB13_13:
        inc edi
        jmp xt_LBB13_1
xt_LBB13_2:
        mov qword[rbp - 48], rax
        xor r14d, r14d
        mov qword[rbp - 56], r15
xt_LBB13_3:
        cmp r14d, 10
        je xt_LBB13_4
        test r15, r15
        js xt_LBB13_17
        bt r15, r14
        jae xt_LBB13_17
        lea r15d, [r13 + 1]
        mov dword[volume_count], r15d
        mov eax, r13d
        lea r12, [rbx + 8*rax]
        mov rdi, r12
        lea rsi, [xt_L_str_12]
        lea rdx, [xt_L_str_4]
        call join
        lea eax, [r14 + 48]
        mov byte[r12 + 4], al
        mov r13d, r15d
        mov r15, qword[rbp - 56]
xt_LBB13_17:
        inc r14d
        jmp xt_LBB13_3
xt_LBB13_4:
        xor r15d, r15d
        lea r12, [xt_L_str_4]
        mov rax, qword[rbp - 48]
xt_LBB13_5:
        cmp r15d, 32
        je xt_LBB13_6
        test rax, rax
        js xt_LBB13_21
        bt rax, r15
        jae xt_LBB13_21
        lea r14d, [r13 + 1]
        mov dword[volume_count], r14d
        mov eax, r13d
        lea r13, [rbx + 8*rax]
        mov rdi, r13
        lea rsi, [xt_L_str_13]
        mov rdx, r12
        call join
        mov eax, r15d
        shr eax, 2
        or al, 48
        mov byte[r13 + 3], al
        mov eax, r15d
        and al, 3
        add al, 49
        mov byte[r13 + 5], al
        mov r13d, r14d
        mov rax, qword[rbp - 48]
xt_LBB13_21:
        inc r15d
        jmp xt_LBB13_5
xt_LBB13_6:
        lea rdx, [path]
        xor r14d, r14d
        push 12
        pop r15
        mov esi, 844123478
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r12, rax
        mov ecx, dword[volume_count]
        mov dword[current], ecx
xt_LBB13_7:
        mov eax, ecx
        cmp r14, rax
        jae xt_LBB13_23
        test r12, r12
        js xt_LBB13_22
        mov esi, 844123478
        mov rdi, r15
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov ecx, dword[volume_count]
        cmp r12, rax
        je xt_LBB13_10
xt_LBB13_22:
        inc r14
        add rbx, 8
        jmp xt_LBB13_7
xt_LBB13_23:
        mov r14d, dword[current]
        jmp xt_LBB13_24
xt_LBB13_10:
        mov dword[current], r14d
xt_LBB13_24:
        xor eax, eax
        cmp r14d, ecx
        jae xt_LBB13_26
        push 5
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        sub r14d, edx
        mov eax, r14d
xt_LBB13_26:
        mov dword[volume_start], eax
        lea rdx, [path]
        lea rcx, [disk_label]
        push 13
        pop rdi
        push 119
        pop rsi
        mov r8d, 385
        xor r9d, r9d
        call native_call
        test rax, rax
        jg xt_LBB13_28
        mov byte[disk_label], 0
xt_LBB13_28:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sort_suffix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
xt_LBB14_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je xt_LBB14_4
        test edx, edx
        je xt_LBB14_3
        jmp xt_LBB14_5
xt_LBB14_4:
        lea rcx, [rax + 1]
xt_LBB14_5:
        inc rax
        jmp xt_LBB14_1
xt_LBB14_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        shl edi, 16
        or edi, edx
        movsxd rdx, edi
        shl esi, 16
        or esi, ecx
        movsxd rcx, esi
        mov r8d, r8d
        push 13
        pop rdi
        mov esi, 157
        xor r9d, r9d
        pop rbp
        jmp native_call
text:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov r9, rdx
xt_LBB16_1:
        mov r10b, byte[r9]
        test r10b, r10b
        je xt_LBB16_4
        cmp eax, r8d
        jae xt_LBB16_4
        inc r9
        xor r11d, r11d
        cmp r10b, -64
        setge r11b
        add eax, r11d
        jmp xt_LBB16_1
xt_LBB16_4:
        test eax, eax
        je xt_LBB16_5
        shl edi, 16
        or edi, esi
        or ecx, 805306368
        mov esi, ecx
        mov ecx, eax
        pop rbp
        jmp draw_label
xt_LBB16_5:
        pop rbp
        ret
image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        mov edi, r8d
        call xtree_image
        shl r14d, 16
        or r14d, ebx
        shl r12d, 16
        or r12d, r15d
        push 13
        pop rdi
        push 24
        pop r9
        mov esi, 154
        mov rdx, rax
        mov rcx, r14
        mov r8, r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp native_call
value:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov r8, rdx
        mov byte[rbp - 12], 0
        push 19
        pop r9
        push 10
        pop r10
xt_LBB18_1:
        mov rax, r8
        xor edx, edx
        div r10
        or dl, 48
        mov r11d, r9d
        mov byte[rbp + r11 - 32], dl
        add edi, -8
        dec r9d
        cmp r8, 9
        mov r8, rax
        ja xt_LBB18_1
        lea rdx, [r11 + rbp]
        add rdx, -32
        push 20
        pop r8
        call text
        add rsp, 32
        pop rbp
        ret
sort_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 40]
        mov qword[rbx], rdi
        lea r14, [rbp - 32]
        mov qword[r14], rsi
xt_LBB19_1:
        mov rdi, rbx
        call sort_letter
        mov r15d, eax
        mov rdi, r14
        call sort_letter
        test r15d, r15d
        je xt_LBB19_3
        cmp r15d, eax
        je xt_LBB19_1
xt_LBB19_3:
        sub r15d, eax
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sort_letter:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        lea rdx, [rax + 1]
        mov qword[rdi], rdx
        movzx ecx, byte[rax]
        lea esi, [rcx - 65]
        cmp sil, 25
        ja xt_LBB20_2
        or ecx, 32
        mov eax, ecx
        jmp xt_LBB20_6
xt_LBB20_2:
        mov esi, ecx
        and sil, -2
        cmp sil, -48
        jne xt_LBB20_5
        movzx edx, byte[rdx]
        mov esi, edx
        and esi, -64
        cmp esi, 128
        jne xt_LBB20_5
        shl ecx, 6
        and edx, 63
        add rax, 2
        mov qword[rdi], rax
        lea eax, [rcx + rdx]
        add eax, -13328
        cmp eax, 32
        lea eax, [rcx + rdx - 13280]
        lea ecx, [rcx + rdx - 13312]
        cmovb ecx, eax
        lea edx, [rcx + 53248]
        cmp ecx, 1
        mov eax, 53329
        cmovne eax, edx
        jmp xt_LBB20_6
xt_LBB20_5:
        mov eax, ecx
        shl eax, 8
        cmp cl, -48
        cmovb eax, ecx
xt_LBB20_6:
        pop rbp
        ret
thumb_y:
        push rbp
        mov rbp, rsp
        mov ecx, dword[total]
        mov eax, 6156
        xor edx, edx
        div ecx
        cmp eax, 6
        push 5
        pop rdx
        cmovae edx, eax
        mov eax, 324
        sub eax, edx
        imul eax, dword[top]
        add ecx, -19
        xor edx, edx
        div ecx
        add eax, 61
        pop rbp
        ret
choose:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, qword[generation]
        call media_generation
        cmp r14, rax
        jne xt_LBB22_1
        mov rdi, rbx
        call length
        mov r14d, eax
        inc r14d
        mov rdi, qword[writer]
        mov rsi, rbx
        mov rdx, r14
        call send_path
        cmp rax, r14
        jne xt_LBB22_4
        mov byte[done], 1
        jmp xt_LBB22_6
xt_LBB22_1:
        lea rax, [xt_L_str_11]
        jmp xt_LBB22_5
xt_LBB22_4:
        lea rax, [xt_L_str_63]
xt_LBB22_5:
        mov qword[message], rax
        and dword[editing], 0
xt_LBB22_6:
        pop rbx
        pop r14
        pop rbp
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne xt_LBB23_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle xt_LBB23_2
        mov qword[transfer], rax
        jmp xt_LBB23_4
xt_LBB23_2:
        xor ebx, ebx
xt_LBB23_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
xt_LBB24_1:
        cmp rcx, rax
        je xt_LBB24_4
        cmp byte[rdi + rax], 0
        je xt_LBB24_5
        inc rax
        jmp xt_LBB24_1
xt_LBB24_4:
        mov eax, ecx
xt_LBB24_5:
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb xt_LBB25_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja xt_LBB25_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
xt_LBB25_3:
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne xt_LBB25_21
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
xt_LBB25_5:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae xt_LBB25_6
        mov r11d, r10d
        mov rcx, r11
xt_LBB25_8:
        cmp rdx, rcx
        je xt_LBB25_14
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je xt_LBB25_15
        cmp ebx, 58
        je xt_LBB25_20
        cmp ebx, 92
        je xt_LBB25_20
        cmp bl, 32
        jb xt_LBB25_20
        inc rcx
        jmp xt_LBB25_8
xt_LBB25_14:
        mov ecx, edx
xt_LBB25_15:
        mov ebx, ecx
        sub ebx, r10d
        je xt_LBB25_20
        cmp byte[rdi + r11], 46
        jne xt_LBB25_5
        cmp ebx, 2
        je xt_LBB25_19
        cmp ebx, 1
        jne xt_LBB25_5
        jmp xt_LBB25_20
xt_LBB25_19:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne xt_LBB25_5
        jmp xt_LBB25_20
xt_LBB25_6:
        mov eax, r8d
xt_LBB25_20:
        pop rbx
        pop rbp
xt_LBB25_21:
        ret
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
xt_LBB26_1:
        mov cl, byte[rsi]
        test cl, cl
        je xt_LBB26_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp xt_LBB26_1
xt_LBB26_3:
        mov byte[rax], 0
        pop rbp
        ret
ft_number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb xt_LBB27_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
xt_LBB27_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
ft_walk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], edi
        mov r15, qword[transfer]
        mov r12d, dword[r15 + 20]
        xor eax, eax
xt_LBB28_1:
        mov r14d, dword[ft_used]
        cmp eax, dword[r15 + 16]
        jae xt_LBB28_27
        mov esi, r14d
        sub esi, r12d
        jb xt_LBB28_3
        cmp esi, 17
        jb xt_LBB28_3
        mov dword[rbp - 48], eax
        mov eax, r12d
        mov qword[rbp - 56], rax
        lea rbx, [r15 + rax]
        add rbx, 16
        add esi, -16
        mov rdi, rbx
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        cmp eax, -4095
        jb xt_LBB28_6
        mov eax, r13d
        and eax, 4088
        add r12d, eax
        add r12d, 24
        cmp r12d, r14d
        ja xt_LBB28_8
        mov r14, r12
        lea rsi, [r15 + 24]
        lea r12, [ft_source]
        mov rdi, r12
        mov rdx, rbx
        mov ecx, r13d
        call ft_join
        test eax, eax
        je xt_LBB28_8
        lea rdi, [ft_target]
        lea rsi, [path]
        mov rdx, rbx
        mov ecx, r13d
        call ft_join
        test eax, eax
        je xt_LBB28_8
        mov rdi, r12
        lea rbx, [rbp - 128]
        mov rsi, rbx
        call ft_stat
        test rax, rax
        jne xt_LBB28_12
        add r15, qword[rbp - 56]
        mov rax, qword[rbp - 128]
        cmp rax, qword[r15]
        jne xt_LBB28_12
        mov rax, qword[rbp - 120]
        mov ecx, dword[r15 + 12]
        cmp rax, rcx
        jne xt_LBB28_12
        mov ecx, dword[r15 + 8]
        cmp ecx, dword[rbp - 112]
        jne xt_LBB28_12
        test al, 1
        je xt_LBB28_19
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        je xt_LBB28_18
xt_LBB28_19:
        lea rdi, [ft_target]
        mov rsi, rbx
        call ft_stat
        cmp rax, -3
        jne xt_LBB28_20
        cmp dword[rbp - 44], 0
        je xt_LBB28_26
        mov rax, qword[transfer]
        mov edi, dword[rax + 4]
        mov rcx, qword[rax + 8]
        mov rsi, r12
        lea rdx, [ft_target]
        call ft_mutate
        test rax, rax
        jne xt_LBB28_24
        inc dword[ft_done]
xt_LBB28_26:
        mov eax, dword[rbp - 48]
        inc eax
        mov r15, qword[transfer]
        mov r12, r14
        jmp xt_LBB28_1
xt_LBB28_12:
        lea rax, [xt_L_str_83]
        jmp xt_LBB28_28
xt_LBB28_8:
        lea rax, [xt_L_str_82]
        jmp xt_LBB28_28
xt_LBB28_20:
        test rax, rax
        lea rax, [xt_L_str_85]
        je xt_LBB28_28
        lea rax, [xt_L_str_86]
        jmp xt_LBB28_28
xt_LBB28_27:
        xor eax, eax
        cmp r12d, r14d
        lea rcx, [xt_L_str_68]
        cmovne rax, rcx
        jmp xt_LBB28_28
xt_LBB28_3:
        lea rax, [xt_L_str_68]
        jmp xt_LBB28_28
xt_LBB28_6:
        lea rax, [xt_L_str_81]
        jmp xt_LBB28_28
xt_LBB28_18:
        lea rax, [xt_L_str_84]
        jmp xt_LBB28_28
xt_LBB28_24:
        lea rax, [xt_L_str_80]
xt_LBB28_28:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ft_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call ft_length
        test eax, eax
        sete dl
        cmp eax, r14d
        sete sil
        xor ecx, ecx
        or sil, dl
        je xt_LBB29_1
xt_LBB29_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
xt_LBB29_1:
        cmp byte[rbx], 46
        jne xt_LBB29_5
        cmp eax, 1
        je xt_LBB29_11
        cmp eax, 2
        jne xt_LBB29_5
        cmp byte[rbx + 1], 46
        je xt_LBB29_11
xt_LBB29_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
xt_LBB29_6:
        cmp rdx, rsi
        je xt_LBB29_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja xt_LBB29_10
        bt rdi, r9
        jb xt_LBB29_11
xt_LBB29_10:
        inc rsi
        cmp r8b, 31
        ja xt_LBB29_6
        jmp xt_LBB29_11
xt_LBB29_7:
        mov ecx, eax
        jmp xt_LBB29_11
ft_join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r12, rsi
        mov r15, rdi
        mov rdi, rsi
        mov esi, 4096
        call ft_length
        lea ecx, [rax - 4096]
        cmp ecx, -4095
        jb xt_LBB30_1
        mov ecx, eax
        xor edx, edx
xt_LBB30_4:
        cmp rcx, rdx
        je xt_LBB30_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp xt_LBB30_4
xt_LBB30_5:
        cmp byte[r15 + rcx - 1], 47
        je xt_LBB30_7
        inc eax
        mov byte[r15 + rcx], 47
xt_LBB30_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe xt_LBB30_8
xt_LBB30_1:
        xor eax, eax
xt_LBB30_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xt_LBB30_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
xt_LBB30_9:
        cmp rbx, rdx
        je xt_LBB30_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp xt_LBB30_9
previous_char:
        push rbp
        mov rbp, rsp
        test edi, edi
        je xt_LBB31_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [edit]
xt_LBB31_3:
        test ecx, ecx
        je xt_LBB31_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl xt_LBB31_3
        jmp xt_LBB31_5
xt_LBB31_1:
        xor eax, eax
xt_LBB31_5:
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [edit]
        cmp byte[rdx + rcx], 0
        je xt_LBB32_2
xt_LBB32_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl xt_LBB32_1
xt_LBB32_2:
        pop rbp
        ret
xt_L_str:
        db 47,76,73,66,47,70,83,46,75,54,52,0
xt_L_str_1:
        db 102,115,46,111,112,101,110,0
xt_L_str_2:
        db 102,115,46,103,101,116,95,101,110,116,114,105,101,115,95,99,111,117,110,116,0
xt_L_str_3:
        db 47,0
xt_L_str_4:
        db 1 dup 0
xt_L_str_5:
        db 83,89,83,84,69,77,32,88,45,84,82,69,69,32,45,32,79,112,101,110,0
xt_L_str_6:
        db 83,89,83,84,69,77,32,88,45,84,82,69,69,32,45,32,83,97,118,101,32,97,115,0
xt_L_str_7:
        db 83,89,83,84,69,77,32,88,45,84,82,69,69,32,45,32,70,111,108,100,101,114,0
xt_L_str_8:
        db 83,89,83,84,69,77,32,88,45,84,82,69,69,32,70,73,76,69,32,66,82,79,87,83,69,82,0
xtree_main.scans:
        db 88,61,60,14,72,80,63,64,59
        align 16
request.selectors:
        db 64,112,105,112,101,58,64,115,97,118,101,58,64,100,105,114,112,58,0
xt_L_str_9:
        db 67,97,110,110,111,116,32,114,101,97,100,32,100,105,114,101,99,116,111,114,121,0
xt_L_str_10:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
xt_L_str_11:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,70,49,50,32,116,111,32,114,101,102,114,101,115,104,46,0
xt_L_str_12:
        db 47,116,109,112,48,47,0
xt_L_str_13:
        db 47,118,100,48,47,49,47,0
xt_L_str_14:
        db 91,78,97,109,101,93,0
xt_L_str_15:
        db 78,97,109,101,0
xt_L_str_16:
        db 91,69,120,116,101,110,115,105,111,110,93,0
xt_L_str_17:
        db 69,120,116,101,110,115,105,111,110,0
xt_L_str_18:
        db 91,83,105,122,101,93,0
xt_L_str_19:
        db 83,105,122,101,0
xt_L_str_20:
        db 91,68,97,116,101,93,0
xt_L_str_21:
        db 68,97,116,101,0
xt_L_str_22:
        db 60,68,73,82,62,0
xt_L_str_23:
        db 47,32,32,47,0
xt_L_str_24:
        db 69,120,105,115,116,105,110,103,32,102,105,108,101,46,32,69,110,116,101,114,32,116,111,32,99,111,110,102,105,114,109,32,114,101,112,108,97,99,101,109,101,110,116,44,32,69,115,99,32,116,111,32,99,97,110,99,101,108,0
xt_L_str_25:
        db 69,110,116,101,114,32,102,105,108,101,110,97,109,101,32,97,98,111,118,101,44,32,116,104,101,110,32,69,110,116,101,114,32,116,111,32,115,101,108,101,99,116,32,111,114,32,69,115,99,32,116,111,32,99,97,110,99,101,108,0
xt_L_str_26:
        db 69,110,116,101,114,32,111,112,101,110,32,32,32,32,69,115,99,32,99,97,110,99,101,108,0
xt_L_str_27:
        db 70,52,32,78,101,119,32,110,97,109,101,32,32,32,69,110,116,101,114,32,83,101,108,101,99,116,32,32,32,69,115,99,32,67,97,110,99,101,108,0
xt_L_str_28:
        db 69,110,116,101,114,32,79,112,101,110,32,32,32,69,115,99,32,67,97,110,99,101,108,0
xt_L_str_29:
        db 69,110,116,101,114,32,66,114,111,119,115,101,32,32,32,70,52,32,67,104,111,111,115,101,32,99,117,114,114,101,110,116,32,102,111,108,100,101,114,32,32,32,69,115,99,32,67,97,110,99,101,108,0
xt_L_str_30:
        db 70,49,32,72,101,108,112,32,32,70,50,32,83,111,114,116,32,32,70,51,32,86,105,101,119,32,32,70,53,32,67,111,112,121,32,32,70,54,32,80,97,115,116,101,32,32,70,55,32,68,105,115,107,32,32,70,49,50,32,82,101,102,114,101,115,104,32,32,84,97,98,32,80,97,116,104,0
xt_L_str_31:
        db 83,89,83,84,69,77,32,88,45,84,82,69,69,32,32,32,80,97,118,108,117,115,104,105,110,32,69,118,103,101,110,105,0
xt_L_str_32:
        db 69,110,116,101,114,32,111,112,101,110,32,32,32,32,66,97,99,107,115,112,97,99,101,32,112,97,114,101,110,116,32,32,32,32,84,97,98,32,112,97,116,104,0
xt_L_str_33:
        db 70,50,32,115,111,114,116,32,32,32,70,51,32,118,105,101,119,32,32,32,70,53,32,99,111,112,121,32,32,32,70,54,32,112,97,115,116,101,0
xt_L_str_34:
        db 70,55,32,110,101,120,116,32,118,111,108,117,109,101,32,32,70,49,49,32,101,100,105,116,32,112,97,116,104,32,32,70,49,50,32,114,101,102,114,101,115,104,0
xt_L_str_35:
        db 80,114,101,115,115,32,97,110,121,32,107,101,121,32,111,114,32,99,108,105,99,107,32,116,111,32,114,101,116,117,114,110,0
xt_L_str_36:
        db 98,105,110,0
xt_L_str_37:
        db 101,120,101,0
xt_L_str_38:
        db 97,115,109,0
xt_L_str_39:
        db 105,110,99,0
xt_L_str_40:
        db 105,110,105,0
xt_L_str_41:
        db 99,111,110,102,0
xt_L_str_42:
        db 116,120,116,0
xt_L_str_43:
        db 108,111,103,0
xt_L_str_44:
        db 114,116,102,0
xt_L_str_45:
        db 98,109,112,0
xt_L_str_46:
        db 106,112,103,0
xt_L_str_47:
        db 106,112,101,103,0
xt_L_str_48:
        db 103,105,102,0
xt_L_str_49:
        db 112,110,103,0
xt_L_str_50:
        db 105,99,111,0
xt_L_str_51:
        db 119,97,118,0
xt_L_str_52:
        db 109,105,100,0
xt_L_str_53:
        db 109,112,51,0
xt_L_str_54:
        db 120,109,0
xt_L_str_55:
        db 62,0
xt_L_str_56:
        db 70,54,32,97,99,99,101,112,116,115,32,99,111,112,105,101,100,32,102,105,108,101,115,32,111,110,108,121,0
xt_L_str_57:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,0
xt_L_str_58:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,102,105,108,101,32,108,105,115,116,0
xt_L_str_59:
        db 67,108,105,112,98,111,97,114,100,32,102,117,108,108,0
xt_L_str_60:
        db 70,54,32,116,111,32,112,97,115,116,101,32,105,110,32,100,101,115,116,105,110,97,116,105,111,110,32,100,105,114,101,99,116,111,114,121,0
xt_L_str_61:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
xt_L_str_62:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
xt_L_str_63:
        db 67,97,110,110,111,116,32,114,101,116,117,114,110,32,112,97,116,104,32,116,111,32,99,97,108,108,101,114,0
xt_L_str_64:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
xt_L_str_65:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
xt_L_str_66:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
xt_L_str_67:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
xt_L_str_68:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
xt_L_str_69:
        db 77,111,118,101,32,0
xt_L_str_70:
        db 67,111,112,121,32,0
xt_L_str_71:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
xt_L_str_72:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
xt_L_str_73:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
xt_L_str_74:
        db 83,116,111,112,112,101,100,32,97,102,116,101,114,32,0
xt_L_str_75:
        db 77,111,118,101,100,32,0
xt_L_str_76:
        db 67,111,112,105,101,100,32,0
xt_L_str_77:
        db 32,111,102,32,0
xt_L_str_78:
        db 32,105,116,101,109,46,0
xt_L_str_79:
        db 32,105,116,101,109,115,46,0
xt_L_str_80:
        db 80,97,115,116,101,32,102,97,105,108,101,100,46,32,67,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,32,97,110,100,32,109,101,100,105,97,46,0
xt_L_str_81:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
xt_L_str_82:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
xt_L_str_83:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
xt_L_str_84:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
xt_L_str_85:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
xt_L_str_86:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
xt_L_str_87:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
xt_L_str_88:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
xt_L_str_89:
        db 73,110,118,97,108,105,100,32,102,105,108,101,110,97,109,101,0
xt_L_str_90:
        db 67,97,110,110,111,116,32,114,101,112,108,97,99,101,32,116,97,114,103,101,116,0
virtual at scratch
        align 8
open_path:
        rb 8
        align 8
count_entries:
        rb 8
        align 16
edit:
        rb 4096
        align 4
dialog:
        rb 4
        align 4
done:
        rb 1
        align 4
dragging:
        rb 1
        align 4
editing:
        rb 4
        align 4
help:
        rb 1
        align 4
top:
        rb 4
        align 4
volume_start:
        rb 4
        align 4
volume_count:
        rb 4
        align 4
mode:
        rb 4
        align 4
total:
        rb 4
        align 4
selected:
        rb 4
        align 8
message:
        rb 8
        align 4
cursor:
        rb 4
        align 8
writer:
        rb 8
        align 8
extensions:
        rb 8
        align 8
generation:
        rb 8
        align 8
items:
        rb 8
        align 8
order:
        rb 8
        align 16
path:
        rb 4096
        align 4
removable:
        rb 4
        align 16
volumes:
        rb 416
        align 4
current:
        rb 4
        align 16
disk_label:
        rb 385
        align 4
grab:
        rb 4
        align 8
transfer:
        rb 8
        align 16
target:
        rb 4096
        align 4
ft_used:
        rb 4
        align 8
ft_seen:
        rb 8
        align 16
ft_message:
        rb 96
        align 4
ft_done:
        rb 4
        align 16
ft_source:
        rb 4096
        align 16
ft_target:
        rb 4096
assert $ - scratch <= 65536
end virtual
