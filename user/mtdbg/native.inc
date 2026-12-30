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
        lea r12, [pixels]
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
        mov dword[r12 + 4*rax + 1320976], ecx
        mov dword[r12 + 4*rax + 749584], ecx
        mov dword[r12 + 4*rax + 86032], ecx
        inc rax
        jmp dbg_LBB0_7
dbg_LBB0_9:
        mov dword[r12 + 4*rsi], 1910575
        inc rsi
        jmp dbg_LBB0_5
dbg_LBB0_10:
        cmp dword[code], 0
        lea rdi, [dbg_L_str_20]
        lea rax, [dbg_L_str_21]
        cmove rdi, rax
        call begin
        lea rdi, [dbg_L_str_22]
        call append
        mov rdi, qword[base]
        push 16
        pop rbx
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_23]
        call append
        mov rdi, qword[entry]
        mov esi, ebx
        call hex
        lea rdi, [dbg_L_str_24]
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
        mov rbx, qword[offset]
        add rbx, qword[base]
        lea rdi, [dbg_L_str_26]
        call begin
        mov rdi, rbx
        call near_symbol
        test rax, rax
        je dbg_LBB0_18
        mov r12, rax
        mov rdi, qword[rax]
        call append
        sub rbx, qword[r12 + 8]
        je dbg_LBB0_16
        lea rdi, [dbg_L_str_29]
        call append
        push 1
        pop rsi
        mov rax, rbx
dbg_LBB0_13:
        cmp rax, 15
        jbe dbg_LBB0_15
        inc esi
        shr rax, 4
        jmp dbg_LBB0_13
dbg_LBB0_15:
        mov rdi, rbx
        call hex
dbg_LBB0_16:
        cmp dword[pos], 23
        jl dbg_LBB0_18
        lea rdi, [line+19]
        lea rsi, [dbg_L_str_30]
        push 3
        pop rdx
        call copy
dbg_LBB0_18:
        mov edi, 584
        push 6
        pop rsi
        mov edx, 2273612
        lea rcx, [line]
        call draw_text
        mov rax, qword[offset]
        mov qword[following], rax
        cmp qword[size], 0
        jne dbg_LBB0_20
        push 8
        pop rdi
        push 36
        pop rsi
        mov edx, 2273612
        lea rcx, [dbg_L_str_25]
        call draw_text
dbg_LBB0_20:
        xor r15d, r15d
dbg_LBB0_21:
        cmp r15d, 12
        je dbg_LBB0_113
        mov r13, qword[following]
        call view_end
        mov rbx, rax
        sub rbx, r13
        jbe dbg_LBB0_113
        mov rax, qword[size]
        cmp r13, rax
        jae dbg_LBB0_25
        mov rax, qword[image]
        add rax, r13
        mov qword[rbp - 72], rax
        jmp dbg_LBB0_32
dbg_LBB0_25:
        mov rsi, qword[rw_offset]
        mov rcx, r13
        sub rcx, rsi
        mov rdx, qword[rx_bytes]
        sub rax, rdx
        add rdx, r13
        sub rdx, rsi
        add rdx, qword[image]
        xor esi, esi
        lea r14, [image_row.row]
dbg_LBB0_26:
        cmp rsi, 16
        je dbg_LBB0_31
        lea rdi, [rcx + rsi]
        cmp rdi, rax
        jae dbg_LBB0_29
        mov dil, byte[rdx + rsi]
        jmp dbg_LBB0_30
dbg_LBB0_29:
        xor edi, edi
dbg_LBB0_30:
        mov byte[rsi + r14], dil
        inc rsi
        jmp dbg_LBB0_26
dbg_LBB0_31:
        mov qword[rbp - 72], r14
dbg_LBB0_32:
        imul r12d, r15d, 17
        add r12d, 36
        mov r14d, r15d
        lea r15, [dbg_L_str_26]
        mov rdi, r15
        call begin
        add r13, qword[base]
        mov rdi, r13
        push 16
        pop rsi
        call hex
        mov dword[rbp - 80], r14d
        test r14d, r14d
        mov edx, 47520
        mov eax, 15504128
        cmove edx, eax
        push 8
        pop rdi
        mov esi, r12d
        lea rcx, [line]
        call draw_text
        mov rdi, r15
        call begin
        cmp dword[code], 0
        je dbg_LBB0_40
        xor r13d, r13d
        mov edx, 0
        cmp rbx, 2
        mov r14, qword[rbp - 72]
        jb dbg_LBB0_35
        movzx edx, byte[r14]
        mov eax, edx
        and eax, -16
        xor r13d, r13d
        cmp eax, 64
        sete r13b
        mov eax, 0
        cmovne edx, eax
dbg_LBB0_35:
        mov r10, qword[following]
        add r10, qword[base]
        mov r15d, r13d
        mov cl, byte[r14 + r15]
        inc r15
        movzx eax, cl
        mov r8d, edx
        and r8d, 8
        lea r9d, [8*rdx]
        and r9d, 8
        test edx, edx
        jne dbg_LBB0_49
        cmp cl, 15
        jne dbg_LBB0_49
        cmp rbx, r15
        jbe dbg_LBB0_68
        cmp byte[r14 + r15], 5
        jne dbg_LBB0_68
        lea rdi, [dbg_L_str_31]
        call append
        push 2
        pop r13
        mov r15d, r13d
        jmp dbg_LBB0_105
dbg_LBB0_40:
        cmp rbx, 16
        push 16
        pop rax
        cmovae rbx, rax
        xor r15d, r15d
        push 46
        pop r13
        mov r14, qword[rbp - 72]
dbg_LBB0_41:
        cmp rbx, r15
        je dbg_LBB0_43
        movzx edi, byte[r14 + r15]
        push 2
        pop rsi
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp dbg_LBB0_41
dbg_LBB0_43:
        mov edi, 150
        mov esi, r12d
        mov edx, 15504128
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_26]
        call begin
        xor r15d, r15d
dbg_LBB0_44:
        cmp rbx, r15
        je dbg_LBB0_48
        movzx eax, byte[r14 + r15]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb dbg_LBB0_47
        mov eax, r13d
dbg_LBB0_47:
        movsx edi, al
        call put
        inc r15
        jmp dbg_LBB0_44
dbg_LBB0_48:
        mov edi, 548
        mov esi, r12d
        mov edx, 16777215
        jmp dbg_LBB0_109
dbg_LBB0_49:
        test edx, edx
        jne dbg_LBB0_52
        cmp cl, -61
        jne dbg_LBB0_52
        lea rdi, [dbg_L_str_32]
        jmp dbg_LBB0_61
dbg_LBB0_52:
        test edx, edx
        jne dbg_LBB0_55
        cmp al, -112
        jne dbg_LBB0_55
        lea rdi, [dbg_L_str_33]
        jmp dbg_LBB0_61
dbg_LBB0_55:
        test edx, edx
        jne dbg_LBB0_58
        cmp cl, -4
        jne dbg_LBB0_58
        lea rdi, [dbg_L_str_34]
        jmp dbg_LBB0_61
dbg_LBB0_58:
        test edx, edx
        jne dbg_LBB0_62
        cmp al, -55
        jne dbg_LBB0_62
        lea rdi, [dbg_L_str_35]
dbg_LBB0_61:
        call append
        push 1
        pop rax
        mov r15d, eax
        jmp dbg_LBB0_74
dbg_LBB0_62:
        mov edi, eax
        and edi, 7
        or edi, r9d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne dbg_LBB0_64
        cmp al, 88
        mov ebx, edi
        lea rdi, [dbg_L_str_37]
        lea rax, [dbg_L_str_36]
        cmovb rdi, rax
        call append
        mov edi, ebx
        push 1
        pop rsi
        call reg_name
        jmp dbg_LBB0_74
dbg_LBB0_64:
        mov dword[rbp - 48], edi
        mov esi, eax
        and sil, -8
        mov r11d, r15d
        cmp sil, -72
        jne dbg_LBB0_66
        xor esi, esi
        test r8d, r8d
        setne sil
        lea edi, [r15 + 4*rsi]
        add edi, 4
        mov qword[rbp - 56], rdi
        cmp rbx, rdi
        jae dbg_LBB0_110
dbg_LBB0_66:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne dbg_LBB0_68
        lea esi, [r13 + 5]
        mov qword[rbp - 56], rsi
        cmp rbx, rsi
        jae dbg_LBB0_111
dbg_LBB0_68:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne dbg_LBB0_75
        cmp rbx, r15
        jbe dbg_LBB0_75
        mov rbx, r10
        lea rdi, [dbg_L_str_58]
        cmp eax, 235
        je dbg_LBB0_72
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
dbg_LBB0_72:
        call append
        push 32
        pop rdi
        call put
        movsx rax, byte[r14 + r15]
        add rbx, r15
        lea rdi, [rax + rbx]
        inc rdi
        call operand_address
        or r13d, 2
dbg_LBB0_73:
        mov r15d, r13d
dbg_LBB0_74:
        push 2
        pop r13
dbg_LBB0_105:
        mov edi, 412
        mov esi, r12d
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        lea rdi, [dbg_L_str_26]
        call begin
        mov ebx, r15d
        xor r15d, r15d
dbg_LBB0_106:
        cmp rbx, r15
        je dbg_LBB0_108
        movzx edi, byte[r14 + r15]
        mov esi, r13d
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp dbg_LBB0_106
dbg_LBB0_108:
        mov edi, 150
        mov esi, r12d
        mov edx, 15504128
dbg_LBB0_109:
        lea rcx, [line]
        call draw_text
        add qword[following], rbx
        mov r15d, dword[rbp - 80]
        inc r15d
        jmp dbg_LBB0_21
dbg_LBB0_75:
        cmp rbx, r15
        jbe dbg_LBB0_92
        cmp eax, 57
        ja dbg_LBB0_78
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb dbg_LBB0_80
dbg_LBB0_78:
        lea esi, [rax - 133]
        cmp esi, 8
        ja dbg_LBB0_92
        mov edi, 337
        bt edi, esi
        jae dbg_LBB0_92
dbg_LBB0_80:
        lea esi, [r13 + 2]
        mov qword[rbp - 56], rsi
        movzx r11d, byte[r14 + r15]
        mov esi, r11d
        shr esi, 3
        and esi, 7
        and edx, 4
        lea esi, [rsi + 2*rdx]
        mov edx, r11d
        and edx, -57
        cmp edx, 5
        jne dbg_LBB0_84
        cmp rax, 141
        je dbg_LBB0_83
        cmp eax, 139
        jne dbg_LBB0_84
dbg_LBB0_83:
        or r13d, 6
        cmp rbx, r13
        jae dbg_LBB0_99
dbg_LBB0_84:
        cmp r11b, -64
        jb dbg_LBB0_91
        cmp al, -115
        je dbg_LBB0_91
        cmp eax, 1
        mov dword[rbp - 76], r8d
        mov dword[rbp - 48], esi
        je dbg_LBB0_102
        cmp eax, 41
        push 2
        pop r13
        je dbg_LBB0_100
        cmp eax, 57
        je dbg_LBB0_101
        lea rdi, [dbg_L_str_61]
        cmp eax, 133
        je dbg_LBB0_103
        cmp cl, -119
        lea rdi, [dbg_L_str_65]
        lea rcx, [dbg_L_str_38]
        cmovae rdi, rcx
        jmp dbg_LBB0_103
dbg_LBB0_91:
        mov r15, qword[rbp - 56]
dbg_LBB0_92:
        cmp eax, 131
        jne dbg_LBB0_98
        lea eax, [r15 + 2]
        mov qword[rbp - 56], rax
        cmp rbx, rax
        jb dbg_LBB0_98
        mov ebx, r15d
        movzx eax, byte[r14 + rbx]
        cmp rax, 192
        jb dbg_LBB0_98
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov r15d, r8d
        mov r13d, r9d
        call append
        movzx eax, byte[r14 + rbx]
        and eax, 7
        or r13d, eax
        mov edi, r13d
        mov esi, r15d
        call reg_name
        lea rdi, [dbg_L_str_39]
        call append
        movsx ebx, byte[r14 + rbx + 1]
        test ebx, ebx
        push 2
        pop r13
        jns dbg_LBB0_97
        push 45
        pop rdi
        call put
        neg ebx
dbg_LBB0_97:
        mov edi, ebx
        mov esi, r13d
        call hex
        jmp dbg_LBB0_104
dbg_LBB0_98:
        lea rdi, [dbg_L_str_70]
        call append
        movzx edi, byte[r14]
        push 2
        pop r13
        mov esi, r13d
        call hex
        push 1
        pop rax
        mov r15d, eax
        jmp dbg_LBB0_105
dbg_LBB0_99:
        cmp eax, 141
        mov dword[rbp - 48], esi
        lea rdi, [dbg_L_str_38]
        lea rax, [dbg_L_str_59]
        cmove rdi, rax
        mov ebx, r8d
        mov r15, r10
        call append
        mov edi, dword[rbp - 48]
        mov esi, ebx
        call reg_name
        lea rdi, [dbg_L_str_60]
        call append
        mov ebx, dword[rbp - 56]
        lea rdi, [r14 + rbx]
        push 4
        pop rsi
        call little
        cdqe
        add r15, rbx
        lea rdi, [rax + r15]
        add rdi, 4
        call operand_address
        push 93
        pop rdi
        call put
        jmp dbg_LBB0_73
dbg_LBB0_100:
        lea rdi, [dbg_L_str_63]
        jmp dbg_LBB0_103
dbg_LBB0_101:
        lea rdi, [dbg_L_str_64]
        jmp dbg_LBB0_103
dbg_LBB0_102:
        lea rdi, [dbg_L_str_62]
        push 2
        pop r13
dbg_LBB0_103:
        and r11d, 7
        or r11d, r9d
        cmp eax, 51
        sete byte[rbp - 41]
        cmp eax, 139
        sete r15b
        mov ebx, r11d
        call append
        or r15b, byte[rbp - 41]
        test r15b, r15b
        mov edi, ebx
        mov eax, dword[rbp - 48]
        cmovne edi, eax
        cmove ebx, eax
        mov r15d, dword[rbp - 76]
        mov esi, r15d
        call reg_name
        lea rdi, [dbg_L_str_39]
        call append
        mov edi, ebx
        mov esi, r15d
        call reg_name
dbg_LBB0_104:
        mov r15, qword[rbp - 56]
        jmp dbg_LBB0_105
dbg_LBB0_110:
        lea ebx, [4*rsi + 4]
        lea rdi, [dbg_L_str_38]
        mov r15d, r8d
        mov r13, r11
        call append
        mov edi, dword[rbp - 48]
        mov esi, r15d
        call reg_name
        lea rdi, [dbg_L_str_39]
        call append
        add r13, r14
        mov rdi, r13
        mov esi, ebx
        call little
        add ebx, ebx
        mov rdi, rax
        mov esi, ebx
        call hex
        jmp dbg_LBB0_112
dbg_LBB0_111:
        cmp eax, 232
        lea rdi, [dbg_L_str_41]
        lea rax, [dbg_L_str_40]
        cmove rdi, rax
        mov rbx, r10
        mov r15, r11
        call append
        lea rdi, [r14 + r15]
        push 4
        pop rsi
        call little
        cdqe
        add rbx, r15
        lea rdi, [rax + rbx]
        add rdi, 4
        call operand_address
dbg_LBB0_112:
        push 2
        pop r13
        jmp dbg_LBB0_104
dbg_LBB0_113:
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
        lea r13, [input]
dbg_LBB0_114:
        mov rax, rbx
        xor edx, edx
        div r15
        cmp ebx, ecx
        jge dbg_LBB0_116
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
        jmp dbg_LBB0_114
dbg_LBB0_116:
        push 8
        pop rdi
        mov esi, 438
        mov edx, 2273612
        lea rcx, [dbg_L_str_27]
        call draw_text
        push 24
        pop rdi
        mov esi, 438
        mov edx, 16777215
        mov rcx, r13
        call draw_text
        mov eax, dword[caret]
        lea eax, [8*rax + 349464]
        cdqe
        shl rax, 2
        xor ecx, ecx
        lea r12, [pixels]
dbg_LBB0_117:
        cmp rcx, 8
        je dbg_LBB0_119
        lea rdx, [rax + 4*rcx]
        mov dword[r12 + rdx], 15504128
        inc rcx
        jmp dbg_LBB0_117
dbg_LBB0_119:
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
        js dbg_LBB0_237
        call key_event
        mov ebx, eax
        mov esi, 0
        test bx, bx
        js dbg_LBB0_5
        mov r14d, ebx
        shr r14d, 8
        mov eax, 255
        and r14d, eax
        cmp r14d, 28
        je dbg_LBB0_130
        cmp r14d, 1
        je dbg_LBB0_197
        cmp r14d, 72
        je dbg_LBB0_127
        cmp r14d, 73
        je dbg_LBB0_200
        cmp r14d, 81
        je dbg_LBB0_153
        cmp r14d, 80
        jne dbg_LBB0_154
dbg_LBB0_127:
        mov rax, qword[browsing]
        test rax, rax
        je dbg_LBB0_161
        cmp r14d, 72
        jne dbg_LBB0_204
        mov rbx, qword[rax]
        mov esi, 0
        test rbx, rbx
        je dbg_LBB0_5
        jmp dbg_LBB0_210
dbg_LBB0_130:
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
        jne dbg_LBB0_134
        mov edx, 4096
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle dbg_LBB0_162
        mov qword[history_page], rax
        xor ecx, ecx
dbg_LBB0_134:
        lea edx, [rcx + 1]
        mov dword[history_used], edx
        mov ecx, ecx
        imul rdx, rcx, 112
        lea rbx, [rax + rdx]
        mov rcx, qword[latest]
        mov qword[rax + rdx], rcx
        and qword[rax + rdx + 8], 0
        test rcx, rcx
        je dbg_LBB0_136
        mov qword[rcx + 8], rbx
dbg_LBB0_136:
        lea rdi, [rbx + 16]
        mov rsi, r13
        push 92
        pop rdx
        call copy
        mov qword[latest], rbx
dbg_LBB0_137:
        lea rdi, [dbg_L_str_73]
        call begin
        mov rdi, r13
        call append
        lea rdi, [line]
        call log_line
        mov rdi, r13
        call spaces
        mov rbx, rax
        mov rdi, rax
dbg_LBB0_138:
        movzx eax, byte[rdi]
        test eax, eax
        je dbg_LBB0_145
        cmp eax, 9
        je dbg_LBB0_144
        cmp eax, 32
        je dbg_LBB0_144
        lea ecx, [rax - 65]
        cmp cl, 25
        ja dbg_LBB0_143
        or al, 32
        mov byte[rdi], al
dbg_LBB0_143:
        inc rdi
        jmp dbg_LBB0_138
dbg_LBB0_144:
        mov byte[rdi], 0
        inc rdi
dbg_LBB0_145:
        call spaces
        mov r14b, byte[rbx]
        test r14b, r14b
        je dbg_LBB0_152
        mov r12, rax
        mov rdi, rbx
        lea rsi, [dbg_L_str_75]
        call equal
        test eax, eax
        jne dbg_LBB0_237
        mov rdi, rbx
        lea rsi, [dbg_L_str_76]
        call equal
        test eax, eax
        jne dbg_LBB0_237
        mov rdi, rbx
        lea rsi, [dbg_L_str_77]
        call equal
        test eax, eax
        jne dbg_LBB0_150
        mov rdi, rbx
        lea rsi, [dbg_L_str_78]
        call equal
        test eax, eax
        je dbg_LBB0_163
dbg_LBB0_150:
        lea rdi, [dbg_L_str_79]
        call log_line
        lea rdi, [dbg_L_str_80]
        call log_line
        lea rdi, [dbg_L_str_81]
        call log_line
        lea rdi, [dbg_L_str_82]
        call log_line
        lea rdi, [dbg_L_str_83]
        call log_line
        lea rdi, [dbg_L_str_84]
dbg_LBB0_151:
        call log_line
dbg_LBB0_152:
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        xor esi, esi
        lea r12, [pixels]
        jmp dbg_LBB0_5
dbg_LBB0_153:
        mov r15, qword[following]
        call view_end
        cmp r15, rax
        jb dbg_LBB0_205
dbg_LBB0_154:
        cmp r14d, 75
        sete al
        mov ecx, dword[caret]
        test ecx, ecx
        setne dl
        and dl, al
        cmp dl, 1
        je dbg_LBB0_203
        cmp r14d, 77
        sete dl
        mov eax, dword[len]
        cmp ecx, eax
        setl sil
        and sil, dl
        cmp sil, 1
        je dbg_LBB0_218
        cmp r14d, 79
        je dbg_LBB0_224
        cmp r14d, 71
        je dbg_LBB0_225
        movsxd rdx, eax
        test ecx, ecx
        setne sil
        cmp r14d, 14
        sete dil
        test dil, sil
        jne dbg_LBB0_227
        cmp ecx, eax
        setl sil
        cmp r14d, 83
        sete dil
        test dil, sil
        jne dbg_LBB0_228
        mov esi, ebx
        mov edi, 255
        and esi, edi
        add esi, -32
        cmp esi, 95
        setb sil
        cmp eax, 92
        setl dil
        and dil, sil
        mov esi, 0
        cmp dil, 1
        jne dbg_LBB0_5
        jmp dbg_LBB0_233
dbg_LBB0_161:
        cmp r14d, 72
        sete al
        mov rbx, qword[latest]
        test rbx, rbx
        setne cl
        and cl, al
        mov esi, 0
        cmp cl, 1
        jne dbg_LBB0_5
        jmp dbg_LBB0_209
dbg_LBB0_162:
        lea rdi, [dbg_L_str_74]
        call log_line
        jmp dbg_LBB0_137
dbg_LBB0_163:
        mov rdi, rbx
        lea rsi, [dbg_L_str_85]
        call equal
        test eax, eax
        je dbg_LBB0_166
        mov rdi, r12
        lea rsi, [rbp - 64]
        call expression
        test eax, eax
        je dbg_LBB0_152
        lea rdi, [dbg_L_str_86]
        call begin
        mov rdi, qword[rbp - 64]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_87]
        call append
        mov rdi, qword[rbp - 64]
        call number
        lea rdi, [line]
        jmp dbg_LBB0_151
dbg_LBB0_166:
        mov rdi, rbx
        lea rsi, [dbg_L_str_88]
        call equal
        test eax, eax
        je dbg_LBB0_169
        mov rdi, r12
        jmp dbg_LBB0_168
dbg_LBB0_169:
        mov rdi, rbx
        lea rsi, [dbg_L_str_89]
        call equal
        test eax, eax
        je dbg_LBB0_171
        lea rdi, [path]
dbg_LBB0_168:
        call load_image
        jmp dbg_LBB0_152
dbg_LBB0_171:
        mov rdi, rbx
        lea rsi, [dbg_L_str_90]
        call equal
        test eax, eax
        je dbg_LBB0_173
        mov rdi, r12
        xor esi, esi
        call read_map
        jmp dbg_LBB0_152
dbg_LBB0_173:
        mov rdi, rbx
        lea rsi, [dbg_L_str_91]
        call equal
        test eax, eax
        je dbg_LBB0_182
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 608]
        xor r8d, r8d
        call native_call
        test rax, rax
        js dbg_LBB0_190
        mov rbx, rax
        cmp rax, 11
        cmovae rbx, r15
        lea r14, [rbp - 600]
        xor r15d, r15d
        lea r13, [dbg_L_str_100]
dbg_LBB0_176:
        cmp r15, rbx
        je dbg_LBB0_152
        mov rdi, r13
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 608]
        push 16
        pop rsi
        call hex
        lea rdi, [dbg_L_str_101]
        call append
        mov edi, dword[rbp + r12 - 568]
        call number
        lea rdi, [dbg_L_str_102]
        call append
        xor r12d, r12d
dbg_LBB0_178:
        cmp r12, 32
        je dbg_LBB0_181
        mov al, byte[r14 + r12]
        test al, al
        je dbg_LBB0_181
        movsx edi, al
        call put
        inc r12
        jmp dbg_LBB0_178
dbg_LBB0_181:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp dbg_LBB0_176
dbg_LBB0_182:
        mov rdi, rbx
        lea rsi, [dbg_L_str_92]
        call equal
        test eax, eax
        jne dbg_LBB0_184
        mov rdi, rbx
        lea rsi, [dbg_L_str_93]
        call equal
        test eax, eax
        je dbg_LBB0_192
dbg_LBB0_184:
        cmp qword[size], 0
        je dbg_LBB0_191
        cmp byte[r12], 0
        je dbg_LBB0_196
        mov rdi, r12
        lea rsi, [rbp - 64]
        call expression
        test eax, eax
        je dbg_LBB0_152
        mov rcx, qword[rbp - 64]
        mov rax, rcx
        mov rdx, qword[size]
        sub rax, qword[base]
        jae dbg_LBB0_193
dbg_LBB0_188:
        mov rax, rcx
        cmp rcx, rdx
        jb dbg_LBB0_195
        lea rdi, [dbg_L_str_95]
        jmp dbg_LBB0_151
dbg_LBB0_190:
        lea rdi, [dbg_L_str_99]
        jmp dbg_LBB0_151
dbg_LBB0_191:
        lea rdi, [dbg_L_str_94]
        jmp dbg_LBB0_151
dbg_LBB0_192:
        lea rdi, [dbg_L_str_96]
        jmp dbg_LBB0_151
dbg_LBB0_193:
        cmp rax, rdx
        jb dbg_LBB0_195
        mov rsi, rax
        sub rsi, qword[rw_offset]
        cmp rsi, qword[global_bytes]
        jae dbg_LBB0_188
dbg_LBB0_195:
        mov qword[offset], rax
        mov r14b, byte[rbx]
dbg_LBB0_196:
        and dword[pages], 0
        xor eax, eax
        cmp r14b, 117
        sete al
        mov dword[code], eax
        jmp dbg_LBB0_152
dbg_LBB0_197:
        cmp dword[len], 0
        jne dbg_LBB0_199
        cmp qword[browsing], 0
        je dbg_LBB0_237
dbg_LBB0_199:
        and qword[browsing], 0
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp dbg_LBB0_4
dbg_LBB0_200:
        movsxd rax, dword[pages]
        test rax, rax
        je dbg_LBB0_215
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        lea rcx, [previous]
        mov rax, qword[rcx + 8*rax - 8]
dbg_LBB0_202:
        mov qword[offset], rax
        jmp dbg_LBB0_4
dbg_LBB0_203:
        dec ecx
        jmp dbg_LBB0_219
dbg_LBB0_204:
        mov rbx, qword[rax + 8]
        jmp dbg_LBB0_210
dbg_LBB0_205:
        mov eax, dword[pages]
        cmp eax, 64
        lea rsi, [previous]
        jne dbg_LBB0_221
        push 1
        pop rax
dbg_LBB0_207:
        cmp rax, 64
        je dbg_LBB0_220
        mov rcx, qword[rsi + 8*rax]
        mov qword[rsi + 8*rax - 8], rcx
        inc rax
        jmp dbg_LBB0_207
dbg_LBB0_209:
        lea rdi, [draft]
        mov rsi, r13
        push 92
        pop rdx
        call copy
        mov eax, dword[caret]
        mov dword[draft_caret], eax
dbg_LBB0_210:
        mov qword[browsing], rbx
        lea rsi, [rbx + 16]
        test rbx, rbx
        lea rax, [draft]
        cmove rsi, rax
        mov rdi, r13
        push 92
        pop rdx
        call copy
        xor eax, eax
dbg_LBB0_211:
        cmp byte[rax + r13], 0
        lea rax, [rax + 1]
        jne dbg_LBB0_211
        dec eax
        mov dword[len], eax
        test rbx, rbx
        jne dbg_LBB0_214
        mov eax, dword[draft_caret]
dbg_LBB0_214:
        mov dword[caret], eax
        jmp dbg_LBB0_4
dbg_LBB0_215:
        mov rax, qword[offset]
        mov rcx, qword[rw_offset]
        mov rdx, rax
        sub rdx, rcx
        jae dbg_LBB0_222
        cmp dword[code], 0
        je dbg_LBB0_226
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        jmp dbg_LBB0_223
dbg_LBB0_218:
        inc ecx
dbg_LBB0_219:
        mov dword[caret], ecx
        jmp dbg_LBB0_4
dbg_LBB0_220:
        push 63
        pop rax
dbg_LBB0_221:
        mov rcx, qword[offset]
        lea edx, [rax + 1]
        mov dword[pages], edx
        cdqe
        mov qword[rsi + 8*rax], rcx
        mov qword[offset], r15
        jmp dbg_LBB0_4
dbg_LBB0_222:
        add rax, -192
        cmp rdx, 193
        cmovae rcx, rax
dbg_LBB0_223:
        mov qword[offset], rcx
        jmp dbg_LBB0_4
dbg_LBB0_224:
        mov dword[caret], eax
        jmp dbg_LBB0_4
dbg_LBB0_225:
        and dword[caret], 0
        jmp dbg_LBB0_4
dbg_LBB0_226:
        sub rax, 192
        mov ecx, 0
        cmovb rax, rcx
        jmp dbg_LBB0_202
dbg_LBB0_227:
        dec ecx
        mov dword[caret], ecx
dbg_LBB0_228:
        movsxd rcx, ecx
dbg_LBB0_229:
        cmp rcx, rdx
        jge dbg_LBB0_231
        mov sil, byte[rcx + r13 + 1]
        mov byte[rcx + r13], sil
        inc rcx
        jmp dbg_LBB0_229
dbg_LBB0_231:
        dec eax
dbg_LBB0_232:
        mov dword[len], eax
        jmp dbg_LBB0_4
dbg_LBB0_233:
        movsxd rsi, ecx
dbg_LBB0_234:
        cmp rdx, rsi
        jl dbg_LBB0_236
        mov dil, byte[rdx + r13]
        mov byte[rdx + r13 + 1], dil
        dec rdx
        jmp dbg_LBB0_234
dbg_LBB0_236:
        inc ecx
        mov dword[caret], ecx
        mov byte[rsi + r13], bl
        inc eax
        jmp dbg_LBB0_232
dbg_LBB0_237:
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
        and qword[addresses], 0
        lea rax, [basic]
        mov qword[symbols], rax
        mov dword[map_end], 4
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
        sub rsp, 56
        cmp byte[rdi], 0
        je dbg_LBB3_1
        mov rbx, rdi
        lea rsi, [rbp - 88]
        call read_owned
        test rax, rax
        je dbg_LBB3_3
        mov r14, rax
        mov r15, qword[rbp - 88]
        cmp r15, 8
        mov qword[rbp - 72], r15
        jb dbg_LBB3_5
        mov eax, 134217728
        mov qword[rbp - 80], rax
        mov r13, 3544421212362126923
        push 8
        pop rsi
        mov rdi, r14
        call little
        cmp rax, r13
        jne dbg_LBB3_7
        cmp r15, 24
        jb dbg_LBB3_21
        lea rdi, [r14 + 16]
        push 8
        pop rsi
        call little
        mov r12, rax
        xor eax, eax
        test r12b, 10
        setne al
        shl eax, 4
        add rax, 24
        test r12b, 4
        push 48
        pop r15
        cmove r15, rax
        lea rdi, [r14 + 12]
        push 4
        pop rsi
        call little
        cmp r12, 15
        jbe dbg_LBB3_11
dbg_LBB3_21:
        mov rdi, r14
        call release
        lea rdi, [dbg_L_str_9]
        jmp dbg_LBB3_22
dbg_LBB3_1:
        lea rdi, [dbg_L_str_6]
        jmp dbg_LBB3_22
dbg_LBB3_3:
        lea rdi, [dbg_L_str_7]
dbg_LBB3_22:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
dbg_LBB3_5:
        mov qword[rbp - 64], r14
        mov eax, 134217728
        mov qword[rbp - 80], rax
        jmp dbg_LBB3_8
dbg_LBB3_7:
        mov qword[rbp - 64], r14
dbg_LBB3_8:
        mov qword[rbp - 56], 0
        xor r13d, r13d
        xor r15d, r15d
        xor r14d, r14d
        xor r12d, r12d
dbg_LBB3_44:
        mov rdi, qword[image]
        call release
        mov rax, qword[rbp - 64]
        mov qword[image], rax
        mov rax, qword[rbp - 56]
        mov qword[rx_bytes], rax
        mov qword[global_bytes], r13
        mov rax, qword[rbp - 80]
        mov qword[rw_offset], rax
        and dword[pages], 0
        mov qword[base], r14
        mov rax, qword[rbp - 72]
        mov qword[size], rax
        add r14, r12
        mov qword[entry], r14
        mov qword[offset], r12
        mov dword[code], r15d
        lea rax, [path]
        cmp rbx, rax
        je dbg_LBB3_46
        lea rdi, [path]
        mov rsi, rbx
        mov edx, 4095
        call copy
dbg_LBB3_46:
        call builtins
        lea rdi, [dbg_L_str_8]
        call begin
        lea r14, [path]
        mov rdi, r14
        call append
        lea rdi, [line]
        call log_line
        cmp qword[base], 0
        je dbg_LBB3_53
        push -1
        pop rax
        xor ebx, ebx
        mov ecx, eax
dbg_LBB3_48:
        movzx edx, byte[rbx + r14]
        cmp edx, 47
        je dbg_LBB3_54
        test edx, edx
        je dbg_LBB3_50
        jmp dbg_LBB3_55
dbg_LBB3_54:
        mov ecx, eax
dbg_LBB3_55:
        cmp dl, 46
        cmove ecx, ebx
        inc rbx
        jmp dbg_LBB3_48
dbg_LBB3_50:
        test ecx, ecx
        cmovns ebx, ecx
        lea r14, [auto_symbols.sidecar]
        lea rsi, [path]
        mov rdi, r14
        mov edx, ebx
        call copy
        add rbx, r14
        xor r13d, r13d
        lea r14, [dbg_L_str_10]
        push 4
        pop r15
        push 1
        pop r12
dbg_LBB3_51:
        cmp r13d, 2
        je dbg_LBB3_53
        test r13d, r13d
        mov rsi, r14
        lea rax, [dbg_L_str_11]
        cmove rsi, rax
        mov rdi, rbx
        mov edx, r15d
        call copy
        lea rdi, [auto_symbols.sidecar]
        mov esi, r12d
        call read_map
        inc r13d
        cmp qword[map], 0
        je dbg_LBB3_51
dbg_LBB3_53:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dbg_LBB3_11:
        lea rdi, [r14 + 8]
        push 4
        pop rsi
        mov qword[rbp - 48], rax
        call little
        mov rdx, qword[rbp - 48]
        cmp rax, r15
        jne dbg_LBB3_21
        mov rsi, qword[rbp - 72]
        sub rsi, rdx
        jbe dbg_LBB3_21
        cmp rdx, r15
        jb dbg_LBB3_21
        cmp r15d, 40
        jb dbg_LBB3_24
        test r12b, 2
        jne dbg_LBB3_18
        lea rdi, [r14 + 24]
        mov r15, rsi
        push 8
        pop rsi
        call little
        test rax, rax
        jne dbg_LBB3_21
        lea rdi, [r14 + 32]
        push 4
        pop rsi
        call little
        mov rsi, r15
        test rax, rax
        jne dbg_LBB3_21
dbg_LBB3_18:
        mov r15, rsi
        lea rdi, [r14 + 36]
        push 4
        pop rsi
        call little
        cmp r12, 8
        jae dbg_LBB3_19
        test rax, rax
        mov rdx, qword[rbp - 48]
        mov rsi, r15
        jne dbg_LBB3_21
        jmp dbg_LBB3_24
dbg_LBB3_19:
        test rax, rax
        mov rdx, qword[rbp - 48]
        je dbg_LBB3_21
        mov rsi, r15
        test ax, 4095
        setne cl
        cmp rax, 134217729
        setae al
        or al, cl
        jne dbg_LBB3_21
dbg_LBB3_24:
        push 1
        pop r15
        test r12b, 4
        jne dbg_LBB3_25
        cmp qword[rbp - 72], 2097152
        ja dbg_LBB3_21
        mov qword[rbp - 64], r14
        mov r14, 4299161600
        cmp rdx, 40
        setb al
        cmp rsi, 184
        setb cl
        or cl, al
        je dbg_LBB3_33
        mov qword[rbp - 56], 0
        xor r13d, r13d
        mov r12, rdx
        jmp dbg_LBB3_44
dbg_LBB3_25:
        lea rdi, [r14 + 40]
        push 4
        pop r13
        mov esi, r13d
        call little
        mov r12, rax
        mov rdi, r14
        add rdi, 44
        mov esi, r13d
        call little
        mov rdx, r12
        mov r12, qword[rbp - 48]
        test dx, 4095
        jne dbg_LBB3_21
        cmp r12, rdx
        jae dbg_LBB3_21
        mov r13, rax
        mov rax, qword[rbp - 72]
        sub rax, rdx
        jb dbg_LBB3_21
        cmp rax, r13
        seta al
        cmp r13, 268435457
        setae cl
        or cl, al
        jne dbg_LBB3_21
        mov qword[rbp - 64], r14
        mov r14, 17179869184
        mov qword[rbp - 56], rdx
        jmp dbg_LBB3_44
dbg_LBB3_33:
        mov rax, qword[rbp - 64]
        lea r15, [rax + rdx]
        add r15, -40
        push 8
        pop rsi
        mov rdi, r15
        call little
        cmp rax, r13
        jne dbg_LBB3_34
        lea rdi, [r15 + 8]
        push 4
        pop rsi
        call little
        cmp rax, 24
        jne dbg_LBB3_34
        lea rdi, [r15 + 12]
        push 4
        pop rsi
        call little
        cmp rax, 40
        jne dbg_LBB3_34
        mov r12, r15
        lea rdi, [r15 + 16]
        push 8
        pop rsi
        call little
        cmp rax, 1
        jne dbg_LBB3_34
        mov rdi, qword[rbp - 64]
        add rdi, qword[rbp - 48]
        push 8
        pop rsi
        call little
        mov rcx, -249587005367564036
        cmp rax, rcx
        jne dbg_LBB3_34
        lea rdi, [r12 + 66]
        push 8
        pop rsi
        call little
        lea rcx, [r14 + 2097152]
        cmp rax, rcx
        jne dbg_LBB3_34
        lea rdi, [r12 + 80]
        push 2
        pop rsi
        call little
        cmp rax, 42227
        jne dbg_LBB3_34
        mov r13, qword[rbp - 48]
        lea rax, [r13 - 40]
        mov qword[rbp - 56], rax
        lea rdi, [r12 + 32]
        push 4
        pop rsi
        call little
        mov r15, rax
        add r15, qword[rbp - 56]
        add r12, 36
        mov rdi, r12
        push 4
        pop rsi
        call little
        add r13, 184
        cmp r15, r13
        setb dl
        mov rcx, qword[rbp - 72]
        sub rcx, r15
        setb sil
        or sil, dl
        jne dbg_LBB3_34
        mov rdi, r15
        cmp rcx, rax
        setne cl
        cmp rax, 2027521
        setae al
        test r15, r15
        sete dl
        or dl, al
        or dl, cl
        je dbg_LBB3_43
dbg_LBB3_34:
        mov qword[rbp - 56], 0
        xor r13d, r13d
        mov r12, qword[rbp - 48]
        push 1
        pop r15
        jmp dbg_LBB3_44
dbg_LBB3_43:
        mov eax, 2097152
        mov qword[rbp - 80], rax
        mov r13d, 2027520
        mov r12, qword[rbp - 48]
        push 1
        pop r15
        mov qword[rbp - 56], rdi
        jmp dbg_LBB3_44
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
read_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, esi
        lea rsi, [rbp - 80]
        call read_owned
        test rax, rax
        je dbg_LBB11_8
        mov r13, rax
        mov r15, qword[rbp - 80]
        add r15, rax
        xor r14d, r14d
        mov r12d, 9217
        mov rbx, rax
dbg_LBB11_2:
        cmp rbx, r15
        jae dbg_LBB11_12
        mov rdi, rbx
        call spaces
        cmp byte[rax], 48
        jne dbg_LBB11_5
        xor ecx, ecx
        cmp byte[rax + 1], 120
        sete cl
        add r14, rcx
        jmp dbg_LBB11_5
dbg_LBB11_7:
        inc rbx
dbg_LBB11_5:
        movzx eax, byte[rbx]
        cmp eax, 13
        ja dbg_LBB11_7
        bt r12d, eax
        jae dbg_LBB11_7
        cmp rbx, r15
        setae cl
        test al, al
        setne al
        inc rbx
        or al, cl
        jne dbg_LBB11_2
        mov rdi, r13
        call release
        lea rdi, [dbg_L_str_13]
        jmp dbg_LBB11_63
dbg_LBB11_8:
        test ebx, ebx
        je dbg_LBB11_9
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dbg_LBB11_12:
        lea rbx, [r14 + 69]
        shl rbx, 4
        lea rdx, [rbx + 4*r14]
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        jle dbg_LBB11_13
        mov qword[rbp - 72], rbx
        push 4
        pop rax
        mov qword[rbp - 56], rax
        push 1
        pop rax
        mov rbx, r13
        mov r13d, eax
        mov qword[rbp - 64], rbx
dbg_LBB11_15:
        mov r14b, byte[rbx]
        mov r12, qword[rbp - 56]
        movsxd r15, r12d
        test r14b, r14b
        je dbg_LBB11_16
        mov rdi, rbx
        call spaces
        mov r12, rax
dbg_LBB11_19:
        inc rbx
        test r14b, r14b
        je dbg_LBB11_24
        movzx eax, r14b
        cmp eax, 10
        je dbg_LBB11_23
        cmp eax, 13
        je dbg_LBB11_23
        mov r14b, byte[rbx]
        jmp dbg_LBB11_19
dbg_LBB11_23:
        mov byte[rbx - 1], 0
        jmp dbg_LBB11_25
dbg_LBB11_24:
        dec rbx
dbg_LBB11_25:
        mov al, byte[r12]
        cmp al, 46
        jne dbg_LBB11_33
        mov rax, r12
        inc rax
        mov cl, 46
        mov rdx, 4294967809
dbg_LBB11_27:
        cmp cl, 32
        ja dbg_LBB11_29
        movzx ecx, cl
        bt rdx, rcx
        jb dbg_LBB11_30
dbg_LBB11_29:
        mov cl, byte[rax]
        inc rax
        jmp dbg_LBB11_27
dbg_LBB11_33:
        test r13d, r13d
        mov r13d, 0
        je dbg_LBB11_15
        push 1
        pop r13
        cmp al, 48
        jne dbg_LBB11_15
        cmp byte[r12 + 1], 120
        jne dbg_LBB11_15
        add r12, 2
        push -17
        pop rax
        xor r14d, r14d
dbg_LBB11_37:
        movsx ecx, byte[r12]
        test ecx, ecx
        je dbg_LBB11_43
        lea edx, [rcx - 48]
        cmp dl, 9
        ja dbg_LBB11_40
        add ecx, -48
        jmp dbg_LBB11_42
dbg_LBB11_40:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja dbg_LBB11_43
        add edx, -87
        mov ecx, edx
dbg_LBB11_42:
        shl r14, 4
        mov ecx, ecx
        or r14, rcx
        inc r12
        inc eax
        jmp dbg_LBB11_37
dbg_LBB11_30:
        mov byte[rax - 1], 0
        mov rdi, r12
        lea rsi, [dbg_L_str_15]
        call equal
        push 1
        pop r13
        test eax, eax
        jne dbg_LBB11_15
        mov rdi, r12
        lea rsi, [dbg_L_str_16]
        call equal
        test eax, eax
        jne dbg_LBB11_15
        mov rdi, r12
        lea rsi, [dbg_L_str_17]
        call equal
        mov r13d, eax
        jmp dbg_LBB11_15
dbg_LBB11_43:
        push 1
        pop r13
        cmp eax, -16
        jb dbg_LBB11_15
        cmp cl, 32
        je dbg_LBB11_46
        movzx eax, cl
        cmp eax, 9
        jne dbg_LBB11_15
dbg_LBB11_46:
        mov rdi, r12
        call spaces
        mov rcx, rax
        mov rsi, 4294967809
dbg_LBB11_47:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja dbg_LBB11_49
        bt rsi, rdx
        jb dbg_LBB11_50
dbg_LBB11_49:
        inc rcx
        jmp dbg_LBB11_47
dbg_LBB11_50:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r13
        je dbg_LBB11_15
        lea ecx, [r15 + 1]
        mov qword[rbp - 56], rcx
        shl r15, 4
        mov rcx, qword[rbp - 48]
        mov qword[rcx + r15], rax
        mov qword[rcx + r15 + 8], r14
        jmp dbg_LBB11_15
dbg_LBB11_16:
        cmp r12d, 4
        jne dbg_LBB11_52
        mov rdi, qword[rbp - 48]
        call release
        mov rdi, qword[rbp - 64]
        call release
        lea rdi, [dbg_L_str_18]
        jmp dbg_LBB11_63
dbg_LBB11_9:
        lea rdi, [dbg_L_str_12]
        jmp dbg_LBB11_63
dbg_LBB11_13:
        mov rdi, r13
        call release
        lea rdi, [dbg_L_str_14]
        jmp dbg_LBB11_63
dbg_LBB11_52:
        call builtins
        xor eax, eax
        lea rcx, [basic]
        mov rdx, qword[rbp - 64]
        mov r13, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
dbg_LBB11_53:
        cmp rax, 64
        je dbg_LBB11_54
        movups xmm0, dqword[rax + rcx]
        movups dqword[r13 + rax], xmm0
        add rax, 16
        jmp dbg_LBB11_53
dbg_LBB11_54:
        mov qword[map], rdx
        mov qword[symbols], r13
        mov dword[map_end], r12d
        shl r15, 4
        and qword[r13 + r15], 0
        add r13, rsi
        mov qword[addresses], r13
        lea ebx, [r12 - 4]
        xor eax, eax
dbg_LBB11_55:
        cmp rbx, rax
        je dbg_LBB11_56
        lea ecx, [rax + 4]
        mov dword[r13 + 4*rax], ecx
        inc rax
        jmp dbg_LBB11_55
dbg_LBB11_56:
        mov r12d, ebx
        shr r12d, 1
dbg_LBB11_57:
        dec r12d
        cmp r12d, -1
        je dbg_LBB11_58
        mov edi, r12d
        mov esi, ebx
        call sift
        jmp dbg_LBB11_57
dbg_LBB11_58:
        mov r15, qword[rbp - 56]
        add r15d, -5
        mov r14, rbx
dbg_LBB11_59:
        cmp r14, 2
        jb dbg_LBB11_62
        mov eax, dword[r13]
        dec r14
        mov ecx, r14d
        mov edx, dword[r13 + 4*rcx]
        mov dword[r13], edx
        mov dword[r13 + 4*rcx], eax
        xor edi, edi
        mov esi, r15d
        call sift
        dec r15d
        jmp dbg_LBB11_59
dbg_LBB11_62:
        lea rdi, [dbg_L_str_19]
        call begin
        movsxd rdi, ebx
        call number
        lea rdi, [line]
dbg_LBB11_63:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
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
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 10
        pop r14
        cmp rdi, 10
        jb dbg_LBB14_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
dbg_LBB14_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        movzx edi, dl
        pop rbx
        pop r14
        pop rbp
        jmp put
sift:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r15d, edi
        mov r13, qword[addresses]
        mov eax, edi
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 44], eax
dbg_LBB15_1:
        lea r12d, [2*r15 + 1]
        mov r14d, r15d
        cmp r12d, ebx
        jae dbg_LBB15_7
        add r15d, r15d
        add r15d, 2
        cmp r15d, ebx
        jae dbg_LBB15_5
        mov eax, r15d
        mov edi, dword[r13 + 4*rax]
        mov eax, r12d
        mov esi, dword[r13 + 4*rax]
        call later
        test eax, eax
        je dbg_LBB15_5
        mov r12d, r15d
dbg_LBB15_5:
        mov r15d, r12d
        mov eax, r12d
        mov r12d, dword[r13 + 4*rax]
        mov edi, r12d
        mov esi, dword[rbp - 44]
        call later
        test eax, eax
        je dbg_LBB15_7
        mov dword[r13 + 4*r14], r12d
        jmp dbg_LBB15_1
dbg_LBB15_7:
        mov eax, dword[rbp - 44]
        mov dword[r13 + 4*r14], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
later:
        push rbp
        mov rbp, rsp
        mov rax, qword[symbols]
        mov ecx, edi
        shl rcx, 4
        mov rcx, qword[rax + rcx + 8]
        mov edx, esi
        shl rdx, 4
        cmp rcx, qword[rax + rdx + 8]
        seta al
        sete cl
        cmp edi, esi
        setb dl
        and dl, cl
        or dl, al
        movzx eax, dl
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
        lea r15, [dbg_L_str_28]
dbg_LBB17_1:
        cmp r14, -4
        je dbg_LBB17_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp dbg_LBB17_1
dbg_LBB17_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
view_end:
        push rbp
        mov rbp, rsp
        mov rax, qword[rw_offset]
        cmp qword[offset], rax
        jae dbg_LBB18_1
        mov rax, qword[size]
        jmp dbg_LBB18_3
dbg_LBB18_1:
        add rax, qword[global_bytes]
dbg_LBB18_3:
        pop rbp
        ret
near_symbol:
        mov rdx, qword[addresses]
        xor eax, eax
        test rdx, rdx
        je dbg_LBB19_11
        push rbp
        mov rbp, rsp
        mov esi, dword[map_end]
        add esi, -4
        mov rcx, qword[symbols]
dbg_LBB19_2:
        mov r8d, esi
        sub r8d, eax
        jbe dbg_LBB19_6
        shr r8d, 1
        lea r9d, [r8 + rax]
        mov r10d, dword[rdx + 4*r9]
        shl r10, 4
        cmp qword[rcx + r10 + 8], rdi
        ja dbg_LBB19_4
        add eax, r8d
        inc eax
        jmp dbg_LBB19_2
dbg_LBB19_4:
        mov esi, r9d
        jmp dbg_LBB19_2
dbg_LBB19_6:
        test eax, eax
        je dbg_LBB19_7
        dec eax
        mov eax, dword[rdx + 4*rax]
        shl rax, 4
        mov rdx, qword[rcx + rax + 8]
        mov rsi, qword[base]
        sub rdx, rsi
        jae dbg_LBB19_9
dbg_LBB19_7:
        xor eax, eax
        jmp dbg_LBB19_10
dbg_LBB19_9:
        add rcx, rax
        sub rdi, rsi
        mov rsi, qword[rw_offset]
        xor eax, eax
        cmp rdx, rsi
        cmovae rax, rcx
        cmp rdi, rsi
        cmovb rax, rcx
dbg_LBB19_10:
        pop rbp
dbg_LBB19_11:
        ret
reg_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        cmp edi, 7
        ja dbg_LBB20_2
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
        jmp dbg_LBB20_4
dbg_LBB20_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je dbg_LBB20_3
        pop rbx
        pop r14
        pop rbp
        ret
dbg_LBB20_3:
        mov al, 100
dbg_LBB20_4:
        movsx edi, al
        pop rbx
        pop r14
        pop rbp
        jmp put
operand_address:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 16
        pop rsi
        call hex
        mov rdi, rbx
        call near_symbol
        test rax, rax
        je dbg_LBB21_4
        mov r14, rax
        cmp qword[rax + 8], rbx
        jne dbg_LBB21_4
        lea rdi, [dbg_L_str_71]
        call append
        mov rdi, qword[r14]
        call append
        push 62
        pop rdi
        call put
        cmp dword[pos], 44
        jl dbg_LBB21_4
        lea rdi, [line+39]
        lea rsi, [dbg_L_str_72]
        push 4
        pop rdx
        call copy
        mov dword[pos], 43
dbg_LBB21_4:
        pop rbx
        pop r14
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
        je dbg_LBB22_2
        cmp ebx, 2
        lea rax, [dbg_L_str_97]
        lea rdi, [dbg_L_str_98]
        cmove rdi, rax
        call log_line
dbg_LBB22_2:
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
        db 46,109,97,112,0
dbg_L_str_11:
        db 46,100,98,103,0
dbg_L_str_12:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,54,52,32,77,105,66,41,46,0
dbg_L_str_13:
        db 73,110,118,97,108,105,100,32,109,97,112,32,102,105,108,101,46,0
dbg_L_str_14:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,32,102,111,114,32,115,121,109,98,111,108,115,46,0
dbg_L_str_15:
        db 46,116,101,120,116,0
dbg_L_str_16:
        db 46,100,97,116,97,0
dbg_L_str_17:
        db 46,98,115,115,0
dbg_L_str_18:
        db 78,111,32,115,121,109,98,111,108,115,32,102,111,117,110,100,46,0
dbg_L_str_19:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
dbg_L_str_20:
        db 67,79,68,69,32,32,32,0
dbg_L_str_21:
        db 68,65,84,65,32,32,32,0
dbg_L_str_22:
        db 66,65,83,69,32,0
dbg_L_str_23:
        db 32,32,32,32,69,78,84,82,89,32,0
dbg_L_str_24:
        db 32,32,32,32,83,73,90,69,32,0
dbg_L_str_25:
        db 85,115,101,32,108,111,97,100,32,60,112,97,116,104,62,32,116,111,32,105,110,115,112,101,99,116,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,111,114,32,114,97,119,32,102,105,108,101,46,0
dbg_L_str_26:
        db 1 dup 0
dbg_L_str_27:
        db 62,0
dbg_L_str_28:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
dbg_L_str_29:
        db 43,48,120,0
dbg_L_str_30:
        db 46,46,46,0
dbg_L_str_31:
        db 115,121,115,99,97,108,108,0
dbg_L_str_32:
        db 114,101,116,0
dbg_L_str_33:
        db 110,111,112,0
dbg_L_str_34:
        db 99,108,100,0
dbg_L_str_35:
        db 108,101,97,118,101,0
dbg_L_str_36:
        db 112,117,115,104,32,0
dbg_L_str_37:
        db 112,111,112,32,0
dbg_L_str_38:
        db 109,111,118,32,0
dbg_L_str_39:
        db 44,32,0
dbg_L_str_40:
        db 99,97,108,108,32,0
dbg_L_str_41:
        db 106,109,112,32,0
        align 4
instruction.branch.rel:
        dd dbg_L_str_42-instruction.branch.rel
        dd dbg_L_str_43-instruction.branch.rel
        dd dbg_L_str_44-instruction.branch.rel
        dd dbg_L_str_45-instruction.branch.rel
        dd dbg_L_str_46-instruction.branch.rel
        dd dbg_L_str_47-instruction.branch.rel
        dd dbg_L_str_48-instruction.branch.rel
        dd dbg_L_str_49-instruction.branch.rel
        dd dbg_L_str_50-instruction.branch.rel
        dd dbg_L_str_51-instruction.branch.rel
        dd dbg_L_str_52-instruction.branch.rel
        dd dbg_L_str_53-instruction.branch.rel
        dd dbg_L_str_54-instruction.branch.rel
        dd dbg_L_str_55-instruction.branch.rel
        dd dbg_L_str_56-instruction.branch.rel
        dd dbg_L_str_57-instruction.branch.rel
dbg_L_str_42:
        db 106,111,0
dbg_L_str_43:
        db 106,110,111,0
dbg_L_str_44:
        db 106,98,0
dbg_L_str_45:
        db 106,97,101,0
dbg_L_str_46:
        db 106,101,0
dbg_L_str_47:
        db 106,110,101,0
dbg_L_str_48:
        db 106,98,101,0
dbg_L_str_49:
        db 106,97,0
dbg_L_str_50:
        db 106,115,0
dbg_L_str_51:
        db 106,110,115,0
dbg_L_str_52:
        db 106,112,0
dbg_L_str_53:
        db 106,110,112,0
dbg_L_str_54:
        db 106,108,0
dbg_L_str_55:
        db 106,103,101,0
dbg_L_str_56:
        db 106,108,101,0
dbg_L_str_57:
        db 106,103,0
dbg_L_str_58:
        db 106,109,112,0
dbg_L_str_59:
        db 108,101,97,32,0
dbg_L_str_60:
        db 44,32,91,0
dbg_L_str_61:
        db 116,101,115,116,32,0
dbg_L_str_62:
        db 97,100,100,32,0
dbg_L_str_63:
        db 115,117,98,32,0
dbg_L_str_64:
        db 99,109,112,32,0
dbg_L_str_65:
        db 120,111,114,32,0
        align 4
instruction.alu.rel:
        dd dbg_L_str_62-instruction.alu.rel
        dd dbg_L_str_66-instruction.alu.rel
        dd dbg_L_str_67-instruction.alu.rel
        dd dbg_L_str_68-instruction.alu.rel
        dd dbg_L_str_69-instruction.alu.rel
        dd dbg_L_str_63-instruction.alu.rel
        dd dbg_L_str_65-instruction.alu.rel
        dd dbg_L_str_64-instruction.alu.rel
dbg_L_str_66:
        db 111,114,32,0
dbg_L_str_67:
        db 97,100,99,32,0
dbg_L_str_68:
        db 115,98,98,32,0
dbg_L_str_69:
        db 97,110,100,32,0
dbg_L_str_70:
        db 100,98,32,0
        align 16
reg_name.names:
        db 97,120,99,120,100,120,98,120,115,112,98,112,115,105,100,105,0
dbg_L_str_71:
        db 32,60,0
dbg_L_str_72:
        db 46,46,46,62,0
dbg_L_str_73:
        db 62,32,0
dbg_L_str_74:
        db 67,97,110,110,111,116,32,101,120,116,101,110,100,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,46,0
dbg_L_str_75:
        db 113,117,105,116,0
dbg_L_str_76:
        db 101,120,105,116,0
dbg_L_str_77:
        db 104,0
dbg_L_str_78:
        db 104,101,108,112,0
dbg_L_str_79:
        db 108,111,97,100,32,60,102,105,108,101,62,32,32,32,32,114,101,108,111,97,100,32,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,46,100,98,103,32,111,114,32,46,109,97,112,62,32,32,32,32,112,115,32,32,32,32,113,117,105,116,0
dbg_L_str_80:
        db 78,97,116,105,118,101,32,105,109,97,103,101,115,32,97,117,116,111,109,97,116,105,99,97,108,108,121,32,108,111,97,100,32,46,100,98,103,32,111,114,32,46,109,97,112,32,108,97,98,101,108,115,46,32,84,104,101,32,104,101,97,100,101,114,32,115,104,111,119,115,32,110,97,109,101,43,111,102,102,115,101,116,46,0
dbg_L_str_81:
        db 100,32,91,97,100,100,114,101,115,115,93,32,32,32,32,104,101,120,32,100,117,109,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,32,98,97,115,105,99,32,120,56,54,45,54,52,32,108,105,115,116,105,110,103,0
dbg_L_str_82:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,104,101,120,32,99,111,110,115,116,97,110,116,115,44,32,115,121,109,98,111,108,115,44,32,98,97,115,101,44,32,101,110,116,114,121,44,32,115,105,122,101,44,32,36,44,32,43,32,45,32,42,32,47,32,40,32,41,0
dbg_L_str_83:
        db 80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,32,32,32,32,32,32,85,112,47,68,111,119,110,32,32,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,32,32,32,32,32,32,69,115,99,32,32,32,99,108,101,97,114,32,47,32,113,117,105,116,0
dbg_L_str_84:
        db 79,102,102,108,105,110,101,32,105,109,97,103,101,115,32,111,110,108,121,46,32,76,105,118,101,32,114,101,103,105,115,116,101,114,115,44,32,101,120,101,99,117,116,105,111,110,32,99,111,110,116,114,111,108,32,97,110,100,32,98,114,101,97,107,112,111,105,110,116,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_85:
        db 63,0
dbg_L_str_86:
        db 61,32,0
dbg_L_str_87:
        db 104,32,32,32,32,0
dbg_L_str_88:
        db 108,111,97,100,0
dbg_L_str_89:
        db 114,101,108,111,97,100,0
dbg_L_str_90:
        db 108,111,97,100,45,115,121,109,98,111,108,115,0
dbg_L_str_91:
        db 112,115,0
dbg_L_str_92:
        db 100,0
dbg_L_str_93:
        db 117,0
dbg_L_str_94:
        db 78,111,32,105,109,97,103,101,32,108,111,97,100,101,100,46,0
dbg_L_str_95:
        db 65,100,100,114,101,115,115,32,111,117,116,115,105,100,101,32,105,109,97,103,101,46,0
dbg_L_str_96:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,116,104,101,32,97,118,97,105,108,97,98,108,101,32,111,102,102,108,105,110,101,32,99,111,109,109,97,110,100,115,46,0
dbg_L_str_97:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,46,0
dbg_L_str_98:
        db 69,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,101,114,114,111,114,32,111,114,32,117,110,107,110,111,119,110,32,115,121,109,98,111,108,46,0
dbg_L_str_99:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
dbg_L_str_100:
        db 80,73,68,32,0
dbg_L_str_101:
        db 32,32,32,116,104,114,101,97,100,115,32,0
dbg_L_str_102:
        db 32,32,32,0
virtual at mtdbg_bss
        align 8
map:
        rb 8
        align 8
symbols:
        rb 8
        align 8
addresses:
        rb 8
        align 16
basic:
        rb 1104
        align 4
map_end:
        rb 4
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
        align 8
rw_offset:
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
        align 16
auto_symbols.sidecar:
        rb 4100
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
