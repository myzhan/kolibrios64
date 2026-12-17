; Generated native x86-64 assembly.
prmk_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        call get_canvas
        mov qword[pixels], rax
        call clock_ticks
        and dword[shift], 0
        and dword[address], 0
        and dword[pending], 0
        or dword[hexpos], -1
        mov dword[seed], eax
        mov byte[typing], 0
        cmp byte[rbx], 0
        je prmk_LBB0_4
        mov rdi, rbx
        call len
        cmp eax, 4095
        jg prmk_LBB0_4
        mov rdi, rbx
        call copy
        xor edi, edi
        call transfer
        test eax, eax
        jne prmk_LBB0_5
        lea rax, [prmk_L_str]
        mov qword[notice], rax
        jmp prmk_LBB0_5
prmk_LBB0_4:
        lea rdi, [prmk_L_str_1]
        call copy
prmk_LBB0_5:
        push 13
        pop r12
        push 15
        pop r15
        mov qword[rbp - 56], 0
prmk_LBB0_6:
        call clock_ticks
        cmp byte[running], 1
        jne prmk_LBB0_7
        mov rbx, rax
        cmp rax, qword[rbp - 56]
        mov r13d, 16777215
        jb prmk_LBB0_10
        call step
        add rbx, 10
        mov qword[rbp - 56], rbx
        jmp prmk_LBB0_10
prmk_LBB0_7:
        mov r13d, 16777215
prmk_LBB0_10:
        cmp dword[compact], 0
        mov edx, 198
        mov eax, 485
        cmove edx, eax
        mov dword[width], edx
        xor edi, edi
        xor esi, esi
        mov ecx, 343
        mov r8d, 14342874
        call box
        call keypad
        mov rdx, rax
        add rdx, 118
        mov rsi, qword[pixels]
        mov edi, dword[width]
        imul r8d, edi, 75
        add r8d, 2
        xor r9d, r9d
prmk_LBB0_11:
        cmp r9, 262
        je prmk_LBB0_12
        mov ecx, 261
        sub rcx, r9
        imul r10, rcx, 96
        add r10, rdx
        xor r11d, r11d
        xor ebx, ebx
prmk_LBB0_28:
        cmp rbx, 185
        je prmk_LBB0_29
        mov ecx, ebx
        shr ecx, 1
        movzx r14d, byte[r10 + rcx]
        mov ecx, r11d
        not cl
        and cl, 4
        shr r14d, cl
        and r14d, 15
        movzx ecx, word[rax + 4*r14 + 54]
        movzx r14d, byte[rax + 4*r14 + 56]
        shl r14d, 16
        or r14d, ecx
        lea ecx, [r8 + rbx]
        movsxd rcx, ecx
        mov dword[rsi + 4*rcx], r14d
        inc rbx
        add r11d, 4
        jmp prmk_LBB0_28
prmk_LBB0_29:
        inc r9
        add r8, rdi
        jmp prmk_LBB0_11
prmk_LBB0_12:
        mov edi, r12d
        push 24
        pop rsi
        push 122
        pop rdx
        push 20
        pop rbx
        mov ecx, ebx
        mov r8d, 16777215
        call box
        movsd xmm0, qword[stack+8]
        mov edi, ebx
        push 30
        pop rsi
        mov edx, 255
        call value
        cmp dword[program], 0
        lea rdx, [prmk_L_str_4]
        lea rax, [prmk_L_str_5]
        cmove rdx, rax
        cmp byte[running], 0
        lea rax, [prmk_L_str_3]
        cmovne rdx, rax
        mov edi, r12d
        push 8
        pop rbx
        mov esi, ebx
        mov ecx, 17818
        call text
        mov eax, dword[shift]
        test eax, eax
        je prmk_LBB0_14
        cmp eax, 1
        lea rdx, [prmk_L_str_7]
        lea rax, [prmk_L_str_6]
        cmove rdx, rax
        push 54
        pop rdi
        mov esi, ebx
        mov ecx, 13369344
        call text
prmk_LBB0_14:
        mov edx, dword[pending]
        test edx, edx
        je prmk_LBB0_16
        push 71
        pop rdi
        mov esi, ebx
        mov ecx, 17818
        call code
prmk_LBB0_16:
        mov rdx, qword[notice]
        test rdx, rdx
        je prmk_LBB0_18
        mov edi, r12d
        push 51
        pop rsi
        mov ecx, 11141120
        call text
prmk_LBB0_18:
        mov edi, 137
        push 48
        pop rsi
        push 32
        pop rdx
        push 12
        pop rcx
        mov r8d, 8947848
        call box
        mov ebx, 140
        mov r14d, dword[angle]
prmk_LBB0_19:
        cmp ebx, 167
        je prmk_LBB0_20
        sub r14d, 1
        mov r8d, 0
        cmovb r8d, r13d
        mov edi, ebx
        push 50
        pop rsi
        push 8
        pop rcx
        mov edx, ecx
        call box
        add ebx, 9
        jmp prmk_LBB0_19
prmk_LBB0_20:
        mov edi, 133
        push 63
        pop rsi
        lea rdx, [prmk_L_str_8]
        xor ecx, ecx
        call text
        mov edi, 176
        push 61
        pop rsi
        push 12
        pop rdx
        push 11
        pop rcx
        mov r8d, 16777215
        call box
        cmp dword[compact], 0
        lea rdx, [prmk_L_str_9]
        lea rax, [prmk_L_str_10]
        cmove rdx, rax
        mov edi, 179
        push 62
        pop rsi
        xor ecx, ecx
        call text
        cmp dword[compact], 0
        jne prmk_LBB0_38
        xor ebx, ebx
        mov edi, 240
        push 4
        pop rsi
        lea rdx, [prmk_L_str_11]
        xor ecx, ecx
        call text
        mov edi, 240
        mov esi, 220
        lea rdx, [prmk_L_str_12]
        xor ecx, ecx
        call text
        lea rsi, [reg]
        lea r13, [stack+152]
        xor r15d, r15d
prmk_LBB0_22:
        cmp r15, 20
        je prmk_LBB0_23
        lea eax, [rbx + 60]
        mov qword[rbp - 64], rbx
        mov rcx, qword[rbp - 64]
        lea ebx, [rcx + 20]
        xor ecx, ecx
        cmp r15, 19
        setne cl
        cmp r15, 15
        cmovae ebx, eax
        lea rax, [hex]
        lea rax, [rax + r15]
        lea rdx, [prmk_L_str_13]
        lea rdx, [r15 + rdx - 15]
        cmovb rdx, rax
        mov al, byte[rdx]
        mov byte[rbp - 45], al
        lea eax, [rcx + 8*rcx + 49]
        mov byte[rbp - 44], al
        mov byte[rbp - 43], 0
        mov r12, r13
        cmovb r12, rsi
        mov edi, 210
        mov r14, rsi
        mov esi, ebx
        lea rdx, [rbp - 45]
        xor ecx, ecx
        call text
        movsd xmm0, qword[r12]
        mov edi, 230
        mov esi, ebx
        mov rbx, qword[rbp - 64]
        xor edx, edx
        call value
        mov rsi, r14
        inc r15
        add r13, -8
        add rsi, 8
        add ebx, 12
        jmp prmk_LBB0_22
prmk_LBB0_23:
        mov edi, 403
        push 4
        pop rsi
        lea rdx, [prmk_L_str_14]
        xor ecx, ecx
        call text
        mov edi, 403
        push 12
        pop rsi
        lea rdx, [prmk_L_str_15]
        xor ecx, ecx
        call text
        xor r14d, r14d
        push 24
        pop rbx
        push 13
        pop r12
prmk_LBB0_24:
        cmp r14d, 26
        push 26
        pop rcx
        je prmk_LBB0_33
        movzx r13d, byte[pc]
        mov rax, r13
        xor edx, edx
        div rcx
        imul rdx, rax, 26
        add rdx, r14
        cmp edx, 255
        ja prmk_LBB0_33
        cmp edx, r13d
        mov r15, rcx
        mov ecx, 17818
        mov eax, 13369344
        cmove ecx, eax
        mov edi, 400
        mov esi, ebx
        call code
        mov rax, r13
        xor edx, edx
        div r15
        imul rax, rax, 26
        add rax, r14
        lea rcx, [pmem]
        movzx edx, byte[rcx + rax]
        mov edi, 430
        mov esi, ebx
        mov ecx, 17818
        call code
        add ebx, 11
        inc r14
        jmp prmk_LBB0_24
prmk_LBB0_33:
        cmp dword[address], 0
        lea rdx, [prmk_L_str_16]
        lea rax, [prmk_L_str_17]
        cmove rdx, rax
        mov edi, 380
        mov esi, 323
        xor ecx, ecx
        call text
        movzx edx, byte[pc]
        mov edi, 400
        mov esi, 323
        xor ecx, ecx
        call code
        mov edi, 427
        mov esi, 320
        push 20
        pop rdx
        push 16
        pop rcx
        mov r8d, 16777215
        call box
        mov eax, dword[hexpos]
        mov cl, 115
        cmp rax, 16
        mov r13d, 16777215
        push 15
        pop r15
        je prmk_LBB0_37
        test eax, eax
        js prmk_LBB0_35
        lea rcx, [hex]
        mov cl, byte[rax + rcx]
        jmp prmk_LBB0_37
prmk_LBB0_35:
        mov cl, 32
prmk_LBB0_37:
        mov byte[rbp - 42], cl
        mov byte[rbp - 41], 0
        mov edi, 430
        mov esi, 323
        lea rdx, [rbp - 42]
        xor ecx, ecx
        call text
        mov edi, 210
        mov esi, 323
        lea rdx, [prmk_L_str_18]
        xor ecx, ecx
        call text
prmk_LBB0_38:
        cmp dword[dialog], 0
        je prmk_LBB0_40
        xor edi, edi
        push 4
        pop rsi
        mov edx, 195
        push 25
        pop rcx
        mov r8d, 11189196
        call box
        cmp byte[selected], 0
        mov r8d, 16777215
        mov eax, 17818
        cmovne r8d, eax
        mov ebx, 0
        cmovne ebx, r13d
        push 3
        pop rdi
        push 8
        pop rsi
        mov edx, 140
        push 18
        pop rcx
        call box
        lea r14, [path]
        mov rdi, r14
        call len
        cmp eax, 23
        push 22
        pop rcx
        cmovl eax, ecx
        lea rdx, [rax + r14 - 22]
        push 5
        pop rdi
        push 12
        pop r14
        mov esi, r14d
        mov ecx, ebx
        call text
        cmp dword[dialog], 1
        lea rdx, [prmk_L_str_20]
        lea rax, [prmk_L_str_19]
        cmove rdx, rax
        mov edi, 150
        mov esi, r14d
        xor ecx, ecx
        call text
prmk_LBB0_40:
        mov edi, dword[width]
        mov esi, 343
        call present
        movzx edx, byte[running]
        dec rdx
        or rdx, 10
        mov esi, 2051
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js prmk_LBB0_119
        mov rbx, rax
        test bl, 1
        je prmk_LBB0_98
        call key_event
        mov r14d, eax
        and eax, 32512
        cmp eax, 7424
        jne prmk_LBB0_44
        xor eax, eax
        test r14w, r14w
        setns al
        mov dword[ctrl], eax
prmk_LBB0_44:
        test r14w, r14w
        js prmk_LBB0_98
        mov r13d, r14d
        shr r13d, 8
        mov ecx, 255
        and r13d, ecx
        mov eax, dword[dialog]
        cmp r13d, 1
        jne prmk_LBB0_55
        test eax, eax
        je prmk_LBB0_48
        and dword[dialog], 0
        jmp prmk_LBB0_98
prmk_LBB0_55:
        mov esi, r14d
        and esi, ecx
        test eax, eax
        je prmk_LBB0_72
        mov r15, rsi
        lea rdi, [path]
        call len
        cmp r13d, 14
        je prmk_LBB0_60
        cmp r13d, 83
        je prmk_LBB0_60
        cmp r13d, 28
        jne prmk_LBB0_67
        call confirm
        push 15
        pop r15
        jmp prmk_LBB0_98
prmk_LBB0_48:
        cmp byte[running], 1
        jne prmk_LBB0_50
        mov byte[running], 0
        jmp prmk_LBB0_98
prmk_LBB0_72:
        mov eax, dword[ctrl]
        test eax, eax
        setne cl
        cmp r13d, 31
        sete dl
        cmp r13d, 60
        je prmk_LBB0_74
        and dl, cl
        jne prmk_LBB0_74
        test eax, eax
        setne al
        cmp r13d, 38
        sete cl
        cmp r13d, 61
        je prmk_LBB0_78
        and cl, al
        jne prmk_LBB0_78
        cmp r13d, 57
        je prmk_LBB0_81
        cmp r13d, 28
        jne prmk_LBB0_82
prmk_LBB0_81:
        push 4
        pop rdi
        call button
        jmp prmk_LBB0_98
prmk_LBB0_60:
        test eax, eax
        sete cl
        or cl, byte[selected]
        test cl, 1
        push 15
        pop r15
        je prmk_LBB0_62
        xor ecx, ecx
        jmp prmk_LBB0_66
prmk_LBB0_74:
        mov byte[running], 0
        mov dword[dialog], 2
        jmp prmk_LBB0_75
prmk_LBB0_50:
        cmp dword[shift], 0
        jne prmk_LBB0_54
        cmp dword[address], 0
        jne prmk_LBB0_54
        cmp dword[pending], 0
        jne prmk_LBB0_54
        cmp dword[hexpos], 0
        js prmk_LBB0_119
prmk_LBB0_54:
        and dword[shift], 0
        and dword[address], 0
        and dword[pending], 0
        mov byte[typing], 0
        or dword[hexpos], -1
        jmp prmk_LBB0_98
prmk_LBB0_62:
        cdqe
        mov rdx, rax
        shl rdx, 32
        mov r8, -4294967296
        add rdx, r8
        dec rax
        mov rsi, rax
prmk_LBB0_63:
        mov rcx, rdx
        sub rsi, 1
        jb prmk_LBB0_65
        lea rdx, [rcx + r8]
        lea rdi, [path]
        cmp byte[rax + rdi], -64
        mov rax, rsi
        jl prmk_LBB0_63
prmk_LBB0_65:
        sar rcx, 32
prmk_LBB0_66:
        xor eax, eax
        lea rdx, [path]
        mov byte[rcx + rdx], al
        mov byte[selected], al
        jmp prmk_LBB0_98
prmk_LBB0_67:
        add r15d, -127
        cmp r15d, -95
        push 15
        pop r15
        jb prmk_LBB0_98
        cmp dword[ctrl], 0
        jne prmk_LBB0_98
        cmp byte[selected], 0
        mov ecx, 0
        cmovne eax, ecx
        cmp eax, 4094
        jg prmk_LBB0_71
        cdqe
        lea rcx, [path]
        mov byte[rax + rcx], r14b
        mov byte[rax + rcx + 1], 0
prmk_LBB0_71:
        mov byte[selected], 0
        jmp prmk_LBB0_98
prmk_LBB0_78:
        mov byte[running], 0
        mov dword[dialog], 1
prmk_LBB0_75:
        mov byte[selected], 1
        and qword[notice], 0
prmk_LBB0_98:
        test bl, 2
        je prmk_LBB0_6
        call click_event
        test eax, eax
        js prmk_LBB0_6
        mov ebx, eax
        movzx r13d, bx
        shr ebx, 16
        cmp dword[dialog], 0
        je prmk_LBB0_103
        add ebx, -8
        cmp ebx, 20
        setb al
        cmp r13d, 146
        setae cl
        and cl, al
        cmp cl, 1
        jne prmk_LBB0_6
        call confirm
        jmp prmk_LBB0_6
prmk_LBB0_103:
        lea eax, [rbx - 50]
        cmp eax, 8
        setb cl
        lea eax, [r13 - 140]
        cmp eax, 26
        setb dl
        and dl, cl
        cmp dl, 1
        jne prmk_LBB0_105
        movzx eax, al
        mov cl, 9
        div cl
        movzx eax, al
        mov dword[angle], eax
prmk_LBB0_105:
        lea eax, [rbx - 61]
        cmp eax, 12
        setb al
        lea ecx, [r13 - 176]
        cmp ecx, 13
        setb cl
        and cl, al
        cmp cl, 1
        jne prmk_LBB0_108
        cmp dword[compact], 0
        mov r8, 96548004365860863
        mov rax, 96546771710246911
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        mov rdx, rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js prmk_LBB0_108
        xor eax, eax
        cmp dword[compact], 0
        sete al
        mov dword[compact], eax
prmk_LBB0_108:
        lea r8d, [rbx - 89]
        lea edx, [r13 - 8]
        movzx eax, dl
        mov cl, 36
        div cl
        mov ecx, eax
        movzx esi, ah
        movzx eax, r8b
        mov dil, 42
        div dil
        movzx edi, ah
        cmp r8d, 232
        ja prmk_LBB0_113
        cmp edx, 171
        ja prmk_LBB0_113
        cmp sil, 27
        ja prmk_LBB0_113
        cmp dil, 22
        ja prmk_LBB0_113
        movzx eax, al
        lea eax, [rax + 4*rax]
        add al, cl
        movzx edi, al
        call button
prmk_LBB0_113:
        add r13d, -451
        lea ecx, [rbx - 310]
        mov al, byte[running]
        cmp r13d, -51
        jb prmk_LBB0_6
        cmp ecx, -286
        jb prmk_LBB0_6
        test al, 1
        jne prmk_LBB0_6
        movzx eax, byte[pc]
        mov cl, 26
        div cl
        movzx eax, al
        imul ecx, eax, 26
        add ebx, -24
        mov eax, ebx
        xor edx, edx
        mov si, 11
        div si
        movzx eax, ax
        add eax, ecx
        cmp eax, 255
        ja prmk_LBB0_118
        mov byte[pc], al
prmk_LBB0_118:
        and dword[shift], 0
        and dword[address], 0
        and dword[pending], 0
        mov byte[typing], 0
        or dword[hexpos], -1
        jmp prmk_LBB0_6
prmk_LBB0_82:
        cmp byte[running], 0
        jne prmk_LBB0_98
        and qword[notice], 0
        cmp r13d, 77
        je prmk_LBB0_88
        cmp r13d, 71
        je prmk_LBB0_89
        cmp r13d, 75
        je prmk_LBB0_88
        cmp r13d, 14
        jne prmk_LBB0_90
        or dword[hexpos], -1
        and dword[address], 0
        jmp prmk_LBB0_98
prmk_LBB0_88:
        cmp r13d, 77
        setne al
        neg al
        or al, 1
        add byte[pc], al
        jmp prmk_LBB0_98
prmk_LBB0_89:
        mov byte[pc], 0
        jmp prmk_LBB0_98
prmk_LBB0_90:
        and r14d, 223
        cmp r14d, 83
        jne prmk_LBB0_92
        mov dword[hexpos], 16
        jmp prmk_LBB0_98
prmk_LBB0_92:
        cmp dword[hexpos], 16
        jne prmk_LBB0_94
        or dword[hexpos], -1
        xor eax, eax
        cmp r14d, 75
        sete al
        mov dword[address], eax
        jmp prmk_LBB0_98
prmk_LBB0_94:
        lea edi, [rsi - 48]
        cmp edi, 9
        jbe prmk_LBB0_97
        or esi, 32
        lea eax, [rsi - 97]
        cmp eax, 5
        ja prmk_LBB0_98
        add esi, -87
        mov edi, esi
prmk_LBB0_97:
        call nibble
        jmp prmk_LBB0_98
prmk_LBB0_119:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
len:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
prmk_LBB1_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne prmk_LBB1_1
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [path]
prmk_LBB2_1:
        mov dl, byte[rdi + rax]
        test dl, dl
        je prmk_LBB2_3
        mov byte[rax + rcx], dl
        inc rax
        jmp prmk_LBB2_1
prmk_LBB2_3:
        mov byte[rax + rcx], 0
        pop rbp
        ret
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 456
        test edi, edi
        je prmk_LBB3_6
        lea rbx, [transfer.tags]
        xor r15d, r15d
        lea r12, [transfer.off]
        push 6
        pop r14
prmk_LBB3_2:
        cmp r15, 12
        je prmk_LBB3_3
        movsxd rax, dword[r15 + r12]
        lea rdi, [rax + rbp]
        add rdi, -496
        mov rsi, rbx
        mov edx, r14d
        call bytes
        add r15, 4
        add rbx, 6
        jmp prmk_LBB3_2
prmk_LBB3_3:
        lea rdi, [rbp - 490]
        lea rsi, [stack]
        push 40
        pop rdx
        call bytes
        lea rdi, [rbp - 444]
        lea rsi, [reg]
        push 120
        pop rdx
        call bytes
        lea rdi, [rbp - 318]
        lea rsi, [pmem]
        mov edx, 256
        call bytes
        lea rdx, [path]
        push 11
        pop rdi
        lea rcx, [rbp - 496]
        mov r8d, 434
        xor esi, esi
        call native_call
        xor r15d, r15d
        test rax, rax
        sete r15b
        jmp prmk_LBB3_4
prmk_LBB3_6:
        lea rsi, [path]
        xor r15d, r15d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12d, r12d
        js prmk_LBB3_4
        and r12d, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r12
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        add rax, -178
        cmp rax, 256
        ja prmk_LBB3_30
        xor r15d, r15d
        push 7
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je prmk_LBB3_9
prmk_LBB3_30:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
prmk_LBB3_18:
        xor r15d, r15d
prmk_LBB3_4:
        mov eax, r15d
        add rsp, 456
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prmk_LBB3_9:
        push 5
        pop rdi
        lea r14, [rbp - 496]
        mov rsi, r12
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        mov r13, rax
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r13, rbx
        jne prmk_LBB3_4
        lea rax, [transfer.tags]
        xor ecx, ecx
        lea rdx, [transfer.off]
prmk_LBB3_11:
        cmp rcx, 3
        je prmk_LBB3_12
        movsxd rsi, dword[rdx + 4*rcx]
        add rsi, rbp
        add rsi, -496
        xor edi, edi
prmk_LBB3_16:
        cmp rdi, 6
        je prmk_LBB3_19
        mov r8b, byte[rsi + rdi]
        cmp r8b, byte[rax + rdi]
        lea rdi, [rdi + 1]
        je prmk_LBB3_16
        jmp prmk_LBB3_18
prmk_LBB3_19:
        inc rcx
        add rax, 6
        jmp prmk_LBB3_11
prmk_LBB3_12:
        xor r13d, r13d
        mov r15, 9223372036854775807
        mov r12, 9218868437227405311
prmk_LBB3_13:
        cmp r13, 20
        je prmk_LBB3_20
        lea rsi, [r14 + 12]
        lea rax, [r14 + 6]
        cmp r13, 5
        cmovb rsi, rax
        lea rdi, [rbp - 48]
        push 8
        pop rdx
        call bytes
        mov rax, qword[rbp - 48]
        and rax, r15
        inc r13
        add r14, 8
        cmp rax, r12
        jle prmk_LBB3_13
        jmp prmk_LBB3_18
prmk_LBB3_20:
        lea rsi, [rbp - 490]
        lea rdi, [stack]
        push 40
        pop rdx
        call bytes
        lea rsi, [rbp - 444]
        lea rdi, [reg]
        push 120
        pop rdx
        call bytes
        xor ecx, ecx
        lea rax, [pmem]
prmk_LBB3_21:
        cmp rcx, 256
        je prmk_LBB3_22
        lea rdx, [rcx + 178]
        cmp rbx, rdx
        jle prmk_LBB3_26
        mov sil, byte[rbp + rcx - 318]
        jmp prmk_LBB3_28
prmk_LBB3_26:
        xor esi, esi
prmk_LBB3_28:
        mov byte[rcx + rax], sil
        add rdx, -177
        mov rcx, rdx
        jmp prmk_LBB3_21
prmk_LBB3_22:
        xor eax, eax
        lea rcx, [returns]
prmk_LBB3_23:
        cmp rax, 5
        je prmk_LBB3_24
        mov byte[rax + rcx], 0
        inc rax
        jmp prmk_LBB3_23
prmk_LBB3_24:
        xor eax, eax
        mov byte[lift], al
        and dword[program], 0
        mov byte[running], al
        and dword[shift], 0
        mov byte[pc], al
        and dword[address], 0
        mov byte[typing], al
        and dword[pending], 0
        or dword[hexpos], -1
        push 1
        pop r15
        jmp prmk_LBB3_4
step:
        push rbp
        mov rbp, rsp
        movzx eax, byte[pc]
        cmp rax, 255
        je prmk_LBB4_1
        lea ecx, [rax + 1]
        mov byte[pc], cl
        lea rcx, [pmem]
        movzx edi, byte[rax + rcx]
        pop rbp
        jmp execute
prmk_LBB4_1:
        mov byte[running], 0
        pop rbp
        ret
bytes:
        push rbp
        mov rbp, rsp
        xor eax, eax
prmk_LBB5_1:
        test edx, edx
        jle prmk_LBB5_3
        dec edx
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp prmk_LBB5_1
prmk_LBB5_3:
        pop rbp
        ret
        align 16
prmk_LCPI6_0:
        dq 0x3ff0000000000000
        dq 0x3f91df46a2529d39
prmk_LCPI6_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
prmk_LCPI6_5:
        dq 0x3ff0000000000000
        dq 0xbff0000000000000
prmk_LCPI6_6:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
prmk_LCPI6_1:
        dq 0x3f9015bf9217271a
prmk_LCPI6_2:
        dq 0x3df0000000000000
prmk_LCPI6_4:
        dq 0x4340000000000000
prmk_LCPI6_7:
        dq 0x3ff0000000000000
prmk_LCPI6_8:
        dq 0xbff0000000000000
prmk_LCPI6_9:
        dq 0x406fe00000000000
prmk_LCPI6_10:
        dq 0x3fe0000000000000
prmk_LCPI6_11:
        dq 0x4024000000000000
execute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov ebx, edi
        cmp edi, 13
        ja prmk_LBB6_3
        jne prmk_LBB6_8
        and qword[stack+8], 0
        xor eax, eax
        mov byte[lift], al
        mov byte[typing], al
        jmp prmk_LBB6_99
prmk_LBB6_3:
        mov byte[typing], 0
        mov byte[lift], 1
        mov r15d, ebx
        shr r15d, 4
        mov r14d, ebx
        and r14d, 15
        cmp r15d, 4
        sete al
        cmp ebx, 96
        setae cl
        or cl, al
        cmp cl, 1
        jne prmk_LBB6_12
        cmp r15d, 15
        setne al
        cmp r14d, 15
        setne cl
        test al, cl
        je prmk_LBB6_94
        cmp r15d, 4
        jne prmk_LBB6_22
        movsd xmm0, qword[stack+8]
        mov eax, r14d
prmk_LBB6_7:
        lea rcx, [reg]
        movsd qword[rcx + 8*rax], xmm0
        jmp prmk_LBB6_99
prmk_LBB6_8:
        cmp ebx, 11
        setne cl
        mov al, byte[typing]
        or cl, al
        test cl, 1
        je prmk_LBB6_19
        test al, 1
        je prmk_LBB6_25
        mov al, byte[exponent]
        cmp ebx, 12
        jne prmk_LBB6_58
        test al, 1
        je prmk_LBB6_31
        jmp prmk_LBB6_99
prmk_LBB6_12:
        cmp r15d, 5
        jne prmk_LBB6_20
        lea eax, [rbx - 85]
        cmp eax, 2
        jb prmk_LBB6_94
        cmp ebx, 95
        je prmk_LBB6_94
        cmp ebx, 82
        je prmk_LBB6_71
        cmp ebx, 84
        je prmk_LBB6_99
        cmp ebx, 80
        jne prmk_LBB6_75
        mov byte[running], 0
        push 13
        pop rdi
        push 42
        pop rsi
        push 55
        pop rdx
        push 4
        pop rcx
        xor r8d, r8d
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp native_call
prmk_LBB6_19:
        xor byte[stack+15], -128
        jmp prmk_LBB6_99
prmk_LBB6_20:
        mov edx, dword[angle]
        xor eax, eax
        cmp edx, 2
        sete cl
        cmp edx, 1
        je prmk_LBB6_35
        mov al, cl
        lea rcx, [prmk_LCPI6_0]
        movsd xmm0, qword[rcx + 8*rax]
        jmp prmk_LBB6_36
prmk_LBB6_22:
        cmp r15d, 6
        jne prmk_LBB6_64
        mov eax, r14d
prmk_LBB6_24:
        lea rcx, [reg]
        movsd xmm0, qword[rcx + 8*rax]
        movsd xmm1, qword[stack+24]
        movsd qword[stack+32], xmm1
        movupd xmm1, dqword[stack+8]
        movapd dqword[stack+16], xmm1
        jmp prmk_LBB6_98
prmk_LBB6_25:
        cmp ebx, 12
        je prmk_LBB6_28
        test byte[lift], 1
        je prmk_LBB6_28
        movsd xmm0, qword[stack+24]
        movsd qword[stack+32], xmm0
        movupd xmm0, dqword[stack+8]
        movapd dqword[stack+16], xmm0
        and qword[stack+8], 0
prmk_LBB6_28:
        and dword[expsign], 0
        and dword[negative], 0
        and dword[power], 0
        xor eax, eax
        and dword[digits], 0
        mov byte[exponent], al
        and dword[mantissa], 0
        mov byte[decimal], al
        mov dword[divisor], 1
        mov byte[typing], 1
        cmp ebx, 10
        je prmk_LBB6_80
        cmp ebx, 11
        je prmk_LBB6_81
        cmp ebx, 12
        jne prmk_LBB6_82
prmk_LBB6_31:
        mov byte[exponent], 1
        cmp dword[digits], 0
        jne prmk_LBB6_99
        movsd xmm0, qword[stack+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne prmk_LBB6_99
        jp prmk_LBB6_99
        mov rax, 4607182418800017408
        jmp prmk_LBB6_34
prmk_LBB6_35:
        movsd xmm0, qword[prmk_LCPI6_1]
prmk_LBB6_36:
        movupd xmm3, dqword[stack+8]
        lea eax, [rbx - 21]
        cmp eax, 4
        jb prmk_LBB6_70
        movsd qword[rbp - 56], xmm0
        lea eax, [rbx - 25]
        cmp eax, 3
        jb prmk_LBB6_90
        lea eax, [rbx - 28]
        cmp eax, 3
        jb prmk_LBB6_91
        lea eax, [rbx - 52]
        cmp eax, 2
        jb prmk_LBB6_100
        cmp ebx, 59
        je prmk_LBB6_135
        cmp ebx, 15
        je prmk_LBB6_123
        cmp ebx, 16
        je prmk_LBB6_131
        cmp ebx, 17
        je prmk_LBB6_124
        cmp ebx, 18
        je prmk_LBB6_139
        cmp ebx, 19
        je prmk_LBB6_127
        cmp ebx, 20
        je prmk_LBB6_125
        cmp ebx, 32
        je prmk_LBB6_140
        cmp ebx, 33
        je prmk_LBB6_70
        cmp ebx, 34
        je prmk_LBB6_141
        cmp ebx, 35
        je prmk_LBB6_133
        cmp ebx, 36
        je prmk_LBB6_70
        cmp ebx, 37
        je prmk_LBB6_137
        cmp ebx, 49
        je prmk_LBB6_126
        cmp ebx, 50
        je prmk_LBB6_132
        cmp ebx, 54
        je prmk_LBB6_130
        cmp ebx, 14
        jne prmk_LBB6_94
        movsd xmm0, qword[stack+24]
        movsd qword[stack+32], xmm0
        movapd dqword[stack+16], xmm3
        mov byte[lift], 0
        jmp prmk_LBB6_99
prmk_LBB6_58:
        test al, 1
        je prmk_LBB6_78
        movsd xmm0, qword[stack+8]
        mov eax, dword[power]
        mov ecx, dword[expsign]
        xor edx, edx
        test eax, eax
        cmovg edx, eax
        movsd xmm1, qword[prmk_LCPI6_11]
        mov esi, edx
prmk_LBB6_60:
        sub esi, 1
        jb prmk_LBB6_88
        test ecx, ecx
        je prmk_LBB6_63
        mulsd xmm0, xmm1
        jmp prmk_LBB6_60
prmk_LBB6_63:
        divsd xmm0, xmm1
        jmp prmk_LBB6_60
prmk_LBB6_64:
        and ebx, 208
        cmp ebx, 192
        je prmk_LBB6_67
        cmp r15d, 9
        je prmk_LBB6_67
        cmp r15d, 7
        jne prmk_LBB6_68
prmk_LBB6_67:
        mov edi, r15d
        call condition
        test eax, eax
        jne prmk_LBB6_99
prmk_LBB6_68:
        cmp r14d, 3
        ja prmk_LBB6_109
        mov eax, r14d
        lea rcx, [reg]
        movsd xmm0, qword[rcx + 8*rax]
        addsd xmm0, qword[prmk_LCPI6_8]
        jmp prmk_LBB6_111
prmk_LBB6_70:
        movapd xmm1, xmm3
        unpckhpd xmm1, xmm3
        mov edi, ebx
        movapd xmm0, xmm3
        jmp prmk_LBB6_92
prmk_LBB6_71:
        mov al, byte[returns]
        mov byte[pc], al
        xor eax, eax
        lea rcx, [returns]
prmk_LBB6_72:
        cmp rax, 4
        je prmk_LBB6_74
        mov dl, byte[rax + rcx + 1]
        mov byte[rax + rcx], dl
        inc rax
        jmp prmk_LBB6_72
prmk_LBB6_74:
        mov byte[returns+4], 0
        jmp prmk_LBB6_99
prmk_LBB6_75:
        movzx eax, byte[pc]
        lea ecx, [rax + 1]
        mov byte[pc], cl
        lea rcx, [pmem]
        mov r15b, byte[rax + rcx]
        mov eax, ebx
        or eax, 2
        cmp eax, 83
        jne prmk_LBB6_118
        movzx edi, r15b
        xor esi, esi
        cmp ebx, 83
prmk_LBB6_77:
        sete sil
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp branch
prmk_LBB6_78:
        cmp ebx, 11
        je prmk_LBB6_81
        cmp ebx, 10
        jne prmk_LBB6_82
prmk_LBB6_80:
        mov byte[decimal], 1
        jmp prmk_LBB6_85
prmk_LBB6_81:
        xor eax, eax
        cmp dword[negative], 0
        sete al
        mov dword[negative], eax
        jmp prmk_LBB6_85
prmk_LBB6_82:
        mov eax, dword[digits]
        cmp eax, 8
        jg prmk_LBB6_85
        imul ecx, dword[mantissa], 10
        add ecx, ebx
        mov dword[mantissa], ecx
        inc eax
        mov dword[digits], eax
        cmp byte[decimal], 1
        jne prmk_LBB6_85
        imul eax, dword[divisor], 10
        mov dword[divisor], eax
prmk_LBB6_85:
        cmp dword[negative], 0
        mov eax, dword[mantissa]
        cvtsi2sd xmm0, rax
        je prmk_LBB6_87
        orpd xmm0, dqword[prmk_LCPI6_6]
prmk_LBB6_87:
        mov eax, dword[divisor]
        cvtsi2sd xmm1, rax
        divsd xmm0, xmm1
        jmp prmk_LBB6_98
prmk_LBB6_88:
        cmp ebx, 11
        jne prmk_LBB6_102
        xor eax, eax
        test ecx, ecx
        sete al
        mov dword[expsign], eax
        mov ecx, eax
        jmp prmk_LBB6_107
prmk_LBB6_90:
        movapd xmm1, xmm3
        unpckhpd xmm1, xmm3
        mov edi, ebx
        movapd xmm0, xmm3
        movapd dqword[rbp - 48], xmm3
        call prmk_math
        movapd xmm3, dqword[rbp - 48]
        divsd xmm0, qword[rbp - 56]
        jmp prmk_LBB6_93
prmk_LBB6_91:
        movsd xmm0, qword[rbp - 56]
        mulsd xmm0, xmm3
        movapd xmm1, xmm3
        unpckhpd xmm1, xmm3
        mov edi, ebx
prmk_LBB6_92:
        movapd dqword[rbp - 48], xmm3
        call prmk_math
        movapd xmm3, dqword[rbp - 48]
prmk_LBB6_93:
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jl prmk_LBB6_95
prmk_LBB6_94:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp error
prmk_LBB6_95:
        mov eax, ebx
        and eax, 124
        cmp eax, 16
        setne al
        cmp ebx, 54
        setne cl
        test cl, al
        jne prmk_LBB6_97
        movupd xmm1, dqword[stack+24]
        movapd dqword[stack+16], xmm1
prmk_LBB6_97:
        movlpd qword[stack], xmm3
prmk_LBB6_98:
        movsd qword[stack+8], xmm0
prmk_LBB6_99:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
prmk_LBB6_100:
        movapd xmm1, dqword[prmk_LCPI6_3]
        cvttsd2si rax, xmm3
        cvtsi2sd xmm2, rax
        andpd xmm1, xmm3
        movsd xmm0, qword[prmk_LCPI6_4]
        cmplesd xmm0, xmm1
        movapd xmm1, xmm0
        andpd xmm1, xmm3
        andnpd xmm0, xmm2
        orpd xmm0, xmm1
        cmp ebx, 53
        jne prmk_LBB6_93
        movapd xmm1, xmm3
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        jmp prmk_LBB6_93
prmk_LBB6_102:
        cmp ebx, 9
        ja prmk_LBB6_107
        push 10
        pop rsi
        xor edx, edx
        div esi
        imul edx, edx, 10
        add edx, ebx
        mov dword[power], edx
        jmp prmk_LBB6_107
prmk_LBB6_104:
        test ecx, ecx
        je prmk_LBB6_106
        divsd xmm0, xmm1
        jmp prmk_LBB6_107
prmk_LBB6_106:
        mulsd xmm0, xmm1
prmk_LBB6_107:
        sub edx, 1
        jae prmk_LBB6_104
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405311
        cmp rax, rcx
        jle prmk_LBB6_98
        jmp prmk_LBB6_94
prmk_LBB6_109:
        mov eax, r14d
        lea rcx, [reg]
        movsd xmm0, qword[rcx + 8*rax]
        cmp r14d, 6
        ja prmk_LBB6_112
        addsd xmm0, qword[prmk_LCPI6_7]
prmk_LBB6_111:
        movsd qword[rcx + 8*rax], xmm0
prmk_LBB6_112:
        movapd xmm1, dqword[prmk_LCPI6_6]
        xorpd xmm1, xmm0
        maxsd xmm1, xmm0
        ucomisd xmm1, qword[prmk_LCPI6_9]
        ja prmk_LBB6_94
        addsd xmm1, qword[prmk_LCPI6_10]
        cvttsd2si edi, xmm1
        cmp r15d, 13
        je prmk_LBB6_115
        cmp r15d, 11
        jne prmk_LBB6_143
prmk_LBB6_115:
        and edi, 15
        cmp edi, 15
        je prmk_LBB6_94
        cmp r15d, 11
        jne prmk_LBB6_144
        movsd xmm0, qword[stack+8]
        mov eax, edi
        jmp prmk_LBB6_7
prmk_LBB6_118:
        mov eax, ebx
        and eax, 94
        cmp eax, 90
        je prmk_LBB6_121
        cmp ebx, 93
        je prmk_LBB6_121
        cmp ebx, 88
        jne prmk_LBB6_145
prmk_LBB6_121:
        xor eax, eax
        cmp ebx, 91
        sete al
        cmp ebx, 90
        push 3
        pop rcx
        cmovne ecx, eax
        cmp ebx, 88
        push 2
        pop rax
        cmovne eax, ecx
        lea rcx, [reg]
        movsd xmm0, qword[rcx + 8*rax]
        addsd xmm0, qword[prmk_LCPI6_8]
        movsd qword[rcx + 8*rax], xmm0
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne prmk_LBB6_122
        jnp prmk_LBB6_99
prmk_LBB6_122:
        mov byte[pc], r15b
        jmp prmk_LBB6_99
prmk_LBB6_123:
        movsd xmm0, qword[stack]
        jmp prmk_LBB6_136
prmk_LBB6_124:
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        subsd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_125:
        movlpd qword[stack+16], xmm3
        jmp prmk_LBB6_138
prmk_LBB6_126:
        movapd xmm0, dqword[prmk_LCPI6_6]
        xorpd xmm0, xmm3
        maxsd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_127:
        xorpd xmm0, xmm0
        ucomisd xmm3, xmm0
        jne prmk_LBB6_128
        jnp prmk_LBB6_94
prmk_LBB6_128:
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        jmp prmk_LBB6_129
prmk_LBB6_130:
        movapd xmm1, xmm3
        unpckhpd xmm1, xmm3
        movapd xmm0, xmm3
        maxsd xmm0, xmm1
        jmp prmk_LBB6_93
prmk_LBB6_131:
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        addsd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_132:
        xorpd xmm0, xmm0
        xor eax, eax
        ucomisd xmm0, xmm3
        seta al
        lea rcx, [prmk_LCPI6_5]
        movsd xmm0, qword[rcx + 8*rax]
        jmp prmk_LBB6_93
prmk_LBB6_133:
        xorpd xmm0, xmm0
        ucomisd xmm3, xmm0
        jne prmk_LBB6_134
        jnp prmk_LBB6_94
prmk_LBB6_134:
        movsd xmm0, qword[prmk_LCPI6_7]
prmk_LBB6_129:
        divsd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_135:
        imul eax, dword[seed], 1664525
        add eax, 1013904223
        mov dword[seed], eax
        movlpd qword[stack], xmm3
        cvtsi2sd xmm0, rax
        mulsd xmm0, qword[prmk_LCPI6_2]
prmk_LBB6_136:
        movsd xmm1, qword[stack+24]
        movsd qword[stack+32], xmm1
        movapd dqword[stack+16], xmm3
        jmp prmk_LBB6_98
prmk_LBB6_137:
        movups xmm0, dqword[stack+24]
        movaps dqword[stack+16], xmm0
        movsd xmm0, qword[stack]
        movsd qword[stack+32], xmm0
prmk_LBB6_138:
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_139:
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        jmp prmk_LBB6_142
prmk_LBB6_140:
        movlpd qword[stack], xmm3
        movsd xmm0, qword[stack+24]
        movsd qword[stack+32], xmm0
        movapd dqword[stack+16], xmm3
        mov rax, 4614256656552045848
prmk_LBB6_34:
        mov qword[stack+8], rax
        jmp prmk_LBB6_99
prmk_LBB6_141:
        movapd xmm0, xmm3
prmk_LBB6_142:
        mulsd xmm0, xmm3
        jmp prmk_LBB6_93
prmk_LBB6_143:
        xor esi, esi
        cmp r15d, 10
        jmp prmk_LBB6_77
prmk_LBB6_144:
        mov eax, edi
        jmp prmk_LBB6_24
prmk_LBB6_145:
        mov edi, r14d
        call condition
        test eax, eax
        jne prmk_LBB6_99
        jmp prmk_LBB6_122
error:
        push rbp
        mov rbp, rsp
        and dword[shift], 0
        and dword[address], 0
        and dword[pending], 0
        xor eax, eax
        or dword[hexpos], -1
        mov byte[running], al
        mov byte[typing], al
        lea rax, [prmk_L_str_2]
        mov qword[notice], rax
        pop rbp
        ret
condition:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[stack+8]
        xorpd xmm1, xmm1
        cmp edi, 12
        je prmk_LBB8_5
        cmp edi, 9
        je prmk_LBB8_4
        cmp edi, 7
        jne prmk_LBB8_6
        cmpneqsd xmm0, xmm1
        jmp prmk_LBB8_7
prmk_LBB8_4:
        ucomisd xmm0, xmm1
        setae al
        jmp prmk_LBB8_8
prmk_LBB8_5:
        ucomisd xmm1, xmm0
        seta al
        jmp prmk_LBB8_8
prmk_LBB8_6:
        cmpeqsd xmm0, xmm1
prmk_LBB8_7:
        movq rax, xmm0
        and eax, 1
prmk_LBB8_8:
        movzx eax, al
        pop rbp
        ret
branch:
        push rbp
        mov rbp, rsp
        test esi, esi
        je prmk_LBB9_4
        push 4
        pop rcx
        lea rax, [returns]
        mov rdx, rcx
prmk_LBB9_2:
        sub rdx, 1
        jb prmk_LBB9_3
        mov sil, byte[rcx + rax - 1]
        mov byte[rcx + rax], sil
        mov rcx, rdx
        jmp prmk_LBB9_2
prmk_LBB9_3:
        mov al, byte[pc]
        mov byte[returns], al
prmk_LBB9_4:
        mov byte[pc], dil
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        mov rax, qword[pixels]
        mov r9d, dword[width]
        mov edx, edx
        imul esi, r9d
        add esi, edi
        xor edi, edi
prmk_LBB10_1:
        mov r10d, esi
        mov r11, rdx
        cmp edi, ecx
        je prmk_LBB10_5
prmk_LBB10_2:
        sub r11, 1
        jb prmk_LBB10_3
        movsxd r10, r10d
        mov dword[rax + 4*r10], r8d
        inc r10d
        jmp prmk_LBB10_2
prmk_LBB10_3:
        inc edi
        add esi, r9d
        jmp prmk_LBB10_1
prmk_LBB10_5:
        pop rbp
        ret
        align 16
prmk_LCPI11_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
prmk_LCPI11_1:
        dq 0x4024000000000000
prmk_LCPI11_2:
        dq 0x3ff0000000000000
prmk_LCPI11_3:
        dq 0x416312d000000000
prmk_LCPI11_4:
        dq 0x3fe0000000000000
value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ecx, edx
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe prmk_LBB11_1
        lea r15, [rbp - 63]
        mov byte[r15 - 1], 45
        xorpd xmm0, dqword[prmk_LCPI11_0]
        jmp prmk_LBB11_3
prmk_LBB11_1:
        lea r15, [rbp - 64]
prmk_LBB11_3:
        xor ebx, ebx
        xor eax, eax
        ucomisd xmm0, xmm1
        jne prmk_LBB11_10
        jnp prmk_LBB11_4
prmk_LBB11_10:
        movsd xmm1, qword[prmk_LCPI11_1]
prmk_LBB11_11:
        ucomisd xmm0, xmm1
        jb prmk_LBB11_12
        divsd xmm0, xmm1
        inc eax
        jmp prmk_LBB11_11
prmk_LBB11_12:
        movsd xmm2, qword[prmk_LCPI11_2]
prmk_LBB11_13:
        ucomisd xmm2, xmm0
        jbe prmk_LBB11_4
        mulsd xmm0, xmm1
        dec eax
        jmp prmk_LBB11_13
prmk_LBB11_4:
        mulsd xmm0, qword[prmk_LCPI11_3]
        addsd xmm0, qword[prmk_LCPI11_4]
        cvttsd2si r9d, xmm0
        xor r8d, r8d
        cmp r9d, 100000000
        sete r8b
        mov r10d, 10000000
        cmove r9d, r10d
        add r8d, eax
        cmp r8d, 8
        mov r12d, r8d
        cmovae r12d, ebx
        push 10
        pop r11
prmk_LBB11_5:
        cmp ebx, 8
        je prmk_LBB11_6
        mov eax, r9d
        cdq
        idiv r10d
        add al, 48
        lea r14, [r15 + 1]
        mov byte[r15], al
        mov r9d, edx
        cmp r12d, ebx
        jne prmk_LBB11_18
        test r9d, r9d
        je prmk_LBB11_7
        mov byte[r15 + 1], 46
        add r15, 2
        mov r14, r15
        jmp prmk_LBB11_20
prmk_LBB11_18:
        cmp r8d, 8
        setae al
        cmp ebx, r8d
        setg dl
        test r9d, r9d
        jne prmk_LBB11_20
        or al, dl
        jne prmk_LBB11_7
prmk_LBB11_20:
        inc ebx
        mov eax, r10d
        cdq
        idiv r11d
        mov r15, r14
        mov r10d, eax
        jmp prmk_LBB11_5
prmk_LBB11_6:
        mov r14, r15
prmk_LBB11_7:
        cmp r8d, 8
        jb prmk_LBB11_27
        mov byte[r14], 69
        test r8d, r8d
        js prmk_LBB11_21
        inc r14
        jmp prmk_LBB11_22
prmk_LBB11_21:
        mov byte[r14 + 1], 45
        add r14, 2
        neg r8d
prmk_LBB11_22:
        cmp r8d, 100
        jb prmk_LBB11_24
        push 100
        pop r9
        mov eax, r8d
        xor edx, edx
        div r9d
        add al, 48
        mov byte[r14], al
        inc r14
        jmp prmk_LBB11_25
prmk_LBB11_24:
        cmp r8d, 10
        jb prmk_LBB11_26
prmk_LBB11_25:
        mov eax, r8d
        xor edx, edx
        div r11d
        xor edx, edx
        div r11d
        or dl, 48
        mov byte[r14], dl
        inc r14
prmk_LBB11_26:
        mov eax, r8d
        xor edx, edx
        div r11d
        or dl, 48
        mov byte[r14], dl
        inc r14
prmk_LBB11_27:
        mov byte[r14], 0
        lea rdx, [rbp - 64]
        call text
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        movsxd rcx, dword[width]
        movsxd rsi, r15d
        mov edx, r12d
        imul rsi, rcx
        lea rdi, [4*rdx]
        lea rsi, [rdi + 4*rsi]
        add rsi, qword[pixels]
        lea rdi, [4*rcx]
prmk_LBB12_2:
        movzx r8d, byte[r14]
        test r8, r8
        je prmk_LBB12_12
        add rdx, 6
        cmp rdx, rcx
        jg prmk_LBB12_12
        lea r8, [r8 + 8*r8]
        add r8, rax
        mov r9, rsi
        xor r10d, r10d
prmk_LBB12_5:
        cmp r10, 9
        je prmk_LBB12_1
        xor r11d, r11d
prmk_LBB12_7:
        cmp r11, 6
        je prmk_LBB12_8
        movzx r15d, byte[r8 + r10]
        bt r15d, r11d
        jae prmk_LBB12_11
        mov dword[r9 + 4*r11], ebx
prmk_LBB12_11:
        inc r11
        jmp prmk_LBB12_7
prmk_LBB12_8:
        inc r10
        add r9, rdi
        jmp prmk_LBB12_5
prmk_LBB12_1:
        inc r14
        add rsi, 24
        jmp prmk_LBB12_2
prmk_LBB12_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
code:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, edx
        sar eax, 4
        cdqe
        lea r8, [hex]
        mov r9b, byte[rax + r8]
        lea rax, [rbp - 3]
        mov byte[rax], r9b
        and edx, 15
        mov dl, byte[rdx + r8]
        mov byte[rax + 1], dl
        mov byte[rax + 2], 0
        mov rdx, rax
        call text
        add rsp, 16
        pop rbp
        ret
confirm:
        push rbp
        mov rbp, rsp
        xor edi, edi
        cmp dword[dialog], 2
        sete dil
        call transfer
        test eax, eax
        je prmk_LBB14_1
        cmp dword[dialog], 2
        lea rcx, [prmk_L_str_21]
        lea rax, [prmk_L_str_22]
        cmove rax, rcx
        and dword[dialog], 0
        jmp prmk_LBB14_3
prmk_LBB14_1:
        lea rax, [prmk_L_str]
prmk_LBB14_3:
        mov qword[notice], rax
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        and qword[notice], 0
        mov eax, edi
        cmp byte[running], 1
        jne prmk_LBB15_3
        cmp eax, 4
        jne prmk_LBB15_13
        mov byte[running], 0
        jmp prmk_LBB15_13
prmk_LBB15_3:
        cmp eax, 5
        je prmk_LBB15_5
        test eax, eax
        jne prmk_LBB15_6
prmk_LBB15_5:
        cmp eax, 1
        push 2
        pop rax
        sbb eax, 0
        mov dword[shift], eax
        jmp prmk_LBB15_13
prmk_LBB15_6:
        mov ecx, eax
        lea rdx, [normal]
        movzx edi, byte[rcx + rdx]
        mov esi, dword[address]
        mov edx, dword[pending]
        mov r8d, esi
        or r8d, edx
        je prmk_LBB15_9
        mov eax, 9200600
        bt rax, rcx
        jae prmk_LBB15_17
        and dword[shift], 0
        and dword[address], 0
        jmp prmk_LBB15_11
prmk_LBB15_9:
        mov edx, dword[shift]
        and dword[shift], 0
        mov esi, edx
        xor esi, 1
        mov r8d, eax
        and r8d, 30
        xor r8d, 28
        or r8d, esi
        jne prmk_LBB15_14
        xor ecx, ecx
        cmp eax, 28
        sete cl
        and dword[address], 0
        mov dword[program], ecx
prmk_LBB15_11:
        and dword[pending], 0
        mov byte[typing], 0
prmk_LBB15_12:
        or dword[hexpos], -1
prmk_LBB15_13:
        pop rbp
        ret
prmk_LBB15_14:
        cmp edx, 1
        jne prmk_LBB15_19
        lea rax, [fkey]
prmk_LBB15_16:
        movzx edi, byte[rax + rcx]
        jmp prmk_LBB15_23
prmk_LBB15_17:
        test esi, esi
        je prmk_LBB15_28
        pop rbp
        jmp nibble
prmk_LBB15_19:
        cmp edx, 2
        jne prmk_LBB15_21
        mov edx, 1023303713
        bt rdx, rcx
        jae prmk_LBB15_40
prmk_LBB15_21:
        lea ecx, [rax - 1]
        cmp ecx, 1
        ja prmk_LBB15_23
        cmp eax, 1
        setne al
        neg al
        or al, 1
        add byte[pc], al
        jmp prmk_LBB15_13
prmk_LBB15_23:
        mov eax, edi
        and eax, 223
        cmp eax, 64
        sete al
        cmp edi, 112
        setae cl
        or cl, al
        cmp cl, 1
        jne prmk_LBB15_25
        mov dword[pending], edi
        jmp prmk_LBB15_13
prmk_LBB15_25:
        mov eax, dword[program]
        cmp edi, 81
        jne prmk_LBB15_30
        test eax, eax
        jne prmk_LBB15_33
        push 1
        jmp prmk_LBB15_34
prmk_LBB15_28:
        and dword[pending], 0
        or edx, edi
        cmp dword[program], 0
        mov edi, edx
        je prmk_LBB15_36
prmk_LBB15_29:
        movzx eax, byte[pc]
        lea ecx, [rax + 1]
        mov byte[pc], cl
        lea rcx, [pmem]
        mov byte[rax + rcx], dil
        jmp prmk_LBB15_13
prmk_LBB15_30:
        test eax, eax
        je prmk_LBB15_36
        lea eax, [rdi - 83]
        cmp eax, 11
        ja prmk_LBB15_29
        mov ecx, 4081
        bt ecx, eax
        jae prmk_LBB15_29
prmk_LBB15_33:
        movzx eax, byte[pc]
        lea ecx, [rax + 1]
        mov byte[pc], cl
        lea rcx, [pmem]
        mov byte[rax + rcx], dil
        push 2
prmk_LBB15_34:
        pop rax
        mov dword[address], eax
        jmp prmk_LBB15_12
prmk_LBB15_36:
        cmp edi, 80
        je prmk_LBB15_42
        cmp edi, 83
        je prmk_LBB15_41
        cmp edi, 82
        jne prmk_LBB15_43
        mov byte[pc], 0
        jmp prmk_LBB15_13
prmk_LBB15_40:
        lea rax, [kkey]
        jmp prmk_LBB15_16
prmk_LBB15_41:
        pop rbp
        jmp step
prmk_LBB15_42:
        mov byte[running], 1
        jmp prmk_LBB15_13
prmk_LBB15_43:
        lea eax, [rdi - 87]
        cmp eax, 8
        jb prmk_LBB15_13
        pop rbp
        jmp execute
nibble:
        push rbp
        mov rbp, rsp
        mov eax, dword[hexpos]
        test eax, eax
        js prmk_LBB16_4
        shl eax, 4
        or eax, edi
        cmp dword[address], 1
        je prmk_LBB16_3
        movzx ecx, byte[pc]
        lea rdx, [pmem]
        mov byte[rcx + rdx], al
        lea eax, [rcx + 1]
prmk_LBB16_3:
        mov byte[pc], al
        and dword[shift], 0
        mov byte[typing], 0
        and dword[address], 0
        and dword[pending], 0
        push -1
        pop rdi
prmk_LBB16_4:
        mov dword[hexpos], edi
        pop rbp
        ret
prmk_L_str:
        db 70,105,108,101,32,101,114,114,111,114,0
prmk_L_str_1:
        db 47,80,82,77,75,46,77,75,80,0
        align 16
transfer.tags:
        db 60,145,146,133,138,62
        db 60,144,131,145,146,62
        db 60,143,144,131,140,62
        align 4
transfer.off:
        dd 0
        dd 46
        dd 172
prmk_L_str_2:
        db 69,114,114,111,114,0
prmk_L_str_3:
        db 82,85,78,0
prmk_L_str_4:
        db 80,82,71,0
prmk_L_str_5:
        db 65,85,84,79,0
prmk_L_str_6:
        db 70,0
prmk_L_str_7:
        db 75,0
prmk_L_str_8:
        db 144,32,131,144,132,32,131,0
prmk_L_str_9:
        db 62,0
prmk_L_str_10:
        db 60,0
prmk_L_str_11:
        db 144,165,163,168,225,226,224,235,0
prmk_L_str_12:
        db 145,226,165,170,0
        align 16
hex:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
prmk_L_str_13:
        db 84,90,89,88,88,0
prmk_L_str_14:
        db 143,224,174,163,224,160,172,172,160,0
prmk_L_str_15:
        db 152,160,163,32,32,138,174,164,0
prmk_L_str_16:
        db 83,75,58,0
prmk_L_str_17:
        db 145,138,58,0
prmk_L_str_18:
        db 67,116,114,108,43,76,32,76,111,97,100,32,32,32,67,116,114,108,43,83,32,83,97,118,101,0
prmk_L_str_19:
        db 76,111,97,100,0
prmk_L_str_20:
        db 83,97,118,101,0
prmk_L_str_21:
        db 83,97,118,101,100,0
prmk_L_str_22:
        db 76,111,97,100,101,100,0
        align 16
normal:
        db 0,0,0,82,80,0,96,64,81,83,7,8,9,18,16,4,5,6,19,17,1,2,3,20,14,0,10,11,12,13
        align 16
fkey:
        db 0,92,94,89,87,0,93,91,88,90,28,29,30,34,32,25,26,27,35,33,22,23,24,36,15,21,37,11,12,13
        align 16
kkey:
        db 0,192,224,144,112,0,208,176,128,160,52,53,54,0,0,49,50,0,0,0,0,0,0,0,59,84,0,0,0,0
virtual at prmk_bss
        align 8
pixels:
        rb 8
        align 4
seed:
        rb 4
        align 16
path:
        rb 4096
        align 8
notice:
        rb 8
        align 4
running:
        rb 1
        align 4
typing:
        rb 1
        align 4
shift:
        rb 4
        align 4
address:
        rb 4
        align 4
pending:
        rb 4
        align 4
hexpos:
        rb 4
        align 16
stack:
        rb 40
        align 16
reg:
        rb 120
        align 16
pmem:
        rb 256
        align 1
returns:
        rb 5
        align 4
lift:
        rb 1
        align 4
program:
        rb 4
        align 1
pc:
        rb 1
        align 4
angle:
        rb 4
        align 4
expsign:
        rb 4
        align 4
negative:
        rb 4
        align 4
power:
        rb 4
        align 4
exponent:
        rb 1
        align 4
decimal:
        rb 1
        align 4
digits:
        rb 4
        align 4
mantissa:
        rb 4
        align 4
divisor:
        rb 4
        align 4
compact:
        rb 4
        align 4
width:
        rb 4
        align 4
dialog:
        rb 4
        align 4
selected:
        rb 1
        align 4
ctrl:
        rb 4
end virtual
