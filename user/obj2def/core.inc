; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov qword[rbp - 136], 0
        mov r10d, 0
        test rdi, rdi
        je obj2def_LBB0_22
        push 1
        pop rbx
        xor r10d, r10d
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
obj2def_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je obj2def_LBB0_22
        lea rsi, [rax + rdx]
obj2def_LBB0_4:
        cmp r8b, 9
        je obj2def_LBB0_237
        movzx r9d, r8b
        cmp r9d, 32
        jne obj2def_LBB0_6
obj2def_LBB0_237:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp obj2def_LBB0_4
obj2def_LBB0_6:
        test r9d, r9d
        je obj2def_LBB0_22
        mov r14, r10
        xor r10d, r10d
        mov r9, rdx
obj2def_LBB0_8:
        test r8b, r8b
        je obj2def_LBB0_19
        test r10d, r10d
        je obj2def_LBB0_10
        cmp r8b, 34
        jne obj2def_LBB0_13
        jmp obj2def_LBB0_17
obj2def_LBB0_10:
        cmp r8b, 34
        je obj2def_LBB0_17
        movzx r11d, r8b
        cmp r11d, 9
        je obj2def_LBB0_19
        cmp r11d, 32
        je obj2def_LBB0_19
obj2def_LBB0_13:
        cmp r8b, 32
        jb obj2def_LBB0_51
        cmp r9, 4094
        jg obj2def_LBB0_51
        mov byte[r9 + rax], r8b
        inc r9
        jmp obj2def_LBB0_18
obj2def_LBB0_17:
        xor r10d, 1
obj2def_LBB0_18:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp obj2def_LBB0_8
obj2def_LBB0_19:
        test r10d, r10d
        jne obj2def_LBB0_51
        cmp r9, rdx
        je obj2def_LBB0_51
        mov byte[r9 + rax], 0
        inc r9
        mov r10, r14
        mov qword[rcx + 8*r14], rsi
        inc r10
        mov rdx, r9
        jmp obj2def_LBB0_2
obj2def_LBB0_22:
        push 1
        pop r15
        lea rcx, [paths]
        mov qword[rbp - 152], 0
        xor r12d, r12d
        xor ebx, ebx
        mov qword[rbp - 112], r10
obj2def_LBB0_23:
        mov r14d, ebx
        cmp r12d, r10d
        jge obj2def_LBB0_44
        movsxd rax, r12d
        mov r13, qword[rcx + 8*rax]
        test r15d, r15d
        jne obj2def_LBB0_25
obj2def_LBB0_42:
        inc ebx
        mov qword[rcx + 8*r14], r13
        jmp obj2def_LBB0_43
obj2def_LBB0_25:
        mov rdi, r13
        lea rsi, [obj2def_L_str]
        call same
        test eax, eax
        je obj2def_LBB0_28
        xor r15d, r15d
        jmp obj2def_LBB0_27
obj2def_LBB0_28:
        mov rdi, r13
        lea rsi, [obj2def_L_str_1]
        call same
        test eax, eax
        jne obj2def_LBB0_31
        mov rdi, r13
        lea rsi, [obj2def_L_str_2]
        call same
        test eax, eax
        jne obj2def_LBB0_31
        mov rdi, r13
        lea rsi, [obj2def_L_str_3]
        call same
        test eax, eax
        jne obj2def_LBB0_31
        mov rdi, r13
        lea rsi, [obj2def_L_str_4]
        call same
        test eax, eax
        jne obj2def_LBB0_33
        mov rdi, r13
        lea rsi, [obj2def_L_str_5]
        call same
        test eax, eax
        jne obj2def_LBB0_33
        mov rdi, r13
        lea rsi, [obj2def_L_str_6]
        call same
        test eax, eax
        je obj2def_LBB0_36
obj2def_LBB0_33:
        push 1
        pop rax
        mov qword[rbp - 136], rax
obj2def_LBB0_27:
        lea rcx, [paths]
        mov r10, qword[rbp - 112]
obj2def_LBB0_43:
        inc r12d
        jmp obj2def_LBB0_23
obj2def_LBB0_36:
        mov rdi, r13
        lea rsi, [obj2def_L_str_7]
        call same
        test eax, eax
        lea rcx, [paths]
        mov r10, qword[rbp - 112]
        je obj2def_LBB0_42
        cmp qword[rbp - 152], 0
        jne obj2def_LBB0_40
        inc r12d
        cmp r12d, r10d
        jge obj2def_LBB0_40
        movsxd rax, r12d
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbp - 152], rdx
        cmp byte[rdx], 0
        jne obj2def_LBB0_43
obj2def_LBB0_40:
        lea rdi, [obj2def_L_str_8]
        jmp obj2def_LBB0_41
obj2def_LBB0_44:
        test ebx, ebx
        je obj2def_LBB0_45
        mov qword[rbp - 176], r14
        mov edi, 70837134
        call object_reserve
        test rax, rax
        jle obj2def_LBB0_47
        mov rcx, -4294967296
        mov qword[output], rax
        mov qword[rbp - 192], rax
        add rax, 67108864
        mov qword[primary], rax
        xor r14d, r14d
        lea rax, [rcx + 1]
        mov qword[rbp - 200], rax
        xor ebx, ebx
obj2def_LBB0_49:
        lea rax, [paths]
        mov rcx, qword[rbp - 176]
        cmp r14, rcx
        je obj2def_LBB0_50
        mov dword[rbp - 124], ebx
        mov qword[rbp - 112], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, r14
        call length
        mov r15d, eax
        lea rdx, [r14 - 1]
        mov rax, qword[rbp - 200]
        mov rcx, -4294967296
        xor r13d, r13d
obj2def_LBB0_53:
        cmp r15, r13
        je obj2def_LBB0_234
        mov r12, r13
        mov sil, byte[rdx + r15]
        and sil, -2
        inc r13
        inc rcx
        inc rax
        dec rdx
        cmp sil, 46
        jne obj2def_LBB0_53
        mov rdx, r15
        sub rdx, r13
        je obj2def_LBB0_234
        lea rbx, [rdx + 4]
        cmp ebx, 4095
        ja obj2def_LBB0_234
        mov esi, r15d
        sub esi, ecx
        cmp byte[r14 + rsi], 46
        jne obj2def_LBB0_234
        mov ecx, r15d
        sub ecx, eax
        cmp byte[r14 + rcx], 47
        je obj2def_LBB0_234
        lea rax, [rdx + 1]
        mov eax, eax
        mov qword[rbp - 48], rax
        lea rdi, [r14 + rax]
        mov qword[rbp - 120], rdi
        lea rsi, [obj2def_L_str_14]
        call matches
        mov dword[rbp - 72], eax
        test eax, eax
        jne obj2def_LBB0_62
        mov rdi, qword[rbp - 120]
        lea rsi, [obj2def_L_str_15]
        call matches
        test eax, eax
        jne obj2def_LBB0_62
        mov rdi, qword[rbp - 120]
        lea rsi, [obj2def_L_str_16]
        call matches
        test eax, eax
        je obj2def_LBB0_234
obj2def_LBB0_62:
        mov eax, ebx
        mov ecx, r15d
        sub ecx, r12d
        xor edx, edx
        lea rdi, [destination]
obj2def_LBB0_63:
        cmp rcx, rdx
        je obj2def_LBB0_64
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rdi], sil
        inc rdx
        jmp obj2def_LBB0_63
obj2def_LBB0_64:
        sub r15d, r13d
        and dword[used], 0
        lea ecx, [r15 + 2]
        add r15d, 3
        mov r13, qword[rbp - 152]
        test r13, r13
        mov rdx, qword[rbp - 48]
        mov byte[rdx + rdi], 100
        mov byte[rcx + rdi], 101
        mov byte[r15 + rdi], 102
        mov byte[rax + rdi], 0
        cmove r13, r14
        mov al, byte[r13]
        test al, al
        je obj2def_LBB0_234
        lea rcx, [r13 + 1]
        xor r15d, r15d
obj2def_LBB0_66:
        test al, al
        je obj2def_LBB0_71
        cmp al, 32
        jb obj2def_LBB0_234
        cmp al, 34
        je obj2def_LBB0_234
        movzx edx, al
        cmp edx, 127
        je obj2def_LBB0_234
        cmp al, 59
        push 1
        pop rax
        cmove r15d, eax
        mov al, byte[rcx]
        inc rcx
        jmp obj2def_LBB0_66
obj2def_LBB0_71:
        lea rdi, [obj2def_L_str_18]
        call append
        test eax, eax
        je obj2def_LBB0_234
        test r15d, r15d
        je obj2def_LBB0_74
        lea rdi, [obj2def_L_str_19]
        call append
        test eax, eax
        je obj2def_LBB0_234
obj2def_LBB0_74:
        mov rdi, r13
        call append
        test eax, eax
        je obj2def_LBB0_234
        test r15d, r15d
        lea rdi, [obj2def_L_str_20]
        lea rax, [obj2def_L_str_21]
        cmove rdi, rax
        call append
        test eax, eax
        je obj2def_LBB0_234
        cmp dword[rbp - 72], 0
        je obj2def_LBB0_88
        mov rdi, r14
        call lib_open
        test rax, rax
        js obj2def_LBB0_234
        mov r15, rax
        xor r13d, r13d
        mov ebx, dword[used]
obj2def_LBB0_79:
        mov rdi, r15
        mov esi, r13d
        lea rdx, [rbp - 272]
        call lib_name
        mov r14, rax
        test rax, rax
        js obj2def_LBB0_83
        je obj2def_LBB0_82
        lea rdi, [rbp - 272]
        push 64
        pop rsi
        call emit_name
        test eax, eax
        je obj2def_LBB0_83
obj2def_LBB0_82:
        inc r13d
        jmp obj2def_LBB0_79
obj2def_LBB0_83:
        mov rdi, r15
        call lib_close
        cmp r14, -3
        jne obj2def_LBB0_234
        mov eax, dword[used]
        cmp eax, ebx
        ja obj2def_LBB0_85
        jmp obj2def_LBB0_234
obj2def_LBB0_88:
        mov rdi, r14
        call object_load
        test rax, rax
        jle obj2def_LBB0_234
        mov rbx, rax
        and qword[refs], 0
        lea rax, [rdx - 4]
        xor r14d, r14d
        cmp rax, 67108860
        ja obj2def_LBB0_191
        mov qword[object], rbx
        mov dword[file_size], edx
        mov ecx, dword[rbx]
        xor r14d, r14d
        cmp ecx, 1179403647
        jne obj2def_LBB0_148
        cmp rdx, 64
        jb obj2def_LBB0_189
        cmp word[rbx + 4], 258
        jne obj2def_LBB0_189
        mov dword[rbp - 120], ecx
        cmp byte[rbx + 6], 1
        jne obj2def_LBB0_189
        mov qword[rbp - 48], rbx
        cmp word[rbx + 16], 1
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp word[rax + 18], 62
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp dword[rax + 20], 1
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp word[rax + 52], 64
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp word[rax + 56], 0
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp word[rax + 58], 64
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        movzx ecx, word[rax + 60]
        mov dword[sections], ecx
        mov rax, qword[rax + 40]
        cmp rax, 64
        jb obj2def_LBB0_153
        mov r9, rdx
        mov r15, rcx
        mov rcx, rdx
        sub rcx, rax
        jb obj2def_LBB0_153
        mov edx, r15d
        shl edx, 6
        cmp rcx, rdx
        mov rbx, qword[rbp - 48]
        jb obj2def_LBB0_189
        lea rcx, [rbx + rax]
        mov qword[rbp - 64], rcx
        mov qword[section_headers], rcx
        lea rcx, [rbx + rax]
        add rcx, 120
        mov dword[rbp - 72], 0
        push 1
        pop rsi
obj2def_LBB0_104:
        cmp rsi, r15
        jae obj2def_LBB0_114
        mov edx, dword[rcx - 52]
        cmp edx, 8
        je obj2def_LBB0_113
        xor r14d, r14d
        mov rdi, r9
        sub rdi, qword[rcx - 32]
        jb obj2def_LBB0_153
        mov rax, qword[rcx - 24]
        cmp rax, rdi
        ja obj2def_LBB0_153
        cmp edx, 2
        jne obj2def_LBB0_113
        cmp dword[rbp - 72], 0
        mov rbx, qword[rbp - 48]
        jne obj2def_LBB0_189
        mov rdi, qword[rcx]
        xor r14d, r14d
        xor edx, edx
        push 24
        pop r8
        div r8
        cmp rdi, 24
        jne obj2def_LBB0_153
        test rdx, rdx
        mov rbx, qword[rbp - 48]
        jne obj2def_LBB0_189
        mov dword[rbp - 72], esi
obj2def_LBB0_113:
        inc rsi
        add rcx, 64
        jmp obj2def_LBB0_104
obj2def_LBB0_148:
        cmp rdx, 20
        jb obj2def_LBB0_189
        cmp word[rbx + 16], 0
        jne obj2def_LBB0_189
        mov qword[rbp - 72], rdx
        cmp cx, -31132
        je obj2def_LBB0_152
        movzx eax, cx
        cmp eax, 332
        jne obj2def_LBB0_189
obj2def_LBB0_152:
        mov dword[rbp - 120], ecx
        mov edx, ecx
        shr edx, 16
        mov dword[sections], edx
        mov eax, dword[rbx + 8]
        mov qword[rbp - 48], rbx
        mov ecx, dword[rbx + 12]
        mov dword[count], ecx
        imul edx, edx, 40
        add edx, 20
        mov dword[rbp - 96], edx
        cmp eax, edx
        setb dl
        cmp ecx, 3728271
        setae sil
        or sil, dl
        je obj2def_LBB0_154
obj2def_LBB0_153:
        mov rbx, qword[rbp - 48]
obj2def_LBB0_189:
        mov rdi, qword[refs]
        test rdi, rdi
        je obj2def_LBB0_191
        call object_free
obj2def_LBB0_191:
        mov rdi, rbx
        call object_free
        test r14d, r14d
        je obj2def_LBB0_234
        mov eax, dword[used]
obj2def_LBB0_85:
        mov rsi, qword[output]
        mov edx, eax
        lea rdi, [destination]
        call save_output
        test rax, rax
        js obj2def_LBB0_234
        cmp dword[rbp - 136], 0
        je obj2def_LBB0_87
        lea rdi, [obj2def_L_str_17]
        call print
        lea rdi, [destination]
        mov ebx, dword[rbp - 124]
        mov r14, qword[rbp - 112]
        jmp obj2def_LBB0_235
obj2def_LBB0_234:
        lea rdi, [obj2def_L_str_10]
        call print
        lea rax, [paths]
        mov r14, qword[rbp - 112]
        mov rdi, qword[rax + 8*r14]
        push 1
        pop rbx
obj2def_LBB0_235:
        call print
        lea rdi, [obj2def_L_str_11]
        call print
obj2def_LBB0_236:
        inc r14
        jmp obj2def_LBB0_49
obj2def_LBB0_87:
        mov ebx, dword[rbp - 124]
        mov r14, qword[rbp - 112]
        jmp obj2def_LBB0_236
obj2def_LBB0_154:
        cmp eax, dword[rbp - 72]
        ja obj2def_LBB0_153
        mov ecx, ecx
        mov qword[rbp - 64], rcx
        imul rdx, rcx, 18
        mov qword[rbp - 56], rdx
        lea rcx, [rdx + 4]
        mov rdx, qword[rbp - 72]
        sub rdx, rax
        cmp rdx, rcx
        jb obj2def_LBB0_153
        mov rcx, qword[rbp - 48]
        lea rdx, [rcx + rax]
        mov qword[symbols], rdx
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 88], rdx
        mov ecx, dword[rcx + rdx]
        mov qword[rbp - 80], rcx
        cmp rcx, 4
        jb obj2def_LBB0_153
        add eax, dword[rbp - 56]
        mov rcx, qword[rbp - 72]
        sub rcx, rax
        cmp rcx, qword[rbp - 80]
        jb obj2def_LBB0_153
        mov rax, qword[rbp - 88]
        add qword[rbp - 56], rax
        cmp dword[rbp - 80], 4
        mov rbx, qword[rbp - 48]
        je obj2def_LBB0_160
        mov rax, qword[rbp - 80]
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne obj2def_LBB0_189
obj2def_LBB0_160:
        xor r15d, r15d
        mov r12, qword[primary]
        mov qword[rbp - 104], 0
obj2def_LBB0_161:
        cmp r15d, dword[rbp - 64]
        jae obj2def_LBB0_174
        imul r13d, r15d, 18
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r13 + 17]
        mov rcx, qword[rbp - 64]
        sub ecx, r15d
        cmp ecx, eax
        jbe obj2def_LBB0_163
        add r13, qword[rbp - 88]
        inc eax
        mov cl, 1
obj2def_LBB0_165:
        mov edx, r15d
        mov byte[r12 + rdx], cl
        inc r15d
        xor ecx, ecx
        dec eax
        jne obj2def_LBB0_165
        cmp dword[r13], 0
        push 8
        pop rsi
        mov rdi, r13
        jne obj2def_LBB0_171
        mov eax, dword[r13 + 4]
        xor r14d, r14d
        cmp rax, 4
        jb obj2def_LBB0_153
        cmp eax, dword[rbp - 80]
        jae obj2def_LBB0_153
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        mov rbx, qword[rbp - 48]
        je obj2def_LBB0_189
        mov rcx, qword[rbp - 56]
        lea rdi, [rcx + rax]
        mov rcx, qword[rbp - 80]
        mov esi, ecx
        sub esi, eax
obj2def_LBB0_171:
        cmp word[r13 + 12], 0
        je obj2def_LBB0_161
        call is_table
        test eax, eax
        je obj2def_LBB0_161
        cmp qword[rbp - 104], 0
        mov qword[rbp - 104], r13
        je obj2def_LBB0_161
        jmp obj2def_LBB0_163
obj2def_LBB0_174:
        xor r14d, r14d
        cmp qword[rbp - 104], 0
        je obj2def_LBB0_153
        mov rdi, qword[rbp - 104]
        call coff_section
        test rax, rax
        je obj2def_LBB0_153
        mov rcx, rax
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 8]
        mov esi, dword[rcx + 16]
        cmp esi, eax
        jbe obj2def_LBB0_153
        mov r13, rax
        mov r15d, dword[rcx + 24]
        movzx r12d, word[rcx + 32]
        test byte[rcx + 39], 1
        jne obj2def_LBB0_178
        test r12d, r12d
        je obj2def_LBB0_194
obj2def_LBB0_186:
        cmp r15d, dword[rbp - 96]
        jb obj2def_LBB0_153
        mov rax, qword[rbp - 72]
        sub eax, r15d
        mov qword[rbp - 72], rax
        jb obj2def_LBB0_153
        xor r14d, r14d
        mov rax, qword[rbp - 72]
        xor edx, edx
        push 10
        pop rdi
        div edi
        cmp r12d, eax
        mov rbx, qword[rbp - 48]
        ja obj2def_LBB0_189
        jmp obj2def_LBB0_195
obj2def_LBB0_178:
        mov rax, qword[rbp - 72]
        sub eax, r15d
        setb dl
        cmp r12d, 65535
        jne obj2def_LBB0_153
        cmp r15d, dword[rbp - 96]
        jb obj2def_LBB0_153
        test dl, dl
        jne obj2def_LBB0_153
        cmp eax, 10
        jb obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        mov r12d, dword[rax + r15]
        cmp r12d, 65536
        jb obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp dword[rax + r15 + 4], 0
        jne obj2def_LBB0_153
        mov rax, qword[rbp - 48]
        cmp word[rax + r15 + 8], 0
        jne obj2def_LBB0_153
        dec r12d
        add r15d, 10
        jmp obj2def_LBB0_186
obj2def_LBB0_114:
        xor r14d, r14d
        cmp dword[rbp - 72], 0
        je obj2def_LBB0_163
        mov eax, dword[rbp - 72]
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 40]
        test rcx, rcx
        je obj2def_LBB0_163
        cmp ecx, r15d
        jae obj2def_LBB0_163
        shl rcx, 6
        mov rdx, qword[rbp - 64]
        cmp dword[rdx + rcx + 4], 3
        jne obj2def_LBB0_163
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rdx + rcx + 32]
        mov qword[rbp - 88], rsi
        test rsi, rsi
        je obj2def_LBB0_163
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rdx + rcx + 24]
        mov rdx, qword[rbp - 48]
        cmp byte[rdx + rcx], 0
        jne obj2def_LBB0_163
        mov rdx, qword[rbp - 48]
        add rdx, rcx
        mov rcx, qword[rbp - 88]
        dec ecx
        mov qword[rbp - 104], rdx
        cmp byte[rdx + rcx], 0
        je obj2def_LBB0_121
obj2def_LBB0_163:
        xor r14d, r14d
        jmp obj2def_LBB0_153
obj2def_LBB0_194:
        xor r12d, r12d
        mov rbx, qword[rbp - 48]
obj2def_LBB0_195:
        mov eax, dword[rcx + 20]
        mov rdi, rbx
        mov rcx, r13
        add rdi, r13
        add rdi, rax
        sub esi, ecx
        xor eax, eax
        cmp word[rbp - 120], 332
        setne al
        lea edx, [4*rax + 4]
        call begin_table
        mov r14d, 0
        test eax, eax
        je obj2def_LBB0_189
        mov rax, qword[object]
        mov r14d, r15d
        mov qword[rbp - 88], rax
        add r14, rax
        mov r15d, dword[count]
        mov rax, qword[primary]
        mov qword[rbp - 72], rax
        mov edx, dword[width]
        xor eax, eax
        mov qword[rbp - 56], rdx
        cmp edx, 4
        sete al
        lea eax, [rax + 4*rax]
        inc eax
        mov dword[rbp - 64], eax
        mov eax, r12d
        imul r12, rax, 10
        xor ebx, ebx
obj2def_LBB0_197:
        cmp r12, rbx
        je obj2def_LBB0_203
        mov eax, ebx
        and eax, -2
        lea rdi, [r14 + rax]
        mov edx, dword[r14 + rax + 4]
        xor ecx, ecx
        cmp edx, r15d
        jae obj2def_LBB0_201
        mov rsi, qword[rbp - 72]
        cmp byte[rsi + rdx], 0
        je obj2def_LBB0_201
        movzx edx, word[rdi + 8]
        xor ecx, ecx
        cmp dword[rbp - 64], edx
        sete cl
obj2def_LBB0_201:
        mov esi, dword[r14 + rax]
        mov edx, r13d
        call reference
        add rbx, 10
        jmp obj2def_LBB0_197
obj2def_LBB0_203:
        mov eax, dword[sections]
        mov qword[rbp - 144], rax
        mov rax, qword[section_headers]
        mov qword[rbp - 80], rax
obj2def_LBB0_204:
        mov eax, dword[slots]
        mov qword[rbp - 104], rax
        mov rax, qword[rows]
        mov qword[rbp - 168], rax
        mov rax, qword[refs]
        mov qword[rbp - 184], rax
        mov rax, qword[symbols]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 56]
        add eax, eax
        mov dword[rbp - 156], eax
        xor r14d, r14d
        mov dword[rbp - 72], 0
        xor ebx, ebx
obj2def_LBB0_205:
        cmp rbx, qword[rbp - 104]
        jae obj2def_LBB0_153
        mov eax, dword[rbp - 72]
        cmp dword[rbp - 56], 4
        jne obj2def_LBB0_208
        mov rcx, qword[rbp - 168]
        mov r13d, dword[rcx + rax]
        mov eax, dword[rcx + rax + 4]
        jmp obj2def_LBB0_209
obj2def_LBB0_208:
        mov rcx, qword[rbp - 168]
        mov r13, qword[rcx + rax]
        mov rax, qword[rcx + rax + 8]
obj2def_LBB0_209:
        mov qword[rbp - 64], rax
        mov rcx, qword[rbp - 184]
        mov eax, dword[rcx + 4*rbx]
        mov r12d, dword[rcx + 4*rbx + 4]
        test rax, rax
        jne obj2def_LBB0_214
        test r12d, r12d
        jne obj2def_LBB0_214
        test r13, r13
        jne obj2def_LBB0_214
        cmp qword[rbp - 64], 0
        je obj2def_LBB0_213
obj2def_LBB0_214:
        lea ecx, [rax + 1]
        cmp ecx, 2
        jb obj2def_LBB0_153
        cmp r12d, -1
        je obj2def_LBB0_153
        cmp dword[rbp - 120], 1179403647
        jne obj2def_LBB0_222
        mov rcx, qword[rbp - 88]
        imul ecx, dword[rcx + rax + 12], 24
        mov rdx, qword[rbp - 96]
        movzx edx, word[rdx + rcx + 6]
        test edx, edx
        je obj2def_LBB0_153
        cmp dword[rbp - 144], edx
        jbe obj2def_LBB0_153
        cmp qword[rbp - 80], 0
        je obj2def_LBB0_153
        shl edx, 6
        mov rsi, qword[rbp - 80]
        cmp dword[rsi + rdx + 4], 1
        jne obj2def_LBB0_153
        mov rsi, qword[rbp - 80]
        mov rdi, qword[rsi + rdx + 24]
        mov edx, dword[rsi + rdx + 32]
        mov rsi, qword[rbp - 96]
        mov rcx, qword[rsi + rcx + 8]
        mov rsi, qword[rbp - 88]
        mov rax, qword[rsi + rax + 16]
        jmp obj2def_LBB0_224
obj2def_LBB0_222:
        mov rcx, qword[rbp - 88]
        imul edi, dword[rcx + rax + 4], 18
        add rdi, qword[rbp - 96]
        mov r15, rdi
        call coff_section
        test rax, rax
        je obj2def_LBB0_153
        cmp dword[rbp - 56], 4
        mov edx, dword[rax + 16]
        mov edi, dword[rax + 20]
        mov ecx, dword[r15 + 8]
        movsxd rax, r13d
        cmovne rax, r13
obj2def_LBB0_224:
        mov esi, edx
        cmp rcx, rsi
        ja obj2def_LBB0_153
        add rcx, rax
        cmp rcx, rsi
        jae obj2def_LBB0_153
        add rdi, qword[rbp - 88]
        add rdi, rcx
        sub esi, ecx
        mov r13, rdi
        call emit_name
        test eax, eax
        je obj2def_LBB0_153
        test r12d, r12d
        jne obj2def_LBB0_232
        cmp qword[rbp - 64], 0
        jne obj2def_LBB0_232
        cmp dword[rbp - 56], 4
        jne obj2def_LBB0_153
        test rbx, rbx
        jne obj2def_LBB0_153
        mov rdi, r13
        lea rsi, [obj2def_L_str_25]
        call same
        test eax, eax
        je obj2def_LBB0_153
obj2def_LBB0_232:
        add rbx, 2
        mov eax, dword[rbp - 72]
        add eax, dword[rbp - 156]
        mov dword[rbp - 72], eax
        jmp obj2def_LBB0_205
obj2def_LBB0_213:
        xor r14d, r14d
        test rbx, rbx
        setne r14b
        jmp obj2def_LBB0_153
obj2def_LBB0_121:
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rcx + rax + 24]
        add rdx, qword[rbp - 48]
        mov qword[rbp - 96], rdx
        mov qword[symbols], rdx
        mov rax, qword[rcx + rax + 32]
        xor edx, edx
        push 24
        pop r13
        div r13
        mov dword[count], eax
        mov eax, eax
        mov qword[rbp - 80], rax
        push 1
        pop r12
        mov qword[rbp - 56], 0
obj2def_LBB0_122:
        cmp r12, qword[rbp - 80]
        jae obj2def_LBB0_129
        mov ebx, r13d
        and ebx, -8
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + rbx]
        cmp dword[rbp - 88], eax
        jbe obj2def_LBB0_153
        add rbx, qword[rbp - 96]
        cmp word[rbx + 6], 0
        je obj2def_LBB0_125
        mov rdi, rax
        add rdi, qword[rbp - 104]
        mov rcx, qword[rbp - 88]
        mov esi, ecx
        sub esi, eax
        call is_table
        test eax, eax
        je obj2def_LBB0_125
        cmp qword[rbp - 56], 0
        jne obj2def_LBB0_153
        jmp obj2def_LBB0_128
obj2def_LBB0_125:
        mov rbx, qword[rbp - 56]
obj2def_LBB0_128:
        inc r12
        add r13, 24
        mov qword[rbp - 56], rbx
        jmp obj2def_LBB0_122
obj2def_LBB0_129:
        cmp qword[rbp - 56], 0
        je obj2def_LBB0_163
        mov rax, qword[rbp - 56]
        movzx eax, word[rax + 6]
        mov dword[rbp - 96], eax
        test eax, eax
        je obj2def_LBB0_163
        cmp word[rbp - 96], r15w
        jae obj2def_LBB0_163
        mov eax, dword[rbp - 96]
        shl eax, 6
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rax + 4], 1
        jne obj2def_LBB0_163
        mov rcx, qword[rbp - 56]
        mov r15, qword[rcx + 8]
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx + rax + 32]
        sub rcx, r15
        jbe obj2def_LBB0_163
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rdx + 16]
        mov edx, ecx
        cmp rsi, rdx
        ja obj2def_LBB0_163
        test rsi, rsi
        cmove esi, ecx
        mov ecx, r15d
        mov rdx, qword[rbp - 64]
        mov rdi, qword[rdx + rax + 24]
        add rdi, qword[rbp - 48]
        add rdi, rcx
        push 8
        pop rdx
        call begin_table
        test eax, eax
        je obj2def_LBB0_163
        mov eax, dword[sections]
        mov qword[rbp - 144], rax
        mov rax, qword[section_headers]
        mov qword[rbp - 80], rax
        mov rax, qword[object]
        mov qword[rbp - 88], rax
        mov r12d, dword[count]
        push 1
        pop rax
        mov qword[rbp - 64], rax
obj2def_LBB0_137:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 144]
        jae obj2def_LBB0_202
        mov r13, qword[rbp - 64]
        shl r13, 6
        mov rax, qword[rbp - 80]
        mov ecx, dword[rbp - 96]
        cmp dword[rax + r13 + 44], ecx
        jne obj2def_LBB0_141
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + r13 + 4]
        cmp eax, 4
        je obj2def_LBB0_142
        cmp eax, 9
        je obj2def_LBB0_163
obj2def_LBB0_141:
        inc qword[rbp - 64]
        jmp obj2def_LBB0_137
obj2def_LBB0_142:
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 80]
        cmp dword[rcx + r13 + 40], eax
        jne obj2def_LBB0_163
        mov rax, qword[rbp - 80]
        cmp qword[rax + r13 + 56], 24
        jne obj2def_LBB0_163
        mov rax, qword[rbp - 80]
        mov rcx, qword[rax + r13 + 32]
        xor r14d, r14d
        mov rax, rcx
        xor edx, edx
        push 24
        pop rsi
        div rsi
        test rdx, rdx
        mov rbx, qword[rbp - 48]
        jne obj2def_LBB0_189
        mov rax, qword[rbp - 80]
        mov rbx, qword[rax + r13 + 24]
        add rbx, qword[rbp - 88]
        xor eax, eax
obj2def_LBB0_146:
        mov r14d, eax
        cmp rcx, r14
        jbe obj2def_LBB0_141
        lea rdi, [rbx + r14]
        mov eax, dword[rbx + r14 + 12]
        mov rsi, qword[rbx + r14]
        cmp dword[rbx + r14 + 8], 1
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        cmp eax, r12d
        setb al
        and al, dl
        movzx ecx, al
        mov edx, r15d
        call reference
        lea eax, [r14 + 24]
        mov rcx, qword[rbp - 80]
        mov rcx, qword[rcx + r13 + 32]
        jmp obj2def_LBB0_146
obj2def_LBB0_202:
        mov eax, dword[width]
        mov qword[rbp - 56], rax
        jmp obj2def_LBB0_204
obj2def_LBB0_50:
        mov rdi, qword[rbp - 192]
        call object_free
        jmp obj2def_LBB0_51
obj2def_LBB0_45:
        lea rdi, [obj2def_L_str_12]
        call print
obj2def_LBB0_31:
        lea rdi, [obj2def_L_str_13]
        call print
        xor ebx, ebx
        jmp obj2def_LBB0_51
obj2def_LBB0_47:
        lea rdi, [obj2def_L_str_9]
obj2def_LBB0_41:
        call print
        push 1
        pop rbx
obj2def_LBB0_51:
        mov eax, ebx
        add rsp, 232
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
obj2def_LBB4_1:
        mov r8b, byte[rdi + rcx]
        movsx edx, byte[rsi + rcx]
        xor eax, eax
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
        je obj2def_LBB6_21
        mov dil, byte[rbx + rcx]
        test dil, dil
        je obj2def_LBB6_14
        cmp dil, 32
        jb obj2def_LBB6_21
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
        je obj2def_LBB6_21
        cmp r8d, 127
        je obj2def_LBB6_21
        inc rcx
        jmp obj2def_LBB6_1
obj2def_LBB6_10:
        mov r14d, edx
        jmp obj2def_LBB6_11
obj2def_LBB6_14:
        test rcx, rcx
        sete dl
        cmp eax, ecx
        sete al
        or al, dl
        jne obj2def_LBB6_21
        lea rsi, [obj2def_L_str_22]
        mov rdi, rbx
        call matches
        test eax, eax
        jne obj2def_LBB6_18
        lea rsi, [obj2def_L_str_23]
        mov rdi, rbx
        call matches
        or eax, r14d
        jne obj2def_LBB6_18
        lea r14, [obj2def_L_str_11]
        jmp obj2def_LBB6_20
obj2def_LBB6_18:
        lea rdi, [obj2def_L_str_19]
        call append
        test eax, eax
        je obj2def_LBB6_21
        lea r14, [obj2def_L_str_24]
obj2def_LBB6_20:
        mov rdi, rbx
        call append
        test eax, eax
        je obj2def_LBB6_21
        mov rdi, r14
        pop rbx
        pop r14
        pop rbp
        jmp append
obj2def_LBB6_21:
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
is_table:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        je obj2def_LBB7_8
        xor edx, edx
        cmp byte[rdi], 95
        sete dl
        lea rcx, [rdx + rdi]
        sub esi, edx
        cmp esi, 7
        jb obj2def_LBB7_8
        je obj2def_LBB7_4
        cmp byte[rcx + 7], 0
        jne obj2def_LBB7_8
obj2def_LBB7_4:
        xor esi, esi
        lea rax, [obj2def_L_str_23]
obj2def_LBB7_5:
        mov rdx, rsi
        cmp rsi, 7
        je obj2def_LBB7_7
        movzx edi, byte[rcx + rdx]
        movsx r8d, byte[rdx + rax]
        lea rsi, [rdx + 1]
        cmp edi, r8d
        je obj2def_LBB7_5
obj2def_LBB7_7:
        xor eax, eax
        cmp rdx, 7
        setae al
obj2def_LBB7_8:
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
        add ecx, edx
        xor r14d, r14d
        xor edx, edx
        div ecx
        lea ecx, [rax + rax]
        mov dword[slots], ecx
        cmp eax, 2
        jb obj2def_LBB8_3
        mov rbx, rdi
        shl eax, 3
        mov edi, eax
        call object_reserve
        test rax, rax
        jle obj2def_LBB8_3
        mov qword[refs], rax
        mov qword[rows], rbx
        push 1
        pop r14
obj2def_LBB8_3:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
reference:
        mov eax, edx
        sub rsi, rax
        jb obj2def_LBB9_9
        mov r8d, dword[width]
        mov eax, dword[slots]
        imul eax, r8d
        cmp rsi, rax
        jae obj2def_LBB9_9
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor edx, edx
        div r8d
        mov eax, eax
        test ecx, ecx
        je obj2def_LBB9_3
        mov rcx, qword[refs]
        test edx, edx
        jne obj2def_LBB9_6
        cmp dword[rcx + 4*rax], 0
        jne obj2def_LBB9_6
        sub edi, dword[object]
        mov dword[rcx + 4*rax], edi
        jmp obj2def_LBB9_8
obj2def_LBB9_3:
        mov rcx, qword[refs]
obj2def_LBB9_6:
        or dword[rcx + 4*rax], -1
obj2def_LBB9_8:
        pop rbp
obj2def_LBB9_9:
        ret
coff_section:
        movzx eax, word[rdi + 12]
        movzx eax, ax
        test ax, ax
        sete cl
        mov edx, dword[sections]
        cmp edx, eax
        setb sil
        or sil, cl
        je obj2def_LBB10_3
        xor eax, eax
        ret
obj2def_LBB10_3:
        push rbp
        mov rbp, rsp
        mov rsi, qword[object]
        imul rax, rax, 40
        mov ecx, dword[rsi + rax]
        imul edx, edx, 40
        add edx, 20
        cmp ecx, edx
        jae obj2def_LBB10_5
        xor eax, eax
        jmp obj2def_LBB10_6
obj2def_LBB10_5:
        add rax, rsi
        add rax, 20
        mov edx, dword[rax - 24]
        add rax, -40
        mov esi, dword[file_size]
        mov rdi, rsi
        sub rdi, rcx
        xor r8d, r8d
        cmp rdi, rdx
        cmovb rax, r8
        cmp ecx, esi
        cmova rax, r8
obj2def_LBB10_6:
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
        db 85,115,97,103,101,58,32,111,98,106,50,100,101,102,32,91,111,112,116,105,111,110,93,46,46,46,32,102,105,108,101,46,111,98,106,124,102,105,108,101,46,111,124,102,105,108,101,46,107,54,52,32,46,46,46,10,71,101,110,101,114,97,116,101,32,46,100,101,102,32,102,105,108,101,115,32,102,114,111,109,32,67,79,70,70,44,32,69,76,70,54,52,32,97,110,100,32,110,97,116,105,118,101,32,108,105,98,114,97,114,105,101,115,46,10,32,32,45,104,44,32,45,45,104,101,108,112,32,32,32,32,32,32,32,32,83,104,111,119,32,104,101,108,112,10,32,32,45,118,44,32,45,45,118,101,114,98,111,115,101,32,32,32,32,32,76,105,115,116,32,111,117,116,112,117,116,32,112,97,116,104,115,10,32,32,45,45,108,105,98,114,97,114,121,32,109,111,100,117,108,101,32,32,83,101,116,32,116,104,101,32,76,73,66,82,65,82,89,32,110,97,109,101,32,102,111,114,32,114,117,110,116,105,109,101,32,105,109,112,111,114,116,115,10,0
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
        align 4
width:
        rb 4
        align 4
slots:
        rb 4
        align 8
rows:
        rb 8
end virtual
