; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        test rdi, rdi
        je obj2def_LBB0_150
        mov dl, byte[rdi]
        test dl, dl
        je obj2def_LBB0_150
        xor r12d, r12d
        lea rax, [arguments]
        push 1
        pop r14
        xor ecx, ecx
        xor esi, esi
obj2def_LBB0_3:
        test dl, dl
        je obj2def_LBB0_23
        lea r8, [rax + rsi]
        jmp obj2def_LBB0_5
obj2def_LBB0_152:
        mov dl, byte[rdi + 1]
        inc rdi
obj2def_LBB0_5:
        cmp dl, 9
        je obj2def_LBB0_152
        movzx r9d, dl
        cmp r9d, 32
        je obj2def_LBB0_152
        test r9d, r9d
        je obj2def_LBB0_23
        xor r10d, r10d
        mov r9, rsi
obj2def_LBB0_9:
        test dl, dl
        je obj2def_LBB0_20
        test r10d, r10d
        je obj2def_LBB0_11
        cmp dl, 34
        jne obj2def_LBB0_14
        jmp obj2def_LBB0_18
obj2def_LBB0_11:
        cmp dl, 34
        je obj2def_LBB0_18
        movzx r11d, dl
        cmp r11d, 9
        je obj2def_LBB0_20
        cmp r11d, 32
        je obj2def_LBB0_20
obj2def_LBB0_14:
        cmp dl, 32
        jb obj2def_LBB0_151
        cmp r9, 4094
        jg obj2def_LBB0_151
        mov byte[r9 + rax], dl
        inc r9
        jmp obj2def_LBB0_19
obj2def_LBB0_18:
        xor r10d, 1
obj2def_LBB0_19:
        mov dl, byte[rdi + 1]
        inc rdi
        jmp obj2def_LBB0_9
obj2def_LBB0_20:
        test r10d, r10d
        jne obj2def_LBB0_151
        cmp r9, rsi
        je obj2def_LBB0_151
        mov byte[r9 + rax], 0
        inc r9
        lea rdx, [paths]
        mov qword[rdx + 8*rcx], r8
        inc rcx
        mov dl, byte[rdi]
        inc r12d
        mov rsi, r9
        jmp obj2def_LBB0_3
obj2def_LBB0_23:
        test ecx, ecx
        js obj2def_LBB0_151
        and r12d, 2147483647
        shl r12, 3
        xor r15d, r15d
        lea rbx, [obj2def_L_str]
        mov dword[rbp - 52], 0
        xor r14d, r14d
obj2def_LBB0_25:
        mov eax, r14d
        mov qword[rbp - 80], rax
        cmp r12, r15
        je obj2def_LBB0_35
        lea rax, [paths]
        mov r13, qword[r15 + rax]
        mov rdi, r13
        mov rsi, rbx
        call same
        test eax, eax
        jne obj2def_LBB0_150
        mov rdi, r13
        lea rsi, [obj2def_L_str_1]
        call same
        test eax, eax
        jne obj2def_LBB0_150
        mov rdi, r13
        lea rsi, [obj2def_L_str_2]
        call same
        test eax, eax
        jne obj2def_LBB0_150
        mov rdi, r13
        lea rsi, [obj2def_L_str_3]
        call same
        test eax, eax
        jne obj2def_LBB0_30
        mov rdi, r13
        lea rsi, [obj2def_L_str_4]
        call same
        test eax, eax
        jne obj2def_LBB0_30
        mov rdi, r13
        lea rsi, [obj2def_L_str_5]
        call same
        test eax, eax
        je obj2def_LBB0_33
obj2def_LBB0_30:
        push 1
        pop rax
        mov dword[rbp - 52], eax
obj2def_LBB0_34:
        add r15, 8
        jmp obj2def_LBB0_25
obj2def_LBB0_33:
        inc r14d
        lea rax, [paths]
        mov rcx, qword[rbp - 80]
        mov qword[rax + 8*rcx], r13
        jmp obj2def_LBB0_34
obj2def_LBB0_35:
        test r14d, r14d
        je obj2def_LBB0_150
        xor ebx, ebx
        xor r14d, r14d
obj2def_LBB0_37:
        cmp rbx, qword[rbp - 80]
        je obj2def_LBB0_151
        mov dword[rbp - 56], r14d
        lea rax, [paths]
        mov r13, qword[rax + 8*rbx]
        mov rdi, r13
        call length
        lea ecx, [rax - 4096]
        cmp ecx, -4091
        jb obj2def_LBB0_147
        mov r14d, eax
        cmp byte[r13 + r14 - 4], 46
        jne obj2def_LBB0_147
        cmp byte[r13 + r14 - 5], 47
        je obj2def_LBB0_147
        xor eax, eax
        lea rdx, [destination]
obj2def_LBB0_42:
        cmp r14, rax
        je obj2def_LBB0_43
        mov cl, byte[r13 + rax]
        mov byte[rax + rdx], cl
        inc rax
        jmp obj2def_LBB0_42
obj2def_LBB0_43:
        lea r15, [rdx + r14]
        mov byte[r14 + rdx], 0
        lea r12d, [r14 - 3]
        mov rax, r12
obj2def_LBB0_44:
        cmp rax, r14
        jae obj2def_LBB0_45
        or byte[rax + rdx], 32
        inc rax
        jmp obj2def_LBB0_44
obj2def_LBB0_45:
        add r15, -3
        mov rdi, r15
        lea rsi, [obj2def_L_str_9]
        call same
        mov dword[rbp - 48], eax
        test eax, eax
        jne obj2def_LBB0_47
        mov rdi, r15
        lea rsi, [obj2def_L_str_10]
        call same
        test eax, eax
        je obj2def_LBB0_147
obj2def_LBB0_47:
        lea rcx, [destination]
        mov byte[r12 + rcx], 100
        lea eax, [r14 - 2]
        mov byte[rax + rcx], 101
        dec r14d
        mov byte[r14 + rcx], 102
        and dword[used], 0
        lea rdi, [obj2def_L_str_11]
        call append
        test eax, eax
        je obj2def_LBB0_147
        mov rdi, r13
        call append
        test eax, eax
        je obj2def_LBB0_147
        lea rdi, [obj2def_L_str_12]
        call append
        test eax, eax
        je obj2def_LBB0_147
        cmp dword[rbp - 48], 0
        je obj2def_LBB0_57
        mov rdi, r13
        call lib_open
        test rax, rax
        js obj2def_LBB0_147
        mov r14, rax
        xor r15d, r15d
obj2def_LBB0_53:
        mov rdi, r14
        mov esi, r15d
        lea rdx, [rbp - 160]
        call lib_name
        mov r13, rax
        test rax, rax
        js obj2def_LBB0_146
        je obj2def_LBB0_56
        lea rdi, [rbp - 160]
        push 64
        pop rsi
        call emit_name
        test eax, eax
        je obj2def_LBB0_146
obj2def_LBB0_56:
        inc r15d
        jmp obj2def_LBB0_53
obj2def_LBB0_146:
        mov rdi, r14
        call lib_close
        cmp r13, -3
        jne obj2def_LBB0_147
obj2def_LBB0_142:
        mov edx, dword[used]
        lea rdi, [destination]
        lea rsi, [output]
        call save_output
        test rax, rax
        js obj2def_LBB0_147
        cmp dword[rbp - 52], 0
        je obj2def_LBB0_144
        lea rdi, [obj2def_L_str_13]
        call print
        lea rdi, [destination]
        mov r14d, dword[rbp - 56]
        jmp obj2def_LBB0_148
obj2def_LBB0_57:
        mov edx, 1048576
        mov rdi, r13
        lea rsi, [object]
        call load_bounded
        test rax, rax
        js obj2def_LBB0_147
        mov r12, rax
        mov dword[file_size], r12d
        cmp r12d, 20
        jb obj2def_LBB0_147
        cmp word[object], -31132
        jne obj2def_LBB0_147
        cmp word[object+16], 0
        jne obj2def_LBB0_147
        movzx ecx, word[object+2]
        mov dword[sections], ecx
        mov edx, dword[object+8]
        mov eax, dword[object+12]
        imul r14d, ecx, 40
        add r14d, 20
        cmp edx, r14d
        setb cl
        cmp eax, 58255
        setae sil
        or sil, cl
        je obj2def_LBB0_62
obj2def_LBB0_147:
        lea rdi, [obj2def_L_str_6]
        call print
        lea rax, [paths]
        mov rdi, qword[rax + 8*rbx]
        push 1
        pop r14
obj2def_LBB0_148:
        call print
        lea rdi, [obj2def_L_str_7]
        call print
obj2def_LBB0_149:
        inc rbx
        jmp obj2def_LBB0_37
obj2def_LBB0_62:
        mov ecx, r12d
        sub ecx, edx
        jb obj2def_LBB0_147
        mov r15d, eax
        imul rax, r15, 18
        lea esi, [rax + 4]
        cmp esi, ecx
        ja obj2def_LBB0_147
        lea rcx, [object]
        lea r13, [rcx + rdx]
        mov qword[symbols], r13
        mov ecx, dword[rax + r13]
        cmp ecx, 4
        jb obj2def_LBB0_147
        add edx, eax
        mov esi, r12d
        sub esi, edx
        jb obj2def_LBB0_147
        cmp ecx, esi
        ja obj2def_LBB0_147
        add rax, r13
        xor edi, edi
        xor r11d, r11d
obj2def_LBB0_68:
        mov qword[rbp - 48], r11
        mov edx, edi
        cmp edi, r15d
        jae obj2def_LBB0_94
        imul esi, edx, 18
        movzx r8d, byte[r13 + rsi + 17]
        mov edi, r15d
        sub edi, edx
        cmp edi, r8d
        jbe obj2def_LBB0_147
        add rsi, r13
        inc r8d
        mov r9b, 1
        mov edi, edx
        lea r11, [primary]
obj2def_LBB0_71:
        mov r10d, edi
        mov byte[r10 + r11], r9b
        inc edi
        xor r9d, r9d
        dec r8d
        jne obj2def_LBB0_71
        mov r10d, dword[rsi]
        test r10d, r10d
        je obj2def_LBB0_73
        cmp word[rsi + 12], 0
        mov r11, qword[rbp - 48]
        push 8
        pop r9
        mov r8, rsi
        je obj2def_LBB0_68
        jmp obj2def_LBB0_86
obj2def_LBB0_73:
        mov r8d, dword[rsi + 4]
        cmp r8, 4
        jb obj2def_LBB0_147
        cmp ecx, r8d
        jbe obj2def_LBB0_147
        mov r10d, r8d
        add r8, rax
        mov r9d, ecx
        sub r9d, r10d
        mov r10d, 4096
        cmp r9d, r10d
        mov r10d, 4096
        cmovb r10d, r9d
        xor r11d, r11d
obj2def_LBB0_76:
        cmp r10, r11
        je obj2def_LBB0_80
        cmp byte[r8 + r11], 0
        je obj2def_LBB0_79
        inc r11
        jmp obj2def_LBB0_76
obj2def_LBB0_79:
        mov r10d, r11d
obj2def_LBB0_80:
        test r10d, r10d
        je obj2def_LBB0_94
        cmp r10d, r9d
        je obj2def_LBB0_94
        cmp r10d, 4096
        je obj2def_LBB0_94
        cmp word[rsi + 12], 0
        mov r11, qword[rbp - 48]
        je obj2def_LBB0_68
        mov r10b, byte[r8]
obj2def_LBB0_86:
        xor r11d, r11d
        cmp r10b, 95
        sete r11b
        add r8, r11
        sub r9d, r11d
        mov r11, qword[rbp - 48]
        cmp r9d, 7
        jb obj2def_LBB0_68
        je obj2def_LBB0_89
        cmp byte[r8 + 7], 0
        mov r11, qword[rbp - 48]
        jne obj2def_LBB0_68
obj2def_LBB0_89:
        xor r9d, r9d
obj2def_LBB0_90:
        cmp r9, 7
        je obj2def_LBB0_93
        movzx r10d, byte[r8 + r9]
        lea r11, [obj2def_L_str_14]
        movsx r11d, byte[r9 + r11]
        inc r9
        cmp r10d, r11d
        je obj2def_LBB0_90
        mov r11, qword[rbp - 48]
        jmp obj2def_LBB0_68
obj2def_LBB0_93:
        mov r11, rsi
        cmp qword[rbp - 48], 0
        je obj2def_LBB0_68
obj2def_LBB0_94:
        cmp edx, r15d
        jb obj2def_LBB0_147
        cmp qword[rbp - 48], 0
        je obj2def_LBB0_147
        mov rdi, qword[rbp - 48]
        call section_of
        mov qword[rbp - 72], rax
        test rax, rax
        je obj2def_LBB0_147
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 8]
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 16]
        cmp eax, ecx
        jbe obj2def_LBB0_147
        mov r9, rax
        mov rax, qword[rbp - 72]
        mov esi, dword[rax + 24]
        movzx edi, word[rax + 32]
        test byte[rax + 39], 1
        jne obj2def_LBB0_99
        test edi, edi
        je obj2def_LBB0_111
obj2def_LBB0_107:
        cmp esi, r14d
        jb obj2def_LBB0_147
        sub r12d, esi
        jb obj2def_LBB0_147
        mov eax, r12d
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp edi, eax
        ja obj2def_LBB0_147
        jmp obj2def_LBB0_112
obj2def_LBB0_144:
        mov r14d, dword[rbp - 56]
        jmp obj2def_LBB0_149
obj2def_LBB0_99:
        mov eax, r12d
        sub eax, esi
        setb dl
        cmp edi, 65535
        jne obj2def_LBB0_147
        cmp esi, r14d
        jb obj2def_LBB0_147
        test dl, dl
        jne obj2def_LBB0_147
        cmp eax, 10
        jb obj2def_LBB0_147
        lea rax, [object]
        mov edi, dword[rsi + rax]
        cmp edi, 65536
        jb obj2def_LBB0_147
        lea rax, [object]
        cmp dword[rsi + rax + 4], 0
        jne obj2def_LBB0_147
        lea rax, [object]
        cmp word[rsi + rax + 8], 0
        jne obj2def_LBB0_147
        dec edi
        add esi, 10
        jmp obj2def_LBB0_107
obj2def_LBB0_111:
        xor edi, edi
obj2def_LBB0_112:
        sub r9d, ecx
        shr r9d, 4
        mov eax, 4097
        cmp r9d, eax
        cmovb eax, r9d
        mov edx, 4097
        cmp r9, rdx
        cmovae r9, rdx
        mov qword[rbp - 88], r9
        lea edx, [8*r9]
        xor r8d, r8d
obj2def_LBB0_113:
        cmp rdx, r8
        je obj2def_LBB0_114
        lea r9, [refs]
        and dword[r8 + r9], 0
        add r8, 4
        jmp obj2def_LBB0_113
obj2def_LBB0_114:
        mov edx, esi
        lea rsi, [object]
        add rsi, rdx
        shl eax, 4
        mov edi, edi
        imul rdi, rdi, 10
        xor r8d, r8d
obj2def_LBB0_115:
        cmp rdi, r8
        je obj2def_LBB0_116
        mov r9d, r8d
        and r9d, -2
        lea r10, [rdx + r9]
        lea r11, [object]
        mov r11d, dword[r11 + r10]
        sub r11d, ecx
        cmp r11d, eax
        jae obj2def_LBB0_140
        mov r10d, r11d
        shr r10d, 3
        mov r10d, r10d
        test r11b, 7
        jne obj2def_LBB0_138
        mov r11d, dword[rsi + r9 + 4]
        cmp r11d, r15d
        jae obj2def_LBB0_138
        lea r14, [primary]
        cmp byte[r11 + r14], 0
        je obj2def_LBB0_138
        lea r14, [refs]
        cmp dword[r14 + 4*r10], 0
        jne obj2def_LBB0_138
        cmp word[rsi + r9 + 8], 1
        jne obj2def_LBB0_138
        inc r11d
        lea r9, [refs]
        mov dword[r9 + 4*r10], r11d
        jmp obj2def_LBB0_140
obj2def_LBB0_138:
        lea r9, [refs]
        or dword[r9 + 4*r10], -1
obj2def_LBB0_140:
        add r8, 10
        jmp obj2def_LBB0_115
obj2def_LBB0_116:
        lea rax, [object]
        add rax, rcx
        add rax, 8
        mov qword[rbp - 64], rax
        xor r12d, r12d
obj2def_LBB0_117:
        cmp qword[rbp - 88], r12
        je obj2def_LBB0_147
        mov rax, qword[rbp - 72]
        mov ecx, dword[rax + 20]
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + rcx - 8]
        mov qword[rbp - 48], rax
        lea rdx, [refs]
        mov eax, dword[rdx + 8*r12]
        mov edx, dword[rdx + 8*r12 + 4]
        test eax, eax
        jne obj2def_LBB0_122
        test edx, edx
        jne obj2def_LBB0_122
        cmp qword[rbp - 48], 0
        jne obj2def_LBB0_122
        mov rsi, qword[rbp - 64]
        cmp qword[rsi + rcx], 0
        je obj2def_LBB0_141
obj2def_LBB0_122:
        test eax, eax
        je obj2def_LBB0_147
        cmp eax, r15d
        ja obj2def_LBB0_147
        cmp edx, r15d
        ja obj2def_LBB0_147
        test edx, edx
        jne obj2def_LBB0_127
        mov rdx, qword[rbp - 64]
        cmp qword[rdx + rcx], 0
        je obj2def_LBB0_147
obj2def_LBB0_127:
        imul r14d, eax, 18
        add r14d, -18
        add r14, r13
        mov rdi, r14
        call section_of
        test rax, rax
        je obj2def_LBB0_147
        mov ecx, dword[r14 + 8]
        mov esi, dword[rax + 16]
        mov edx, esi
        sub edx, ecx
        jbe obj2def_LBB0_147
        cmp qword[rbp - 48], rdx
        jae obj2def_LBB0_147
        add ecx, dword[rbp - 48]
        mov eax, dword[rax + 20]
        lea rdx, [object]
        add rax, rdx
        lea rdi, [rcx + rax]
        sub esi, ecx
        call emit_name
        test eax, eax
        je obj2def_LBB0_147
        inc r12
        add qword[rbp - 64], 16
        jmp obj2def_LBB0_117
obj2def_LBB0_141:
        test r12, r12
        jne obj2def_LBB0_142
        jmp obj2def_LBB0_147
obj2def_LBB0_150:
        call usage
        xor r14d, r14d
obj2def_LBB0_151:
        mov eax, r14d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [obj2def_L_str_8]
        pop rbp
        jmp print
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
obj2def_LBB2_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je obj2def_LBB2_4
        cmp cl, dl
        jne obj2def_LBB2_4
        inc rax
        jmp obj2def_LBB2_1
obj2def_LBB2_4:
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
obj2def_LBB3_1:
        test r14, r14
        je obj2def_LBB3_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg obj2def_LBB3_1
obj2def_LBB3_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
obj2def_LBB4_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne obj2def_LBB4_1
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        mov ecx, dword[used]
        push 1
        pop rax
        lea rdx, [output]
obj2def_LBB5_1:
        mov sil, byte[rdi]
        test sil, sil
        je obj2def_LBB5_4
        cmp ecx, 262144
        je obj2def_LBB5_3
        mov r8d, ecx
        inc rdi
        inc ecx
        mov dword[used], ecx
        mov byte[r8 + rdx], sil
        jmp obj2def_LBB5_1
obj2def_LBB5_3:
        xor eax, eax
obj2def_LBB5_4:
        pop rbp
        ret
emit_name:
        xor eax, eax
obj2def_LBB6_1:
        cmp esi, eax
        je obj2def_LBB6_8
        mov ecx, eax
        mov cl, byte[rdi + rcx]
        test cl, cl
        je obj2def_LBB6_3
        cmp cl, 32
        jb obj2def_LBB6_8
        inc eax
        jmp obj2def_LBB6_1
obj2def_LBB6_3:
        test eax, eax
        je obj2def_LBB6_8
        push rbp
        mov rbp, rsp
        call append
        test eax, eax
        pop rbp
        je obj2def_LBB6_8
        lea rdi, [obj2def_L_str_7]
        jmp append
obj2def_LBB6_8:
        xor eax, eax
        ret
section_of:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 12]
        movzx eax, ax
        test ax, ax
        sete cl
        mov edx, dword[sections]
        cmp edx, eax
        setb sil
        or sil, cl
        jne obj2def_LBB7_1
        imul rax, rax, 40
        lea rsi, [object]
        mov ecx, dword[rax + rsi]
        imul edx, edx, 40
        add edx, 20
        cmp ecx, edx
        jae obj2def_LBB7_3
obj2def_LBB7_1:
        xor eax, eax
        jmp obj2def_LBB7_4
obj2def_LBB7_3:
        add rax, rsi
        add rax, 20
        mov edx, dword[file_size]
        mov esi, edx
        sub esi, ecx
        xor edi, edi
        cmp dword[rax - 24], esi
        lea rax, [rax - 40]
        cmova rax, rdi
        cmp edx, ecx
        cmovb rax, rdi
obj2def_LBB7_4:
        pop rbp
        ret
obj2def_L_str:
        db 45,104,0
obj2def_L_str_1:
        db 45,104,101,108,112,0
obj2def_L_str_2:
        db 45,45,104,101,108,112,0
obj2def_L_str_3:
        db 45,118,0
obj2def_L_str_4:
        db 45,118,101,114,98,111,115,101,0
obj2def_L_str_5:
        db 45,45,118,101,114,98,111,115,101,0
obj2def_L_str_6:
        db 111,98,106,50,100,101,102,58,32,99,111,110,118,101,114,115,105,111,110,32,102,97,105,108,101,100,32,102,111,114,32,0
obj2def_L_str_7:
        db 10,0
obj2def_L_str_8:
        db 85,115,97,103,101,58,32,111,98,106,50,100,101,102,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,102,105,108,101,46,111,98,106,124,102,105,108,101,46,107,54,52,32,46,46,46,10,71,101,110,101,114,97,116,101,32,46,100,101,102,32,102,105,108,101,115,32,102,111,114,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,110,97,116,105,118,101,32,108,105,98,114,97,114,105,101,115,46,10,32,32,45,104,44,32,45,45,104,101,108,112,32,32,32,32,32,83,104,111,119,32,104,101,108,112,10,32,32,45,118,44,32,45,45,118,101,114,98,111,115,101,32,32,76,105,115,116,32,111,117,116,112,117,116,32,112,97,116,104,115,10,0
obj2def_L_str_9:
        db 107,54,52,0
obj2def_L_str_10:
        db 111,98,106,0
obj2def_L_str_11:
        db 76,73,66,82,65,82,89,32,0
obj2def_L_str_12:
        db 10,10,69,88,80,79,82,84,83,10,0
obj2def_L_str_13:
        db 87,114,111,116,101,32,0
obj2def_L_str_14:
        db 69,88,80,79,82,84,83,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
        align 16
destination:
        rb 4096
        align 4
used:
        rb 4
        align 16
object:
        rb 1048576
        align 16
output:
        rb 262144
        align 4
file_size:
        rb 4
        align 4
sections:
        rb 4
        align 8
symbols:
        rb 8
        align 16
primary:
        rb 58254
        align 16
refs:
        rb 32776
end virtual
