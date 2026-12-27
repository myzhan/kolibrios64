; Generated native x86-64 assembly.
mtdbg_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 584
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
        mov r15d, 47520
        lea r10, [pixels]
dbg_LBB0_4:
        xor esi, esi
dbg_LBB0_5:
        cmp rsi, 356352
        jne dbg_LBB0_9
        xor eax, eax
dbg_LBB0_7:
        cmp rax, 760
        je dbg_LBB0_10
        mov dword[r10 + 4*rax + 1320976], r15d
        mov dword[r10 + 4*rax + 749584], r15d
        mov dword[r10 + 4*rax + 86032], r15d
        inc rax
        jmp dbg_LBB0_7
dbg_LBB0_9:
        mov dword[r10 + 4*rsi], 1910575
        inc rsi
        jmp dbg_LBB0_5
dbg_LBB0_10:
        cmp dword[code], 0
        lea rdi, [dbg_L_str_11]
        lea rax, [dbg_L_str_12]
        cmove rdi, rax
        call begin
        lea rdi, [dbg_L_str_13]
        call append
        mov rdi, qword[base]
        push 16
        pop rbx
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_14]
        call append
        mov rdi, qword[entry]
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_15]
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
        mov r15, qword[offset]
        mov qword[following], r15
        cmp qword[size], 0
        jne dbg_LBB0_12
        push 8
        pop rdi
        push 36
        pop rsi
        mov edx, 2273612
        lea rcx, [dbg_L_str_16]
        call draw_text
        mov r15, qword[following]
dbg_LBB0_12:
        xor r13d, r13d
dbg_LBB0_13:
        cmp r13d, 11
        ja dbg_LBB0_100
        mov rbx, qword[size]
        sub rbx, r15
        jbe dbg_LBB0_100
        mov rcx, qword[image]
        add rcx, r15
        mov qword[rbp - 80], rcx
        imul r14d, r13d, 17
        add r14d, 36
        lea r12, [dbg_L_str_17]
        mov rdi, r12
        call begin
        add r15, qword[base]
        mov rdi, r15
        push 16
        pop rsi
        call hex
        mov dword[rbp - 72], r13d
        test r13d, r13d
        mov edx, 47520
        mov eax, 15504128
        cmove edx, eax
        push 8
        pop rdi
        mov dword[rbp - 56], r14d
        mov esi, r14d
        lea rcx, [line]
        call draw_text
        mov rdi, r12
        call begin
        cmp dword[code], 0
        je dbg_LBB0_23
        xor r12d, r12d
        mov edx, 0
        cmp rbx, 2
        mov r14, qword[rbp - 80]
        jb dbg_LBB0_18
        movzx edx, byte[r14]
        mov eax, edx
        and eax, -16
        xor r12d, r12d
        cmp eax, 64
        sete r12b
        mov eax, 0
        cmovne edx, eax
dbg_LBB0_18:
        mov r9, qword[following]
        add r9, qword[base]
        mov r15d, r12d
        mov cl, byte[r14 + r15]
        inc r15
        movzx eax, cl
        mov r13d, edx
        and r13d, 8
        lea r8d, [8*rdx]
        and r8d, 8
        test edx, edx
        jne dbg_LBB0_32
        cmp cl, 15
        jne dbg_LBB0_32
        cmp rbx, r15
        jbe dbg_LBB0_52
        cmp byte[r14 + r15], 5
        jne dbg_LBB0_52
        lea rdi, [dbg_L_str_20]
        call append
        push 2
        pop r12
        mov ebx, r12d
        jmp dbg_LBB0_81
dbg_LBB0_23:
        cmp rbx, 16
        push 16
        pop rax
        cmovae rbx, rax
        xor r15d, r15d
        push 46
        pop r12
        mov r14, qword[rbp - 80]
dbg_LBB0_24:
        cmp rbx, r15
        je dbg_LBB0_26
        movzx edi, byte[r14 + r15]
        push 2
        pop rsi
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp dbg_LBB0_24
dbg_LBB0_26:
        mov edi, 150
        mov esi, dword[rbp - 56]
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_17]
        call begin
        xor r15d, r15d
dbg_LBB0_27:
        cmp rbx, r15
        je dbg_LBB0_31
        movzx eax, byte[r14 + r15]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb dbg_LBB0_30
        mov eax, r12d
dbg_LBB0_30:
        movsx edi, al
        call put
        inc r15
        jmp dbg_LBB0_27
dbg_LBB0_31:
        mov edi, 548
        mov esi, dword[rbp - 56]
        mov edx, 16777215
        jmp dbg_LBB0_87
dbg_LBB0_32:
        test edx, edx
        jne dbg_LBB0_35
        cmp cl, -61
        jne dbg_LBB0_35
        lea rdi, [dbg_L_str_21]
        jmp dbg_LBB0_44
dbg_LBB0_35:
        test edx, edx
        jne dbg_LBB0_38
        cmp al, -112
        jne dbg_LBB0_38
        lea rdi, [dbg_L_str_22]
        jmp dbg_LBB0_44
dbg_LBB0_38:
        test edx, edx
        jne dbg_LBB0_41
        cmp cl, -4
        jne dbg_LBB0_41
        lea rdi, [dbg_L_str_23]
        jmp dbg_LBB0_44
dbg_LBB0_41:
        test edx, edx
        jne dbg_LBB0_46
        cmp al, -55
        jne dbg_LBB0_46
        lea rdi, [dbg_L_str_24]
dbg_LBB0_44:
        call append
        push 1
        pop rax
        mov ebx, eax
dbg_LBB0_45:
        lea r15, [line]
        push 2
        pop r12
        jmp dbg_LBB0_82
dbg_LBB0_46:
        mov r11d, eax
        and r11d, 7
        or r11d, r8d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne dbg_LBB0_48
        cmp al, 88
        lea rdi, [dbg_L_str_26]
        lea rax, [dbg_L_str_25]
        cmovb rdi, rax
        mov ebx, r11d
        call append
        mov edi, ebx
        push 1
        pop rsi
        call reg_name
        mov ebx, r15d
        jmp dbg_LBB0_45
dbg_LBB0_48:
        mov esi, eax
        and sil, -8
        mov r10d, r15d
        cmp sil, -72
        jne dbg_LBB0_50
        xor esi, esi
        test r13d, r13d
        setne sil
        lea edi, [r15 + 4*rsi]
        add edi, 4
        mov qword[rbp - 64], rdi
        cmp rbx, rdi
        jae dbg_LBB0_95
dbg_LBB0_50:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne dbg_LBB0_52
        lea esi, [r12 + 5]
        mov qword[rbp - 64], rsi
        cmp rbx, rsi
        jae dbg_LBB0_96
dbg_LBB0_52:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne dbg_LBB0_57
        cmp rbx, r15
        jbe dbg_LBB0_57
        mov r13, r9
        lea rdi, [dbg_L_str_47]
        cmp eax, 235
        je dbg_LBB0_56
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
dbg_LBB0_56:
        call append
        push 32
        pop rbx
        mov edi, ebx
        call put
        movsx rax, byte[r14 + r15]
        add r13, r15
        lea rdi, [rax + r13]
        inc rdi
        push 16
        pop rsi
        call hex
        or r12d, 2
        mov eax, r12d
        lea r15, [line]
        push 2
        pop r12
        mov r13d, ebx
        mov rbx, rax
        jmp dbg_LBB0_83
dbg_LBB0_57:
        cmp rbx, r15
        jbe dbg_LBB0_74
        cmp eax, 57
        ja dbg_LBB0_60
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb dbg_LBB0_62
dbg_LBB0_60:
        lea esi, [rax - 133]
        cmp esi, 8
        ja dbg_LBB0_74
        mov edi, 337
        bt edi, esi
        jae dbg_LBB0_74
dbg_LBB0_62:
        lea esi, [r12 + 2]
        mov qword[rbp - 64], rsi
        movzx r10d, byte[r14 + r15]
        mov esi, r10d
        shr esi, 3
        and esi, 7
        and edx, 4
        lea esi, [rsi + 2*rdx]
        mov edx, r10d
        and edx, -57
        cmp edx, 5
        jne dbg_LBB0_66
        cmp rax, 141
        je dbg_LBB0_65
        cmp eax, 139
        jne dbg_LBB0_66
dbg_LBB0_65:
        or r12d, 6
        cmp rbx, r12
        jae dbg_LBB0_88
dbg_LBB0_66:
        cmp r10b, -64
        jb dbg_LBB0_73
        cmp al, -115
        je dbg_LBB0_73
        cmp eax, 1
        mov dword[rbp - 96], r13d
        mov dword[rbp - 92], esi
        je dbg_LBB0_91
        cmp eax, 41
        je dbg_LBB0_89
        cmp eax, 57
        push 2
        pop r12
        je dbg_LBB0_90
        lea rdi, [dbg_L_str_50]
        cmp eax, 133
        push 32
        pop r13
        je dbg_LBB0_94
        cmp cl, -119
        lea rdi, [dbg_L_str_54]
        lea rcx, [dbg_L_str_27]
        cmovae rdi, rcx
        jmp dbg_LBB0_94
dbg_LBB0_73:
        mov r15, qword[rbp - 64]
dbg_LBB0_74:
        cmp eax, 131
        jne dbg_LBB0_80
        lea eax, [r15 + 2]
        mov qword[rbp - 64], rax
        cmp rbx, rax
        jb dbg_LBB0_80
        mov ebx, r15d
        movzx eax, byte[r14 + rbx]
        cmp rax, 192
        jb dbg_LBB0_80
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov r15d, r8d
        call append
        movzx eax, byte[r14 + rbx]
        and eax, 7
        or r15d, eax
        mov edi, r15d
        mov esi, r13d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        movsx ebx, byte[r14 + rbx + 1]
        test ebx, ebx
        lea r15, [line]
        jns dbg_LBB0_79
        push 45
        pop rdi
        call put
        neg ebx
dbg_LBB0_79:
        push 2
        pop r12
        mov edi, ebx
        mov esi, r12d
        call hex
        jmp dbg_LBB0_98
dbg_LBB0_80:
        lea rdi, [dbg_L_str_59]
        call append
        movzx edi, byte[r14]
        push 2
        pop r12
        mov esi, r12d
        call hex
        push 1
        pop rax
        mov ebx, eax
dbg_LBB0_81:
        lea r15, [line]
dbg_LBB0_82:
        push 32
        pop r13
dbg_LBB0_83:
        mov edi, 412
        mov esi, dword[rbp - 56]
        mov edx, 16777215
        mov rcx, r15
        call draw_text
        lea rdi, [dbg_L_str_17]
        call begin
        mov ebx, ebx
        xor r15d, r15d
dbg_LBB0_84:
        cmp rbx, r15
        je dbg_LBB0_86
        movzx edi, byte[r14 + r15]
        mov esi, r12d
        call hex
        mov edi, r13d
        call put
        inc r15
        jmp dbg_LBB0_84
dbg_LBB0_86:
        mov edi, 150
        mov esi, dword[rbp - 56]
        mov edx, 15504128
dbg_LBB0_87:
        lea rcx, [line]
        call draw_text
        add rbx, qword[following]
        mov qword[following], rbx
        mov r13d, dword[rbp - 72]
        inc r13d
        mov r15, rbx
        jmp dbg_LBB0_13
dbg_LBB0_88:
        cmp eax, 141
        mov ebx, esi
        lea rdi, [dbg_L_str_27]
        lea rax, [dbg_L_str_48]
        cmove rdi, rax
        mov r15, r9
        call append
        mov edi, ebx
        mov esi, r13d
        call reg_name
        lea rdi, [dbg_L_str_49]
        call append
        mov ebx, dword[rbp - 64]
        lea rdi, [r14 + rbx]
        push 4
        pop rsi
        call little
        cdqe
        add r15, rbx
        lea rdi, [rax + r15]
        add rdi, 4
        push 16
        pop rsi
        call hex
        push 93
        pop rdi
        call put
        mov ebx, r12d
        jmp dbg_LBB0_45
dbg_LBB0_89:
        lea rdi, [dbg_L_str_52]
        jmp dbg_LBB0_92
dbg_LBB0_90:
        lea rdi, [dbg_L_str_53]
        jmp dbg_LBB0_93
dbg_LBB0_91:
        lea rdi, [dbg_L_str_51]
dbg_LBB0_92:
        push 2
        pop r12
dbg_LBB0_93:
        push 32
        pop r13
dbg_LBB0_94:
        and r10d, 7
        or r10d, r8d
        cmp eax, 51
        sete byte[rbp - 41]
        cmp eax, 139
        sete r15b
        mov ebx, r10d
        call append
        or r15b, byte[rbp - 41]
        test r15b, r15b
        mov edi, ebx
        mov eax, dword[rbp - 92]
        cmovne edi, eax
        cmove ebx, eax
        mov r15d, dword[rbp - 96]
        mov esi, r15d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        mov edi, ebx
        mov esi, r15d
        call reg_name
        lea r15, [line]
        jmp dbg_LBB0_99
dbg_LBB0_95:
        lea ebx, [4*rsi + 4]
        lea rdi, [dbg_L_str_27]
        mov r15, r10
        mov r12d, r11d
        call append
        mov edi, r12d
        mov esi, r13d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        add r15, r14
        mov rdi, r15
        mov esi, ebx
        call little
        add ebx, ebx
        mov rdi, rax
        mov esi, ebx
        jmp dbg_LBB0_97
dbg_LBB0_96:
        cmp eax, 232
        lea rdi, [dbg_L_str_30]
        lea rax, [dbg_L_str_29]
        cmove rdi, rax
        mov rbx, r9
        mov r15, r10
        call append
        lea rdi, [r14 + r15]
        push 4
        pop rsi
        call little
        cdqe
        add rbx, r15
        lea rdi, [rax + rbx]
        add rdi, 4
        push 16
        pop rsi
dbg_LBB0_97:
        call hex
        lea r15, [line]
        push 2
        pop r12
dbg_LBB0_98:
        push 32
        pop r13
dbg_LBB0_99:
        mov rbx, qword[rbp - 64]
        jmp dbg_LBB0_83
dbg_LBB0_100:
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
        mov r12d, 250
        mov r15d, 47520
dbg_LBB0_101:
        mov rax, rbx
        xor edx, edx
        push 11
        pop rsi
        div rsi
        cmp ebx, ecx
        jge dbg_LBB0_103
        imul rcx, rax, -1023
        add rcx, r14
        push 8
        pop rdi
        mov esi, r12d
        mov edx, 16777215
        call draw_text
        inc rbx
        mov ecx, dword[logged]
        add r14, 93
        add r12d, 16
        jmp dbg_LBB0_101
dbg_LBB0_103:
        push 8
        pop rdi
        mov esi, 438
        mov edx, 2273612
        lea rcx, [dbg_L_str_18]
        call draw_text
        push 24
        pop rdi
        mov esi, 438
        mov edx, 16777215
        lea rcx, [input]
        call draw_text
        mov eax, dword[caret]
        lea eax, [8*rax + 349464]
        cdqe
        shl rax, 2
        xor ecx, ecx
        lea rsi, [pixels]
dbg_LBB0_104:
        cmp rcx, 8
        je dbg_LBB0_106
        lea rdx, [rax + 4*rcx]
        mov dword[rsi + rdx], 15504128
        inc rcx
        jmp dbg_LBB0_104
dbg_LBB0_106:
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
        js dbg_LBB0_289
        call key_event
        mov esi, 0
        test ax, ax
        lea r10, [pixels]
        js dbg_LBB0_5
        mov esi, eax
        shr esi, 8
        mov ecx, 255
        and esi, ecx
        cmp esi, 28
        je dbg_LBB0_113
        cmp esi, 1
        jne dbg_LBB0_127
        cmp dword[len], 0
        jne dbg_LBB0_112
        cmp qword[browsing], 0
        je dbg_LBB0_289
dbg_LBB0_112:
        and qword[browsing], 0
        jmp dbg_LBB0_142
dbg_LBB0_113:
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
        jne dbg_LBB0_117
        mov edx, 4096
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_160
        mov qword[history_page], rax
        xor ecx, ecx
dbg_LBB0_117:
        lea edx, [rcx + 1]
        mov dword[history_used], edx
        mov ecx, ecx
        imul rdx, rcx, 112
        lea rbx, [rax + rdx]
        mov rcx, qword[latest]
        mov qword[rax + rdx], rcx
        and qword[rax + rdx + 8], 0
        test rcx, rcx
        je dbg_LBB0_119
        mov qword[rcx + 8], rbx
dbg_LBB0_119:
        lea rdi, [rbx + 16]
        lea r14, [input]
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov qword[latest], rbx
dbg_LBB0_120:
        lea rdi, [dbg_L_str_60]
        call begin
        mov rdi, r14
        call append
        lea rdi, [line]
        call log_line
        mov rdi, r14
        call spaces
        mov rbx, rax
        mov rdi, rax
dbg_LBB0_121:
        movzx eax, byte[rdi]
        test eax, eax
        je dbg_LBB0_135
        cmp eax, 9
        je dbg_LBB0_134
        cmp eax, 32
        je dbg_LBB0_134
        lea ecx, [rax - 65]
        cmp cl, 25
        ja dbg_LBB0_126
        or al, 32
        mov byte[rdi], al
dbg_LBB0_126:
        inc rdi
        jmp dbg_LBB0_121
dbg_LBB0_127:
        cmp esi, 72
        je dbg_LBB0_131
        cmp esi, 73
        je dbg_LBB0_261
        cmp esi, 81
        je dbg_LBB0_144
        cmp esi, 80
        jne dbg_LBB0_145
dbg_LBB0_131:
        mov rax, qword[browsing]
        test rax, rax
        je dbg_LBB0_152
        cmp esi, 72
        jne dbg_LBB0_154
        mov rbx, qword[rax]
        mov esi, 0
        test rbx, rbx
        je dbg_LBB0_5
        jmp dbg_LBB0_155
dbg_LBB0_134:
        mov byte[rdi], 0
        inc rdi
dbg_LBB0_135:
        call spaces
        mov r14b, byte[rbx]
        test r14b, r14b
        je dbg_LBB0_142
        mov r12, rax
        mov rdi, rbx
        lea rsi, [dbg_L_str_62]
        call equal
        test eax, eax
        jne dbg_LBB0_289
        mov rdi, rbx
        lea rsi, [dbg_L_str_63]
        call equal
        test eax, eax
        jne dbg_LBB0_289
        mov rdi, rbx
        lea rsi, [dbg_L_str_64]
        call equal
        test eax, eax
        jne dbg_LBB0_140
        mov rdi, rbx
        lea rsi, [dbg_L_str_65]
        call equal
        test eax, eax
        je dbg_LBB0_161
dbg_LBB0_140:
        lea rdi, [dbg_L_str_66]
        call log_line
        lea rdi, [dbg_L_str_67]
        call log_line
        lea rdi, [dbg_L_str_68]
        call log_line
        lea rdi, [dbg_L_str_69]
        call log_line
        lea rdi, [dbg_L_str_70]
dbg_LBB0_141:
        call log_line
dbg_LBB0_142:
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
dbg_LBB0_143:
        xor esi, esi
        lea r10, [pixels]
        jmp dbg_LBB0_5
dbg_LBB0_144:
        mov rcx, qword[following]
        cmp rcx, qword[size]
        jb dbg_LBB0_265
dbg_LBB0_145:
        cmp esi, 75
        sete cl
        mov edx, dword[caret]
        test edx, edx
        setne dil
        and dil, cl
        cmp dil, 1
        je dbg_LBB0_264
        cmp esi, 77
        sete dil
        mov ecx, dword[len]
        cmp edx, ecx
        setl r8b
        and r8b, dil
        cmp r8b, 1
        je dbg_LBB0_271
        cmp esi, 79
        je dbg_LBB0_277
        cmp esi, 71
        je dbg_LBB0_278
        movsxd rdi, ecx
        test edx, edx
        setne r8b
        cmp esi, 14
        sete r9b
        test r9b, r8b
        jne dbg_LBB0_279
        cmp edx, ecx
        setl r8b
        cmp esi, 83
        sete sil
        test sil, r8b
        lea rsi, [input]
        jne dbg_LBB0_280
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
        jmp dbg_LBB0_285
dbg_LBB0_152:
        cmp esi, 72
        sete al
        mov rbx, qword[latest]
        test rbx, rbx
        setne cl
        and cl, al
        mov esi, 0
        cmp cl, 1
        jne dbg_LBB0_5
        lea rdi, [draft]
        lea rsi, [input]
        push 92
        pop rdx
        call copy
        mov eax, dword[caret]
        mov dword[draft_caret], eax
        jmp dbg_LBB0_155
dbg_LBB0_154:
        mov rbx, qword[rax + 8]
dbg_LBB0_155:
        mov qword[browsing], rbx
        lea rsi, [rbx + 16]
        test rbx, rbx
        lea rax, [draft]
        cmove rsi, rax
        lea r14, [input]
        mov rdi, r14
        push 92
        pop rdx
        call copy
        xor eax, eax
dbg_LBB0_156:
        cmp byte[rax + r14], 0
        lea rax, [rax + 1]
        jne dbg_LBB0_156
        dec eax
        mov dword[len], eax
        test rbx, rbx
        jne dbg_LBB0_159
        mov eax, dword[draft_caret]
dbg_LBB0_159:
        mov dword[caret], eax
        jmp dbg_LBB0_143
dbg_LBB0_160:
        lea rdi, [dbg_L_str_61]
        call log_line
        lea r14, [input]
        jmp dbg_LBB0_120
dbg_LBB0_161:
        mov rdi, rbx
        lea rsi, [dbg_L_str_71]
        call equal
        test eax, eax
        je dbg_LBB0_164
        mov rdi, r12
        lea rsi, [rbp - 88]
        call expression
        test eax, eax
        je dbg_LBB0_142
        lea rdi, [dbg_L_str_72]
        call begin
        mov rdi, qword[rbp - 88]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_73]
        call append
        mov rdi, qword[rbp - 88]
        call number
        lea rdi, [line]
        jmp dbg_LBB0_141
dbg_LBB0_164:
        mov rdi, rbx
        lea rsi, [dbg_L_str_74]
        call equal
        test eax, eax
        je dbg_LBB0_166
        mov rdi, r12
        jmp dbg_LBB0_168
dbg_LBB0_166:
        mov rdi, rbx
        lea rsi, [dbg_L_str_75]
        call equal
        test eax, eax
        je dbg_LBB0_169
        lea rdi, [path]
dbg_LBB0_168:
        call load_image
        jmp dbg_LBB0_142
dbg_LBB0_169:
        mov rdi, rbx
        lea rsi, [dbg_L_str_76]
        call equal
        test eax, eax
        je dbg_LBB0_181
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [dbg_L_str_85]
        test rax, rax
        js dbg_LBB0_141
        mov r12, rax
        push 7
        pop rdi
        mov rsi, rax
        xor edx, edx
        push 2
        pop rcx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        add rax, -67108865
        mov r13d, 0
        cmp rax, -67108864
        jb dbg_LBB0_203
        push 7
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13d, 0
        test rax, rax
        jne dbg_LBB0_203
        lea rdx, [rbx + 1]
        push 10
        pop rdi
        push 48
        pop rsi
        mov qword[rbp - 72], rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13d, 0
        mov qword[rbp - 56], rax
        test rax, rax
        jle dbg_LBB0_203
        xor r14d, r14d
        mov r13, qword[rbp - 72]
dbg_LBB0_175:
        mov rax, qword[rbp - 56]
        lea rdx, [rax + r14]
        mov rcx, r13
        sub rcx, r14
        push 5
        pop rdi
        mov rsi, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_202
        mov rcx, rbx
        sub rcx, r14
        cmp rax, rcx
        jg dbg_LBB0_202
        cmp rbx, r14
        jle dbg_LBB0_179
        test rax, rax
        je dbg_LBB0_202
dbg_LBB0_179:
        add r14, rax
        test rax, rax
        jne dbg_LBB0_175
        mov r13, qword[rbp - 56]
        mov byte[r13 + rbx], 0
        jmp dbg_LBB0_203
dbg_LBB0_181:
        mov rdi, rbx
        lea rsi, [dbg_L_str_77]
        call equal
        test eax, eax
        je dbg_LBB0_190
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 624]
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_199
        mov rbx, rax
        cmp rax, 11
        push 11
        pop rax
        cmovae rbx, rax
        lea r14, [rbp - 616]
        xor r15d, r15d
dbg_LBB0_184:
        cmp r15, rbx
        je dbg_LBB0_200
        lea rdi, [dbg_L_str_94]
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 624]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_95]
        call append
        mov edi, dword[rbp + r12 - 584]
        call number
        lea rdi, [dbg_L_str_96]
        call append
        xor r12d, r12d
dbg_LBB0_186:
        cmp r12, 32
        je dbg_LBB0_189
        mov al, byte[r14 + r12]
        test al, al
        je dbg_LBB0_189
        movsx edi, al
        call put
        inc r12
        jmp dbg_LBB0_186
dbg_LBB0_189:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp dbg_LBB0_184
dbg_LBB0_190:
        mov rdi, rbx
        lea rsi, [dbg_L_str_78]
        call equal
        test eax, eax
        jne dbg_LBB0_192
        mov rdi, rbx
        lea rsi, [dbg_L_str_79]
        call equal
        test eax, eax
        je dbg_LBB0_259
dbg_LBB0_192:
        cmp qword[size], 0
        je dbg_LBB0_201
        cmp byte[r12], 0
        je dbg_LBB0_198
        mov rdi, r12
        lea rsi, [rbp - 88]
        call expression
        test eax, eax
        je dbg_LBB0_142
        mov rcx, qword[rbp - 88]
        mov rax, rcx
        sub rax, qword[base]
        setae sil
        mov rdx, qword[size]
        cmp rax, rdx
        setb dil
        test sil, dil
        jne dbg_LBB0_197
        mov rax, rcx
        cmp rcx, rdx
        jae dbg_LBB0_260
dbg_LBB0_197:
        mov qword[offset], rax
        mov r14b, byte[rbx]
dbg_LBB0_198:
        and dword[pages], 0
        xor eax, eax
        cmp r14b, 117
        sete al
        mov dword[code], eax
        jmp dbg_LBB0_142
dbg_LBB0_199:
        lea rdi, [dbg_L_str_93]
        call log_line
dbg_LBB0_200:
        mov r15d, 47520
        jmp dbg_LBB0_142
dbg_LBB0_201:
        lea rdi, [dbg_L_str_80]
        jmp dbg_LBB0_141
dbg_LBB0_202:
        mov rdi, qword[rbp - 56]
        call release
        xor r13d, r13d
dbg_LBB0_203:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [dbg_L_str_85]
        test r13, r13
        je dbg_LBB0_141
        add rbx, r13
        mov r14, r13
        xor r12d, r12d
dbg_LBB0_205:
        cmp r14, rbx
        jae dbg_LBB0_214
        mov rdi, r14
        call spaces
        cmp byte[rax], 48
        jne dbg_LBB0_208
        xor ecx, ecx
        cmp byte[rax + 1], 120
        sete cl
        add r12, rcx
dbg_LBB0_208:
        mov ecx, 9217
dbg_LBB0_209:
        movzx eax, byte[r14]
        cmp eax, 13
        ja dbg_LBB0_211
        bt ecx, eax
        jb dbg_LBB0_212
dbg_LBB0_211:
        inc r14
        jmp dbg_LBB0_209
dbg_LBB0_212:
        cmp r14, rbx
        setae cl
        test al, al
        setne al
        inc r14
        or al, cl
        jne dbg_LBB0_205
        mov rdi, r13
        call release
        lea rdi, [dbg_L_str_86]
        jmp dbg_LBB0_141
dbg_LBB0_214:
        shl r12, 4
        add r12, 1104
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_253
        mov qword[rbp - 72], rax
        push 1
        pop r12
        push 4
        pop rax
        mov dword[rbp - 56], eax
        mov qword[rbp - 80], r13
        mov rbx, r13
dbg_LBB0_216:
        mov r14b, byte[rbx]
        movsxd r13, dword[rbp - 56]
        test r14b, r14b
        je dbg_LBB0_251
        mov rdi, rbx
        call spaces
        mov r15, rax
dbg_LBB0_218:
        inc rbx
        test r14b, r14b
        je dbg_LBB0_223
        movzx eax, r14b
        cmp eax, 10
        je dbg_LBB0_222
        cmp eax, 13
        je dbg_LBB0_222
        mov r14b, byte[rbx]
        jmp dbg_LBB0_218
dbg_LBB0_222:
        mov byte[rbx - 1], 0
        jmp dbg_LBB0_224
dbg_LBB0_223:
        dec rbx
dbg_LBB0_224:
        mov al, byte[r15]
        cmp al, 46
        jne dbg_LBB0_229
        mov rax, r15
        inc rax
        mov cl, 46
        mov rdx, 4294967809
dbg_LBB0_226:
        cmp cl, 32
        ja dbg_LBB0_228
        movzx ecx, cl
        bt rdx, rcx
        jb dbg_LBB0_239
dbg_LBB0_228:
        mov cl, byte[rax]
        inc rax
        jmp dbg_LBB0_226
dbg_LBB0_229:
        test r12d, r12d
        mov r12d, 0
        je dbg_LBB0_216
        push 1
        pop r12
        cmp al, 48
        jne dbg_LBB0_216
        cmp byte[r15 + 1], 120
        jne dbg_LBB0_216
        add r15, 2
        push -17
        pop rax
        xor r14d, r14d
dbg_LBB0_233:
        movsx ecx, byte[r15]
        test ecx, ecx
        je dbg_LBB0_242
        lea edx, [rcx - 48]
        cmp dl, 9
        ja dbg_LBB0_236
        add ecx, -48
        jmp dbg_LBB0_238
dbg_LBB0_236:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja dbg_LBB0_242
        add edx, -87
        mov ecx, edx
dbg_LBB0_238:
        shl r14, 4
        mov ecx, ecx
        or r14, rcx
        inc r15
        inc eax
        jmp dbg_LBB0_233
dbg_LBB0_239:
        mov byte[rax - 1], 0
        mov rdi, r15
        lea rsi, [dbg_L_str_88]
        call equal
        push 1
        pop r12
        test eax, eax
        jne dbg_LBB0_216
        mov rdi, r15
        lea rsi, [dbg_L_str_89]
        call equal
        test eax, eax
        jne dbg_LBB0_216
        mov rdi, r15
        lea rsi, [dbg_L_str_90]
        call equal
        mov r12d, eax
        jmp dbg_LBB0_216
dbg_LBB0_242:
        push 1
        pop r12
        cmp eax, -16
        jb dbg_LBB0_216
        cmp cl, 32
        je dbg_LBB0_245
        movzx eax, cl
        cmp eax, 9
        jne dbg_LBB0_216
dbg_LBB0_245:
        mov rdi, r15
        call spaces
        mov rcx, rax
        mov rsi, 4294967809
dbg_LBB0_246:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja dbg_LBB0_248
        bt rsi, rdx
        jb dbg_LBB0_249
dbg_LBB0_248:
        inc rcx
        jmp dbg_LBB0_246
dbg_LBB0_249:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r12
        je dbg_LBB0_216
        lea ecx, [r13 + 1]
        mov dword[rbp - 56], ecx
        shl r13, 4
        mov rcx, qword[rbp - 72]
        mov qword[rcx + r13], rax
        mov qword[rcx + r13 + 8], r14
        jmp dbg_LBB0_216
dbg_LBB0_251:
        cmp dword[rbp - 56], 4
        jne dbg_LBB0_254
        mov rdi, qword[rbp - 72]
        call release
        mov rdi, qword[rbp - 80]
        call release
        lea rdi, [dbg_L_str_91]
        jmp dbg_LBB0_258
dbg_LBB0_253:
        mov rdi, r13
        call release
        lea rdi, [dbg_L_str_87]
        jmp dbg_LBB0_141
dbg_LBB0_254:
        call builtins
        xor eax, eax
        lea rbx, [line]
        lea rcx, [basic]
        mov rdx, qword[rbp - 72]
dbg_LBB0_255:
        cmp rax, 64
        je dbg_LBB0_257
        movups xmm0, dqword[rax + rcx]
        movups dqword[rdx + rax], xmm0
        add rax, 16
        jmp dbg_LBB0_255
dbg_LBB0_257:
        mov rax, qword[rbp - 80]
        mov qword[map], rax
        mov qword[symbols], rdx
        shl r13, 4
        and qword[rdx + r13], 0
        lea rdi, [dbg_L_str_92]
        call begin
        mov r13d, dword[rbp - 56]
        add r13d, -4
        movsxd rdi, r13d
        call number
        mov rdi, rbx
dbg_LBB0_258:
        mov r15d, 47520
        jmp dbg_LBB0_141
dbg_LBB0_259:
        lea rdi, [dbg_L_str_82]
        jmp dbg_LBB0_141
dbg_LBB0_260:
        lea rdi, [dbg_L_str_81]
        jmp dbg_LBB0_141
dbg_LBB0_261:
        movsxd rax, dword[pages]
        test rax, rax
        je dbg_LBB0_269
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        lea rcx, [previous]
        mov rax, qword[rcx + 8*rax - 8]
dbg_LBB0_263:
        mov qword[offset], rax
        jmp dbg_LBB0_4
dbg_LBB0_264:
        dec edx
        jmp dbg_LBB0_272
dbg_LBB0_265:
        mov eax, dword[pages]
        cmp eax, 64
        jne dbg_LBB0_274
        push 1
        pop rax
        lea rsi, [previous]
dbg_LBB0_267:
        cmp rax, 64
        je dbg_LBB0_273
        mov rdx, qword[rsi + 8*rax]
        mov qword[rsi + 8*rax - 8], rdx
        inc rax
        jmp dbg_LBB0_267
dbg_LBB0_269:
        cmp dword[code], 0
        mov rax, qword[offset]
        je dbg_LBB0_276
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        jmp dbg_LBB0_275
dbg_LBB0_271:
        inc edx
dbg_LBB0_272:
        mov dword[caret], edx
        jmp dbg_LBB0_4
dbg_LBB0_273:
        push 63
        pop rax
dbg_LBB0_274:
        mov rdx, qword[offset]
        lea esi, [rax + 1]
        mov dword[pages], esi
        cdqe
        lea rsi, [previous]
        mov qword[rsi + 8*rax], rdx
dbg_LBB0_275:
        mov qword[offset], rcx
        jmp dbg_LBB0_4
dbg_LBB0_276:
        sub rax, 192
        mov ecx, 0
        cmovb rax, rcx
        jmp dbg_LBB0_263
dbg_LBB0_277:
        mov dword[caret], ecx
        jmp dbg_LBB0_4
dbg_LBB0_278:
        and dword[caret], 0
        jmp dbg_LBB0_4
dbg_LBB0_279:
        dec edx
        mov dword[caret], edx
        lea rsi, [input]
dbg_LBB0_280:
        movsxd rax, edx
dbg_LBB0_281:
        cmp rax, rdi
        jge dbg_LBB0_283
        mov dl, byte[rax + rsi + 1]
        mov byte[rax + rsi], dl
        inc rax
        jmp dbg_LBB0_281
dbg_LBB0_283:
        dec ecx
dbg_LBB0_284:
        mov dword[len], ecx
        jmp dbg_LBB0_4
dbg_LBB0_285:
        movsxd rsi, edx
        lea r9, [input]
dbg_LBB0_286:
        cmp rdi, rsi
        jl dbg_LBB0_288
        mov r8b, byte[rdi + r9]
        mov byte[rdi + r9 + 1], r8b
        dec rdi
        jmp dbg_LBB0_286
dbg_LBB0_288:
        inc edx
        mov dword[caret], edx
        mov byte[rsi + r9], al
        inc ecx
        jmp dbg_LBB0_284
dbg_LBB0_289:
        add rsp, 584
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
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[rdi], 0
        je dbg_LBB3_1
        mov rbx, rdi
        mov rsi, qword[scratch]
        test rsi, rsi
        jne dbg_LBB3_6
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 16777216
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB3_4
        mov rsi, rax
        mov qword[image], rax
        add rsi, 8388608
        mov qword[scratch], rsi
dbg_LBB3_6:
        mov edx, 8388608
        mov rdi, rbx
        call load_bounded
        test rax, rax
        jle dbg_LBB3_7
        mov r14, rax
        mov r15, qword[scratch]
        cmp rax, 8
        jb dbg_LBB3_9
        push 8
        pop rsi
        mov rdi, r15
        call little
        mov rcx, 3544421212362126923
        cmp rax, rcx
        jne dbg_LBB3_9
        cmp r14, 24
        jae dbg_LBB3_13
        push -1
        pop rax
        jmp dbg_LBB3_14
dbg_LBB3_1:
        lea r12, [dbg_L_str_6]
        jmp dbg_LBB3_22
dbg_LBB3_9:
        xor ecx, ecx
        xor edx, edx
        xor eax, eax
dbg_LBB3_19:
        mov rsi, qword[image]
        mov qword[image], r15
        mov qword[scratch], rsi
        and dword[pages], 0
        mov qword[base], rdx
        mov qword[size], r14
        add rdx, rax
        mov qword[entry], rdx
        mov qword[offset], rax
        mov dword[code], ecx
        lea rax, [path]
        cmp rbx, rax
        je dbg_LBB3_21
        lea rdi, [path]
        mov rsi, rbx
        mov edx, 4095
        call copy
dbg_LBB3_21:
        call builtins
        lea rdi, [dbg_L_str_10]
        call begin
        lea rdi, [path]
        call append
        lea r12, [line]
        jmp dbg_LBB3_22
dbg_LBB3_7:
        lea r12, [dbg_L_str_8]
        jmp dbg_LBB3_22
dbg_LBB3_4:
        lea r12, [dbg_L_str_7]
        jmp dbg_LBB3_22
dbg_LBB3_13:
        lea rdi, [r15 + 16]
        push 8
        pop rsi
        call little
dbg_LBB3_14:
        lea r12, [dbg_L_str_9]
        cmp rax, 3
        ja dbg_LBB3_22
        and eax, 2
        lea r13, [8*rax + 24]
        lea rdi, [r15 + 8]
        push 4
        pop rsi
        call little
        cmp rax, r13
        jne dbg_LBB3_22
        lea rdi, [r15 + 12]
        push 4
        pop rsi
        call little
        cmp rax, r13
        jb dbg_LBB3_22
        cmp rax, r14
        jae dbg_LBB3_22
        mov rdx, 4299161600
        push 1
        pop rcx
        jmp dbg_LBB3_19
dbg_LBB3_22:
        mov rdi, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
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
little:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
        mov rdx, rcx
dbg_LBB6_1:
        sub rdx, 1
        jb dbg_LBB6_3
        shl rax, 8
        movzx ecx, byte[rdi + rcx - 1]
        or rax, rcx
        mov rcx, rdx
        jmp dbg_LBB6_1
dbg_LBB6_3:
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
dbg_LBB8_1:
        mov al, byte[rbx]
        test al, al
        je dbg_LBB8_4
        cmp dword[pos], 91
        jg dbg_LBB8_4
        inc rbx
        movsx edi, al
        call put
        jmp dbg_LBB8_1
dbg_LBB8_4:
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
        jg dbg_LBB9_2
        mov byte[rcx + rax], dil
        inc ecx
        mov dword[pos], ecx
dbg_LBB9_2:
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
        lea r15, [dbg_L_str_19]
dbg_LBB10_1:
        cmp r14, -4
        je dbg_LBB10_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp dbg_LBB10_1
dbg_LBB10_3:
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
        ja dbg_LBB11_2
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
        jmp dbg_LBB11_4
dbg_LBB11_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je dbg_LBB11_3
        pop rbx
        pop r14
        pop rbp
        ret
dbg_LBB11_3:
        mov al, 100
dbg_LBB11_4:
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
        jb dbg_LBB12_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
dbg_LBB12_2:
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
dbg_LBB13_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je dbg_LBB13_3
        cmp ecx, 9
        jne dbg_LBB13_4
dbg_LBB13_3:
        inc rax
        jmp dbg_LBB13_1
dbg_LBB13_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
dbg_LBB14_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je dbg_LBB14_4
        cmp cl, dl
        jne dbg_LBB14_4
        inc rax
        jmp dbg_LBB14_1
dbg_LBB14_4:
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
        je dbg_LBB15_2
        cmp ebx, 2
        lea rax, [dbg_L_str_83]
        lea rdi, [dbg_L_str_84]
        cmove rdi, rax
        call log_line
dbg_LBB15_2:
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
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,104,101,97,112,32,109,101,109,111,114,121,32,102,111,114,32,105,109,97,103,101,32,98,117,102,102,101,114,115,46,0
dbg_L_str_8:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,109,97,103,101,32,40,101,109,112,116,121,44,32,109,105,115,115,105,110,103,32,111,114,32,108,97,114,103,101,114,32,116,104,97,110,32,56,32,77,105,66,41,46,0
dbg_L_str_9:
        db 73,110,118,97,108,105,100,32,75,54,52,65,80,80,48,49,32,104,101,97,100,101,114,32,111,114,32,101,110,116,114,121,32,111,102,102,115,101,116,46,0
dbg_L_str_10:
        db 76,111,97,100,101,100,32,0
dbg_L_str_11:
        db 67,79,68,69,32,32,32,0
dbg_L_str_12:
        db 68,65,84,65,32,32,32,0
dbg_L_str_13:
        db 66,65,83,69,32,0
dbg_L_str_14:
        db 32,32,32,32,69,78,84,82,89,32,0
dbg_L_str_15:
        db 32,32,32,32,83,73,90,69,32,0
dbg_L_str_16:
        db 85,115,101,32,108,111,97,100,32,60,112,97,116,104,62,32,116,111,32,105,110,115,112,101,99,116,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,111,114,32,114,97,119,32,102,105,108,101,46,0
dbg_L_str_17:
        db 1 dup 0
dbg_L_str_18:
        db 62,0
dbg_L_str_19:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
dbg_L_str_20:
        db 115,121,115,99,97,108,108,0
dbg_L_str_21:
        db 114,101,116,0
dbg_L_str_22:
        db 110,111,112,0
dbg_L_str_23:
        db 99,108,100,0
dbg_L_str_24:
        db 108,101,97,118,101,0
dbg_L_str_25:
        db 112,117,115,104,32,0
dbg_L_str_26:
        db 112,111,112,32,0
dbg_L_str_27:
        db 109,111,118,32,0
dbg_L_str_28:
        db 44,32,0
dbg_L_str_29:
        db 99,97,108,108,32,0
dbg_L_str_30:
        db 106,109,112,32,0
        align 4
instruction.branch.rel:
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
        dd dbg_L_str_46-instruction.branch.rel
dbg_L_str_31:
        db 106,111,0
dbg_L_str_32:
        db 106,110,111,0
dbg_L_str_33:
        db 106,98,0
dbg_L_str_34:
        db 106,97,101,0
dbg_L_str_35:
        db 106,101,0
dbg_L_str_36:
        db 106,110,101,0
dbg_L_str_37:
        db 106,98,101,0
dbg_L_str_38:
        db 106,97,0
dbg_L_str_39:
        db 106,115,0
dbg_L_str_40:
        db 106,110,115,0
dbg_L_str_41:
        db 106,112,0
dbg_L_str_42:
        db 106,110,112,0
dbg_L_str_43:
        db 106,108,0
dbg_L_str_44:
        db 106,103,101,0
dbg_L_str_45:
        db 106,108,101,0
dbg_L_str_46:
        db 106,103,0
dbg_L_str_47:
        db 106,109,112,0
dbg_L_str_48:
        db 108,101,97,32,0
dbg_L_str_49:
        db 44,32,91,0
dbg_L_str_50:
        db 116,101,115,116,32,0
dbg_L_str_51:
        db 97,100,100,32,0
dbg_L_str_52:
        db 115,117,98,32,0
dbg_L_str_53:
        db 99,109,112,32,0
dbg_L_str_54:
        db 120,111,114,32,0
        align 4
instruction.alu.rel:
        dd dbg_L_str_51-instruction.alu.rel
        dd dbg_L_str_55-instruction.alu.rel
        dd dbg_L_str_56-instruction.alu.rel
        dd dbg_L_str_57-instruction.alu.rel
        dd dbg_L_str_58-instruction.alu.rel
        dd dbg_L_str_52-instruction.alu.rel
        dd dbg_L_str_54-instruction.alu.rel
        dd dbg_L_str_53-instruction.alu.rel
dbg_L_str_55:
        db 111,114,32,0
dbg_L_str_56:
        db 97,100,99,32,0
dbg_L_str_57:
        db 115,98,98,32,0
dbg_L_str_58:
        db 97,110,100,32,0
dbg_L_str_59:
        db 100,98,32,0
        align 16
reg_name.names:
        db 97,120,99,120,100,120,98,120,115,112,98,112,115,105,100,105,0
dbg_L_str_60:
        db 62,32,0
dbg_L_str_61:
        db 67,97,110,110,111,116,32,101,120,116,101,110,100,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,46,0
dbg_L_str_62:
        db 113,117,105,116,0
dbg_L_str_63:
        db 101,120,105,116,0
dbg_L_str_64:
        db 104,0
dbg_L_str_65:
        db 104,101,108,112,0
dbg_L_str_66:
        db 108,111,97,100,32,60,102,105,108,101,62,32,32,32,32,114,101,108,111,97,100,32,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,71,78,85,32,109,97,112,62,32,32,32,32,112,115,32,32,32,32,113,117,105,116,0
dbg_L_str_67:
        db 100,32,91,97,100,100,114,101,115,115,93,32,32,32,32,104,101,120,32,100,117,109,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,32,98,97,115,105,99,32,120,56,54,45,54,52,32,108,105,115,116,105,110,103,0
dbg_L_str_68:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,104,101,120,32,99,111,110,115,116,97,110,116,115,44,32,115,121,109,98,111,108,115,44,32,98,97,115,101,44,32,101,110,116,114,121,44,32,115,105,122,101,44,32,36,44,32,43,32,45,32,42,32,47,32,40,32,41,0
dbg_L_str_69:
        db 80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,32,32,32,32,32,32,85,112,47,68,111,119,110,32,32,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,32,32,32,32,32,32,69,115,99,32,32,32,99,108,101,97,114,32,47,32,113,117,105,116,0
dbg_L_str_70:
        db 79,102,102,108,105,110,101,32,105,109,97,103,101,115,32,111,110,108,121,46,32,76,105,118,101,32,114,101,103,105,115,116,101,114,115,44,32,101,120,101,99,117,116,105,111,110,32,99,111,110,116,114,111,108,32,97,110,100,32,98,114,101,97,107,112,111,105,110,116,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_71:
        db 63,0
dbg_L_str_72:
        db 61,32,0
dbg_L_str_73:
        db 104,32,32,32,32,0
dbg_L_str_74:
        db 108,111,97,100,0
dbg_L_str_75:
        db 114,101,108,111,97,100,0
dbg_L_str_76:
        db 108,111,97,100,45,115,121,109,98,111,108,115,0
dbg_L_str_77:
        db 112,115,0
dbg_L_str_78:
        db 100,0
dbg_L_str_79:
        db 117,0
dbg_L_str_80:
        db 78,111,32,105,109,97,103,101,32,108,111,97,100,101,100,46,0
dbg_L_str_81:
        db 65,100,100,114,101,115,115,32,111,117,116,115,105,100,101,32,105,109,97,103,101,46,0
dbg_L_str_82:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,116,104,101,32,97,118,97,105,108,97,98,108,101,32,111,102,102,108,105,110,101,32,99,111,109,109,97,110,100,115,46,0
dbg_L_str_83:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,46,0
dbg_L_str_84:
        db 69,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,101,114,114,111,114,32,111,114,32,117,110,107,110,111,119,110,32,115,121,109,98,111,108,46,0
dbg_L_str_85:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,54,52,32,77,105,66,41,46,0
dbg_L_str_86:
        db 73,110,118,97,108,105,100,32,109,97,112,32,102,105,108,101,46,0
dbg_L_str_87:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,32,102,111,114,32,115,121,109,98,111,108,115,46,0
dbg_L_str_88:
        db 46,116,101,120,116,0
dbg_L_str_89:
        db 46,100,97,116,97,0
dbg_L_str_90:
        db 46,98,115,115,0
dbg_L_str_91:
        db 78,111,32,115,121,109,98,111,108,115,32,102,111,117,110,100,46,0
dbg_L_str_92:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
dbg_L_str_93:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_94:
        db 80,73,68,32,0
dbg_L_str_95:
        db 32,32,32,116,104,114,101,97,100,115,32,0
dbg_L_str_96:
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
scratch:
        rb 8
        align 8
image:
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
