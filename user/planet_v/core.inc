; Generated native x86-64 assembly.
planet_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 583940
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js planet_LBB0_281
        mov qword[rbp - 56], rbx
        mov qword[frame], rax
        mov dword[client_width], 485
        mov dword[client_height], 301
        xor r13d, r13d
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 19726821
        xor ecx, ecx
        call native_call
        push 1
        pop rax
        mov dword[zoom], eax
        mov dword[children], eax
        mov dword[parent], eax
        lea rdi, [planet_L_str]
        lea r14, [settings.data]
        mov rsi, r14
        mov edx, 8191
        call read_file
        mov r15d, eax
        test eax, eax
        jns planet_LBB0_3
        lea rdi, [planet_L_str_1]
        lea rsi, [settings.data]
        mov edx, 8191
        call read_file
        mov r15d, eax
planet_LBB0_3:
        movsxd r11, r15d
        mov r12, 4294967296
        mov ebx, 9217
        xor eax, eax
        push 1
        pop r10
        mov qword[rbp - 48], r11
planet_LBB0_4:
        cmp r13d, r15d
        jge planet_LBB0_29
        mov edx, r13d
        movsxd rsi, edx
        mov rdi, rdx
        shl rdi, 32
        mov r8, r11
        sub r8, rsi
        xor ecx, ecx
planet_LBB0_6:
        cmp r8, rcx
        je planet_LBB0_11
        lea r9, [rsi + rcx]
        movzx r9d, byte[r14 + r9]
        cmp r9d, 13
        ja planet_LBB0_9
        bt ebx, r9d
        jb planet_LBB0_10
planet_LBB0_9:
        add rdi, r12
        inc rcx
        jmp planet_LBB0_6
planet_LBB0_10:
        add ecx, edx
        sar rdi, 32
        jmp planet_LBB0_12
planet_LBB0_11:
        mov rdi, r11
        mov ecx, r15d
planet_LBB0_12:
        lea r13d, [rcx + 1]
        mov byte[rdi + r14], 0
        add rsi, r14
        sub ecx, edx
        je planet_LBB0_4
        mov dl, byte[rsi]
        cmp dl, 91
        jne planet_LBB0_17
        mov eax, 0
        cmp ecx, 5
        jne planet_LBB0_4
        cmp dword[rsi], 1885424987
        jne planet_LBB0_4
        xor eax, eax
        cmp byte[rsi + 4], 93
        sete al
        jmp planet_LBB0_4
planet_LBB0_17:
        test eax, eax
        je planet_LBB0_4
        cmp ecx, 7
        jl planet_LBB0_4
        mov edi, dword[rsi]
        cmp edi, 1751343427
        jne planet_LBB0_24
        cmp ecx, 4101
        ja planet_LBB0_24
        cmp word[rsi + 4], 15717
        jne planet_LBB0_24
        add rsi, 6
        lea rdi, [cache]
planet_LBB0_23:
        call copy
        mov r11, qword[rbp - 48]
        push 1
        pop r10
        mov eax, r10d
        jmp planet_LBB0_4
planet_LBB0_24:
        cmp ecx, 14
        ja planet_LBB0_4
        mov ecx, edi
        shr ecx, 24
        cmp dl, 101
        sete al
        and edi, 16776960
        cmp edi, 7632896
        sete dl
        and dl, al
        lea eax, [rcx - 48]
        cmp al, 10
        setb dil
        and dil, dl
        mov eax, r10d
        cmp dil, 1
        jne planet_LBB0_4
        cmp byte[rsi + 4], 61
        mov eax, r10d
        jne planet_LBB0_4
        cmp byte[rsi + 5], 46
        mov eax, r10d
        jne planet_LBB0_4
        add rsi, 5
        and cl, 15
        movzx eax, cl
        imul rdi, rax, 10
        lea rax, [ext]
        add rdi, rax
        jmp planet_LBB0_23
planet_LBB0_29:
        mov ebx, dword[ntypes]
        xor r15d, r15d
        lea r12, [ext]
        mov r14, r12
planet_LBB0_30:
        cmp r15, 10
        je planet_LBB0_36
        cmp byte[r14], 0
        je planet_LBB0_35
        mov eax, ebx
        cmp r15, rax
        je planet_LBB0_34
        movsxd rax, ebx
        imul rdi, rax, 10
        add rdi, r12
        mov rsi, r14
        call copy
planet_LBB0_34:
        inc ebx
        mov dword[ntypes], ebx
planet_LBB0_35:
        inc r15
        add r14, 10
        jmp planet_LBB0_30
planet_LBB0_36:
        test ebx, ebx
        jne planet_LBB0_38
        mov dword[ntypes], 1
        lea rdi, [ext]
        lea rsi, [planet_L_str_2]
        call copy
planet_LBB0_38:
        mov rsi, qword[rbp - 56]
        cmp byte[rsi], 0
        je planet_LBB0_40
        lea rdi, [cache]
        call copy
planet_LBB0_40:
        lea rdi, [planet_L_str_3]
        lea rsi, [tree]
        mov edx, 10267
        call read_file
        test eax, eax
        jns planet_LBB0_42
        lea rdi, [planet_L_str_4]
        lea rsi, [tree]
        mov edx, 10267
        call read_file
planet_LBB0_42:
        cmp eax, 27
        jl planet_LBB0_55
        cmp dword[tree], 1701147252
        jne planet_LBB0_55
        cmp word[tree+4], 32
        jne planet_LBB0_55
        cmp word[tree+18], 12
        jne planet_LBB0_55
        mov ecx, dword[tree+6]
        cmp rcx, 256
        ja planet_LBB0_55
        imul edx, ecx, 40
        add edx, 27
        cmp eax, edx
        jne planet_LBB0_55
        mov dword[count], ecx
        mov eax, dword[tree+14]
        cmp eax, ecx
        jae planet_LBB0_50
        mov dword[cur], eax
planet_LBB0_50:
        mov eax, dword[tree+22]
        cmp eax, ecx
        jae planet_LBB0_52
        mov dword[top], eax
planet_LBB0_52:
        imul rax, rcx, 40
        xor ecx, ecx
        lea rdx, [tree]
planet_LBB0_53:
        cmp rax, rcx
        je planet_LBB0_55
        mov byte[rcx + rdx + 65], 0
        add rcx, 40
        jmp planet_LBB0_53
planet_LBB0_55:
        call repaint
        push 1
        pop r15
planet_LBB0_56:
        mov ebx, dword[client_width]
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        push 35
        pop r14
        mov ecx, r14d
        mov r8d, 13359069
        call box
        add ebx, -224
        mov ecx, dword[client_height]
        add ecx, -35
        mov edi, ebx
        mov esi, r14d
        mov edx, 224
        mov r8d, 13359069
        call box
        push 5
        pop rbx
        mov edi, ebx
        mov esi, ebx
        push 12
        pop r13
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 16777168
        call box
        mov edi, ebx
        push 20
        pop rsi
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 16777168
        call box
        cmp dword[parent], 0
        je planet_LBB0_58
        push 8
        pop rdi
        push 6
        pop rsi
        mov edx, r15d
        xor ecx, ecx
        lea r8, [planet_L_str_10]
        call text
planet_LBB0_58:
        cmp dword[children], 0
        push 21
        pop rbx
        push 8
        pop r12
        je planet_LBB0_60
        mov edi, r12d
        mov esi, ebx
        mov edx, r15d
        xor ecx, ecx
        lea r8, [planet_L_str_10]
        call text
planet_LBB0_60:
        mov edi, ebx
        mov r14d, r15d
        push 6
        pop r15
        mov esi, r15d
        mov edx, r13d
        mov ecx, 8388608
        lea r8, [planet_L_str_11]
        call text
        mov edi, ebx
        mov esi, ebx
        mov edx, r13d
        mov ecx, 8388608
        lea r8, [planet_L_str_12]
        call text
        push 99
        pop rdi
        mov esi, r12d
        push 20
        pop rbx
        mov edx, ebx
        lea rcx, [planet_L_str_13]
        call button
        mov edi, 145
        mov esi, r12d
        mov edx, ebx
        lea rcx, [planet_L_str_14]
        call button
        mov esi, dword[zoom]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call number
        push 125
        pop rdi
        push 13
        pop r13
        mov esi, r13d
        push 2
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call text
        mov edi, 175
        mov esi, r13d
        mov edx, r15d
        xor ecx, ecx
        lea r8, [planet_L_str_15]
        call text
        mov edx, dword[client_width]
        mov ebx, 523
        cmp edx, ebx
        cmovge edx, ebx
        add edx, -333
        mov edi, 215
        mov esi, r12d
        lea rcx, [cache]
        mov r8d, r14d
        call field
        mov edi, dword[client_width]
        cmp edi, ebx
        cmovge edi, ebx
        add edi, -113
        mov esi, r12d
        push 26
        pop rdx
        lea rcx, [planet_L_str_16]
        call button
        mov edi, dword[client_width]
        cmp edi, ebx
        cmovge edi, ebx
        add edi, -81
        mov esi, r12d
        push 75
        pop rdx
        lea rcx, [planet_L_str_17]
        call button
        mov edi, dword[client_width]
        cmp edi, 746
        jl planet_LBB0_62
        add edi, -220
        push 13
        pop rsi
        push 12
        pop rdx
        xor ecx, ecx
        lea r8, [planet_L_str_18]
        call text
planet_LBB0_62:
        mov ebx, -217
        mov esi, -220
        lea r15, [ext]
        xor r14d, r14d
        push 5
        pop rdi
planet_LBB0_63:
        mov eax, r14d
        xor edx, edx
        div edi
        movsxd rcx, dword[ntypes]
        cmp r14, rcx
        jge planet_LBB0_65
        mov ecx, edi
        imul eax, eax, 220
        mov dword[rbp - 48], ebx
        mov r13d, dword[rbp - 48]
        sub r13d, eax
        mov dword[rbp - 56], esi
        mov edi, dword[rbp - 56]
        sub edi, eax
        mov ebx, dword[client_width]
        add edi, ebx
        mov eax, r14d
        xor edx, edx
        div ecx
        mov qword[rbp - 64], r15
        mov r15d, eax
        shl r15d, 4
        lea esi, [r15 + 32]
        mov eax, dword[type]
        cmp r14, rax
        mov r8d, 15658734
        mov eax, 5535374
        cmove r8d, eax
        mov r12d, 0
        mov eax, 16777215
        cmove r12d, eax
        push 43
        pop rdx
        push 15
        pop rcx
        call box
        add r13d, ebx
        add r15d, 35
        mov edi, r13d
        mov ebx, dword[rbp - 48]
        mov esi, r15d
        mov r15, qword[rbp - 64]
        push 6
        pop rdx
        mov ecx, r12d
        mov r8, r15
        call text
        push 5
        pop rdi
        mov esi, dword[rbp - 56]
        inc r14
        add r15, 10
        add ebx, 44
        add esi, 44
        jmp planet_LBB0_63
planet_LBB0_65:
        lea rbx, [rbp - 128]
        mov rdi, rbx
        lea rsi, [planet_L_str_19]
        call copy
        mov esi, dword[mx]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [planet_L_str_20]
        call copy
        mov esi, dword[my]
        mov rdi, rax
        call number
        mov edi, dword[client_width]
        mov r14d, -220
        add edi, r14d
        push 71
        pop rsi
        push 35
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call text
        mov edi, dword[client_width]
        add edi, r14d
        push 92
        pop rsi
        push 25
        pop rdx
        xor ecx, ecx
        lea r8, [planet_L_str_21]
        call text
        mov edi, dword[client_width]
        add edi, -105
        push 86
        pop rbx
        mov esi, ebx
        push 28
        pop r14
        mov edx, r14d
        lea rcx, [planet_L_str_22]
        call button
        mov edi, dword[client_width]
        add edi, -70
        mov esi, ebx
        mov edx, r14d
        lea rcx, [planet_L_str_23]
        call button
        mov edi, dword[client_width]
        add edi, -35
        mov esi, ebx
        mov edx, r14d
        lea rcx, [planet_L_str_24]
        call button
        mov esi, dword[top]
        mov ecx, dword[count]
        mov r13d, dword[client_height]
        cmp r13d, 400
        jge planet_LBB0_67
        lea eax, [r13 - 189]
        cdq
        push -16
        pop rdi
        idiv edi
        add eax, ecx
        cmp esi, eax
        jmp planet_LBB0_68
planet_LBB0_67:
        cmp r13d, 505
        mov eax, 504
        cmovae eax, r13d
        add eax, -296
        shr eax, 4
        sub ecx, eax
        mov eax, ecx
        cmp esi, ecx
planet_LBB0_68:
        push 16
        pop r15
        jle planet_LBB0_70
        mov dword[top], eax
        mov esi, eax
planet_LBB0_70:
        mov edi, dword[cur]
        cmp edi, esi
        jge planet_LBB0_72
        mov dword[top], edi
        mov esi, edi
planet_LBB0_72:
        cmp r13d, 399
        jg planet_LBB0_74
        lea ecx, [r13 - 189]
        mov eax, ecx
        cdq
        idiv r15d
        jmp planet_LBB0_75
planet_LBB0_74:
        cmp r13d, 505
        mov ecx, 504
        cmovae ecx, r13d
        add ecx, -296
        mov eax, ecx
        shr eax, 4
planet_LBB0_75:
        add eax, esi
        cmp edi, eax
        jl planet_LBB0_77
        mov eax, ecx
        cdq
        push -16
        pop rcx
        idiv ecx
        lea esi, [rdi + rax]
        inc esi
        mov dword[top], esi
planet_LBB0_77:
        test esi, esi
        jns planet_LBB0_79
        and dword[top], 0
planet_LBB0_79:
        mov edi, dword[client_width]
        mov eax, -220
        add edi, eax
        cmp r13d, 399
        jg planet_LBB0_81
        lea eax, [r13 - 189]
        jmp planet_LBB0_82
planet_LBB0_81:
        cmp r13d, 505
        mov eax, 504
        cmovae eax, r13d
        add eax, -296
planet_LBB0_82:
        cdq
        idiv r15d
        shl eax, 4
        push 111
        pop rbx
        mov esi, ebx
        mov edx, 219
        mov ecx, eax
        mov r8d, 16777200
        call box
        xor ecx, ecx
        mov eax, ebx
        mov qword[rbp - 48], rax
planet_LBB0_83:
        cmp r13d, 399
        jg planet_LBB0_85
        lea eax, [r13 - 189]
        jmp planet_LBB0_86
planet_LBB0_85:
        cmp r13d, 505
        mov eax, 504
        cmovae eax, r13d
        add eax, -296
planet_LBB0_86:
        cdq
        idiv r15d
        cmp ecx, eax
        jge planet_LBB0_94
        mov r12d, dword[top]
        add r12d, ecx
        mov edi, dword[client_width]
        cmp r12d, dword[count]
        jge planet_LBB0_95
        mov dword[rbp - 56], ecx
        movsxd rax, r12d
        imul r15, rax, 40
        lea rax, [tree]
        mov ebx, dword[r15 + rax + 32]
        cmp bl, 6
        mov r14d, ebx
        push 6
        pop rax
        cmovae r14d, eax
        mov r13d, dword[cur]
        cmp r12d, r13d
        jne planet_LBB0_90
        cmp dword[focus], 3
        mov qword[rbp - 64], rdi
        mov rax, qword[rbp - 64]
        lea edi, [rax - 220]
        mov r8d, 11652319
        mov eax, 5272481
        cmove r8d, eax
        mov rsi, qword[rbp - 48]
        mov edx, 219
        push 16
        pop rcx
        call box
        mov rdi, qword[rbp - 64]
planet_LBB0_90:
        lea rax, [tree]
        add rax, r15
        add rax, 26
        mov qword[rbp - 64], rax
        imul eax, r14d, 10
        movzx r15d, al
        test bl, bl
        je planet_LBB0_92
        add edi, r15d
        add edi, -225
        mov r14, qword[rbp - 48]
        lea esi, [r14 + 4]
        push 1
        pop rdx
        mov ecx, 8421504
        lea r8, [planet_L_str_13]
        call text
        mov edi, dword[client_width]
        mov r13d, dword[cur]
        jmp planet_LBB0_93
planet_LBB0_92:
        mov r14, qword[rbp - 48]
planet_LBB0_93:
        lea esi, [r14 + 4]
        add edi, r15d
        add edi, -214
        xor r13d, r12d
        mov eax, dword[focus]
        xor eax, 3
        or eax, r13d
        mov ecx, 0
        mov r15d, 16777215
        cmove ecx, r15d
        mov rbx, qword[rbp - 64]
        lea r8, [rbx + 20]
        mov r13d, esi
        push 19
        pop rdx
        call text
        movzx esi, byte[rbx + 16]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call number
        mov edi, dword[client_width]
        add edi, -31
        xor r12d, dword[cur]
        mov eax, dword[focus]
        xor eax, 3
        or eax, r12d
        mov ecx, 4543848
        cmove ecx, r15d
        mov esi, r13d
        push 2
        pop rdx
        mov r8, rbx
        call text
        mov ecx, dword[rbp - 56]
        inc ecx
        mov r13d, dword[client_height]
        add r14d, 16
        mov qword[rbp - 48], r14
        push 16
        pop r15
        jmp planet_LBB0_83
planet_LBB0_94:
        mov edi, dword[client_width]
planet_LBB0_95:
        cmp r13d, 400
        jge planet_LBB0_97
        add r13d, -189
        jmp planet_LBB0_98
planet_LBB0_97:
        cmp r13d, 505
        mov eax, 504
        cmovb r13d, eax
        add r13d, -296
planet_LBB0_98:
        add edi, -220
        mov eax, r13d
        cdq
        idiv r15d
        shl eax, 4
        lea esi, [rax + 121]
        mov edx, 219
        lea rcx, [name]
        push 2
        pop r8
        call field
        mov edi, dword[client_width]
        mov eax, -220
        add edi, eax
        mov eax, dword[client_height]
        cmp eax, 399
        jg planet_LBB0_100
        add eax, -189
        jmp planet_LBB0_101
planet_LBB0_100:
        cmp eax, 505
        mov ecx, 504
        cmovb eax, ecx
        add eax, -296
planet_LBB0_101:
        cdq
        idiv r15d
        shl eax, 4
        lea esi, [rax + 149]
        push 106
        pop rdx
        lea rcx, [planet_L_str_25]
        call button
        mov edi, dword[client_width]
        mov eax, dword[client_height]
        cmp eax, 399
        jg planet_LBB0_103
        add eax, -189
        jmp planet_LBB0_104
planet_LBB0_103:
        cmp eax, 505
        mov ecx, 504
        cmovb eax, ecx
        add eax, -296
planet_LBB0_104:
        add edi, -107
        cdq
        idiv r15d
        shl eax, 4
        lea esi, [rax + 149]
        push 106
        pop rdx
        lea rcx, [planet_L_str_26]
        call button
        lea rbx, [planet_L__const_draw_hints_rel]
        xor r14d, r14d
planet_LBB0_105:
        cmp r14, 4
        je planet_LBB0_112
        mov ecx, dword[client_height]
        cmp ecx, 399
        jg planet_LBB0_108
        lea eax, [rcx - 189]
        jmp planet_LBB0_109
planet_LBB0_108:
        cmp ecx, 505
        mov eax, 504
        cmovae eax, ecx
        add eax, -296
planet_LBB0_109:
        cdq
        idiv r15d
        add eax, r14d
        shl eax, 4
        lea edx, [rax + 194]
        add ecx, -20
        cmp edx, ecx
        jg planet_LBB0_111
        add eax, 182
        mov edi, dword[client_width]
        mov ecx, -220
        add edi, ecx
        movsxd r8, dword[rbx]
        lea rcx, [planet_L__const_draw_hints_rel]
        add r8, rcx
        mov esi, eax
        push 36
        pop rdx
        mov ecx, 3560040
        call text
planet_LBB0_111:
        inc r14
        add rbx, 4
        jmp planet_LBB0_105
planet_LBB0_112:
        mov r8, qword[status]
        mov esi, dword[client_height]
        test r8, r8
        je planet_LBB0_114
        mov edi, dword[client_width]
        mov eax, -220
        add edi, eax
        add esi, -20
        push 33
        pop rdx
        mov ecx, 8388608
        call text
        mov esi, dword[client_height]
planet_LBB0_114:
        mov rbx, 33924950251325647
        mov edi, dword[client_width]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -3
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
planet_LBB0_115:
        cmp edx, 3
        je planet_LBB0_120
        mov r9, qword[frame]
        mov r10, r8
        mov r11d, eax
planet_LBB0_117:
        sub r10, 1
        jb planet_LBB0_119
        movsxd r11, r11d
        mov qword[r9 + 4*r11 - 4], rbx
        add r11d, -3
        jmp planet_LBB0_117
planet_LBB0_119:
        inc edx
        dec r8
        sub eax, ecx
        jmp planet_LBB0_115
planet_LBB0_120:
        call present
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 2059
        dec rdx
        or rdx, 25
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js planet_LBB0_281
        mov r15, rax
        bt r15d, 12
        jb planet_LBB0_123
        test byte[retry_resize], 1
        je planet_LBB0_135
planet_LBB0_123:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle planet_LBB0_135
        mov r14, rax
        mov qword[rbp - 48], r15
        movzx r12d, r14w
        mov r15d, r14d
        shr r15d, 16
        mov eax, dword[client_width]
        mov ebx, dword[client_height]
        imul rbx, rax
        shl rbx, 2
        lea eax, [4*r12]
        mov r13, r15
        imul r13, rax
        cmp r13, rbx
        jbe planet_LBB0_126
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js planet_LBB0_133
planet_LBB0_126:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r14
        call native_call
        cmp rax, r14
        jne planet_LBB0_130
        mov dword[client_width], r12d
        mov dword[client_height], r15d
        cmp r13, rbx
        jae planet_LBB0_129
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
planet_LBB0_129:
        call repaint
        jmp planet_LBB0_134
planet_LBB0_130:
        cmp r13, rbx
        mov r15, qword[rbp - 48]
        jbe planet_LBB0_132
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
planet_LBB0_132:
        mov byte[retry_resize], 1
        jmp planet_LBB0_135
planet_LBB0_133:
        mov byte[retry_resize], 1
planet_LBB0_134:
        mov r15, qword[rbp - 48]
planet_LBB0_135:
        mov r13, r15
        test r15b, 1
        je planet_LBB0_151
        call key_event
        mov r14d, eax
        test r14w, r14w
        js planet_LBB0_151
        mov r15d, r14d
        shr r15d, 8
        mov eax, 255
        and r15d, eax
        cmp r15d, 63
        je planet_LBB0_150
        cmp r15d, 15
        je planet_LBB0_144
        cmp r15d, 60
        je planet_LBB0_146
        cmp r15d, 61
        je planet_LBB0_145
        cmp r15d, 1
        jne planet_LBB0_147
        cmp dword[focus], 0
        je planet_LBB0_281
        and dword[focus], 0
        jmp planet_LBB0_151
planet_LBB0_144:
        mov eax, dword[focus]
        inc eax
        and eax, 3
        mov dword[focus], eax
        mov byte[selected], 1
        jmp planet_LBB0_151
planet_LBB0_145:
        call choose
        jmp planet_LBB0_151
planet_LBB0_146:
        call save_marks
        jmp planet_LBB0_151
planet_LBB0_147:
        mov esi, r14d
        and esi, eax
        mov r12d, dword[focus]
        lea eax, [r12 - 1]
        cmp eax, 1
        ja planet_LBB0_172
        cmp r15d, 28
        jne planet_LBB0_191
        cmp r12d, 1
        jne planet_LBB0_203
planet_LBB0_150:
        call refresh
planet_LBB0_151:
        test r13b, 2
        push 1
        pop r15
        push 16
        pop r14
        je planet_LBB0_156
        call click_event
        test eax, eax
        js planet_LBB0_156
        movzx ebx, ax
        mov esi, eax
        shr esi, 16
        and qword[status], 0
        lea ecx, [rsi - 5]
        cmp ecx, 27
        setb cl
        lea edx, [rbx - 5]
        cmp edx, 91
        setb dl
        and dl, cl
        cmp dl, 1
        jne planet_LBB0_160
        cmp eax, 1179648
        lea rax, [children]
        lea rcx, [parent]
        cmovb rax, rcx
        xor ecx, ecx
        cmp dword[rax], 0
        sete cl
        mov dword[rax], ecx
planet_LBB0_155:
        call refresh
planet_LBB0_156:
        test r13b, 8
        je planet_LBB0_56
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp dword[focus], 3
        jne planet_LBB0_159
        xor ecx, ecx
        test eax, eax
        setle cl
        lea edi, [2*rcx - 1]
        call select_marker
        jmp planet_LBB0_56
planet_LBB0_159:
        mov edi, eax
        call scale
        jmp planet_LBB0_56
planet_LBB0_160:
        lea ecx, [rsi - 8]
        cmp ecx, 19
        ja planet_LBB0_163
        lea eax, [rbx - 99]
        cmp eax, 19
        ja planet_LBB0_167
        push -1
        pop rdi
        jmp planet_LBB0_169
planet_LBB0_163:
        mov edi, dword[client_width]
        lea edx, [rdi - 220]
        mov ecx, ebx
        sub ecx, edx
        setl dl
        cmp ebx, edi
        setge r8b
        or r8b, dl
        jne planet_LBB0_170
        mov edx, eax
        and edx, 2145386496
        cmp edx, 2097152
        jne planet_LBB0_180
        add esi, -32
        shr esi, 4
        lea esi, [rsi + 4*rsi]
        mov eax, ecx
        cdq
        push 44
        pop rcx
        idiv ecx
        add eax, esi
        cmp eax, dword[ntypes]
        jge planet_LBB0_156
        mov dword[type], eax
        jmp planet_LBB0_155
planet_LBB0_167:
        lea eax, [rbx - 145]
        cmp eax, 19
        ja planet_LBB0_185
        mov edi, r15d
planet_LBB0_169:
        call scale
planet_LBB0_188:
        mov eax, dword[client_width]
        mov ecx, 523
        cmp eax, ecx
        cmovge eax, ecx
        lea ecx, [rax - 113]
        cmp ebx, ecx
        setge cl
        lea edx, [rax - 87]
        cmp ebx, edx
        setl dl
        and dl, cl
        cmp dl, 1
        jne planet_LBB0_190
        call choose
        mov eax, dword[client_width]
        mov ecx, 523
        cmp eax, ecx
        cmovge eax, ecx
planet_LBB0_190:
        lea ecx, [rax - 81]
        cmp ebx, ecx
        setge cl
        add eax, -6
        cmp ebx, eax
        setl al
        and al, cl
        cmp al, 1
        je planet_LBB0_155
        jmp planet_LBB0_156
planet_LBB0_170:
        cmp eax, 2293760
        jb planet_LBB0_156
        and dword[focus], 0
        jmp planet_LBB0_156
planet_LBB0_172:
        cmp r12d, 3
        jne planet_LBB0_195
        cmp r15d, 83
        je planet_LBB0_247
        cmp r15d, 72
        je planet_LBB0_217
        cmp r15d, 73
        je planet_LBB0_218
        cmp r15d, 80
        je planet_LBB0_217
        cmp r15d, 81
        je planet_LBB0_243
        cmp r15d, 28
        jne planet_LBB0_151
        call go_mark
        jmp planet_LBB0_151
planet_LBB0_180:
        lea ecx, [rsi - 86]
        cmp ecx, 19
        ja planet_LBB0_200
        lea eax, [rdi - 35]
        cmp ebx, eax
        jge planet_LBB0_204
        lea eax, [rdi - 70]
        cmp ebx, eax
        jge planet_LBB0_220
        add edi, -105
        cmp ebx, edi
        jl planet_LBB0_156
        push -1
        pop rdi
        jmp planet_LBB0_221
planet_LBB0_185:
        cmp ebx, 215
        jb planet_LBB0_188
        mov eax, dword[client_width]
        mov ecx, 523
        cmp eax, ecx
        cmovge eax, ecx
        add eax, -118
        cmp ebx, eax
        jge planet_LBB0_188
        mov dword[focus], 1
        mov byte[selected], 1
        jmp planet_LBB0_188
planet_LBB0_191:
        mov dword[rbp - 48], esi
        cmp r12d, 1
        lea rbx, [name]
        lea rax, [cache]
        cmove rbx, rax
        push 19
        pop rcx
        mov eax, 4095
        cmove ecx, eax
        mov dword[rbp - 56], ecx
        mov rdi, rbx
        call length
        cmp r15d, 83
        je planet_LBB0_193
        cmp r15d, 14
        jne planet_LBB0_213
planet_LBB0_193:
        cmp byte[selected], 1
        jne planet_LBB0_205
        mov byte[rbx], 0
        jmp planet_LBB0_212
planet_LBB0_195:
        mov cl, byte[zoom]
        dec cl
        push -1
        pop rdx
        shl edx, cl
        cmp r15d, 78
        je planet_LBB0_198
        cmp r14b, 61
        je planet_LBB0_198
        movzx eax, r14b
        cmp eax, 43
        jne planet_LBB0_241
planet_LBB0_198:
        push 1
planet_LBB0_199:
        pop rdi
        call scale
        jmp planet_LBB0_151
planet_LBB0_200:
        mov ecx, dword[client_height]
        cmp eax, 7274496
        jb planet_LBB0_226
        cmp ecx, 399
        jg planet_LBB0_222
        lea eax, [rcx - 189]
        jmp planet_LBB0_223
planet_LBB0_203:
        call add_mark
        jmp planet_LBB0_151
planet_LBB0_204:
        call go_mark
        jmp planet_LBB0_156
planet_LBB0_205:
        test eax, eax
        je planet_LBB0_212
        cmp r12d, 1
        sete cl
        dec eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne planet_LBB0_211
        cdqe
planet_LBB0_208:
        cmp byte[rbx + rax], -65
        jg planet_LBB0_211
        dec rax
        jne planet_LBB0_208
        xor eax, eax
planet_LBB0_211:
        cdqe
        mov byte[rbx + rax], 0
planet_LBB0_212:
        mov byte[selected], 0
        jmp planet_LBB0_151
planet_LBB0_213:
        mov esi, dword[rbp - 48]
        cmp esi, 32
        setb cl
        cmp esi, 127
        sete dl
        or dl, cl
        jne planet_LBB0_151
        cmp r12d, 2
        sete cl
        cmp esi, 128
        setb dl
        or dl, cl
        cmp dl, 1
        jne planet_LBB0_151
        cmp byte[selected], 0
        mov ecx, 0
        cmovne eax, ecx
        cmp eax, dword[rbp - 56]
        jge planet_LBB0_212
        cdqe
        mov byte[rbx + rax], r14b
        mov byte[rbx + rax + 1], 0
        jmp planet_LBB0_212
planet_LBB0_217:
        xor eax, eax
        cmp r15d, 72
        setne al
        lea edi, [2*rax - 1]
        call select_marker
        cmp r15d, 73
        jne planet_LBB0_151
planet_LBB0_218:
        mov eax, dword[client_height]
        cmp eax, 399
        jg planet_LBB0_245
        add eax, -189
        jmp planet_LBB0_246
planet_LBB0_220:
        mov edi, r15d
planet_LBB0_221:
        call move_mark
        jmp planet_LBB0_156
planet_LBB0_222:
        cmp ecx, 505
        mov eax, 504
        cmovae eax, ecx
        add eax, -296
planet_LBB0_223:
        cdq
        idiv r14d
        shl eax, 4
        add eax, 111
        cmp esi, eax
        jge planet_LBB0_226
        add esi, -111
        shr esi, 4
        add esi, dword[top]
        cmp esi, dword[count]
        jge planet_LBB0_156
        mov dword[cur], esi
        mov dword[focus], 3
        jmp planet_LBB0_156
planet_LBB0_226:
        cmp ecx, 399
        jg planet_LBB0_228
        lea eax, [rcx - 189]
        jmp planet_LBB0_229
planet_LBB0_228:
        cmp ecx, 505
        mov eax, 504
        cmovae eax, ecx
        add eax, -296
planet_LBB0_229:
        cdq
        idiv r14d
        shl eax, 4
        add eax, 121
        cmp esi, eax
        jl planet_LBB0_235
        cmp ecx, 399
        jg planet_LBB0_232
        lea eax, [rcx - 189]
        jmp planet_LBB0_233
planet_LBB0_232:
        cmp ecx, 505
        mov eax, 504
        cmovae eax, ecx
        add eax, -296
planet_LBB0_233:
        cdq
        idiv r14d
        shl eax, 4
        add eax, 141
        cmp esi, eax
        jge planet_LBB0_235
        mov dword[focus], 2
        mov byte[selected], 1
        jmp planet_LBB0_156
planet_LBB0_235:
        cmp ecx, 399
        jg planet_LBB0_237
        lea eax, [rcx - 189]
        jmp planet_LBB0_238
planet_LBB0_237:
        cmp ecx, 505
        mov eax, 504
        cmovae eax, ecx
        add eax, -296
planet_LBB0_238:
        cdq
        idiv r14d
        shl eax, 4
        add eax, 149
        cmp esi, eax
        jl planet_LBB0_156
        cmp ecx, 399
        jg planet_LBB0_252
        add ecx, -189
        jmp planet_LBB0_253
planet_LBB0_241:
        cmp esi, 45
        setne al
        cmp r15d, 74
        setne cl
        test al, cl
        jne planet_LBB0_265
        push -1
        jmp planet_LBB0_199
planet_LBB0_243:
        mov eax, dword[client_height]
        cmp eax, 399
        push 16
        pop rcx
        jg planet_LBB0_267
        add eax, -189
        jmp planet_LBB0_268
planet_LBB0_245:
        cmp eax, 505
        mov ecx, 504
        cmovb eax, ecx
        add eax, -296
planet_LBB0_246:
        cdq
        push -16
        pop rcx
        jmp planet_LBB0_269
planet_LBB0_247:
        movsxd r14, dword[count]
        test r14, r14
        je planet_LBB0_151
        movsxd rbx, dword[cur]
        imul rax, rbx, 40
        lea rcx, [tree]
        add rcx, rax
        add rcx, 72
        mov dl, byte[rcx - 40]
        lea rsi, [rbx + 1]
planet_LBB0_249:
        cmp rsi, r14
        jge planet_LBB0_256
        mov dil, byte[rcx]
        cmp dil, dl
        jbe planet_LBB0_256
        dec dil
        mov byte[rcx], dil
        add rcx, 40
        inc rsi
        jmp planet_LBB0_249
planet_LBB0_252:
        cmp ecx, 505
        mov eax, 504
        cmovb ecx, eax
        add ecx, -296
planet_LBB0_253:
        mov eax, ecx
        cdq
        idiv r14d
        shl eax, 4
        add eax, 169
        cmp esi, eax
        jge planet_LBB0_156
        lea eax, [rdi - 114]
        cmp ebx, eax
        jge planet_LBB0_270
        call add_mark
        jmp planet_LBB0_156
planet_LBB0_256:
        lea rcx, [tree]
        lea r15, [rax + rcx]
        add r15, 66
        mov rsi, rbx
planet_LBB0_257:
        lea r12, [rsi + 1]
        cmp r12, r14
        jge planet_LBB0_262
        imul rax, rsi, 40
        lea rcx, [tree]
        lea rdi, [rax + rcx]
        add rdi, 26
        push -40
        pop rax
planet_LBB0_259:
        test rax, rax
        je planet_LBB0_261
        mov cl, byte[r15 + rax + 40]
        mov byte[r15 + rax], cl
        inc rax
        jmp planet_LBB0_259
planet_LBB0_261:
        add esi, 2
        call put32
        add r15, 40
        mov rsi, r12
        jmp planet_LBB0_257
planet_LBB0_262:
        dec r14d
        mov dword[count], r14d
        cmp ebx, r14d
        sete al
        test ebx, ebx
        setne cl
        test al, cl
        je planet_LBB0_264
        dec ebx
        mov dword[cur], ebx
planet_LBB0_264:
        lea rax, [planet_L_str_36]
        mov qword[status], rax
        jmp planet_LBB0_151
planet_LBB0_265:
        mov ecx, dword[mx]
        mov eax, dword[my]
        cmp r15d, 75
        sete sil
        test ecx, ecx
        setg dil
        and dil, sil
        cmp dil, 1
        jne planet_LBB0_272
        lea edi, [rcx - 1]
        jmp planet_LBB0_274
planet_LBB0_267:
        cmp eax, 505
        mov edx, 504
        cmovb eax, edx
        add eax, -296
planet_LBB0_268:
        cdq
planet_LBB0_269:
        idiv ecx
        mov edi, eax
        call select_marker
        jmp planet_LBB0_151
planet_LBB0_270:
        add edi, -107
        cmp ebx, edi
        jl planet_LBB0_156
        call save_marks
        jmp planet_LBB0_156
planet_LBB0_272:
        not edx
        cmp r15d, 77
        sete sil
        cmp ecx, edx
        setl dil
        and dil, sil
        cmp dil, 1
        jne planet_LBB0_276
        lea edi, [rcx + 1]
planet_LBB0_274:
        mov dword[mx], edi
        mov esi, eax
planet_LBB0_275:
        and qword[status], 0
        sub edi, ecx
        sub esi, eax
        call render_map
        jmp planet_LBB0_151
planet_LBB0_276:
        cmp r15d, 72
        sete sil
        test eax, eax
        setg dil
        and dil, sil
        cmp dil, 1
        jne planet_LBB0_278
        lea esi, [rax - 1]
        jmp planet_LBB0_280
planet_LBB0_278:
        cmp r15d, 80
        sete sil
        cmp eax, edx
        setl dl
        and dl, sil
        cmp dl, 1
        jne planet_LBB0_151
        lea esi, [rax + 1]
planet_LBB0_280:
        mov dword[my], esi
        mov edi, ecx
        jmp planet_LBB0_275
planet_LBB0_281:
        add rsp, 88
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
planet_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je planet_LBB1_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp planet_LBB1_1
planet_LBB1_3:
        mov byte[rax], 0
        pop rbp
        ret
repaint:
        push rbp
        mov rbp, rsp
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 13359069
        call box
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp render_map
select_marker:
        push rbp
        mov rbp, rsp
        mov dword[focus], 3
        mov eax, dword[count]
        test eax, eax
        je planet_LBB3_2
        add edi, dword[cur]
        dec eax
        cmp edi, eax
        cmovl eax, edi
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        mov dword[cur], ecx
planet_LBB3_2:
        pop rbp
        ret
scale:
        push rbp
        mov rbp, rsp
        test edi, edi
        setg cl
        mov eax, dword[zoom]
        cmp eax, 24
        setl dl
        and dl, cl
        cmp dl, 1
        jne planet_LBB4_2
        shl dword[mx], 1
        inc eax
        mov dword[zoom], eax
        mov eax, dword[my]
        add eax, eax
        jmp planet_LBB4_4
planet_LBB4_2:
        test edi, edi
        sets cl
        cmp eax, 2
        setge dl
        and dl, cl
        cmp dl, 1
        jne planet_LBB4_5
        dec eax
        mov dword[zoom], eax
        mov eax, dword[mx]
        push 2
        pop rcx
        cdq
        idiv ecx
        mov dword[mx], eax
        mov eax, dword[my]
        cdq
        idiv ecx
planet_LBB4_4:
        mov dword[my], eax
        pop rbp
        jmp refresh
planet_LBB4_5:
        pop rbp
        ret
read_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edx
        mov r14, rsi
        mov rsi, rdi
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js planet_LBB5_1
        mov rbx, rax
        xor r13d, r13d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test rax, rax
        sets al
        mov ecx, r12d
        cmp r15, rcx
        setg cl
        or cl, al
        jne planet_LBB5_5
        xor r13d, r13d
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne planet_LBB5_5
        mov edi, ebx
        mov rsi, r14
        mov edx, r15d
        call read_exact
        test eax, eax
        setne r13b
planet_LBB5_5:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13b, r13b
        push -1
        pop rax
        cmovne eax, r15d
        jmp planet_LBB5_6
planet_LBB5_1:
        push -1
        pop rax
planet_LBB5_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
read_exact:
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
        movsxd r15, edi
        push 5
        pop r12
planet_LBB6_1:
        test ebx, ebx
        je planet_LBB6_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovl ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg planet_LBB6_1
        jmp planet_LBB6_4
planet_LBB6_2:
        push 1
        pop rax
        mov r13d, eax
planet_LBB6_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_width]
        xor r9d, r9d
        test edx, edx
        cmovle edx, r9d
        test ecx, ecx
        cmovle ecx, r9d
        imul esi, eax
        add esi, edi
planet_LBB7_1:
        cmp r9d, ecx
        je planet_LBB7_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
planet_LBB7_3:
        sub r11, 1
        jb planet_LBB7_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp planet_LBB7_3
planet_LBB7_4:
        inc r9d
        add esi, eax
        jmp planet_LBB7_1
planet_LBB7_6:
        pop rbp
        ret
render_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov eax, dword[client_height]
        lea ecx, [rax - 11]
        mov edx, esi
        shl edx, 8
        mov qword[rbp - 128], rdx
        lea edx, [rax - 10]
        mov r8d, esi
        or r8d, edi
        mov dword[rbp - 92], r8d
        mov r15d, dword[client_width]
        mov r10d, edi
        shl r10d, 8
        mov r8d, r15d
        mov qword[rbp - 168], r10
        sub r8d, r10d
        add r8d, -224
        lea r10d, [r15 - 225]
        movsxd r8, r8d
        cmp eax, 46
        push 45
        pop r9
        cmovge r9d, eax
        movsxd r10, r10d
        mov qword[rbp - 56], r10
        add r9d, -45
        xor r11d, r11d
planet_LBB8_1:
        cmp r11d, r9d
        je planet_LBB8_2
        mov r10, r15
        mov r14d, ecx
        sub r14d, r11d
        lea r15d, [r11 + 35]
        test esi, esi
        cmovs r15d, r14d
        mov rbx, qword[rbp - 128]
        lea r14d, [r15 + rbx]
        cmp r14d, 35
        setge r12b
        cmp r14d, edx
        setl r13b
        and r13b, r12b
        cmp r13b, 1
        jne planet_LBB8_16
        test edi, edi
        js planet_LBB8_9
        cmp dword[rbp - 92], 0
        je planet_LBB8_16
        mov r12, qword[frame]
        mov rbx, r10
        imul r14d, ebx
        add r14d, dword[rbp - 168]
        imul r15d, ebx
        movsxd r15, r15d
        lea r15, [r12 + 4*r15]
        push 5
        pop r13
planet_LBB8_14:
        cmp r13, r8
        jge planet_LBB8_16
        lea ebx, [r14 + r13]
        movsxd rbx, ebx
        mov ebx, dword[r12 + 4*rbx]
        mov dword[r15 + 4*r13], ebx
        inc r13
        jmp planet_LBB8_14
planet_LBB8_9:
        mov r12, qword[frame]
        mov rbx, r10
        imul r14d, ebx
        imul r15d, ebx
        movsxd r15, r15d
        lea r14, [r12 + 4*r14]
        add r14, -1024
        lea r15, [r12 + 4*r15]
        mov r12, qword[rbp - 56]
planet_LBB8_10:
        cmp r12, 261
        jl planet_LBB8_16
        mov r13d, dword[r14 + 4*r12]
        mov dword[r15 + 4*r12], r13d
        dec r12
        jmp planet_LBB8_10
planet_LBB8_16:
        inc r11d
        mov r15, r10
        jmp planet_LBB8_1
planet_LBB8_2:
        movsxd rcx, dword[rbp - 128]
        push 34
        pop rdx
        sub rdx, rcx
        mov qword[rbp - 184], rdx
        push -45
        pop rcx
        mov dword[rbp - 88], ecx
        push 35
        pop rsi
        push 38
        pop rcx
        mov dword[rbp - 84], ecx
planet_LBB8_3:
        add eax, -10
        cdqe
        cmp rsi, rax
        jge planet_LBB8_17
        mov rax, qword[rbp - 128]
        add eax, esi
        mov dword[rbp - 148], eax
        mov rax, rsi
        shr rax, 8
        mov qword[rbp - 192], rax
        mov eax, -229
        mov qword[rbp - 112], rax
        push 5
        pop rax
        mov edi, eax
        mov qword[rbp - 104], rsi
planet_LBB8_5:
        lea eax, [r15 - 224]
        mov ecx, eax
        sub ecx, edi
        jle planet_LBB8_6
        cmp dword[rbp - 92], 0
        mov qword[rbp - 72], rdi
        je planet_LBB8_21
        mov rdx, qword[rbp - 168]
        add edx, edi
        cmp edx, 5
        jl planet_LBB8_21
        cmp rsi, qword[rbp - 184]
        jle planet_LBB8_21
        mov edi, 256
        cmp ecx, edi
        cmovge ecx, edi
        add ecx, edx
        mov edx, dword[client_height]
        cmp ecx, eax
        mov qword[rbp - 80], rdx
        jg planet_LBB8_24
        lea eax, [rdx - 10]
        mov ecx, eax
        sub ecx, esi
        cmp ecx, edi
        cmovge ecx, edi
        add ecx, dword[rbp - 148]
        cmp ecx, eax
        jg planet_LBB8_24
        jmp planet_LBB8_64
planet_LBB8_21:
        mov eax, dword[client_height]
        mov qword[rbp - 80], rax
planet_LBB8_24:
        mov rdi, qword[rbp - 72]
        mov r12d, edi
        shr r12d, 8
        add r12d, dword[mx]
        mov r13d, dword[my]
        add r13d, dword[rbp - 192]
        mov r14d, dword[zoom]
        lea ecx, [r14 - 1]
        push 1
        pop rbx
        shl ebx, cl
        mov edx, r15d
        sub edx, edi
        add edx, -224
        mov eax, 256
        cmp edx, eax
        cmovge edx, eax
        mov rcx, qword[rbp - 80]
        mov rsi, qword[rbp - 104]
        sub ecx, esi
        add ecx, -10
        cmp ecx, eax
        cmovge ecx, eax
        mov dword[rbp - 56], edx
        mov dword[rbp - 44], ecx
        mov r8d, 16777168
        call box
        mov qword[rbp - 120], r12
        cmp r12d, ebx
        jge planet_LBB8_64
        cmp r13d, ebx
        jge planet_LBB8_64
        mov qword[rbp - 64], r15
        mov dword[rbp - 48], 0
        xor r12d, r12d
        xor r15d, r15d
        mov rbx, r13
        mov qword[rbp - 176], r13
planet_LBB8_27:
        cmp r14d, 6
        push 6
        pop rax
        cmovl eax, r14d
        cmp dword[parent], 0
        push 1
        pop rcx
        cmove eax, ecx
        cmp r15d, eax
        jge planet_LBB8_28
        add r14d, r12d
        mov rax, qword[rbp - 120]
        mov esi, eax
        mov ecx, r15d
        sar esi, cl
        mov edx, ebx
        sar edx, cl
        mov edi, r14d
        call load_tile
        test eax, eax
        jne planet_LBB8_30
        inc r15d
        mov r14d, dword[zoom]
        dec r12d
        jmp planet_LBB8_27
planet_LBB8_28:
        mov rax, qword[rbp - 64]
        jmp planet_LBB8_39
planet_LBB8_30:
        push -1
        pop rax
        mov ecx, r15d
        shl eax, cl
        not eax
        mov rcx, qword[rbp - 120]
        and ecx, eax
        shl ecx, 8
        mov dword[rbp - 144], ecx
        and eax, ebx
        shl eax, 8
        xor esi, esi
        mov ecx, dword[rbp - 44]
        test ecx, ecx
        mov edi, 0
        cmovg edi, ecx
        mov edx, dword[client_width]
        mov rcx, qword[rbp - 104]
        mov r9d, ecx
        mov dword[rbp - 136], edx
        imul r9d, edx
        add r9d, dword[rbp - 72]
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 112]
        lea r10d, [rcx + rdx]
        mov ecx, 256
        cmp r10d, ecx
        cmovge r10d, ecx
        test r10d, r10d
        cmovle r10d, esi
planet_LBB8_31:
        cmp esi, edi
        je planet_LBB8_37
        lea r11d, [rsi + rax]
        mov ecx, r15d
        shr r11d, cl
        shl r11d, 8
        mov rbx, qword[frame]
        mov r14, r10
        mov r8d, dword[rbp - 144]
        mov edx, r9d
planet_LBB8_33:
        sub r14, 1
        jb planet_LBB8_34
        mov r13d, r8d
        mov ecx, r15d
        shr r13d, cl
        add r13d, r11d
        movsxd rcx, r13d
        lea r13, [tile]
        mov ecx, dword[r13 + 4*rcx]
        movsxd rdx, edx
        mov dword[rbx + 4*rdx], ecx
        inc edx
        inc r8d
        jmp planet_LBB8_33
planet_LBB8_34:
        inc esi
        add r9d, dword[rbp - 136]
        jmp planet_LBB8_31
planet_LBB8_37:
        test r12d, r12d
        mov rax, qword[rbp - 64]
        mov rbx, qword[rbp - 176]
        je planet_LBB8_64
        mov r14d, dword[zoom]
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
planet_LBB8_39:
        cmp dword[children], 0
        je planet_LBB8_57
        cmp r14d, 23
        jg planet_LBB8_57
        mov rcx, qword[rbp - 120]
        add ecx, ecx
        mov qword[rbp - 208], rcx
        lea ecx, [rbx + rbx]
        mov dword[rbp - 152], ecx
        movsxd rcx, dword[rbp - 44]
        mov qword[rbp - 136], rcx
        add eax, dword[rbp - 112]
        mov ecx, 256
        cmp eax, ecx
        cmovge eax, ecx
        mov rdx, qword[rbp - 80]
        add edx, dword[rbp - 88]
        cmp edx, ecx
        cmovge edx, ecx
        mov rcx, qword[rbp - 104]
        mov dword[rbp - 96], ecx
        xor esi, esi
        mov qword[rbp - 64], rax
planet_LBB8_42:
        test edx, edx
        mov r12d, 0
        cmovg r12d, edx
        mov ecx, 128
        cmp r12d, ecx
        cmovge r12d, ecx
        cmp rsi, 2
        je planet_LBB8_57
        mov qword[rbp - 80], rdx
        mov rcx, rsi
        shl rcx, 7
        mov qword[rbp - 144], rcx
        mov ecx, dword[rbp - 152]
        mov qword[rbp - 200], rsi
        or ecx, esi
        mov dword[rbp - 156], ecx
        xor r14d, r14d
        mov rcx, qword[rbp - 72]
        mov r13d, ecx
        mov r15d, eax
planet_LBB8_44:
        mov eax, 128
        cmp r15d, eax
        mov ebx, 128
        cmovl ebx, r15d
        cmp r14d, 2
        je planet_LBB8_45
        mov eax, r14d
        shl eax, 7
        cmp dword[rbp - 56], eax
        jle planet_LBB8_52
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 136]
        jge planet_LBB8_52
        mov edi, dword[zoom]
        inc edi
        mov rax, qword[rbp - 208]
        lea esi, [r14 + rax]
        mov edx, dword[rbp - 156]
        call load_tile
        test eax, eax
        je planet_LBB8_52
        mov eax, dword[client_width]
        mov ecx, dword[rbp - 96]
        imul ecx, eax
        add ecx, r13d
        lea rdx, [tile]
        xor esi, esi
planet_LBB8_50:
        cmp rsi, r12
        je planet_LBB8_51
        mov rdi, qword[frame]
        xor r8d, r8d
planet_LBB8_54:
        cmp rbx, r8
        je planet_LBB8_55
        mov r9d, dword[rdx + 8*r8]
        lea r10d, [rcx + r8]
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r9d
        inc r8
        jmp planet_LBB8_54
planet_LBB8_55:
        inc rsi
        add rdx, 2048
        add rcx, rax
        jmp planet_LBB8_50
planet_LBB8_51:
        push 1
        pop rax
        mov dword[rbp - 48], eax
planet_LBB8_52:
        inc r14d
        add r15d, -128
        sub r13d, -128
        jmp planet_LBB8_44
planet_LBB8_45:
        mov rsi, qword[rbp - 200]
        inc rsi
        mov rdx, qword[rbp - 80]
        add edx, -128
        sub dword[rbp - 96], -128
        mov rax, qword[rbp - 64]
        jmp planet_LBB8_42
planet_LBB8_57:
        cmp dword[rbp - 48], 0
        mov rdx, qword[rbp - 176]
        je planet_LBB8_58
planet_LBB8_64:
        mov rdi, qword[rbp - 72]
        add edi, 256
        mov rax, qword[rbp - 112]
        add eax, -256
        mov qword[rbp - 112], rax
        mov r15d, dword[client_width]
        mov rsi, qword[rbp - 104]
        jmp planet_LBB8_5
planet_LBB8_58:
        mov edi, dword[zoom]
        mov rsi, qword[rbp - 120]
        call tile_path
        test eax, eax
        lea r14, [filename]
        lea rax, [planet_L_str_5]
        cmove r14, rax
        mov eax, dword[rbp - 56]
        add eax, -3
        cdq
        push 6
        pop rcx
        idiv ecx
        mov ebx, eax
        cmp eax, 40
        push 40
        pop rax
        cmovge ebx, eax
        mov rax, qword[rbp - 72]
        add eax, 3
        mov dword[rbp - 56], eax
        xor r12d, r12d
        push 12
        pop r13
        mov r15d, dword[rbp - 84]
planet_LBB8_59:
        cmp byte[r14], 0
        je planet_LBB8_64
        cmp r12d, 23
        ja planet_LBB8_64
        cmp r13d, dword[rbp - 44]
        jg planet_LBB8_64
        mov edi, dword[rbp - 56]
        mov esi, r15d
        mov edx, ebx
        mov ecx, 255
        mov r8, r14
        call text
        mov rdi, r14
        call length
        cmp eax, 41
        jl planet_LBB8_64
        inc r12d
        add r14, 40
        add r15d, 10
        add r13d, 10
        jmp planet_LBB8_59
planet_LBB8_6:
        add rsi, 256
        add dword[rbp - 88], -256
        mov eax, dword[client_height]
        add dword[rbp - 84], 256
        jmp planet_LBB8_3
planet_LBB8_17:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_tile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        call tile_path
        test eax, eax
        je planet_LBB9_1
        lea rsi, [filename]
        xor r15d, r15d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test r14d, r14d
        js planet_LBB9_51
        mov ebx, r14d
        and ebx, 2147483647
        xor r15d, r15d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 54
        jl planet_LBB9_50
        mov r13, rax
        xor r15d, r15d
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je planet_LBB9_5
planet_LBB9_50:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp planet_LBB9_51
planet_LBB9_1:
        xor r15d, r15d
planet_LBB9_51:
        mov eax, r15d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
planet_LBB9_5:
        lea rsi, [rbp - 144]
        push 54
        pop rdx
        mov edi, r14d
        call read_exact
        test eax, eax
        je planet_LBB9_50
        cmp word[rbp - 144], -9985
        jne planet_LBB9_14
        mov eax, dword[client_width]
        mov r12d, dword[client_height]
        imul r12, rax
        shl r12, 2
        lea rcx, [rbp - 176]
        mov edi, r14d
        mov rsi, r13
        mov rdx, r12
        mov r8d, 256
        mov r9d, 65536
        call k64_jpeg_file
        xor r15d, r15d
        test eax, eax
        jne planet_LBB9_13
        cmp dword[rbp - 160], 256
        jne planet_LBB9_13
        cmp dword[rbp - 156], 256
        jne planet_LBB9_13
        mov rax, qword[rbp - 168]
        xor ecx, ecx
        push 1
        pop r15
        lea rdx, [tile]
planet_LBB9_11:
        cmp rcx, 262144
        je planet_LBB9_13
        mov esi, dword[rax + rcx]
        mov dword[rcx + rdx], esi
        add rcx, 4
        jmp planet_LBB9_11
planet_LBB9_14:
        mov eax, dword[rbp - 144]
        cmp eax, 944130375
        je planet_LBB9_18
        cmp eax, 1196314761
        jne planet_LBB9_19
        cmp dword[rbp - 140], 169478669
        jne planet_LBB9_19
        lea rdx, [tile]
        mov edi, r14d
        mov rsi, r13
        mov ecx, 256
        mov r8d, 256
        call decode_png
        xor r15d, r15d
        test eax, eax
        sete r15b
        jmp planet_LBB9_50
planet_LBB9_13:
        mov rdi, r12
        call k64_image_resize
        jmp planet_LBB9_50
planet_LBB9_19:
        cmp ax, 19778
        jne planet_LBB9_50
        cmp dword[rbp - 126], 256
        jne planet_LBB9_50
        mov r12d, dword[rbp - 122]
        cmp r12d, 256
        je planet_LBB9_23
        cmp r12d, -256
        jne planet_LBB9_50
planet_LBB9_23:
        mov edx, dword[rbp - 130]
        cmp rdx, 40
        jb planet_LBB9_50
        mov r9d, dword[rbp - 134]
        lea rax, [rdx + 14]
        cmp rax, r9
        ja planet_LBB9_50
        cmp word[rbp - 118], 1
        jne planet_LBB9_50
        cmp dword[rbp - 114], 0
        jne planet_LBB9_50
        movzx esi, word[rbp - 116]
        movzx ecx, si
        mov edi, ecx
        and edi, -17
        mov r8d, ecx
        cmp edi, 8
        je planet_LBB9_30
        cmp ecx, 32
        ja planet_LBB9_50
        mov rdi, 4294967314
        bt rdi, r8
        jae planet_LBB9_50
planet_LBB9_30:
        mov edi, ecx
        shl edi, 13
        add rdi, r9
        cmp rdi, r13
        ja planet_LBB9_50
        xor r13d, r13d
        cmp si, 8
        mov word[rbp - 42], si
        mov dword[rbp - 60], ecx
        mov qword[rbp - 88], r8
        ja planet_LBB9_37
        mov edi, dword[rbp - 98]
        push 1
        pop rsi
        shl esi, cl
        test edi, edi
        cmove edi, esi
        cmp edi, esi
        ja planet_LBB9_33
        mov qword[rbp - 72], rdi
        lea ecx, [4*rdi]
        add rax, rcx
        mov qword[rbp - 56], r9
        cmp rax, r9
        jbe planet_LBB9_35
planet_LBB9_33:
        xor r15d, r15d
        jmp planet_LBB9_50
planet_LBB9_18:
        lea rcx, [tile]
        lea rdx, [rbp - 144]
        mov edi, r14d
        mov rsi, r13
        call decode_tile_gif
        mov r15d, eax
        jmp planet_LBB9_50
planet_LBB9_35:
        mov r13, rcx
        add edx, 14
        xor r15d, r15d
        push 7
        pop rdi
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js planet_LBB9_50
        lea rsi, [palette]
        mov edi, r14d
        mov edx, r13d
        call read_exact
        test eax, eax
        mov r13, qword[rbp - 72]
        mov r9, qword[rbp - 56]
        je planet_LBB9_50
planet_LBB9_37:
        push 7
        pop rdi
        mov rsi, rbx
        mov rdx, r9
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[rbp - 60]
        mov r15d, 0
        test rax, rax
        js planet_LBB9_50
        mov qword[rbp - 72], r13
        mov eax, ecx
        shl eax, 5
        mov dword[rbp - 76], eax
        push -1
        pop r15
        shl r15d, cl
        not r15d
        mov r13d, ecx
        shr r13d, 3
        xor eax, eax
planet_LBB9_39:
        mov qword[rbp - 56], rax
        cmp eax, 256
        je planet_LBB9_49
        mov edi, r14d
        lea rsi, [row_bytes]
        mov edx, dword[rbp - 76]
        call read_exact
        mov r11d, dword[rbp - 60]
        movzx r10d, word[rbp - 42]
        test eax, eax
        je planet_LBB9_49
        mov eax, 255
        mov rcx, qword[rbp - 56]
        sub eax, ecx
        test r12d, r12d
        cmovle eax, ecx
        shl eax, 8
        lea rcx, [tile]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        lea rsi, [row_bytes+2]
        xor edi, edi
        mov r9, qword[rbp - 88]
planet_LBB9_42:
        cmp rdi, 256
        je planet_LBB9_48
        cmp r10w, 24
        jb planet_LBB9_45
        movzx r8d, word[rsi - 2]
        movzx ecx, byte[rsi]
        shl ecx, 16
        or ecx, r8d
        jmp planet_LBB9_47
planet_LBB9_45:
        mov r9d, edx
        and r9d, 7
        add r9d, r11d
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, r15d
        cmp r8d, dword[rbp - 72]
        jae planet_LBB9_49
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
        mov r9, qword[rbp - 88]
planet_LBB9_47:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add rsi, r13
        add rdx, r9
        jmp planet_LBB9_42
planet_LBB9_48:
        mov rax, qword[rbp - 56]
        inc eax
        jmp planet_LBB9_39
planet_LBB9_49:
        xor r15d, r15d
        cmp dword[rbp - 56], 256
        setae r15b
        jmp planet_LBB9_50
tile_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        lea rdi, [cache]
        call length
        test eax, eax
        sete cl
        cmp eax, 4033
        setge dl
        xor eax, eax
        or dl, cl
        jne planet_LBB10_4
        lea rdi, [filename]
        lea rsi, [cache]
        call copy
        cmp byte[rax - 1], 47
        je planet_LBB10_3
        mov byte[rax], 47
        inc rax
planet_LBB10_3:
        lea rsi, [planet_L_str_6]
        mov rdi, rax
        call copy
        mov rdi, rax
        mov esi, r15d
        call number
        lea r15, [planet_L_str_7]
        mov rdi, rax
        mov rsi, r15
        call copy
        mov esi, r14d
        sar esi, 10
        mov rdi, rax
        call number
        lea rsi, [planet_L_str_8]
        mov rdi, rax
        call copy
        mov rdi, rax
        mov esi, r14d
        call number
        mov rdi, rax
        mov rsi, r15
        call copy
        mov esi, ebx
        sar esi, 10
        mov rdi, rax
        call number
        lea rsi, [planet_L_str_9]
        mov rdi, rax
        call copy
        mov rdi, rax
        mov esi, ebx
        call number
        movsxd rcx, dword[type]
        imul rcx, rcx, 10
        lea rsi, [ext]
        add rsi, rcx
        mov rdi, rax
        call copy
        push 1
        pop rax
planet_LBB10_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rcx, dword[client_width]
        lea rdx, [rcx - 6]
        movsxd rdi, r12d
        movsxd rsi, r13d
        imul rdi, rcx
        lea r8, [4*rsi]
        lea rdi, [r8 + 4*rdi]
        shl rcx, 2
planet_LBB11_1:
        test r15d, r15d
        jle planet_LBB11_12
        movzx r8d, byte[rbx]
        test r8, r8
        je planet_LBB11_12
        cmp rsi, rdx
        jg planet_LBB11_12
        dec r15d
        lea r8, [r8 + 8*r8]
        add r8, rax
        mov r9, rdi
        xor r10d, r10d
planet_LBB11_5:
        cmp r10, 9
        je planet_LBB11_13
        mov r11, qword[frame]
        add r11, r9
        xor r12d, r12d
planet_LBB11_7:
        cmp r12, 6
        je planet_LBB11_8
        movzx r13d, byte[r8 + r10]
        bt r13d, r12d
        jae planet_LBB11_11
        mov dword[r11 + 4*r12], r14d
planet_LBB11_11:
        inc r12
        jmp planet_LBB11_7
planet_LBB11_8:
        inc r10
        add r9, rcx
        jmp planet_LBB11_5
planet_LBB11_13:
        add rsi, 6
        inc rbx
        add rdi, 24
        jmp planet_LBB11_1
planet_LBB11_12:
        add rsp, 8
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
planet_LBB12_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne planet_LBB12_1
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb planet_LBB13_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call number
        mov rdi, rax
planet_LBB13_2:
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
        mov r8d, 9082012
        call box
        lea edx, [r12 - 1]
        push 19
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov r8d, 14608106
        call box
        mov rdi, rbx
        call length
        imul eax, eax, -6
        add eax, r12d
        push 2
        pop rcx
        cdq
        idiv ecx
        add r15d, eax
        add r14d, 5
        movzx eax, r12b
        mov cl, 6
        div cl
        movzx edx, al
        mov edi, r15d
        mov esi, r14d
        xor ecx, ecx
        mov r8, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, r8d
        mov r15, rcx
        mov ebx, edx
        mov qword[rbp - 56], rsi
        mov r14d, edi
        mov rdi, rcx
        call length
        mov esi, eax
        lea eax, [rbx - 10]
        mov r9, rbx
        push 6
        pop rcx
        cdq
        idiv ecx
        mov r13d, eax
        xor eax, eax
        mov dword[rbp - 44], esi
        mov ebx, esi
        sub ebx, r13d
        cmovle ebx, eax
        add rbx, r15
        mov r15, qword[rbp - 56]
        test byte[selected], 1
        mov r8d, 10537200
        mov eax, 13697023
        cmove r8d, eax
        cmp r12d, dword[focus]
        cmovne r8d, eax
        push 20
        pop rcx
        mov edi, r14d
        mov esi, r15d
        mov edx, r9d
        call box
        add r14d, 4
        lea esi, [r15 + 5]
        mov edi, r14d
        mov edx, r13d
        xor ecx, ecx
        mov r8, rbx
        call text
        cmp r12d, dword[focus]
        jne planet_LBB15_2
        test byte[selected], 1
        jne planet_LBB15_2
        mov eax, dword[rbp - 44]
        cmp r13d, eax
        cmovl eax, r13d
        imul edi, eax, 6
        add edi, r14d
        add r15d, 4
        push 1
        pop rdx
        push 12
        pop rcx
        mov esi, r15d
        mov r8d, 255
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp box
planet_LBB15_2:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
save_marks:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rbx, [tree]
        mov rdi, rbx
        mov esi, 1701147252
        call put32
        mov word[tree+4], 32
        movsxd r14, dword[count]
        lea rdi, [tree+6]
        mov esi, r14d
        call put32
        lea rdi, [tree+10]
        push 2
        pop rsi
        call put32
        mov esi, dword[cur]
        lea rdi, [tree+14]
        call put32
        lea rdi, [tree+18]
        push 12
        pop rsi
        call put32
        mov esi, dword[top]
        lea rdi, [tree+22]
        call put32
        imul rax, r14, 40
        mov byte[rax + rbx + 26], 0
        add eax, 27
        movsxd r8, eax
        lea rdx, [planet_L_str_3]
        push 11
        pop rdi
        xor esi, esi
        mov rcx, rbx
        call native_call
        test rax, rax
        lea rax, [planet_L_str_32]
        lea rcx, [planet_L_str_31]
        cmove rcx, rax
        mov qword[status], rcx
        pop rbx
        pop r14
        pop rbp
        ret
choose:
        push rbp
        mov rbp, rsp
        call pick_folder
        test rax, rax
        je planet_LBB17_2
        cmp byte[rax], 0
        je planet_LBB17_2
        lea rdi, [cache]
        mov rsi, rax
        call copy
        pop rbp
        jmp refresh
planet_LBB17_2:
        pop rbp
        ret
refresh:
        push rbp
        mov rbp, rsp
        and qword[status], 0
        and dword[focus], 0
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp render_map
add_mark:
        cmp byte[name], 0
        je planet_LBB19_1
        mov esi, dword[count]
        cmp esi, 256
        jne planet_LBB19_4
        lea rax, [planet_L_str_33]
        mov qword[status], rax
        ret
planet_LBB19_1:
        mov dword[focus], 2
        ret
planet_LBB19_4:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea eax, [rsi + 1]
        mov dword[count], eax
        mov dword[cur], esi
        imul eax, esi, 40
        cdqe
        lea rcx, [tree]
        lea rbx, [rax + rcx]
        add rbx, 26
        push -40
        pop rax
planet_LBB19_5:
        test rax, rax
        je planet_LBB19_6
        mov byte[rbx + rax + 40], 0
        inc rax
        jmp planet_LBB19_5
planet_LBB19_6:
        add esi, 2
        mov rdi, rbx
        call put32
        lea rdi, [rbx + 8]
        mov esi, dword[mx]
        call put32
        lea rdi, [rbx + 12]
        mov esi, dword[my]
        call put32
        mov al, byte[zoom]
        mov byte[rbx + 16], al
        add rbx, 20
        lea rsi, [name]
        mov rdi, rbx
        call copy
        mov byte[name], 0
        mov dword[focus], 3
        lea rax, [planet_L_str_34]
        mov qword[status], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
go_mark:
        push rbp
        mov rbp, rsp
        cmp dword[count], 0
        je planet_LBB20_5
        movsxd rax, dword[cur]
        imul rdx, rax, 40
        lea rsi, [tree]
        movzx eax, byte[rdx + rsi + 42]
        lea ecx, [rax - 25]
        cmp cl, -24
        jb planet_LBB20_4
        mov edi, dword[rdx + rsi + 34]
        lea ecx, [rax - 1]
        push 1
        pop r8
        shl r8d, cl
        cmp edi, r8d
        jae planet_LBB20_4
        mov ecx, dword[rdx + rsi + 38]
        cmp ecx, r8d
        jae planet_LBB20_4
        mov dword[zoom], eax
        mov dword[mx], edi
        mov dword[my], ecx
        pop rbp
        jmp refresh
planet_LBB20_4:
        lea rax, [planet_L_str_35]
        mov qword[status], rax
planet_LBB20_5:
        pop rbp
        ret
put32:
        push rbp
        mov rbp, rsp
        xor eax, eax
planet_LBB21_1:
        cmp rax, 4
        je planet_LBB21_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp planet_LBB21_1
planet_LBB21_2:
        pop rbp
        ret
move_mark:
        push rbp
        mov rbp, rsp
        mov eax, dword[cur]
        add edi, eax
        js planet_LBB22_5
        cmp edi, dword[count]
        jge planet_LBB22_5
        imul eax, eax, 40
        movsxd rcx, eax
        imul eax, edi, 40
        lea rdx, [tree]
        add rax, rdx
        add rax, 34
        add rcx, rdx
        add rcx, 34
        xor edx, edx
planet_LBB22_3:
        cmp rdx, 32
        je planet_LBB22_4
        mov sil, byte[rcx + rdx]
        mov r8b, byte[rax + rdx]
        mov byte[rcx + rdx], r8b
        mov byte[rax + rdx], sil
        inc rdx
        jmp planet_LBB22_3
planet_LBB22_4:
        mov dword[cur], edi
        mov dword[focus], 3
        lea rax, [planet_L_str_37]
        mov qword[status], rax
planet_LBB22_5:
        pop rbp
        ret
planet_L_str:
        db 47,83,69,84,84,73,78,71,83,47,80,76,65,78,69,84,95,86,46,73,78,73,0
planet_L_str_1:
        db 47,83,89,83,47,80,76,65,78,69,84,95,86,46,73,78,73,0
planet_L_str_2:
        db 46,106,112,103,0
planet_L_str_3:
        db 47,83,69,84,84,73,78,71,83,47,80,76,95,77,69,84,75,73,46,76,83,84,0
planet_L_str_4:
        db 47,83,89,83,47,80,76,95,77,69,84,75,73,46,76,83,84,0
planet_L_str_5:
        db 73,110,118,97,108,105,100,32,99,97,99,104,101,32,112,97,116,104,0
planet_L_str_6:
        db 122,0
planet_L_str_7:
        db 47,0
planet_L_str_8:
        db 47,120,0
planet_L_str_9:
        db 47,121,0
planet_L_str_10:
        db 120,0
planet_L_str_11:
        db 85,115,101,32,112,97,114,101,110,116,0
planet_L_str_12:
        db 85,115,101,32,99,104,105,108,100,114,101,110,0
planet_L_str_13:
        db 45,0
planet_L_str_14:
        db 43,0
planet_L_str_15:
        db 67,97,99,104,101,58,0
planet_L_str_16:
        db 46,46,46,0
planet_L_str_17:
        db 82,101,102,114,101,115,104,0
planet_L_str_18:
        db 77,97,112,32,116,121,112,101,0
planet_L_str_19:
        db 120,32,0
planet_L_str_20:
        db 32,32,32,121,32,0
planet_L_str_21:
        db 77,97,114,107,101,114,115,0
planet_L_str_22:
        db 94,0
planet_L_str_23:
        db 118,0
planet_L_str_24:
        db 42,0
planet_L_str_25:
        db 65,100,100,32,109,97,114,107,101,114,0
planet_L_str_26:
        db 83,97,118,101,32,109,97,114,107,101,114,115,0
planet_L_str_27:
        db 65,114,114,111,119,115,58,32,109,111,118,101,32,32,32,32,43,47,45,58,32,122,111,111,109,0
planet_L_str_28:
        db 70,50,58,32,115,97,118,101,32,32,32,70,51,58,32,99,104,111,111,115,101,32,102,111,108,100,101,114,0
planet_L_str_29:
        db 69,110,116,101,114,58,32,103,111,32,32,32,68,101,108,58,32,114,101,109,111,118,101,32,109,97,114,107,101,114,0
planet_L_str_30:
        db 70,53,58,32,114,101,102,114,101,115,104,32,32,32,84,97,98,58,32,115,119,105,116,99,104,32,102,111,99,117,115,0
        align 4
planet_L__const_draw_hints_rel:
        dd planet_L_str_27-planet_L__const_draw_hints_rel
        dd planet_L_str_28-planet_L__const_draw_hints_rel
        dd planet_L_str_29-planet_L__const_draw_hints_rel
        dd planet_L_str_30-planet_L__const_draw_hints_rel
planet_L_str_31:
        db 83,97,118,101,32,102,97,105,108,101,100,0
planet_L_str_32:
        db 77,97,114,107,101,114,115,32,115,97,118,101,100,0
planet_L_str_33:
        db 77,97,114,107,101,114,32,108,105,115,116,32,102,117,108,108,0
planet_L_str_34:
        db 77,97,114,107,101,114,32,97,100,100,101,100,0
planet_L_str_35:
        db 73,110,118,97,108,105,100,32,109,97,114,107,101,114,0
planet_L_str_36:
        db 77,97,114,107,101,114,32,100,101,108,101,116,101,100,0
planet_L_str_37:
        db 77,97,114,107,101,114,32,109,111,118,101,100,0
virtual at planet_bss
        align 4
zoom:
        rb 4
        align 4
children:
        rb 4
        align 4
parent:
        rb 4
        align 16
cache:
        rb 4096
        align 4
retry_resize:
        rb 1
        align 4
focus:
        rb 4
        align 8
frame:
        dq 0
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 16
settings.data:
        rb 8192
        align 16
ext:
        rb 100
        align 4
ntypes:
        rb 4
        align 16
tree:
        rb 10267
        align 4
count:
        rb 4
        align 4
cur:
        rb 4
        align 4
top:
        rb 4
        align 4
mx:
        rb 4
        align 4
my:
        rb 4
        align 16
tile:
        rb 262144
        align 16
filename:
        rb 4096
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 1024
        align 4
type:
        rb 4
        align 16
name:
        rb 20
        align 8
status:
        rb 8
        align 4
selected:
        rb 1
end virtual
