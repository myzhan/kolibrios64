; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        xor eax, eax
        mov qword[rbp - 184], rax
        mov r12d, 0
        test rdi, rdi
        je obj2def_LBB0_24
        push 1
        pop rbx
        xor r12d, r12d
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
obj2def_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je obj2def_LBB0_23
        lea rsi, [rax + rdx]
obj2def_LBB0_4:
        cmp r8b, 9
        je obj2def_LBB0_6
        movzx r9d, r8b
        cmp r9d, 32
        jne obj2def_LBB0_7
obj2def_LBB0_6:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp obj2def_LBB0_4
obj2def_LBB0_7:
        test r9d, r9d
        je obj2def_LBB0_23
        xor r10d, r10d
        mov r9, rdx
obj2def_LBB0_9:
        test r8b, r8b
        je obj2def_LBB0_20
        test r10d, r10d
        je obj2def_LBB0_12
        cmp r8b, 34
        jne obj2def_LBB0_15
        jmp obj2def_LBB0_18
obj2def_LBB0_12:
        cmp r8b, 34
        je obj2def_LBB0_18
        movzx r11d, r8b
        cmp r11d, 9
        je obj2def_LBB0_20
        cmp r11d, 32
        je obj2def_LBB0_20
obj2def_LBB0_15:
        cmp r8b, 32
        jb obj2def_LBB0_420
        cmp r9, 4094
        jg obj2def_LBB0_420
        mov byte[r9 + rax], r8b
        inc r9
        jmp obj2def_LBB0_19
obj2def_LBB0_18:
        xor r8d, r8d
        test r10d, r10d
        sete r8b
        mov r10d, r8d
obj2def_LBB0_19:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp obj2def_LBB0_9
obj2def_LBB0_20:
        test r10d, r10d
        jne obj2def_LBB0_420
        cmp r9, rdx
        je obj2def_LBB0_420
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r12], rsi
        inc r12
        mov rdx, r9
        jmp obj2def_LBB0_2
obj2def_LBB0_23:
        test r12d, r12d
        js obj2def_LBB0_420
obj2def_LBB0_24:
        push 1
        pop r14
        lea rcx, [paths]
        xor eax, eax
        mov qword[rbp - 200], rax
        xor r15d, r15d
        xor ebx, ebx
obj2def_LBB0_25:
        mov edx, ebx
        cmp r15d, r12d
        jge obj2def_LBB0_44
        movsxd rax, r15d
        mov r13, qword[rcx + 8*rax]
        test r14d, r14d
        jne obj2def_LBB0_28
obj2def_LBB0_27:
        inc ebx
        mov qword[rcx + 8*rdx], r13
        jmp obj2def_LBB0_38
obj2def_LBB0_28:
        mov qword[rbp - 192], rdx
        mov rdi, r13
        lea rsi, [obj2def_L_str]
        call same
        test eax, eax
        je obj2def_LBB0_30
        xor r14d, r14d
        jmp obj2def_LBB0_37
obj2def_LBB0_30:
        mov rdi, r13
        lea rsi, [obj2def_L_str_1]
        call same
        test eax, eax
        jne obj2def_LBB0_417
        mov rdi, r13
        lea rsi, [obj2def_L_str_2]
        call same
        test eax, eax
        jne obj2def_LBB0_417
        mov rdi, r13
        lea rsi, [obj2def_L_str_3]
        call same
        test eax, eax
        jne obj2def_LBB0_417
        mov rdi, r13
        lea rsi, [obj2def_L_str_4]
        call same
        test eax, eax
        jne obj2def_LBB0_36
        mov rdi, r13
        lea rsi, [obj2def_L_str_5]
        call same
        test eax, eax
        jne obj2def_LBB0_36
        mov rdi, r13
        lea rsi, [obj2def_L_str_6]
        call same
        test eax, eax
        je obj2def_LBB0_39
obj2def_LBB0_36:
        push 1
        pop rax
        mov qword[rbp - 184], rax
obj2def_LBB0_37:
        lea rcx, [paths]
obj2def_LBB0_38:
        inc r15d
        jmp obj2def_LBB0_25
obj2def_LBB0_39:
        mov rdi, r13
        lea rsi, [obj2def_L_str_7]
        call same
        test eax, eax
        lea rcx, [paths]
        mov rdx, qword[rbp - 192]
        je obj2def_LBB0_27
        cmp qword[rbp - 200], 0
        jne obj2def_LBB0_43
        inc r15d
        cmp r15d, r12d
        jge obj2def_LBB0_43
        movsxd rax, r15d
        mov rdx, qword[rcx + 8*rax]
        mov rax, rdx
        mov qword[rbp - 200], rdx
        cmp byte[rdx], 0
        jne obj2def_LBB0_38
obj2def_LBB0_43:
        lea rdi, [obj2def_L_str_8]
        jmp obj2def_LBB0_419
obj2def_LBB0_44:
        test ebx, ebx
        je obj2def_LBB0_416
        mov qword[rbp - 192], rdx
        mov edi, 70837134
        call object_reserve
        test rax, rax
        jle obj2def_LBB0_418
        mov rcx, -4294967296
        mov qword[output], rax
        mov qword[rbp - 232], rax
        add rax, 67108864
        mov qword[primary], rax
        xor r14d, r14d
        lea rax, [rcx + 1]
        mov qword[rbp - 240], rax
        xor ebx, ebx
obj2def_LBB0_47:
        lea rax, [paths]
        mov rcx, qword[rbp - 192]
        cmp r14, rcx
        je obj2def_LBB0_415
        mov dword[rbp - 172], ebx
        mov qword[rbp - 208], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, r14
        call length
        mov r15d, eax
        lea rdx, [r14 - 1]
        mov rax, qword[rbp - 240]
        mov rcx, -4294967296
        xor r13d, r13d
obj2def_LBB0_49:
        cmp r15, r13
        je obj2def_LBB0_109
        mov rbx, r13
        mov sil, byte[rdx + r15]
        and sil, -2
        inc r13
        inc rcx
        inc rax
        dec rdx
        cmp sil, 46
        jne obj2def_LBB0_49
        cmp r15d, r13d
        je obj2def_LBB0_109
        mov rdx, r15
        sub rdx, r13
        lea r12, [rdx + 4]
        cmp r12d, 4095
        ja obj2def_LBB0_109
        mov esi, r15d
        sub esi, ecx
        cmp byte[r14 + rsi], 46
        jne obj2def_LBB0_109
        mov ecx, r15d
        sub ecx, eax
        cmp byte[r14 + rcx], 47
        je obj2def_LBB0_109
        inc rdx
        mov eax, edx
        mov qword[rbp - 56], rax
        lea rdi, [r14 + rax]
        mov qword[rbp - 88], rdi
        lea rsi, [obj2def_L_str_14]
        call matches
        mov dword[rbp - 48], eax
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 88]
        lea rsi, [obj2def_L_str_15]
        call matches
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 88]
        lea rsi, [obj2def_L_str_16]
        call matches
        test eax, eax
        je obj2def_LBB0_109
obj2def_LBB0_58:
        mov eax, r12d
        mov ecx, r15d
        sub ecx, ebx
        xor edx, edx
        lea rdi, [destination]
obj2def_LBB0_59:
        cmp rcx, rdx
        je obj2def_LBB0_61
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rdi], sil
        inc rdx
        jmp obj2def_LBB0_59
obj2def_LBB0_61:
        sub r15d, r13d
        and dword[used], 0
        lea ecx, [r15 + 2]
        add r15d, 3
        mov r12, qword[rbp - 200]
        test r12, r12
        mov rdx, qword[rbp - 56]
        mov byte[rdx + rdi], 100
        mov byte[rcx + rdi], 101
        mov byte[r15 + rdi], 102
        mov byte[rax + rdi], 0
        cmove r12, r14
        mov al, byte[r12]
        test al, al
        je obj2def_LBB0_109
        lea rcx, [r12 + 1]
        xor ebx, ebx
obj2def_LBB0_63:
        test al, al
        je obj2def_LBB0_68
        cmp al, 32
        jb obj2def_LBB0_109
        cmp al, 34
        je obj2def_LBB0_109
        movzx edx, al
        cmp edx, 127
        je obj2def_LBB0_109
        cmp al, 59
        push 1
        pop rax
        cmove ebx, eax
        mov al, byte[rcx]
        inc rcx
        jmp obj2def_LBB0_63
obj2def_LBB0_68:
        lea rdi, [obj2def_L_str_18]
        call append
        test eax, eax
        je obj2def_LBB0_109
        test ebx, ebx
        je obj2def_LBB0_71
        lea rdi, [obj2def_L_str_19]
        call append
        test eax, eax
        je obj2def_LBB0_109
obj2def_LBB0_71:
        mov rdi, r12
        call append
        test eax, eax
        je obj2def_LBB0_109
        test ebx, ebx
        lea rdi, [obj2def_L_str_20]
        lea rax, [obj2def_L_str_21]
        cmove rdi, rax
        call append
        test eax, eax
        je obj2def_LBB0_109
        cmp dword[rbp - 48], 0
        je obj2def_LBB0_82
        mov rdi, r14
        call lib_open
        test rax, rax
        js obj2def_LBB0_109
        mov r15, rax
        xor r14d, r14d
        mov ebx, dword[used]
obj2def_LBB0_76:
        mov rdi, r15
        mov esi, r14d
        lea rdx, [rbp - 304]
        call lib_name
        mov r12, rax
        test rax, rax
        js obj2def_LBB0_80
        je obj2def_LBB0_79
        lea rdi, [rbp - 304]
        push 64
        pop rsi
        call emit_name
        test eax, eax
        je obj2def_LBB0_80
obj2def_LBB0_79:
        inc r14d
        jmp obj2def_LBB0_76
obj2def_LBB0_80:
        mov rdi, r15
        call lib_close
        cmp r12, -3
        jne obj2def_LBB0_109
        mov eax, dword[used]
        cmp eax, ebx
        ja obj2def_LBB0_106
        jmp obj2def_LBB0_109
obj2def_LBB0_82:
        mov rdi, r14
        call object_load
        test rax, rax
        jle obj2def_LBB0_109
        mov rdi, rax
        and qword[refs], 0
        lea rax, [rdx - 4]
        xor r14d, r14d
        cmp rax, 67108860
        ja obj2def_LBB0_104
        mov qword[object], rdi
        mov dword[file_size], edx
        mov r12d, dword[rdi]
        xor r14d, r14d
        cmp r12d, 1179403647
        jne obj2def_LBB0_99
        cmp edx, 52
        jb obj2def_LBB0_100
        cmp byte[rdi + 5], 1
        jne obj2def_LBB0_100
        mov r13, rdi
        cmp byte[rdi + 6], 1
        jne obj2def_LBB0_101
        cmp word[r13 + 16], 1
        jne obj2def_LBB0_101
        cmp dword[r13 + 20], 1
        jne obj2def_LBB0_101
        mov r15, rdx
        mov dl, byte[r13 + 4]
        xor eax, eax
        xor ecx, ecx
        push 3
        pop rsi
        mov ebx, edx
        cmp dl, 1
        setne dl
        sete cl
        push 64
        pop r8
        mov r9d, r8d
        push 52
        pop rdi
        cmove r9d, edi
        mov dword[rbp - 56], r9d
        mov dword[elf32], ecx
        mov ecx, r8d
        push 40
        pop rdi
        cmove ecx, edi
        je obj2def_LBB0_93
        cmp r15d, 64
        jb obj2def_LBB0_101
        push 62
        pop rsi
        cmp bl, 2
        jne obj2def_LBB0_101
obj2def_LBB0_93:
        movzx edi, word[r13 + 18]
        cmp esi, edi
        jne obj2def_LBB0_101
        mov edi, dword[rbp - 56]
        mov esi, edi
        mov qword[rbp - 88], rsi
        movzx esi, word[r13 + rsi - 12]
        cmp edi, esi
        jne obj2def_LBB0_101
        mov rsi, qword[rbp - 88]
        cmp word[r13 + rsi - 8], 0
        jne obj2def_LBB0_101
        mov rsi, qword[rbp - 88]
        movzx esi, word[r13 + rsi - 6]
        cmp ecx, esi
        jne obj2def_LBB0_101
        xor esi, esi
        mov rdi, qword[rbp - 88]
        movzx edi, word[r13 + rdi - 4]
        mov dword[rbp - 48], edi
        mov dword[sections], edi
        cmp bl, 1
        setne sil
        lea rsi, [8*rsi + 32]
        jne obj2def_LBB0_162
        mov edi, dword[r13 + rsi]
        jmp obj2def_LBB0_163
obj2def_LBB0_99:
        cmp edx, 20
        jae obj2def_LBB0_113
obj2def_LBB0_100:
        mov r13, rdi
obj2def_LBB0_101:
        mov rdi, qword[refs]
        test rdi, rdi
        je obj2def_LBB0_103
        call object_free
obj2def_LBB0_103:
        mov rdi, r13
obj2def_LBB0_104:
        call object_free
        test r14d, r14d
        je obj2def_LBB0_109
        mov eax, dword[used]
obj2def_LBB0_106:
        mov rsi, qword[output]
        mov edx, eax
        lea rdi, [destination]
        call save_output
        test rax, rax
        js obj2def_LBB0_109
        cmp dword[rbp - 184], 0
        je obj2def_LBB0_112
        lea rdi, [obj2def_L_str_17]
        call print
        lea rdi, [destination]
        call print
        mov ebx, dword[rbp - 172]
        mov r14, qword[rbp - 208]
        jmp obj2def_LBB0_110
obj2def_LBB0_109:
        lea rdi, [obj2def_L_str_10]
        call print
        lea rax, [paths]
        mov r14, qword[rbp - 208]
        mov rdi, qword[rax + 8*r14]
        call print
        push 1
        pop rbx
obj2def_LBB0_110:
        lea rdi, [obj2def_L_str_11]
        call print
obj2def_LBB0_111:
        inc r14
        jmp obj2def_LBB0_47
obj2def_LBB0_112:
        mov ebx, dword[rbp - 172]
        mov r14, qword[rbp - 208]
        jmp obj2def_LBB0_111
obj2def_LBB0_113:
        cmp r12d, -65536
        jne obj2def_LBB0_119
        mov r13, rdi
        cmp edx, 56
        jb obj2def_LBB0_101
        cmp word[r13 + 4], 2
        jne obj2def_LBB0_101
        mov rbx, rdx
        xor eax, eax
        lea rsi, [coff_table.uuid]
        mov rdi, r13
obj2def_LBB0_117:
        cmp rax, 16
        je obj2def_LBB0_157
        mov cl, byte[rdi + rax + 12]
        lea rdx, [rax + 1]
        cmp cl, byte[rax + rsi]
        mov rax, rdx
        je obj2def_LBB0_117
        jmp obj2def_LBB0_101
obj2def_LBB0_119:
        mov r13, rdi
        cmp word[rdi + 16], 0
        jne obj2def_LBB0_101
        mov rbx, rdx
        mov eax, r12d
        shr eax, 16
        mov dword[rbp - 56], eax
        mov dword[coff_stride], 18
        push 8
        pop rax
        push 12
        pop rdx
        push 18
        pop rcx
        mov dword[rbp - 72], ecx
        push 20
        pop rcx
        mov esi, r12d
        mov word[rbp - 88], r12w
obj2def_LBB0_121:
        mov esi, dword[rbp - 56]
        mov dword[sections], esi
        mov rsi, r13
        mov eax, dword[r13 + rax]
        mov qword[rbp - 48], rax
        mov eax, dword[r13 + rdx]
        mov qword[rbp - 136], rax
        mov dword[count], eax
        cmp word[rbp - 88], -31132
        je obj2def_LBB0_123
        movzx eax, word[rbp - 88]
        cmp eax, 332
        jne obj2def_LBB0_101
obj2def_LBB0_123:
        cmp dword[rbp - 56], 0
        je obj2def_LBB0_101
        mov eax, ebx
        sub eax, ecx
        xor r14d, r14d
        xor edx, edx
        push 40
        pop rsi
        div esi
        cmp dword[rbp - 56], eax
        ja obj2def_LBB0_101
        mov eax, ecx
        add rax, r13
        mov qword[section_headers], rax
        imul eax, dword[rbp - 56], 40
        add eax, ecx
        mov dword[coff_head], eax
        cmp dword[rbp - 48], eax
        jb obj2def_LBB0_101
        xor r14d, r14d
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 72]
        cmp dword[rbp - 136], eax
        ja obj2def_LBB0_101
        cmp dword[rbp - 48], ebx
        ja obj2def_LBB0_101
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 136]
        mov qword[rbp - 112], rax
        imul rcx, rax
        mov qword[rbp - 96], rcx
        lea eax, [rcx + 4]
        mov rcx, rbx
        sub rcx, qword[rbp - 48]
        cmp rcx, rax
        jb obj2def_LBB0_101
        mov rcx, r13
        add rcx, qword[rbp - 48]
        mov qword[symbols], rcx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 128], rcx
        mov eax, dword[rax + rcx]
        mov qword[rbp - 104], rax
        cmp rax, 4
        jb obj2def_LBB0_101
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        cmp eax, ebx
        ja obj2def_LBB0_101
        mov rcx, rbx
        sub rcx, rax
        cmp rcx, qword[rbp - 104]
        jb obj2def_LBB0_101
        mov rax, qword[rbp - 128]
        add qword[rbp - 96], rax
        cmp dword[rbp - 104], 4
        je obj2def_LBB0_134
        mov rax, qword[rbp - 104]
        dec eax
        mov rcx, qword[rbp - 96]
        cmp byte[rcx + rax], 0
        jne obj2def_LBB0_101
obj2def_LBB0_134:
        mov rax, qword[primary]
        mov qword[rbp - 80], rax
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 120], rax
obj2def_LBB0_135:
        mov rax, qword[rbp - 136]
        sub eax, r15d
        jbe obj2def_LBB0_171
        mov edx, r15d
        imul edx, dword[rbp - 72]
        add rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 112]
        mov qword[rbp - 64], rdx
        movzx ecx, byte[rcx + rdx - 1]
        cmp r12d, -65536
        jne obj2def_LBB0_145
        xor r14d, r14d
        cmp eax, ecx
        jbe obj2def_LBB0_101
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 12]
        cmp eax, dword[rbp - 56]
        jbe obj2def_LBB0_140
        cmp eax, -2
        jb obj2def_LBB0_101
obj2def_LBB0_140:
        cmp ecx, 1
        jne obj2def_LBB0_147
        mov rdx, qword[rbp - 64]
        cmp byte[rdx + 18], 3
        jne obj2def_LBB0_147
        mov rdx, qword[rbp - 64]
        cmp byte[rdx + 34], 5
        jne obj2def_LBB0_147
        mov rsi, qword[rbp - 64]
        movzx edx, word[rsi + 32]
        movzx esi, word[rsi + 36]
        shl esi, 16
        lea edi, [rsi + rdx]
        dec edi
        cmp edi, dword[rbp - 56]
        jae obj2def_LBB0_101
        or esi, edx
        cmp esi, eax
        jne obj2def_LBB0_147
        jmp obj2def_LBB0_101
obj2def_LBB0_145:
        cmp eax, ecx
        jbe obj2def_LBB0_364
        mov rax, qword[rbp - 64]
        movzx eax, word[rax + 12]
obj2def_LBB0_147:
        inc ecx
        mov dl, 1
obj2def_LBB0_148:
        mov esi, r15d
        mov rdi, qword[rbp - 80]
        mov byte[rdi + rsi], dl
        inc r15d
        xor edx, edx
        dec ecx
        jne obj2def_LBB0_148
        mov rdi, qword[rbp - 64]
        cmp dword[rdi], 0
        push 8
        pop rsi
        jne obj2def_LBB0_154
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + 4]
        xor r14d, r14d
        cmp rcx, 4
        jb obj2def_LBB0_101
        cmp ecx, dword[rbp - 104]
        jae obj2def_LBB0_101
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], 0
        je obj2def_LBB0_101
        mov rdx, qword[rbp - 96]
        lea rdi, [rdx + rcx]
        mov rdx, qword[rbp - 104]
        mov esi, edx
        sub esi, ecx
obj2def_LBB0_154:
        test eax, eax
        je obj2def_LBB0_135
        call is_table
        test eax, eax
        je obj2def_LBB0_135
        xor r14d, r14d
        cmp qword[rbp - 120], 0
        mov rax, qword[rbp - 64]
        mov qword[rbp - 120], rax
        je obj2def_LBB0_135
        jmp obj2def_LBB0_101
obj2def_LBB0_157:
        cmp dword[rdi + 28], 0
        jne obj2def_LBB0_101
        cmp dword[r13 + 32], 0
        jne obj2def_LBB0_101
        cmp dword[r13 + 36], 0
        jne obj2def_LBB0_101
        cmp dword[r13 + 40], 0
        jne obj2def_LBB0_101
        mov rax, r13
        movzx ecx, word[r13 + 6]
        mov word[rbp - 88], cx
        mov dword[coff_stride], 20
        mov eax, dword[r13 + 44]
        mov dword[rbp - 56], eax
        push 48
        pop rax
        push 52
        pop rdx
        push 20
        pop rcx
        mov dword[rbp - 72], ecx
        push 56
        pop rcx
        jmp obj2def_LBB0_121
obj2def_LBB0_162:
        mov rdi, qword[r13 + rsi]
obj2def_LBB0_163:
        cmp word[rbp - 48], -257
        ja obj2def_LBB0_101
        cmp rdi, qword[rbp - 88]
        jb obj2def_LBB0_101
        mov al, dl
        lea edx, [4*rax + 4]
        mov qword[rbp - 136], rdx
        dec edx
        mov qword[rbp - 80], rdx
        test edi, edx
        jne obj2def_LBB0_101
        mov rsi, r15
        sub rsi, rdi
        jb obj2def_LBB0_101
        mov edx, ecx
        cmp rsi, rdx
        jb obj2def_LBB0_101
        mov r8, r13
        lea rdx, [rdi + r13]
        mov qword[section_headers], rdx
        cmp dword[r13 + rdi + 4], 0
        jne obj2def_LBB0_101
        push 32
        pop r8
        cmp bl, 1
        push 20
        pop rdi
        cmove r8, rdi
        mov qword[rbp - 64], r8
        jne obj2def_LBB0_214
        mov rdi, qword[rbp - 64]
        mov edi, dword[rdx + rdi]
        jmp obj2def_LBB0_215
obj2def_LBB0_171:
        xor r14d, r14d
        cmp qword[rbp - 120], 0
        je obj2def_LBB0_101
        cmp r12d, -65536
        jne obj2def_LBB0_263
        lea edi, [rbx + 7]
        shr edi, 3
        call object_reserve
        mov qword[rbp - 56], rax
        test rax, rax
        jle obj2def_LBB0_101
        mov ebx, dword[coff_stride]
        mov r15d, dword[count]
        mov edx, dword[coff_head]
        mov rdi, qword[rbp - 56]
        xor esi, esi
        mov dword[rbp - 136], edx
        call claim
        test eax, eax
        je obj2def_LBB0_213
        imul r15d, ebx
        add r15d, dword[rbp - 104]
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        call claim
        test eax, eax
        je obj2def_LBB0_213
        mov eax, dword[sections]
        mov qword[rbp - 128], rax
        mov rax, qword[section_headers]
        mov qword[rbp - 72], rax
        mov rax, qword[object]
        mov qword[rbp - 64], rax
        mov eax, dword[file_size]
        mov dword[rbp - 104], eax
        mov eax, dword[count]
        mov dword[rbp - 96], eax
        mov rax, qword[primary]
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 80], rax
obj2def_LBB0_177:
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 128]
        je obj2def_LBB0_262
        imul ecx, dword[rbp - 80], 40
        mov rax, qword[rbp - 72]
        mov r15d, dword[rax + rcx + 36]
        mov edx, dword[rax + rcx + 16]
        mov qword[rbp - 48], rdx
        mov rbx, rcx
        mov esi, dword[rax + rcx + 20]
        test esi, esi
        jne obj2def_LBB0_181
        cmp dword[rbp - 48], 0
        je obj2def_LBB0_181
        mov eax, r15d
        and eax, 128
        je obj2def_LBB0_213
obj2def_LBB0_181:
        test esi, esi
        je obj2def_LBB0_183
        mov rdi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        call claim
        test eax, eax
        je obj2def_LBB0_213
obj2def_LBB0_183:
        mov rdx, rbx
        add rdx, qword[rbp - 72]
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 104]
        mov qword[rbp - 152], rdx
        mov ecx, dword[rbp - 136]
        lea r8, [rbp - 304]
        lea r9, [rbp - 160]
        call relocation_table
        test eax, eax
        je obj2def_LBB0_213
        mov eax, r15d
        shr eax, 24
        and eax, 1
        mov r15d, dword[rbp - 304]
        imul esi, eax, -10
        add esi, r15d
        mov ebx, dword[rbp - 160]
        add eax, ebx
        imul edx, eax, 10
        mov rdi, qword[rbp - 56]
        call claim
        test eax, eax
        je obj2def_LBB0_213
        add r15, qword[rbp - 64]
        imul rax, rbx, 10
        xor ecx, ecx
obj2def_LBB0_186:
        cmp rax, rcx
        je obj2def_LBB0_211
        mov edi, ecx
        and edi, -2
        movzx esi, word[r15 + rdi + 8]
        test esi, esi
        je obj2def_LBB0_210
        mov edx, dword[r15 + rdi + 4]
        cmp word[rbp - 88], 332
        je obj2def_LBB0_192
        cmp si, 15
        jne obj2def_LBB0_192
        test rcx, rcx
        je obj2def_LBB0_213
        cmp word[r15 + rdi - 2], 14
        je obj2def_LBB0_210
        jmp obj2def_LBB0_213
obj2def_LBB0_192:
        cmp word[rbp - 88], 332
        jne obj2def_LBB0_198
        cmp esi, 20
        ja obj2def_LBB0_213
        mov r8d, 591366
        bt r8d, esi
        jb obj2def_LBB0_201
        mov r8d, 1185984
        bt r8d, esi
        jae obj2def_LBB0_203
        push 4
        jmp obj2def_LBB0_197
obj2def_LBB0_198:
        cmp si, 16
        ja obj2def_LBB0_213
        push 8
        pop r8
        cmp esi, 1
        je obj2def_LBB0_204
        cmp esi, 10
        jne obj2def_LBB0_202
obj2def_LBB0_201:
        push 2
obj2def_LBB0_197:
        pop r8
        jmp obj2def_LBB0_204
obj2def_LBB0_202:
        xor r8d, r8d
        cmp esi, 12
        setne r8b
        lea r8, [r8 + 2*r8]
        inc r8
        jmp obj2def_LBB0_204
obj2def_LBB0_203:
        mov r8d, 303104
        bt r8d, esi
        push 1
        pop r8
        jae obj2def_LBB0_213
obj2def_LBB0_204:
        mov edi, dword[r15 + rdi]
        add rdi, r8
        cmp rdi, qword[rbp - 48]
        ja obj2def_LBB0_213
        cmp word[rbp - 88], 332
        jne obj2def_LBB0_208
        cmp si, 20
        jne obj2def_LBB0_208
        cmp edx, -1
        je obj2def_LBB0_210
obj2def_LBB0_208:
        cmp edx, dword[rbp - 96]
        jae obj2def_LBB0_213
        mov rsi, qword[rbp - 112]
        cmp byte[rsi + rdx], 0
        je obj2def_LBB0_213
obj2def_LBB0_210:
        add rcx, 10
        jmp obj2def_LBB0_186
obj2def_LBB0_211:
        mov rax, qword[rbp - 152]
        mov esi, dword[rax + 28]
        movzx eax, word[rax + 34]
        imul edx, eax, 6
        mov rdi, qword[rbp - 56]
        call claim
        test eax, eax
        je obj2def_LBB0_213
        inc qword[rbp - 80]
        jmp obj2def_LBB0_177
obj2def_LBB0_213:
        mov rdi, qword[rbp - 56]
        call object_free
        jmp obj2def_LBB0_101
obj2def_LBB0_214:
        mov rdi, qword[rbp - 64]
        mov rdi, qword[rdx + rdi]
obj2def_LBB0_215:
        cmp dword[rbp - 48], 0
        je obj2def_LBB0_218
        test rdi, rdi
        jne obj2def_LBB0_101
        cmp word[rbp - 48], 1
        jne obj2def_LBB0_221
        jmp obj2def_LBB0_101
obj2def_LBB0_218:
        cmp bl, 1
        mov r8d, 1048576
        mov r9d, 1677721
        cmove r8, r9
        cmp rdi, 65280
        jb obj2def_LBB0_101
        cmp rdi, r8
        ja obj2def_LBB0_101
        mov dword[sections], edi
        mov dword[rbp - 48], edi
obj2def_LBB0_221:
        imul ecx, dword[rbp - 48]
        cmp rsi, rcx
        jb obj2def_LBB0_101
        xor esi, esi
        cmp bl, 1
        setne sil
        mov rcx, qword[rbp - 88]
        movzx ecx, word[r13 + rcx - 2]
        shl esi, 4
        mov qword[rbp - 128], rsi
        mov edx, dword[rdx + rsi + 24]
        mov dword[rbp - 96], edx
        cmp ecx, 65535
        je obj2def_LBB0_225
        cmp cx, -257
        ja obj2def_LBB0_101
        cmp dword[rbp - 96], 0
        mov dword[rbp - 96], ecx
        je obj2def_LBB0_226
        jmp obj2def_LBB0_101
obj2def_LBB0_225:
        cmp dword[rbp - 96], 65280
        jb obj2def_LBB0_101
obj2def_LBB0_226:
        mov ecx, dword[rbp - 96]
        cmp ecx, dword[rbp - 48]
        jae obj2def_LBB0_101
        lea ecx, [8*rax + 16]
        add qword[rbp - 128], 24
        xor edx, edx
        cmp bl, 1
        setne dl
        lea rax, [8*rdx + 16]
        mov qword[rbp - 112], rax
        push 56
        pop rsi
        push 36
        pop rax
        cmove rsi, rax
        mov qword[rbp - 152], rsi
        shl edx, 4
        add rdx, 28
        mov qword[rbp - 144], rdx
        mov dword[rbp - 212], ecx
        mov eax, ecx
        mov qword[rbp - 168], rax
        xor eax, eax
        mov qword[rbp - 104], rax
        push 1
        pop rax
        mov dword[rbp - 72], eax
        xor eax, eax
        mov qword[rbp - 120], rax
obj2def_LBB0_228:
        mov eax, dword[rbp - 72]
        cmp dword[rbp - 48], eax
        je obj2def_LBB0_259
        mov edi, dword[rbp - 72]
        call elf_section
        mov edi, dword[rax + 4]
        cmp edi, 8
        je obj2def_LBB0_258
        cmp bl, 1
        jne obj2def_LBB0_232
        mov rcx, qword[rbp - 112]
        mov ecx, dword[rax + rcx]
        mov rdx, rax
        add rdx, 20
        mov esi, dword[rax + 20]
        jmp obj2def_LBB0_233
obj2def_LBB0_232:
        mov rcx, qword[rbp - 112]
        mov rcx, qword[rax + rcx]
        mov rdx, rax
        add rdx, 32
        mov rsi, qword[rax + 32]
obj2def_LBB0_233:
        xor r14d, r14d
        mov r8, r15
        sub r8, rcx
        jb obj2def_LBB0_101
        cmp r8, rsi
        jb obj2def_LBB0_101
        cmp edi, 18
        je obj2def_LBB0_242
        cmp edi, 2
        jne obj2def_LBB0_258
        cmp dword[rbp - 104], 0
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_245
        mov rdx, qword[rbp - 152]
        cmp dword[rax + rdx], 16
        jne obj2def_LBB0_101
        and ecx, dword[rbp - 80]
        jne obj2def_LBB0_101
        mov eax, esi
        jmp obj2def_LBB0_248
obj2def_LBB0_242:
        cmp qword[rbp - 120], 0
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_249
        mov edx, dword[rax + 8]
        jmp obj2def_LBB0_250
obj2def_LBB0_245:
        mov rcx, qword[rbp - 168]
        mov rsi, qword[rbp - 152]
        cmp qword[rax + rsi], rcx
        jne obj2def_LBB0_101
        mov rcx, qword[rbp - 80]
        mov rsi, qword[rbp - 112]
        test dword[rax + rsi], ecx
        jne obj2def_LBB0_101
        mov rax, qword[rdx]
obj2def_LBB0_248:
        xor r14d, r14d
        xor edx, edx
        div qword[rbp - 168]
        mov eax, dword[rbp - 72]
        mov qword[rbp - 104], rax
        test rdx, rdx
        je obj2def_LBB0_258
        jmp obj2def_LBB0_101
obj2def_LBB0_249:
        mov rdx, qword[rax + 8]
obj2def_LBB0_250:
        test rdx, rdx
        jne obj2def_LBB0_101
        mov rdx, qword[rbp - 144]
        cmp dword[rax + rdx], 0
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_255
        mov rdx, qword[rbp - 152]
        cmp dword[rax + rdx], 4
        jne obj2def_LBB0_101
        mov ecx, ecx
        jmp obj2def_LBB0_257
obj2def_LBB0_255:
        mov rcx, qword[rbp - 152]
        cmp qword[rax + rcx], 4
        jne obj2def_LBB0_101
        mov rcx, qword[rbp - 112]
        mov rcx, qword[rax + rcx]
obj2def_LBB0_257:
        mov qword[rbp - 120], rax
        test cl, 3
        jne obj2def_LBB0_101
obj2def_LBB0_258:
        inc dword[rbp - 72]
        jmp obj2def_LBB0_228
obj2def_LBB0_259:
        cmp dword[rbp - 96], 0
        je obj2def_LBB0_274
        mov edi, dword[rbp - 96]
        call elf_section
        cmp bl, 1
        jne obj2def_LBB0_280
        mov rcx, qword[rbp - 112]
        mov ecx, dword[rax + rcx]
        mov edx, dword[rax + 20]
        jmp obj2def_LBB0_281
obj2def_LBB0_262:
        mov rdi, qword[rbp - 56]
        call object_free
obj2def_LBB0_263:
        mov rdi, qword[rbp - 120]
        call coff_section
        test rax, rax
        je obj2def_LBB0_101
        mov r15, rax
        mov rax, qword[rbp - 120]
        mov eax, dword[rax + 8]
        mov ebx, dword[r15 + 16]
        mov qword[rbp - 56], rax
        cmp ebx, eax
        jbe obj2def_LBB0_101
        mov rdi, qword[object]
        mov esi, dword[file_size]
        mov ecx, dword[coff_head]
        mov qword[rbp - 48], rdi
        mov rdx, r15
        lea r8, [rbp - 304]
        lea r9, [rbp - 160]
        call relocation_table
        test eax, eax
        je obj2def_LBB0_101
        mov eax, dword[r15 + 20]
        mov rcx, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        add rdi, rcx
        add rdi, rax
        sub ebx, ecx
        xor eax, eax
        cmp word[rbp - 88], 332
        setne al
        lea edx, [4*rax + 4]
        mov esi, ebx
        call begin_table
        test eax, eax
        je obj2def_LBB0_101
        mov eax, dword[rbp - 160]
        mov ebx, dword[rbp - 304]
        imul r14, rax, 10
        xor r15d, r15d
obj2def_LBB0_268:
        cmp r14, r15
        je obj2def_LBB0_365
        mov rax, qword[object]
        lea rcx, [rax + rbx]
        mov edx, r15d
        and edx, -2
        lea rdi, [rcx + rdx]
        mov esi, dword[rdx + rcx + 4]
        cmp esi, dword[count]
        jae obj2def_LBB0_272
        mov r8, qword[primary]
        cmp byte[r8 + rsi], 0
        je obj2def_LBB0_272
        movzx esi, word[rdi + 8]
        xor r8d, r8d
        cmp dword[width], 4
        sete r8b
        lea r8d, [r8 + 4*r8]
        inc r8d
        cmp r8d, esi
        sete r8b
        jmp obj2def_LBB0_273
obj2def_LBB0_272:
        xor r8d, r8d
obj2def_LBB0_273:
        mov esi, dword[rdx + rcx]
        sub edi, eax
        movzx ecx, r8b
        mov rdx, qword[rbp - 56]
        call reference
        add r15, 10
        jmp obj2def_LBB0_268
obj2def_LBB0_274:
        cmp dword[rbp - 104], 0
        je obj2def_LBB0_364
obj2def_LBB0_275:
        mov rdi, qword[rbp - 104]
        call elf_section
        mov rcx, rax
        mov rax, qword[rbp - 128]
        mov r15, rcx
        mov edi, dword[rcx + rax]
        call elf_section
        xor r14d, r14d
        test rax, rax
        je obj2def_LBB0_101
        cmp dword[rax + 4], 3
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_286
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rax + rcx]
        mov qword[rbp - 80], rcx
        test rcx, rcx
        je obj2def_LBB0_101
        mov ecx, dword[rax + 16]
        push 16
        jmp obj2def_LBB0_288
obj2def_LBB0_280:
        mov rcx, qword[rbp - 112]
        mov rcx, qword[rax + rcx]
        mov rdx, qword[rax + 32]
obj2def_LBB0_281:
        xor r14d, r14d
        cmp dword[rax + 4], 3
        jne obj2def_LBB0_101
        test rdx, rdx
        je obj2def_LBB0_101
        cmp byte[r13 + rcx], 0
        jne obj2def_LBB0_101
        add rcx, r13
        cmp byte[rcx + rdx - 1], 0
        jne obj2def_LBB0_101
        cmp dword[rbp - 104], 0
        jne obj2def_LBB0_275
        jmp obj2def_LBB0_101
obj2def_LBB0_286:
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rax + rcx]
        mov rdx, rcx
        mov qword[rbp - 80], rcx
        test rcx, rcx
        je obj2def_LBB0_101
        mov rcx, qword[rax + 24]
        push 24
obj2def_LBB0_288:
        pop rax
        mov qword[rbp - 72], rax
        cmp byte[r13 + rcx], 0
        jne obj2def_LBB0_101
        add rcx, r13
        mov rax, qword[rbp - 80]
        dec eax
        mov qword[rbp - 96], rcx
        cmp byte[rcx + rax], 0
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_293
        mov rax, qword[rbp - 72]
        mov rdx, r15
        mov ecx, dword[r15 + rax]
        mov eax, dword[r15 + 20]
        jmp obj2def_LBB0_294
obj2def_LBB0_293:
        mov rax, qword[rbp - 72]
        mov rdx, r15
        mov rcx, qword[r15 + rax]
        mov rax, qword[r15 + 32]
obj2def_LBB0_294:
        add rcx, r13
        mov qword[rbp - 152], rcx
        mov qword[symbols], rcx
        xor r14d, r14d
        xor edx, edx
        div qword[rbp - 168]
        mov dword[count], eax
        test eax, eax
        je obj2def_LBB0_101
        mov rcx, qword[rbp - 144]
        cmp dword[r15 + rcx], eax
        ja obj2def_LBB0_101
        and qword[section_indices], 0
        cmp qword[rbp - 120], 0
        je obj2def_LBB0_301
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 128]
        mov rsi, qword[rbp - 120]
        cmp dword[rsi + rdx], ecx
        jne obj2def_LBB0_101
        cmp bl, 1
        jne obj2def_LBB0_302
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 120]
        mov ecx, dword[rdx + rcx]
        lea rdx, [4*rax]
        mov rsi, 17179869180
        and rdx, rsi
        cmp rdx, rcx
        jne obj2def_LBB0_101
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 120]
        mov ecx, dword[rdx + rcx]
        jmp obj2def_LBB0_304
obj2def_LBB0_301:
        xor ecx, ecx
        mov qword[rbp - 128], rcx
        jmp obj2def_LBB0_305
obj2def_LBB0_302:
        lea rcx, [4*rax]
        mov rdx, 17179869180
        and rcx, rdx
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rbp - 120]
        cmp qword[rsi + rdx], rcx
        jne obj2def_LBB0_101
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 120]
        mov rcx, qword[rdx + rcx]
obj2def_LBB0_304:
        mov rdx, rcx
        add rdx, r13
        mov rcx, rdx
        mov qword[rbp - 128], rdx
        mov qword[section_indices], rdx
obj2def_LBB0_305:
        xor ecx, ecx
        cmp bl, 1
        sete cl
        lea rcx, [8*rcx + 6]
        mov qword[rbp - 224], rcx
        mov eax, eax
        shl rax, 2
        mov qword[rbp - 168], rax
        xor eax, eax
        mov qword[rbp - 112], rax
        mov dword[rbp - 120], 0
        xor eax, eax
        mov qword[rbp - 64], rax
        mov dword[rbp - 156], 0
        xor eax, eax
        mov qword[rbp - 144], rax
obj2def_LBB0_306:
        mov rax, qword[rbp - 64]
        cmp qword[rbp - 168], rax
        je obj2def_LBB0_324
        xor r14d, r14d
        mov ecx, 0
        cmp qword[rbp - 128], 0
        je obj2def_LBB0_309
        mov rax, qword[rbp - 64]
        and eax, -4
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rcx + rax]
obj2def_LBB0_309:
        mov r15d, dword[rbp - 112]
        mov rax, qword[rbp - 152]
        mov eax, dword[rax + r15]
        cmp dword[rbp - 80], eax
        jbe obj2def_LBB0_101
        add r15, qword[rbp - 152]
        mov rdx, qword[rbp - 224]
        movzx edx, word[rdx + r15]
        cmp qword[rbp - 64], 0
        jne obj2def_LBB0_312
        test dx, dx
        jne obj2def_LBB0_101
obj2def_LBB0_312:
        cmp edx, 65535
        je obj2def_LBB0_318
        test ecx, ecx
        jne obj2def_LBB0_101
        lea ecx, [rdx - 65523]
        cmp ecx, -3
        ja obj2def_LBB0_320
        cmp dx, -256
        setae sil
        cmp dword[rbp - 48], edx
        setbe cl
        or cl, sil
        jne obj2def_LBB0_317
        test dx, dx
        jne obj2def_LBB0_320
obj2def_LBB0_317:
        test cl, cl
        je obj2def_LBB0_323
        jmp obj2def_LBB0_101
obj2def_LBB0_318:
        cmp ecx, 65280
        jb obj2def_LBB0_101
        cmp ecx, dword[rbp - 48]
        jae obj2def_LBB0_101
obj2def_LBB0_320:
        mov rdi, rax
        add rdi, qword[rbp - 96]
        mov rcx, qword[rbp - 80]
        mov esi, ecx
        sub esi, eax
        call is_table
        test eax, eax
        je obj2def_LBB0_323
        mov edi, dword[rbp - 120]
        call elf_symbol_section
        mov dword[rbp - 156], eax
        cmp qword[rbp - 144], 0
        jne obj2def_LBB0_101
        mov qword[rbp - 144], r15
        cmp dword[rbp - 156], 0
        je obj2def_LBB0_101
obj2def_LBB0_323:
        add qword[rbp - 64], 4
        inc dword[rbp - 120]
        mov rax, qword[rbp - 112]
        add eax, dword[rbp - 212]
        mov qword[rbp - 112], rax
        jmp obj2def_LBB0_306
obj2def_LBB0_324:
        cmp qword[rbp - 144], 0
        je obj2def_LBB0_364
        mov edi, dword[rbp - 156]
        call elf_section
        test rax, rax
        je obj2def_LBB0_364
        cmp dword[rax + 4], 1
        jne obj2def_LBB0_364
        xor ecx, ecx
        cmp bl, 1
        setne cl
        lea rcx, [4*rcx + 4]
        jne obj2def_LBB0_330
        mov rdx, qword[rbp - 144]
        mov edx, dword[rdx + rcx]
        mov ecx, dword[rax + 20]
        mov qword[rbp - 80], rdx
        cmp edx, ecx
        jae obj2def_LBB0_364
        mov rdx, qword[rbp - 80]
        sub rcx, rdx
        mov rsi, qword[rbp - 144]
        mov esi, dword[rsi + 8]
        jmp obj2def_LBB0_332
obj2def_LBB0_330:
        mov rdx, qword[rbp - 144]
        mov rsi, qword[rdx + rcx]
        mov rcx, qword[rax + 32]
        mov rdx, rsi
        mov qword[rbp - 80], rsi
        sub rcx, rsi
        jbe obj2def_LBB0_364
        mov edx, dword[rbp - 80]
        mov rsi, qword[rbp - 144]
        mov rsi, qword[rsi + 16]
obj2def_LBB0_332:
        mov edi, ecx
        cmp rsi, rdi
        ja obj2def_LBB0_364
        test rsi, rsi
        cmove esi, ecx
        cmp bl, 1
        jne obj2def_LBB0_335
        mov rcx, qword[rbp - 72]
        mov eax, dword[rax + rcx]
        jmp obj2def_LBB0_336
obj2def_LBB0_335:
        mov rcx, qword[rbp - 72]
        mov rax, qword[rax + rcx]
obj2def_LBB0_336:
        add rax, rdx
        mov rdi, r13
        add rdi, rax
        mov rdx, qword[rbp - 136]
        call begin_table
        test eax, eax
        je obj2def_LBB0_364
        push 1
        pop rax
        mov dword[rbp - 72], eax
obj2def_LBB0_338:
        mov eax, dword[rbp - 72]
        cmp eax, dword[sections]
        jae obj2def_LBB0_365
        mov edi, dword[rbp - 72]
        call elf_section
        mov ecx, dword[elf32]
        xor esi, esi
        test ecx, ecx
        sete sil
        shl esi, 4
        mov edx, dword[rbp - 156]
        mov qword[rbp - 48], rax
        cmp dword[rsi + rax + 28], edx
        jne obj2def_LBB0_363
        mov rax, qword[rbp - 48]
        mov esi, dword[rax + 4]
        cmp esi, 9
        je obj2def_LBB0_342
        cmp esi, 4
        jne obj2def_LBB0_363
obj2def_LBB0_342:
        test ecx, ecx
        jne obj2def_LBB0_344
        cmp esi, 9
        je obj2def_LBB0_364
obj2def_LBB0_344:
        xor eax, eax
        cmp esi, 9
        setne al
        xor edx, edx
        test ecx, ecx
        lea edi, [4*rax + 8]
        push 24
        pop rax
        cmovne eax, edi
        mov dword[rbp - 136], eax
        sete dl
        shl edx, 4
        mov rax, qword[rbp - 104]
        mov r8, qword[rbp - 48]
        cmp dword[rdx + r8 + 24], eax
        jne obj2def_LBB0_364
        push 36
        pop rax
        test ecx, ecx
        push 56
        pop rdx
        cmove rax, rdx
        je obj2def_LBB0_350
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax], edi
        jne obj2def_LBB0_364
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 20]
        xor r14d, r14d
        xor edx, edx
        div edi
        test edx, edx
        jne obj2def_LBB0_101
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 16]
        cmp eax, dword[rbp - 56]
        jb obj2def_LBB0_101
        mov rbx, rax
        jmp obj2def_LBB0_353
obj2def_LBB0_350:
        mov rdx, qword[rbp - 48]
        cmp qword[rdx + rax], 24
        jne obj2def_LBB0_364
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 32]
        xor r14d, r14d
        xor edx, edx
        push 24
        pop rdi
        div rdi
        test rdx, rdx
        jne obj2def_LBB0_101
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 24]
        mov rbx, rax
        cmp rax, qword[rbp - 88]
        jb obj2def_LBB0_101
obj2def_LBB0_353:
        add rbx, qword[object]
        xor r15d, r15d
        cmp esi, 4
        sete r15b
        shl r15d, 31
        xor r14d, r14d
obj2def_LBB0_354:
        mov r14d, r14d
        push 20
        pop rax
        test ecx, ecx
        push 32
        pop rcx
        cmove rax, rcx
        je obj2def_LBB0_357
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + rax], r14d
        jbe obj2def_LBB0_363
        mov rax, rbx
        lea rdi, [rbx + r14]
        mov esi, dword[rbx + r14]
        mov eax, dword[rbx + r14 + 4]
        movzx ecx, al
        shr eax, 8
        sub rdi, qword[object]
        jmp obj2def_LBB0_359
obj2def_LBB0_357:
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax], r14
        jbe obj2def_LBB0_363
        mov rdx, rbx
        lea rdi, [rbx + r14]
        mov eax, dword[rbx + r14 + 12]
        mov ecx, dword[rbx + r14 + 8]
        sub rdi, qword[object]
        mov rsi, qword[rbx + r14]
obj2def_LBB0_359:
        xor edx, edx
        cmp ecx, 1
        jne obj2def_LBB0_362
        test eax, eax
        je obj2def_LBB0_362
        cmp eax, dword[count]
        setb dl
obj2def_LBB0_362:
        or edi, r15d
        movzx ecx, dl
        mov rdx, qword[rbp - 80]
        call reference
        add r14d, dword[rbp - 136]
        mov ecx, dword[elf32]
        jmp obj2def_LBB0_354
obj2def_LBB0_363:
        inc dword[rbp - 72]
        jmp obj2def_LBB0_338
obj2def_LBB0_364:
        xor r14d, r14d
        jmp obj2def_LBB0_101
obj2def_LBB0_365:
        cmp r12d, 1179403647
        sete al
        cmp dword[width], 4
        setne cl
        or cl, al
        mov byte[rbp - 72], cl
        mov eax, dword[table_bytes]
        add rax, qword[rows]
        mov qword[rbp - 112], rax
        xor eax, eax
obj2def_LBB0_366:
        mov qword[rbp - 56], rax
        mov edx, dword[slots]
        cmp dword[rbp - 56], edx
        jae obj2def_LBB0_412
        mov ecx, dword[width]
        mov eax, ecx
        imul eax, dword[rbp - 56]
        add rax, qword[rows]
        mov dword[rbp - 136], ecx
        cmp ecx, 4
        jne obj2def_LBB0_369
        mov ecx, dword[rax]
        jmp obj2def_LBB0_370
obj2def_LBB0_369:
        mov rcx, qword[rax]
obj2def_LBB0_370:
        mov qword[rbp - 88], rcx
        mov rcx, qword[refs]
        mov esi, dword[rbp - 56]
        mov ebx, dword[rcx + 4*rsi]
        test rbx, rbx
        setne dil
        or dil, byte[rbp - 72]
        lea rsi, [rax + 4]
        test dil, dil
        jne obj2def_LBB0_373
        cmp qword[rbp - 88], 0
        jne obj2def_LBB0_373
        cmp rsi, qword[rbp - 112]
        je obj2def_LBB0_409
obj2def_LBB0_373:
        mov rdi, qword[rbp - 56]
        inc edi
        cmp edi, edx
        je obj2def_LBB0_412
        cmp dword[rbp - 136], 4
        jne obj2def_LBB0_376
        mov eax, dword[rsi]
        jmp obj2def_LBB0_377
obj2def_LBB0_376:
        mov rax, qword[rax + 8]
obj2def_LBB0_377:
        mov qword[rbp - 96], rax
        mov eax, edi
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 48], eax
        test rbx, rbx
        jne obj2def_LBB0_381
        cmp dword[rbp - 48], 0
        jne obj2def_LBB0_381
        cmp qword[rbp - 88], 0
        jne obj2def_LBB0_381
        cmp qword[rbp - 96], 0
        je obj2def_LBB0_414
obj2def_LBB0_381:
        lea ecx, [rbx + 1]
        xor eax, eax
        cmp ecx, 2
        jb obj2def_LBB0_413
        cmp dword[rbp - 48], -1
        je obj2def_LBB0_413
        mov r15d, ebx
        and r15d, 2147483647
        mov rax, qword[object]
        mov qword[rbp - 80], rax
        cmp r12d, 1179403647
        jne obj2def_LBB0_386
        mov eax, dword[elf32]
        mov dword[rbp - 64], eax
        test eax, eax
        je obj2def_LBB0_388
        mov rax, qword[rbp - 80]
        mov r14d, dword[rax + r15 + 4]
        shr r14d, 8
        push 16
        jmp obj2def_LBB0_389
obj2def_LBB0_386:
        mov rax, qword[rbp - 80]
        mov r14d, dword[rax + r15 + 4]
        imul r14d, dword[coff_stride]
        add r14, qword[symbols]
        mov rdi, r14
        call coff_section
        test rax, rax
        je obj2def_LBB0_412
        mov ecx, dword[rax + 16]
        mov eax, dword[rax + 20]
        mov rdx, qword[rbp - 80]
        add rdx, rax
        mov eax, dword[r14 + 8]
        mov qword[rbp - 64], rdx
        jmp obj2def_LBB0_398
obj2def_LBB0_388:
        mov rax, qword[rbp - 80]
        mov r14d, dword[rax + r15 + 12]
        push 24
obj2def_LBB0_389:
        pop rax
        mov dword[rbp - 104], eax
        mov rax, qword[symbols]
        mov qword[rbp - 128], rax
        mov edi, r14d
        call elf_symbol_section
        mov edi, eax
        call elf_section
        test rax, rax
        je obj2def_LBB0_412
        cmp dword[rax + 4], 1
        jne obj2def_LBB0_412
        imul r14d, dword[rbp - 104]
        xor ecx, ecx
        cmp dword[rbp - 64], 0
        sete cl
        lea rcx, [8*rcx + 16]
        je obj2def_LBB0_395
        mov ecx, dword[rax + rcx]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 64], rcx
        mov ecx, dword[rax + 20]
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + r14 + 4]
        test ebx, ebx
        jns obj2def_LBB0_398
        mov rdx, qword[rbp - 80]
        mov edx, dword[rdx + r15 + 8]
        jmp obj2def_LBB0_397
obj2def_LBB0_395:
        mov rcx, qword[rax + rcx]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 64], rcx
        mov ecx, dword[rax + 32]
        mov rax, qword[rbp - 128]
        mov rax, qword[rax + r14 + 8]
        test ebx, ebx
        jns obj2def_LBB0_398
        mov rdx, qword[rbp - 80]
        mov rdx, qword[rdx + r15 + 16]
obj2def_LBB0_397:
        mov qword[rbp - 88], rdx
obj2def_LBB0_398:
        mov ebx, ecx
        cmp rax, rbx
        ja obj2def_LBB0_412
        cmp dword[rbp - 136], 4
        mov rcx, qword[rbp - 88]
        movsxd r14, ecx
        cmovne r14, rcx
        add r14, rax
        cmp r14, rbx
        jae obj2def_LBB0_412
        mov eax, r14d
        add r14, qword[rbp - 64]
        mov esi, ebx
        sub esi, eax
        mov rdi, r14
        call emit_name
        test eax, eax
        je obj2def_LBB0_412
        cmp byte[rbp - 72], 0
        jne obj2def_LBB0_403
        mov rax, qword[rows]
        mov rdi, qword[rbp - 64]
        add rbx, rdi
        mov ecx, dword[table_bytes]
        add rcx, rax
        mov rsi, qword[rbp - 112]
        cmp r14, rsi
        mov rdx, rsi
        cmovb rdx, r14
        cmp rbx, rcx
        cmovne rdx, rsi
        cmp rdi, rax
        cmova rdx, rsi
        cmp r14, rax
        cmova rsi, rdx
        mov qword[rbp - 112], rsi
obj2def_LBB0_403:
        cmp dword[rbp - 48], 0
        jne obj2def_LBB0_408
        cmp qword[rbp - 96], 0
        jne obj2def_LBB0_408
        xor eax, eax
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_413
        cmp dword[width], 4
        jne obj2def_LBB0_413
        mov rdi, r14
        lea rsi, [obj2def_L_str_25]
        call same
        test eax, eax
        je obj2def_LBB0_412
obj2def_LBB0_408:
        mov rax, qword[rbp - 56]
        add eax, 2
        jmp obj2def_LBB0_366
obj2def_LBB0_409:
        cmp dword[rbp - 56], 0
        je obj2def_LBB0_412
        mov rdi, qword[rbp - 56]
        inc edi
        mov al, 1
        cmp edi, edx
        je obj2def_LBB0_413
        mov rsi, rdi
        mov eax, esi
        cmp dword[rcx + 4*rax], 0
        sete al
        jmp obj2def_LBB0_413
obj2def_LBB0_412:
        xor eax, eax
obj2def_LBB0_413:
        movzx r14d, al
        jmp obj2def_LBB0_101
obj2def_LBB0_414:
        cmp dword[rbp - 56], 0
        setne al
        jmp obj2def_LBB0_413
obj2def_LBB0_415:
        mov rdi, qword[rbp - 232]
        call object_free
        jmp obj2def_LBB0_420
obj2def_LBB0_416:
        lea rdi, [obj2def_L_str_12]
        call print
obj2def_LBB0_417:
        lea rdi, [obj2def_L_str_13]
        call print
        xor ebx, ebx
        jmp obj2def_LBB0_420
obj2def_LBB0_418:
        lea rdi, [obj2def_L_str_9]
obj2def_LBB0_419:
        call print
        push 1
        pop rbx
obj2def_LBB0_420:
        mov eax, ebx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
obj2def_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je obj2def_LBB1_4
        cmp cl, dl
        jne obj2def_LBB1_4
        inc rax
        jmp obj2def_LBB1_1
obj2def_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
obj2def_LBB2_1:
        test r14, r14
        je obj2def_LBB2_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg obj2def_LBB2_1
obj2def_LBB2_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
obj2def_LBB3_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne obj2def_LBB3_1
        pop rbp
        ret
matches:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
obj2def_LBB4_1:
        mov r8b, byte[rdi + rcx]
        movsx edx, byte[rsi + rcx]
        test r8b, r8b
        je obj2def_LBB4_4
        test dl, dl
        je obj2def_LBB4_5
        lea r9d, [r8 - 97]
        lea r10d, [r8 - 32]
        cmp r9b, 26
        movzx r8d, r8b
        movzx r9d, r10b
        cmovae r9d, r8d
        movzx r8d, r9b
        inc rcx
        cmp r8d, edx
        je obj2def_LBB4_1
        jmp obj2def_LBB4_5
obj2def_LBB4_4:
        xor eax, eax
        test dl, dl
        sete al
obj2def_LBB4_5:
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        mov edx, dword[used]
        mov rcx, qword[output]
        push 1
        pop rax
obj2def_LBB5_1:
        mov sil, byte[rdi]
        test sil, sil
        je obj2def_LBB5_4
        cmp edx, 67108864
        je obj2def_LBB5_3
        inc rdi
        mov r8d, edx
        inc edx
        mov dword[used], edx
        mov byte[rcx + r8], sil
        jmp obj2def_LBB5_1
obj2def_LBB5_3:
        xor eax, eax
obj2def_LBB5_4:
        pop rbp
        ret
emit_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov eax, esi
        xor ecx, ecx
        push 1
        pop rdx
        mov rsi, 576460752437642753
        xor r14d, r14d
obj2def_LBB6_1:
        cmp rax, rcx
        je obj2def_LBB6_22
        mov dil, byte[rbx + rcx]
        test dil, dil
        je obj2def_LBB6_14
        cmp dil, 32
        jb obj2def_LBB6_22
        movzx r8d, dil
        cmp dil, 34
        je obj2def_LBB6_11
        cmp r8d, 127
        je obj2def_LBB6_11
        lea r9d, [rdi - 58]
        cmp r9b, -11
        ja obj2def_LBB6_11
        mov r9d, edi
        and r9b, -33
        add r9b, -91
        cmp r9b, -27
        ja obj2def_LBB6_11
        lea r9d, [r8 - 36]
        cmp r9d, 59
        ja obj2def_LBB6_10
        bt rsi, r9
        jae obj2def_LBB6_10
obj2def_LBB6_11:
        cmp dil, 34
        je obj2def_LBB6_22
        cmp r8d, 127
        je obj2def_LBB6_22
        inc rcx
        jmp obj2def_LBB6_1
obj2def_LBB6_10:
        mov r14d, edx
        jmp obj2def_LBB6_11
obj2def_LBB6_14:
        test ecx, ecx
        je obj2def_LBB6_22
        cmp eax, ecx
        je obj2def_LBB6_22
        lea rsi, [obj2def_L_str_22]
        mov rdi, rbx
        call matches
        test eax, eax
        jne obj2def_LBB6_19
        lea rsi, [obj2def_L_str_23]
        mov rdi, rbx
        call matches
        or eax, r14d
        jne obj2def_LBB6_19
        lea r14, [obj2def_L_str_11]
        jmp obj2def_LBB6_21
obj2def_LBB6_19:
        lea rdi, [obj2def_L_str_19]
        call append
        test eax, eax
        je obj2def_LBB6_22
        lea r14, [obj2def_L_str_24]
obj2def_LBB6_21:
        mov rdi, rbx
        call append
        test eax, eax
        je obj2def_LBB6_22
        mov rdi, r14
        pop rbx
        pop r14
        pop rbp
        jmp append
obj2def_LBB6_22:
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
elf_section:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        je obj2def_LBB7_3
        cmp dword[sections], edi
        jbe obj2def_LBB7_3
        cmp dword[elf32], 0
        push 64
        pop rcx
        push 40
        pop rax
        cmove eax, ecx
        imul eax, edi
        add rax, qword[section_headers]
obj2def_LBB7_3:
        pop rbp
        ret
is_table:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        je obj2def_LBB8_8
        xor edx, edx
        cmp byte[rdi], 95
        sete dl
        lea rcx, [rdx + rdi]
        sub esi, edx
        cmp esi, 7
        jb obj2def_LBB8_8
        je obj2def_LBB8_4
        cmp byte[rcx + 7], 0
        jne obj2def_LBB8_8
obj2def_LBB8_4:
        xor esi, esi
        lea rax, [obj2def_L_str_23]
obj2def_LBB8_5:
        mov rdx, rsi
        cmp rsi, 7
        je obj2def_LBB8_7
        movzx edi, byte[rcx + rdx]
        movsx r8d, byte[rdx + rax]
        lea rsi, [rdx + 1]
        cmp edi, r8d
        je obj2def_LBB8_5
obj2def_LBB8_7:
        xor eax, eax
        cmp rdx, 7
        setae al
obj2def_LBB8_8:
        pop rbp
        ret
elf_symbol_section:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
        cmp dword[elf32], 0
        setne al
        sete cl
        lea ecx, [8*rcx + 16]
        imul ecx, edi
        add rcx, qword[symbols]
        movzx eax, word[rcx + 8*rax + 6]
        cmp ax, -1
        je obj2def_LBB9_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        jmp obj2def_LBB9_3
obj2def_LBB9_1:
        mov rax, qword[section_indices]
        shl edi, 2
        mov eax, dword[rax + rdi]
obj2def_LBB9_3:
        pop rbp
        ret
begin_table:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov eax, esi
        mov dword[width], edx
        mov dword[table_bytes], esi
        xor ebx, ebx
        xor edx, edx
        div ecx
        mov dword[slots], eax
        cmp eax, 3
        jb obj2def_LBB10_3
        mov r14, rdi
        shl eax, 2
        mov edi, eax
        call object_reserve
        test rax, rax
        jle obj2def_LBB10_3
        mov qword[refs], rax
        mov qword[rows], r14
        push 1
        pop rbx
obj2def_LBB10_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
reference:
        mov eax, edx
        sub rsi, rax
        jb obj2def_LBB11_9
        mov r8d, dword[width]
        mov eax, dword[slots]
        imul eax, r8d
        cmp rsi, rax
        jae obj2def_LBB11_9
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor edx, edx
        div r8d
        mov eax, eax
        test ecx, ecx
        je obj2def_LBB11_3
        mov rcx, qword[refs]
        test edx, edx
        jne obj2def_LBB11_6
        cmp dword[rcx + 4*rax], 0
        jne obj2def_LBB11_6
        mov dword[rcx + 4*rax], edi
        jmp obj2def_LBB11_8
obj2def_LBB11_3:
        mov rcx, qword[refs]
obj2def_LBB11_6:
        or dword[rcx + 4*rax], -1
obj2def_LBB11_8:
        pop rbp
obj2def_LBB11_9:
        ret
coff_section:
        cmp dword[coff_stride], 20
        jne obj2def_LBB12_2
        mov ecx, dword[rdi + 12]
        jmp obj2def_LBB12_3
obj2def_LBB12_2:
        movzx ecx, word[rdi + 12]
obj2def_LBB12_3:
        lea eax, [rcx - 1]
        cmp eax, dword[sections]
        jae obj2def_LBB12_4
        push rbp
        mov rbp, rsp
        mov rax, qword[section_headers]
        imul edx, ecx, 40
        add edx, -40
        mov ecx, dword[rax + rdx + 20]
        cmp ecx, dword[coff_head]
        jae obj2def_LBB12_8
        xor eax, eax
        jmp obj2def_LBB12_9
obj2def_LBB12_4:
        xor eax, eax
        ret
obj2def_LBB12_8:
        add rax, rdx
        mov edx, dword[rax + 16]
        mov esi, dword[file_size]
        mov rdi, rsi
        sub rdi, rcx
        xor r8d, r8d
        cmp rdi, rdx
        cmovb rax, r8
        cmp esi, ecx
        cmovb rax, r8
obj2def_LBB12_9:
        pop rbp
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne obj2def_LBB13_1
        test ebx, ebx
        je obj2def_LBB13_13
obj2def_LBB13_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb obj2def_LBB13_15
        sub esi, r11d
        jb obj2def_LBB13_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe obj2def_LBB13_14
        jmp obj2def_LBB13_15
obj2def_LBB13_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne obj2def_LBB13_15
        cmp r11d, ecx
        jb obj2def_LBB13_15
        test dl, dl
        jne obj2def_LBB13_15
        cmp eax, 10
        jb obj2def_LBB13_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb obj2def_LBB13_15
        cmp dword[rdi + r11 + 4], 0
        jne obj2def_LBB13_15
        cmp word[rdi + r11 + 8], 0
        jne obj2def_LBB13_15
        dec ebx
        add r11d, 10
        jmp obj2def_LBB13_9
obj2def_LBB13_13:
        xor ebx, ebx
obj2def_LBB13_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
obj2def_LBB13_15:
        mov eax, r10d
        pop rbx
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je obj2def_LBB14_3
        mov ecx, dword[file_size]
        cmp ecx, esi
        jb obj2def_LBB14_2
        mov r8d, esi
        mov r9d, edx
        sub rcx, r8
        cmp rcx, r9
        jb obj2def_LBB14_2
        push rbp
        mov rbp, rsp
        push rbx
        push 8
        pop r10
        push -1
        pop r11
obj2def_LBB14_6:
        test edx, edx
        je obj2def_LBB14_9
        mov r9d, esi
        and r9d, 7
        mov r8d, r10d
        sub r8d, r9d
        cmp r8d, edx
        cmovae r8d, edx
        mov ebx, r11d
        mov ecx, r8d
        shl ebx, cl
        not ebx
        mov ecx, r9d
        shl ebx, cl
        mov ecx, esi
        shr ecx, 3
        movzx r9d, byte[rdi + rcx]
        test ebx, r9d
        jne obj2def_LBB14_8
        or bl, r9b
        mov byte[rdi + rcx], bl
        add esi, r8d
        sub edx, r8d
        jmp obj2def_LBB14_6
obj2def_LBB14_2:
        xor eax, eax
obj2def_LBB14_3:
        ret
obj2def_LBB14_8:
        xor eax, eax
obj2def_LBB14_9:
        pop rbx
        pop rbp
        ret
obj2def_L_str:
        db 45,45,0
obj2def_L_str_1:
        db 45,104,0
obj2def_L_str_2:
        db 45,104,101,108,112,0
obj2def_L_str_3:
        db 45,45,104,101,108,112,0
obj2def_L_str_4:
        db 45,118,0
obj2def_L_str_5:
        db 45,118,101,114,98,111,115,101,0
obj2def_L_str_6:
        db 45,45,118,101,114,98,111,115,101,0
obj2def_L_str_7:
        db 45,45,108,105,98,114,97,114,121,0
obj2def_L_str_8:
        db 111,98,106,50,100,101,102,58,32,101,120,112,101,99,116,101,100,32,111,110,101,32,108,105,98,114,97,114,121,32,110,97,109,101,10,0
obj2def_L_str_9:
        db 111,98,106,50,100,101,102,58,32,111,117,116,32,111,102,32,109,101,109,111,114,121,10,0
obj2def_L_str_10:
        db 111,98,106,50,100,101,102,58,32,99,111,110,118,101,114,115,105,111,110,32,102,97,105,108,101,100,32,102,111,114,32,0
obj2def_L_str_11:
        db 10,0
obj2def_L_str_12:
        db 69,114,114,111,114,58,32,78,111,32,105,110,112,117,116,32,102,105,108,101,32,110,97,109,101,115,32,115,117,112,112,108,105,101,100,10,10,0
obj2def_L_str_13:
        db 85,115,97,103,101,58,32,111,98,106,50,100,101,102,32,91,111,112,116,105,111,110,93,46,46,46,32,102,105,108,101,46,111,98,106,124,102,105,108,101,46,111,124,102,105,108,101,46,107,54,52,32,46,46,46,10,71,101,110,101,114,97,116,101,32,46,100,101,102,32,102,105,108,101,115,32,102,114,111,109,32,67,79,70,70,44,32,69,76,70,51,50,44,32,69,76,70,54,52,32,97,110,100,32,110,97,116,105,118,101,32,108,105,98,114,97,114,105,101,115,46,10,32,32,45,104,44,32,45,45,104,101,108,112,32,32,32,32,32,32,32,32,83,104,111,119,32,104,101,108,112,10,32,32,45,118,44,32,45,45,118,101,114,98,111,115,101,32,32,32,32,32,76,105,115,116,32,111,117,116,112,117,116,32,112,97,116,104,115,10,32,32,45,45,108,105,98,114,97,114,121,32,109,111,100,117,108,101,32,32,83,101,116,32,116,104,101,32,76,73,66,82,65,82,89,32,110,97,109,101,32,102,111,114,32,114,117,110,116,105,109,101,32,105,109,112,111,114,116,115,10,0
obj2def_L_str_14:
        db 75,54,52,0
obj2def_L_str_15:
        db 79,66,74,0
obj2def_L_str_16:
        db 79,0
obj2def_L_str_17:
        db 87,114,111,116,101,32,0
obj2def_L_str_18:
        db 76,73,66,82,65,82,89,32,0
obj2def_L_str_19:
        db 34,0
obj2def_L_str_20:
        db 34,10,10,69,88,80,79,82,84,83,10,0
obj2def_L_str_21:
        db 10,10,69,88,80,79,82,84,83,10,0
obj2def_L_str_22:
        db 76,73,66,82,65,82,89,0
obj2def_L_str_23:
        db 69,88,80,79,82,84,83,0
obj2def_L_str_24:
        db 34,10,0
        align 16
coff_table.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
obj2def_L_str_25:
        db 83,84,65,82,84,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 8
output:
        rb 8
        align 8
primary:
        rb 8
        align 16
arguments:
        rb 4096
        align 16
destination:
        rb 4096
        align 4
used:
        rb 4
        align 8
refs:
        rb 8
        align 8
object:
        rb 8
        align 4
file_size:
        rb 4
        align 4
elf32:
        rb 4
        align 4
sections:
        rb 4
        align 8
section_headers:
        rb 8
        align 8
symbols:
        rb 8
        align 4
count:
        rb 4
        align 8
section_indices:
        rb 8
        align 4
width:
        rb 4
        align 4
table_bytes:
        rb 4
        align 4
slots:
        rb 4
        align 8
rows:
        rb 8
        align 4
coff_stride:
        rb 4
        align 4
coff_head:
        rb 4
end virtual
