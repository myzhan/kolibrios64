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
        lea r10, [pixels]
dbg_LBB0_4:
        xor esi, esi
dbg_LBB0_5:
        cmp rsi, 356352
        jne dbg_LBB0_9
        xor eax, eax
        mov ecx, 47520
        push 8
        pop r14
dbg_LBB0_7:
        cmp rax, 760
        je dbg_LBB0_10
        mov dword[r10 + 4*rax + 1320976], ecx
        mov dword[r10 + 4*rax + 749584], ecx
        mov dword[r10 + 4*rax + 86032], ecx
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
        mov esi, r14d
        call hex
        mov edi, r14d
        push 6
        pop rsi
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        mov r14, qword[offset]
        mov qword[following], r14
        cmp qword[size], 0
        jne dbg_LBB0_12
        push 8
        pop rdi
        push 36
        pop rsi
        mov edx, 2273612
        lea rcx, [dbg_L_str_16]
        call draw_text
        mov r14, qword[following]
dbg_LBB0_12:
        xor eax, eax
dbg_LBB0_13:
        cmp eax, 11
        ja dbg_LBB0_97
        mov rbx, qword[size]
        sub rbx, r14
        jbe dbg_LBB0_97
        mov r12, qword[image]
        add r12, r14
        imul r13d, eax, 17
        add r13d, 36
        lea rdi, [dbg_L_str_17]
        mov r15d, eax
        call begin
        add r14, qword[base]
        mov rdi, r14
        push 16
        pop rsi
        call hex
        mov dword[rbp - 60], r15d
        test r15d, r15d
        mov edx, 47520
        mov eax, 15504128
        cmove edx, eax
        push 8
        pop rdi
        mov esi, r13d
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_17]
        call begin
        cmp dword[code], 0
        je dbg_LBB0_23
        xor r14d, r14d
        mov edx, 0
        cmp rbx, 2
        jb dbg_LBB0_18
        movzx edx, byte[r12]
        mov eax, edx
        and eax, -16
        xor r14d, r14d
        cmp eax, 64
        sete r14b
        mov eax, 0
        cmovne edx, eax
dbg_LBB0_18:
        mov r10, qword[following]
        add r10, qword[base]
        mov r15d, r14d
        mov cl, byte[r12 + r15]
        inc r15
        movzx eax, cl
        mov r8d, edx
        and r8d, 8
        lea r9d, [8*rdx]
        and r9d, 8
        test edx, edx
        jne dbg_LBB0_32
        cmp cl, 15
        jne dbg_LBB0_32
        cmp rbx, r15
        jbe dbg_LBB0_51
        cmp byte[r12 + r15], 5
        jne dbg_LBB0_51
        lea rdi, [dbg_L_str_20]
        call append
        push 2
        pop r15
        mov r14d, r15d
        jmp dbg_LBB0_89
dbg_LBB0_23:
        cmp rbx, 16
        push 16
        pop rax
        cmovae rbx, rax
        xor r14d, r14d
        push 46
        pop r15
dbg_LBB0_24:
        cmp rbx, r14
        je dbg_LBB0_26
        movzx edi, byte[r12 + r14]
        push 2
        pop rsi
        call hex
        push 32
        pop rdi
        call put
        inc r14
        jmp dbg_LBB0_24
dbg_LBB0_26:
        mov edi, 150
        mov esi, r13d
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_17]
        call begin
        xor r14d, r14d
dbg_LBB0_27:
        cmp rbx, r14
        je dbg_LBB0_31
        movzx eax, byte[r12 + r14]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb dbg_LBB0_30
        mov eax, r15d
dbg_LBB0_30:
        movsx edi, al
        call put
        inc r14
        jmp dbg_LBB0_27
dbg_LBB0_31:
        mov edi, 548
        mov esi, r13d
        mov edx, 16777215
        jmp dbg_LBB0_93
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
        jne dbg_LBB0_45
        cmp al, -55
        jne dbg_LBB0_45
        lea rdi, [dbg_L_str_24]
dbg_LBB0_44:
        call append
        push 1
        pop rax
        mov r14d, eax
        jmp dbg_LBB0_57
dbg_LBB0_45:
        mov edi, eax
        and edi, 7
        or edi, r9d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne dbg_LBB0_47
        cmp al, 88
        mov ebx, edi
        lea rdi, [dbg_L_str_26]
        lea rax, [dbg_L_str_25]
        cmovb rdi, rax
        call append
        mov edi, ebx
        push 1
        pop rsi
        call reg_name
        mov r14d, r15d
        jmp dbg_LBB0_57
dbg_LBB0_47:
        mov dword[rbp - 48], edi
        mov esi, eax
        and sil, -8
        mov r11d, r15d
        cmp sil, -72
        jne dbg_LBB0_49
        xor esi, esi
        test r8d, r8d
        setne sil
        lea edi, [r15 + 4*rsi]
        add edi, 4
        mov qword[rbp - 56], rdi
        cmp rbx, rdi
        jae dbg_LBB0_94
dbg_LBB0_49:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne dbg_LBB0_51
        lea esi, [r14 + 5]
        mov qword[rbp - 56], rsi
        cmp rbx, rsi
        jae dbg_LBB0_95
dbg_LBB0_51:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne dbg_LBB0_58
        cmp rbx, r15
        jbe dbg_LBB0_58
        mov rbx, r10
        lea rdi, [dbg_L_str_47]
        cmp eax, 235
        je dbg_LBB0_55
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
dbg_LBB0_55:
        call append
        push 32
        pop rdi
        call put
        movsx rax, byte[r12 + r15]
        add rbx, r15
        lea rdi, [rax + rbx]
        inc rdi
        push 16
        pop rsi
        call hex
        or r14d, 2
dbg_LBB0_56:
dbg_LBB0_57:
        push 2
        pop r15
dbg_LBB0_89:
        mov edi, 412
        mov esi, r13d
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_17]
        call begin
        mov ebx, r14d
        xor r14d, r14d
dbg_LBB0_90:
        cmp rbx, r14
        je dbg_LBB0_92
        movzx edi, byte[r12 + r14]
        mov esi, r15d
        call hex
        push 32
        pop rdi
        call put
        inc r14
        jmp dbg_LBB0_90
dbg_LBB0_92:
        mov edi, 150
        mov esi, r13d
        mov edx, 15504128
dbg_LBB0_93:
        lea rcx, [line]
        call draw_text
        add rbx, qword[following]
        mov qword[following], rbx
        mov eax, dword[rbp - 60]
        inc eax
        mov r14, rbx
        jmp dbg_LBB0_13
dbg_LBB0_58:
        cmp rbx, r15
        jbe dbg_LBB0_76
        cmp eax, 57
        ja dbg_LBB0_61
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb dbg_LBB0_63
dbg_LBB0_61:
        lea esi, [rax - 133]
        cmp esi, 8
        ja dbg_LBB0_76
        mov edi, 337
        bt edi, esi
        jae dbg_LBB0_76
dbg_LBB0_63:
        lea esi, [r14 + 2]
        mov qword[rbp - 56], rsi
        movzx r11d, byte[r12 + r15]
        mov esi, r11d
        shr esi, 3
        and esi, 7
        and edx, 4
        lea esi, [rsi + 2*rdx]
        mov edx, r11d
        and edx, -57
        cmp edx, 5
        jne dbg_LBB0_67
        cmp rax, 141
        je dbg_LBB0_66
        cmp eax, 139
        jne dbg_LBB0_67
dbg_LBB0_66:
        or r14d, 6
        cmp rbx, r14
        jae dbg_LBB0_83
dbg_LBB0_67:
        cmp r11b, -64
        jb dbg_LBB0_74
        cmp al, -115
        mov r15, qword[rbp - 56]
        je dbg_LBB0_75
        cmp eax, 1
        mov dword[rbp - 76], r8d
        mov dword[rbp - 48], esi
        je dbg_LBB0_86
        cmp eax, 41
        push 2
        pop r15
        je dbg_LBB0_84
        cmp eax, 57
        je dbg_LBB0_85
        lea rdi, [dbg_L_str_50]
        cmp eax, 133
        je dbg_LBB0_87
        cmp cl, -119
        lea rdi, [dbg_L_str_54]
        lea rcx, [dbg_L_str_27]
        cmovae rdi, rcx
        jmp dbg_LBB0_87
dbg_LBB0_74:
        mov r15, qword[rbp - 56]
dbg_LBB0_75:
dbg_LBB0_76:
        cmp eax, 131
        jne dbg_LBB0_82
        lea ecx, [r15 + 2]
        cmp rbx, rcx
        jb dbg_LBB0_82
        mov ebx, r15d
        movzx eax, byte[r12 + rbx]
        cmp rax, 192
        jb dbg_LBB0_82
        mov qword[rbp - 56], rcx
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov r14d, r8d
        mov r15d, r9d
        call append
        movzx eax, byte[r12 + rbx]
        and eax, 7
        or r15d, eax
        mov edi, r15d
        mov esi, r14d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        movsx ebx, byte[r12 + rbx + 1]
        test ebx, ebx
        jns dbg_LBB0_81
        push 45
        pop rdi
        call put
        neg ebx
dbg_LBB0_81:
        mov edi, ebx
        push 2
        pop r15
        mov esi, r15d
        call hex
        jmp dbg_LBB0_88
dbg_LBB0_82:
        lea rdi, [dbg_L_str_59]
        call append
        movzx edi, byte[r12]
        push 2
        pop r15
        mov esi, r15d
        call hex
        push 1
        pop rax
        mov r14d, eax
        jmp dbg_LBB0_89
dbg_LBB0_83:
        cmp eax, 141
        mov dword[rbp - 48], esi
        lea rdi, [dbg_L_str_27]
        lea rax, [dbg_L_str_48]
        cmove rdi, rax
        mov ebx, r8d
        mov r15, r10
        call append
        mov edi, dword[rbp - 48]
        mov esi, ebx
        call reg_name
        lea rdi, [dbg_L_str_49]
        call append
        mov ebx, dword[rbp - 56]
        lea rdi, [r12 + rbx]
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
        jmp dbg_LBB0_56
dbg_LBB0_84:
        lea rdi, [dbg_L_str_52]
        jmp dbg_LBB0_87
dbg_LBB0_85:
        lea rdi, [dbg_L_str_53]
        jmp dbg_LBB0_87
dbg_LBB0_86:
        lea rdi, [dbg_L_str_51]
        push 2
        pop r15
dbg_LBB0_87:
        and r11d, 7
        or r11d, r9d
        cmp eax, 51
        sete byte[rbp - 41]
        cmp eax, 139
        sete r14b
        mov ebx, r11d
        call append
        or r14b, byte[rbp - 41]
        test r14b, r14b
        mov edi, ebx
        mov eax, dword[rbp - 48]
        cmovne edi, eax
        cmove ebx, eax
        mov r14d, dword[rbp - 76]
        mov esi, r14d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        mov edi, ebx
        mov esi, r14d
        call reg_name
dbg_LBB0_88:
        mov r14, qword[rbp - 56]
        jmp dbg_LBB0_89
dbg_LBB0_94:
        lea ebx, [4*rsi + 4]
        lea rdi, [dbg_L_str_27]
        mov r14d, r8d
        mov r15, r11
        call append
        mov edi, dword[rbp - 48]
        mov esi, r14d
        call reg_name
        lea rdi, [dbg_L_str_28]
        call append
        add r15, r12
        mov rdi, r15
        mov esi, ebx
        call little
        add ebx, ebx
        mov rdi, rax
        mov esi, ebx
        jmp dbg_LBB0_96
dbg_LBB0_95:
        cmp eax, 232
        lea rdi, [dbg_L_str_30]
        lea rax, [dbg_L_str_29]
        cmove rdi, rax
        mov rbx, r10
        mov r14, r11
        call append
        lea rdi, [r12 + r14]
        push 4
        pop rsi
        call little
        cdqe
        add rbx, r14
        lea rdi, [rax + rbx]
        add rdi, 4
        push 16
        pop rsi
dbg_LBB0_96:
        call hex
        push 2
        pop r15
        jmp dbg_LBB0_88
dbg_LBB0_97:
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
        push 11
        pop r15
dbg_LBB0_98:
        mov rax, rbx
        xor edx, edx
        div r15
        cmp ebx, ecx
        jge dbg_LBB0_100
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
        jmp dbg_LBB0_98
dbg_LBB0_100:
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
        lea r14, [input]
        mov rcx, r14
        call draw_text
        mov eax, dword[caret]
        lea eax, [8*rax + 349464]
        cdqe
        shl rax, 2
        xor ecx, ecx
        lea rsi, [pixels]
dbg_LBB0_101:
        cmp rcx, 8
        je dbg_LBB0_103
        lea rdx, [rax + 4*rcx]
        mov dword[rsi + rdx], 15504128
        inc rcx
        jmp dbg_LBB0_101
dbg_LBB0_103:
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
        js dbg_LBB0_257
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
        je dbg_LBB0_110
        cmp esi, 1
        jne dbg_LBB0_124
        cmp dword[len], 0
        jne dbg_LBB0_109
        cmp qword[browsing], 0
        je dbg_LBB0_257
dbg_LBB0_109:
        and qword[browsing], 0
        jmp dbg_LBB0_139
dbg_LBB0_110:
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
        jne dbg_LBB0_114
        mov edx, 4096
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_157
        mov qword[history_page], rax
        xor ecx, ecx
dbg_LBB0_114:
        lea edx, [rcx + 1]
        mov dword[history_used], edx
        mov ecx, ecx
        imul rdx, rcx, 112
        lea rbx, [rax + rdx]
        mov rcx, qword[latest]
        mov qword[rax + rdx], rcx
        and qword[rax + rdx + 8], 0
        test rcx, rcx
        je dbg_LBB0_116
        mov qword[rcx + 8], rbx
dbg_LBB0_116:
        lea rdi, [rbx + 16]
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov qword[latest], rbx
dbg_LBB0_117:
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
dbg_LBB0_118:
        movzx eax, byte[rdi]
        test eax, eax
        je dbg_LBB0_132
        cmp eax, 9
        je dbg_LBB0_131
        cmp eax, 32
        je dbg_LBB0_131
        lea ecx, [rax - 65]
        cmp cl, 25
        ja dbg_LBB0_123
        or al, 32
        mov byte[rdi], al
dbg_LBB0_123:
        inc rdi
        jmp dbg_LBB0_118
dbg_LBB0_124:
        cmp esi, 72
        je dbg_LBB0_128
        cmp esi, 73
        je dbg_LBB0_229
        cmp esi, 81
        je dbg_LBB0_141
        cmp esi, 80
        jne dbg_LBB0_142
dbg_LBB0_128:
        mov rax, qword[browsing]
        test rax, rax
        je dbg_LBB0_149
        cmp esi, 72
        jne dbg_LBB0_151
        mov rbx, qword[rax]
        mov esi, 0
        test rbx, rbx
        je dbg_LBB0_5
        jmp dbg_LBB0_152
dbg_LBB0_131:
        mov byte[rdi], 0
        inc rdi
dbg_LBB0_132:
        call spaces
        mov r14b, byte[rbx]
        test r14b, r14b
        je dbg_LBB0_139
        mov r12, rax
        mov rdi, rbx
        lea rsi, [dbg_L_str_62]
        call equal
        test eax, eax
        jne dbg_LBB0_257
        mov rdi, rbx
        lea rsi, [dbg_L_str_63]
        call equal
        test eax, eax
        jne dbg_LBB0_257
        mov rdi, rbx
        lea rsi, [dbg_L_str_64]
        call equal
        test eax, eax
        jne dbg_LBB0_137
        mov rdi, rbx
        lea rsi, [dbg_L_str_65]
        call equal
        test eax, eax
        je dbg_LBB0_158
dbg_LBB0_137:
        lea rdi, [dbg_L_str_66]
        call log_line
        lea rdi, [dbg_L_str_67]
        call log_line
        lea rdi, [dbg_L_str_68]
        call log_line
        lea rdi, [dbg_L_str_69]
        call log_line
        lea rdi, [dbg_L_str_70]
dbg_LBB0_138:
        call log_line
dbg_LBB0_139:
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
dbg_LBB0_140:
        xor esi, esi
        lea r10, [pixels]
        jmp dbg_LBB0_5
dbg_LBB0_141:
        mov rcx, qword[following]
        cmp rcx, qword[size]
        jb dbg_LBB0_233
dbg_LBB0_142:
        cmp esi, 75
        sete cl
        mov edx, dword[caret]
        test edx, edx
        setne dil
        and dil, cl
        cmp dil, 1
        je dbg_LBB0_232
        cmp esi, 77
        sete dil
        mov ecx, dword[len]
        cmp edx, ecx
        setl r8b
        and r8b, dil
        cmp r8b, 1
        je dbg_LBB0_239
        cmp esi, 79
        je dbg_LBB0_245
        cmp esi, 71
        je dbg_LBB0_246
        movsxd rdi, ecx
        test edx, edx
        setne r8b
        cmp esi, 14
        sete r9b
        test r9b, r8b
        jne dbg_LBB0_247
        cmp edx, ecx
        setl r8b
        cmp esi, 83
        sete sil
        test sil, r8b
        jne dbg_LBB0_248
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
        jmp dbg_LBB0_253
dbg_LBB0_149:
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
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov eax, dword[caret]
        mov dword[draft_caret], eax
        jmp dbg_LBB0_152
dbg_LBB0_151:
        mov rbx, qword[rax + 8]
dbg_LBB0_152:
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
dbg_LBB0_153:
        cmp byte[rax + r14], 0
        lea rax, [rax + 1]
        jne dbg_LBB0_153
        dec eax
        mov dword[len], eax
        test rbx, rbx
        jne dbg_LBB0_156
        mov eax, dword[draft_caret]
dbg_LBB0_156:
        mov dword[caret], eax
        jmp dbg_LBB0_140
dbg_LBB0_157:
        lea rdi, [dbg_L_str_61]
        call log_line
        jmp dbg_LBB0_117
dbg_LBB0_158:
        mov rdi, rbx
        lea rsi, [dbg_L_str_71]
        call equal
        test eax, eax
        je dbg_LBB0_162
        mov rdi, r12
        lea rsi, [rbp - 72]
        call expression
        test eax, eax
        je dbg_LBB0_139
        lea rdi, [dbg_L_str_72]
        call begin
        mov rdi, qword[rbp - 72]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_73]
        call append
        mov rdi, qword[rbp - 72]
dbg_LBB0_161:
        call number
        lea rdi, [line]
        jmp dbg_LBB0_138
dbg_LBB0_162:
        mov rdi, rbx
        lea rsi, [dbg_L_str_74]
        call equal
        test eax, eax
        je dbg_LBB0_164
        mov rdi, r12
        jmp dbg_LBB0_166
dbg_LBB0_164:
        mov rdi, rbx
        lea rsi, [dbg_L_str_75]
        call equal
        test eax, eax
        je dbg_LBB0_167
        lea rdi, [path]
dbg_LBB0_166:
        call load_image
        jmp dbg_LBB0_139
dbg_LBB0_167:
        mov rdi, rbx
        lea rsi, [dbg_L_str_76]
        call equal
        test eax, eax
        je dbg_LBB0_207
        and qword[symbols+64], 0
        mov edx, 131072
        mov rdi, r12
        lea rsi, [map]
        call load_bounded
        lea rdi, [dbg_L_str_85]
        test rax, rax
        jle dbg_LBB0_138
        lea rbx, [map]
        mov byte[rax + rbx], 0
        push 4
        pop rax
        mov dword[rbp - 60], eax
        push 1
        pop r13
dbg_LBB0_170:
        mov r14b, byte[rbx]
        mov r12d, dword[rbp - 60]
        movsxd r15, r12d
        test r14b, r14b
        je dbg_LBB0_206
        cmp r12d, 2048
        jge dbg_LBB0_206
        mov rdi, rbx
        call spaces
        mov r12, rax
dbg_LBB0_173:
        inc rbx
        test r14b, r14b
        je dbg_LBB0_178
        movzx eax, r14b
        cmp eax, 10
        je dbg_LBB0_177
        cmp eax, 13
        je dbg_LBB0_177
        mov r14b, byte[rbx]
        jmp dbg_LBB0_173
dbg_LBB0_177:
        mov byte[rbx - 1], 0
        jmp dbg_LBB0_179
dbg_LBB0_178:
        dec rbx
dbg_LBB0_179:
        mov al, byte[r12]
        cmp al, 46
        jne dbg_LBB0_184
        mov rax, r12
        inc rax
        mov cl, 46
        mov rdx, 4294967809
dbg_LBB0_181:
        cmp cl, 32
        ja dbg_LBB0_183
        movzx ecx, cl
        bt rdx, rcx
        jb dbg_LBB0_194
dbg_LBB0_183:
        mov cl, byte[rax]
        inc rax
        jmp dbg_LBB0_181
dbg_LBB0_184:
        test r13d, r13d
        mov r13d, 0
        je dbg_LBB0_170
        push 1
        pop r13
        cmp al, 48
        jne dbg_LBB0_170
        cmp byte[r12 + 1], 120
        jne dbg_LBB0_170
        add r12, 2
        push -17
        pop rax
        xor r14d, r14d
dbg_LBB0_188:
        movsx ecx, byte[r12]
        test ecx, ecx
        je dbg_LBB0_197
        lea edx, [rcx - 48]
        cmp dl, 9
        ja dbg_LBB0_191
        add ecx, -48
        jmp dbg_LBB0_193
dbg_LBB0_191:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja dbg_LBB0_197
        add edx, -87
        mov ecx, edx
dbg_LBB0_193:
        shl r14, 4
        mov ecx, ecx
        or r14, rcx
        inc r12
        inc eax
        jmp dbg_LBB0_188
dbg_LBB0_194:
        mov byte[rax - 1], 0
        mov rdi, r12
        lea rsi, [dbg_L_str_86]
        call equal
        push 1
        pop r13
        test eax, eax
        jne dbg_LBB0_170
        mov rdi, r12
        lea rsi, [dbg_L_str_87]
        call equal
        test eax, eax
        jne dbg_LBB0_170
        mov rdi, r12
        lea rsi, [dbg_L_str_88]
        call equal
        mov r13d, eax
        jmp dbg_LBB0_170
dbg_LBB0_197:
        push 1
        pop r13
        cmp eax, -16
        jb dbg_LBB0_170
        cmp cl, 32
        je dbg_LBB0_200
        movzx eax, cl
        cmp eax, 9
        jne dbg_LBB0_170
dbg_LBB0_200:
        mov rdi, r12
        call spaces
        mov rcx, rax
dbg_LBB0_201:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja dbg_LBB0_203
        mov rsi, 4294967809
        bt rsi, rdx
        jb dbg_LBB0_204
dbg_LBB0_203:
        inc rcx
        jmp dbg_LBB0_201
dbg_LBB0_204:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r13
        je dbg_LBB0_170
        inc dword[rbp - 60]
        shl r15, 4
        lea rcx, [symbols]
        mov qword[r15 + rcx], rax
        mov qword[r15 + rcx + 8], r14
        jmp dbg_LBB0_170
dbg_LBB0_206:
        shl r15, 4
        lea rax, [symbols]
        and qword[r15 + rax], 0
        lea rdi, [dbg_L_str_89]
        call begin
        add r12d, -4
        movsxd rdi, r12d
        jmp dbg_LBB0_161
dbg_LBB0_207:
        mov rdi, rbx
        lea rsi, [dbg_L_str_77]
        call equal
        test eax, eax
        je dbg_LBB0_216
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 608]
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_225
        mov rbx, rax
        cmp rax, 11
        cmovae rbx, r15
        lea r14, [rbp - 600]
        xor r15d, r15d
dbg_LBB0_210:
        cmp r15, rbx
        je dbg_LBB0_139
        lea rdi, [dbg_L_str_91]
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 608]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_92]
        call append
        mov edi, dword[rbp + r12 - 568]
        call number
        lea rdi, [dbg_L_str_93]
        call append
        xor r12d, r12d
dbg_LBB0_212:
        cmp r12, 32
        je dbg_LBB0_215
        mov al, byte[r14 + r12]
        test al, al
        je dbg_LBB0_215
        movsx edi, al
        call put
        inc r12
        jmp dbg_LBB0_212
dbg_LBB0_215:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp dbg_LBB0_210
dbg_LBB0_216:
        mov rdi, rbx
        lea rsi, [dbg_L_str_78]
        call equal
        test eax, eax
        jne dbg_LBB0_218
        mov rdi, rbx
        lea rsi, [dbg_L_str_79]
        call equal
        test eax, eax
        je dbg_LBB0_227
dbg_LBB0_218:
        cmp qword[size], 0
        je dbg_LBB0_226
        cmp byte[r12], 0
        je dbg_LBB0_224
        mov rdi, r12
        lea rsi, [rbp - 72]
        call expression
        test eax, eax
        je dbg_LBB0_139
        mov rcx, qword[rbp - 72]
        mov rax, rcx
        sub rax, qword[base]
        setae sil
        mov rdx, qword[size]
        cmp rax, rdx
        setb dil
        test sil, dil
        jne dbg_LBB0_223
        mov rax, rcx
        cmp rcx, rdx
        jae dbg_LBB0_228
dbg_LBB0_223:
        mov qword[offset], rax
        mov r14b, byte[rbx]
dbg_LBB0_224:
        and dword[pages], 0
        xor eax, eax
        cmp r14b, 117
        sete al
        mov dword[code], eax
        jmp dbg_LBB0_139
dbg_LBB0_225:
        lea rdi, [dbg_L_str_90]
        jmp dbg_LBB0_138
dbg_LBB0_226:
        lea rdi, [dbg_L_str_80]
        jmp dbg_LBB0_138
dbg_LBB0_227:
        lea rdi, [dbg_L_str_82]
        jmp dbg_LBB0_138
dbg_LBB0_228:
        lea rdi, [dbg_L_str_81]
        jmp dbg_LBB0_138
dbg_LBB0_229:
        movsxd rax, dword[pages]
        test rax, rax
        je dbg_LBB0_237
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        lea rcx, [previous]
        mov rax, qword[rcx + 8*rax - 8]
dbg_LBB0_231:
        mov qword[offset], rax
        jmp dbg_LBB0_4
dbg_LBB0_232:
        dec edx
        jmp dbg_LBB0_240
dbg_LBB0_233:
        mov eax, dword[pages]
        cmp eax, 64
        lea rdi, [previous]
        jne dbg_LBB0_242
        push 1
        pop rax
dbg_LBB0_235:
        cmp rax, 64
        je dbg_LBB0_241
        mov rdx, qword[rdi + 8*rax]
        mov qword[rdi + 8*rax - 8], rdx
        inc rax
        jmp dbg_LBB0_235
dbg_LBB0_237:
        cmp dword[code], 0
        mov rax, qword[offset]
        je dbg_LBB0_244
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        jmp dbg_LBB0_243
dbg_LBB0_239:
        inc edx
dbg_LBB0_240:
        mov dword[caret], edx
        jmp dbg_LBB0_4
dbg_LBB0_241:
        push 63
        pop rax
dbg_LBB0_242:
        mov rdx, qword[offset]
        lea esi, [rax + 1]
        mov dword[pages], esi
        cdqe
        mov qword[rdi + 8*rax], rdx
dbg_LBB0_243:
        mov qword[offset], rcx
        jmp dbg_LBB0_4
dbg_LBB0_244:
        sub rax, 192
        mov ecx, 0
        cmovb rax, rcx
        jmp dbg_LBB0_231
dbg_LBB0_245:
        mov dword[caret], ecx
        jmp dbg_LBB0_4
dbg_LBB0_246:
        and dword[caret], 0
        jmp dbg_LBB0_4
dbg_LBB0_247:
        dec edx
        mov dword[caret], edx
dbg_LBB0_248:
        movsxd rax, edx
dbg_LBB0_249:
        cmp rax, rdi
        jge dbg_LBB0_251
        mov dl, byte[rax + r14 + 1]
        mov byte[rax + r14], dl
        inc rax
        jmp dbg_LBB0_249
dbg_LBB0_251:
        dec ecx
dbg_LBB0_252:
        mov dword[len], ecx
        jmp dbg_LBB0_4
dbg_LBB0_253:
        movsxd rsi, edx
dbg_LBB0_254:
        cmp rdi, rsi
        jl dbg_LBB0_256
        mov r8b, byte[rdi + r14]
        mov byte[rdi + r14 + 1], r8b
        dec rdi
        jmp dbg_LBB0_254
dbg_LBB0_256:
        inc edx
        mov dword[caret], edx
        mov byte[rsi + r14], al
        inc ecx
        jmp dbg_LBB0_252
dbg_LBB0_257:
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
builtins:
        push rbp
        mov rbp, rsp
        mov rax, qword[base]
        lea rcx, [dbg_L_str_2]
        mov qword[symbols], rcx
        mov qword[symbols+8], rax
        mov rcx, qword[entry]
        lea rdx, [dbg_L_str_3]
        mov qword[symbols+16], rdx
        mov qword[symbols+24], rcx
        mov rcx, qword[size]
        lea rdx, [dbg_L_str_4]
        mov qword[symbols+32], rdx
        mov qword[symbols+40], rcx
        add rax, qword[offset]
        lea rcx, [dbg_L_str_5]
        mov qword[symbols+48], rcx
        mov qword[symbols+56], rax
        and qword[symbols+64], 0
        pop rbp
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
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
dbg_LBB4_1:
        cmp eax, ecx
        je dbg_LBB4_4
        mov dl, byte[rsi + rcx]
        test dl, dl
        je dbg_LBB4_4
        mov byte[rdi + rcx], dl
        inc rcx
        jmp dbg_LBB4_1
dbg_LBB4_4:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
little:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
        mov rdx, rcx
dbg_LBB5_1:
        sub rdx, 1
        jb dbg_LBB5_3
        shl rax, 8
        movzx ecx, byte[rdi + rcx - 1]
        or rax, rcx
        mov rcx, rdx
        jmp dbg_LBB5_1
dbg_LBB5_3:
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
dbg_LBB7_1:
        mov al, byte[rbx]
        test al, al
        je dbg_LBB7_4
        cmp dword[pos], 91
        jg dbg_LBB7_4
        inc rbx
        movsx edi, al
        call put
        jmp dbg_LBB7_1
dbg_LBB7_4:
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
        jg dbg_LBB8_2
        mov byte[rcx + rax], dil
        inc ecx
        mov dword[pos], ecx
dbg_LBB8_2:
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
dbg_LBB9_1:
        cmp r14, -4
        je dbg_LBB9_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp dbg_LBB9_1
dbg_LBB9_3:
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
        ja dbg_LBB10_2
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
        jmp dbg_LBB10_4
dbg_LBB10_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je dbg_LBB10_3
        pop rbx
        pop r14
        pop rbp
        ret
dbg_LBB10_3:
        mov al, 100
dbg_LBB10_4:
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
        jb dbg_LBB11_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
dbg_LBB11_2:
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
dbg_LBB12_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je dbg_LBB12_3
        cmp ecx, 9
        jne dbg_LBB12_4
dbg_LBB12_3:
        inc rax
        jmp dbg_LBB12_1
dbg_LBB12_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
dbg_LBB13_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je dbg_LBB13_4
        cmp cl, dl
        jne dbg_LBB13_4
        inc rax
        jmp dbg_LBB13_1
dbg_LBB13_4:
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
        mov qword[symbols+56], rax
        lea rsi, [symbols]
        call evaluate
        mov ebx, eax
        test eax, eax
        je dbg_LBB14_2
        cmp ebx, 2
        lea rax, [dbg_L_str_83]
        lea rdi, [dbg_L_str_84]
        cmove rdi, rax
        call log_line
dbg_LBB14_2:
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
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,49,50,56,32,75,105,66,41,46,0
dbg_L_str_86:
        db 46,116,101,120,116,0
dbg_L_str_87:
        db 46,100,97,116,97,0
dbg_L_str_88:
        db 46,98,115,115,0
dbg_L_str_89:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
dbg_L_str_90:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_91:
        db 80,73,68,32,0
dbg_L_str_92:
        db 32,32,32,116,104,114,101,97,100,115,32,0
dbg_L_str_93:
        db 32,32,32,0
virtual at mtdbg_bss
        align 16
symbols:
        rb 32784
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
map:
        rb 131073
        align 16
draft:
        rb 93
        align 4
draft_caret:
        rb 4
end virtual
