; Generated native x86-64 assembly.
koldbg_main:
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
        lea rdi, [kdbg_L_str]
        call log_line
        lea rdi, [kdbg_L_str_1]
        call log_line
        test rbx, rbx
        je kdbg_LBB0_3
        cmp byte[rbx], 0
        je kdbg_LBB0_3
        mov rdi, rbx
        call load_program
kdbg_LBB0_3:
        push 1
        pop rdx
        push 8
        pop r13
kdbg_LBB0_4:
        test edx, edx
        je kdbg_LBB0_137
        xor eax, eax
        lea rdx, [pixels]
kdbg_LBB0_6:
        cmp rax, 1425408
        je kdbg_LBB0_8
        mov dword[rax + rdx], 1910575
        add rax, 4
        jmp kdbg_LBB0_6
kdbg_LBB0_8:
        xor eax, eax
        mov r14b, 6
        push 4
        pop r15
kdbg_LBB0_9:
        cmp rax, 760
        je kdbg_LBB0_11
        mov ecx, 65535
        mov dword[rdx + 4*rax + 1320976], ecx
        mov dword[rdx + 4*rax + 850960], ecx
        mov dword[rdx + 4*rax + 399376], ecx
        mov dword[rdx + 4*rax + 73744], ecx
        inc rax
        jmp kdbg_LBB0_9
kdbg_LBB0_11:
        mov eax, dword[state]
        lea rcx, [kdbg_L_str_72]
        cmp eax, 1
        je kdbg_LBB0_17
        cmp eax, 2
        je kdbg_LBB0_15
        cmp eax, 4
        jne kdbg_LBB0_16
        lea rcx, [kdbg_L_str_74]
        jmp kdbg_LBB0_17
kdbg_LBB0_15:
        lea rcx, [kdbg_L_str_73]
        jmp kdbg_LBB0_17
kdbg_LBB0_16:
        cmp eax, 3
        lea rcx, [kdbg_L_str_76]
        lea rax, [kdbg_L_str_75]
        cmove rcx, rax
kdbg_LBB0_17:
        mov edi, r13d
        mov esi, r15d
        mov edx, 16776960
        call draw_text
        mov rbx, qword[child]
        test rbx, rbx
        je kdbg_LBB0_19
        lea rdi, [kdbg_L_str_77]
        call begin
        mov rdi, rbx
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_78]
        call append
        lea rdi, [executable]
        call append
        mov edi, 192
        mov esi, r15d
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
kdbg_LBB0_19:
        mov r15b, 29
        xor r12d, r12d
        xor r13d, r13d
kdbg_LBB0_20:
        movzx eax, r13b
        div r14b
        cmp r13, 18
        je kdbg_LBB0_26
        movzx eax, al
        imul eax, eax, 96
        mov ecx, r15d
        sub cl, al
        movzx eax, r13b
        div r14b
        movzx ebx, al
        shl ebx, 8
        lea edi, [rbx + 8]
        movzx r14d, cl
        lea rax, [names]
        mov rcx, qword[r12 + rax]
        mov esi, r14d
        mov edx, 65535
        call draw_text
        lea rdi, [kdbg_L_str_2]
        call begin
        cmp byte[valid], 0
        je kdbg_LBB0_24
        lea rax, [regs]
        mov rdi, qword[r12 + rax]
        push 16
        pop rsi
        call hex
        mov edx, 12632256
        cmp byte[changed], 1
        jne kdbg_LBB0_25
        lea rax, [regs]
        mov rax, qword[r12 + rax]
        lea rcx, [last]
        cmp rax, qword[r12 + rcx]
        mov edx, 16776960
        mov eax, 12632256
        cmove edx, eax
        jmp kdbg_LBB0_25
kdbg_LBB0_24:
        lea rdi, [kdbg_L_str_79]
        call append
        mov edx, 12632256
kdbg_LBB0_25:
        or ebx, 72
        mov edi, ebx
        mov esi, r14d
        lea rcx, [line]
        call draw_text
        inc r13
        add r12, 8
        add r15b, 16
        mov r14b, 6
        jmp kdbg_LBB0_20
kdbg_LBB0_26:
        cmp dword[code], 0
        lea rax, [kdbg_L_str_80]
        lea rcx, [kdbg_L_str_81]
        cmove rax, rcx
        lea rcx, [kdbg_L_str_82]
        lea rdx, [kdbg_L_str_83]
        cmove rcx, rdx
        cmp qword[live_bytes], 0
        cmovne rcx, rax
        push 8
        pop r14
        mov edi, r14d
        mov esi, 135
        mov edx, 65280
        call draw_text
        mov rbx, qword[size]
        test rbx, rbx
        je kdbg_LBB0_28
        lea rdi, [kdbg_L_str_84]
        call begin
        mov rdi, qword[entry]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_85]
        call append
        mov rdi, rbx
        mov esi, r14d
        call hex
        mov edi, 208
        mov esi, 135
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
kdbg_LBB0_28:
        mov r14, qword[offset]
        mov qword[following], r14
        mov rcx, qword[live_bytes]
        test rcx, rcx
        push 2
        pop r13
        mov eax, 134217728
        jne kdbg_LBB0_33
        cmp r14, rax
        jae kdbg_LBB0_31
        mov rcx, qword[size]
        jmp kdbg_LBB0_32
kdbg_LBB0_31:
        mov rcx, qword[global_bytes]
        add rcx, rax
kdbg_LBB0_32:
        sub rcx, r14
kdbg_LBB0_33:
        xor ebx, ebx
kdbg_LBB0_34:
        cmp ebx, 6
        ja kdbg_LBB0_128
        test rcx, rcx
        je kdbg_LBB0_128
        cmp qword[live_bytes], 0
        mov qword[rbp - 48], rcx
        je kdbg_LBB0_38
        mov r12, r14
        sub r12, qword[offset]
        lea rax, [memory]
        add r12, rax
        jmp kdbg_LBB0_40
kdbg_LBB0_38:
        mov rax, qword[size]
        cmp r14, rax
        jae kdbg_LBB0_60
        mov r12, qword[image]
        add r12, r14
kdbg_LBB0_40:
        mov dword[rbp - 56], ebx
        shl ebx, 4
        add ebx, 157
        lea rdi, [kdbg_L_str_2]
        call begin
        add r14, qword[base]
        mov rdi, r14
        push 16
        pop rsi
        call hex
        cmp qword[regs], r14
        mov edx, 65535
        mov eax, 16776960
        cmove edx, eax
        cmp byte[valid], 0
        mov eax, 65535
        cmove edx, eax
        push 8
        pop rdi
        mov esi, ebx
        lea rcx, [line]
        call draw_text
        cmp qword[live_bytes], 0
        setne al
        mov r15d, dword[code]
        test r15d, r15d
        setne cl
        and cl, al
        cmp cl, 1
        jne kdbg_LBB0_43
        mov rdi, qword[following]
        add rdi, qword[base]
        call breakpoint
        push 1
        pop r15
        test eax, eax
        js kdbg_LBB0_43
        mov edi, 136
        mov esi, ebx
        mov edx, 16776960
        lea rcx, [kdbg_L_str_86]
        call draw_text
        mov r15d, dword[code]
kdbg_LBB0_43:
        lea rdi, [kdbg_L_str_2]
        call begin
        mov rax, qword[rbp - 48]
        cmp rax, 16
        push 16
        pop r14
        cmovb r14, rax
        test r15d, r15d
        mov dword[rbp - 72], ebx
        je kdbg_LBB0_51
        xor r15d, r15d
        mov edx, 0
        cmp rax, 2
        jb kdbg_LBB0_46
        movzx edx, byte[r12]
        mov eax, edx
        and eax, -16
        xor r15d, r15d
        cmp eax, 64
        sete r15b
        mov eax, 0
        cmovne edx, eax
kdbg_LBB0_46:
        mov r13, qword[following]
        add r13, qword[base]
        mov r14d, r15d
        mov cl, byte[r12 + r14]
        inc r14
        movzx eax, cl
        mov r8d, edx
        and r8d, 8
        lea r9d, [8*rdx]
        and r9d, 8
        test edx, edx
        jne kdbg_LBB0_57
        cmp cl, 15
        jne kdbg_LBB0_57
        cmp qword[rbp - 48], r14
        jbe kdbg_LBB0_82
        cmp byte[r12 + r14], 5
        jne kdbg_LBB0_82
        lea rdi, [kdbg_L_str_89]
        call append
        push 2
        pop r13
        mov r15d, r13d
        jmp kdbg_LBB0_120
kdbg_LBB0_51:
        xor r15d, r15d
kdbg_LBB0_52:
        cmp r14, r15
        je kdbg_LBB0_56
        movzx eax, byte[r12 + r15]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb kdbg_LBB0_55
        push 46
        pop rax
kdbg_LBB0_55:
        movsx edi, al
        call put
        inc r15
        jmp kdbg_LBB0_52
kdbg_LBB0_56:
        mov edi, 544
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        mov ebx, r14d
        jmp kdbg_LBB0_121
kdbg_LBB0_57:
        test edx, edx
        jne kdbg_LBB0_66
        cmp cl, -61
        jne kdbg_LBB0_66
        lea rdi, [kdbg_L_str_90]
        jmp kdbg_LBB0_75
kdbg_LBB0_60:
        lea rcx, [r14 - 134217728]
        mov rdx, qword[rx_bytes]
        sub rax, rdx
        add rdx, qword[image]
        add rdx, r14
        add rdx, -134217728
        xor esi, esi
        lea r12, [image_row.row]
kdbg_LBB0_61:
        cmp rsi, 16
        je kdbg_LBB0_40
        lea rdi, [rcx + rsi]
        cmp rdi, rax
        jae kdbg_LBB0_64
        mov dil, byte[rdx + rsi]
        jmp kdbg_LBB0_65
kdbg_LBB0_64:
        xor edi, edi
kdbg_LBB0_65:
        mov byte[rsi + r12], dil
        inc rsi
        jmp kdbg_LBB0_61
kdbg_LBB0_66:
        test edx, edx
        jne kdbg_LBB0_69
        cmp al, -112
        jne kdbg_LBB0_69
        lea rdi, [kdbg_L_str_91]
        jmp kdbg_LBB0_75
kdbg_LBB0_69:
        test edx, edx
        jne kdbg_LBB0_72
        cmp cl, -4
        jne kdbg_LBB0_72
        lea rdi, [kdbg_L_str_92]
        jmp kdbg_LBB0_75
kdbg_LBB0_72:
        test edx, edx
        jne kdbg_LBB0_76
        cmp al, -55
        jne kdbg_LBB0_76
        lea rdi, [kdbg_L_str_93]
kdbg_LBB0_75:
        call append
        push 1
        pop rax
        mov r15d, eax
        jmp kdbg_LBB0_88
kdbg_LBB0_76:
        mov r11d, eax
        and r11d, 7
        or r11d, r9d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne kdbg_LBB0_78
        cmp al, 88
        lea rdi, [kdbg_L_str_95]
        lea rax, [kdbg_L_str_94]
        cmovb rdi, rax
        mov r15d, r11d
        call append
        mov edi, r15d
        push 1
        pop rsi
        call reg_name
        mov r15d, r14d
        jmp kdbg_LBB0_88
kdbg_LBB0_78:
        mov esi, eax
        and sil, -8
        mov r10d, r14d
        cmp sil, -72
        jne kdbg_LBB0_80
        xor esi, esi
        test r8d, r8d
        setne sil
        lea edi, [r14 + 4*rsi]
        add edi, 4
        mov qword[rbp - 80], rdi
        cmp qword[rbp - 48], rdi
        jae kdbg_LBB0_125
kdbg_LBB0_80:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne kdbg_LBB0_82
        lea esi, [r15 + 5]
        mov qword[rbp - 80], rsi
        cmp qword[rbp - 48], rsi
        jae kdbg_LBB0_126
kdbg_LBB0_82:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne kdbg_LBB0_89
        cmp qword[rbp - 48], r14
        jbe kdbg_LBB0_89
        lea rdi, [kdbg_L_str_116]
        cmp eax, 235
        je kdbg_LBB0_86
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
kdbg_LBB0_86:
        call append
        push 32
        pop rdi
        call put
        movsx rax, byte[r12 + r14]
        add r13, r14
        lea rdi, [rax + r13]
        inc rdi
        push 16
        pop rsi
        call hex
        or r15d, 2
kdbg_LBB0_87:
kdbg_LBB0_88:
        push 2
        pop r13
kdbg_LBB0_120:
        mov edi, 408
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        mov rbx, r15
        mov r14d, r15d
kdbg_LBB0_121:
        lea rdi, [kdbg_L_str_2]
        call begin
        xor r15d, r15d
kdbg_LBB0_122:
        cmp r14, r15
        je kdbg_LBB0_124
        movzx edi, byte[r12 + r15]
        mov esi, r13d
        call hex
        push 32
        pop rdi
        call put
        inc r15
        jmp kdbg_LBB0_122
kdbg_LBB0_124:
        mov edi, 152
        mov esi, dword[rbp - 72]
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
        mov r14d, ebx
        mov rcx, qword[rbp - 48]
        sub rcx, r14
        add r14, qword[following]
        mov qword[following], r14
        mov ebx, dword[rbp - 56]
        inc ebx
        jmp kdbg_LBB0_34
kdbg_LBB0_89:
        cmp qword[rbp - 48], r14
        jbe kdbg_LBB0_107
        cmp eax, 57
        ja kdbg_LBB0_92
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb kdbg_LBB0_94
kdbg_LBB0_92:
        lea esi, [rax - 133]
        cmp esi, 8
        ja kdbg_LBB0_107
        mov edi, 337
        bt edi, esi
        jae kdbg_LBB0_107
kdbg_LBB0_94:
        lea esi, [r15 + 2]
        mov qword[rbp - 80], rsi
        movzx r10d, byte[r12 + r14]
        mov esi, r10d
        shr esi, 3
        and esi, 7
        and edx, 4
        lea esi, [rsi + 2*rdx]
        mov edx, r10d
        and edx, -57
        cmp edx, 5
        jne kdbg_LBB0_98
        cmp rax, 141
        je kdbg_LBB0_97
        cmp eax, 139
        jne kdbg_LBB0_98
kdbg_LBB0_97:
        or r15d, 6
        cmp qword[rbp - 48], r15
        jae kdbg_LBB0_114
kdbg_LBB0_98:
        cmp r10b, -64
        jb kdbg_LBB0_105
        cmp al, -115
        mov r14, qword[rbp - 80]
        je kdbg_LBB0_106
        cmp eax, 1
        mov dword[rbp - 84], r8d
        mov dword[rbp - 88], esi
        je kdbg_LBB0_117
        cmp eax, 41
        push 2
        pop r13
        je kdbg_LBB0_115
        cmp eax, 57
        je kdbg_LBB0_116
        lea rdi, [kdbg_L_str_119]
        cmp eax, 133
        je kdbg_LBB0_118
        cmp cl, -119
        lea rdi, [kdbg_L_str_123]
        lea rcx, [kdbg_L_str_96]
        cmovae rdi, rcx
        jmp kdbg_LBB0_118
kdbg_LBB0_105:
        mov r14, qword[rbp - 80]
kdbg_LBB0_106:
kdbg_LBB0_107:
        cmp eax, 131
        jne kdbg_LBB0_113
        lea r15d, [r14 + 2]
        cmp qword[rbp - 48], r15
        jb kdbg_LBB0_113
        mov r14d, r14d
        movzx eax, byte[r12 + r14]
        cmp rax, 192
        jb kdbg_LBB0_113
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov dword[rbp - 84], r8d
        mov r13d, r9d
        call append
        movzx eax, byte[r12 + r14]
        and eax, 7
        or r13d, eax
        mov edi, r13d
        mov esi, dword[rbp - 84]
        call reg_name
        lea rdi, [kdbg_L_str_97]
        call append
        movsx r14d, byte[r12 + r14 + 1]
        test r14d, r14d
        push 2
        pop r13
        jns kdbg_LBB0_112
        push 45
        pop rdi
        call put
        neg r14d
kdbg_LBB0_112:
        mov edi, r14d
        mov esi, r13d
        call hex
        jmp kdbg_LBB0_120
kdbg_LBB0_113:
        lea rdi, [kdbg_L_str_128]
        call append
        movzx edi, byte[r12]
        push 2
        pop r13
        mov esi, r13d
        call hex
        push 1
        pop rax
        mov r15d, eax
        jmp kdbg_LBB0_120
kdbg_LBB0_114:
        cmp eax, 141
        mov dword[rbp - 88], esi
        lea rdi, [kdbg_L_str_96]
        lea rax, [kdbg_L_str_117]
        cmove rdi, rax
        mov r14d, r8d
        call append
        mov edi, dword[rbp - 88]
        mov esi, r14d
        call reg_name
        lea rdi, [kdbg_L_str_118]
        call append
        mov r14d, dword[rbp - 80]
        lea rdi, [r12 + r14]
        push 4
        pop rsi
        call little
        cdqe
        add r13, r14
        lea rdi, [rax + r13]
        add rdi, 4
        push 16
        pop rsi
        call hex
        push 93
        pop rdi
        call put
        jmp kdbg_LBB0_87
kdbg_LBB0_115:
        lea rdi, [kdbg_L_str_121]
        jmp kdbg_LBB0_118
kdbg_LBB0_116:
        lea rdi, [kdbg_L_str_122]
        jmp kdbg_LBB0_118
kdbg_LBB0_117:
        lea rdi, [kdbg_L_str_120]
        push 2
        pop r13
kdbg_LBB0_118:
        and r10d, 7
        or r10d, r9d
        cmp eax, 51
        sete byte[rbp - 57]
        cmp eax, 139
        sete r15b
        mov r14d, r10d
        call append
        or r15b, byte[rbp - 57]
        test r15b, r15b
        mov edi, r14d
        mov eax, dword[rbp - 88]
        cmovne edi, eax
        cmove r14d, eax
        mov r15d, dword[rbp - 84]
        mov esi, r15d
        call reg_name
        lea rdi, [kdbg_L_str_97]
        call append
        mov edi, r14d
        mov esi, r15d
        call reg_name
kdbg_LBB0_119:
        mov r15, qword[rbp - 80]
        jmp kdbg_LBB0_120
kdbg_LBB0_125:
        lea r15d, [4*rsi + 4]
        lea rdi, [kdbg_L_str_96]
        mov dword[rbp - 84], r8d
        mov r13, r10
        mov r14d, r11d
        call append
        mov edi, r14d
        mov esi, dword[rbp - 84]
        call reg_name
        lea rdi, [kdbg_L_str_97]
        call append
        add r13, r12
        mov rdi, r13
        mov esi, r15d
        call little
        add r15d, r15d
        mov rdi, rax
        mov esi, r15d
        jmp kdbg_LBB0_127
kdbg_LBB0_126:
        cmp eax, 232
        lea rdi, [kdbg_L_str_99]
        lea rax, [kdbg_L_str_98]
        cmove rdi, rax
        mov r14, r10
        call append
        lea rdi, [r12 + r14]
        push 4
        pop rsi
        call little
        cdqe
        add r13, r14
        lea rdi, [rax + r13]
        add rdi, 4
        push 16
        pop rsi
kdbg_LBB0_127:
        call hex
        push 2
        pop r13
        jmp kdbg_LBB0_119
kdbg_LBB0_128:
        mov r15d, dword[logged]
        mov eax, dword[scrollback]
        sub r15d, eax
        cmp r15d, 10
        push 9
        pop rbx
        cmovge ebx, r15d
        test eax, eax
        je kdbg_LBB0_130
        mov edi, 648
        mov esi, 135
        mov edx, 16776960
        lea rcx, [kdbg_L_str_87]
        call draw_text
kdbg_LBB0_130:
        add ebx, -9
        mov ebx, ebx
        imul r12, rbx, 93
        lea rax, [messages]
        add r12, rax
        mov r14d, 282
        push 8
        pop r13
kdbg_LBB0_131:
        mov rax, rbx
        xor edx, edx
        mov ecx, 320
        div rcx
        cmp ebx, r15d
        jge kdbg_LBB0_133
        imul rcx, rax, -29760
        add rcx, r12
        mov edi, r13d
        mov esi, r14d
        mov edx, 16777215
        call draw_text
        inc rbx
        add r12, 93
        add r14d, 16
        jmp kdbg_LBB0_131
kdbg_LBB0_133:
        mov edi, r13d
        mov esi, 438
        mov edx, 65280
        lea rcx, [kdbg_L_str_88]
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
kdbg_LBB0_134:
        cmp rcx, 8
        je kdbg_LBB0_136
        lea rdx, [rax + 4*rcx]
        mov dword[rsi + rdx], 16776960
        inc rcx
        jmp kdbg_LBB0_134
kdbg_LBB0_136:
        mov edi, 768
        mov esi, 464
        call present
kdbg_LBB0_137:
        cmp qword[child], 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 20
        cmp dword[state], 4
        push 1
        pop rax
        cmove rdx, rax
        mov esi, 2049
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB0_503
        mov rbx, rax
        cmp dword[state], 4
        jne kdbg_LBB0_143
        mov rdx, qword[child]
        push 10
        pop rdi
        push 80
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne kdbg_LBB0_143
        mov dword[state], 1
        call snapshot
        cmp byte[valid], 1
        push 2
        pop r15
        jne kdbg_LBB0_150
        mov rdi, qword[regs]
        call breakpoint
        test eax, eax
        js kdbg_LBB0_148
        mov r14d, eax
        and qword[proceed_left], 0
        lea rdi, [kdbg_L_str_129]
        call begin
        mov edi, r14d
        mov esi, r15d
        call hex
        lea rdi, [kdbg_L_str_130]
        call append
        mov rdi, qword[regs]
        push 16
        pop rsi
        call hex
        lea rdi, [line]
        jmp kdbg_LBB0_151
kdbg_LBB0_143:
        mov rdx, qword[child]
        xor r14d, r14d
        test rdx, rdx
        je kdbg_LBB0_147
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        push 8
        pop r13
        je kdbg_LBB0_154
        and qword[child], 0
        and dword[state], 0
        call forget_regs
        and qword[proceed_left], 0
        lea rdi, [kdbg_L_str_132]
        call log_line
        cmp dword[restarting], 0
        je kdbg_LBB0_153
        and dword[restarting], 0
        call launch
        jmp kdbg_LBB0_153
kdbg_LBB0_147:
        push 8
        pop r13
        jmp kdbg_LBB0_154
kdbg_LBB0_148:
        cmp qword[proceed_left], 0
        je kdbg_LBB0_150
        call proceed
        jmp kdbg_LBB0_152
kdbg_LBB0_150:
        and qword[proceed_left], 0
        lea rdi, [kdbg_L_str_131]
kdbg_LBB0_151:
        call log_line
kdbg_LBB0_152:
        push 8
        pop r13
kdbg_LBB0_153:
        and dword[scrollback], 0
        push 1
        pop rax
        mov r14d, eax
kdbg_LBB0_154:
        mov edx, ebx
        shr edx, 11
        and edx, 1
        or edx, r14d
        test bl, 1
        je kdbg_LBB0_4
        call key_event
        mov r12d, eax
        shr r12d, 8
        movzx r14d, r12b
        mov ecx, r12d
        and ecx, 127
        cmp ecx, 54
        je kdbg_LBB0_157
        cmp ecx, 42
        jne kdbg_LBB0_161
kdbg_LBB0_157:
        xor eax, eax
        cmp ecx, 42
        setne al
        inc eax
        cmp r14d, 128
        jae kdbg_LBB0_159
        or eax, dword[shifts]
        jmp kdbg_LBB0_160
kdbg_LBB0_159:
        not eax
        and eax, dword[shifts]
kdbg_LBB0_160:
        mov dword[shifts], eax
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_161:
        mov ebx, eax
        cmp dword[shifts], 0
        je kdbg_LBB0_165
        cmp r12b, 81
        je kdbg_LBB0_164
        movzx eax, r12b
        cmp eax, 73
        jne kdbg_LBB0_165
kdbg_LBB0_164:
        mov eax, dword[logged]
        mov ecx, 320
        cmp eax, ecx
        cmovge eax, ecx
        add eax, -9
        cmp r14d, 73
        push -9
        pop rcx
        push 9
        pop rdx
        cmove ecx, edx
        add ecx, dword[scrollback]
        cmp ecx, eax
        cmovge ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[scrollback], ecx
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_165:
        test bx, bx
        js kdbg_LBB0_167
        and dword[scrollback], 0
kdbg_LBB0_167:
        mov ecx, r14d
        xor ecx, 28
        mov eax, dword[len]
        or ecx, eax
        sete cl
        mov r15, qword[latest]
        test r15, r15
        setne dl
        and dl, cl
        cmp dl, 1
        jne kdbg_LBB0_172
        lea rsi, [r15 + 16]
        lea r13, [input]
        mov rdi, r13
        push 92
        pop rdx
        call copy
        xor eax, eax
kdbg_LBB0_169:
        cmp byte[rax + r13], 0
        je kdbg_LBB0_171
        inc rax
        mov dword[len], eax
        jmp kdbg_LBB0_169
kdbg_LBB0_171:
        mov dword[caret], eax
        push 8
        pop r13
kdbg_LBB0_172:
        cmp r12b, 66
        je kdbg_LBB0_175
        movzx ecx, r12b
        cmp ecx, 65
        jne kdbg_LBB0_177
        lea rdi, [kdbg_L_str_2]
        push 79
        pop rsi
        jmp kdbg_LBB0_176
kdbg_LBB0_175:
        lea rdi, [kdbg_L_str_2]
        xor esi, esi
kdbg_LBB0_176:
        call step
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_177:
        cmp qword[live_bytes], 0
        je kdbg_LBB0_186
        cmp r12b, 81
        je kdbg_LBB0_180
        cmp ecx, 73
        jne kdbg_LBB0_186
kdbg_LBB0_180:
        mov rdi, qword[base]
        mov r14, qword[offset]
        add r14, rdi
        and ebx, 65280
        cmp ebx, 20736
        jne kdbg_LBB0_192
        add rdi, qword[following]
        mov esi, dword[code]
        call read_live
        push 1
        pop rdx
        test eax, eax
        je kdbg_LBB0_4
        mov eax, dword[pages]
        cmp eax, 64
        lea rdx, [previous]
        jne kdbg_LBB0_206
        push 1
        pop rax
kdbg_LBB0_184:
        cmp rax, 64
        je kdbg_LBB0_205
        mov rcx, qword[rdx + 8*rax]
        mov qword[rdx + 8*rax - 8], rcx
        inc rax
        jmp kdbg_LBB0_184
kdbg_LBB0_186:
        push 1
        pop rdx
        test bx, bx
        js kdbg_LBB0_4
        cmp r14d, 28
        je kdbg_LBB0_195
        cmp r14d, 1
        jne kdbg_LBB0_196
        test eax, eax
        jne kdbg_LBB0_191
        cmp qword[browsing], 0
        je kdbg_LBB0_503
kdbg_LBB0_191:
        and qword[browsing], 0
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp kdbg_LBB0_4
kdbg_LBB0_192:
        movsxd rax, dword[pages]
        test rax, rax
        je kdbg_LBB0_203
        lea rcx, [previous]
        mov rdi, qword[rcx + 8*rax - 8]
        mov esi, dword[code]
        call read_live
        push 1
        pop rdx
        test eax, eax
        je kdbg_LBB0_4
        dec dword[pages]
        jmp kdbg_LBB0_4
kdbg_LBB0_195:
        test eax, eax
        je kdbg_LBB0_4
        jmp kdbg_LBB0_253
kdbg_LBB0_196:
        cmp r14d, 72
        lea rdi, [previous]
        je kdbg_LBB0_200
        cmp r14d, 73
        je kdbg_LBB0_207
        cmp r14d, 81
        je kdbg_LBB0_209
        cmp r14d, 80
        jne kdbg_LBB0_225
kdbg_LBB0_200:
        mov rax, qword[browsing]
        test rax, rax
        je kdbg_LBB0_211
        cmp r14d, 72
        jne kdbg_LBB0_213
        mov r15, qword[rax]
        test r15, r15
        je kdbg_LBB0_4
        jmp kdbg_LBB0_214
kdbg_LBB0_203:
        cmp dword[code], 0
        sete al
        cmp r14, 112
        setae cl
        and cl, al
        push 1
        pop rdx
        cmp cl, 1
        jne kdbg_LBB0_4
        add r14, -112
        mov rdi, r14
        xor esi, esi
        call read_live
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_205:
        push 63
        pop rax
kdbg_LBB0_206:
        lea ecx, [rax + 1]
        mov dword[pages], ecx
        cdqe
        mov qword[rdx + 8*rax], r14
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_207:
        movsxd rax, dword[pages]
        test rax, rax
        je kdbg_LBB0_230
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        mov rax, qword[rdi + 8*rax - 8]
        mov qword[offset], rax
        jmp kdbg_LBB0_4
kdbg_LBB0_209:
        mov rcx, qword[offset]
        mov edx, 134217728
        cmp rcx, rdx
        jae kdbg_LBB0_219
        mov rsi, qword[size]
        jmp kdbg_LBB0_220
kdbg_LBB0_211:
        cmp r14d, 72
        sete al
        test r15, r15
        setne cl
        and cl, al
        cmp cl, 1
        jne kdbg_LBB0_4
        lea rdi, [draft]
        lea rsi, [input]
        push 92
        pop rdx
        call copy
        mov eax, dword[caret]
        mov dword[draft_caret], eax
        jmp kdbg_LBB0_214
kdbg_LBB0_213:
        mov r15, qword[rax + 8]
kdbg_LBB0_214:
        mov qword[browsing], r15
        lea rsi, [r15 + 16]
        test r15, r15
        lea rax, [draft]
        cmove rsi, rax
        lea rbx, [input]
        mov rdi, rbx
        push 92
        pop rdx
        call copy
        xor eax, eax
kdbg_LBB0_215:
        cmp byte[rax + rbx], 0
        lea rax, [rax + 1]
        jne kdbg_LBB0_215
        dec eax
        mov dword[len], eax
        test r15, r15
        jne kdbg_LBB0_218
        mov eax, dword[draft_caret]
kdbg_LBB0_218:
        mov dword[caret], eax
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_219:
        mov rsi, qword[global_bytes]
        add rsi, rdx
kdbg_LBB0_220:
        mov rdx, qword[following]
        cmp rdx, rsi
        jae kdbg_LBB0_225
        mov eax, dword[pages]
        cmp eax, 64
        jne kdbg_LBB0_236
        push 1
        pop rax
kdbg_LBB0_223:
        cmp rax, 64
        je kdbg_LBB0_235
        mov rsi, qword[rdi + 8*rax]
        mov qword[rdi + 8*rax - 8], rsi
        inc rax
        jmp kdbg_LBB0_223
kdbg_LBB0_225:
        cmp r14d, 75
        sete dl
        mov ecx, dword[caret]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne kdbg_LBB0_227
        dec ecx
        jmp kdbg_LBB0_229
kdbg_LBB0_227:
        cmp r14d, 77
        sete dl
        cmp ecx, eax
        setl sil
        and sil, dl
        cmp sil, 1
        jne kdbg_LBB0_232
        inc ecx
kdbg_LBB0_229:
        mov dword[caret], ecx
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_230:
        mov rax, qword[offset]
        cmp rax, 134217728
        jb kdbg_LBB0_237
        lea rcx, [rax - 134217841]
        add rax, -112
        cmp rcx, -113
        mov ecx, 134217728
        cmovae rax, rcx
        mov qword[offset], rax
        jmp kdbg_LBB0_4
kdbg_LBB0_232:
        cmp r14d, 79
        je kdbg_LBB0_218
        cmp r14d, 71
        jne kdbg_LBB0_239
        and dword[caret], 0
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_235:
        push 63
        pop rax
kdbg_LBB0_236:
        lea esi, [rax + 1]
        mov dword[pages], esi
        cdqe
        mov qword[rdi + 8*rax], rcx
        mov qword[offset], rdx
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_237:
        cmp dword[code], 0
        je kdbg_LBB0_241
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        mov qword[offset], rcx
        jmp kdbg_LBB0_4
kdbg_LBB0_239:
        test ecx, ecx
        setne dl
        cmp r14d, 14
        sete sil
        test sil, dl
        je kdbg_LBB0_242
        dec ecx
        mov dword[caret], ecx
        jmp kdbg_LBB0_243
kdbg_LBB0_241:
        sub rax, 112
        mov ecx, 0
        cmovae rcx, rax
        mov qword[offset], rcx
        jmp kdbg_LBB0_4
kdbg_LBB0_242:
        cmp ecx, eax
        setl dl
        cmp r14d, 83
        sete sil
        test sil, dl
        je kdbg_LBB0_248
kdbg_LBB0_243:
        movsxd rdx, ecx
        movsxd rcx, eax
kdbg_LBB0_244:
        cmp rdx, rcx
        jge kdbg_LBB0_246
        lea rdi, [input]
        mov sil, byte[rdx + rdi + 1]
        mov byte[rdx + rdi], sil
        inc rdx
        jmp kdbg_LBB0_244
kdbg_LBB0_246:
        dec eax
kdbg_LBB0_247:
        mov dword[len], eax
        push 1
        pop rdx
        jmp kdbg_LBB0_4
kdbg_LBB0_248:
        movzx edx, bl
        add edx, -32
        cmp edx, 95
        setb dl
        cmp eax, 92
        setl sil
        and sil, dl
        push 1
        pop rdx
        cmp sil, 1
        jne kdbg_LBB0_4
        movsxd rdx, ecx
        movsxd rsi, eax
kdbg_LBB0_250:
        cmp rsi, rdx
        jl kdbg_LBB0_252
        lea r8, [input]
        mov dil, byte[rsi + r8]
        mov byte[rsi + r8 + 1], dil
        dec rsi
        jmp kdbg_LBB0_250
kdbg_LBB0_252:
        inc ecx
        mov dword[caret], ecx
        lea rcx, [input]
        mov byte[rdx + rcx], bl
        inc eax
        jmp kdbg_LBB0_247
kdbg_LBB0_253:
        and qword[browsing], 0
        mov rax, qword[history_page]
        test rax, rax
        sete dl
        mov ecx, dword[history_used]
        cmp ecx, 36
        sete sil
        or sil, dl
        cmp sil, 1
        jne kdbg_LBB0_256
        mov edx, 4096
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kdbg_LBB0_279
        mov qword[history_page], rax
        xor ecx, ecx
        mov r15, qword[latest]
kdbg_LBB0_256:
        lea edx, [rcx + 1]
        mov dword[history_used], edx
        mov ecx, ecx
        imul rcx, rcx, 112
        lea rbx, [rax + rcx]
        mov qword[rax + rcx], r15
        and qword[rax + rcx + 8], 0
        test r15, r15
        je kdbg_LBB0_258
        mov qword[r15 + 8], rbx
kdbg_LBB0_258:
        lea rdi, [rbx + 16]
        lea r14, [input]
        mov rsi, r14
        push 92
        pop rdx
        call copy
        mov qword[latest], rbx
kdbg_LBB0_259:
        lea rdi, [kdbg_L_str_139]
        call begin
        mov rdi, r14
        call append
        lea rdi, [line]
        call log_line
        mov rdi, r14
        call spaces
        mov rbx, rax
        mov r15, rax
        mov rcx, 4294967809
kdbg_LBB0_260:
        movzx r12d, byte[r15]
        cmp r12, 32
        ja kdbg_LBB0_262
        bt rcx, r12
        jb kdbg_LBB0_265
kdbg_LBB0_262:
        lea eax, [r12 - 65]
        cmp al, 25
        ja kdbg_LBB0_264
        or r12b, 32
        mov byte[r15], r12b
kdbg_LBB0_264:
        inc r15
        jmp kdbg_LBB0_260
kdbg_LBB0_265:
        mov byte[r15], 0
        cmp r12b, 1
        mov rdi, r15
        sbb rdi, -1
        call spaces
        mov qword[rbp - 48], rax
        mov r13b, byte[rbx]
        test r13b, r13b
        je kdbg_LBB0_310
        mov rdi, rbx
        lea rsi, [kdbg_L_str_141]
        call equal
        test eax, eax
        jne kdbg_LBB0_268
        mov rdi, rbx
        lea rsi, [kdbg_L_str_142]
        call equal
        test eax, eax
        je kdbg_LBB0_280
kdbg_LBB0_268:
        mov r13, qword[rbp - 48]
        mov rbx, r13
        mov rdx, 4294967809
kdbg_LBB0_269:
        movzx eax, byte[rbx]
        cmp rax, 32
        ja kdbg_LBB0_271
        bt rdx, rax
        jb kdbg_LBB0_274
kdbg_LBB0_271:
        lea ecx, [rax - 65]
        cmp cl, 25
        ja kdbg_LBB0_273
        or al, 32
        mov byte[rbx], al
kdbg_LBB0_273:
        inc rbx
        jmp kdbg_LBB0_269
kdbg_LBB0_274:
        mov rdi, rbx
        call spaces
        cmp byte[rax], 0
        je kdbg_LBB0_276
        lea rdi, [kdbg_L_str_143]
        jmp kdbg_LBB0_309
kdbg_LBB0_276:
        mov byte[rbx], 0
        mov rdi, r13
        lea rsi, [kdbg_L_str_2]
        call equal
        lea rbx, [kdbg_L_str_167]
        lea r14, [kdbg_L_str_168]
        lea r15, [kdbg_L_str_169]
        lea rcx, [kdbg_L_str_170]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_171]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_172]
        test eax, eax
        jne kdbg_LBB0_305
        mov rdi, r13
        lea rsi, [kdbg_L_str_173]
        call equal
        test eax, eax
        je kdbg_LBB0_303
        lea rdi, [kdbg_L_str_174]
        call log_line
        lea rdi, [kdbg_L_str_175]
        call log_line
        lea rdi, [kdbg_L_str_176]
        call log_line
        lea rdi, [kdbg_L_str_177]
        call log_line
        lea rdi, [kdbg_L_str_178]
        call log_line
        lea rdi, [kdbg_L_str_179]
        lea rsi, [kdbg_L_str_180]
        lea rbx, [kdbg_L_str_181]
        lea r14, [kdbg_L_str_182]
        lea r15, [kdbg_L_str_183]
        lea rdx, [kdbg_L_str_184]
        lea rcx, [kdbg_L_str_185]
        lea r12, [kdbg_L_str_186]
        jmp kdbg_LBB0_304
kdbg_LBB0_279:
        lea rdi, [kdbg_L_str_140]
        call log_line
        lea r14, [input]
        jmp kdbg_LBB0_259
kdbg_LBB0_280:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_58]
        call equal
        test eax, eax
        je kdbg_LBB0_288
        cmp dword[state], 1
        jne kdbg_LBB0_300
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 624]
        call expression
        test eax, eax
        je kdbg_LBB0_310
        mov rdx, qword[child]
        mov r8, qword[rbp - 624]
        push 10
        pop rdi
        push 86
        pop rsi
        xor ecx, ecx
        call native_call
        test rax, rax
        js kdbg_LBB0_357
        mov rax, qword[rbp - 624]
        lea rcx, [points]
        xor edx, edx
        push -1
        pop rdi
kdbg_LBB0_285:
        cmp rdx, 256
        je kdbg_LBB0_358
        mov rsi, qword[rcx]
        cmp rsi, rax
        je kdbg_LBB0_360
        test edi, edi
        mov r8d, edx
        cmovns r8d, edi
        test rsi, rsi
        cmove edi, r8d
        inc rdx
        add rcx, 16
        jmp kdbg_LBB0_285
kdbg_LBB0_288:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_45]
        call equal
        mov r14d, eax
        test eax, eax
        jne kdbg_LBB0_292
        mov rdi, rbx
        lea rsi, [kdbg_L_str_144]
        call equal
        test eax, eax
        jne kdbg_LBB0_292
        mov rdi, rbx
        lea rsi, [kdbg_L_str_145]
        call equal
        test eax, eax
        jne kdbg_LBB0_292
        mov rdi, rbx
        lea rsi, [kdbg_L_str_146]
        call equal
        test eax, eax
        je kdbg_LBB0_362
kdbg_LBB0_292:
        cmp dword[state], 1
        jne kdbg_LBB0_300
        mov rdi, rbx
        lea rsi, [kdbg_L_str_146]
        call equal
        mov r13d, eax
        mov rax, qword[rbp - 48]
        mov al, byte[rax]
        test r14d, r14d
        je kdbg_LBB0_337
        test al, al
        jne kdbg_LBB0_337
        xor ebx, ebx
        lea r14, [points]
        xor r15d, r15d
kdbg_LBB0_296:
        cmp rbx, 256
        je kdbg_LBB0_340
        cmp qword[r14], 0
        je kdbg_LBB0_299
        mov edi, ebx
        call point_info
        inc r15d
kdbg_LBB0_299:
        inc rbx
        add r14, 16
        jmp kdbg_LBB0_296
kdbg_LBB0_300:
        cmp qword[child], 0
kdbg_LBB0_301:
        lea rdi, [kdbg_L_str_135]
        lea rax, [kdbg_L_str_134]
kdbg_LBB0_302:
        cmove rdi, rax
        jmp kdbg_LBB0_309
kdbg_LBB0_303:
        mov rdi, r13
        lea rsi, [kdbg_L_str_187]
        call equal
        lea rdi, [kdbg_L_str_188]
        lea rsi, [kdbg_L_str_189]
        lea rbx, [kdbg_L_str_190]
        lea r14, [kdbg_L_str_191]
        lea r15, [kdbg_L_str_192]
        lea rdx, [kdbg_L_str_193]
        lea rcx, [kdbg_L_str_194]
        lea r12, [kdbg_L_str_195]
        test eax, eax
        je kdbg_LBB0_311
kdbg_LBB0_304:
        mov qword[rbp - 72], rdx
        mov qword[rbp - 56], rcx
        mov r13, rsi
        call log_line
        mov rdi, r13
        call log_line
kdbg_LBB0_305:
        mov rdi, rbx
        call log_line
        mov rdi, r14
        call log_line
kdbg_LBB0_306:
        mov rdi, r15
        call log_line
kdbg_LBB0_307:
        mov rdi, qword[rbp - 72]
        call log_line
        mov rcx, qword[rbp - 56]
kdbg_LBB0_308:
        mov rdi, rcx
        call log_line
        mov rdi, r12
kdbg_LBB0_309:
        call log_line
kdbg_LBB0_310:
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp kdbg_LBB0_3
kdbg_LBB0_311:
        mov rdi, r13
        lea rsi, [kdbg_L_str_196]
        call equal
        lea rbx, [kdbg_L_str_197]
        lea r14, [kdbg_L_str_198]
        lea r15, [kdbg_L_str_199]
        lea rcx, [kdbg_L_str_200]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_201]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_202]
        test eax, eax
        jne kdbg_LBB0_305
        mov rdi, r13
        lea rsi, [kdbg_L_str_142]
        call equal
        lea rcx, [kdbg_L_str_203]
        lea r12, [kdbg_L_str_204]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_141]
        call equal
        lea rcx, [kdbg_L_str_203]
        lea r12, [kdbg_L_str_204]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_160]
        call equal
        lea rcx, [kdbg_L_str_205]
        lea r12, [kdbg_L_str_206]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_161]
        call equal
        lea rcx, [kdbg_L_str_207]
        lea r12, [kdbg_L_str_208]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_147]
        call equal
        lea rcx, [kdbg_L_str_209]
        lea r12, [kdbg_L_str_210]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_150]
        call equal
        lea rcx, [kdbg_L_str_211]
        lea r12, [kdbg_L_str_212]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_153]
        call equal
        lea rcx, [kdbg_L_str_213]
        lea r12, [kdbg_L_str_214]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_151]
        call equal
        lea rcx, [kdbg_L_str_215]
        lea r12, [kdbg_L_str_216]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_152]
        call equal
        lea rcx, [kdbg_L_str_217]
        lea r12, [kdbg_L_str_218]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, r13
        lea rsi, [kdbg_L_str_157]
        call equal
        lea rcx, [kdbg_L_str_219]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_220]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_221]
        test eax, eax
        jne kdbg_LBB0_307
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        lea rsi, [kdbg_L_str_154]
        call equal
        lea rcx, [kdbg_L_str_222]
        lea r12, [kdbg_L_str_223]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_155]
        call equal
        lea rcx, [kdbg_L_str_224]
        lea r12, [kdbg_L_str_225]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_164]
        call equal
        lea rcx, [kdbg_L_str_226]
        lea r12, [kdbg_L_str_227]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_162]
        call equal
        lea rcx, [kdbg_L_str_228]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_229]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_230]
        test eax, eax
        jne kdbg_LBB0_307
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        lea rsi, [kdbg_L_str_58]
        call equal
        lea rcx, [kdbg_L_str_231]
        lea r12, [kdbg_L_str_232]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_45]
        call equal
        lea rcx, [kdbg_L_str_233]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_234]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_235]
        test eax, eax
        jne kdbg_LBB0_307
        mov rdi, qword[rbp - 48]
        lea rsi, [kdbg_L_str_146]
        call equal
        lea r15, [kdbg_L_str_236]
        lea rcx, [kdbg_L_str_237]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_238]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_239]
        test eax, eax
        jne kdbg_LBB0_306
        mov rdi, qword[rbp - 48]
        lea rsi, [kdbg_L_str_144]
        call equal
        lea r15, [kdbg_L_str_240]
        lea rcx, [kdbg_L_str_241]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_242]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_243]
        test eax, eax
        jne kdbg_LBB0_306
        mov rdi, qword[rbp - 48]
        lea rsi, [kdbg_L_str_145]
        call equal
        lea r15, [kdbg_L_str_244]
        lea rcx, [kdbg_L_str_245]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_246]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_247]
        test eax, eax
        jne kdbg_LBB0_306
        mov rdi, qword[rbp - 48]
        lea rsi, [kdbg_L_str_159]
        call equal
        lea rcx, [kdbg_L_str_248]
        mov qword[rbp - 72], rcx
        lea rcx, [kdbg_L_str_249]
        mov qword[rbp - 56], rcx
        lea r12, [kdbg_L_str_250]
        test eax, eax
        jne kdbg_LBB0_307
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        lea rsi, [kdbg_L_str_158]
        call equal
        lea rcx, [kdbg_L_str_251]
        lea r12, [kdbg_L_str_252]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_156]
        call equal
        lea rcx, [kdbg_L_str_253]
        lea r12, [kdbg_L_str_254]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_148]
        call equal
        lea rcx, [kdbg_L_str_255]
        lea r12, [kdbg_L_str_256]
        test eax, eax
        jne kdbg_LBB0_308
        mov rdi, rbx
        lea rsi, [kdbg_L_str_163]
        call equal
        lea rdi, [kdbg_L_str_257]
        test eax, eax
        jne kdbg_LBB0_309
        mov rdi, rbx
        lea rsi, [kdbg_L_str_165]
        call equal
        lea rcx, [kdbg_L_str_258]
        lea r12, [kdbg_L_str_259]
        lea rdi, [kdbg_L_str_260]
        test eax, eax
        jne kdbg_LBB0_308
        jmp kdbg_LBB0_309
kdbg_LBB0_337:
        xor ecx, ecx
kdbg_LBB0_338:
        cmp rcx, 256
        je kdbg_LBB0_342
        mov byte[rbp + rcx - 624], 0
        inc rcx
        jmp kdbg_LBB0_338
kdbg_LBB0_340:
        test r15d, r15d
        jne kdbg_LBB0_310
        lea rdi, [kdbg_L_str_264]
        jmp kdbg_LBB0_309
kdbg_LBB0_342:
        test al, al
        je kdbg_LBB0_356
kdbg_LBB0_343:
        test al, al
        je kdbg_LBB0_364
        xor r15d, r15d
kdbg_LBB0_345:
        cmp al, 32
        ja kdbg_LBB0_347
        movzx ecx, al
        mov rdx, 4294967809
        bt rdx, rcx
        jb kdbg_LBB0_352
kdbg_LBB0_347:
        movsx edx, al
        add al, -97
        lea ecx, [rdx - 32]
        cmp al, 6
        cmovae ecx, edx
        lea eax, [rcx - 48]
        cmp eax, 10
        jb kdbg_LBB0_350
        lea eax, [rcx - 65]
        cmp eax, 5
        ja kdbg_LBB0_356
        add ecx, -55
        mov eax, ecx
kdbg_LBB0_350:
        shl r15d, 4
        add r15d, eax
        cmp r15d, 255
        ja kdbg_LBB0_356
        mov rax, qword[rbp - 48]
        inc rax
        mov qword[rbp - 48], rax
        mov al, byte[rax]
        jmp kdbg_LBB0_345
kdbg_LBB0_352:
        mov rdi, qword[rbp - 48]
        call spaces
        mov qword[rbp - 48], rax
        mov eax, r15d
        mov rcx, rax
        shl rcx, 4
        lea rdx, [points]
        cmp qword[rcx + rdx], 0
        je kdbg_LBB0_356
        test r14d, r14d
        je kdbg_LBB0_355
        mov rcx, qword[rbp - 48]
        cmp byte[rcx], 0
        jne kdbg_LBB0_356
kdbg_LBB0_355:
        mov byte[rbp + rax - 624], 1
        mov rax, qword[rbp - 48]
        mov al, byte[rax]
        jmp kdbg_LBB0_343
kdbg_LBB0_356:
        lea rdi, [kdbg_L_str_265]
        jmp kdbg_LBB0_309
kdbg_LBB0_357:
        lea rdi, [kdbg_L_str_261]
        jmp kdbg_LBB0_309
kdbg_LBB0_358:
        test edi, edi
        js kdbg_LBB0_361
        mov ecx, edi
        shl rcx, 4
        lea rdx, [points]
        mov qword[rcx + rdx], rax
        mov dword[rcx + rdx + 8], 1
        call point_info
        jmp kdbg_LBB0_310
kdbg_LBB0_360:
        lea rdi, [kdbg_L_str_262]
        jmp kdbg_LBB0_309
kdbg_LBB0_361:
        lea rdi, [kdbg_L_str_263]
        jmp kdbg_LBB0_309
kdbg_LBB0_362:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_147]
        call equal
        test eax, eax
        je kdbg_LBB0_373
        mov rdi, qword[rbp - 48]
        jmp kdbg_LBB0_375
kdbg_LBB0_364:
        lea r12, [points+8]
        xor r15d, r15d
kdbg_LBB0_365:
        cmp r15, 256
        je kdbg_LBB0_310
        cmp byte[rbp + r15 - 624], 0
        je kdbg_LBB0_372
        test r13d, r13d
        je kdbg_LBB0_369
        and qword[r12 - 8], 0
        and dword[r12], 0
        lea rdi, [kdbg_L_str_266]
        call begin
        mov rdi, r15
        push 2
        pop rsi
        call hex
        lea rdi, [line]
        call log_line
        jmp kdbg_LBB0_372
kdbg_LBB0_369:
        test r14d, r14d
        jne kdbg_LBB0_371
        mov rdi, rbx
        lea rsi, [kdbg_L_str_145]
        call equal
        mov dword[r12], eax
kdbg_LBB0_371:
        mov edi, r15d
        call point_info
kdbg_LBB0_372:
        inc r15
        add r12, 16
        jmp kdbg_LBB0_365
kdbg_LBB0_373:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_148]
        call equal
        test eax, eax
        je kdbg_LBB0_376
        lea rdi, [kdbg_L_str_149]
kdbg_LBB0_375:
        call load_program
        jmp kdbg_LBB0_310
kdbg_LBB0_376:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_150]
        call equal
        test eax, eax
        je kdbg_LBB0_379
        cmp qword[child], 0
        je kdbg_LBB0_381
        push 8
        pop rdi
        push 1
        pop rsi
        jmp kdbg_LBB0_388
kdbg_LBB0_379:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_151]
        call equal
        test eax, eax
        je kdbg_LBB0_382
        push 3
        jmp kdbg_LBB0_386
kdbg_LBB0_381:
        call launch
        jmp kdbg_LBB0_310
kdbg_LBB0_382:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_152]
        call equal
        test eax, eax
        je kdbg_LBB0_384
        push 4
        jmp kdbg_LBB0_386
kdbg_LBB0_384:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_153]
        call equal
        test eax, eax
        je kdbg_LBB0_389
        push 8
kdbg_LBB0_386:
        pop rdi
        xor esi, esi
kdbg_LBB0_388:
        call control
        jmp kdbg_LBB0_310
kdbg_LBB0_389:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_154]
        call equal
        test eax, eax
        je kdbg_LBB0_393
        mov rdi, qword[rbp - 48]
        push 79
kdbg_LBB0_391:
        pop rsi
        jmp kdbg_LBB0_392
kdbg_LBB0_393:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_155]
        call equal
        test eax, eax
        je kdbg_LBB0_395
        mov rdi, qword[rbp - 48]
        xor esi, esi
kdbg_LBB0_392:
        call step
        jmp kdbg_LBB0_310
kdbg_LBB0_395:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_156]
        call equal
        mov r14, qword[child]
        test r14, r14
        setne cl
        and cl, al
        cmp cl, 1
        jne kdbg_LBB0_398
        mov esi, dword[code]
kdbg_LBB0_397:
        mov rdi, qword[rbp - 48]
        call inspect
        jmp kdbg_LBB0_310
kdbg_LBB0_398:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_157]
        call equal
        test eax, eax
        je kdbg_LBB0_401
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        je kdbg_LBB0_404
        mov rdi, qword[rbp - 48]
        push 82
        jmp kdbg_LBB0_391
kdbg_LBB0_401:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_158]
        call equal
        test eax, eax
        je kdbg_LBB0_405
        call forget_regs
        mov rdi, qword[rbp - 48]
        call load_map
        cmp dword[state], 1
        jne kdbg_LBB0_310
        call snapshot
        jmp kdbg_LBB0_310
kdbg_LBB0_404:
        push 5
        jmp kdbg_LBB0_386
kdbg_LBB0_405:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_159]
        call equal
        test eax, eax
        je kdbg_LBB0_415
        cmp dword[state], 1
        jne kdbg_LBB0_421
        call snapshot
        cmp byte[valid], 1
        jne kdbg_LBB0_310
        mov rax, qword[rbp - 48]
        mov al, byte[rax]
        test al, al
        je kdbg_LBB0_310
        mov rbx, qword[rbp - 48]
kdbg_LBB0_410:
        cmp al, 61
        ja kdbg_LBB0_412
        movzx ecx, al
        mov rdx, 2305843013508661761
        bt rdx, rcx
        jb kdbg_LBB0_440
kdbg_LBB0_412:
        lea ecx, [rax - 65]
        cmp cl, 25
        ja kdbg_LBB0_414
        or al, 32
        mov byte[rbx], al
kdbg_LBB0_414:
        mov al, byte[rbx + 1]
        inc rbx
        jmp kdbg_LBB0_410
kdbg_LBB0_415:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_160]
        call equal
        test eax, eax
        jne kdbg_LBB0_503
        mov rdi, rbx
        lea rsi, [kdbg_L_str_161]
        call equal
        test eax, eax
        jne kdbg_LBB0_503
        test r14, r14
        je kdbg_LBB0_422
        mov rdi, rbx
        lea rsi, [kdbg_L_str_162]
        call equal
        test eax, eax
        jne kdbg_LBB0_420
        mov rdi, rbx
        lea rsi, [kdbg_L_str_163]
        call equal
        test eax, eax
        je kdbg_LBB0_422
kdbg_LBB0_420:
        xor esi, esi
        cmp r13b, 117
        sete sil
        jmp kdbg_LBB0_397
kdbg_LBB0_421:
        test r14, r14
        jmp kdbg_LBB0_301
kdbg_LBB0_422:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_164]
        call equal
        test eax, eax
        jne kdbg_LBB0_426
        mov rdi, rbx
        lea rsi, [kdbg_L_str_162]
        call equal
        test eax, eax
        jne kdbg_LBB0_426
        mov rdi, rbx
        lea rsi, [kdbg_L_str_163]
        call equal
        test eax, eax
        jne kdbg_LBB0_426
        mov rdi, rbx
        lea rsi, [kdbg_L_str_165]
        call equal
        test eax, eax
        je kdbg_LBB0_474
kdbg_LBB0_426:
        mov byte[r15], r12b
        mov rdi, rbx
        call spaces
        mov rbx, rax
        mov rdi, rax
kdbg_LBB0_427:
        movzx eax, byte[rdi]
        test eax, eax
        je kdbg_LBB0_434
        cmp eax, 9
        je kdbg_LBB0_433
        cmp eax, 32
        je kdbg_LBB0_433
        lea ecx, [rax - 65]
        cmp cl, 25
        ja kdbg_LBB0_432
        or al, 32
        mov byte[rdi], al
kdbg_LBB0_432:
        inc rdi
        jmp kdbg_LBB0_427
kdbg_LBB0_433:
        mov byte[rdi], 0
        inc rdi
kdbg_LBB0_434:
        call spaces
        mov r15b, byte[rbx]
        test r15b, r15b
        je kdbg_LBB0_310
        mov r14, rax
        mov rdi, rbx
        lea rsi, [kdbg_L_str_160]
        call equal
        test eax, eax
        jne kdbg_LBB0_503
        mov rdi, rbx
        lea rsi, [kdbg_L_str_161]
        call equal
        test eax, eax
        jne kdbg_LBB0_503
        mov rdi, rbx
        lea rsi, [kdbg_L_str_142]
        call equal
        test eax, eax
        jne kdbg_LBB0_439
        mov rdi, rbx
        lea rsi, [kdbg_L_str_141]
        call equal
        test eax, eax
        je kdbg_LBB0_464
kdbg_LBB0_439:
        lea rdi, [kdbg_L_str_278]
        call log_line
        lea rdi, [kdbg_L_str_279]
        call log_line
        lea rdi, [kdbg_L_str_280]
        call log_line
        lea rdi, [kdbg_L_str_281]
        call log_line
        lea rdi, [kdbg_L_str_282]
        jmp kdbg_LBB0_309
kdbg_LBB0_440:
        mov rdi, rbx
        call spaces
        mov qword[rbp - 56], rax
        mov al, byte[rax]
        mov byte[rbp - 72], al
        cmp al, 61
        jne kdbg_LBB0_442
        mov rdi, qword[rbp - 56]
        inc rdi
        call spaces
        mov qword[rbp - 56], rax
kdbg_LBB0_442:
        mov byte[rbx], 0
        lea rbx, [names]
        xor r12d, r12d
kdbg_LBB0_443:
        cmp r12, 18
        je kdbg_LBB0_446
        mov rdi, qword[rbx]
        mov rsi, qword[rbp - 48]
        call equal
        test eax, eax
        jne kdbg_LBB0_447
        inc r12
        add rbx, 8
        jmp kdbg_LBB0_443
kdbg_LBB0_446:
        push 18
        pop rax
        mov r12d, eax
kdbg_LBB0_447:
        xor r13d, r13d
        lea r14, [aliases+10]
        push 64
        pop rbx
        xor r15d, r15d
kdbg_LBB0_448:
        cmp r13, 24
        ja kdbg_LBB0_453
        cmp r12d, 18
        jne kdbg_LBB0_453
        mov rdi, qword[r14 - 10]
        mov rsi, qword[rbp - 48]
        call equal
        push 18
        pop rcx
        mov r12d, ecx
        test eax, eax
        je kdbg_LBB0_452
        movzx r12d, byte[r14 - 2]
        movzx ebx, byte[r14 - 1]
        movzx r15d, byte[r14]
kdbg_LBB0_452:
        inc r13
        add r14, 16
        jmp kdbg_LBB0_448
kdbg_LBB0_453:
        cmp r12d, 18
        jne kdbg_LBB0_455
kdbg_LBB0_454:
        lea rdi, [kdbg_L_str_274]
        jmp kdbg_LBB0_309
kdbg_LBB0_455:
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
        mov ecx, r15d
        mov qword[rbp - 80], rcx
        cmp byte[rbp - 72], 61
        jne kdbg_LBB0_458
        test al, al
        je kdbg_LBB0_454
        mov ecx, ebx
        neg cl
        push -1
        pop r13
        shr r13, cl
        jmp kdbg_LBB0_459
kdbg_LBB0_458:
        mov ecx, ebx
        neg cl
        push -1
        pop r13
        shr r13, cl
        test al, al
        je kdbg_LBB0_467
kdbg_LBB0_459:
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 624]
        call expression
        test eax, eax
        je kdbg_LBB0_310
        mov rdx, qword[rbp - 624]
        and rdx, r13
        mov ecx, r15d
        shl rdx, cl
        mov qword[rbp - 624], rdx
        movsxd r14, r12d
        cmp ebx, 31
        ja kdbg_LBB0_462
        mov rax, r13
        mov rcx, qword[rbp - 80]
        shl rax, cl
        not rax
        lea rcx, [regs]
        and rax, qword[rcx + 8*r14]
        or rdx, rax
        mov qword[rbp - 624], rdx
kdbg_LBB0_462:
        mov rdi, qword[child]
        mov rsi, r14
        call set_register
        test rax, rax
        js kdbg_LBB0_470
        call save_regs
        call snapshot
        cmp byte[valid], 1
        jne kdbg_LBB0_310
        jmp kdbg_LBB0_468
kdbg_LBB0_464:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_164]
        call equal
        test eax, eax
        je kdbg_LBB0_471
        mov rdi, r14
        lea rsi, [rbp - 96]
        call expression
        test eax, eax
        je kdbg_LBB0_310
        lea rdi, [kdbg_L_str_283]
        call begin
        mov rdi, qword[rbp - 96]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_284]
        call append
        mov rdi, qword[rbp - 96]
        call number
        jmp kdbg_LBB0_469
kdbg_LBB0_467:
        movsxd r14, r12d
kdbg_LBB0_468:
        mov rdi, qword[rbp - 48]
        call begin
        lea rdi, [kdbg_L_str_277]
        call append
        lea rax, [regs]
        mov rdi, qword[rax + 8*r14]
        mov rcx, qword[rbp - 80]
        shr rdi, cl
        and rdi, r13
        shr ebx, 2
        mov esi, ebx
        call hex
kdbg_LBB0_469:
        lea rdi, [line]
        jmp kdbg_LBB0_309
kdbg_LBB0_470:
        cmp rax, -12
        lea rdi, [kdbg_L_str_276]
        lea rax, [kdbg_L_str_275]
        jmp kdbg_LBB0_302
kdbg_LBB0_471:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_147]
        call equal
        test eax, eax
        je kdbg_LBB0_475
        mov rdi, r14
        jmp kdbg_LBB0_473
kdbg_LBB0_474:
        lea rdi, [kdbg_L_str_166]
        jmp kdbg_LBB0_309
kdbg_LBB0_475:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_150]
        call equal
        test eax, eax
        je kdbg_LBB0_477
        lea rdi, [path]
kdbg_LBB0_473:
        call load_image
        jmp kdbg_LBB0_310
kdbg_LBB0_477:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_158]
        call equal
        test eax, eax
        je kdbg_LBB0_479
        mov rdi, r14
        call load_map
        jmp kdbg_LBB0_310
kdbg_LBB0_479:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_165]
        call equal
        test eax, eax
        je kdbg_LBB0_488
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 624]
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB0_499
        mov rbx, rax
        cmp rax, 11
        push 11
        pop rax
        cmovae rbx, rax
        lea r14, [rbp - 616]
        xor r15d, r15d
kdbg_LBB0_482:
        cmp r15, rbx
        je kdbg_LBB0_310
        lea rdi, [kdbg_L_str_77]
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 624]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_289]
        call append
        mov edi, dword[rbp + r12 - 584]
        call number
        lea rdi, [kdbg_L_str_290]
        call append
        xor r12d, r12d
kdbg_LBB0_484:
        cmp r12, 32
        je kdbg_LBB0_487
        mov al, byte[r14 + r12]
        test al, al
        je kdbg_LBB0_487
        movsx edi, al
        call put
        inc r12
        jmp kdbg_LBB0_484
kdbg_LBB0_487:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp kdbg_LBB0_482
kdbg_LBB0_488:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_162]
        call equal
        test eax, eax
        jne kdbg_LBB0_490
        mov rdi, rbx
        lea rsi, [kdbg_L_str_163]
        call equal
        test eax, eax
        je kdbg_LBB0_500
kdbg_LBB0_490:
        cmp qword[size], 0
        je kdbg_LBB0_501
        cmp byte[r14], 0
        je kdbg_LBB0_498
        mov rdi, r14
        lea rsi, [rbp - 96]
        call expression
        test eax, eax
        je kdbg_LBB0_310
        mov rcx, qword[rbp - 96]
        mov rax, rcx
        mov rdx, qword[size]
        sub rax, qword[base]
        jb kdbg_LBB0_496
        cmp rax, rdx
        jb kdbg_LBB0_497
        lea rsi, [rax - 134217728]
        cmp rsi, qword[global_bytes]
        jb kdbg_LBB0_497
kdbg_LBB0_496:
        mov rax, rcx
        cmp rcx, rdx
        jae kdbg_LBB0_502
kdbg_LBB0_497:
        mov qword[offset], rax
        mov r15b, byte[rbx]
kdbg_LBB0_498:
        and dword[pages], 0
        xor eax, eax
        cmp r15b, 117
        sete al
        mov dword[code], eax
        jmp kdbg_LBB0_310
kdbg_LBB0_499:
        lea rdi, [kdbg_L_str_288]
        jmp kdbg_LBB0_309
kdbg_LBB0_500:
        lea rdi, [kdbg_L_str_287]
        jmp kdbg_LBB0_309
kdbg_LBB0_501:
        lea rdi, [kdbg_L_str_285]
        jmp kdbg_LBB0_309
kdbg_LBB0_502:
        lea rdi, [kdbg_L_str_286]
        jmp kdbg_LBB0_309
kdbg_LBB0_503:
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
        je kdbg_LBB1_2
        push rbp
        mov rbp, rsp
        call release
        mov rdi, qword[symbols]
        call release
        and qword[map], 0
        pop rbp
kdbg_LBB1_2:
        lea rax, [basic]
        mov qword[symbols], rax
        mov dword[map_end], 4
        mov rax, qword[base]
        lea rcx, [kdbg_L_str_3]
        mov qword[basic], rcx
        mov qword[basic+8], rax
        mov rcx, qword[entry]
        lea rdx, [kdbg_L_str_4]
        mov qword[basic+16], rdx
        mov qword[basic+24], rcx
        mov rcx, qword[size]
        lea rdx, [kdbg_L_str_5]
        mov qword[basic+32], rdx
        mov qword[basic+40], rcx
        add rax, qword[offset]
        lea rcx, [kdbg_L_str_6]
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
        mov ecx, 320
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
load_program:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp qword[child], 0
        je kdbg_LBB3_1
        lea rdi, [kdbg_L_str_7]
        jmp kdbg_LBB3_13
kdbg_LBB3_1:
        mov rbx, rdi
        dec rbx
kdbg_LBB3_2:
        mov al, byte[rbx + 1]
        inc rbx
        cmp al, 32
        je kdbg_LBB3_2
        xor r14d, r14d
        cmp al, 34
        sete r14b
        lea rsi, [rbx + r14]
        mov ecx, r14d
        add cl, r14b
        or cl, 32
        add rbx, -2
        push 1
        pop rdx
kdbg_LBB3_4:
        mov al, byte[rbx + r14 + 2]
        inc rbx
        dec rdx
        test al, al
        je kdbg_LBB3_6
        cmp al, cl
        jne kdbg_LBB3_4
kdbg_LBB3_6:
        test rdx, rdx
        je kdbg_LBB3_15
        neg rdx
        test r14, r14
        je kdbg_LBB3_14
        cmp rdx, 4096
        setae cl
        test al, al
        sete al
        or al, cl
        jne kdbg_LBB3_15
kdbg_LBB3_9:
        lea rdi, [executable]
        call copy
kdbg_LBB3_10:
        cmp byte[rbx + 2*r14 + 1], 32
        lea rbx, [rbx + 1]
        je kdbg_LBB3_10
        lea rsi, [rbx + 2*r14]
        lea rdi, [args]
        mov edx, 4095
        call copy
        pop rbx
        pop r14
        pop rbp
        jmp launch
kdbg_LBB3_14:
        cmp rdx, 4096
        jb kdbg_LBB3_9
kdbg_LBB3_15:
        lea rdi, [kdbg_L_str_8]
kdbg_LBB3_13:
        pop rbx
        pop r14
        pop rbp
        jmp log_line
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
kdbg_LBB4_1:
        cmp eax, ecx
        je kdbg_LBB4_4
        mov dl, byte[rsi + rcx]
        test dl, dl
        je kdbg_LBB4_4
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kdbg_LBB4_1
kdbg_LBB4_4:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
step:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov qword[rbp - 16], 1
        cmp qword[child], 0
        je kdbg_LBB5_7
        cmp dword[state], 1
        jne kdbg_LBB5_8
        mov ebx, esi
        cmp byte[rdi], 0
        je kdbg_LBB5_4
        lea rsi, [rbp - 16]
        call expression
        test eax, eax
        je kdbg_LBB5_16
kdbg_LBB5_4:
        mov rsi, qword[rbp - 16]
        cmp ebx, 82
        jne kdbg_LBB5_10
        push 82
kdbg_LBB5_6:
        pop rdi
        call trace
        jmp kdbg_LBB5_16
kdbg_LBB5_7:
        lea rdi, [kdbg_L_str_134]
        jmp kdbg_LBB5_9
kdbg_LBB5_8:
        lea rdi, [kdbg_L_str_135]
kdbg_LBB5_9:
        add rsp, 8
        pop rbx
        pop rbp
        jmp log_line
kdbg_LBB5_10:
        mov rax, -4294967296
        lea rcx, [rsi + rax]
        inc rax
        cmp rcx, rax
        jae kdbg_LBB5_12
        lea rdi, [kdbg_L_str_136]
        call log_line
kdbg_LBB5_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kdbg_LBB5_12:
        cmp ebx, 79
        jne kdbg_LBB5_14
        push 79
        jmp kdbg_LBB5_6
kdbg_LBB5_14:
        call snapshot
        cmp byte[valid], 1
        jne kdbg_LBB5_16
        mov rax, qword[rbp - 16]
        mov qword[proceed_left], rax
        call proceed
        jmp kdbg_LBB5_16
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je kdbg_LBB6_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
kdbg_LBB6_1:
        pop rbp
        ret
launch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[executable], 0
        je kdbg_LBB7_1
        lea r14, [executable]
        lea rcx, [args]
        push 10
        pop rdi
        push 61
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kdbg_LBB7_3
        xor ecx, ecx
        lea rdx, [points]
kdbg_LBB7_5:
        cmp rcx, 4096
        je kdbg_LBB7_6
        and qword[rcx + rdx], 0
        and dword[rcx + rdx + 8], 0
        add rcx, 16
        jmp kdbg_LBB7_5
kdbg_LBB7_6:
        and dword[pages], 0
        and qword[global_bytes], 0
        and qword[rx_bytes], 0
        and qword[offset], 0
        mov qword[child], rax
        and qword[size], 0
        mov dword[state], 1
        and qword[entry], 0
        mov byte[changed], 0
        and qword[base], 0
        call builtins
        mov rdi, r14
        call load_image
        push -1
        pop rax
        xor ebx, ebx
        mov ecx, eax
kdbg_LBB7_7:
        movzx edx, byte[rbx + r14]
        cmp edx, 47
        je kdbg_LBB7_14
        test edx, edx
        je kdbg_LBB7_9
        jmp kdbg_LBB7_15
kdbg_LBB7_14:
        mov ecx, eax
kdbg_LBB7_15:
        cmp dl, 46
        cmove ecx, ebx
        inc rbx
        jmp kdbg_LBB7_7
kdbg_LBB7_9:
        test ecx, ecx
        cmovns ebx, ecx
        lea r14, [sidecar]
        lea rsi, [executable]
        mov rdi, r14
        mov edx, ebx
        call copy
        add rbx, r14
        xor r13d, r13d
        push 4
        pop r15
        push 4
        pop r12
kdbg_LBB7_10:
        cmp r13d, 2
        je kdbg_LBB7_17
        test r13d, r13d
        lea rsi, [kdbg_L_str_15]
        lea rax, [kdbg_L_str_16]
        cmove rsi, rax
        mov rdi, rbx
        mov edx, r15d
        call copy
        mov rdi, r12
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB7_13
        push 6
        pop rdi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        call load_map
        mov rax, qword[symbols]
        cmp qword[rax + 64], 0
        jne kdbg_LBB7_17
kdbg_LBB7_13:
        inc r13d
        jmp kdbg_LBB7_10
kdbg_LBB7_17:
        call snapshot
        push 13
        pop rdi
        push 99
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [kdbg_L_str_2]
        call begin
        lea rbx, [kdbg_L_str_10+3]
kdbg_LBB7_18:
        movzx r15d, byte[rbx - 3]
        test r15d, r15d
        je kdbg_LBB7_21
        cmp r15d, 37
        je kdbg_LBB7_21
        movsx edi, r15b
        call put
        inc rbx
        jmp kdbg_LBB7_18
kdbg_LBB7_21:
        mov rdi, qword[child]
        push 16
        pop rsi
        call hex
        lea r14, [line]
        test r15b, r15b
        je kdbg_LBB7_23
        mov rdi, rbx
        call append
        jmp kdbg_LBB7_23
kdbg_LBB7_1:
        lea r14, [kdbg_L_str_8]
        jmp kdbg_LBB7_23
kdbg_LBB7_3:
        lea r14, [kdbg_L_str_9]
kdbg_LBB7_23:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
load_image:
        cmp byte[rdi], 0
        je kdbg_LBB8_27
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
        je kdbg_LBB8_2
        mov r14, rax
        mov r15, qword[rbp - 72]
        cmp r15, 8
        mov qword[rbp - 64], r15
        jb kdbg_LBB8_4
        push 8
        pop rsi
        mov rdi, r14
        call little
        mov rcx, 3544421212362126923
        cmp rax, rcx
        jne kdbg_LBB8_4
        cmp r15, 24
        jb kdbg_LBB8_25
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
        jbe kdbg_LBB8_8
kdbg_LBB8_25:
        mov rdi, r14
        call release
        lea rdi, [kdbg_L_str_14]
        jmp kdbg_LBB8_26
kdbg_LBB8_27:
        lea rdi, [kdbg_L_str_11]
        jmp log_line
kdbg_LBB8_4:
        mov qword[rbp - 56], r14
        mov qword[rbp - 48], 0
        xor r12d, r12d
        xor r15d, r15d
        xor r14d, r14d
        xor r13d, r13d
kdbg_LBB8_22:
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
        je kdbg_LBB8_24
        lea rdi, [path]
        mov rsi, rbx
        mov edx, 4095
        call copy
kdbg_LBB8_24:
        call builtins
        lea rdi, [kdbg_L_str_13]
        call begin
        lea rdi, [path]
        call append
        lea rdi, [line]
        jmp kdbg_LBB8_26
kdbg_LBB8_2:
        lea rdi, [kdbg_L_str_12]
kdbg_LBB8_26:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
kdbg_LBB8_8:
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
        jne kdbg_LBB8_25
        mov rcx, r13
        cmp r13, qword[rbp - 64]
        jae kdbg_LBB8_25
        cmp rcx, r15
        jb kdbg_LBB8_25
        test r12b, 4
        jne kdbg_LBB8_12
        cmp qword[rbp - 64], 2097152
        ja kdbg_LBB8_25
        mov qword[rbp - 56], r14
        mov r12, 4299161600
        push 1
        pop rax
        mov qword[rbp - 48], rax
        xor r15d, r15d
        xor r14d, r14d
        mov r13, rcx
        jmp kdbg_LBB8_22
kdbg_LBB8_12:
        test r12b, 2
        jne kdbg_LBB8_15
        lea rdi, [r14 + 24]
        push 8
        pop rsi
        call little
        test rax, rax
        jne kdbg_LBB8_25
        lea rdi, [r14 + 32]
        push 8
        pop rsi
        call little
        test rax, rax
        jne kdbg_LBB8_25
kdbg_LBB8_15:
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
        jne kdbg_LBB8_25
        cmp r13, r12
        jae kdbg_LBB8_25
        mov rcx, qword[rbp - 64]
        sub rcx, r12
        jb kdbg_LBB8_25
        cmp rcx, rax
        seta sil
        cmp rax, 268435457
        setae cl
        or cl, sil
        jne kdbg_LBB8_25
        mov qword[rbp - 56], r14
        mov r15, r12
        mov r12, 17179869184
        push 1
        pop rcx
        mov qword[rbp - 48], rcx
        mov r14, rax
        jmp kdbg_LBB8_22
snapshot:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call forget_regs
        mov rdx, qword[child]
        lea rbx, [regs]
        push 10
        pop r14
        push 71
        pop rsi
        mov rdi, r14
        xor ecx, ecx
        mov r8, rbx
        call native_call
        test rax, rax
        js kdbg_LBB9_8
        mov byte[valid], 1
        movsxd rcx, dword[map_end]
        mov rax, qword[symbols]
        mov rdi, rcx
        shl rdi, 32
        shl rcx, 4
        lea rsi, [rcx + rax]
        add rsi, 8
        mov rdx, 77309411328
        add rdx, rdi
        xor ecx, ecx
        lea rdi, [names]
kdbg_LBB9_2:
        cmp rcx, 144
        je kdbg_LBB9_3
        mov r8, qword[rcx + rdi]
        mov r9, qword[rcx + rbx]
        mov qword[rsi - 8], r8
        mov qword[rsi], r9
        add rsi, 16
        add rcx, 8
        jmp kdbg_LBB9_2
kdbg_LBB9_3:
        lea rdi, [aliases]
        push -1
        pop r8
        mov r9, 4294967296
kdbg_LBB9_4:
        cmp r14, 410
        je kdbg_LBB9_5
        mov cl, byte[r14 + rdi - 1]
        mov r10, r8
        shl r10, cl
        movzx ecx, byte[r14 + rdi - 2]
        mov r11, qword[rbx + 8*rcx]
        mov cl, byte[r14 + rdi]
        shr r11, cl
        not r10
        and r11, r10
        mov rcx, qword[r14 + rdi - 10]
        mov qword[rsi - 8], rcx
        mov qword[rsi], r11
        add rdx, r9
        add rsi, 16
        add r14, 16
        jmp kdbg_LBB9_4
kdbg_LBB9_5:
        sar rdx, 28
        and qword[rax + rdx], 0
        mov rdi, qword[regs]
        push 1
        pop rsi
        call read_live
        test eax, eax
        je kdbg_LBB9_7
        and dword[pages], 0
kdbg_LBB9_7:
        pop rbx
        pop r14
        pop rbp
        ret
kdbg_LBB9_8:
        lea rdi, [kdbg_L_str_25]
        pop rbx
        pop r14
        pop rbp
        jmp log_line
begin:
        push rbp
        mov rbp, rsp
        and dword[pos], 0
        mov byte[line], 0
        pop rbp
        jmp append
put:
        push rbp
        mov rbp, rsp
        movsxd rcx, dword[pos]
        lea rax, [line]
        cmp rcx, 91
        jg kdbg_LBB11_2
        mov byte[rcx + rax], dil
        inc ecx
        mov dword[pos], ecx
kdbg_LBB11_2:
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
        lea r15, [kdbg_L_str_71]
kdbg_LBB12_1:
        cmp r14, -4
        je kdbg_LBB12_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp kdbg_LBB12_1
kdbg_LBB12_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
kdbg_LBB13_1:
        mov al, byte[rbx]
        test al, al
        je kdbg_LBB13_4
        cmp dword[pos], 91
        jg kdbg_LBB13_4
        inc rbx
        movsx edi, al
        call put
        jmp kdbg_LBB13_1
kdbg_LBB13_4:
        add rsp, 8
        pop rbx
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
        js kdbg_LBB14_12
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
        jb kdbg_LBB14_11
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne kdbg_LBB14_11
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
        jle kdbg_LBB14_11
        mov r14, rax
        xor r12d, r12d
kdbg_LBB14_5:
        lea rdx, [r14 + r12]
        mov rcx, r13
        sub rcx, r12
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB14_8
        mov rcx, r15
        sub rcx, r12
        cmp rax, rcx
        jg kdbg_LBB14_8
        test rax, rax
        setne cl
        cmp r15, r12
        setle dl
        or dl, cl
        je kdbg_LBB14_8
        add r12, rax
        test rax, rax
        jne kdbg_LBB14_5
        mov byte[r14 + r15], 0
        mov rax, qword[rbp - 48]
        mov qword[rax], r15
        mov r12, r14
        jmp kdbg_LBB14_11
kdbg_LBB14_8:
        mov rdi, r14
        call release
        xor r12d, r12d
kdbg_LBB14_11:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kdbg_LBB14_12:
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
kdbg_LBB15_1:
        sub rdx, 1
        jb kdbg_LBB15_3
        shl rax, 8
        movzx ecx, byte[rdi + rcx - 1]
        or rax, rcx
        mov rcx, rdx
        jmp kdbg_LBB15_1
kdbg_LBB15_3:
        pop rbp
        ret
load_map:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rsi, [rbp - 72]
        call read_owned
        test rax, rax
        je kdbg_LBB16_1
        mov r13, rax
        mov r15, qword[rbp - 72]
        add r15, rax
        xor ebx, ebx
        mov r12d, 9217
        mov r14, rax
kdbg_LBB16_3:
        cmp r14, r15
        jae kdbg_LBB16_11
        mov rdi, r14
        call spaces
        cmp byte[rax], 48
        jne kdbg_LBB16_6
        xor ecx, ecx
        cmp byte[rax + 1], 120
        sete cl
        add rbx, rcx
        jmp kdbg_LBB16_6
kdbg_LBB16_8:
        inc r14
kdbg_LBB16_6:
        movzx eax, byte[r14]
        cmp eax, 13
        ja kdbg_LBB16_8
        bt r12d, eax
        jae kdbg_LBB16_8
        cmp r14, r15
        setae cl
        test al, al
        setne al
        inc r14
        or al, cl
        jne kdbg_LBB16_3
        mov rdi, r13
        call release
        lea rdi, [kdbg_L_str_18]
        jmp kdbg_LBB16_54
kdbg_LBB16_1:
        lea rdi, [kdbg_L_str_17]
        jmp kdbg_LBB16_54
kdbg_LBB16_11:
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
        jle kdbg_LBB16_12
        mov qword[rbp - 56], rax
        push 4
        pop rax
        mov dword[rbp - 44], eax
        push 1
        pop r15
        mov qword[rbp - 64], r13
        mov rbx, r13
kdbg_LBB16_14:
        mov r14b, byte[rbx]
        movsxd r13, dword[rbp - 44]
        test r14b, r14b
        je kdbg_LBB16_15
        mov rdi, rbx
        call spaces
        mov r12, rax
kdbg_LBB16_18:
        inc rbx
        test r14b, r14b
        je kdbg_LBB16_23
        movzx eax, r14b
        cmp eax, 10
        je kdbg_LBB16_22
        cmp eax, 13
        je kdbg_LBB16_22
        mov r14b, byte[rbx]
        jmp kdbg_LBB16_18
kdbg_LBB16_22:
        mov byte[rbx - 1], 0
        jmp kdbg_LBB16_24
kdbg_LBB16_23:
        dec rbx
kdbg_LBB16_24:
        mov al, byte[r12]
        cmp al, 46
        jne kdbg_LBB16_32
        mov rax, r12
        inc rax
        mov cl, 46
        mov rdx, 4294967809
kdbg_LBB16_26:
        cmp cl, 32
        ja kdbg_LBB16_28
        movzx ecx, cl
        bt rdx, rcx
        jb kdbg_LBB16_29
kdbg_LBB16_28:
        mov cl, byte[rax]
        inc rax
        jmp kdbg_LBB16_26
kdbg_LBB16_32:
        test r15d, r15d
        mov r15d, 0
        je kdbg_LBB16_14
        push 1
        pop r15
        cmp al, 48
        jne kdbg_LBB16_14
        cmp byte[r12 + 1], 120
        jne kdbg_LBB16_14
        add r12, 2
        push -17
        pop rax
        xor r14d, r14d
kdbg_LBB16_36:
        movsx ecx, byte[r12]
        test ecx, ecx
        je kdbg_LBB16_42
        lea edx, [rcx - 48]
        cmp dl, 9
        ja kdbg_LBB16_39
        add ecx, -48
        jmp kdbg_LBB16_41
kdbg_LBB16_39:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja kdbg_LBB16_42
        add edx, -87
        mov ecx, edx
kdbg_LBB16_41:
        shl r14, 4
        mov ecx, ecx
        or r14, rcx
        inc r12
        inc eax
        jmp kdbg_LBB16_36
kdbg_LBB16_29:
        mov byte[rax - 1], 0
        mov rdi, r12
        lea rsi, [kdbg_L_str_20]
        call equal
        push 1
        pop r15
        test eax, eax
        jne kdbg_LBB16_14
        mov rdi, r12
        lea rsi, [kdbg_L_str_21]
        call equal
        test eax, eax
        jne kdbg_LBB16_14
        mov rdi, r12
        lea rsi, [kdbg_L_str_22]
        call equal
        mov r15d, eax
        jmp kdbg_LBB16_14
kdbg_LBB16_42:
        push 1
        pop r15
        cmp eax, -16
        jb kdbg_LBB16_14
        cmp cl, 32
        je kdbg_LBB16_45
        movzx eax, cl
        cmp eax, 9
        jne kdbg_LBB16_14
kdbg_LBB16_45:
        mov rdi, r12
        call spaces
        mov rcx, rax
        mov rsi, 4294967809
kdbg_LBB16_46:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja kdbg_LBB16_48
        bt rsi, rdx
        jb kdbg_LBB16_49
kdbg_LBB16_48:
        inc rcx
        jmp kdbg_LBB16_46
kdbg_LBB16_49:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r15
        je kdbg_LBB16_14
        lea ecx, [r13 + 1]
        mov dword[rbp - 44], ecx
        shl r13, 4
        mov rcx, qword[rbp - 56]
        mov qword[rcx + r13], rax
        mov qword[rcx + r13 + 8], r14
        jmp kdbg_LBB16_14
kdbg_LBB16_15:
        cmp dword[rbp - 44], 4
        jne kdbg_LBB16_51
        mov rdi, qword[rbp - 56]
        call release
        mov rdi, qword[rbp - 64]
        call release
        lea rdi, [kdbg_L_str_23]
        jmp kdbg_LBB16_54
kdbg_LBB16_12:
        mov rdi, r13
        call release
        lea rdi, [kdbg_L_str_19]
        jmp kdbg_LBB16_54
kdbg_LBB16_51:
        call builtins
        xor eax, eax
        lea rcx, [basic]
        mov rdx, qword[rbp - 56]
kdbg_LBB16_52:
        cmp rax, 64
        je kdbg_LBB16_53
        movups xmm0, dqword[rax + rcx]
        movups dqword[rdx + rax], xmm0
        add rax, 16
        jmp kdbg_LBB16_52
kdbg_LBB16_53:
        mov rax, qword[rbp - 64]
        mov qword[map], rax
        mov qword[symbols], rdx
        mov ebx, dword[rbp - 44]
        mov dword[map_end], ebx
        shl r13, 4
        and qword[rdx + r13], 0
        lea rdi, [kdbg_L_str_24]
        call begin
        add ebx, -4
        movsxd rdi, ebx
        call number
        lea rdi, [line]
kdbg_LBB16_54:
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
kdbg_LBB17_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je kdbg_LBB17_3
        cmp ecx, 9
        jne kdbg_LBB17_4
kdbg_LBB17_3:
        inc rax
        jmp kdbg_LBB17_1
kdbg_LBB17_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
kdbg_LBB18_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kdbg_LBB18_4
        cmp cl, dl
        jne kdbg_LBB18_4
        inc rax
        jmp kdbg_LBB18_1
kdbg_LBB18_4:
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
        jb kdbg_LBB19_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
kdbg_LBB19_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        movzx edi, dl
        pop rbx
        pop r14
        pop rbp
        jmp put
forget_regs:
        cmp qword[live_bytes], 0
        je kdbg_LBB20_2
        and qword[live_bytes], 0
        and dword[pages], 0
        mov rax, qword[entry]
        sub rax, qword[base]
        mov qword[offset], rax
        mov dword[code], 1
kdbg_LBB20_2:
        cmp byte[valid], 1
        jne kdbg_LBB20_4
        push rbp
        mov rbp, rsp
        mov rax, qword[symbols]
        movsxd rcx, dword[map_end]
        shl rcx, 4
        and qword[rax + rcx], 0
        pop rbp
kdbg_LBB20_4:
        mov byte[valid], 0
        ret
read_live:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 128
        mov ebx, esi
        mov r14, rdi
        mov rdx, qword[child]
        push 10
        pop rdi
        push 72
        pop rsi
        lea r8, [rbp - 144]
        mov rcx, r14
        call native_call
        lea rcx, [rax - 129]
        cmp rcx, -128
        jae kdbg_LBB21_1
        lea rdi, [kdbg_L_str_70]
        call log_line
        xor eax, eax
        jmp kdbg_LBB21_6
kdbg_LBB21_1:
        xor ecx, ecx
        lea rdx, [memory]
kdbg_LBB21_2:
        cmp rax, rcx
        je kdbg_LBB21_3
        mov sil, byte[rbp + rcx - 144]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kdbg_LBB21_2
kdbg_LBB21_3:
        sub r14, qword[base]
        mov qword[live_bytes], rax
        mov qword[offset], r14
        mov dword[code], ebx
        push 1
        pop rax
kdbg_LBB21_6:
        add rsp, 128
        pop rbx
        pop r14
        pop rbp
        ret
breakpoint:
        push rbp
        mov rbp, rsp
        lea rdx, [points+8]
        xor ecx, ecx
        push -1
        pop rax
kdbg_LBB22_1:
        cmp rcx, 256
        je kdbg_LBB22_6
        cmp dword[rdx], 0
        je kdbg_LBB22_4
        cmp qword[rdx - 8], rdi
        je kdbg_LBB22_5
kdbg_LBB22_4:
        inc rcx
        add rdx, 16
        jmp kdbg_LBB22_1
kdbg_LBB22_5:
        mov eax, ecx
kdbg_LBB22_6:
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
        ja kdbg_LBB23_2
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
        jmp kdbg_LBB23_4
kdbg_LBB23_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je kdbg_LBB23_3
        pop rbx
        pop r14
        pop rbp
        ret
kdbg_LBB23_3:
        mov al, 100
kdbg_LBB23_4:
        movsx edi, al
        pop rbx
        pop r14
        pop rbp
        jmp put
proceed:
        dec qword[proceed_left]
        mov rdx, qword[live_bytes]
        xor esi, esi
        mov rax, qword[regs]
        test rdx, rdx
        je kdbg_LBB24_26
        mov rcx, qword[offset]
        add rcx, qword[base]
        cmp rcx, rax
        jne kdbg_LBB24_26
        cmp edx, 15
        push 15
        pop rcx
        cmovb ecx, edx
        xor esi, esi
        lea rdi, [memory]
        xor edx, edx
kdbg_LBB24_3:
        cmp rcx, rdx
        je kdbg_LBB24_26
        mov r8b, byte[rdx + rdi]
        mov r9d, r8d
        and r9b, -16
        cmp r9b, 64
        je kdbg_LBB24_8
        mov r9d, r8d
        and r9b, -25
        cmp r9b, 38
        je kdbg_LBB24_8
        mov r9d, r8d
        and r9b, -4
        cmp r9b, 100
        je kdbg_LBB24_8
        and r8b, -2
        cmp r8b, -14
        jne kdbg_LBB24_9
kdbg_LBB24_8:
        inc rdx
        jmp kdbg_LBB24_3
kdbg_LBB24_9:
        mov r8b, byte[rdx + rdi]
        cmp r8b, -24
        jne kdbg_LBB24_11
        add edx, 5
        jmp kdbg_LBB24_25
kdbg_LBB24_11:
        lea r9d, [r8 + 32]
        cmp r9b, 2
        ja kdbg_LBB24_13
        add edx, 2
kdbg_LBB24_25:
        xor esi, esi
        cmp edx, ecx
        cmovbe esi, edx
kdbg_LBB24_26:
        mov ecx, esi
        add rax, rcx
        xor ecx, ecx
        test esi, esi
        setne cl
        lea edi, [rcx + 2*rcx + 79]
        push 1
        pop rsi
        cmovne rsi, rax
        jmp trace
kdbg_LBB24_13:
        lea r9, [rdx + 1]
        mov r10d, r8d
        and r10b, -4
        cmp r10b, -92
        setne r10b
        lea r11d, [r8 + 86]
        cmp r11b, 6
        setae r11b
        test r10b, r11b
        jne kdbg_LBB24_15
        mov esi, r9d
        jmp kdbg_LBB24_26
kdbg_LBB24_15:
        cmp r8b, -1
        setne r8b
        cmp r9d, ecx
        setae r9b
        or r9b, r8b
        jne kdbg_LBB24_26
        movzx r8d, byte[rdx + rdi + 1]
        mov r9d, r8d
        and r9d, 56
        cmp r9d, 16
        jne kdbg_LBB24_26
        push rbp
        mov rbp, rsp
        push rbx
        mov r9d, r8d
        shr r9d, 6
        mov r10d, r8d
        and r10d, 7
        cmp r9d, 3
        setne r11b
        cmp r10d, 4
        sete bl
        test r11b, bl
        pop rbx
        pop rbp
        je kdbg_LBB24_18
        lea r10, [rcx - 2]
        cmp r10d, edx
        je kdbg_LBB24_26
        lea esi, [rdx + 3]
        movzx r10d, byte[rdx + rdi + 2]
        and r10d, 7
        jmp kdbg_LBB24_21
kdbg_LBB24_18:
        add rdx, 2
        mov esi, edx
kdbg_LBB24_21:
        xor edx, edx
        cmp r9d, 1
        sete dl
        add edx, esi
        cmp r9d, 2
        je kdbg_LBB24_24
        cmp r8b, 63
        ja kdbg_LBB24_25
        cmp r10d, 5
        jne kdbg_LBB24_25
kdbg_LBB24_24:
        add edx, 4
        jmp kdbg_LBB24_25
trace:
        push rbp
        mov rbp, rsp
        mov r8, rsi
        and dword[until], 0
        xor edx, edx
        lea rsi, [points]
        lea rax, [until]
        xor ecx, ecx
kdbg_LBB25_1:
        mov r9d, ecx
        cmp rdx, 4096
        je kdbg_LBB25_2
        cmp dword[rdx + rsi + 8], 0
        je kdbg_LBB25_6
        mov r10, qword[rdx + rsi]
        inc ecx
        mov dword[until], ecx
        mov qword[rax + 8*r9 + 8], r10
kdbg_LBB25_6:
        add rdx, 16
        jmp kdbg_LBB25_1
kdbg_LBB25_2:
        test ecx, ecx
        je kdbg_LBB25_3
        xor edx, edx
        cmp edi, 79
        mov esi, r8d
        cmovne esi, edx
        mov dword[until+4], esi
        push 85
        pop rdx
        cmp edi, 82
        jne kdbg_LBB25_9
        inc ecx
        mov dword[until], ecx
        lea rax, [until]
        mov qword[rax + 8*r9 + 8], r8
kdbg_LBB25_9:
        mov r8, rax
        jmp kdbg_LBB25_10
kdbg_LBB25_3:
        mov edx, edi
kdbg_LBB25_10:
        mov esi, edx
        mov rdx, qword[child]
        push 10
        pop rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js kdbg_LBB25_12
        call save_regs
        mov dword[state], 4
        pop rbp
        ret
kdbg_LBB25_12:
        and qword[proceed_left], 0
        lea rdi, [kdbg_L_str_133]
        pop rbp
        jmp log_line
save_regs:
        push rbp
        mov rbp, rsp
        cmp byte[valid], 1
        jne kdbg_LBB26_4
        xor eax, eax
        lea rcx, [regs]
        lea rdx, [last]
kdbg_LBB26_2:
        cmp rax, 144
        je kdbg_LBB26_3
        mov rsi, qword[rax + rcx]
        mov qword[rax + rdx], rsi
        add rax, 8
        jmp kdbg_LBB26_2
kdbg_LBB26_3:
        mov byte[changed], 1
kdbg_LBB26_4:
        pop rbp
        jmp forget_regs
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
        je kdbg_LBB27_2
        cmp ebx, 2
        lea rax, [kdbg_L_str_137]
        lea rdi, [kdbg_L_str_138]
        cmove rdi, rax
        call log_line
kdbg_LBB27_2:
        xor eax, eax
        test ebx, ebx
        sete al
        add rsp, 8
        pop rbx
        pop rbp
        ret
control:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rdx, qword[child]
        test rdx, rdx
        je kdbg_LBB28_1
        mov eax, dword[state]
        cmp eax, 3
        jne kdbg_LBB28_5
        lea rdi, [kdbg_L_str_270]
        jmp kdbg_LBB28_2
kdbg_LBB28_1:
        lea rdi, [kdbg_L_str_134]
kdbg_LBB28_2:
        pop rbx
        pop r14
        pop rbp
        jmp log_line
kdbg_LBB28_5:
        mov ebx, esi
        mov r14d, edi
        cmp edi, 5
        jne kdbg_LBB28_11
        cmp eax, 1
        jne kdbg_LBB28_20
        push 8
        pop rcx
        lea rax, [points]
kdbg_LBB28_8:
        lea rsi, [rcx + 16]
        cmp rsi, 4120
        je kdbg_LBB28_11
        cmp dword[rcx + rax], 0
        mov rcx, rsi
        je kdbg_LBB28_8
        push 85
        pop rdi
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp trace
kdbg_LBB28_11:
        mov ecx, r14d
        push 10
        pop rdi
        push 62
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB28_12
        and qword[proceed_left], 0
        cmp r14d, 4
        jne kdbg_LBB28_15
        mov dword[state], 1
        call snapshot
        lea rdi, [kdbg_L_str_72]
        jmp kdbg_LBB28_2
kdbg_LBB28_20:
        lea rdi, [kdbg_L_str_135]
        jmp kdbg_LBB28_2
kdbg_LBB28_12:
        lea rdi, [kdbg_L_str_271]
        jmp kdbg_LBB28_2
kdbg_LBB28_15:
        call save_regs
        cmp r14d, 8
        je kdbg_LBB28_18
        cmp r14d, 3
        jne kdbg_LBB28_19
        and qword[child], 0
        and dword[state], 0
        lea rdi, [kdbg_L_str_272]
        jmp kdbg_LBB28_2
kdbg_LBB28_18:
        mov dword[restarting], ebx
        mov dword[state], 3
        pop rbx
        pop r14
        pop rbp
        ret
kdbg_LBB28_19:
        mov dword[state], 2
        lea rdi, [kdbg_L_str_273]
        jmp kdbg_LBB28_2
inspect:
        cmp dword[state], 1
        jne kdbg_LBB29_11
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        mov rcx, qword[base]
        mov rax, qword[offset]
        add rax, rcx
        mov qword[rbp - 16], rax
        mov dl, byte[rdi]
        test dl, dl
        jne kdbg_LBB29_5
        cmp qword[live_bytes], 0
        je kdbg_LBB29_5
        cmp ebx, dword[code]
        jne kdbg_LBB29_5
        add rcx, qword[following]
        mov qword[rbp - 16], rcx
        mov rax, rcx
        jmp kdbg_LBB29_8
kdbg_LBB29_11:
        lea rdi, [kdbg_L_str_135]
        jmp log_line
kdbg_LBB29_5:
        test dl, dl
        je kdbg_LBB29_8
        lea rsi, [rbp - 16]
        call expression
        test eax, eax
        je kdbg_LBB29_10
        mov rax, qword[rbp - 16]
kdbg_LBB29_8:
        mov rdi, rax
        mov esi, ebx
        call read_live
        test eax, eax
        je kdbg_LBB29_10
        and dword[pages], 0
kdbg_LBB29_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
point_info:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea rdi, [kdbg_L_str_267]
        call begin
        movsxd rbx, ebx
        push 2
        pop rsi
        mov rdi, rbx
        call hex
        shl rbx, 4
        lea r14, [points]
        cmp dword[rbx + r14 + 8], 0
        lea rax, [kdbg_L_str_269]
        lea rdi, [kdbg_L_str_268]
        cmove rdi, rax
        call append
        mov rdi, qword[rbx + r14]
        push 16
        pop rsi
        call hex
        lea rdi, [line]
        pop rbx
        pop r14
        pop rbp
        jmp log_line
kdbg_L_str:
        db 83,117,110,83,121,115,32,68,101,98,117,103,103,101,114,32,118,101,114,32,48,46,48,49,43,32,32,32,32,75,111,108,68,98,103,32,32,32,32,120,56,54,45,54,52,0
kdbg_L_str_1:
        db 84,121,112,101,32,104,101,108,112,32,102,111,114,32,99,111,109,109,97,110,100,115,46,32,85,115,101,32,108,111,97,100,32,60,112,97,116,104,62,32,91,97,114,103,117,109,101,110,116,115,93,32,116,111,32,115,116,97,114,116,32,115,117,115,112,101,110,100,101,100,46,0
kdbg_L_str_2:
        db 1 dup 0
kdbg_L_str_3:
        db 98,97,115,101,0
kdbg_L_str_4:
        db 101,110,116,114,121,0
kdbg_L_str_5:
        db 115,105,122,101,0
kdbg_L_str_6:
        db 36,0
kdbg_L_str_7:
        db 80,114,111,103,114,97,109,32,105,115,32,97,108,114,101,97,100,121,32,108,111,97,100,101,100,46,32,85,115,101,32,34,116,101,114,109,105,110,97,116,101,34,32,111,114,32,34,100,101,116,97,99,104,34,32,99,111,109,109,97,110,100,115,0
kdbg_L_str_8:
        db 108,111,97,100,32,60,112,97,116,104,62,32,91,97,114,103,117,109,101,110,116,115,93,0
kdbg_L_str_9:
        db 67,97,110,110,111,116,32,108,111,97,100,32,112,114,111,103,114,97,109,46,32,67,104,101,99,107,32,112,97,116,104,32,97,110,100,32,110,97,116,105,118,101,32,101,120,101,99,117,116,97,98,108,101,32,104,101,97,100,101,114,46,0
kdbg_L_str_10:
        db 80,114,111,103,114,97,109,32,108,111,97,100,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,33,32,80,73,68,61,37,52,88,46,32,85,115,101,32,34,103,34,32,116,111,32,114,117,110,46,0
kdbg_L_str_11:
        db 80,114,111,118,105,100,101,32,97,32,102,105,108,101,32,112,97,116,104,46,0
kdbg_L_str_12:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,109,97,103,101,32,40,101,109,112,116,121,44,32,109,105,115,115,105,110,103,32,111,114,32,108,97,114,103,101,114,32,116,104,97,110,32,54,52,32,77,105,66,41,46,0
kdbg_L_str_13:
        db 76,111,97,100,101,100,32,0
kdbg_L_str_14:
        db 73,110,118,97,108,105,100,32,75,54,52,65,80,80,48,49,32,104,101,97,100,101,114,32,111,114,32,101,110,116,114,121,32,111,102,102,115,101,116,46,0
kdbg_L_str_15:
        db 46,109,97,112,0
kdbg_L_str_16:
        db 46,100,98,103,0
kdbg_L_str_17:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,54,52,32,77,105,66,41,46,0
kdbg_L_str_18:
        db 73,110,118,97,108,105,100,32,109,97,112,32,102,105,108,101,46,0
kdbg_L_str_19:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,32,102,111,114,32,115,121,109,98,111,108,115,46,0
kdbg_L_str_20:
        db 46,116,101,120,116,0
kdbg_L_str_21:
        db 46,100,97,116,97,0
kdbg_L_str_22:
        db 46,98,115,115,0
kdbg_L_str_23:
        db 78,111,32,115,121,109,98,111,108,115,32,102,111,117,110,100,46,0
kdbg_L_str_24:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
kdbg_L_str_25:
        db 82,101,103,105,115,116,101,114,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
        align 16
names:
        dq kdbg_L_str_26
        dq kdbg_L_str_27
        dq kdbg_L_str_28
        dq kdbg_L_str_29
        dq kdbg_L_str_30
        dq kdbg_L_str_31
        dq kdbg_L_str_32
        dq kdbg_L_str_33
        dq kdbg_L_str_34
        dq kdbg_L_str_35
        dq kdbg_L_str_36
        dq kdbg_L_str_37
        dq kdbg_L_str_38
        dq kdbg_L_str_39
        dq kdbg_L_str_40
        dq kdbg_L_str_41
        dq kdbg_L_str_42
        dq kdbg_L_str_43
kdbg_L_str_26:
        db 114,105,112,0
kdbg_L_str_27:
        db 114,115,112,0
kdbg_L_str_28:
        db 114,102,108,97,103,115,0
kdbg_L_str_29:
        db 114,97,120,0
kdbg_L_str_30:
        db 114,98,120,0
kdbg_L_str_31:
        db 114,99,120,0
kdbg_L_str_32:
        db 114,100,120,0
kdbg_L_str_33:
        db 114,115,105,0
kdbg_L_str_34:
        db 114,100,105,0
kdbg_L_str_35:
        db 114,98,112,0
kdbg_L_str_36:
        db 114,56,0
kdbg_L_str_37:
        db 114,57,0
kdbg_L_str_38:
        db 114,49,48,0
kdbg_L_str_39:
        db 114,49,49,0
kdbg_L_str_40:
        db 114,49,50,0
kdbg_L_str_41:
        db 114,49,51,0
kdbg_L_str_42:
        db 114,49,52,0
kdbg_L_str_43:
        db 114,49,53,0
kdbg_L_str_44:
        db 97,108,0
kdbg_L_str_45:
        db 98,108,0
kdbg_L_str_46:
        db 99,108,0
kdbg_L_str_47:
        db 100,108,0
kdbg_L_str_48:
        db 97,104,0
kdbg_L_str_49:
        db 98,104,0
kdbg_L_str_50:
        db 99,104,0
kdbg_L_str_51:
        db 100,104,0
kdbg_L_str_52:
        db 97,120,0
kdbg_L_str_53:
        db 98,120,0
kdbg_L_str_54:
        db 99,120,0
kdbg_L_str_55:
        db 100,120,0
kdbg_L_str_56:
        db 115,105,0
kdbg_L_str_57:
        db 100,105,0
kdbg_L_str_58:
        db 98,112,0
kdbg_L_str_59:
        db 115,112,0
kdbg_L_str_60:
        db 101,97,120,0
kdbg_L_str_61:
        db 101,98,120,0
kdbg_L_str_62:
        db 101,99,120,0
kdbg_L_str_63:
        db 101,100,120,0
kdbg_L_str_64:
        db 101,115,105,0
kdbg_L_str_65:
        db 101,100,105,0
kdbg_L_str_66:
        db 101,98,112,0
kdbg_L_str_67:
        db 101,115,112,0
kdbg_L_str_68:
        db 101,105,112,0
        align 16
aliases:
        dq kdbg_L_str_44
        db 3
        db 8
        db 0
        db 5 dup 0
        dq kdbg_L_str_45
        db 4
        db 8
        db 0
        db 5 dup 0
        dq kdbg_L_str_46
        db 5
        db 8
        db 0
        db 5 dup 0
        dq kdbg_L_str_47
        db 6
        db 8
        db 0
        db 5 dup 0
        dq kdbg_L_str_48
        db 3
        db 8
        db 8
        db 5 dup 0
        dq kdbg_L_str_49
        db 4
        db 8
        db 8
        db 5 dup 0
        dq kdbg_L_str_50
        db 5
        db 8
        db 8
        db 5 dup 0
        dq kdbg_L_str_51
        db 6
        db 8
        db 8
        db 5 dup 0
        dq kdbg_L_str_52
        db 3
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_53
        db 4
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_54
        db 5
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_55
        db 6
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_56
        db 7
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_57
        db 8
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_58
        db 9
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_59
        db 1
        db 16
        db 0
        db 5 dup 0
        dq kdbg_L_str_60
        db 3
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_61
        db 4
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_62
        db 5
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_63
        db 6
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_64
        db 7
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_65
        db 8
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_66
        db 9
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_67
        db 1
        db 32
        db 0
        db 5 dup 0
        dq kdbg_L_str_68
        db 0
        db 32
        db 0
        db 5 dup 0
kdbg_L_str_70:
        db 67,97,110,110,111,116,32,114,101,97,100,32,112,114,111,99,101,115,115,32,109,101,109,111,114,121,32,97,116,32,116,104,105,115,32,97,100,100,114,101,115,115,46,0
kdbg_L_str_71:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
kdbg_L_str_72:
        db 83,117,115,112,101,110,100,101,100,0
kdbg_L_str_73:
        db 82,117,110,110,105,110,103,0
kdbg_L_str_74:
        db 83,116,101,112,112,105,110,103,0
kdbg_L_str_75:
        db 84,101,114,109,105,110,97,116,105,110,103,0
kdbg_L_str_76:
        db 78,111,32,112,114,111,103,114,97,109,32,108,111,97,100,101,100,0
kdbg_L_str_77:
        db 80,73,68,32,0
kdbg_L_str_78:
        db 32,32,0
kdbg_L_str_79:
        db 45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,0
kdbg_L_str_80:
        db 76,73,86,69,32,32,32,32,68,73,83,65,83,83,69,77,66,76,89,0
kdbg_L_str_81:
        db 76,73,86,69,32,32,32,32,68,65,84,65,0
kdbg_L_str_82:
        db 73,77,65,71,69,32,32,32,68,73,83,65,83,83,69,77,66,76,89,0
kdbg_L_str_83:
        db 73,77,65,71,69,32,32,32,68,65,84,65,0
kdbg_L_str_84:
        db 69,110,116,114,121,32,0
kdbg_L_str_85:
        db 32,32,32,83,105,122,101,32,0
kdbg_L_str_86:
        db 42,0
kdbg_L_str_87:
        db 83,104,105,102,116,43,80,103,68,110,0
kdbg_L_str_88:
        db 62,0
kdbg_L_str_89:
        db 115,121,115,99,97,108,108,0
kdbg_L_str_90:
        db 114,101,116,0
kdbg_L_str_91:
        db 110,111,112,0
kdbg_L_str_92:
        db 99,108,100,0
kdbg_L_str_93:
        db 108,101,97,118,101,0
kdbg_L_str_94:
        db 112,117,115,104,32,0
kdbg_L_str_95:
        db 112,111,112,32,0
kdbg_L_str_96:
        db 109,111,118,32,0
kdbg_L_str_97:
        db 44,32,0
kdbg_L_str_98:
        db 99,97,108,108,32,0
kdbg_L_str_99:
        db 106,109,112,32,0
        align 4
instruction.branch.rel:
        dd kdbg_L_str_100-instruction.branch.rel
        dd kdbg_L_str_101-instruction.branch.rel
        dd kdbg_L_str_102-instruction.branch.rel
        dd kdbg_L_str_103-instruction.branch.rel
        dd kdbg_L_str_104-instruction.branch.rel
        dd kdbg_L_str_105-instruction.branch.rel
        dd kdbg_L_str_106-instruction.branch.rel
        dd kdbg_L_str_107-instruction.branch.rel
        dd kdbg_L_str_108-instruction.branch.rel
        dd kdbg_L_str_109-instruction.branch.rel
        dd kdbg_L_str_110-instruction.branch.rel
        dd kdbg_L_str_111-instruction.branch.rel
        dd kdbg_L_str_112-instruction.branch.rel
        dd kdbg_L_str_113-instruction.branch.rel
        dd kdbg_L_str_114-instruction.branch.rel
        dd kdbg_L_str_115-instruction.branch.rel
kdbg_L_str_100:
        db 106,111,0
kdbg_L_str_101:
        db 106,110,111,0
kdbg_L_str_102:
        db 106,98,0
kdbg_L_str_103:
        db 106,97,101,0
kdbg_L_str_104:
        db 106,101,0
kdbg_L_str_105:
        db 106,110,101,0
kdbg_L_str_106:
        db 106,98,101,0
kdbg_L_str_107:
        db 106,97,0
kdbg_L_str_108:
        db 106,115,0
kdbg_L_str_109:
        db 106,110,115,0
kdbg_L_str_110:
        db 106,112,0
kdbg_L_str_111:
        db 106,110,112,0
kdbg_L_str_112:
        db 106,108,0
kdbg_L_str_113:
        db 106,103,101,0
kdbg_L_str_114:
        db 106,108,101,0
kdbg_L_str_115:
        db 106,103,0
kdbg_L_str_116:
        db 106,109,112,0
kdbg_L_str_117:
        db 108,101,97,32,0
kdbg_L_str_118:
        db 44,32,91,0
kdbg_L_str_119:
        db 116,101,115,116,32,0
kdbg_L_str_120:
        db 97,100,100,32,0
kdbg_L_str_121:
        db 115,117,98,32,0
kdbg_L_str_122:
        db 99,109,112,32,0
kdbg_L_str_123:
        db 120,111,114,32,0
        align 4
instruction.alu.rel:
        dd kdbg_L_str_120-instruction.alu.rel
        dd kdbg_L_str_124-instruction.alu.rel
        dd kdbg_L_str_125-instruction.alu.rel
        dd kdbg_L_str_126-instruction.alu.rel
        dd kdbg_L_str_127-instruction.alu.rel
        dd kdbg_L_str_121-instruction.alu.rel
        dd kdbg_L_str_123-instruction.alu.rel
        dd kdbg_L_str_122-instruction.alu.rel
kdbg_L_str_124:
        db 111,114,32,0
kdbg_L_str_125:
        db 97,100,99,32,0
kdbg_L_str_126:
        db 115,98,98,32,0
kdbg_L_str_127:
        db 97,110,100,32,0
kdbg_L_str_128:
        db 100,98,32,0
        align 16
reg_name.names:
        db 97,120,99,120,100,120,98,120,115,112,98,112,115,105,100,105,0
kdbg_L_str_129:
        db 72,105,116,32,66,80,32,0
kdbg_L_str_130:
        db 32,97,116,32,0
kdbg_L_str_131:
        db 83,116,101,112,32,99,111,109,112,108,101,116,101,46,0
kdbg_L_str_132:
        db 80,114,111,103,114,97,109,32,116,101,114,109,105,110,97,116,101,100,46,0
kdbg_L_str_133:
        db 67,97,110,110,111,116,32,116,114,97,99,101,32,109,97,105,110,32,116,104,114,101,97,100,32,97,116,32,116,104,105,115,32,97,100,100,114,101,115,115,46,0
kdbg_L_str_134:
        db 78,111,32,112,114,111,103,114,97,109,32,108,111,97,100,101,100,46,32,85,115,101,32,34,108,111,97,100,34,32,99,111,109,109,97,110,100,46,0
kdbg_L_str_135:
        db 80,114,111,103,114,97,109,32,105,115,32,114,117,110,110,105,110,103,0
kdbg_L_str_136:
        db 73,110,118,97,108,105,100,32,115,116,101,112,32,99,111,117,110,116,46,0
kdbg_L_str_137:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,46,0
kdbg_L_str_138:
        db 69,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,101,114,114,111,114,32,111,114,32,117,110,107,110,111,119,110,32,115,121,109,98,111,108,46,0
kdbg_L_str_139:
        db 62,32,0
kdbg_L_str_140:
        db 67,97,110,110,111,116,32,101,120,116,101,110,100,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,46,0
kdbg_L_str_141:
        db 104,101,108,112,0
kdbg_L_str_142:
        db 104,0
kdbg_L_str_143:
        db 69,120,112,101,99,116,101,100,32,111,110,101,32,104,101,108,112,32,116,111,112,105,99,46,0
kdbg_L_str_144:
        db 98,100,0
kdbg_L_str_145:
        db 98,101,0
kdbg_L_str_146:
        db 98,99,0
kdbg_L_str_147:
        db 108,111,97,100,0
kdbg_L_str_148:
        db 100,111,108,111,97,100,0
kdbg_L_str_149:
        db 47,80,82,79,71,82,65,77,83,47,83,67,65,78,67,79,68,69,46,66,73,78,0
kdbg_L_str_150:
        db 114,101,108,111,97,100,0
kdbg_L_str_151:
        db 100,101,116,97,99,104,0
kdbg_L_str_152:
        db 115,116,111,112,0
kdbg_L_str_153:
        db 116,101,114,109,105,110,97,116,101,0
kdbg_L_str_154:
        db 115,0
kdbg_L_str_155:
        db 112,0
kdbg_L_str_156:
        db 106,0
kdbg_L_str_157:
        db 103,0
kdbg_L_str_158:
        db 108,111,97,100,45,115,121,109,98,111,108,115,0
kdbg_L_str_159:
        db 114,0
kdbg_L_str_160:
        db 113,117,105,116,0
kdbg_L_str_161:
        db 101,120,105,116,0
kdbg_L_str_162:
        db 100,0
kdbg_L_str_163:
        db 117,0
kdbg_L_str_164:
        db 63,0
kdbg_L_str_165:
        db 112,115,0
kdbg_L_str_166:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,46,0
kdbg_L_str_167:
        db 76,105,115,116,32,111,102,32,107,110,111,119,110,32,99,111,109,109,97,110,100,32,103,114,111,117,112,115,58,0
kdbg_L_str_168:
        db 34,104,101,108,112,32,99,111,110,116,114,111,108,34,32,32,32,32,32,45,32,100,105,115,112,108,97,121,32,108,105,115,116,32,111,102,32,99,111,110,116,114,111,108,32,99,111,109,109,97,110,100,115,0
kdbg_L_str_169:
        db 34,104,101,108,112,32,100,97,116,97,34,32,32,32,32,32,32,32,32,45,32,100,105,115,112,108,97,121,32,108,105,115,116,32,111,102,32,99,111,109,109,97,110,100,115,32,99,111,110,99,101,114,110,105,110,103,32,100,97,116,97,0
kdbg_L_str_170:
        db 34,104,101,108,112,32,98,114,101,97,107,112,111,105,110,116,115,34,32,45,32,100,105,115,112,108,97,121,32,108,105,115,116,32,111,102,32,99,111,109,109,97,110,100,115,32,99,111,110,99,101,114,110,105,110,103,32,98,114,101,97,107,112,111,105,110,116,115,0
kdbg_L_str_171:
        db 104,101,108,112,32,60,99,111,109,109,97,110,100,62,32,115,104,111,119,115,32,115,121,110,116,97,120,46,32,83,104,105,102,116,43,80,103,85,112,47,80,103,68,110,32,115,99,114,111,108,108,115,32,111,117,116,112,117,116,46,0
kdbg_L_str_172:
        db 80,103,85,112,47,80,103,68,110,32,112,97,103,101,115,32,109,101,109,111,114,121,46,32,70,55,32,115,116,101,112,115,32,105,110,116,111,32,97,32,99,97,108,108,46,32,70,56,32,115,116,101,112,115,32,111,118,101,114,32,105,116,46,0
kdbg_L_str_173:
        db 99,111,110,116,114,111,108,0
kdbg_L_str_174:
        db 76,105,115,116,32,111,102,32,99,111,110,116,114,111,108,32,99,111,109,109,97,110,100,115,58,0
kdbg_L_str_175:
        db 104,32,61,32,104,101,108,112,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,104,101,108,112,0
kdbg_L_str_176:
        db 101,120,105,116,47,113,117,105,116,32,32,32,32,32,32,32,32,32,32,32,32,45,32,101,120,105,116,32,102,114,111,109,32,100,101,98,117,103,103,101,114,0
kdbg_L_str_177:
        db 108,111,97,100,32,60,110,97,109,101,62,32,91,112,97,114,97,109,115,93,32,45,32,108,111,97,100,32,112,114,111,103,114,97,109,32,102,111,114,32,100,101,98,117,103,103,105,110,103,0
kdbg_L_str_178:
        db 100,111,108,111,97,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,108,111,97,100,32,116,104,101,32,115,99,97,110,32,99,111,100,101,32,101,120,97,109,112,108,101,0
kdbg_L_str_179:
        db 114,101,108,111,97,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,114,101,108,111,97,100,32,100,101,98,117,103,103,105,110,103,32,112,114,111,103,114,97,109,0
kdbg_L_str_180:
        db 108,111,97,100,45,115,121,109,98,111,108,115,32,60,110,97,109,101,62,32,32,45,32,108,111,97,100,32,105,110,102,111,114,109,97,116,105,111,110,32,111,110,32,115,121,109,98,111,108,115,32,102,111,114,32,112,114,111,103,114,97,109,0
kdbg_L_str_181:
        db 116,101,114,109,105,110,97,116,101,32,32,32,32,32,32,32,32,32,32,32,32,45,32,116,101,114,109,105,110,97,116,101,32,108,111,97,100,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_182:
        db 100,101,116,97,99,104,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,100,101,116,97,99,104,32,102,114,111,109,32,100,101,98,117,103,103,105,110,103,32,112,114,111,103,114,97,109,0
kdbg_L_str_183:
        db 115,116,111,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,115,117,115,112,101,110,100,32,101,120,101,99,117,116,105,111,110,32,111,102,32,100,101,98,117,103,103,105,110,103,32,112,114,111,103,114,97,109,0
kdbg_L_str_184:
        db 103,32,91,60,101,120,112,114,101,115,115,105,111,110,62,93,32,32,32,32,32,45,32,103,111,32,111,110,32,40,114,101,115,117,109,101,32,101,120,101,99,117,116,105,111,110,32,111,102,32,100,101,98,117,103,103,105,110,103,32,112,114,111,103,114,97,109,41,0
kdbg_L_str_185:
        db 115,32,91,60,110,117,109,62,93,32,32,32,32,32,32,32,32,32,32,32,32,45,32,112,114,111,103,114,97,109,32,115,116,101,112,44,32,97,108,115,111,32,60,70,55,62,0
kdbg_L_str_186:
        db 112,32,91,60,110,117,109,62,93,32,32,32,32,32,32,32,32,32,32,32,32,45,32,112,114,111,103,114,97,109,32,119,105,100,101,32,115,116,101,112,44,32,97,108,115,111,32,60,70,56,62,0
kdbg_L_str_187:
        db 100,97,116,97,0
kdbg_L_str_188:
        db 76,105,115,116,32,111,102,32,100,97,116,97,32,99,111,109,109,97,110,100,115,58,0
kdbg_L_str_189:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,32,32,32,45,32,99,97,108,99,117,108,97,116,101,32,118,97,108,117,101,32,111,102,32,101,120,112,114,101,115,115,105,111,110,0
kdbg_L_str_190:
        db 100,32,91,60,101,120,112,114,101,115,115,105,111,110,62,93,32,32,32,32,32,45,32,100,117,109,112,32,100,97,116,97,32,97,116,32,103,105,118,101,110,32,97,100,100,114,101,115,115,0
kdbg_L_str_191:
        db 114,32,60,114,101,103,105,115,116,101,114,62,32,60,101,120,112,114,101,115,115,105,111,110,62,32,111,114,0
kdbg_L_str_192:
        db 114,32,60,114,101,103,105,115,116,101,114,62,61,60,101,120,112,114,101,115,115,105,111,110,62,32,45,32,115,101,116,32,114,101,103,105,115,116,101,114,32,118,97,108,117,101,0
kdbg_L_str_193:
        db 106,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,32,32,32,45,32,109,111,118,101,32,116,104,101,32,99,117,114,114,101,110,116,32,118,105,101,119,0
kdbg_L_str_194:
        db 117,32,91,60,101,120,112,114,101,115,115,105,111,110,62,93,32,32,32,32,32,45,32,100,105,115,97,115,115,101,109,98,108,101,32,120,56,54,45,54,52,32,105,110,115,116,114,117,99,116,105,111,110,115,0
kdbg_L_str_195:
        db 112,115,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,108,105,115,116,32,112,114,111,99,101,115,115,101,115,0
kdbg_L_str_196:
        db 98,114,101,97,107,112,111,105,110,116,115,0
kdbg_L_str_197:
        db 76,105,115,116,32,111,102,32,98,114,101,97,107,112,111,105,110,116,115,32,99,111,109,109,97,110,100,115,58,0
kdbg_L_str_198:
        db 98,112,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,32,32,45,32,115,101,116,32,98,114,101,97,107,112,111,105,110,116,32,111,110,32,101,120,101,99,117,116,105,111,110,0
kdbg_L_str_199:
        db 98,108,32,91,60,110,117,109,98,101,114,62,93,32,32,32,32,32,32,32,32,45,32,98,114,101,97,107,112,111,105,110,116,40,115,41,32,105,110,102,111,0
kdbg_L_str_200:
        db 98,99,32,60,110,117,109,98,101,114,62,46,46,46,32,32,32,32,32,32,32,45,32,99,108,101,97,114,32,98,114,101,97,107,112,111,105,110,116,0
kdbg_L_str_201:
        db 98,100,32,60,110,117,109,98,101,114,62,46,46,46,32,32,32,32,32,32,32,45,32,100,105,115,97,98,108,101,32,98,114,101,97,107,112,111,105,110,116,0
kdbg_L_str_202:
        db 98,101,32,60,110,117,109,98,101,114,62,46,46,46,32,32,32,32,32,32,32,45,32,101,110,97,98,108,101,32,98,114,101,97,107,112,111,105,110,116,0
kdbg_L_str_203:
        db 72,101,108,112,32,111,110,32,115,112,101,99,105,102,105,101,100,32,102,117,110,99,116,105,111,110,0
kdbg_L_str_204:
        db 85,115,97,103,101,58,32,104,32,111,114,32,104,101,108,112,32,91,103,114,111,117,112,32,124,32,99,111,109,109,97,110,100,93,0
kdbg_L_str_205:
        db 81,117,105,116,32,102,114,111,109,32,100,101,98,117,103,103,101,114,0
kdbg_L_str_206:
        db 85,115,97,103,101,58,32,113,117,105,116,0
kdbg_L_str_207:
        db 69,120,105,116,32,102,114,111,109,32,100,101,98,117,103,103,101,114,0
kdbg_L_str_208:
        db 85,115,97,103,101,58,32,101,120,105,116,0
kdbg_L_str_209:
        db 76,111,97,100,32,112,114,111,103,114,97,109,32,102,111,114,32,100,101,98,117,103,103,105,110,103,0
kdbg_L_str_210:
        db 85,115,97,103,101,58,32,108,111,97,100,32,60,112,114,111,103,114,97,109,45,110,97,109,101,62,32,91,112,97,114,97,109,101,116,101,114,115,93,0
kdbg_L_str_211:
        db 82,101,108,111,97,100,32,100,101,98,117,103,103,105,110,103,32,112,114,111,103,114,97,109,32,40,114,101,115,116,97,114,116,32,100,101,98,117,103,32,115,101,115,115,105,111,110,41,0
kdbg_L_str_212:
        db 85,115,97,103,101,58,32,114,101,108,111,97,100,0
kdbg_L_str_213:
        db 84,101,114,109,105,110,97,116,101,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_214:
        db 85,115,97,103,101,58,32,116,101,114,109,105,110,97,116,101,0
kdbg_L_str_215:
        db 68,101,116,97,99,104,32,102,114,111,109,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_216:
        db 85,115,97,103,101,58,32,100,101,116,97,99,104,0
kdbg_L_str_217:
        db 83,117,115,112,101,110,100,32,101,120,101,99,117,116,105,111,110,32,111,102,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_218:
        db 85,115,97,103,101,58,32,115,116,111,112,0
kdbg_L_str_219:
        db 71,111,32,40,114,101,115,117,109,101,32,101,120,101,99,117,116,105,111,110,32,111,102,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,41,0
kdbg_L_str_220:
        db 85,115,97,103,101,58,32,103,0
kdbg_L_str_221:
        db 32,32,32,111,114,58,32,103,32,60,101,120,112,114,101,115,115,105,111,110,62,32,45,32,119,97,105,116,32,117,110,116,105,108,32,115,112,101,99,105,102,105,101,100,32,97,100,100,114,101,115,115,32,105,115,32,114,101,97,99,104,101,100,0
kdbg_L_str_222:
        db 77,97,107,101,32,115,116,101,112,32,105,110,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_223:
        db 85,115,97,103,101,58,32,115,32,91,60,110,117,109,98,101,114,62,93,0
kdbg_L_str_224:
        db 77,97,107,101,32,119,105,100,101,32,115,116,101,112,32,105,110,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,32,40,115,116,101,112,32,111,118,101,114,32,67,65,76,76,44,32,82,69,80,120,120,44,32,76,79,79,80,41,0
kdbg_L_str_225:
        db 85,115,97,103,101,58,32,112,32,91,60,110,117,109,98,101,114,62,93,0
kdbg_L_str_226:
        db 67,97,108,99,117,108,97,116,101,32,118,97,108,117,101,32,111,102,32,101,120,112,114,101,115,115,105,111,110,0
kdbg_L_str_227:
        db 85,115,97,103,101,58,32,63,32,60,101,120,112,114,101,115,115,105,111,110,62,0
kdbg_L_str_228:
        db 68,117,109,112,32,100,97,116,97,32,111,102,32,100,101,98,117,103,103,101,100,32,112,114,111,103,114,97,109,0
kdbg_L_str_229:
        db 85,115,97,103,101,58,32,100,32,60,101,120,112,114,101,115,115,105,111,110,62,32,45,32,100,117,109,112,32,100,97,116,97,32,97,116,32,115,112,101,99,105,102,105,101,100,32,97,100,100,114,101,115,115,0
kdbg_L_str_230:
        db 32,32,32,111,114,58,32,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,45,32,99,111,110,116,105,110,117,101,32,99,117,114,114,101,110,116,32,100,117,109,112,0
kdbg_L_str_231:
        db 115,101,116,32,66,114,101,97,107,80,111,105,110,116,32,111,110,32,101,120,101,99,117,116,105,111,110,0
kdbg_L_str_232:
        db 85,115,97,103,101,58,32,98,112,32,60,101,120,112,114,101,115,115,105,111,110,62,0
kdbg_L_str_233:
        db 66,114,101,97,107,112,111,105,110,116,32,76,105,115,116,0
kdbg_L_str_234:
        db 85,115,97,103,101,58,32,98,108,32,32,32,32,32,32,32,32,32,32,45,32,108,105,115,116,32,97,108,108,32,98,114,101,97,107,112,111,105,110,116,115,0
kdbg_L_str_235:
        db 32,32,32,32,32,32,32,98,108,32,60,110,117,109,98,101,114,62,32,45,32,100,105,115,112,108,97,121,32,105,110,102,111,32,111,110,32,112,97,114,116,105,99,117,108,97,114,32,98,114,101,97,107,112,111,105,110,116,0
kdbg_L_str_236:
        db 66,114,101,97,107,112,111,105,110,116,32,67,108,101,97,114,0
kdbg_L_str_237:
        db 85,115,97,103,101,58,32,98,99,32,60,110,117,109,98,101,114,45,108,105,115,116,62,0
kdbg_L_str_238:
        db 69,120,97,109,112,108,101,115,58,32,98,99,32,50,0
kdbg_L_str_239:
        db 32,32,32,32,32,32,32,32,32,32,98,99,32,49,32,51,32,52,32,65,0
kdbg_L_str_240:
        db 66,114,101,97,107,112,111,105,110,116,32,68,105,115,97,98,108,101,0
kdbg_L_str_241:
        db 85,115,97,103,101,58,32,98,100,32,60,110,117,109,98,101,114,45,108,105,115,116,62,0
kdbg_L_str_242:
        db 69,120,97,109,112,108,101,115,58,32,98,100,32,50,0
kdbg_L_str_243:
        db 32,32,32,32,32,32,32,32,32,32,98,100,32,49,32,51,32,52,32,65,0
kdbg_L_str_244:
        db 66,114,101,97,107,112,111,105,110,116,32,69,110,97,98,108,101,0
kdbg_L_str_245:
        db 85,115,97,103,101,58,32,98,101,32,60,110,117,109,98,101,114,45,108,105,115,116,62,0
kdbg_L_str_246:
        db 69,120,97,109,112,108,101,115,58,32,98,101,32,50,0
kdbg_L_str_247:
        db 32,32,32,32,32,32,32,32,32,32,98,101,32,49,32,51,32,52,32,65,0
kdbg_L_str_248:
        db 83,101,116,32,114,101,103,105,115,116,101,114,32,118,97,108,117,101,0
kdbg_L_str_249:
        db 85,115,97,103,101,58,32,114,32,60,114,101,103,105,115,116,101,114,62,32,60,101,120,112,114,101,115,115,105,111,110,62,0
kdbg_L_str_250:
        db 32,32,32,111,114,58,32,114,32,60,114,101,103,105,115,116,101,114,62,61,60,101,120,112,114,101,115,115,105,111,110,62,32,45,32,115,101,116,32,118,97,108,117,101,32,111,102,32,60,114,101,103,105,115,116,101,114,62,32,116,111,32,60,101,120,112,114,101,115,115,105,111,110,62,0
kdbg_L_str_251:
        db 76,111,97,100,32,115,121,109,98,111,108,105,99,32,105,110,102,111,114,109,97,116,105,111,110,32,102,111,114,32,101,120,101,99,117,116,97,98,108,101,0
kdbg_L_str_252:
        db 85,115,97,103,101,58,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,115,121,109,98,111,108,115,45,102,105,108,101,45,110,97,109,101,62,0
kdbg_L_str_253:
        db 77,111,118,101,32,116,104,101,32,99,117,114,114,101,110,116,32,118,105,101,119,46,0
kdbg_L_str_254:
        db 85,115,97,103,101,58,32,106,32,60,101,120,112,114,101,115,115,105,111,110,62,0
kdbg_L_str_255:
        db 76,111,97,100,32,116,101,115,116,32,112,114,111,103,114,97,109,32,102,111,114,32,100,101,98,117,103,103,105,110,103,0
kdbg_L_str_256:
        db 85,115,97,103,101,58,32,100,111,108,111,97,100,0
kdbg_L_str_257:
        db 85,115,97,103,101,58,32,117,32,91,60,101,120,112,114,101,115,115,105,111,110,62,93,0
kdbg_L_str_258:
        db 76,105,115,116,32,112,114,111,99,101,115,115,101,115,46,0
kdbg_L_str_259:
        db 85,115,97,103,101,58,32,112,115,0
kdbg_L_str_260:
        db 85,110,107,110,111,119,110,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,46,0
kdbg_L_str_261:
        db 78,111,116,32,97,110,32,101,120,101,99,117,116,97,98,108,101,32,97,100,100,114,101,115,115,46,0
kdbg_L_str_262:
        db 68,117,112,108,105,99,97,116,101,32,98,114,101,97,107,112,111,105,110,116,0
kdbg_L_str_263:
        db 66,114,101,97,107,112,111,105,110,116,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,0
kdbg_L_str_264:
        db 78,111,32,98,114,101,97,107,112,111,105,110,116,115,46,0
kdbg_L_str_265:
        db 73,110,118,97,108,105,100,32,98,114,101,97,107,112,111,105,110,116,32,110,117,109,98,101,114,0
kdbg_L_str_266:
        db 67,108,101,97,114,101,100,32,66,80,32,0
kdbg_L_str_267:
        db 66,80,32,0
kdbg_L_str_268:
        db 32,101,110,97,98,108,101,100,32,32,0
kdbg_L_str_269:
        db 32,100,105,115,97,98,108,101,100,32,0
kdbg_L_str_270:
        db 87,97,105,116,105,110,103,32,102,111,114,32,116,101,114,109,105,110,97,116,105,111,110,46,0
kdbg_L_str_271:
        db 67,104,105,108,100,32,99,111,110,116,114,111,108,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_272:
        db 80,114,111,103,114,97,109,32,100,101,116,97,99,104,101,100,46,0
kdbg_L_str_273:
        db 82,117,110,110,105,110,103,46,0
kdbg_L_str_274:
        db 85,115,101,32,114,32,60,114,101,103,105,115,116,101,114,62,32,91,61,32,101,120,112,114,101,115,115,105,111,110,93,46,0
kdbg_L_str_275:
        db 84,104,114,101,97,100,32,105,115,32,105,110,32,97,32,115,121,115,116,101,109,32,99,97,108,108,46,0
kdbg_L_str_276:
        db 82,101,103,105,115,116,101,114,32,117,112,100,97,116,101,32,114,101,106,101,99,116,101,100,46,0
kdbg_L_str_277:
        db 32,61,32,0
kdbg_L_str_278:
        db 108,111,97,100,32,60,102,105,108,101,62,32,32,32,32,114,101,108,111,97,100,32,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,71,78,85,32,109,97,112,62,32,32,32,32,112,115,32,32,32,32,113,117,105,116,0
kdbg_L_str_279:
        db 100,32,91,97,100,100,114,101,115,115,93,32,32,32,32,104,101,120,32,100,117,109,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,32,98,97,115,105,99,32,120,56,54,45,54,52,32,108,105,115,116,105,110,103,0
kdbg_L_str_280:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,104,101,120,32,99,111,110,115,116,97,110,116,115,44,32,115,121,109,98,111,108,115,44,32,98,97,115,101,44,32,101,110,116,114,121,44,32,115,105,122,101,44,32,36,44,32,43,32,45,32,42,32,47,32,40,32,41,0
kdbg_L_str_281:
        db 80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,32,32,32,32,32,32,85,112,47,68,111,119,110,32,32,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,32,32,32,32,32,32,69,115,99,32,32,32,99,108,101,97,114,32,47,32,113,117,105,116,0
kdbg_L_str_282:
        db 79,102,102,108,105,110,101,32,105,109,97,103,101,115,32,111,110,108,121,46,32,76,105,118,101,32,114,101,103,105,115,116,101,114,115,44,32,101,120,101,99,117,116,105,111,110,32,99,111,110,116,114,111,108,32,97,110,100,32,98,114,101,97,107,112,111,105,110,116,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_283:
        db 61,32,0
kdbg_L_str_284:
        db 104,32,32,32,32,0
kdbg_L_str_285:
        db 78,111,32,105,109,97,103,101,32,108,111,97,100,101,100,46,0
kdbg_L_str_286:
        db 65,100,100,114,101,115,115,32,111,117,116,115,105,100,101,32,105,109,97,103,101,46,0
kdbg_L_str_287:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,116,104,101,32,97,118,97,105,108,97,98,108,101,32,111,102,102,108,105,110,101,32,99,111,109,109,97,110,100,115,46,0
kdbg_L_str_288:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_289:
        db 32,32,32,116,104,114,101,97,100,115,32,0
kdbg_L_str_290:
        db 32,32,32,0
virtual at koldbg_bss
        align 4
state:
        rb 4
        align 8
child:
        rb 8
        align 4
scrollback:
        rb 4
        align 4
len:
        rb 4
        align 8
latest:
        rb 8
        align 16
input:
        rb 93
        align 4
caret:
        rb 4
        align 8
map:
        rb 8
        align 8
symbols:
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
        rb 29760
        align 4
logged:
        rb 4
        align 16
executable:
        rb 4096
        align 16
args:
        rb 4096
        align 16
points:
        rb 4096
        align 4
changed:
        rb 1
        align 4
pages:
        rb 4
        align 8
global_bytes:
        rb 8
        align 8
rx_bytes:
        rb 8
        align 16
line:
        rb 93
        align 8
image:
        rb 8
        align 4
code:
        rb 4
        align 16
path:
        rb 4096
        align 16
sidecar:
        rb 4101
        align 16
regs:
        rb 144
        align 4
valid:
        rb 1
        align 8
live_bytes:
        rb 8
        align 16
memory:
        rb 128
        align 4
pos:
        rb 4
        align 16
last:
        rb 144
        align 8
following:
        rb 8
        align 16
image_row.row:
        rb 16
        align 8
proceed_left:
        rb 8
        align 4
restarting:
        rb 4
        align 8
until:
        rb 2064
        align 4
shifts:
        rb 4
        align 16
previous:
        rb 512
        align 8
browsing:
        rb 8
        align 8
history_page:
        rb 8
        align 4
history_used:
        rb 4
        align 16
draft:
        rb 93
        align 4
draft_caret:
        rb 4
end virtual
