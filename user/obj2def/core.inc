; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        xor eax, eax
        mov qword[rbp - 136], rax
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
        jb obj2def_LBB0_289
        cmp r9, 4094
        jg obj2def_LBB0_289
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
        jne obj2def_LBB0_289
        cmp r9, rdx
        je obj2def_LBB0_289
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r12], rsi
        inc r12
        mov rdx, r9
        jmp obj2def_LBB0_2
obj2def_LBB0_23:
        test r12d, r12d
        js obj2def_LBB0_289
obj2def_LBB0_24:
        push 1
        pop r14
        lea rcx, [paths]
        xor eax, eax
        mov qword[rbp - 152], rax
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
        mov qword[rbp - 144], rdx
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
        jne obj2def_LBB0_286
        mov rdi, r13
        lea rsi, [obj2def_L_str_2]
        call same
        test eax, eax
        jne obj2def_LBB0_286
        mov rdi, r13
        lea rsi, [obj2def_L_str_3]
        call same
        test eax, eax
        jne obj2def_LBB0_286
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
        mov qword[rbp - 136], rax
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
        mov rdx, qword[rbp - 144]
        je obj2def_LBB0_27
        cmp qword[rbp - 152], 0
        jne obj2def_LBB0_43
        inc r15d
        cmp r15d, r12d
        jge obj2def_LBB0_43
        movsxd rax, r15d
        mov rdx, qword[rcx + 8*rax]
        mov rax, rdx
        mov qword[rbp - 152], rdx
        cmp byte[rdx], 0
        jne obj2def_LBB0_38
obj2def_LBB0_43:
        lea rdi, [obj2def_L_str_8]
        jmp obj2def_LBB0_288
obj2def_LBB0_44:
        test ebx, ebx
        je obj2def_LBB0_285
        mov qword[rbp - 144], rdx
        mov edi, 70837134
        call object_reserve
        test rax, rax
        jle obj2def_LBB0_287
        mov rcx, -4294967296
        mov qword[output], rax
        mov qword[rbp - 168], rax
        add rax, 67108864
        mov qword[primary], rax
        xor r14d, r14d
        lea rax, [rcx + 1]
        mov qword[rbp - 176], rax
        xor ebx, ebx
obj2def_LBB0_47:
        lea rax, [paths]
        mov rcx, qword[rbp - 144]
        cmp r14, rcx
        je obj2def_LBB0_284
        mov dword[rbp - 124], ebx
        mov qword[rbp - 160], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, r14
        call length
        mov r15d, eax
        lea rdx, [r14 - 1]
        mov rax, qword[rbp - 176]
        mov rcx, -4294967296
        xor r12d, r12d
obj2def_LBB0_49:
        cmp r15, r12
        je obj2def_LBB0_113
        mov rbx, r12
        mov sil, byte[rdx + r15]
        and sil, -2
        inc r12
        inc rcx
        inc rax
        dec rdx
        cmp sil, 46
        jne obj2def_LBB0_49
        cmp r15d, r12d
        je obj2def_LBB0_113
        mov rdx, r15
        sub rdx, r12
        lea r13, [rdx + 4]
        cmp r13d, 4095
        ja obj2def_LBB0_113
        mov esi, r15d
        sub esi, ecx
        cmp byte[r14 + rsi], 46
        jne obj2def_LBB0_113
        mov ecx, r15d
        sub ecx, eax
        cmp byte[r14 + rcx], 47
        je obj2def_LBB0_113
        inc rdx
        mov eax, edx
        mov qword[rbp - 48], rax
        lea rdi, [r14 + rax]
        mov qword[rbp - 112], rdi
        lea rsi, [obj2def_L_str_14]
        call matches
        mov dword[rbp - 56], eax
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 112]
        lea rsi, [obj2def_L_str_15]
        call matches
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 112]
        lea rsi, [obj2def_L_str_16]
        call matches
        test eax, eax
        je obj2def_LBB0_113
obj2def_LBB0_58:
        mov eax, r13d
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
        sub r15d, r12d
        and dword[used], 0
        lea ecx, [r15 + 2]
        add r15d, 3
        mov r12, qword[rbp - 152]
        test r12, r12
        mov rdx, qword[rbp - 48]
        mov byte[rdx + rdi], 100
        mov byte[rcx + rdi], 101
        mov byte[r15 + rdi], 102
        mov byte[rax + rdi], 0
        cmove r12, r14
        mov al, byte[r12]
        test al, al
        je obj2def_LBB0_113
        lea rcx, [r12 + 1]
        xor ebx, ebx
obj2def_LBB0_63:
        test al, al
        je obj2def_LBB0_68
        cmp al, 32
        jb obj2def_LBB0_113
        cmp al, 34
        je obj2def_LBB0_113
        movzx edx, al
        cmp edx, 127
        je obj2def_LBB0_113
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
        je obj2def_LBB0_113
        test ebx, ebx
        je obj2def_LBB0_71
        lea rdi, [obj2def_L_str_19]
        call append
        test eax, eax
        je obj2def_LBB0_113
obj2def_LBB0_71:
        mov rdi, r12
        call append
        test eax, eax
        je obj2def_LBB0_113
        test ebx, ebx
        lea rdi, [obj2def_L_str_20]
        lea rax, [obj2def_L_str_21]
        cmove rdi, rax
        call append
        test eax, eax
        je obj2def_LBB0_113
        cmp dword[rbp - 56], 0
        je obj2def_LBB0_82
        mov rdi, r14
        call lib_open
        test rax, rax
        js obj2def_LBB0_113
        mov r15, rax
        xor r14d, r14d
        mov ebx, dword[used]
obj2def_LBB0_76:
        mov rdi, r15
        mov esi, r14d
        lea rdx, [rbp - 240]
        call lib_name
        mov r12, rax
        test rax, rax
        js obj2def_LBB0_80
        je obj2def_LBB0_79
        lea rdi, [rbp - 240]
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
        jne obj2def_LBB0_113
        mov eax, dword[used]
        cmp eax, ebx
        ja obj2def_LBB0_110
        jmp obj2def_LBB0_113
obj2def_LBB0_82:
        mov rdi, r14
        call object_load
        test rax, rax
        jle obj2def_LBB0_113
        mov rdi, rax
        and qword[refs], 0
        lea rax, [rdx - 4]
        xor r14d, r14d
        cmp rax, 67108860
        ja obj2def_LBB0_108
        mov qword[object], rdi
        mov dword[file_size], edx
        mov ecx, dword[rdi]
        xor r14d, r14d
        cmp ecx, 1179403647
        jne obj2def_LBB0_103
        cmp edx, 64
        jb obj2def_LBB0_104
        cmp word[rdi + 4], 258
        jne obj2def_LBB0_104
        mov dword[rbp - 112], ecx
        mov r13, rdi
        cmp byte[rdi + 6], 1
        jne obj2def_LBB0_105
        cmp word[r13 + 16], 1
        jne obj2def_LBB0_105
        cmp word[r13 + 18], 62
        jne obj2def_LBB0_105
        cmp dword[r13 + 20], 1
        jne obj2def_LBB0_105
        cmp word[r13 + 52], 64
        jne obj2def_LBB0_105
        cmp word[r13 + 56], 0
        jne obj2def_LBB0_105
        cmp word[r13 + 58], 64
        jne obj2def_LBB0_105
        movzx eax, word[r13 + 60]
        mov dword[sections], eax
        cmp eax, 65279
        ja obj2def_LBB0_105
        mov r15, rdx
        mov rdx, qword[r13 + 40]
        cmp rdx, 64
        jb obj2def_LBB0_105
        mov ecx, edx
        and ecx, 7
        jne obj2def_LBB0_105
        mov rcx, r15
        sub rcx, rdx
        jb obj2def_LBB0_105
        cmp rcx, 64
        jb obj2def_LBB0_105
        mov rsi, r13
        lea rdi, [rdx + r13]
        mov qword[section_headers], rdi
        cmp dword[r13 + rdx + 4], 0
        jne obj2def_LBB0_105
        mov r12, rdi
        mov rdx, qword[rdi + 32]
        test eax, eax
        je obj2def_LBB0_167
        cmp eax, 1
        je obj2def_LBB0_105
        test rdx, rdx
        je obj2def_LBB0_169
        jmp obj2def_LBB0_105
obj2def_LBB0_103:
        cmp edx, 20
        jae obj2def_LBB0_117
obj2def_LBB0_104:
        mov r13, rdi
obj2def_LBB0_105:
        mov rdi, qword[refs]
        test rdi, rdi
        je obj2def_LBB0_107
        call object_free
obj2def_LBB0_107:
        mov rdi, r13
obj2def_LBB0_108:
        call object_free
        test r14d, r14d
        je obj2def_LBB0_113
        mov eax, dword[used]
obj2def_LBB0_110:
        mov rsi, qword[output]
        mov edx, eax
        lea rdi, [destination]
        call save_output
        test rax, rax
        js obj2def_LBB0_113
        cmp dword[rbp - 136], 0
        je obj2def_LBB0_116
        lea rdi, [obj2def_L_str_17]
        call print
        lea rdi, [destination]
        call print
        mov ebx, dword[rbp - 124]
        mov r14, qword[rbp - 160]
        jmp obj2def_LBB0_114
obj2def_LBB0_113:
        lea rdi, [obj2def_L_str_10]
        call print
        lea rax, [paths]
        mov r14, qword[rbp - 160]
        mov rdi, qword[rax + 8*r14]
        call print
        push 1
        pop rbx
obj2def_LBB0_114:
        lea rdi, [obj2def_L_str_11]
        call print
obj2def_LBB0_115:
        inc r14
        jmp obj2def_LBB0_47
obj2def_LBB0_116:
        mov ebx, dword[rbp - 124]
        mov r14, qword[rbp - 160]
        jmp obj2def_LBB0_115
obj2def_LBB0_117:
        mov r13, rdi
        cmp word[rdi + 16], 0
        jne obj2def_LBB0_105
        mov qword[rbp - 56], rdx
        cmp cx, -31132
        je obj2def_LBB0_120
        movzx eax, cx
        cmp eax, 332
        jne obj2def_LBB0_105
obj2def_LBB0_120:
        mov dword[rbp - 112], ecx
        shr ecx, 16
        mov dword[sections], ecx
        mov rdx, r13
        mov eax, dword[r13 + 8]
        mov edx, dword[r13 + 12]
        mov qword[rbp - 48], rdx
        mov dword[count], edx
        imul ecx, ecx, 40
        add ecx, 20
        mov dword[rbp - 96], ecx
        cmp eax, ecx
        jb obj2def_LBB0_105
        cmp dword[rbp - 48], 3728270
        ja obj2def_LBB0_105
        cmp eax, dword[rbp - 56]
        ja obj2def_LBB0_105
        imul rdx, qword[rbp - 48], 18
        mov rcx, rdx
        mov qword[rbp - 72], rdx
        lea rcx, [rdx + 4]
        mov rdx, qword[rbp - 56]
        sub rdx, rax
        cmp rdx, rcx
        jb obj2def_LBB0_105
        lea rdx, [rax + r13]
        mov qword[symbols], rdx
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 64], rdx
        mov ecx, dword[rcx + rdx]
        mov qword[rbp - 88], rcx
        cmp rcx, 4
        jb obj2def_LBB0_105
        add eax, dword[rbp - 72]
        cmp eax, dword[rbp - 56]
        ja obj2def_LBB0_105
        mov rcx, qword[rbp - 56]
        sub rcx, rax
        cmp rcx, qword[rbp - 88]
        jb obj2def_LBB0_105
        mov rax, qword[rbp - 64]
        add qword[rbp - 72], rax
        cmp dword[rbp - 88], 4
        je obj2def_LBB0_129
        mov rax, qword[rbp - 88]
        dec eax
        mov rcx, qword[rbp - 72]
        cmp byte[rcx + rax], 0
        jne obj2def_LBB0_105
obj2def_LBB0_129:
        xor ebx, ebx
        mov r15, qword[primary]
        xor eax, eax
        mov qword[rbp - 104], rax
obj2def_LBB0_130:
        cmp ebx, dword[rbp - 48]
        jae obj2def_LBB0_142
        imul r12d, ebx, 18
        mov rax, qword[rbp - 64]
        movzx eax, byte[rax + r12 + 17]
        mov rcx, qword[rbp - 48]
        sub ecx, ebx
        cmp ecx, eax
        jbe obj2def_LBB0_254
        add r12, qword[rbp - 64]
        inc eax
        mov cl, 1
obj2def_LBB0_133:
        mov edx, ebx
        mov byte[r15 + rdx], cl
        inc ebx
        xor ecx, ecx
        dec eax
        jne obj2def_LBB0_133
        cmp dword[r12], 0
        push 8
        pop rsi
        mov rdi, r12
        jne obj2def_LBB0_139
        mov eax, dword[r12 + 4]
        xor r14d, r14d
        cmp rax, 4
        jb obj2def_LBB0_105
        cmp eax, dword[rbp - 88]
        jae obj2def_LBB0_105
        mov rcx, qword[rbp - 72]
        cmp byte[rcx + rax], 0
        je obj2def_LBB0_105
        mov rcx, qword[rbp - 72]
        lea rdi, [rcx + rax]
        mov rcx, qword[rbp - 88]
        mov esi, ecx
        sub esi, eax
obj2def_LBB0_139:
        cmp word[r12 + 12], 0
        je obj2def_LBB0_130
        call is_table
        test eax, eax
        je obj2def_LBB0_130
        xor r14d, r14d
        cmp qword[rbp - 104], 0
        mov qword[rbp - 104], r12
        je obj2def_LBB0_130
        jmp obj2def_LBB0_105
obj2def_LBB0_142:
        xor r14d, r14d
        cmp qword[rbp - 104], 0
        je obj2def_LBB0_105
        mov rdi, qword[rbp - 104]
        call coff_section
        test rax, rax
        je obj2def_LBB0_105
        mov rcx, rax
        mov rax, qword[rbp - 104]
        mov r12d, dword[rax + 8]
        mov esi, dword[rcx + 16]
        cmp esi, r12d
        jbe obj2def_LBB0_105
        mov ebx, dword[rcx + 24]
        movzx r15d, word[rcx + 32]
        test byte[rcx + 39], 1
        jne obj2def_LBB0_150
        test r15d, r15d
        je obj2def_LBB0_158
obj2def_LBB0_147:
        cmp ebx, dword[rbp - 96]
        jb obj2def_LBB0_105
        mov rax, qword[rbp - 56]
        sub eax, ebx
        mov qword[rbp - 56], rax
        jb obj2def_LBB0_105
        xor r14d, r14d
        mov rax, qword[rbp - 56]
        xor edx, edx
        push 10
        pop rdi
        div edi
        cmp r15d, eax
        ja obj2def_LBB0_105
        jmp obj2def_LBB0_159
obj2def_LBB0_150:
        mov rax, qword[rbp - 56]
        sub eax, ebx
        setb dl
        cmp r15d, 65535
        jne obj2def_LBB0_105
        cmp ebx, dword[rbp - 96]
        jb obj2def_LBB0_105
        test dl, dl
        jne obj2def_LBB0_105
        cmp eax, 10
        jb obj2def_LBB0_105
        mov r15d, dword[r13 + rbx]
        cmp r15d, 65536
        jb obj2def_LBB0_105
        cmp dword[r13 + rbx + 4], 0
        jne obj2def_LBB0_105
        cmp word[r13 + rbx + 8], 0
        jne obj2def_LBB0_105
        dec r15d
        add ebx, 10
        jmp obj2def_LBB0_147
obj2def_LBB0_158:
        xor r15d, r15d
obj2def_LBB0_159:
        mov eax, dword[rcx + 20]
        mov rdi, r13
        add rdi, r12
        add rdi, rax
        sub esi, r12d
        xor eax, eax
        cmp word[rbp - 112], 332
        setne al
        lea edx, [4*rax + 4]
        call begin_table
        mov r14d, 0
        test eax, eax
        je obj2def_LBB0_105
        mov ebx, ebx
        mov eax, r15d
        imul r14, rax, 10
        xor r15d, r15d
obj2def_LBB0_161:
        cmp r14, r15
        je obj2def_LBB0_255
        mov rax, qword[object]
        add rax, rbx
        mov ecx, r15d
        and ecx, -2
        lea rdi, [rax + rcx]
        mov edx, dword[rcx + rax + 4]
        cmp edx, dword[count]
        jae obj2def_LBB0_165
        mov rsi, qword[primary]
        cmp byte[rsi + rdx], 0
        je obj2def_LBB0_165
        movzx edx, word[rdi + 8]
        xor esi, esi
        cmp dword[width], 4
        sete sil
        lea esi, [rsi + 4*rsi]
        inc esi
        cmp esi, edx
        sete dl
        jmp obj2def_LBB0_166
obj2def_LBB0_165:
        xor edx, edx
obj2def_LBB0_166:
        mov esi, dword[rcx + rax]
        movzx ecx, dl
        mov edx, r12d
        call reference
        add r15, 10
        jmp obj2def_LBB0_161
obj2def_LBB0_167:
        lea rax, [rdx - 1048577]
        cmp rax, -983297
        jb obj2def_LBB0_105
        mov dword[sections], edx
        mov eax, edx
obj2def_LBB0_169:
        mov esi, eax
        mov qword[rbp - 48], rsi
        shl rsi, 6
        cmp rcx, rsi
        jb obj2def_LBB0_105
        movzx eax, word[r13 + 62]
        mov edi, dword[r12 + 40]
        cmp eax, 65535
        je obj2def_LBB0_173
        cmp ax, -257
        ja obj2def_LBB0_105
        test edi, edi
        mov edi, eax
        je obj2def_LBB0_174
        jmp obj2def_LBB0_105
obj2def_LBB0_173:
        cmp edi, 65280
        jb obj2def_LBB0_105
obj2def_LBB0_174:
        cmp edi, dword[rbp - 48]
        jae obj2def_LBB0_105
        xor eax, eax
        mov qword[rbp - 56], rax
        push 1
        pop r8
        push 64
        pop r9
        xor ecx, ecx
obj2def_LBB0_176:
        cmp rsi, r9
        je obj2def_LBB0_192
        mov r10d, r9d
        and r10d, -64
        mov edx, dword[r12 + r10 + 4]
        cmp edx, 8
        je obj2def_LBB0_191
        add r10, r12
        mov r11, qword[r10 + 24]
        xor r14d, r14d
        mov rbx, r15
        sub rbx, r11
        jb obj2def_LBB0_105
        mov rax, qword[r10 + 32]
        cmp rbx, rax
        jb obj2def_LBB0_105
        cmp edx, 18
        je obj2def_LBB0_186
        cmp edx, 2
        jne obj2def_LBB0_191
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_105
        xor r14d, r14d
        xor edx, edx
        push 24
        pop rbx
        div rbx
        test r11b, 7
        jne obj2def_LBB0_105
        cmp qword[r10 + 56], 24
        jne obj2def_LBB0_105
        mov eax, r8d
        mov qword[rbp - 56], rax
        test rdx, rdx
        je obj2def_LBB0_191
        jmp obj2def_LBB0_105
obj2def_LBB0_186:
        test rcx, rcx
        jne obj2def_LBB0_105
        cmp qword[r10 + 8], 0
        jne obj2def_LBB0_105
        cmp dword[r10 + 44], 0
        jne obj2def_LBB0_105
        test r11b, 3
        jne obj2def_LBB0_105
        cmp qword[r10 + 56], 4
        mov rcx, r10
        jne obj2def_LBB0_105
obj2def_LBB0_191:
        add r9, 64
        inc r8d
        jmp obj2def_LBB0_176
obj2def_LBB0_192:
        test edi, edi
        je obj2def_LBB0_198
        mov eax, edi
        shl rax, 6
        xor r14d, r14d
        cmp dword[r12 + rax + 4], 3
        jne obj2def_LBB0_105
        mov rdx, qword[r12 + rax + 32]
        test rdx, rdx
        je obj2def_LBB0_105
        mov rax, qword[r12 + rax + 24]
        cmp byte[r13 + rax], 0
        jne obj2def_LBB0_105
        add rax, r13
        cmp byte[rax + rdx - 1], 0
        jne obj2def_LBB0_105
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_199
        jmp obj2def_LBB0_105
obj2def_LBB0_198:
        cmp dword[rbp - 56], 0
        je obj2def_LBB0_254
obj2def_LBB0_199:
        mov rax, qword[rbp - 56]
        mov esi, eax
        shl esi, 6
        add rsi, r12
        xor r14d, r14d
        cmp dword[rbp - 48], eax
        cmovbe rsi, r14
        mov eax, dword[rsi + 40]
        test rax, rax
        je obj2def_LBB0_105
        cmp dword[rbp - 48], eax
        jbe obj2def_LBB0_105
        shl rax, 6
        cmp dword[r12 + rax + 4], 3
        jne obj2def_LBB0_105
        mov rdx, qword[r12 + rax + 32]
        test rdx, rdx
        je obj2def_LBB0_105
        mov rax, qword[r12 + rax + 24]
        cmp byte[r13 + rax], 0
        jne obj2def_LBB0_105
        mov r15, rdx
        mov rdx, r13
        add rdx, rax
        lea eax, [r15 - 1]
        mov qword[rbp - 96], rdx
        cmp byte[rdx + rax], 0
        jne obj2def_LBB0_105
        mov rax, qword[rsi + 24]
        add rax, r13
        mov qword[rbp - 72], rax
        mov qword[symbols], rax
        mov rax, qword[rsi + 32]
        xor r14d, r14d
        xor edx, edx
        push 24
        pop rdi
        div rdi
        mov dword[count], eax
        test eax, eax
        je obj2def_LBB0_105
        cmp dword[rsi + 44], eax
        ja obj2def_LBB0_105
        and qword[section_indices], 0
        test rcx, rcx
        je obj2def_LBB0_211
        mov rdx, qword[rbp - 56]
        cmp dword[rcx + 40], edx
        jne obj2def_LBB0_105
        mov edx, eax
        shl rdx, 2
        cmp qword[rcx + 32], rdx
        jne obj2def_LBB0_105
        mov rdx, qword[rcx + 24]
        add rdx, r13
        mov rcx, rdx
        mov qword[rbp - 88], rdx
        mov qword[section_indices], rdx
        jmp obj2def_LBB0_212
obj2def_LBB0_211:
        xor ecx, ecx
        mov qword[rbp - 88], rcx
obj2def_LBB0_212:
        mov eax, eax
        mov qword[rbp - 104], rax
        xor eax, eax
        mov qword[rbp - 64], rax
        mov dword[rbp - 76], 0
        xor eax, eax
        mov qword[rbp - 120], rax
obj2def_LBB0_213:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 104]
        je obj2def_LBB0_232
        xor r14d, r14d
        mov ecx, 0
        cmp qword[rbp - 88], 0
        je obj2def_LBB0_216
        mov rax, qword[rbp - 64]
        lea eax, [4*rax]
        mov rcx, qword[rbp - 88]
        mov ecx, dword[rcx + rax]
obj2def_LBB0_216:
        imul ebx, dword[rbp - 64], 24
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + rbx]
        cmp r15d, eax
        jbe obj2def_LBB0_105
        mov rdx, qword[rbp - 72]
        movzx edx, word[rdx + rbx + 6]
        cmp qword[rbp - 64], 0
        jne obj2def_LBB0_219
        test dx, dx
        jne obj2def_LBB0_105
obj2def_LBB0_219:
        cmp edx, 65535
        je obj2def_LBB0_225
        test ecx, ecx
        jne obj2def_LBB0_105
        lea ecx, [rdx - 65523]
        cmp ecx, -3
        ja obj2def_LBB0_227
        cmp dx, -256
        setae sil
        cmp dword[rbp - 48], edx
        setbe cl
        or cl, sil
        jne obj2def_LBB0_224
        test dx, dx
        jne obj2def_LBB0_227
obj2def_LBB0_224:
        test cl, cl
        je obj2def_LBB0_231
        jmp obj2def_LBB0_105
obj2def_LBB0_225:
        cmp ecx, 65280
        jb obj2def_LBB0_105
        cmp ecx, dword[rbp - 48]
        jae obj2def_LBB0_105
obj2def_LBB0_227:
        mov rdi, rax
        add rdi, qword[rbp - 96]
        mov esi, r15d
        sub esi, eax
        call is_table
        test eax, eax
        je obj2def_LBB0_231
        mov rdi, qword[rbp - 64]
        call elf_symbol_section
        mov dword[rbp - 76], eax
        cmp qword[rbp - 120], 0
        jne obj2def_LBB0_105
        cmp dword[rbp - 76], 0
        je obj2def_LBB0_105
        add rbx, qword[rbp - 72]
        mov qword[rbp - 120], rbx
obj2def_LBB0_231:
        inc qword[rbp - 64]
        jmp obj2def_LBB0_213
obj2def_LBB0_232:
        cmp qword[rbp - 120], 0
        je obj2def_LBB0_254
        cmp dword[rbp - 76], 0
        je obj2def_LBB0_254
        mov eax, dword[rbp - 76]
        cmp dword[rbp - 48], eax
        jbe obj2def_LBB0_254
        mov eax, dword[rbp - 76]
        shl rax, 6
        cmp dword[r12 + rax + 4], 1
        jne obj2def_LBB0_254
        mov rcx, qword[rbp - 120]
        mov rsi, qword[rcx + 8]
        mov rcx, qword[r12 + rax + 32]
        mov rdx, rsi
        mov qword[rbp - 48], rsi
        sub rcx, rsi
        jbe obj2def_LBB0_254
        mov rdx, qword[rbp - 120]
        mov rsi, qword[rdx + 16]
        mov edx, ecx
        cmp rsi, rdx
        ja obj2def_LBB0_254
        test rsi, rsi
        cmove esi, ecx
        mov ecx, dword[rbp - 48]
        mov rdi, qword[r12 + rax + 24]
        add rdi, r13
        add rdi, rcx
        push 8
        pop rdx
        call begin_table
        test eax, eax
        je obj2def_LBB0_254
        push 1
        pop rbx
        mov qword[rbp - 64], rbx
obj2def_LBB0_240:
        mov eax, dword[sections]
        cmp qword[rbp - 64], rax
        jae obj2def_LBB0_255
        mov rcx, qword[section_headers]
        mov r15, qword[rbp - 64]
        shl r15d, 6
        mov eax, dword[rbp - 76]
        cmp dword[rcx + r15 + 44], eax
        jne obj2def_LBB0_244
        mov r12, rcx
        mov eax, dword[rcx + r15 + 4]
        cmp eax, 4
        je obj2def_LBB0_245
        cmp eax, 9
        je obj2def_LBB0_254
obj2def_LBB0_244:
        inc qword[rbp - 64]
        jmp obj2def_LBB0_240
obj2def_LBB0_245:
        mov rax, qword[rbp - 56]
        cmp dword[r12 + r15 + 40], eax
        jne obj2def_LBB0_254
        cmp qword[r12 + r15 + 56], 24
        jne obj2def_LBB0_254
        mov rcx, qword[r12 + r15 + 32]
        xor r14d, r14d
        mov rax, rcx
        xor edx, edx
        push 24
        pop rsi
        div rsi
        test rdx, rdx
        jne obj2def_LBB0_105
        mov r14, qword[object]
        add r14, qword[r12 + r15 + 24]
        xor ebx, ebx
obj2def_LBB0_249:
        mov ebx, ebx
        cmp rcx, rbx
        jbe obj2def_LBB0_244
        xor eax, eax
        cmp dword[r14 + rbx + 8], 1
        jne obj2def_LBB0_253
        mov ecx, dword[r14 + rbx + 12]
        test ecx, ecx
        je obj2def_LBB0_253
        cmp ecx, dword[count]
        setb al
obj2def_LBB0_253:
        lea rdi, [r14 + rbx]
        mov rsi, qword[r14 + rbx]
        movzx ecx, al
        mov rdx, qword[rbp - 48]
        call reference
        add ebx, 24
        mov rcx, qword[r12 + r15 + 32]
        jmp obj2def_LBB0_249
obj2def_LBB0_254:
        xor r14d, r14d
        jmp obj2def_LBB0_105
obj2def_LBB0_255:
        xor eax, eax
        mov qword[rbp - 48], rax
obj2def_LBB0_256:
        mov eax, dword[slots]
        xor r14d, r14d
        cmp qword[rbp - 48], rax
        jae obj2def_LBB0_105
        mov rax, qword[rows]
        mov ebx, dword[width]
        mov rcx, qword[rbp - 48]
        imul ecx, ebx
        cmp ebx, 4
        jne obj2def_LBB0_259
        mov edx, dword[rax + rcx]
        mov qword[rbp - 72], rdx
        mov eax, dword[rax + rcx + 4]
        jmp obj2def_LBB0_260
obj2def_LBB0_259:
        mov rdx, qword[rax + rcx]
        mov qword[rbp - 72], rdx
        mov rax, qword[rax + rcx + 8]
obj2def_LBB0_260:
        mov qword[rbp - 96], rax
        mov rax, qword[refs]
        mov rcx, qword[rbp - 48]
        mov r15d, dword[rax + 4*rcx]
        mov eax, dword[rax + 4*rcx + 4]
        mov dword[rbp - 56], eax
        test r15, r15
        jne obj2def_LBB0_264
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_264
        cmp qword[rbp - 72], 0
        jne obj2def_LBB0_264
        cmp qword[rbp - 96], 0
        je obj2def_LBB0_283
obj2def_LBB0_264:
        lea eax, [r15 + 1]
        cmp eax, 2
        jb obj2def_LBB0_105
        cmp dword[rbp - 56], -1
        je obj2def_LBB0_105
        mov rax, qword[object]
        mov qword[rbp - 64], rax
        cmp dword[rbp - 112], 1179403647
        jne obj2def_LBB0_272
        mov rax, qword[rbp - 64]
        mov edi, dword[rax + r15 + 12]
        mov rbx, qword[symbols]
        mov r12d, edi
        call elf_symbol_section
        test eax, eax
        je obj2def_LBB0_105
        cmp dword[sections], eax
        jbe obj2def_LBB0_105
        mov rdx, qword[section_headers]
        test rdx, rdx
        je obj2def_LBB0_105
        mov eax, eax
        shl rax, 6
        cmp dword[rdx + rax + 4], 1
        jne obj2def_LBB0_105
        imul esi, r12d, 24
        mov rcx, qword[rdx + rax + 24]
        mov edx, dword[rdx + rax + 32]
        mov rax, qword[rbx + rsi + 8]
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rsi + r15 + 16]
        jmp obj2def_LBB0_274
obj2def_LBB0_272:
        mov rax, qword[rbp - 64]
        imul r15d, dword[rax + r15 + 4], 18
        add r15, qword[symbols]
        mov rdi, r15
        call coff_section
        test rax, rax
        je obj2def_LBB0_105
        cmp ebx, 4
        mov edx, dword[rax + 16]
        mov ecx, dword[rax + 20]
        mov eax, dword[r15 + 8]
        mov rsi, qword[rbp - 72]
        movsxd rdi, esi
        cmovne rdi, rsi
obj2def_LBB0_274:
        mov esi, edx
        cmp rax, rsi
        ja obj2def_LBB0_105
        add rax, rdi
        cmp rax, rsi
        jae obj2def_LBB0_105
        mov rdi, qword[rbp - 64]
        add rdi, rcx
        add rdi, rax
        sub esi, eax
        mov rbx, rdi
        call emit_name
        test eax, eax
        je obj2def_LBB0_105
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_282
        cmp qword[rbp - 96], 0
        jne obj2def_LBB0_282
        cmp qword[rbp - 48], 0
        jne obj2def_LBB0_105
        cmp dword[width], 4
        jne obj2def_LBB0_105
        mov rdi, rbx
        lea rsi, [obj2def_L_str_25]
        call same
        test eax, eax
        je obj2def_LBB0_105
obj2def_LBB0_282:
        add qword[rbp - 48], 2
        jmp obj2def_LBB0_256
obj2def_LBB0_283:
        xor r14d, r14d
        cmp dword[rbp - 48], 0
        setne r14b
        jmp obj2def_LBB0_105
obj2def_LBB0_284:
        mov rdi, qword[rbp - 168]
        call object_free
        jmp obj2def_LBB0_289
obj2def_LBB0_285:
        lea rdi, [obj2def_L_str_12]
        call print
obj2def_LBB0_286:
        lea rdi, [obj2def_L_str_13]
        call print
        xor ebx, ebx
        jmp obj2def_LBB0_289
obj2def_LBB0_287:
        lea rdi, [obj2def_L_str_9]
obj2def_LBB0_288:
        call print
        push 1
        pop rbx
obj2def_LBB0_289:
        mov eax, ebx
        add rsp, 200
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
elf_symbol_section:
        push rbp
        mov rbp, rsp
        mov rax, qword[symbols]
        imul ecx, edi, 24
        movzx eax, word[rax + rcx + 6]
        cmp ax, -1
        je obj2def_LBB8_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        jmp obj2def_LBB8_3
obj2def_LBB8_1:
        mov rax, qword[section_indices]
        shl edi, 2
        mov eax, dword[rax + rdi]
obj2def_LBB8_3:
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
        jb obj2def_LBB9_3
        mov rbx, rdi
        shl eax, 3
        mov edi, eax
        call object_reserve
        test rax, rax
        jle obj2def_LBB9_3
        mov qword[refs], rax
        mov qword[rows], rbx
        push 1
        pop r14
obj2def_LBB9_3:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
reference:
        mov eax, edx
        sub rsi, rax
        jb obj2def_LBB10_9
        mov r8d, dword[width]
        mov eax, dword[slots]
        imul eax, r8d
        cmp rsi, rax
        jae obj2def_LBB10_9
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor edx, edx
        div r8d
        mov eax, eax
        test ecx, ecx
        je obj2def_LBB10_3
        mov rcx, qword[refs]
        test edx, edx
        jne obj2def_LBB10_6
        cmp dword[rcx + 4*rax], 0
        jne obj2def_LBB10_6
        sub edi, dword[object]
        mov dword[rcx + 4*rax], edi
        jmp obj2def_LBB10_8
obj2def_LBB10_3:
        mov rcx, qword[refs]
obj2def_LBB10_6:
        or dword[rcx + 4*rax], -1
obj2def_LBB10_8:
        pop rbp
obj2def_LBB10_9:
        ret
coff_section:
        movzx ecx, word[rdi + 12]
        xor eax, eax
        test ecx, ecx
        je obj2def_LBB11_6
        mov edx, dword[sections]
        cmp edx, ecx
        jb obj2def_LBB11_6
        push rbp
        mov rbp, rsp
        mov rax, qword[object]
        imul rsi, rcx, 40
        mov ecx, dword[rax + rsi]
        imul edx, edx, 40
        add edx, 20
        cmp ecx, edx
        jae obj2def_LBB11_4
        xor eax, eax
        jmp obj2def_LBB11_5
obj2def_LBB11_4:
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
        cmp esi, ecx
        cmovb rax, r8
obj2def_LBB11_5:
        pop rbp
obj2def_LBB11_6:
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
        align 8
section_indices:
        rb 8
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
