; Generated native x86-64 assembly.
sb_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        or qword[fd], -1
        lea rax, [sb_L_str]
        mov qword[status], rax
        mov byte[dirty], 1
        test rdi, rdi
        je sb_LBB0_10
        mov cl, byte[rdi]
        test cl, cl
        je sb_LBB0_10
        xor eax, eax
        cmp cl, 34
        sete al
        add rdi, rax
        xor edx, edx
        lea rax, [edit]
sb_LBB0_3:
        mov sil, byte[rdi + rdx]
        test sil, sil
        je sb_LBB0_9
        cmp cl, 34
        jne sb_LBB0_7
        cmp sil, 34
        je sb_LBB0_9
        cmp rdx, 4095
        jb sb_LBB0_8
        jmp sb_LBB0_9
sb_LBB0_7:
        cmp rdx, 4094
        ja sb_LBB0_9
sb_LBB0_8:
        mov byte[rdx + rax], sil
        inc rdx
        jmp sb_LBB0_3
sb_LBB0_9:
        mov ecx, edx
        mov byte[rcx + rax], 0
        mov rdi, rax
        call select_file
sb_LBB0_10:
        xor r13d, r13d
        push 116
        pop r12
        push 25
        pop r15
sb_LBB0_11:
        cmp qword[dialog_pid], 0
        je sb_LBB0_14
        call picked_file
        test rax, rax
        je sb_LBB0_14
        mov rdi, rax
        call select_file
sb_LBB0_14:
        cmp dword[handshake], 0
        je sb_LBB0_20
        call clock_ticks
        cmp rax, qword[due]
        jl sb_LBB0_20
        mov dword[rbp - 320], 1
        cmp dword[handshake], 1
        mov edi, dword[ir]
        lea rsi, [sb_L_str_2]
        lea rax, [sb_L_str_1]
        cmove rsi, rax
        lea rdx, [rbp - 320]
        call serial_port_write
        test rax, rax
        js sb_LBB0_18
        mov eax, dword[handshake]
        inc eax
        cmp eax, 3
        cmovae eax, r13d
        mov dword[handshake], eax
        jmp sb_LBB0_19
sb_LBB0_18:
        call remote
sb_LBB0_19:
        call clock_ticks
        add rax, 10
        mov qword[due], rax
sb_LBB0_20:
        cmp byte[playing], 1
        jne sb_LBB0_47
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js sb_LBB0_40
        cmp rax, 1
        ja sb_LBB0_47
        mov rdx, qword[position]
        imul rcx, qword[frames], 48000
        cmp rdx, rcx
        jb sb_LBB0_26
        cmp dword[repeat_one], 0
        je sb_LBB0_91
        and qword[position], 0
        xor edx, edx
sb_LBB0_26:
        xor ebx, ebx
sb_LBB0_27:
        cmp ebx, 1024
        je sb_LBB0_41
        mov rcx, qword[frames]
        imul rax, rcx, 48000
        cmp rdx, rax
        jae sb_LBB0_41
        mov qword[rbp - 56], rdx
        mov rax, rdx
        xor edx, edx
        mov esi, 48000
        div rsi
        mov r13, rdx
        mov r12, rax
        lea r15, [rax + 1]
        cmp r15, rcx
        cmovae r15, rax
        mov rax, qword[first]
        cmp r12, rax
        jb sb_LBB0_31
        mov rdx, qword[cached]
        add rdx, rax
        cmp r15, rdx
        jb sb_LBB0_33
sb_LBB0_31:
        mov qword[first], r12
        sub rcx, r12
        mov edi, dword[stride]
        mov eax, 16384
        xor edx, edx
        div edi
        cmp rcx, rax
        cmovae rcx, rax
        mov qword[cached], rcx
        imul ecx, edi
        imul rdi, r12
        add rdi, qword[data_start]
        lea rsi, [cache]
        mov edx, ecx
        call read_at
        test eax, eax
        je sb_LBB0_44
        mov rax, qword[first]
sb_LBB0_33:
        mov ecx, dword[channels]
        mov esi, dword[bits]
        mov edi, esi
        shr edi, 3
        sub r12, rax
        mov edx, dword[stride]
        imul r12, rdx
        sub r15, rax
        imul r15, rdx
        mov r8d, ecx
        imul r8d, ebx
        add r8, r8
        lea r9, [cache]
        xor r10d, r10d
sb_LBB0_34:
        cmp rcx, r10
        je sb_LBB0_39
        cmp esi, 16
        jne sb_LBB0_37
        movsx r11d, word[r9 + r12]
        movsx eax, word[r9 + r15]
        jmp sb_LBB0_38
sb_LBB0_37:
        movzx r11d, byte[r9 + r12]
        shl r11d, 8
        mov edx, -32768
        add r11d, edx
        movzx eax, byte[r9 + r15]
        shl eax, 8
        add eax, edx
sb_LBB0_38:
        sub eax, r11d
        cdqe
        imul rax, r13
        cqo
        mov r14d, 48000
        idiv r14
        add eax, r11d
        lea rdx, [r8 + 2*r10]
        lea r11, [pcm]
        mov word[r11 + rdx], ax
        inc r10
        add r9, rdi
        jmp sb_LBB0_34
sb_LBB0_39:
        inc ebx
        mov eax, dword[rate]
        mov rdx, qword[rbp - 56]
        add rdx, rax
        jmp sb_LBB0_27
sb_LBB0_40:
        cmp rax, -12
        lea rdi, [sb_L_str_10]
        lea rax, [sb_L_str_9]
        cmove rdi, rax
        jmp sb_LBB0_46
sb_LBB0_41:
        mov r14, rdx
        mov r8d, dword[channels]
        imul ebx, r8d
        add ebx, ebx
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [pcm]
        mov rcx, rbx
        call native_call
        cmp rax, rbx
        jne sb_LBB0_43
        mov qword[position], r14
        mov byte[dirty], 1
        xor r13d, r13d
        push 116
        pop r12
        push 25
        pop r15
        jmp sb_LBB0_48
sb_LBB0_43:
        cmp rax, -12
        lea rdi, [sb_L_str_13]
        lea rax, [sb_L_str_9]
        cmove rdi, rax
        jmp sb_LBB0_45
sb_LBB0_44:
        lea rdi, [sb_L_str_12]
sb_LBB0_45:
        xor r13d, r13d
        push 116
        pop r12
        push 25
        pop r15
sb_LBB0_46:
        call stop
sb_LBB0_47:
        cmp byte[dirty], 1
        jne sb_LBB0_70
sb_LBB0_48:
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, r12d
        xor r8d, r8d
        call box
        mov rdx, qword[status]
        mov edi, r15d
        push 11
        pop rsi
        push 37
        pop rcx
        call text
        cmp qword[frames], 0
        je sb_LBB0_50
        mov esi, dword[rate]
        mov edi, r15d
        call number
        push 61
        pop rdi
        push 21
        pop rbx
        mov esi, ebx
        lea rdx, [sb_L_str_14]
        push 2
        pop rcx
        call text
        cmp dword[bits], 8
        lea rdx, [sb_L_str_16]
        lea rax, [sb_L_str_15]
        cmove rdx, rax
        push 83
        pop rdi
        mov esi, ebx
        push 6
        pop r14
        mov ecx, r14d
        call text
        cmp dword[channels], 1
        lea rdx, [sb_L_str_18]
        lea rax, [sb_L_str_17]
        cmove rdx, rax
        mov edi, 128
        mov esi, ebx
        mov ecx, r14d
        call text
        mov rax, qword[position]
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov ecx, dword[rate]
        xor edx, edx
        div rcx
        mov edi, 177
        mov esi, eax
        call number
        mov edi, 220
        mov esi, ebx
        lea rdx, [sb_L_str_19]
        push 3
        jmp sb_LBB0_51
sb_LBB0_50:
        mov edi, r15d
        push 21
        pop rsi
        lea rdx, [sb_L_str_20]
        push 36
sb_LBB0_51:
        pop rcx
        call text
        mov edi, r15d
        push 37
        pop rsi
        mov edx, 215
        push 8
        pop rcx
        mov r8d, 5601194
        call box
        mov rcx, qword[frames]
        test rcx, rcx
        je sb_LBB0_56
        imul rax, qword[position], 215
        imul rcx, rcx, 48000
        xor r14d, r14d
        xor edx, edx
        div rcx
        mov rbx, rax
        mov eax, 215
        cmp ebx, eax
        cmovae ebx, eax
        push 8
        pop rax
        mov r15d, eax
sb_LBB0_54:
        sub r15d, 1
        jb sb_LBB0_56
        lea esi, [r14 + 37]
        cmp r14d, 5
        cmovb eax, r14d
        imul r8d, eax, 1052688
        add r8d, 8393130
        push 25
        pop rdi
        mov edx, ebx
        push 1
        pop rcx
        call box
        inc r14d
        mov eax, r15d
        jmp sb_LBB0_54
sb_LBB0_56:
        mov edi, 260
        push 18
        pop rsi
        push 43
        pop rdx
        push 32
        pop rcx
        mov r8d, 5601194
        call box
        cmp byte[playing], 1
        lea r9, [pcm]
        push 2
        pop r10
        lea r11, [frame]
        jne sb_LBB0_62
        mov esi, 24084
        xor edi, edi
        mov r8d, dword[channels]
sb_LBB0_58:
        cmp rsi, 24248
        je sb_LBB0_62
        mov eax, edi
        movsx eax, word[r9 + 2*rax]
        cmp r8d, 2
        jne sb_LBB0_61
        movsx ecx, word[rsi + r9 - 24082]
        add ecx, eax
        mov eax, ecx
        cdq
        idiv r10d
sb_LBB0_61:
        add eax, 32768
        shr eax, 11
        imul rax, rax, 1280
        add rax, rsi
        mov dword[r11 + rax], 2250154
        add rsi, 4
        add edi, r8d
        jmp sb_LBB0_58
sb_LBB0_62:
        xor r15d, r15d
        push 13
        pop rdi
        push 80
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, 4294967296
        cmp rbx, rax
        cmovae rbx, rax
        mov r14d, 261
sb_LBB0_63:
        cmp r15d, 10
        je sb_LBB0_65
        cmp r15d, ebx
        mov r8d, 5601194
        mov eax, 9887642
        cmovb r8d, eax
        mov edi, r14d
        push 54
        pop rsi
        push 3
        pop rdx
        push 5
        pop rcx
        call box
        inc r15d
        add r14d, 4
        jmp sb_LBB0_63
sb_LBB0_65:
        push 24
        pop rdi
        push 56
        pop rbx
        mov esi, ebx
        push 77
        pop rdx
        push 16
        pop r14
        mov ecx, r14d
        mov r8d, 5601194
        call box
        push 110
        pop rdi
        mov esi, ebx
        push 20
        pop r15
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 5601194
        call box
        mov edi, 134
        mov esi, ebx
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 5601194
        call box
        mov edi, 163
        mov esi, ebx
        push 74
        pop rdx
        mov ecx, r14d
        mov r8d, 5601194
        call box
        push 31
        pop rdi
        push 61
        pop r14
        mov esi, r14d
        lea rdx, [sb_L_str_21]
        push 10
        pop r15
        mov ecx, r15d
        call text
        push 115
        pop rdi
        mov esi, r14d
        lea rdx, [sb_L_str_22]
        push 2
        pop rbx
        mov ecx, ebx
        call text
        mov edi, 139
        mov esi, r14d
        lea rdx, [sb_L_str_23]
        mov ecx, ebx
        call text
        cmp dword[repeat_one], 0
        lea rdx, [sb_L_str_24]
        lea rax, [sb_L_str_25]
        cmove rdx, rax
        mov edi, 169
        mov esi, r14d
        mov ecx, r15d
        call text
        cmp dword[ir], 0
        mov r8d, 3311187
        mov eax, 5601194
        cmove r8d, eax
        mov edi, 261
        push 66
        pop rsi
        push 41
        pop rdx
        push 26
        pop rcx
        call box
        mov edi, 264
        push 70
        pop rsi
        lea rdx, [sb_L_str_26]
        push 5
        pop rcx
        call text
        mov edi, 264
        push 81
        pop rsi
        lea rdx, [sb_L_str_27]
        push 6
        pop rcx
        call text
        push 25
        pop r15
        mov edi, r15d
        push 91
        pop rbx
        mov esi, ebx
        push 9
        pop rcx
        mov edx, ecx
        mov r8d, 5601194
        call box
        push 27
        pop rdi
        mov esi, ebx
        lea rdx, [sb_L_str_28]
        push 1
        pop rcx
        call text
        mov al, byte[editing]
        test al, al
        lea rdi, [path]
        mov rcx, rdi
        lea rsi, [edit]
        cmovne rcx, rsi
        cmp byte[rcx], 0
        mov rdx, rdi
        lea rcx, [sb_L_str_29]
        cmove rdx, rcx
        test al, al
        cmovne rdx, rsi
        mov rcx, rdx
        push -1
        pop r14
sb_LBB0_66:
        inc r14d
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne sb_LBB0_66
        movzx eax, al
        push 40
        pop rbx
        sub ebx, eax
        mov eax, r14d
        sub eax, ebx
        cmovb eax, r13d
        add rdx, rax
        push 42
        pop rdi
        push 93
        pop rsi
        mov ecx, ebx
        call text
        cmp byte[editing], 1
        jne sb_LBB0_69
        cmp r14d, ebx
        cmovb ebx, r14d
        imul edi, ebx, 6
        add edi, 42
        push 93
        pop rsi
        lea rdx, [sb_L_str_30]
        push 1
        pop rcx
        call text
sb_LBB0_69:
        mov edi, 320
        mov esi, r12d
        call present
        mov byte[dirty], 0
sb_LBB0_70:
        mov r8, qword[dialog_pid]
        xor eax, eax
        test r8, r8
        setne al
        shl eax, 8
        xor esi, esi
        cmp dword[ir], 0
        setne sil
        shl esi, 18
        or esi, eax
        or rsi, 43
        cmp dword[handshake], 0
        setne al
        or al, byte[playing]
        movzx edx, al
        and edx, 1
        dec rdx
        or rdx, 1
        push 15
        pop rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js sb_LBB0_152
        je sb_LBB0_11
        mov r14, rax
        mov byte[dirty], 1
        test r14b, 1
        je sb_LBB0_110
        call key_event
        test ax, ax
        js sb_LBB0_110
        mov ecx, eax
        shr ecx, 8
        mov edx, 255
        and ecx, edx
        cmp byte[editing], 1
        jne sb_LBB0_77
        cmp ecx, 1
        jne sb_LBB0_89
        mov byte[editing], 0
        lea rax, [sb_L_str_3]
        mov qword[status], rax
        jmp sb_LBB0_110
sb_LBB0_77:
        cmp ecx, 19
        je sb_LBB0_109
        cmp ecx, 23
        je sb_LBB0_99
        cmp ecx, 28
        je sb_LBB0_100
        cmp ecx, 57
        je sb_LBB0_106
        cmp ecx, 61
        je sb_LBB0_102
        cmp ecx, 72
        je sb_LBB0_103
        cmp ecx, 73
        je sb_LBB0_94
        cmp ecx, 75
        je sb_LBB0_107
        cmp ecx, 77
        je sb_LBB0_101
        cmp ecx, 80
        je sb_LBB0_104
        cmp ecx, 81
        je sb_LBB0_94
        cmp ecx, 1
        jne sb_LBB0_110
        jmp sb_LBB0_152
sb_LBB0_89:
        cmp ecx, 28
        sete sil
        mov edx, dword[nedit]
        test edx, edx
        setne dil
        and dil, sil
        cmp dil, 1
        jne sb_LBB0_92
        lea rdi, [edit]
        jmp sb_LBB0_96
sb_LBB0_91:
        lea rdi, [sb_L_str_11]
        test rax, rax
        je sb_LBB0_46
        jmp sb_LBB0_47
sb_LBB0_92:
        movsxd rdx, edx
        test edx, edx
        setne sil
        cmp ecx, 14
        sete cl
        and cl, sil
        cmp cl, 1
        jne sb_LBB0_97
        lea rax, [rdx - 1]
        mov dword[nedit], eax
        lea rax, [edit]
        mov byte[rdx + rax - 1], 0
        jmp sb_LBB0_110
sb_LBB0_94:
        cmp byte[previous], 0
        je sb_LBB0_110
        lea rbx, [edit]
        mov rdi, rbx
        lea rsi, [previous]
        call copy
        mov rdi, rbx
sb_LBB0_96:
        call select_file
        jmp sb_LBB0_110
sb_LBB0_97:
        mov ecx, eax
        mov esi, 255
        and ecx, esi
        add ecx, -32
        cmp ecx, 95
        setb cl
        cmp edx, 4095
        setl sil
        and sil, cl
        cmp sil, 1
        jne sb_LBB0_110
        mov rcx, rdx
        inc rcx
        mov dword[nedit], ecx
        lea rcx, [edit]
        mov byte[rdx + rcx], al
        mov byte[rdx + rcx + 1], 0
        jmp sb_LBB0_110
sb_LBB0_99:
        call remote
        jmp sb_LBB0_110
sb_LBB0_100:
        call edit_name
        jmp sb_LBB0_110
sb_LBB0_101:
        push 1
        pop rdi
        jmp sb_LBB0_108
sb_LBB0_102:
        call browse
        jmp sb_LBB0_110
sb_LBB0_103:
        push 1
        pop rdi
        jmp sb_LBB0_105
sb_LBB0_104:
        xor edi, edi
sb_LBB0_105:
        call volume
        jmp sb_LBB0_110
sb_LBB0_106:
        call toggle
        jmp sb_LBB0_110
sb_LBB0_107:
        xor edi, edi
sb_LBB0_108:
        mov esi, 2000
        call skip
        jmp sb_LBB0_110
sb_LBB0_109:
        xor eax, eax
        cmp dword[repeat_one], 0
        sete al
        mov dword[repeat_one], eax
sb_LBB0_110:
        test r14b, 2
        jne sb_LBB0_130
sb_LBB0_111:
        test r14b, 8
        je sb_LBB0_113
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shr rax, 63
        mov edi, eax
        call volume
sb_LBB0_113:
        bt r14d, 18
        push 25
        pop r15
        jae sb_LBB0_11
        mov dword[rbp - 44], 256
        mov edi, dword[ir]
        lea rsi, [rbp - 320]
        lea rdx, [rbp - 44]
        call serial_port_read
        test rax, rax
        js sb_LBB0_11
        xor ebx, ebx
sb_LBB0_116:
        mov eax, dword[rbp - 44]
        cmp rbx, rax
        jae sb_LBB0_11
        mov al, byte[rbp + rbx - 320]
        cmp al, -116
        jne sb_LBB0_119
        mov dword[ir_left], 3
        jmp sb_LBB0_129
sb_LBB0_119:
        mov ecx, dword[ir_left]
        test ecx, ecx
        je sb_LBB0_129
        dec ecx
        mov dword[ir_left], ecx
        jne sb_LBB0_129
        test byte[editing], 1
        jne sb_LBB0_129
        cmp qword[dialog_pid], 0
        jne sb_LBB0_129
        cmp al, -41
        jne sb_LBB0_125
        call toggle
        mov al, byte[rbp + rbx - 320]
sb_LBB0_125:
        cmp al, 127
        jne sb_LBB0_127
        push 1
        pop rdi
        mov esi, 1280
        call skip
        mov al, byte[rbp + rbx - 320]
sb_LBB0_127:
        cmp al, -65
        jne sb_LBB0_129
        xor edi, edi
        mov esi, 1280
        call skip
sb_LBB0_129:
        inc rbx
        jmp sb_LBB0_116
sb_LBB0_130:
        call click_event
        mov rbx, rax
        movzx r15d, bx
        shr ebx, 16
        lea eax, [rbx - 91]
        cmp eax, 12
        ja sb_LBB0_133
        lea eax, [r15 - 25]
        cmp eax, 9
        ja sb_LBB0_143
        call browse
        jmp sb_LBB0_111
sb_LBB0_133:
        cmp byte[editing], 0
        jne sb_LBB0_111
        lea r12d, [r15 - 261]
        cmp r12d, 41
        setb al
        lea ecx, [rbx - 66]
        cmp ecx, 26
        setb cl
        and cl, al
        cmp cl, 1
        jne sb_LBB0_136
        call remote
sb_LBB0_136:
        lea eax, [r15 - 25]
        cmp eax, 215
        setb cl
        lea edx, [rbx - 37]
        cmp edx, 8
        setb dl
        and dl, cl
        cmp dl, 1
        jne sb_LBB0_138
        mov eax, eax
        imul rax, qword[frames]
        xor edx, edx
        mov ecx, 215
        div rcx
        imul rdi, rax, 48000
        call jump
sb_LBB0_138:
        cmp r12d, 40
        setb al
        lea ecx, [rbx - 52]
        cmp ecx, 10
        setb cl
        and cl, al
        cmp cl, 1
        jne sb_LBB0_140
        shr r12d, 2
        inc r12d
        push 13
        pop rdi
        push 80
        pop rsi
        push 1
        pop rdx
        mov rcx, r12
        xor r8d, r8d
        call native_call
sb_LBB0_140:
        add ebx, -56
        cmp ebx, 15
        push 116
        pop r12
        ja sb_LBB0_111
        lea eax, [r15 - 24]
        cmp eax, 76
        ja sb_LBB0_145
        call toggle
        jmp sb_LBB0_111
sb_LBB0_143:
        add r15d, -42
        cmp r15d, 245
        ja sb_LBB0_111
        call edit_name
        jmp sb_LBB0_111
sb_LBB0_145:
        lea eax, [r15 - 110]
        cmp eax, 19
        ja sb_LBB0_147
        xor edi, edi
        jmp sb_LBB0_149
sb_LBB0_147:
        lea eax, [r15 - 134]
        cmp eax, 19
        ja sb_LBB0_150
        push 1
        pop rdi
sb_LBB0_149:
        mov esi, 2000
        call skip
        jmp sb_LBB0_111
sb_LBB0_150:
        add r15d, -163
        cmp r15d, 73
        ja sb_LBB0_111
        xor eax, eax
        cmp dword[repeat_one], 0
        sete al
        mov dword[repeat_one], eax
        jmp sb_LBB0_111
sb_LBB0_152:
        lea rdi, [sb_L_str_3]
        call stop
        mov edi, dword[ir]
        test edi, edi
        je sb_LBB0_154
        call serial_port_close
sb_LBB0_154:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
select_file:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[path], 0
        je sb_LBB1_2
        lea rdi, [previous]
        lea rsi, [path]
        call copy
sb_LBB1_2:
        lea rdi, [path]
        mov rsi, rbx
        call copy
        mov byte[editing], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp start
remote:
        push rbp
        mov rbp, rsp
        mov edi, dword[ir]
        test edi, edi
        je sb_LBB2_2
        call serial_port_close
        and dword[ir_left], 0
        and dword[handshake], 0
        and dword[ir], 0
        jmp sb_LBB2_5
sb_LBB2_2:
        lea rsi, [ir_config]
        lea rdx, [ir]
        push 2
        pop rdi
        call serial_port_open
        test rax, rax
        js sb_LBB2_3
        mov dword[handshake], 1
        call clock_ticks
        add rax, 100
        mov qword[due], rax
        jmp sb_LBB2_5
sb_LBB2_3:
        and dword[ir], 0
        lea rax, [sb_L_str_8]
        mov qword[status], rax
sb_LBB2_5:
        mov byte[dirty], 1
        pop rbp
        ret
volume:
        push rbp
        mov rbp, rsp
        xor edx, edx
        cmp edi, 1
        adc rdx, 2
        push 13
        pop rdi
        push 80
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
stop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[playing], 1
        jne sb_LBB4_2
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
sb_LBB4_2:
        mov rsi, qword[fd]
        test rsi, rsi
        js sb_LBB4_4
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
sb_LBB4_4:
        or qword[fd], -1
        mov byte[playing], 0
        mov byte[dirty], 1
        mov qword[status], rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
sb_LBB5_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je sb_LBB5_4
        cmp rax, 4094
        ja sb_LBB5_4
        mov byte[rdi + rax], cl
        inc rax
        jmp sb_LBB5_1
sb_LBB5_4:
        mov byte[rdi + rax], 0
        pop rbp
        ret
start:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rdi, [sb_L_str_3]
        call stop
        and qword[frames], 0
        and qword[cached], 0
        and qword[position], 0
        cmp byte[path], 0
        je sb_LBB6_1
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[fd], rax
        test rax, rax
        js sb_LBB6_3
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 12
        jge sb_LBB6_5
sb_LBB6_27:
        lea rdi, [sb_L_str_6]
        call stop
        jmp sb_LBB6_30
sb_LBB6_1:
        lea rax, [sb_L_str_4]
        jmp sb_LBB6_29
sb_LBB6_3:
        lea rax, [sb_L_str_5]
sb_LBB6_29:
        mov qword[status], rax
sb_LBB6_30:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sb_LBB6_5:
        mov rbx, rax
        lea rsi, [rbp - 64]
        push 12
        pop rdx
        xor edi, edi
        call read_at
        test eax, eax
        je sb_LBB6_27
        cmp dword[rbp - 64], 1179011410
        jne sb_LBB6_27
        cmp dword[rbp - 56], 1163280727
        jne sb_LBB6_27
        mov r14d, dword[rbp - 60]
        lea rax, [r14 + 8]
        cmp rax, rbx
        ja sb_LBB6_27
        push 12
        pop rbx
        xor r15d, r15d
sb_LBB6_10:
        mov r12, r14
        sub r12, rbx
        jb sb_LBB6_27
        mov rdi, rbx
        lea rsi, [rbp - 64]
        push 8
        pop rdx
        call read_at
        test eax, eax
        je sb_LBB6_27
        mov r13d, dword[rbp - 60]
        cmp r12, r13
        jb sb_LBB6_27
        add rbx, 8
        mov eax, dword[rbp - 64]
        cmp eax, 544501094
        jne sb_LBB6_24
        cmp r13d, 16
        jb sb_LBB6_27
        mov rdi, rbx
        lea rsi, [rbp - 64]
        push 16
        pop rdx
        call read_at
        test eax, eax
        je sb_LBB6_27
        cmp word[rbp - 64], 1
        jne sb_LBB6_27
        movzx edx, word[rbp - 62]
        mov dword[channels], edx
        mov eax, dword[rbp - 60]
        mov dword[rate], eax
        movzx ecx, word[rbp - 52]
        mov dword[stride], ecx
        movzx esi, word[rbp - 50]
        mov dword[bits], esi
        lea edi, [rdx - 3]
        cmp edi, -2
        jb sb_LBB6_27
        cmp esi, 16
        je sb_LBB6_20
        cmp esi, 8
        jne sb_LBB6_27
sb_LBB6_20:
        imul esi, edx
        shr esi, 3
        cmp esi, ecx
        jne sb_LBB6_27
        lea edx, [rax - 96001]
        cmp edx, -88001
        jb sb_LBB6_27
        imul eax, ecx
        push 1
        pop r15
        cmp dword[rbp - 56], eax
        jne sb_LBB6_27
        jmp sb_LBB6_23
sb_LBB6_24:
        cmp eax, 1635017060
        sete al
        test r15d, r15d
        setne cl
        and cl, al
        cmp cl, 1
        je sb_LBB6_25
sb_LBB6_23:
        mov eax, r13d
        and eax, 1
        add rbx, r13
        add rbx, rax
        jmp sb_LBB6_10
sb_LBB6_25:
        test r13, r13
        je sb_LBB6_27
        mov eax, r13d
        xor edx, edx
        div dword[stride]
        test edx, edx
        jne sb_LBB6_27
        mov qword[data_start], rbx
        mov eax, eax
        mov qword[frames], rax
        mov byte[playing], 1
        lea rax, [sb_L_str_7]
        jmp sb_LBB6_29
read_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, edx
        mov rbx, rsi
        mov r12, rdi
        mov rsi, qword[fd]
        xor r14d, r14d
        push 7
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne sb_LBB7_2
        mov rsi, qword[fd]
        mov r15d, r15d
        push 5
        pop rdi
        mov rdx, rbx
        mov rcx, r15
        xor r8d, r8d
        call native_call
        xor r14d, r14d
        cmp rax, r15
        sete r14b
sb_LBB7_2:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov edi, esi
        imul rdi, rdi, 320
        lea r9, [frame]
sb_LBB8_1:
        mov r10, rax
        cmp esi, ecx
        jae sb_LBB8_5
        jmp sb_LBB8_2
sb_LBB8_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
sb_LBB8_2:
        cmp r10, rdx
        jb sb_LBB8_4
        inc esi
        add rdi, 320
        jmp sb_LBB8_1
sb_LBB8_5:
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
        mov ecx, r15d
        movsxd rdx, r12d
        imul rcx, rcx, 1280
        lea rdx, [rcx + 4*rdx]
        lea rcx, [frame]
        add rcx, rdx
sb_LBB9_1:
        movzx edx, byte[r14]
        test rdx, rdx
        je sb_LBB9_11
        sub ebx, 1
        jb sb_LBB9_11
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
sb_LBB9_4:
        cmp rdi, 9
        je sb_LBB9_12
        xor r8d, r8d
sb_LBB9_6:
        cmp r8, 6
        je sb_LBB9_7
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae sb_LBB9_10
        mov dword[rsi + 4*r8], 16777215
sb_LBB9_10:
        inc r8
        jmp sb_LBB9_6
sb_LBB9_7:
        inc rdi
        add rsi, 1280
        jmp sb_LBB9_4
sb_LBB9_12:
        inc r14
        add rcx, 24
        jmp sb_LBB9_1
sb_LBB9_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea r8, [rbp - 1]
        mov byte[r8], 0
        push 10
        pop rcx
sb_LBB10_1:
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[r8 - 1], dl
        dec r8
        cmp esi, 9
        mov esi, eax
        ja sb_LBB10_1
        push 21
        pop rsi
        push 11
        pop rcx
        mov rdx, r8
        call text
        add rsp, 16
        pop rbp
        ret
edit_name:
        push rbp
        mov rbp, rsp
        lea rdi, [sb_L_str_31]
        call stop
        and dword[nedit], 0
        mov byte[edit], 0
        mov byte[editing], 1
        pop rbp
        ret
toggle:
        cmp byte[playing], 1
        jne sb_LBB12_1
        push rbp
        mov rbp, rsp
        lea rdi, [sb_L_str_3]
        call stop
        and qword[position], 0
        pop rbp
        ret
sb_LBB12_1:
        cmp byte[path], 0
        jne start
        jmp browse
browse:
        cmp qword[dialog_pid], 0
        je sb_LBB13_1
sb_LBB13_3:
        ret
sb_LBB13_1:
        push rbp
        mov rbp, rsp
        mov byte[editing], 0
        call open_file_dialog
        test rax, rax
        pop rbp
        jns sb_LBB13_3
        lea rax, [sb_L_str_32]
        mov qword[status], rax
        ret
skip:
        push rbp
        mov rbp, rsp
        cmp byte[playing], 1
        jne sb_LBB14_5
        mov ecx, edi
        shl esi, 9
        mov eax, esi
        xor edx, edx
        div dword[stride]
        imul rax, rax, 48000
        mov rdi, qword[position]
        test ecx, ecx
        je sb_LBB14_3
        add rdi, rax
        jmp sb_LBB14_4
sb_LBB14_5:
        pop rbp
        ret
sb_LBB14_3:
        xor ecx, ecx
        sub rdi, rax
        cmovb rdi, rcx
sb_LBB14_4:
        pop rbp
        jmp jump
jump:
        cmp byte[playing], 1
        jne sb_LBB15_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        imul rax, qword[frames], 48000
        cmp rbx, rax
        cmovb rax, rbx
        mov qword[position], rax
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop rbp
sb_LBB15_2:
        ret
sb_L_str:
        db 87,65,86,69,32,80,76,65,89,69,82,0
sb_L_str_1:
        db 73,0
sb_L_str_2:
        db 82,0
sb_L_str_3:
        db 83,116,111,112,112,101,100,0
sb_L_str_4:
        db 70,51,32,111,112,101,110,115,32,97,32,87,65,86,69,32,102,105,108,101,0
sb_L_str_5:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,0
sb_L_str_6:
        db 73,110,118,97,108,105,100,32,80,67,77,32,87,65,86,69,0
sb_L_str_7:
        db 80,108,97,121,105,110,103,0
sb_L_str_8:
        db 67,79,77,50,32,117,110,97,118,97,105,108,97,98,108,101,0
sb_L_str_9:
        db 80,67,77,32,98,117,115,121,0
sb_L_str_10:
        db 78,111,32,80,67,77,32,100,101,118,105,99,101,0
sb_L_str_11:
        db 70,105,110,105,115,104,101,100,0
sb_L_str_12:
        db 82,101,97,100,32,101,114,114,111,114,0
sb_L_str_13:
        db 80,67,77,32,119,114,105,116,101,32,101,114,114,111,114,0
sb_L_str_14:
        db 72,122,0
sb_L_str_15:
        db 56,45,98,105,116,0
sb_L_str_16:
        db 49,54,45,98,105,116,0
sb_L_str_17:
        db 77,111,110,111,0
sb_L_str_18:
        db 83,116,101,114,101,111,0
sb_L_str_19:
        db 115,101,99,0
sb_L_str_20:
        db 70,51,32,66,114,111,119,115,101,32,32,32,69,110,116,101,114,32,69,100,105,116,32,32,32,83,112,97,99,101,32,80,108,97,121,0
sb_L_str_21:
        db 83,84,65,82,84,47,83,84,79,80,0
sb_L_str_22:
        db 60,60,0
sb_L_str_23:
        db 62,62,0
sb_L_str_24:
        db 82,69,80,69,65,84,58,79,78,0
sb_L_str_25:
        db 82,69,80,69,65,84,58,79,70,70,0
sb_L_str_26:
        db 73,82,77,65,78,0
sb_L_str_27:
        db 73,78,70,82,65,82,0
sb_L_str_28:
        db 43,0
sb_L_str_29:
        db 79,112,101,110,32,87,65,86,69,32,102,105,108,101,46,46,46,0
sb_L_str_30:
        db 95,0
sb_L_str_31:
        db 69,110,116,101,114,32,112,97,116,104,32,111,114,32,69,115,99,32,116,111,32,99,97,110,99,101,108,0
sb_L_str_32:
        db 67,97,110,110,111,116,32,111,112,101,110,32,70,105,108,101,115,0
virtual at sb_bss
        align 8
fd:
        rb 8
        align 8
status:
        rb 8
        align 4
dirty:
        rb 1
        align 16
edit:
        rb 4096
        align 4
handshake:
        rb 4
        align 8
due:
        rb 8
        align 4
ir:
        rb 4
        align 4
playing:
        rb 1
        align 16
path:
        rb 4096
        align 16
previous:
        rb 4096
        align 4
editing:
        rb 1
        align 8
frames:
        rb 8
        align 8
cached:
        rb 8
        align 8
position:
        rb 8
        align 4
channels:
        rb 4
        align 4
rate:
        rb 4
        align 4
stride:
        rb 4
        align 4
bits:
        rb 4
        align 8
data_start:
        rb 8
        align 4
ir_left:
        rb 4
        align 4
repeat_one:
        rb 4
        align 8
first:
        rb 8
        align 16
cache:
        rb 16384
        align 16
pcm:
        rb 4096
        align 4
nedit:
        rb 4
end virtual
