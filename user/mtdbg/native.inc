; Generated native x86-64 assembly.
mtdbg_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 568
        mov rbx, rdi
        call builtins
        lea rdi, [dbg_L_str]
        call log_line
        lea rdi, [dbg_L_str_1]
        call log_line
        test rbx, rbx
        je dbg_LBB0_3
        cmp byte[rbx], 0
        je dbg_LBB0_3
        mov rdi, rbx
        call load_image
dbg_LBB0_3:
        lea r15, [pixels]
        lea r13, [image_row.row]
dbg_LBB0_4:
        xor esi, esi
dbg_LBB0_5:
        cmp rsi, 356352
        jne dbg_LBB0_9
        xor eax, eax
        mov ecx, 47520
dbg_LBB0_7:
        cmp rax, 760
        je dbg_LBB0_10
        mov dword[r15 + 4*rax + 1320976], ecx
        mov dword[r15 + 4*rax + 749584], ecx
        mov dword[r15 + 4*rax + 86032], ecx
        inc rax
        jmp dbg_LBB0_7
dbg_LBB0_9:
        mov dword[r15 + 4*rsi], 1910575
        inc rsi
        jmp dbg_LBB0_5
dbg_LBB0_10:
        cmp dword[code], 0
        lea rdi, [dbg_L_str_10]
        lea rax, [dbg_L_str_11]
        cmove rdi, rax
        call begin
        lea rdi, [dbg_L_str_12]
        call append
        mov rdi, qword[base]
        push 16
        pop rbx
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_13]
        call append
        mov rdi, qword[entry]
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_14]
        call append
        mov rdi, qword[size]
        push 8
        pop rbx
        mov esi, ebx
        call hex
        mov edi, ebx
        push 6
        pop rsi
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        mov rax, qword[offset]
        mov qword[following], rax
        cmp qword[size], 0
        jne dbg_LBB0_12
        mov edi, ebx
        push 36
        pop rsi
        mov edx, 2273612
        lea rcx, [dbg_L_str_15]
        call draw_text
dbg_LBB0_12:
        xor r8d, r8d
dbg_LBB0_13:
        cmp r8d, 12
        je dbg_LBB0_105
        mov r15, qword[following]
        mov r12, qword[global_bytes]
        mov eax, 134217728
        add r12, rax
        cmp qword[offset], rax
        mov rax, qword[size]
        cmovb r12, rax
        sub r12, r15
        jbe dbg_LBB0_105
        cmp r15, rax
        jae dbg_LBB0_17
        mov r14, qword[image]
        add r14, r15
        jmp dbg_LBB0_24
dbg_LBB0_17:
        mov rsi, -134217728
        lea rcx, [r15 + rsi]
        mov rdx, qword[rx_bytes]
        sub rax, rdx
        add rdx, r15
        add rdx, qword[image]
        add rdx, rsi
        xor esi, esi
dbg_LBB0_18:
        cmp rsi, 16
        je dbg_LBB0_23
        lea rdi, [rcx + rsi]
        cmp rdi, rax
        jae dbg_LBB0_21
        mov dil, byte[rdx + rsi]
        jmp dbg_LBB0_22
dbg_LBB0_21:
        xor edi, edi
dbg_LBB0_22:
        mov byte[rsi + r13], dil
        inc rsi
        jmp dbg_LBB0_18
dbg_LBB0_23:
        mov r14, r13
dbg_LBB0_24:
        imul ebx, r8d, 17
        add ebx, 36
        lea rdi, [dbg_L_str_16]
        mov r13d, r8d
        call begin
        add r15, qword[base]
        mov rdi, r15
        push 16
        pop rsi
        call hex
        mov dword[rbp - 56], r13d
        test r13d, r13d
        mov edx, 47520
        mov eax, 15504128
        cmove edx, eax
        push 8
        pop rdi
        mov esi, ebx
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_16]
        call begin
        cmp dword[code], 0
        je dbg_LBB0_32
        xor r15d, r15d
        mov edx, 0
        cmp r12, 2
        jb dbg_LBB0_27
        movzx edx, byte[r14]
        mov eax, edx
        and eax, -16
        xor r15d, r15d
        cmp eax, 64
        sete r15b
        mov eax, 0
        cmovne edx, eax
dbg_LBB0_27:
        mov r10, qword[following]
        add r10, qword[base]
        mov r13d, r15d
        mov cl, byte[r14 + r13]
        inc r13
        movzx eax, cl
        mov r8d, edx
        and r8d, 8
        lea r9d, [8*rdx]
        and r9d, 8
        test edx, edx
        jne dbg_LBB0_41
        cmp cl, 15
        jne dbg_LBB0_41
        cmp r12, r13
        jbe dbg_LBB0_60
        cmp byte[r14 + r13], 5
        jne dbg_LBB0_60
        lea rdi, [dbg_L_str_19]
        call append
        push 2
        pop r13
        mov r12d, r13d
        jmp dbg_LBB0_97
dbg_LBB0_32:
        cmp r12, 16
        push 16
        pop rax
        cmovae r12, rax
        xor r15d, r15d
        push 46
        pop r13
dbg_LBB0_33:
        cmp r12, r15
        je dbg_LBB0_35
        movzx edi, byte[r14 + r15]
        push 2
        pop rsi
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp dbg_LBB0_33
dbg_LBB0_35:
        mov edi, 150
        mov esi, ebx
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_16]
        call begin
        xor r15d, r15d
dbg_LBB0_36:
        cmp r12, r15
        je dbg_LBB0_40
        movzx eax, byte[r14 + r15]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb dbg_LBB0_39
        mov eax, r13d
dbg_LBB0_39:
        movsx edi, al
        call put
        inc r15
        jmp dbg_LBB0_36
dbg_LBB0_40:
        mov edi, 548
        mov esi, ebx
        mov edx, 16777215
        jmp dbg_LBB0_101
dbg_LBB0_41:
        test edx, edx
        jne dbg_LBB0_44
        cmp cl, -61
        jne dbg_LBB0_44
        lea rdi, [dbg_L_str_20]
        jmp dbg_LBB0_53
dbg_LBB0_44:
        test edx, edx
        jne dbg_LBB0_47
        cmp al, -112
        jne dbg_LBB0_47
        lea rdi, [dbg_L_str_21]
        jmp dbg_LBB0_53
dbg_LBB0_47:
        test edx, edx
        jne dbg_LBB0_50
        cmp cl, -4
        jne dbg_LBB0_50
        lea rdi, [dbg_L_str_22]
        jmp dbg_LBB0_53
dbg_LBB0_50:
        test edx, edx
        jne dbg_LBB0_54
        cmp al, -55
        jne dbg_LBB0_54
        lea rdi, [dbg_L_str_23]
dbg_LBB0_53:
        call append
        push 1
        pop rax
        mov r12d, eax
        jmp dbg_LBB0_66
dbg_LBB0_54:
        mov edi, eax
        and edi, 7
        or edi, r9d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne dbg_LBB0_56
        cmp al, 88
        mov r15d, edi
        lea rdi, [dbg_L_str_25]
        lea rax, [dbg_L_str_24]
        cmovb rdi, rax
        call append
        mov edi, r15d
        push 1
        pop rsi
        call reg_name
        mov r12d, r13d
        jmp dbg_LBB0_66
dbg_LBB0_56:
        mov dword[rbp - 64], edi
        mov esi, eax
        and sil, -8
        mov r11d, r13d
        cmp sil, -72
        jne dbg_LBB0_58
        xor esi, esi
        test r8d, r8d
        setne sil
        lea edi, [r13 + 4*rsi + 4]
        mov qword[rbp - 48], rdi
        cmp r12, rdi
        jae dbg_LBB0_102
dbg_LBB0_58:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne dbg_LBB0_60
        lea esi, [r15 + 5]
        mov qword[rbp - 48], rsi
        cmp r12, rsi
        jae dbg_LBB0_103
dbg_LBB0_60:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne dbg_LBB0_67
        cmp r12, r13
        jbe dbg_LBB0_67
        mov r12, r10
        lea rdi, [dbg_L_str_46]
        cmp eax, 235
        je dbg_LBB0_64
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
dbg_LBB0_64:
        call append
        push 32
        pop rdi
        call put
        movsx rax, byte[r14 + r13]
        add r12, r13
        lea rdi, [rax + r12]
        inc rdi
        push 16
        pop rsi
        call hex
        or r15d, 2
dbg_LBB0_65:
        mov r12d, r15d
dbg_LBB0_66:
        push 2
        pop r13
dbg_LBB0_97:
        mov edi, 412
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_16]
        call begin
        mov r12d, r12d
        xor r15d, r15d
dbg_LBB0_98:
        cmp r12, r15
        je dbg_LBB0_100
        movzx edi, byte[r14 + r15]
        mov esi, r13d
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp dbg_LBB0_98
dbg_LBB0_100:
        mov edi, 150
        mov esi, ebx
        mov edx, 15504128
dbg_LBB0_101:
        lea rcx, [line]
        call draw_text
        add qword[following], r12
        mov r8d, dword[rbp - 56]
        inc r8d
        lea r13, [image_row.row]
        jmp dbg_LBB0_13
dbg_LBB0_67:
        cmp r12, r13
        jbe dbg_LBB0_84
        cmp eax, 57
        ja dbg_LBB0_70
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb dbg_LBB0_72
dbg_LBB0_70:
        lea esi, [rax - 133]
        cmp esi, 8
        ja dbg_LBB0_84
        mov edi, 337
        bt edi, esi
        jae dbg_LBB0_84
dbg_LBB0_72:
        lea esi, [r15 + 2]
        mov qword[rbp - 48], rsi
        movzx r11d, byte[r14 + r13]
        mov esi, r11d
        shr esi, 3
        and esi, 7
        and edx, 4
        lea esi, [rsi + 2*rdx]
        mov edx, r11d
        and edx, -57
        cmp edx, 5
        jne dbg_LBB0_76
        cmp rax, 141
        je dbg_LBB0_75
        cmp eax, 139
        jne dbg_LBB0_76
dbg_LBB0_75:
        or r15d, 6
        cmp r12, r15
        jae dbg_LBB0_91
dbg_LBB0_76:
        cmp r11b, -64
        jb dbg_LBB0_83
        cmp al, -115
        je dbg_LBB0_83
        cmp eax, 1
        mov dword[rbp - 76], r8d
        mov dword[rbp - 64], esi
        je dbg_LBB0_94
        cmp eax, 41
        push 2
        pop r13
        je dbg_LBB0_92
        cmp eax, 57
        je dbg_LBB0_93
        lea rdi, [dbg_L_str_49]
        cmp eax, 133
        je dbg_LBB0_95
        cmp cl, -119
        lea rdi, [dbg_L_str_53]
        lea rcx, [dbg_L_str_26]
        cmovae rdi, rcx
        jmp dbg_LBB0_95
dbg_LBB0_83:
        mov r13, qword[rbp - 48]
dbg_LBB0_84:
        cmp eax, 131
        jne dbg_LBB0_90
        lea ecx, [r13 + 2]
        cmp r12, rcx
        jb dbg_LBB0_90
        mov r15d, r13d
        movzx eax, byte[r14 + r15]
        cmp rax, 192
        jb dbg_LBB0_90
        mov qword[rbp - 48], rcx
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov r12d, r8d
        mov r13d, r9d
        call append
        movzx eax, byte[r14 + r15]
        and eax, 7
        or r13d, eax
        mov edi, r13d
        mov esi, r12d
        call reg_name
        lea rdi, [dbg_L_str_27]
        call append
        movsx r15d, byte[r14 + r15 + 1]
        test r15d, r15d
        jns dbg_LBB0_89
        push 45
        pop rdi
        call put
        neg r15d
dbg_LBB0_89:
        mov edi, r15d
        push 2
        pop r13
        mov esi, r13d
        call hex
        jmp dbg_LBB0_96
dbg_LBB0_90:
        lea rdi, [dbg_L_str_58]
        call append
        movzx edi, byte[r14]
        push 2
        pop r13
        mov esi, r13d
        call hex
        push 1
        pop rax
        mov r12d, eax
        jmp dbg_LBB0_97
dbg_LBB0_91:
        cmp eax, 141
        mov dword[rbp - 64], esi
        lea rdi, [dbg_L_str_26]
        lea rax, [dbg_L_str_47]
        cmove rdi, rax
        mov r12d, r8d
        mov r13, r10
        call append
        mov edi, dword[rbp - 64]
        mov esi, r12d
        call reg_name
        lea rdi, [dbg_L_str_48]
        call append
        mov r12d, dword[rbp - 48]
        lea rdi, [r14 + r12]
        push 4
        pop rsi
        call little
        cdqe
        add r13, r12
        lea rdi, [rax + r13]
        add rdi, 4
        push 16
        pop rsi
        call hex
        push 93
        pop rdi
        call put
        jmp dbg_LBB0_65
dbg_LBB0_92:
        lea rdi, [dbg_L_str_51]
        jmp dbg_LBB0_95
dbg_LBB0_93:
        lea rdi, [dbg_L_str_52]
        jmp dbg_LBB0_95
dbg_LBB0_94:
        lea rdi, [dbg_L_str_50]
        push 2
        pop r13
dbg_LBB0_95:
        and r11d, 7
        or r11d, r9d
        cmp eax, 51
        sete byte[rbp - 49]
        cmp eax, 139
        sete r12b
        mov r15d, r11d
        call append
        or r12b, byte[rbp - 49]
        test r12b, r12b
        mov edi, r15d
        mov eax, dword[rbp - 64]
        cmovne edi, eax
        cmove r15d, eax
        mov r12d, dword[rbp - 76]
        mov esi, r12d
        call reg_name
        lea rdi, [dbg_L_str_27]
        call append
        mov edi, r15d
        mov esi, r12d
        call reg_name
dbg_LBB0_96:
        mov r12, qword[rbp - 48]
        jmp dbg_LBB0_97
dbg_LBB0_102:
        lea r13d, [4*rsi + 4]
        lea rdi, [dbg_L_str_26]
        mov r15d, r8d
        mov r12, r11
        call append
        mov edi, dword[rbp - 64]
        mov esi, r15d
        call reg_name
        lea rdi, [dbg_L_str_27]
        call append
        add r12, r14
        mov rdi, r12
        mov esi, r13d
        call little
        add r13d, r13d
        mov rdi, rax
        mov esi, r13d
        jmp dbg_LBB0_104
dbg_LBB0_103:
        cmp eax, 232
        lea rdi, [dbg_L_str_29]
        lea rax, [dbg_L_str_28]
        cmove rdi, rax
        mov r15, r10
        mov r12, r11
        call append
        lea rdi, [r14 + r12]
        push 4
        pop rsi
        call little
        cdqe
        add r15, r12
        lea rdi, [rax + r15]
        add rdi, 4
        push 16
        pop rsi
dbg_LBB0_104:
        call hex
        push 2
        pop r13
        jmp dbg_LBB0_96
dbg_LBB0_105:
        mov ecx, dword[logged]
        cmp ecx, 12
        push 11
        pop rax
        mov ebx, eax
        cmovge ebx, ecx
        add ebx, -11
        imul r14, rbx, 93
        lea rax, [messages]
        add r14, rax
        mov r15d, 250
        push 11
        pop r12
dbg_LBB0_106:
        mov rax, rbx
        xor edx, edx
        div r12
        cmp ebx, ecx
        jge dbg_LBB0_108
        imul rcx, rax, -1023
        add rcx, r14
        push 8
        pop rdi
        mov esi, r15d
        mov edx, 16777215
        call draw_text
        inc rbx
        mov ecx, dword[logged]
        add r14, 93
        add r15d, 16
        jmp dbg_LBB0_106
dbg_LBB0_108:
        push 8
        pop rdi
        mov esi, 438
        mov edx, 2273612
        lea rcx, [dbg_L_str_17]
        call draw_text
        push 24
        pop rdi
        mov esi, 438
        mov edx, 16777215
        lea r14, [input]
        mov rcx, r14
        call draw_text
        mov eax, dword[caret]
        lea eax, [8*rax + 349464]
        cdqe
        shl rax, 2
        xor ecx, ecx
        lea r15, [pixels]
dbg_LBB0_109:
        cmp rcx, 8
        je dbg_LBB0_111
        lea rdx, [rax + 4*rcx]
        mov dword[r15 + rdx], 15504128
        inc rcx
        jmp dbg_LBB0_109
dbg_LBB0_111:
        mov edi, 768
        mov esi, 464
        call present
        push 15
        pop rdi
        push 1
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_285
        call key_event
        mov esi, 0
        test ax, ax
        js dbg_LBB0_5
        mov esi, eax
        shr esi, 8
        mov ecx, 255
        and esi, ecx
        cmp esi, 28
        je dbg_LBB0_122
        cmp esi, 1
        je dbg_LBB0_246
        cmp esi, 72
        mov edx, 134217728
        je dbg_LBB0_119
        cmp esi, 73
        je dbg_LBB0_249
        cmp esi, 81
        je dbg_LBB0_145
        cmp esi, 80
        jne dbg_LBB0_151
dbg_LBB0_119:
        mov rax, qword[browsing]
        test rax, rax
        je dbg_LBB0_147
        cmp esi, 72
        jne dbg_LBB0_252
        mov rbx, qword[rax]
        mov esi, 0
        test rbx, rbx
        je dbg_LBB0_5
        jmp dbg_LBB0_258
dbg_LBB0_122:
        cmp dword[len], 0
        mov esi, 0
        je dbg_LBB0_5
        and qword[browsing], 0
        mov rax, qword[history_page]
        test rax, rax
        sete dl
        mov ecx, dword[history_used]
        cmp ecx, 36
        sete sil
        or sil, dl
        cmp sil, 1
        jne dbg_LBB0_126
        mov edx, 4096
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_148
        mov qword[history_page], rax
        xor ecx, ecx
dbg_LBB0_126:
        lea edx, [rcx + 1]
        mov dword[history_used], edx
        mov ecx, ecx
        imul rdx, rcx, 112
        lea rbx, [rax + rdx]
        mov rcx, qword[latest]
        mov qword[rax + rdx], rcx
        and qword[rax + rdx + 8], 0
        test rcx, rcx
        je dbg_LBB0_128
        mov qword[rcx + 8], rbx
dbg_LBB0_128:
        lea rdi, [rbx + 16]
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov qword[latest], rbx
dbg_LBB0_129:
        lea rdi, [dbg_L_str_59]
        call begin
        mov rdi, r14
        call append
        lea rdi, [line]
        call log_line
        mov rdi, r14
        call spaces
        mov rbx, rax
        mov rdi, rax
dbg_LBB0_130:
        movzx eax, byte[rdi]
        test eax, eax
        je dbg_LBB0_137
        cmp eax, 9
        je dbg_LBB0_136
        cmp eax, 32
        je dbg_LBB0_136
        lea ecx, [rax - 65]
        cmp cl, 25
        ja dbg_LBB0_135
        or al, 32
        mov byte[rdi], al
dbg_LBB0_135:
        inc rdi
        jmp dbg_LBB0_130
dbg_LBB0_136:
        mov byte[rdi], 0
        inc rdi
dbg_LBB0_137:
        call spaces
        mov r14b, byte[rbx]
        test r14b, r14b
        je dbg_LBB0_144
        mov r15, rax
        mov rdi, rbx
        lea rsi, [dbg_L_str_61]
        call equal
        test eax, eax
        jne dbg_LBB0_285
        mov rdi, rbx
        lea rsi, [dbg_L_str_62]
        call equal
        test eax, eax
        jne dbg_LBB0_285
        mov rdi, rbx
        lea rsi, [dbg_L_str_63]
        call equal
        test eax, eax
        jne dbg_LBB0_142
        mov rdi, rbx
        lea rsi, [dbg_L_str_64]
        call equal
        test eax, eax
        je dbg_LBB0_158
dbg_LBB0_142:
        lea rdi, [dbg_L_str_65]
        call log_line
        lea rdi, [dbg_L_str_66]
        call log_line
        lea rdi, [dbg_L_str_67]
        call log_line
        lea rdi, [dbg_L_str_68]
        call log_line
        lea rdi, [dbg_L_str_69]
dbg_LBB0_143:
        call log_line
dbg_LBB0_144:
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        xor esi, esi
        lea r15, [pixels]
        jmp dbg_LBB0_5
dbg_LBB0_145:
        mov rcx, qword[offset]
        cmp rcx, rdx
        jae dbg_LBB0_149
        mov rdi, qword[size]
        jmp dbg_LBB0_150
dbg_LBB0_147:
        cmp esi, 72
        sete al
        mov rbx, qword[latest]
        test rbx, rbx
        setne cl
        and cl, al
        mov esi, 0
        cmp cl, 1
        jne dbg_LBB0_5
        jmp dbg_LBB0_257
dbg_LBB0_148:
        lea rdi, [dbg_L_str_60]
        call log_line
        jmp dbg_LBB0_129
dbg_LBB0_149:
        mov rdi, qword[global_bytes]
        add rdi, rdx
dbg_LBB0_150:
        mov rdx, qword[following]
        cmp rdx, rdi
        jb dbg_LBB0_253
dbg_LBB0_151:
        cmp esi, 75
        sete cl
        mov edx, dword[caret]
        test edx, edx
        setne dil
        and dil, cl
        cmp dil, 1
        je dbg_LBB0_251
        cmp esi, 77
        sete dil
        mov ecx, dword[len]
        cmp edx, ecx
        setl r8b
        and r8b, dil
        cmp r8b, 1
        je dbg_LBB0_265
        cmp esi, 79
        je dbg_LBB0_271
        cmp esi, 71
        je dbg_LBB0_272
        movsxd rdi, ecx
        test edx, edx
        setne r8b
        cmp esi, 14
        sete r9b
        test r9b, r8b
        jne dbg_LBB0_275
        cmp edx, ecx
        setl r8b
        cmp esi, 83
        sete sil
        test sil, r8b
        jne dbg_LBB0_276
        mov esi, eax
        mov r8d, 255
        and esi, r8d
        add esi, -32
        cmp esi, 95
        setb sil
        cmp ecx, 92
        setl r8b
        and r8b, sil
        mov esi, 0
        cmp r8b, 1
        jne dbg_LBB0_5
        jmp dbg_LBB0_281
dbg_LBB0_158:
        mov rdi, rbx
        lea rsi, [dbg_L_str_70]
        call equal
        test eax, eax
        je dbg_LBB0_162
        mov rdi, r15
        lea rsi, [rbp - 72]
        call expression
        test eax, eax
        je dbg_LBB0_144
        lea rdi, [dbg_L_str_71]
        call begin
        mov rdi, qword[rbp - 72]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_72]
        call append
        mov rdi, qword[rbp - 72]
dbg_LBB0_161:
        call number
        lea rdi, [line]
        jmp dbg_LBB0_143
dbg_LBB0_162:
        mov rdi, rbx
        lea rsi, [dbg_L_str_73]
        call equal
        test eax, eax
        je dbg_LBB0_164
        mov rdi, r15
        jmp dbg_LBB0_166
dbg_LBB0_164:
        mov rdi, rbx
        lea rsi, [dbg_L_str_74]
        call equal
        test eax, eax
        je dbg_LBB0_167
        lea rdi, [path]
dbg_LBB0_166:
        call load_image
        jmp dbg_LBB0_144
dbg_LBB0_167:
        mov rdi, rbx
        lea rsi, [dbg_L_str_75]
        call equal
        test eax, eax
        je dbg_LBB0_178
        mov rdi, r15
        lea rsi, [rbp - 608]
        call read_owned
        lea rdi, [dbg_L_str_84]
        test rax, rax
        je dbg_LBB0_143
        mov r14, qword[rbp - 608]
        add r14, rax
        mov qword[rbp - 48], rax
        mov r15, rax
        xor ebx, ebx
        mov r12d, 9217
dbg_LBB0_170:
        cmp r15, r14
        jae dbg_LBB0_187
        mov rdi, r15
        call spaces
        cmp byte[rax], 48
        jne dbg_LBB0_174
        xor ecx, ecx
        cmp byte[rax + 1], 120
        sete cl
        add rbx, rcx
        jmp dbg_LBB0_174
dbg_LBB0_173:
        inc r15
dbg_LBB0_174:
        movzx eax, byte[r15]
        cmp eax, 13
        ja dbg_LBB0_173
        bt r12d, eax
        jae dbg_LBB0_173
        cmp r15, r14
        setae cl
        test al, al
        setne al
        inc r15
        or al, cl
        jne dbg_LBB0_170
        mov rdi, qword[rbp - 48]
        call release
        lea rdi, [dbg_L_str_85]
        jmp dbg_LBB0_143
dbg_LBB0_178:
        mov rdi, rbx
        lea rsi, [dbg_L_str_76]
        call equal
        test eax, eax
        je dbg_LBB0_224
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 608]
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_234
        mov rbx, rax
        cmp rax, 11
        cmovae rbx, r12
        lea r14, [rbp - 600]
        xor r15d, r15d
dbg_LBB0_181:
        cmp r15, rbx
        je dbg_LBB0_144
        lea rdi, [dbg_L_str_93]
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 608]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_94]
        call append
        mov edi, dword[rbp + r12 - 568]
        call number
        lea rdi, [dbg_L_str_95]
        call append
        xor r12d, r12d
dbg_LBB0_183:
        cmp r12, 32
        je dbg_LBB0_186
        mov al, byte[r14 + r12]
        test al, al
        je dbg_LBB0_186
        movsx edi, al
        call put
        inc r12
        jmp dbg_LBB0_183
dbg_LBB0_186:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp dbg_LBB0_181
dbg_LBB0_187:
        shl rbx, 4
        add rbx, 1104
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_235
        mov qword[rbp - 64], rax
        push 1
        pop r15
        push 4
        pop rax
        mov dword[rbp - 56], eax
        mov r13, qword[rbp - 48]
dbg_LBB0_189:
        mov r14b, byte[r13]
        movsxd r12, dword[rbp - 56]
        test r14b, r14b
        je dbg_LBB0_232
        mov rdi, r13
        call spaces
        mov rbx, rax
dbg_LBB0_191:
        inc r13
        test r14b, r14b
        je dbg_LBB0_196
        movzx eax, r14b
        cmp eax, 10
        je dbg_LBB0_195
        cmp eax, 13
        je dbg_LBB0_195
        mov r14b, byte[r13]
        jmp dbg_LBB0_191
dbg_LBB0_195:
        mov byte[r13 - 1], 0
        jmp dbg_LBB0_197
dbg_LBB0_196:
        dec r13
dbg_LBB0_197:
        mov al, byte[rbx]
        cmp al, 46
        jne dbg_LBB0_202
        mov rax, rbx
        inc rax
        mov cl, 46
        mov rdx, 4294967809
dbg_LBB0_199:
        cmp cl, 32
        ja dbg_LBB0_201
        movzx ecx, cl
        bt rdx, rcx
        jb dbg_LBB0_212
dbg_LBB0_201:
        mov cl, byte[rax]
        inc rax
        jmp dbg_LBB0_199
dbg_LBB0_202:
        test r15d, r15d
        mov r15d, 0
        je dbg_LBB0_189
        push 1
        pop r15
        cmp al, 48
        jne dbg_LBB0_189
        cmp byte[rbx + 1], 120
        jne dbg_LBB0_189
        add rbx, 2
        push -17
        pop rax
        xor r14d, r14d
dbg_LBB0_206:
        movsx ecx, byte[rbx]
        test ecx, ecx
        je dbg_LBB0_215
        lea edx, [rcx - 48]
        cmp dl, 9
        ja dbg_LBB0_209
        add ecx, -48
        jmp dbg_LBB0_211
dbg_LBB0_209:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja dbg_LBB0_215
        add edx, -87
        mov ecx, edx
dbg_LBB0_211:
        shl r14, 4
        mov ecx, ecx
        or r14, rcx
        inc rbx
        inc eax
        jmp dbg_LBB0_206
dbg_LBB0_212:
        mov byte[rax - 1], 0
        mov rdi, rbx
        lea rsi, [dbg_L_str_87]
        call equal
        push 1
        pop r15
        test eax, eax
        jne dbg_LBB0_189
        mov rdi, rbx
        lea rsi, [dbg_L_str_88]
        call equal
        test eax, eax
        jne dbg_LBB0_189
        mov rdi, rbx
        lea rsi, [dbg_L_str_89]
        call equal
        mov r15d, eax
        jmp dbg_LBB0_189
dbg_LBB0_215:
        push 1
        pop r15
        cmp eax, -16
        jb dbg_LBB0_189
        cmp cl, 32
        je dbg_LBB0_218
        movzx eax, cl
        cmp eax, 9
        jne dbg_LBB0_189
dbg_LBB0_218:
        mov rdi, rbx
        call spaces
        mov rcx, rax
dbg_LBB0_219:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja dbg_LBB0_221
        mov rsi, 4294967809
        bt rsi, rdx
        jb dbg_LBB0_222
dbg_LBB0_221:
        inc rcx
        jmp dbg_LBB0_219
dbg_LBB0_222:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r15
        je dbg_LBB0_189
        lea ecx, [r12 + 1]
        mov dword[rbp - 56], ecx
        shl r12, 4
        mov rcx, qword[rbp - 64]
        mov qword[rcx + r12], rax
        mov qword[rcx + r12 + 8], r14
        jmp dbg_LBB0_189
dbg_LBB0_224:
        mov rdi, rbx
        lea rsi, [dbg_L_str_77]
        call equal
        test eax, eax
        jne dbg_LBB0_226
        mov rdi, rbx
        lea rsi, [dbg_L_str_78]
        call equal
        test eax, eax
        je dbg_LBB0_241
dbg_LBB0_226:
        cmp qword[size], 0
        je dbg_LBB0_240
        cmp byte[r15], 0
        je dbg_LBB0_245
        mov rdi, r15
        lea rsi, [rbp - 72]
        call expression
        test eax, eax
        je dbg_LBB0_144
        mov rcx, qword[rbp - 72]
        mov rax, rcx
        mov rdx, qword[size]
        sub rax, qword[base]
        jae dbg_LBB0_242
dbg_LBB0_230:
        mov rax, rcx
        cmp rcx, rdx
        jb dbg_LBB0_244
        lea rdi, [dbg_L_str_80]
        jmp dbg_LBB0_143
dbg_LBB0_232:
        cmp dword[rbp - 56], 4
        jne dbg_LBB0_236
        mov rdi, qword[rbp - 64]
        call release
        mov rdi, qword[rbp - 48]
        call release
        lea rdi, [dbg_L_str_90]
        lea r13, [image_row.row]
        jmp dbg_LBB0_143
dbg_LBB0_234:
        lea rdi, [dbg_L_str_92]
        jmp dbg_LBB0_143
dbg_LBB0_235:
        mov rdi, qword[rbp - 48]
        call release
        lea rdi, [dbg_L_str_86]
        jmp dbg_LBB0_143
dbg_LBB0_236:
        call builtins
        xor eax, eax
        lea rcx, [basic]
        lea r13, [image_row.row]
        mov rdx, qword[rbp - 64]
dbg_LBB0_237:
        cmp rax, 64
        je dbg_LBB0_239
        movups xmm0, dqword[rax + rcx]
        movups dqword[rdx + rax], xmm0
        add rax, 16
        jmp dbg_LBB0_237
dbg_LBB0_239:
        mov rax, qword[rbp - 48]
        mov qword[map], rax
        mov qword[symbols], rdx
        shl r12, 4
        and qword[rdx + r12], 0
        lea rdi, [dbg_L_str_91]
        call begin
        mov eax, dword[rbp - 56]
        add eax, -4
        movsxd rdi, eax
        jmp dbg_LBB0_161
dbg_LBB0_240:
        lea rdi, [dbg_L_str_79]
        jmp dbg_LBB0_143
dbg_LBB0_241:
        lea rdi, [dbg_L_str_81]
        jmp dbg_LBB0_143
dbg_LBB0_242:
        cmp rax, rdx
        jb dbg_LBB0_244
        lea rsi, [rax - 134217728]
        cmp rsi, qword[global_bytes]
        jae dbg_LBB0_230
dbg_LBB0_244:
        mov qword[offset], rax
        mov r14b, byte[rbx]
dbg_LBB0_245:
        and dword[pages], 0
        xor eax, eax
        cmp r14b, 117
        sete al
        mov dword[code], eax
        jmp dbg_LBB0_144
dbg_LBB0_246:
        cmp dword[len], 0
        jne dbg_LBB0_248
        cmp qword[browsing], 0
        je dbg_LBB0_285
dbg_LBB0_248:
        and qword[browsing], 0
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp dbg_LBB0_4
dbg_LBB0_249:
        movsxd rax, dword[pages]
        test rax, rax
        je dbg_LBB0_263
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        lea rcx, [previous]
        mov rax, qword[rcx + 8*rax - 8]
        jmp dbg_LBB0_274
dbg_LBB0_251:
        dec edx
        jmp dbg_LBB0_266
dbg_LBB0_252:
        mov rbx, qword[rax + 8]
        jmp dbg_LBB0_258
dbg_LBB0_253:
        mov eax, dword[pages]
        cmp eax, 64
        lea rdi, [previous]
        jne dbg_LBB0_268
        push 1
        pop rax
dbg_LBB0_255:
        cmp rax, 64
        je dbg_LBB0_267
        mov rsi, qword[rdi + 8*rax]
        mov qword[rdi + 8*rax - 8], rsi
        inc rax
        jmp dbg_LBB0_255
dbg_LBB0_257:
        lea rdi, [draft]
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov eax, dword[caret]
        mov dword[draft_caret], eax
dbg_LBB0_258:
        mov qword[browsing], rbx
        lea rsi, [rbx + 16]
        test rbx, rbx
        lea rax, [draft]
        cmove rsi, rax
        mov rdi, r14
        push 92
        pop rdx
        call copy
        xor eax, eax
dbg_LBB0_259:
        cmp byte[rax + r14], 0
        lea rax, [rax + 1]
        jne dbg_LBB0_259
        dec eax
        mov dword[len], eax
        test rbx, rbx
        jne dbg_LBB0_262
        mov eax, dword[draft_caret]
dbg_LBB0_262:
        mov dword[caret], eax
        jmp dbg_LBB0_4
dbg_LBB0_263:
        mov rax, qword[offset]
        cmp rax, 134217728
        jb dbg_LBB0_269
        lea rcx, [rax - 134217921]
        add rax, -192
        cmp rcx, -193
        cmovae rax, rdx
        jmp dbg_LBB0_274
dbg_LBB0_265:
        inc edx
dbg_LBB0_266:
        mov dword[caret], edx
        jmp dbg_LBB0_4
dbg_LBB0_267:
        push 63
        pop rax
dbg_LBB0_268:
        lea esi, [rax + 1]
        mov dword[pages], esi
        cdqe
        mov qword[rdi + 8*rax], rcx
        mov qword[offset], rdx
        jmp dbg_LBB0_4
dbg_LBB0_269:
        cmp dword[code], 0
        je dbg_LBB0_273
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        mov qword[offset], rcx
        jmp dbg_LBB0_4
dbg_LBB0_271:
        mov dword[caret], ecx
        jmp dbg_LBB0_4
dbg_LBB0_272:
        and dword[caret], 0
        jmp dbg_LBB0_4
dbg_LBB0_273:
        sub rax, 192
        mov ecx, 0
        cmovb rax, rcx
dbg_LBB0_274:
        mov qword[offset], rax
        jmp dbg_LBB0_4
dbg_LBB0_275:
        dec edx
        mov dword[caret], edx
dbg_LBB0_276:
        movsxd rax, edx
dbg_LBB0_277:
        cmp rax, rdi
        jge dbg_LBB0_279
        mov dl, byte[rax + r14 + 1]
        mov byte[rax + r14], dl
        inc rax
        jmp dbg_LBB0_277
dbg_LBB0_279:
        dec ecx
dbg_LBB0_280:
        mov dword[len], ecx
        jmp dbg_LBB0_4
dbg_LBB0_281:
        movsxd rsi, edx
dbg_LBB0_282:
        cmp rdi, rsi
        jl dbg_LBB0_284
        mov r8b, byte[rdi + r14]
        mov byte[rdi + r14 + 1], r8b
        dec rdi
        jmp dbg_LBB0_282
dbg_LBB0_284:
        inc edx
        mov dword[caret], edx
        mov byte[rsi + r14], al
        inc ecx
        jmp dbg_LBB0_280
dbg_LBB0_285:
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
builtins:
        mov rdi, qword[map]
        test rdi, rdi
        je dbg_LBB1_2
        push rbp
        mov rbp, rsp
        call release
        mov rdi, qword[symbols]
        call release
        and qword[map], 0
        pop rbp
dbg_LBB1_2:
        lea rax, [basic]
        mov qword[symbols], rax
        mov rax, qword[base]
        lea rcx, [dbg_L_str_2]
        mov qword[basic], rcx
        mov qword[basic+8], rax
        mov rcx, qword[entry]
        lea rdx, [dbg_L_str_3]
        mov qword[basic+16], rdx
        mov qword[basic+24], rcx
        mov rcx, qword[size]
        lea rdx, [dbg_L_str_4]
        mov qword[basic+32], rdx
        mov qword[basic+40], rcx
        add rax, qword[offset]
        lea rcx, [dbg_L_str_5]
        mov qword[basic+48], rcx
        mov qword[basic+56], rax
        and qword[basic+64], 0
        ret
log_line:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        mov eax, dword[logged]
        lea ecx, [rax + 1]
        mov dword[logged], ecx
        push 11
        pop rcx
        cdq
        idiv ecx
        movsxd rax, edx
        imul rax, rax, 93
        lea rdi, [messages]
        add rdi, rax
        push 92
        pop rdx
        pop rbp
        jmp copy
load_image:
        cmp byte[rdi], 0
        je dbg_LBB3_27
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        lea rsi, [rbp - 72]
        call read_owned
        test rax, rax
        je dbg_LBB3_2
        mov r14, rax
        mov r15, qword[rbp - 72]
        cmp r15, 8
        mov qword[rbp - 64], r15
        jb dbg_LBB3_4
        push 8
        pop rsi
        mov rdi, r14
        call little
        mov rcx, 3544421212362126923
        cmp rax, rcx
        jne dbg_LBB3_4
        cmp r15, 24
        jb dbg_LBB3_25
        lea rdi, [r14 + 16]
        push 8
        pop rsi
        call little
        mov r12, rax
        lea rdi, [r14 + 12]
        push 4
        pop rsi
        call little
        cmp r12, 7
        jbe dbg_LBB3_8
dbg_LBB3_25:
        mov rdi, r14
        call release
        lea rdi, [dbg_L_str_9]
        jmp dbg_LBB3_26
dbg_LBB3_27:
        lea rdi, [dbg_L_str_6]
        jmp log_line
dbg_LBB3_4:
        mov qword[rbp - 56], r14
        mov qword[rbp - 48], 0
        xor r12d, r12d
        xor r15d, r15d
        xor r14d, r14d
        xor r13d, r13d
dbg_LBB3_22:
        mov rdi, qword[image]
        call release
        mov rax, qword[rbp - 56]
        mov qword[image], rax
        mov qword[rx_bytes], r15
        mov qword[global_bytes], r14
        and dword[pages], 0
        mov qword[base], r12
        mov rax, qword[rbp - 64]
        mov qword[size], rax
        add r12, r13
        mov qword[entry], r12
        mov qword[offset], r13
        mov rax, qword[rbp - 48]
        mov dword[code], eax
        lea rax, [path]
        cmp rbx, rax
        je dbg_LBB3_24
        lea rdi, [path]
        mov rsi, rbx
        mov edx, 4095
        call copy
dbg_LBB3_24:
        call builtins
        lea rdi, [dbg_L_str_8]
        call begin
        lea rdi, [path]
        call append
        lea rdi, [line]
        jmp dbg_LBB3_26
dbg_LBB3_2:
        lea rdi, [dbg_L_str_7]
dbg_LBB3_26:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
dbg_LBB3_8:
        mov ecx, r12d
        and ecx, 2
        test r12b, 4
        lea rcx, [8*rcx + 24]
        push 48
        pop r15
        cmove r15, rcx
        lea rdi, [r14 + 8]
        push 4
        pop rsi
        mov r13, rax
        call little
        cmp rax, r15
        jne dbg_LBB3_25
        mov rcx, r13
        cmp r13, qword[rbp - 64]
        jae dbg_LBB3_25
        cmp rcx, r15
        jb dbg_LBB3_25
        test r12b, 4
        jne dbg_LBB3_12
        cmp qword[rbp - 64], 2097152
        ja dbg_LBB3_25
        mov qword[rbp - 56], r14
        mov r12, 4299161600
        push 1
        pop rax
        mov qword[rbp - 48], rax
        xor r15d, r15d
        xor r14d, r14d
        mov r13, rcx
        jmp dbg_LBB3_22
dbg_LBB3_12:
        test r12b, 2
        jne dbg_LBB3_15
        lea rdi, [r14 + 24]
        push 8
        pop rsi
        call little
        test rax, rax
        jne dbg_LBB3_25
        lea rdi, [r14 + 32]
        push 8
        pop rsi
        call little
        test rax, rax
        jne dbg_LBB3_25
dbg_LBB3_15:
        lea rdi, [r14 + 40]
        push 4
        pop r15
        mov esi, r15d
        call little
        mov r12, rax
        mov rdi, r14
        add rdi, 44
        mov esi, r15d
        call little
        test r12w, 4095
        jne dbg_LBB3_25
        cmp r13, r12
        jae dbg_LBB3_25
        mov rcx, qword[rbp - 64]
        sub rcx, r12
        jb dbg_LBB3_25
        cmp rcx, rax
        seta sil
        cmp rax, 268435457
        setae cl
        or cl, sil
        jne dbg_LBB3_25
        mov qword[rbp - 56], r14
        mov r15, r12
        mov r12, 17179869184
        push 1
        pop rcx
        mov qword[rbp - 48], rcx
        mov r14, rax
        jmp dbg_LBB3_22
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je dbg_LBB4_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
dbg_LBB4_1:
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
dbg_LBB5_1:
        cmp eax, ecx
        je dbg_LBB5_4
        mov dl, byte[rsi + rcx]
        test dl, dl
        je dbg_LBB5_4
        mov byte[rdi + rcx], dl
        inc rcx
        jmp dbg_LBB5_1
dbg_LBB5_4:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
read_owned:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rsi, rdi
        xor r12d, r12d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB6_12
        mov rbx, rax
        mov qword[rbp - 48], r14
        xor r12d, r12d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r15, rax
        add rax, -67108865
        cmp rax, -67108864
        jb dbg_LBB6_11
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne dbg_LBB6_11
        lea r13, [r15 + 1]
        xor r12d, r12d
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB6_11
        mov r14, rax
        xor r12d, r12d
dbg_LBB6_5:
        lea rdx, [r14 + r12]
        mov rcx, r13
        sub rcx, r12
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB6_8
        mov rcx, r15
        sub rcx, r12
        cmp rax, rcx
        jg dbg_LBB6_8
        test rax, rax
        setne cl
        cmp r15, r12
        setle dl
        or dl, cl
        je dbg_LBB6_8
        add r12, rax
        test rax, rax
        jne dbg_LBB6_5
        mov byte[r14 + r15], 0
        mov rax, qword[rbp - 48]
        mov qword[rax], r15
        mov r12, r14
        jmp dbg_LBB6_11
dbg_LBB6_8:
        mov rdi, r14
        call release
        xor r12d, r12d
dbg_LBB6_11:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
dbg_LBB6_12:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
little:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
        mov rdx, rcx
dbg_LBB7_1:
        sub rdx, 1
        jb dbg_LBB7_3
        shl rax, 8
        movzx ecx, byte[rdi + rcx - 1]
        or rax, rcx
        mov rcx, rdx
        jmp dbg_LBB7_1
dbg_LBB7_3:
        pop rbp
        ret
begin:
        push rbp
        mov rbp, rsp
        and dword[pos], 0
        mov byte[line], 0
        pop rbp
        jmp append
append:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
dbg_LBB9_1:
        mov al, byte[rbx]
        test al, al
        je dbg_LBB9_4
        cmp dword[pos], 91
        jg dbg_LBB9_4
        inc rbx
        movsx edi, al
        call put
        jmp dbg_LBB9_1
dbg_LBB9_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        movsxd rcx, dword[pos]
        lea rax, [line]
        cmp rcx, 91
        jg dbg_LBB10_2
        mov byte[rcx + rax], dil
        inc ecx
        mov dword[pos], ecx
dbg_LBB10_2:
        movsxd rcx, ecx
        mov byte[rcx + rax], 0
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov eax, esi
        lea r14, [4*rax - 4]
        lea r15, [dbg_L_str_18]
dbg_LBB11_1:
        cmp r14, -4
        je dbg_LBB11_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp dbg_LBB11_1
dbg_LBB11_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
reg_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        cmp edi, 7
        ja dbg_LBB12_2
        test r14d, r14d
        push 101
        pop rax
        push 114
        pop rdi
        cmove edi, eax
        call put
        mov ebx, ebx
        lea r14, [reg_name.names]
        movsx edi, byte[r14 + 2*rbx]
        add rbx, rbx
        call put
        mov eax, ebx
        mov al, byte[rax + r14 + 1]
        jmp dbg_LBB12_4
dbg_LBB12_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je dbg_LBB12_3
        pop rbx
        pop r14
        pop rbp
        ret
dbg_LBB12_3:
        mov al, 100
dbg_LBB12_4:
        movsx edi, al
        pop rbx
        pop r14
        pop rbp
        jmp put
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 10
        pop r14
        cmp rdi, 10
        jb dbg_LBB13_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
dbg_LBB13_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        movzx edi, dl
        pop rbx
        pop r14
        pop rbp
        jmp put
spaces:
        push rbp
        mov rbp, rsp
        mov rax, rdi
dbg_LBB14_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je dbg_LBB14_3
        cmp ecx, 9
        jne dbg_LBB14_4
dbg_LBB14_3:
        inc rax
        jmp dbg_LBB14_1
dbg_LBB14_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
dbg_LBB15_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je dbg_LBB15_4
        cmp cl, dl
        jne dbg_LBB15_4
        inc rax
        jmp dbg_LBB15_1
dbg_LBB15_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
expression:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rsi
        mov rax, qword[offset]
        add rax, qword[base]
        mov rsi, qword[symbols]
        mov qword[rsi + 56], rax
        call evaluate
        mov ebx, eax
        test eax, eax
        je dbg_LBB16_2
        cmp ebx, 2
        lea rax, [dbg_L_str_82]
        lea rdi, [dbg_L_str_83]
        cmove rdi, rax
        call log_line
dbg_LBB16_2:
        xor eax, eax
        test ebx, ebx
        sete al
        add rsp, 8
        pop rbx
        pop rbp
        ret
dbg_L_str:
        db 77,84,68,66,71,32,32,32,32,32,78,97,116,105,118,101,32,105,109,97,103,101,32,105,110,115,112,101,99,116,105,111,110,32,32,32,32,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,99,111,109,109,97,110,100,115,32,111,114,32,113,117,105,116,32,116,111,32,99,108,111,115,101,46,0
dbg_L_str_1:
        db 72,101,120,97,100,101,99,105,109,97,108,32,101,120,112,114,101,115,115,105,111,110,115,58,32,63,32,40,49,48,32,43,32,50,41,32,42,32,52,32,32,32,32,32,32,76,105,118,101,32,100,101,98,117,103,103,105,110,103,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_2:
        db 98,97,115,101,0
dbg_L_str_3:
        db 101,110,116,114,121,0
dbg_L_str_4:
        db 115,105,122,101,0
dbg_L_str_5:
        db 36,0
dbg_L_str_6:
        db 80,114,111,118,105,100,101,32,97,32,102,105,108,101,32,112,97,116,104,46,0
dbg_L_str_7:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,109,97,103,101,32,40,101,109,112,116,121,44,32,109,105,115,115,105,110,103,32,111,114,32,108,97,114,103,101,114,32,116,104,97,110,32,54,52,32,77,105,66,41,46,0
dbg_L_str_8:
        db 76,111,97,100,101,100,32,0
dbg_L_str_9:
        db 73,110,118,97,108,105,100,32,75,54,52,65,80,80,48,49,32,104,101,97,100,101,114,32,111,114,32,101,110,116,114,121,32,111,102,102,115,101,116,46,0
dbg_L_str_10:
        db 67,79,68,69,32,32,32,0
dbg_L_str_11:
        db 68,65,84,65,32,32,32,0
dbg_L_str_12:
        db 66,65,83,69,32,0
dbg_L_str_13:
        db 32,32,32,32,69,78,84,82,89,32,0
dbg_L_str_14:
        db 32,32,32,32,83,73,90,69,32,0
dbg_L_str_15:
        db 85,115,101,32,108,111,97,100,32,60,112,97,116,104,62,32,116,111,32,105,110,115,112,101,99,116,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,111,114,32,114,97,119,32,102,105,108,101,46,0
dbg_L_str_16:
        db 1 dup 0
dbg_L_str_17:
        db 62,0
dbg_L_str_18:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
dbg_L_str_19:
        db 115,121,115,99,97,108,108,0
dbg_L_str_20:
        db 114,101,116,0
dbg_L_str_21:
        db 110,111,112,0
dbg_L_str_22:
        db 99,108,100,0
dbg_L_str_23:
        db 108,101,97,118,101,0
dbg_L_str_24:
        db 112,117,115,104,32,0
dbg_L_str_25:
        db 112,111,112,32,0
dbg_L_str_26:
        db 109,111,118,32,0
dbg_L_str_27:
        db 44,32,0
dbg_L_str_28:
        db 99,97,108,108,32,0
dbg_L_str_29:
        db 106,109,112,32,0
        align 4
instruction.branch.rel:
        dd dbg_L_str_30-instruction.branch.rel
        dd dbg_L_str_31-instruction.branch.rel
        dd dbg_L_str_32-instruction.branch.rel
        dd dbg_L_str_33-instruction.branch.rel
        dd dbg_L_str_34-instruction.branch.rel
        dd dbg_L_str_35-instruction.branch.rel
        dd dbg_L_str_36-instruction.branch.rel
        dd dbg_L_str_37-instruction.branch.rel
        dd dbg_L_str_38-instruction.branch.rel
        dd dbg_L_str_39-instruction.branch.rel
        dd dbg_L_str_40-instruction.branch.rel
        dd dbg_L_str_41-instruction.branch.rel
        dd dbg_L_str_42-instruction.branch.rel
        dd dbg_L_str_43-instruction.branch.rel
        dd dbg_L_str_44-instruction.branch.rel
        dd dbg_L_str_45-instruction.branch.rel
dbg_L_str_30:
        db 106,111,0
dbg_L_str_31:
        db 106,110,111,0
dbg_L_str_32:
        db 106,98,0
dbg_L_str_33:
        db 106,97,101,0
dbg_L_str_34:
        db 106,101,0
dbg_L_str_35:
        db 106,110,101,0
dbg_L_str_36:
        db 106,98,101,0
dbg_L_str_37:
        db 106,97,0
dbg_L_str_38:
        db 106,115,0
dbg_L_str_39:
        db 106,110,115,0
dbg_L_str_40:
        db 106,112,0
dbg_L_str_41:
        db 106,110,112,0
dbg_L_str_42:
        db 106,108,0
dbg_L_str_43:
        db 106,103,101,0
dbg_L_str_44:
        db 106,108,101,0
dbg_L_str_45:
        db 106,103,0
dbg_L_str_46:
        db 106,109,112,0
dbg_L_str_47:
        db 108,101,97,32,0
dbg_L_str_48:
        db 44,32,91,0
dbg_L_str_49:
        db 116,101,115,116,32,0
dbg_L_str_50:
        db 97,100,100,32,0
dbg_L_str_51:
        db 115,117,98,32,0
dbg_L_str_52:
        db 99,109,112,32,0
dbg_L_str_53:
        db 120,111,114,32,0
        align 4
instruction.alu.rel:
        dd dbg_L_str_50-instruction.alu.rel
        dd dbg_L_str_54-instruction.alu.rel
        dd dbg_L_str_55-instruction.alu.rel
        dd dbg_L_str_56-instruction.alu.rel
        dd dbg_L_str_57-instruction.alu.rel
        dd dbg_L_str_51-instruction.alu.rel
        dd dbg_L_str_53-instruction.alu.rel
        dd dbg_L_str_52-instruction.alu.rel
dbg_L_str_54:
        db 111,114,32,0
dbg_L_str_55:
        db 97,100,99,32,0
dbg_L_str_56:
        db 115,98,98,32,0
dbg_L_str_57:
        db 97,110,100,32,0
dbg_L_str_58:
        db 100,98,32,0
        align 16
reg_name.names:
        db 97,120,99,120,100,120,98,120,115,112,98,112,115,105,100,105,0
dbg_L_str_59:
        db 62,32,0
dbg_L_str_60:
        db 67,97,110,110,111,116,32,101,120,116,101,110,100,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,46,0
dbg_L_str_61:
        db 113,117,105,116,0
dbg_L_str_62:
        db 101,120,105,116,0
dbg_L_str_63:
        db 104,0
dbg_L_str_64:
        db 104,101,108,112,0
dbg_L_str_65:
        db 108,111,97,100,32,60,102,105,108,101,62,32,32,32,32,114,101,108,111,97,100,32,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,71,78,85,32,109,97,112,62,32,32,32,32,112,115,32,32,32,32,113,117,105,116,0
dbg_L_str_66:
        db 100,32,91,97,100,100,114,101,115,115,93,32,32,32,32,104,101,120,32,100,117,109,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,32,98,97,115,105,99,32,120,56,54,45,54,52,32,108,105,115,116,105,110,103,0
dbg_L_str_67:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,104,101,120,32,99,111,110,115,116,97,110,116,115,44,32,115,121,109,98,111,108,115,44,32,98,97,115,101,44,32,101,110,116,114,121,44,32,115,105,122,101,44,32,36,44,32,43,32,45,32,42,32,47,32,40,32,41,0
dbg_L_str_68:
        db 80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,32,32,32,32,32,32,85,112,47,68,111,119,110,32,32,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,32,32,32,32,32,32,69,115,99,32,32,32,99,108,101,97,114,32,47,32,113,117,105,116,0
dbg_L_str_69:
        db 79,102,102,108,105,110,101,32,105,109,97,103,101,115,32,111,110,108,121,46,32,76,105,118,101,32,114,101,103,105,115,116,101,114,115,44,32,101,120,101,99,117,116,105,111,110,32,99,111,110,116,114,111,108,32,97,110,100,32,98,114,101,97,107,112,111,105,110,116,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_70:
        db 63,0
dbg_L_str_71:
        db 61,32,0
dbg_L_str_72:
        db 104,32,32,32,32,0
dbg_L_str_73:
        db 108,111,97,100,0
dbg_L_str_74:
        db 114,101,108,111,97,100,0
dbg_L_str_75:
        db 108,111,97,100,45,115,121,109,98,111,108,115,0
dbg_L_str_76:
        db 112,115,0
dbg_L_str_77:
        db 100,0
dbg_L_str_78:
        db 117,0
dbg_L_str_79:
        db 78,111,32,105,109,97,103,101,32,108,111,97,100,101,100,46,0
dbg_L_str_80:
        db 65,100,100,114,101,115,115,32,111,117,116,115,105,100,101,32,105,109,97,103,101,46,0
dbg_L_str_81:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,116,104,101,32,97,118,97,105,108,97,98,108,101,32,111,102,102,108,105,110,101,32,99,111,109,109,97,110,100,115,46,0
dbg_L_str_82:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,46,0
dbg_L_str_83:
        db 69,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,101,114,114,111,114,32,111,114,32,117,110,107,110,111,119,110,32,115,121,109,98,111,108,46,0
dbg_L_str_84:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,54,52,32,77,105,66,41,46,0
dbg_L_str_85:
        db 73,110,118,97,108,105,100,32,109,97,112,32,102,105,108,101,46,0
dbg_L_str_86:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,32,102,111,114,32,115,121,109,98,111,108,115,46,0
dbg_L_str_87:
        db 46,116,101,120,116,0
dbg_L_str_88:
        db 46,100,97,116,97,0
dbg_L_str_89:
        db 46,98,115,115,0
dbg_L_str_90:
        db 78,111,32,115,121,109,98,111,108,115,32,102,111,117,110,100,46,0
dbg_L_str_91:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
dbg_L_str_92:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_93:
        db 80,73,68,32,0
dbg_L_str_94:
        db 32,32,32,116,104,114,101,97,100,115,32,0
dbg_L_str_95:
        db 32,32,32,0
virtual at mtdbg_bss
        align 8
map:
        rb 8
        align 8
symbols:
        rb 8
        align 16
basic:
        rb 1104
        align 8
base:
        rb 8
        align 8
entry:
        rb 8
        align 8
size:
        rb 8
        align 8
offset:
        rb 8
        align 16
messages:
        rb 1023
        align 4
logged:
        rb 4
        align 8
image:
        rb 8
        align 8
rx_bytes:
        rb 8
        align 8
global_bytes:
        rb 8
        align 4
pages:
        rb 4
        align 4
code:
        rb 4
        align 16
path:
        rb 4096
        align 16
line:
        rb 93
        align 4
pos:
        rb 4
        align 8
following:
        rb 8
        align 16
input:
        rb 93
        align 4
caret:
        rb 4
        align 16
image_row.row:
        rb 16
        align 4
len:
        rb 4
        align 8
browsing:
        rb 8
        align 16
previous:
        rb 512
        align 8
history_page:
        rb 8
        align 4
history_used:
        rb 4
        align 8
latest:
        rb 8
        align 16
draft:
        rb 93
        align 4
draft_caret:
        rb 4
end virtual
