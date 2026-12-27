; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        xor eax, eax
        mov qword[rbp - 160], rax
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
        jb obj2def_LBB0_334
        cmp r9, 4094
        jg obj2def_LBB0_334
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
        jne obj2def_LBB0_334
        cmp r9, rdx
        je obj2def_LBB0_334
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r12], rsi
        inc r12
        mov rdx, r9
        jmp obj2def_LBB0_2
obj2def_LBB0_23:
        test r12d, r12d
        js obj2def_LBB0_334
obj2def_LBB0_24:
        push 1
        pop r14
        lea rcx, [paths]
        xor eax, eax
        mov qword[rbp - 176], rax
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
        mov qword[rbp - 168], rdx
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
        jne obj2def_LBB0_331
        mov rdi, r13
        lea rsi, [obj2def_L_str_2]
        call same
        test eax, eax
        jne obj2def_LBB0_331
        mov rdi, r13
        lea rsi, [obj2def_L_str_3]
        call same
        test eax, eax
        jne obj2def_LBB0_331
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
        mov qword[rbp - 160], rax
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
        mov rdx, qword[rbp - 168]
        je obj2def_LBB0_27
        cmp qword[rbp - 176], 0
        jne obj2def_LBB0_43
        inc r15d
        cmp r15d, r12d
        jge obj2def_LBB0_43
        movsxd rax, r15d
        mov rdx, qword[rcx + 8*rax]
        mov rax, rdx
        mov qword[rbp - 176], rdx
        cmp byte[rdx], 0
        jne obj2def_LBB0_38
obj2def_LBB0_43:
        lea rdi, [obj2def_L_str_8]
        jmp obj2def_LBB0_333
obj2def_LBB0_44:
        test ebx, ebx
        je obj2def_LBB0_330
        mov qword[rbp - 168], rdx
        mov edi, 70837134
        call object_reserve
        test rax, rax
        jle obj2def_LBB0_332
        mov rcx, -4294967296
        mov qword[output], rax
        mov qword[rbp - 208], rax
        add rax, 67108864
        mov qword[primary], rax
        xor r14d, r14d
        lea rax, [rcx + 1]
        mov qword[rbp - 216], rax
        xor ebx, ebx
obj2def_LBB0_47:
        lea rax, [paths]
        mov rcx, qword[rbp - 168]
        cmp r14, rcx
        je obj2def_LBB0_329
        mov dword[rbp - 148], ebx
        mov qword[rbp - 184], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, r14
        call length
        mov r15d, eax
        lea rdx, [r14 - 1]
        mov rax, qword[rbp - 216]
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
        mov qword[rbp - 56], rdi
        lea rsi, [obj2def_L_str_14]
        call matches
        mov dword[rbp - 64], eax
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 56]
        lea rsi, [obj2def_L_str_15]
        call matches
        test eax, eax
        jne obj2def_LBB0_58
        mov rdi, qword[rbp - 56]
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
        mov r12, qword[rbp - 176]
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
        cmp dword[rbp - 64], 0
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
        lea rdx, [rbp - 288]
        call lib_name
        mov r12, rax
        test rax, rax
        js obj2def_LBB0_80
        je obj2def_LBB0_79
        lea rdi, [rbp - 288]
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
        xor r12d, r12d
        cmp rax, 67108860
        ja obj2def_LBB0_108
        mov qword[object], rdi
        mov dword[file_size], edx
        mov r14d, dword[rdi]
        xor r12d, r12d
        cmp r14d, 1179403647
        jne obj2def_LBB0_103
        cmp edx, 64
        jb obj2def_LBB0_104
        cmp word[rdi + 4], 258
        jne obj2def_LBB0_104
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
        mov qword[rbp - 56], rdi
        mov qword[section_headers], rdi
        cmp dword[r13 + rdx + 4], 0
        jne obj2def_LBB0_105
        mov rdx, qword[rbp - 56]
        mov rdx, qword[rdx + 32]
        test eax, eax
        je obj2def_LBB0_199
        cmp eax, 1
        je obj2def_LBB0_105
        test rdx, rdx
        je obj2def_LBB0_201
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
        test r12d, r12d
        je obj2def_LBB0_113
        mov eax, dword[used]
obj2def_LBB0_110:
        mov rsi, qword[output]
        mov edx, eax
        lea rdi, [destination]
        call save_output
        test rax, rax
        js obj2def_LBB0_113
        cmp dword[rbp - 160], 0
        je obj2def_LBB0_116
        lea rdi, [obj2def_L_str_17]
        call print
        lea rdi, [destination]
        call print
        mov ebx, dword[rbp - 148]
        mov r14, qword[rbp - 184]
        jmp obj2def_LBB0_114
obj2def_LBB0_113:
        lea rdi, [obj2def_L_str_10]
        call print
        lea rax, [paths]
        mov r14, qword[rbp - 184]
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
        mov ebx, dword[rbp - 148]
        mov r14, qword[rbp - 184]
        jmp obj2def_LBB0_115
obj2def_LBB0_117:
        cmp r14d, -65536
        mov qword[rbp - 48], rdx
        mov r13, rdi
        jne obj2def_LBB0_124
        cmp edx, 56
        jb obj2def_LBB0_105
        cmp word[r13 + 4], 2
        jb obj2def_LBB0_105
        cmp word[r13 + 6], -31132
        jne obj2def_LBB0_105
        xor eax, eax
        lea rsi, [coff_table.uuid]
        mov rdi, r13
obj2def_LBB0_122:
        cmp rax, 16
        je obj2def_LBB0_163
        mov cl, byte[rdi + rax + 12]
        lea rdx, [rax + 1]
        cmp cl, byte[rax + rsi]
        mov rax, rdx
        je obj2def_LBB0_122
        jmp obj2def_LBB0_105
obj2def_LBB0_124:
        movzx ebx, r14w
        cmp bx, -31132
        je obj2def_LBB0_126
        cmp ebx, 332
        jne obj2def_LBB0_105
obj2def_LBB0_126:
        mov dword[rbp - 56], ebx
        cmp word[r13 + 16], 0
        jne obj2def_LBB0_105
        mov ebx, r14d
        shr ebx, 16
        mov dword[coff_stride], 18
        push 8
        pop rax
        push 12
        pop rdx
        push 18
        pop rcx
        mov dword[rbp - 120], ecx
        push 20
obj2def_LBB0_128:
        pop rcx
        mov edi, ebx
        mov dword[sections], ebx
        mov rsi, r13
        mov eax, dword[r13 + rax]
        mov qword[rbp - 72], rax
        mov eax, dword[r13 + rdx]
        mov qword[rbp - 88], rax
        mov dword[count], eax
        test ebx, ebx
        je obj2def_LBB0_105
        mov rax, qword[rbp - 48]
        sub eax, ecx
        xor r12d, r12d
        xor edx, edx
        push 40
        pop rsi
        div esi
        cmp ebx, eax
        ja obj2def_LBB0_105
        mov eax, ecx
        add rax, r13
        mov qword[section_headers], rax
        imul eax, ebx, 40
        add eax, ecx
        mov dword[coff_head], eax
        cmp dword[rbp - 72], eax
        jb obj2def_LBB0_105
        xor r12d, r12d
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 120]
        cmp dword[rbp - 88], eax
        ja obj2def_LBB0_105
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 48]
        ja obj2def_LBB0_105
        mov eax, dword[rbp - 120]
        mov rcx, qword[rbp - 88]
        mov qword[rbp - 104], rax
        imul rcx, rax
        mov qword[rbp - 112], rcx
        lea eax, [rcx + 4]
        mov rcx, qword[rbp - 48]
        sub rcx, qword[rbp - 72]
        cmp rcx, rax
        jb obj2def_LBB0_105
        mov rcx, r13
        add rcx, qword[rbp - 72]
        mov qword[symbols], rcx
        mov rax, qword[rbp - 112]
        mov qword[rbp - 96], rcx
        mov eax, dword[rax + rcx]
        mov qword[rbp - 128], rax
        cmp rax, 4
        jb obj2def_LBB0_105
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 112]
        add eax, ecx
        cmp eax, dword[rbp - 48]
        ja obj2def_LBB0_105
        mov rcx, qword[rbp - 48]
        sub rcx, rax
        cmp rcx, qword[rbp - 128]
        jb obj2def_LBB0_105
        mov rax, qword[rbp - 96]
        add qword[rbp - 112], rax
        cmp dword[rbp - 128], 4
        je obj2def_LBB0_140
        mov rax, qword[rbp - 128]
        dec eax
        mov rcx, qword[rbp - 112]
        cmp byte[rcx + rax], 0
        jne obj2def_LBB0_105
obj2def_LBB0_140:
        mov rax, qword[primary]
        mov qword[rbp - 64], rax
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 144], rax
obj2def_LBB0_141:
        mov rax, qword[rbp - 88]
        sub eax, r15d
        jbe obj2def_LBB0_168
        mov edx, r15d
        imul edx, dword[rbp - 120]
        add rdx, qword[rbp - 96]
        mov rcx, qword[rbp - 104]
        mov qword[rbp - 80], rdx
        movzx ecx, byte[rcx + rdx - 1]
        cmp r14d, -65536
        jne obj2def_LBB0_151
        xor r12d, r12d
        cmp eax, ecx
        jbe obj2def_LBB0_105
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 12]
        cmp eax, ebx
        jbe obj2def_LBB0_146
        cmp eax, -2
        jb obj2def_LBB0_105
obj2def_LBB0_146:
        cmp ecx, 1
        jne obj2def_LBB0_153
        mov rdx, qword[rbp - 80]
        cmp byte[rdx + 18], 3
        jne obj2def_LBB0_153
        mov rdx, qword[rbp - 80]
        cmp byte[rdx + 34], 5
        jne obj2def_LBB0_153
        mov rsi, qword[rbp - 80]
        movzx edx, word[rsi + 32]
        movzx esi, word[rsi + 36]
        shl esi, 16
        lea edi, [rsi + rdx]
        dec edi
        cmp edi, ebx
        jae obj2def_LBB0_105
        or esi, edx
        cmp esi, eax
        jne obj2def_LBB0_153
        jmp obj2def_LBB0_105
obj2def_LBB0_151:
        cmp eax, ecx
        jbe obj2def_LBB0_299
        mov rax, qword[rbp - 80]
        movzx eax, word[rax + 12]
obj2def_LBB0_153:
        inc ecx
        mov dl, 1
obj2def_LBB0_154:
        mov esi, r15d
        mov rdi, qword[rbp - 64]
        mov byte[rdi + rsi], dl
        inc r15d
        xor edx, edx
        dec ecx
        jne obj2def_LBB0_154
        mov rdi, qword[rbp - 80]
        cmp dword[rdi], 0
        push 8
        pop rsi
        jne obj2def_LBB0_160
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx + 4]
        xor r12d, r12d
        cmp rcx, 4
        jb obj2def_LBB0_105
        cmp ecx, dword[rbp - 128]
        jae obj2def_LBB0_105
        mov rdx, qword[rbp - 112]
        cmp byte[rdx + rcx], 0
        je obj2def_LBB0_105
        mov rdx, qword[rbp - 112]
        lea rdi, [rdx + rcx]
        mov rdx, qword[rbp - 128]
        mov esi, edx
        sub esi, ecx
obj2def_LBB0_160:
        test eax, eax
        je obj2def_LBB0_141
        call is_table
        test eax, eax
        je obj2def_LBB0_141
        xor r12d, r12d
        cmp qword[rbp - 144], 0
        mov rax, qword[rbp - 80]
        mov qword[rbp - 144], rax
        je obj2def_LBB0_141
        jmp obj2def_LBB0_105
obj2def_LBB0_163:
        cmp dword[rdi + 28], 0
        jne obj2def_LBB0_105
        cmp dword[r13 + 32], 0
        jne obj2def_LBB0_105
        cmp dword[r13 + 36], 0
        jne obj2def_LBB0_105
        cmp dword[r13 + 40], 0
        jne obj2def_LBB0_105
        mov dword[coff_stride], 20
        mov ebx, dword[r13 + 44]
        mov dword[rbp - 56], 34404
        push 48
        pop rax
        push 52
        pop rdx
        push 20
        pop rcx
        mov dword[rbp - 120], ecx
        push 56
        jmp obj2def_LBB0_128
obj2def_LBB0_168:
        xor r12d, r12d
        cmp qword[rbp - 144], 0
        je obj2def_LBB0_105
        cmp r14d, -65536
        jne obj2def_LBB0_245
        mov rax, qword[rbp - 48]
        lea edi, [rax + 7]
        shr edi, 3
        call object_reserve
        mov qword[rbp - 48], rax
        test rax, rax
        jle obj2def_LBB0_105
        mov r15d, dword[coff_stride]
        mov ebx, dword[count]
        mov edx, dword[coff_head]
        mov rdi, qword[rbp - 48]
        xor esi, esi
        mov dword[rbp - 80], edx
        call claim
        test eax, eax
        je obj2def_LBB0_205
        imul ebx, r15d
        add ebx, dword[rbp - 128]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        mov edx, ebx
        call claim
        test eax, eax
        je obj2def_LBB0_205
        mov eax, dword[sections]
        mov qword[rbp - 128], rax
        mov rax, qword[section_headers]
        mov qword[rbp - 112], rax
        mov rax, qword[object]
        mov qword[rbp - 104], rax
        mov eax, dword[file_size]
        mov dword[rbp - 188], eax
        mov eax, dword[count]
        mov dword[rbp - 72], eax
        mov rax, qword[primary]
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 120], rax
obj2def_LBB0_174:
        mov rax, qword[rbp - 120]
        cmp rax, qword[rbp - 128]
        je obj2def_LBB0_244
        imul ecx, dword[rbp - 120], 40
        mov rax, qword[rbp - 112]
        mov edx, dword[rax + rcx + 36]
        mov dword[rbp - 96], edx
        mov edx, dword[rax + rcx + 16]
        mov qword[rbp - 64], rdx
        mov r15, rcx
        mov esi, dword[rax + rcx + 20]
        test esi, esi
        jne obj2def_LBB0_178
        cmp dword[rbp - 64], 0
        je obj2def_LBB0_178
        mov eax, dword[rbp - 96]
        and eax, 128
        je obj2def_LBB0_205
obj2def_LBB0_178:
        test esi, esi
        je obj2def_LBB0_180
        mov rdi, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        call claim
        test eax, eax
        je obj2def_LBB0_205
obj2def_LBB0_180:
        mov rdx, r15
        add rdx, qword[rbp - 112]
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 188]
        mov qword[rbp - 200], rdx
        mov ecx, dword[rbp - 80]
        lea r8, [rbp - 288]
        lea r9, [rbp - 132]
        call relocation_table
        test eax, eax
        je obj2def_LBB0_205
        mov eax, dword[rbp - 96]
        shr eax, 24
        and eax, 1
        mov r15d, dword[rbp - 288]
        imul esi, eax, -10
        add esi, r15d
        mov ebx, dword[rbp - 132]
        add eax, ebx
        imul edx, eax, 10
        mov rdi, qword[rbp - 48]
        call claim
        test eax, eax
        je obj2def_LBB0_205
        add r15, qword[rbp - 104]
        imul rax, rbx, 10
        xor ecx, ecx
obj2def_LBB0_183:
        cmp rax, rcx
        je obj2def_LBB0_197
        mov edx, ecx
        and edx, -2
        movzx edi, word[r15 + rdx + 8]
        test edi, edi
        je obj2def_LBB0_196
        mov esi, dword[r15 + rdx + 4]
        push 8
        pop r8
        cmp edi, 1
        je obj2def_LBB0_192
        cmp edi, 10
        je obj2def_LBB0_190
        cmp edi, 15
        jne obj2def_LBB0_191
        test rcx, rcx
        je obj2def_LBB0_205
        cmp word[r15 + rdx - 2], 14
        je obj2def_LBB0_196
        jmp obj2def_LBB0_205
obj2def_LBB0_190:
        push 2
        pop r8
        jmp obj2def_LBB0_192
obj2def_LBB0_191:
        xor r8d, r8d
        cmp di, 12
        setne r8b
        lea r8, [r8 + 2*r8]
        inc r8
obj2def_LBB0_192:
        cmp di, 16
        ja obj2def_LBB0_205
        cmp esi, dword[rbp - 72]
        jae obj2def_LBB0_205
        mov rdi, qword[rbp - 88]
        cmp byte[rdi + rsi], 0
        je obj2def_LBB0_205
        mov edx, dword[r15 + rdx]
        add r8, rdx
        cmp r8, qword[rbp - 64]
        ja obj2def_LBB0_205
obj2def_LBB0_196:
        add rcx, 10
        jmp obj2def_LBB0_183
obj2def_LBB0_197:
        mov rax, qword[rbp - 200]
        mov esi, dword[rax + 28]
        movzx eax, word[rax + 34]
        imul edx, eax, 6
        mov rdi, qword[rbp - 48]
        call claim
        test eax, eax
        je obj2def_LBB0_205
        inc qword[rbp - 120]
        jmp obj2def_LBB0_174
obj2def_LBB0_199:
        lea rax, [rdx - 1048577]
        cmp rax, -983297
        jb obj2def_LBB0_105
        mov dword[sections], edx
        mov eax, edx
obj2def_LBB0_201:
        mov edi, eax
        mov qword[rbp - 64], rdi
        shl rdi, 6
        cmp rcx, rdi
        jb obj2def_LBB0_105
        movzx eax, word[r13 + 62]
        mov rcx, qword[rbp - 56]
        mov esi, dword[rcx + 40]
        cmp eax, 65535
        je obj2def_LBB0_206
        cmp ax, -257
        ja obj2def_LBB0_105
        test esi, esi
        mov esi, eax
        je obj2def_LBB0_207
        jmp obj2def_LBB0_105
obj2def_LBB0_205:
        mov rdi, qword[rbp - 48]
        call object_free
        jmp obj2def_LBB0_105
obj2def_LBB0_206:
        cmp esi, 65280
        jb obj2def_LBB0_105
obj2def_LBB0_207:
        cmp esi, dword[rbp - 64]
        jae obj2def_LBB0_105
        xor eax, eax
        mov qword[rbp - 72], rax
        push 1
        pop r8
        push 64
        pop r9
        xor ecx, ecx
obj2def_LBB0_209:
        cmp rdi, r9
        je obj2def_LBB0_225
        mov r10d, r9d
        and r10d, -64
        mov rax, qword[rbp - 56]
        mov edx, dword[rax + r10 + 4]
        cmp edx, 8
        je obj2def_LBB0_224
        add r10, qword[rbp - 56]
        mov r11, qword[r10 + 24]
        xor r12d, r12d
        mov rbx, r15
        sub rbx, r11
        jb obj2def_LBB0_105
        mov rax, qword[r10 + 32]
        cmp rbx, rax
        jb obj2def_LBB0_105
        cmp edx, 18
        je obj2def_LBB0_219
        cmp edx, 2
        jne obj2def_LBB0_224
        cmp dword[rbp - 72], 0
        jne obj2def_LBB0_105
        xor r12d, r12d
        xor edx, edx
        push 24
        pop rbx
        div rbx
        test r11b, 7
        jne obj2def_LBB0_105
        cmp qword[r10 + 56], 24
        jne obj2def_LBB0_105
        mov eax, r8d
        mov qword[rbp - 72], rax
        test rdx, rdx
        je obj2def_LBB0_224
        jmp obj2def_LBB0_105
obj2def_LBB0_219:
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
obj2def_LBB0_224:
        add r9, 64
        inc r8d
        jmp obj2def_LBB0_209
obj2def_LBB0_225:
        test esi, esi
        je obj2def_LBB0_231
        shl esi, 6
        xor r12d, r12d
        mov rax, qword[rbp - 56]
        cmp dword[rax + rsi + 4], 3
        jne obj2def_LBB0_105
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + rsi + 32]
        test rax, rax
        je obj2def_LBB0_105
        mov rdx, qword[rbp - 56]
        mov rdx, qword[rdx + rsi + 24]
        cmp byte[r13 + rdx], 0
        jne obj2def_LBB0_105
        add rdx, r13
        cmp byte[rdx + rax - 1], 0
        jne obj2def_LBB0_105
        cmp dword[rbp - 72], 0
        jne obj2def_LBB0_232
        jmp obj2def_LBB0_105
obj2def_LBB0_231:
        cmp dword[rbp - 72], 0
        je obj2def_LBB0_299
obj2def_LBB0_232:
        mov rax, qword[rbp - 72]
        mov esi, eax
        shl esi, 6
        add rsi, qword[rbp - 56]
        xor r12d, r12d
        cmp dword[rbp - 64], eax
        cmovbe rsi, r12
        mov eax, dword[rsi + 40]
        test eax, eax
        je obj2def_LBB0_105
        cmp dword[rbp - 64], eax
        jbe obj2def_LBB0_105
        shl eax, 6
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + rax + 4], 3
        jne obj2def_LBB0_105
        mov rdx, qword[rbp - 56]
        mov rdx, qword[rdx + rax + 32]
        test rdx, rdx
        je obj2def_LBB0_105
        mov r15, rdx
        mov rdx, qword[rbp - 56]
        mov rax, qword[rdx + rax + 24]
        cmp byte[r13 + rax], 0
        jne obj2def_LBB0_105
        mov rdx, r13
        add rdx, rax
        lea eax, [r15 - 1]
        mov qword[rbp - 120], rdx
        cmp byte[rdx + rax], 0
        jne obj2def_LBB0_105
        mov rax, qword[rsi + 24]
        add rax, r13
        mov qword[rbp - 88], rax
        mov qword[symbols], rax
        mov rax, qword[rsi + 32]
        xor r12d, r12d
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
        je obj2def_LBB0_256
        mov rdx, qword[rbp - 72]
        cmp dword[rcx + 40], edx
        jne obj2def_LBB0_105
        mov edx, eax
        shl rdx, 2
        cmp qword[rcx + 32], rdx
        jne obj2def_LBB0_105
        mov rdx, qword[rcx + 24]
        add rdx, r13
        mov rcx, rdx
        mov qword[rbp - 80], rdx
        mov qword[section_indices], rdx
        jmp obj2def_LBB0_257
obj2def_LBB0_244:
        mov rdi, qword[rbp - 48]
        call object_free
obj2def_LBB0_245:
        mov rdi, qword[rbp - 144]
        call coff_section
        test rax, rax
        je obj2def_LBB0_105
        mov r15, rax
        mov rax, qword[rbp - 144]
        mov eax, dword[rax + 8]
        mov ebx, dword[r15 + 16]
        mov qword[rbp - 48], rax
        cmp ebx, eax
        jbe obj2def_LBB0_105
        mov rdi, qword[object]
        mov esi, dword[file_size]
        mov ecx, dword[coff_head]
        mov qword[rbp - 64], rdi
        mov rdx, r15
        lea r8, [rbp - 288]
        lea r9, [rbp - 132]
        call relocation_table
        test eax, eax
        je obj2def_LBB0_105
        mov eax, dword[r15 + 20]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        add rdi, rcx
        add rdi, rax
        sub ebx, ecx
        xor eax, eax
        cmp dword[rbp - 56], 332
        setne al
        lea edx, [4*rax + 4]
        mov esi, ebx
        call begin_table
        test eax, eax
        je obj2def_LBB0_105
        mov eax, dword[rbp - 132]
        mov ebx, dword[rbp - 288]
        imul r15, rax, 10
        xor r12d, r12d
obj2def_LBB0_250:
        cmp r15, r12
        je obj2def_LBB0_300
        mov rax, qword[object]
        add rax, rbx
        mov ecx, r12d
        and ecx, -2
        lea rdi, [rax + rcx]
        mov edx, dword[rcx + rax + 4]
        cmp edx, dword[count]
        jae obj2def_LBB0_254
        mov rsi, qword[primary]
        cmp byte[rsi + rdx], 0
        je obj2def_LBB0_254
        movzx edx, word[rdi + 8]
        xor esi, esi
        cmp dword[width], 4
        sete sil
        lea esi, [rsi + 4*rsi]
        inc esi
        cmp esi, edx
        sete dl
        jmp obj2def_LBB0_255
obj2def_LBB0_254:
        xor edx, edx
obj2def_LBB0_255:
        mov esi, dword[rcx + rax]
        movzx ecx, dl
        mov rdx, qword[rbp - 48]
        call reference
        add r12, 10
        jmp obj2def_LBB0_250
obj2def_LBB0_256:
        xor ecx, ecx
        mov qword[rbp - 80], rcx
obj2def_LBB0_257:
        mov eax, eax
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 48], rax
        mov dword[rbp - 104], 0
        xor eax, eax
        mov qword[rbp - 96], rax
obj2def_LBB0_258:
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 112]
        je obj2def_LBB0_277
        xor r12d, r12d
        mov ecx, 0
        cmp qword[rbp - 80], 0
        je obj2def_LBB0_261
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx + rax]
obj2def_LBB0_261:
        imul ebx, dword[rbp - 48], 24
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + rbx]
        cmp r15d, eax
        jbe obj2def_LBB0_105
        mov rdx, qword[rbp - 88]
        movzx edx, word[rdx + rbx + 6]
        cmp qword[rbp - 48], 0
        jne obj2def_LBB0_264
        test dx, dx
        jne obj2def_LBB0_105
obj2def_LBB0_264:
        cmp edx, 65535
        je obj2def_LBB0_270
        test ecx, ecx
        jne obj2def_LBB0_105
        lea ecx, [rdx - 65523]
        cmp ecx, -3
        ja obj2def_LBB0_272
        cmp dx, -256
        setae sil
        cmp dword[rbp - 64], edx
        setbe cl
        or cl, sil
        jne obj2def_LBB0_269
        test dx, dx
        jne obj2def_LBB0_272
obj2def_LBB0_269:
        test cl, cl
        je obj2def_LBB0_276
        jmp obj2def_LBB0_105
obj2def_LBB0_270:
        cmp ecx, 65280
        jb obj2def_LBB0_105
        cmp ecx, dword[rbp - 64]
        jae obj2def_LBB0_105
obj2def_LBB0_272:
        mov rdi, rax
        add rdi, qword[rbp - 120]
        mov esi, r15d
        sub esi, eax
        call is_table
        test eax, eax
        je obj2def_LBB0_276
        mov rdi, qword[rbp - 48]
        call elf_symbol_section
        mov dword[rbp - 104], eax
        cmp qword[rbp - 96], 0
        jne obj2def_LBB0_105
        cmp dword[rbp - 104], 0
        je obj2def_LBB0_105
        add rbx, qword[rbp - 88]
        mov qword[rbp - 96], rbx
obj2def_LBB0_276:
        inc qword[rbp - 48]
        jmp obj2def_LBB0_258
obj2def_LBB0_277:
        cmp qword[rbp - 96], 0
        je obj2def_LBB0_299
        cmp dword[rbp - 104], 0
        je obj2def_LBB0_299
        mov eax, dword[rbp - 104]
        cmp dword[rbp - 64], eax
        jbe obj2def_LBB0_299
        mov eax, dword[rbp - 104]
        shl eax, 6
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rax + 4], 1
        jne obj2def_LBB0_299
        mov rcx, qword[rbp - 96]
        mov rsi, qword[rcx + 8]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + rax + 32]
        mov rdx, rsi
        mov qword[rbp - 64], rsi
        sub rcx, rsi
        jbe obj2def_LBB0_299
        mov rdx, qword[rbp - 96]
        mov rsi, qword[rdx + 16]
        mov edx, ecx
        cmp rsi, rdx
        ja obj2def_LBB0_299
        test rsi, rsi
        cmove esi, ecx
        mov ecx, dword[rbp - 64]
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rdx + rax + 24]
        add rdi, r13
        add rdi, rcx
        push 8
        pop rdx
        call begin_table
        test eax, eax
        je obj2def_LBB0_299
        push 1
        pop rax
        mov qword[rbp - 56], rax
obj2def_LBB0_285:
        mov eax, dword[sections]
        cmp qword[rbp - 56], rax
        jae obj2def_LBB0_300
        mov rcx, qword[section_headers]
        mov rbx, qword[rbp - 56]
        shl ebx, 6
        mov eax, dword[rbp - 104]
        mov qword[rbp - 48], rcx
        cmp dword[rcx + rbx + 44], eax
        jne obj2def_LBB0_289
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rbx + 4]
        cmp eax, 4
        je obj2def_LBB0_290
        cmp eax, 9
        je obj2def_LBB0_299
obj2def_LBB0_289:
        inc qword[rbp - 56]
        jmp obj2def_LBB0_285
obj2def_LBB0_290:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + rbx + 40], eax
        jne obj2def_LBB0_299
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 56], 24
        jne obj2def_LBB0_299
        mov rax, qword[rbp - 48]
        mov rcx, qword[rax + rbx + 32]
        xor r12d, r12d
        mov rax, rcx
        xor edx, edx
        push 24
        pop rsi
        div rsi
        test rdx, rdx
        jne obj2def_LBB0_105
        mov r12, qword[object]
        mov rax, qword[rbp - 48]
        add r12, qword[rax + rbx + 24]
        xor r15d, r15d
obj2def_LBB0_294:
        mov r15d, r15d
        cmp rcx, r15
        jbe obj2def_LBB0_289
        xor eax, eax
        cmp dword[r12 + r15 + 8], 1
        jne obj2def_LBB0_298
        mov ecx, dword[r12 + r15 + 12]
        test ecx, ecx
        je obj2def_LBB0_298
        cmp ecx, dword[count]
        setb al
obj2def_LBB0_298:
        lea rdi, [r12 + r15]
        mov rsi, qword[r12 + r15]
        movzx ecx, al
        mov rdx, qword[rbp - 64]
        call reference
        add r15d, 24
        mov rax, qword[rbp - 48]
        mov rcx, qword[rax + rbx + 32]
        jmp obj2def_LBB0_294
obj2def_LBB0_299:
        xor r12d, r12d
        jmp obj2def_LBB0_105
obj2def_LBB0_300:
        xor eax, eax
        mov qword[rbp - 48], rax
obj2def_LBB0_301:
        mov eax, dword[slots]
        xor r12d, r12d
        cmp qword[rbp - 48], rax
        jae obj2def_LBB0_105
        mov rax, qword[rows]
        mov ebx, dword[width]
        mov rcx, qword[rbp - 48]
        imul ecx, ebx
        cmp ebx, 4
        jne obj2def_LBB0_304
        mov edx, dword[rax + rcx]
        mov qword[rbp - 72], rdx
        mov eax, dword[rax + rcx + 4]
        jmp obj2def_LBB0_305
obj2def_LBB0_304:
        mov rdx, qword[rax + rcx]
        mov qword[rbp - 72], rdx
        mov rax, qword[rax + rcx + 8]
obj2def_LBB0_305:
        mov qword[rbp - 88], rax
        mov rax, qword[refs]
        mov rcx, qword[rbp - 48]
        mov r15d, dword[rax + 4*rcx]
        mov eax, dword[rax + 4*rcx + 4]
        mov dword[rbp - 56], eax
        test r15, r15
        jne obj2def_LBB0_309
        cmp dword[rbp - 56], 0
        jne obj2def_LBB0_309
        cmp qword[rbp - 72], 0
        jne obj2def_LBB0_309
        cmp qword[rbp - 88], 0
        je obj2def_LBB0_328
obj2def_LBB0_309:
        lea eax, [r15 + 1]
        cmp eax, 2
        jb obj2def_LBB0_105
        cmp dword[rbp - 56], -1
        je obj2def_LBB0_105
        mov rax, qword[object]
        mov qword[rbp - 64], rax
        cmp r14d, 1179403647
        jne obj2def_LBB0_317
        mov rax, qword[rbp - 64]
        mov edi, dword[rax + r15 + 12]
        mov rax, qword[symbols]
        mov qword[rbp - 72], rax
        mov ebx, edi
        call elf_symbol_section
        test eax, eax
        je obj2def_LBB0_105
        cmp dword[sections], eax
        jbe obj2def_LBB0_105
        mov rdx, qword[section_headers]
        test rdx, rdx
        je obj2def_LBB0_105
        shl eax, 6
        cmp dword[rdx + rax + 4], 1
        jne obj2def_LBB0_105
        imul esi, ebx, 24
        mov rcx, qword[rdx + rax + 24]
        mov edx, dword[rdx + rax + 32]
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + rsi + 8]
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rsi + r15 + 16]
        jmp obj2def_LBB0_319
obj2def_LBB0_317:
        mov rax, qword[rbp - 64]
        mov r15d, dword[rax + r15 + 4]
        imul r15d, dword[coff_stride]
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
obj2def_LBB0_319:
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
        jne obj2def_LBB0_327
        cmp qword[rbp - 88], 0
        jne obj2def_LBB0_327
        cmp qword[rbp - 48], 0
        jne obj2def_LBB0_105
        cmp dword[width], 4
        jne obj2def_LBB0_105
        mov rdi, rbx
        lea rsi, [obj2def_L_str_25]
        call same
        test eax, eax
        je obj2def_LBB0_105
obj2def_LBB0_327:
        add qword[rbp - 48], 2
        jmp obj2def_LBB0_301
obj2def_LBB0_328:
        xor r12d, r12d
        cmp dword[rbp - 48], 0
        setne r12b
        jmp obj2def_LBB0_105
obj2def_LBB0_329:
        mov rdi, qword[rbp - 208]
        call object_free
        jmp obj2def_LBB0_334
obj2def_LBB0_330:
        lea rdi, [obj2def_L_str_12]
        call print
obj2def_LBB0_331:
        lea rdi, [obj2def_L_str_13]
        call print
        xor ebx, ebx
        jmp obj2def_LBB0_334
obj2def_LBB0_332:
        lea rdi, [obj2def_L_str_9]
obj2def_LBB0_333:
        call print
        push 1
        pop rbx
obj2def_LBB0_334:
        mov eax, ebx
        add rsp, 248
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
        cmp dword[coff_stride], 20
        jne obj2def_LBB11_2
        mov ecx, dword[rdi + 12]
        jmp obj2def_LBB11_3
obj2def_LBB11_2:
        movzx ecx, word[rdi + 12]
obj2def_LBB11_3:
        lea eax, [rcx - 1]
        cmp eax, dword[sections]
        jae obj2def_LBB11_4
        push rbp
        mov rbp, rsp
        mov rax, qword[section_headers]
        imul edx, ecx, 40
        add edx, -40
        mov ecx, dword[rax + rdx + 20]
        cmp ecx, dword[coff_head]
        jae obj2def_LBB11_8
        xor eax, eax
        jmp obj2def_LBB11_9
obj2def_LBB11_4:
        xor eax, eax
        ret
obj2def_LBB11_8:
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
obj2def_LBB11_9:
        pop rbp
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne obj2def_LBB12_1
        test ebx, ebx
        je obj2def_LBB12_13
obj2def_LBB12_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb obj2def_LBB12_15
        sub esi, r11d
        jb obj2def_LBB12_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe obj2def_LBB12_14
        jmp obj2def_LBB12_15
obj2def_LBB12_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne obj2def_LBB12_15
        cmp r11d, ecx
        jb obj2def_LBB12_15
        test dl, dl
        jne obj2def_LBB12_15
        cmp eax, 10
        jb obj2def_LBB12_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb obj2def_LBB12_15
        cmp dword[rdi + r11 + 4], 0
        jne obj2def_LBB12_15
        cmp word[rdi + r11 + 8], 0
        jne obj2def_LBB12_15
        dec ebx
        add r11d, 10
        jmp obj2def_LBB12_9
obj2def_LBB12_13:
        xor ebx, ebx
obj2def_LBB12_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
obj2def_LBB12_15:
        mov eax, r10d
        pop rbx
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je obj2def_LBB13_3
        mov ecx, dword[file_size]
        cmp ecx, esi
        jb obj2def_LBB13_2
        mov r8d, esi
        mov r9d, edx
        sub rcx, r8
        cmp rcx, r9
        jb obj2def_LBB13_2
        push rbp
        mov rbp, rsp
        push rbx
        push 8
        pop r10
        push -1
        pop r11
obj2def_LBB13_6:
        test edx, edx
        je obj2def_LBB13_9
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
        jne obj2def_LBB13_8
        or bl, r9b
        mov byte[rdi + rcx], bl
        add esi, r8d
        sub edx, r8d
        jmp obj2def_LBB13_6
obj2def_LBB13_2:
        xor eax, eax
obj2def_LBB13_3:
        ret
obj2def_LBB13_8:
        xor eax, eax
obj2def_LBB13_9:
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
        align 4
coff_stride:
        rb 4
        align 4
coff_head:
        rb 4
end virtual
