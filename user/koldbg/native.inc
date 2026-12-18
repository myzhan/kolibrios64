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
        push 8
        pop r15
kdbg_LBB0_4:
        xor eax, eax
        lea rdx, [pixels]
kdbg_LBB0_5:
        cmp rax, 1425408
        je kdbg_LBB0_7
        mov dword[rax + rdx], 1910575
        add rax, 4
        jmp kdbg_LBB0_5
kdbg_LBB0_7:
        xor eax, eax
        push 4
        pop r14
kdbg_LBB0_8:
        cmp rax, 760
        je kdbg_LBB0_10
        mov ecx, 65535
        mov dword[rdx + 4*rax + 1320976], ecx
        mov dword[rdx + 4*rax + 850960], ecx
        mov dword[rdx + 4*rax + 399376], ecx
        mov dword[rdx + 4*rax + 73744], ecx
        inc rax
        jmp kdbg_LBB0_8
kdbg_LBB0_10:
        mov eax, dword[state]
        lea rcx, [kdbg_L_str_44]
        cmp eax, 1
        je kdbg_LBB0_16
        cmp eax, 2
        je kdbg_LBB0_14
        cmp eax, 4
        jne kdbg_LBB0_15
        lea rcx, [kdbg_L_str_46]
        jmp kdbg_LBB0_16
kdbg_LBB0_14:
        lea rcx, [kdbg_L_str_45]
        jmp kdbg_LBB0_16
kdbg_LBB0_15:
        cmp eax, 3
        lea rcx, [kdbg_L_str_48]
        lea rax, [kdbg_L_str_47]
        cmove rcx, rax
kdbg_LBB0_16:
        mov edi, r15d
        mov esi, r14d
        mov edx, 16776960
        call draw_text
        mov rbx, qword[child]
        test rbx, rbx
        je kdbg_LBB0_18
        lea rdi, [kdbg_L_str_49]
        call begin
        mov rdi, rbx
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_50]
        call append
        lea rdi, [executable]
        call append
        mov edi, 192
        mov esi, r14d
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
kdbg_LBB0_18:
        mov r14b, 29
        xor r12d, r12d
        xor r13d, r13d
kdbg_LBB0_19:
        mov dl, 6
        movzx eax, r13b
        div dl
        cmp r13, 18
        je kdbg_LBB0_25
        movzx eax, al
        imul eax, eax, 96
        mov ecx, r14d
        sub cl, al
        movzx eax, r13b
        div dl
        movzx ebx, al
        shl ebx, 8
        lea edi, [rbx + 8]
        movzx r15d, cl
        lea rax, [names]
        mov rcx, qword[r12 + rax]
        mov esi, r15d
        mov edx, 65535
        call draw_text
        lea rdi, [kdbg_L_str_2]
        call begin
        cmp byte[valid], 0
        je kdbg_LBB0_23
        lea rax, [regs]
        mov rdi, qword[r12 + rax]
        push 16
        pop rsi
        call hex
        mov edx, 12632256
        cmp byte[changed], 1
        jne kdbg_LBB0_24
        lea rax, [regs]
        mov rax, qword[r12 + rax]
        lea rcx, [last]
        cmp rax, qword[r12 + rcx]
        mov edx, 16776960
        mov eax, 12632256
        cmove edx, eax
        jmp kdbg_LBB0_24
kdbg_LBB0_23:
        lea rdi, [kdbg_L_str_51]
        call append
        mov edx, 12632256
kdbg_LBB0_24:
        or ebx, 72
        mov edi, ebx
        mov esi, r15d
        lea rcx, [line]
        call draw_text
        inc r13
        add r12, 8
        add r14b, 16
        jmp kdbg_LBB0_19
kdbg_LBB0_25:
        cmp dword[code], 0
        lea rax, [kdbg_L_str_52]
        lea rcx, [kdbg_L_str_53]
        cmove rax, rcx
        lea rcx, [kdbg_L_str_54]
        lea rdx, [kdbg_L_str_55]
        cmove rcx, rdx
        cmp qword[live_bytes], 0
        cmovne rcx, rax
        push 8
        pop r13
        mov edi, r13d
        mov esi, 135
        mov edx, 65280
        call draw_text
        mov rbx, qword[size]
        test rbx, rbx
        je kdbg_LBB0_27
        lea rdi, [kdbg_L_str_56]
        call begin
        mov rdi, qword[entry]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_57]
        call append
        mov rdi, rbx
        mov esi, r13d
        call hex
        mov edi, 208
        mov esi, 135
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
        mov rcx, qword[size]
        jmp kdbg_LBB0_28
kdbg_LBB0_27:
        xor ecx, ecx
kdbg_LBB0_28:
        mov r15, qword[offset]
        mov qword[following], r15
        mov rax, qword[live_bytes]
        sub rcx, r15
        test rax, rax
        cmovne rcx, rax
        xor ebx, ebx
kdbg_LBB0_29:
        cmp ebx, 6
        ja kdbg_LBB0_110
        test rcx, rcx
        je kdbg_LBB0_110
        mov rax, r15
        sub rax, qword[offset]
        mov qword[rbp - 72], rcx
        lea rcx, [memory]
        add rax, rcx
        mov r14, qword[image]
        add r14, r15
        cmp qword[live_bytes], 0
        cmovne r14, rax
        mov dword[rbp - 88], ebx
        shl ebx, 4
        add ebx, 157
        lea r12, [kdbg_L_str_2]
        mov rdi, r12
        call begin
        add r15, qword[base]
        mov rdi, r15
        push 16
        pop rsi
        call hex
        cmp qword[regs], r15
        mov edx, 65535
        mov eax, 16776960
        cmove edx, eax
        cmp byte[valid], 0
        mov eax, 65535
        cmove edx, eax
        mov edi, r13d
        mov esi, ebx
        lea rcx, [line]
        call draw_text
        mov rdi, r12
        call begin
        mov rax, qword[rbp - 72]
        cmp rax, 16
        push 16
        pop r15
        cmovb r15, rax
        cmp dword[code], 0
        mov dword[rbp - 84], ebx
        je kdbg_LBB0_39
        xor r15d, r15d
        mov edx, 0
        cmp rax, 2
        push 2
        pop r12
        jb kdbg_LBB0_34
        movzx edx, byte[r14]
        mov eax, edx
        and eax, -16
        xor r15d, r15d
        cmp eax, 64
        sete r15b
        mov eax, 0
        cmovne edx, eax
kdbg_LBB0_34:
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
        jne kdbg_LBB0_45
        cmp cl, 15
        jne kdbg_LBB0_45
        cmp qword[rbp - 72], r13
        jbe kdbg_LBB0_64
        cmp byte[r14 + r13], 5
        jne kdbg_LBB0_64
        lea rdi, [kdbg_L_str_59]
        call append
        mov r13d, r12d
        jmp kdbg_LBB0_96
kdbg_LBB0_39:
        xor r13d, r13d
        push 46
        pop r12
kdbg_LBB0_40:
        cmp r15, r13
        je kdbg_LBB0_44
        movzx eax, byte[r14 + r13]
        lea ecx, [rax - 32]
        cmp cl, 95
        jb kdbg_LBB0_43
        mov eax, r12d
kdbg_LBB0_43:
        movsx edi, al
        call put
        inc r13
        jmp kdbg_LBB0_40
kdbg_LBB0_44:
        mov edi, 544
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        mov ebx, r15d
        push 2
        pop r12
        jmp kdbg_LBB0_97
kdbg_LBB0_45:
        test edx, edx
        jne kdbg_LBB0_48
        cmp cl, -61
        jne kdbg_LBB0_48
        lea rdi, [kdbg_L_str_60]
        jmp kdbg_LBB0_57
kdbg_LBB0_48:
        test edx, edx
        jne kdbg_LBB0_51
        cmp al, -112
        jne kdbg_LBB0_51
        lea rdi, [kdbg_L_str_61]
        jmp kdbg_LBB0_57
kdbg_LBB0_51:
        test edx, edx
        jne kdbg_LBB0_54
        cmp cl, -4
        jne kdbg_LBB0_54
        lea rdi, [kdbg_L_str_62]
        jmp kdbg_LBB0_57
kdbg_LBB0_54:
        test edx, edx
        jne kdbg_LBB0_58
        cmp al, -55
        jne kdbg_LBB0_58
        lea rdi, [kdbg_L_str_63]
kdbg_LBB0_57:
        call append
        jmp kdbg_LBB0_95
kdbg_LBB0_58:
        mov edi, eax
        and edi, 7
        or edi, r9d
        mov esi, ecx
        and sil, -16
        cmp sil, 80
        jne kdbg_LBB0_60
        cmp al, 88
        mov r15d, edi
        lea rdi, [kdbg_L_str_65]
        lea rax, [kdbg_L_str_64]
        cmovb rdi, rax
        call append
        mov edi, r15d
        push 1
        pop rsi
        call reg_name
        jmp kdbg_LBB0_96
kdbg_LBB0_60:
        mov dword[rbp - 60], edi
        mov esi, eax
        and sil, -8
        mov r11d, r13d
        cmp sil, -72
        jne kdbg_LBB0_62
        xor esi, esi
        test r8d, r8d
        setne sil
        lea edi, [r13 + 4*rsi + 4]
        mov qword[rbp - 48], rdi
        cmp qword[rbp - 72], rdi
        jae kdbg_LBB0_106
kdbg_LBB0_62:
        mov esi, ecx
        and sil, -2
        cmp sil, -24
        jne kdbg_LBB0_64
        lea esi, [r15 + 5]
        mov qword[rbp - 48], rsi
        cmp qword[rbp - 72], rsi
        jae kdbg_LBB0_107
kdbg_LBB0_64:
        cmp eax, 235
        sete sil
        mov edi, eax
        and edi, 240
        cmp edi, 112
        sete dil
        or dil, sil
        cmp dil, 1
        jne kdbg_LBB0_70
        cmp qword[rbp - 72], r13
        jbe kdbg_LBB0_70
        mov qword[rbp - 48], r10
        lea rdi, [kdbg_L_str_86]
        cmp eax, 235
        je kdbg_LBB0_68
        and eax, 15
        lea rcx, [instruction.branch.rel]
        movsxd rdi, dword[rcx + 4*rax]
        add rdi, rcx
kdbg_LBB0_68:
        call append
        push 32
        pop rdi
        call put
        movsx rax, byte[r14 + r13]
        mov rcx, qword[rbp - 48]
        add rcx, r13
        lea rdi, [rax + rcx]
        inc rdi
        push 16
        pop rsi
        call hex
        or r15d, 2
kdbg_LBB0_69:
        mov r13d, r15d
        jmp kdbg_LBB0_96
kdbg_LBB0_70:
        cmp qword[rbp - 72], r13
        jbe kdbg_LBB0_88
        cmp eax, 57
        ja kdbg_LBB0_73
        mov esi, eax
        mov rdi, 146932136866217986
        bt rdi, rsi
        jb kdbg_LBB0_75
kdbg_LBB0_73:
        lea esi, [rax - 133]
        cmp esi, 8
        ja kdbg_LBB0_88
        mov edi, 337
        bt edi, esi
        jae kdbg_LBB0_88
kdbg_LBB0_75:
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
        jne kdbg_LBB0_79
        cmp rax, 141
        je kdbg_LBB0_78
        cmp eax, 139
        jne kdbg_LBB0_79
kdbg_LBB0_78:
        or r15d, 6
        cmp qword[rbp - 72], r15
        jae kdbg_LBB0_101
kdbg_LBB0_79:
        cmp r11b, -64
        jb kdbg_LBB0_86
        cmp al, -115
        mov r13, qword[rbp - 48]
        je kdbg_LBB0_87
        cmp eax, 1
        mov dword[rbp - 52], r8d
        mov dword[rbp - 60], esi
        je kdbg_LBB0_104
        cmp eax, 41
        je kdbg_LBB0_102
        cmp eax, 57
        je kdbg_LBB0_103
        lea rdi, [kdbg_L_str_89]
        cmp eax, 133
        je kdbg_LBB0_105
        cmp cl, -119
        lea rdi, [kdbg_L_str_93]
        lea rcx, [kdbg_L_str_66]
        cmovae rdi, rcx
        jmp kdbg_LBB0_105
kdbg_LBB0_86:
        mov r13, qword[rbp - 48]
kdbg_LBB0_87:
kdbg_LBB0_88:
        cmp eax, 131
        jne kdbg_LBB0_94
        lea eax, [r13 + 2]
        mov qword[rbp - 48], rax
        cmp qword[rbp - 72], rax
        jb kdbg_LBB0_94
        mov r15d, r13d
        movzx eax, byte[r14 + r15]
        cmp rax, 192
        jb kdbg_LBB0_94
        shr eax, 1
        and eax, 28
        lea rcx, [instruction.alu.rel]
        movsxd rdi, dword[rax + rcx]
        add rdi, rcx
        mov dword[rbp - 52], r8d
        mov r13d, r9d
        call append
        movzx eax, byte[r14 + r15]
        and eax, 7
        or r13d, eax
        mov edi, r13d
        mov esi, dword[rbp - 52]
        call reg_name
        lea rdi, [kdbg_L_str_67]
        call append
        movsx r15d, byte[r14 + r15 + 1]
        test r15d, r15d
        jns kdbg_LBB0_93
        push 45
        pop rdi
        call put
        neg r15d
kdbg_LBB0_93:
        mov r13, qword[rbp - 48]
        mov edi, r15d
        mov esi, r12d
        call hex
        jmp kdbg_LBB0_96
kdbg_LBB0_94:
        lea rdi, [kdbg_L_str_98]
        call append
        movzx edi, byte[r14]
        mov esi, r12d
        call hex
kdbg_LBB0_95:
        push 1
        pop rax
        mov r13d, eax
kdbg_LBB0_96:
        mov edi, 408
        mov esi, ebx
        mov edx, 16777215
        lea rcx, [line]
        call draw_text
        mov rbx, r13
        mov r15d, r13d
kdbg_LBB0_97:
        lea rdi, [kdbg_L_str_2]
        call begin
        xor r13d, r13d
kdbg_LBB0_98:
        cmp r15, r13
        je kdbg_LBB0_100
        movzx edi, byte[r14 + r13]
        mov esi, r12d
        call hex
        push 32
        pop rdi
        call put
        inc r13
        jmp kdbg_LBB0_98
kdbg_LBB0_100:
        mov edi, 152
        mov esi, dword[rbp - 84]
        mov edx, 12632256
        lea rcx, [line]
        call draw_text
        mov r15d, ebx
        mov rcx, qword[rbp - 72]
        sub rcx, r15
        add r15, qword[following]
        mov qword[following], r15
        mov ebx, dword[rbp - 88]
        inc ebx
        push 8
        pop r13
        jmp kdbg_LBB0_29
kdbg_LBB0_101:
        cmp eax, 141
        mov dword[rbp - 60], esi
        lea rdi, [kdbg_L_str_66]
        lea rax, [kdbg_L_str_87]
        cmove rdi, rax
        mov dword[rbp - 52], r8d
        mov r13, r10
        call append
        mov edi, dword[rbp - 60]
        mov esi, dword[rbp - 52]
        call reg_name
        lea rdi, [kdbg_L_str_88]
        call append
        mov eax, dword[rbp - 48]
        mov qword[rbp - 48], rax
        lea rdi, [r14 + rax]
        push 4
        pop rsi
        call little
        cdqe
        add r13, qword[rbp - 48]
        lea rdi, [rax + r13]
        add rdi, 4
        push 16
        pop rsi
        call hex
        push 93
        pop rdi
        call put
        jmp kdbg_LBB0_69
kdbg_LBB0_102:
        lea rdi, [kdbg_L_str_91]
        jmp kdbg_LBB0_105
kdbg_LBB0_103:
        lea rdi, [kdbg_L_str_92]
        jmp kdbg_LBB0_105
kdbg_LBB0_104:
        lea rdi, [kdbg_L_str_90]
kdbg_LBB0_105:
        and r11d, 7
        or r11d, r9d
        cmp eax, 51
        sete byte[rbp - 53]
        cmp eax, 139
        sete r13b
        mov r15d, r11d
        call append
        or r13b, byte[rbp - 53]
        test r13b, r13b
        mov edi, r15d
        mov eax, dword[rbp - 60]
        cmovne edi, eax
        cmove r15d, eax
        mov r13d, dword[rbp - 52]
        mov esi, r13d
        call reg_name
        lea rdi, [kdbg_L_str_67]
        call append
        mov edi, r15d
        mov esi, r13d
        call reg_name
kdbg_LBB0_109:
        mov r13, qword[rbp - 48]
        jmp kdbg_LBB0_96
kdbg_LBB0_106:
        lea r15d, [4*rsi + 4]
        lea rdi, [kdbg_L_str_66]
        mov dword[rbp - 52], r8d
        mov r13, r11
        call append
        mov edi, dword[rbp - 60]
        mov esi, dword[rbp - 52]
        call reg_name
        lea rdi, [kdbg_L_str_67]
        call append
        add r13, r14
        mov rdi, r13
        mov esi, r15d
        call little
        add r15d, r15d
        mov rdi, rax
        mov esi, r15d
        jmp kdbg_LBB0_108
kdbg_LBB0_107:
        cmp eax, 232
        lea rdi, [kdbg_L_str_69]
        lea rax, [kdbg_L_str_68]
        cmove rdi, rax
        mov r15, r10
        mov r13, r11
        call append
        lea rdi, [r14 + r13]
        push 4
        pop rsi
        call little
        cdqe
        add r15, r13
        lea rdi, [rax + r15]
        add rdi, 4
        push 16
        pop rsi
kdbg_LBB0_108:
        call hex
        jmp kdbg_LBB0_109
kdbg_LBB0_110:
        mov ecx, dword[logged]
        cmp ecx, 10
        push 9
        pop rax
        mov ebx, eax
        cmovge ebx, ecx
        add ebx, -9
        imul r14, rbx, 93
        lea rax, [messages]
        add r14, rax
        mov r15d, 282
        push 11
        pop r12
kdbg_LBB0_111:
        mov rax, rbx
        xor edx, edx
        div r12
        cmp ebx, ecx
        jge kdbg_LBB0_113
        imul rcx, rax, -1023
        add rcx, r14
        mov edi, r13d
        mov esi, r15d
        mov edx, 16777215
        call draw_text
        inc rbx
        mov ecx, dword[logged]
        add r14, 93
        add r15d, 16
        jmp kdbg_LBB0_111
kdbg_LBB0_113:
        mov edi, r13d
        mov esi, 438
        mov edx, 65280
        lea rcx, [kdbg_L_str_58]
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
kdbg_LBB0_114:
        cmp rcx, 8
        je kdbg_LBB0_116
        lea rdx, [rax + 4*rcx]
        mov dword[rsi + rdx], 16776960
        inc rcx
        jmp kdbg_LBB0_114
kdbg_LBB0_116:
        mov edi, 768
        mov esi, 464
        call present
kdbg_LBB0_117:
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
        js kdbg_LBB0_315
        mov rbx, rax
        cmp dword[state], 4
        jne kdbg_LBB0_121
        mov rdx, qword[child]
        push 10
        pop rdi
        push 80
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne kdbg_LBB0_121
        mov dword[state], 1
        call snapshot
        lea rdi, [kdbg_L_str_99]
        call log_line
        xor r14d, r14d
        jmp kdbg_LBB0_126
kdbg_LBB0_121:
        mov rdx, qword[child]
        mov r14b, 1
        test rdx, rdx
        je kdbg_LBB0_126
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        push 8
        pop r15
        je kdbg_LBB0_127
        and qword[child], 0
        and dword[state], 0
        call forget_regs
        lea rdi, [kdbg_L_str_100]
        call log_line
        cmp dword[restarting], 0
        je kdbg_LBB0_125
        and dword[restarting], 0
        call launch
kdbg_LBB0_125:
        xor r14d, r14d
        jmp kdbg_LBB0_127
kdbg_LBB0_126:
        push 8
        pop r15
kdbg_LBB0_127:
        bt ebx, 11
        setae al
        test bl, 1
        jne kdbg_LBB0_129
        and al, r14b
        je kdbg_LBB0_4
        jmp kdbg_LBB0_117
kdbg_LBB0_129:
        call key_event
        mov ecx, eax
        and ecx, 65280
        cmp ecx, 16640
        jne kdbg_LBB0_131
        lea rdi, [kdbg_L_str_2]
        call step
        jmp kdbg_LBB0_4
kdbg_LBB0_131:
        mov edi, eax
        shr edi, 8
        cmp qword[live_bytes], 0
        je kdbg_LBB0_140
        cmp dil, 81
        je kdbg_LBB0_134
        movzx edx, dil
        cmp edx, 73
        jne kdbg_LBB0_140
kdbg_LBB0_134:
        mov rdi, qword[base]
        mov rbx, qword[offset]
        add rbx, rdi
        cmp ecx, 20736
        jne kdbg_LBB0_145
        add rdi, qword[following]
        mov esi, dword[code]
        call read_live
        test eax, eax
        je kdbg_LBB0_4
        mov eax, dword[pages]
        cmp eax, 64
        lea rdx, [previous]
        jne kdbg_LBB0_164
        push 1
        pop rax
kdbg_LBB0_138:
        cmp rax, 64
        je kdbg_LBB0_163
        mov rcx, qword[rdx + 8*rax]
        mov qword[rdx + 8*rax - 8], rcx
        inc rax
        jmp kdbg_LBB0_138
kdbg_LBB0_140:
        test ax, ax
        js kdbg_LBB0_4
        cmp dil, 28
        je kdbg_LBB0_148
        movzx r8d, dil
        cmp r8d, 1
        jne kdbg_LBB0_149
        cmp dword[len], 0
        je kdbg_LBB0_315
        and dword[back], 0
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp kdbg_LBB0_4
kdbg_LBB0_145:
        movsxd rax, dword[pages]
        test rax, rax
        je kdbg_LBB0_161
        lea rcx, [previous]
        mov rdi, qword[rcx + 8*rax - 8]
        mov esi, dword[code]
        call read_live
        test eax, eax
        je kdbg_LBB0_4
        dec dword[pages]
        jmp kdbg_LBB0_4
kdbg_LBB0_148:
        cmp dword[len], 0
        je kdbg_LBB0_4
        jmp kdbg_LBB0_197
kdbg_LBB0_149:
        mov esi, edi
        mov ecx, 255
        and esi, ecx
        cmp dil, 72
        je kdbg_LBB0_153
        cmp r8d, 73
        je kdbg_LBB0_165
        cmp r8d, 81
        je kdbg_LBB0_167
        cmp r8d, 80
        jne kdbg_LBB0_172
kdbg_LBB0_153:
        cmp esi, 72
        sete dil
        mov ecx, dword[back]
        cmp ecx, 16
        setl dl
        mov eax, dword[hist]
        cmp ecx, eax
        setl r8b
        and r8b, dl
        push 1
        pop rdx
        test r8b, dil
        lea rbx, [input]
        jne kdbg_LBB0_155
        cmp esi, 80
        sete dl
        test ecx, ecx
        setne sil
        and sil, dl
        push -1
        pop rdx
        cmp sil, 1
        jne kdbg_LBB0_156
kdbg_LBB0_155:
        add ecx, edx
        mov dword[back], ecx
kdbg_LBB0_156:
        lea rsi, [kdbg_L_str_2]
        test ecx, ecx
        je kdbg_LBB0_158
        sub eax, ecx
        cdq
        push 16
        pop rcx
        idiv ecx
        movsxd rax, edx
        imul rsi, rax, 93
        lea rax, [history]
        add rsi, rax
kdbg_LBB0_158:
        mov rdi, rbx
        push 92
        pop rdx
        call copy
        xor eax, eax
kdbg_LBB0_159:
        cmp byte[rax + rbx], 0
        lea rax, [rax + 1]
        jne kdbg_LBB0_159
        dec eax
        mov dword[len], eax
        mov dword[caret], eax
        jmp kdbg_LBB0_4
kdbg_LBB0_161:
        cmp dword[code], 0
        sete al
        cmp rbx, 112
        setae cl
        and cl, al
        cmp cl, 1
        jne kdbg_LBB0_4
        add rbx, -112
        mov rdi, rbx
        xor esi, esi
        call read_live
        jmp kdbg_LBB0_4
kdbg_LBB0_163:
        push 63
        pop rax
kdbg_LBB0_164:
        lea ecx, [rax + 1]
        mov dword[pages], ecx
        cdqe
        mov qword[rdx + 8*rax], rbx
        jmp kdbg_LBB0_4
kdbg_LBB0_165:
        movsxd rax, dword[pages]
        test rax, rax
        je kdbg_LBB0_176
        lea rcx, [rax - 1]
        mov dword[pages], ecx
        lea rcx, [previous]
        mov rax, qword[rcx + 8*rax - 8]
        mov qword[offset], rax
        jmp kdbg_LBB0_4
kdbg_LBB0_167:
        mov rcx, qword[following]
        cmp rcx, qword[size]
        jae kdbg_LBB0_172
        mov eax, dword[pages]
        cmp eax, 64
        lea rdi, [previous]
        jne kdbg_LBB0_182
        push 1
        pop rax
kdbg_LBB0_170:
        cmp rax, 64
        je kdbg_LBB0_181
        mov rdx, qword[rdi + 8*rax]
        mov qword[rdi + 8*rax - 8], rdx
        inc rax
        jmp kdbg_LBB0_170
kdbg_LBB0_172:
        cmp esi, 75
        sete cl
        mov edx, dword[caret]
        test edx, edx
        setne r9b
        and r9b, cl
        cmp r9b, 1
        jne kdbg_LBB0_174
        dec edx
        mov dword[caret], edx
        jmp kdbg_LBB0_4
kdbg_LBB0_174:
        cmp esi, 77
        sete r9b
        mov ecx, dword[len]
        cmp edx, ecx
        setl r10b
        and r10b, r9b
        cmp r10b, 1
        jne kdbg_LBB0_178
        inc edx
        mov dword[caret], edx
        jmp kdbg_LBB0_4
kdbg_LBB0_176:
        cmp dword[code], 0
        mov rax, qword[offset]
        je kdbg_LBB0_183
        mov rcx, qword[entry]
        sub rcx, qword[base]
        cmp rax, rcx
        mov eax, 0
        cmovbe rcx, rax
        mov qword[offset], rcx
        jmp kdbg_LBB0_4
kdbg_LBB0_178:
        cmp dil, 79
        je kdbg_LBB0_184
        cmp r8d, 71
        jne kdbg_LBB0_185
        and dword[caret], 0
        jmp kdbg_LBB0_4
kdbg_LBB0_181:
        push 63
        pop rax
kdbg_LBB0_182:
        mov rdx, qword[offset]
        lea esi, [rax + 1]
        mov dword[pages], esi
        cdqe
        mov qword[rdi + 8*rax], rdx
        mov qword[offset], rcx
        jmp kdbg_LBB0_4
kdbg_LBB0_183:
        sub rax, 112
        mov ecx, 0
        cmovae rcx, rax
        mov qword[offset], rcx
        jmp kdbg_LBB0_4
kdbg_LBB0_184:
        mov dword[caret], ecx
        jmp kdbg_LBB0_4
kdbg_LBB0_185:
        movsxd rdi, ecx
        test edx, edx
        setne r8b
        cmp esi, 14
        sete r9b
        test r9b, r8b
        je kdbg_LBB0_187
        dec edx
        mov dword[caret], edx
        lea rsi, [input]
        jmp kdbg_LBB0_188
kdbg_LBB0_187:
        cmp edx, ecx
        setl r8b
        cmp esi, 83
        sete sil
        test sil, r8b
        lea rsi, [input]
        je kdbg_LBB0_192
kdbg_LBB0_188:
        movsxd rax, edx
kdbg_LBB0_189:
        cmp rax, rdi
        jge kdbg_LBB0_191
        mov dl, byte[rax + rsi + 1]
        mov byte[rax + rsi], dl
        inc rax
        jmp kdbg_LBB0_189
kdbg_LBB0_191:
        dec ecx
        mov dword[len], ecx
        jmp kdbg_LBB0_4
kdbg_LBB0_192:
        mov esi, eax
        mov r8d, 255
        and esi, r8d
        add esi, -32
        cmp esi, 95
        setb sil
        cmp ecx, 92
        setl r8b
        and r8b, sil
        cmp r8b, 1
        jne kdbg_LBB0_4
        movsxd rsi, edx
        lea r9, [input]
kdbg_LBB0_194:
        cmp rdi, rsi
        jl kdbg_LBB0_196
        mov r8b, byte[rdi + r9]
        mov byte[rdi + r9 + 1], r8b
        dec rdi
        jmp kdbg_LBB0_194
kdbg_LBB0_196:
        inc edx
        mov dword[caret], edx
        mov byte[rsi + r9], al
        inc ecx
        mov dword[len], ecx
        jmp kdbg_LBB0_4
kdbg_LBB0_197:
        mov eax, dword[hist]
        lea ecx, [rax + 1]
        mov dword[hist], ecx
        cdq
        push 16
        pop rcx
        idiv ecx
        movsxd rax, edx
        imul rdi, rax, 93
        lea rax, [history]
        add rdi, rax
        lea rbx, [input]
        mov rsi, rbx
        push 92
        pop rdx
        call copy
        lea rdi, [kdbg_L_str_107]
        call begin
        mov rdi, rbx
        call append
        lea rdi, [line]
        call log_line
        mov rdi, rbx
        call spaces
        mov r15, rax
        mov r14, rax
        mov rcx, 4294967809
kdbg_LBB0_198:
        movzx r12d, byte[r14]
        cmp r12, 32
        ja kdbg_LBB0_200
        bt rcx, r12
        jb kdbg_LBB0_203
kdbg_LBB0_200:
        lea eax, [r12 - 65]
        cmp al, 25
        ja kdbg_LBB0_202
        or r12b, 32
        mov byte[r14], r12b
kdbg_LBB0_202:
        inc r14
        jmp kdbg_LBB0_198
kdbg_LBB0_203:
        mov byte[r14], 0
        cmp r12b, 1
        mov rdi, r14
        sbb rdi, -1
        call spaces
        mov r13b, byte[r15]
        test r13b, r13b
        je kdbg_LBB0_208
        mov rbx, rax
        mov rdi, r15
        lea rsi, [kdbg_L_str_108]
        call equal
        test eax, eax
        jne kdbg_LBB0_206
        mov rdi, r15
        lea rsi, [kdbg_L_str_109]
        call equal
        test eax, eax
        je kdbg_LBB0_209
kdbg_LBB0_206:
        lea rdi, [kdbg_L_str_110]
        call log_line
        lea rdi, [kdbg_L_str_111]
        call log_line
        lea rdi, [kdbg_L_str_112]
        call log_line
        lea rdi, [kdbg_L_str_113]
kdbg_LBB0_207:
        call log_line
kdbg_LBB0_208:
        and dword[back], 0
        and dword[caret], 0
        and dword[len], 0
        mov byte[input], 0
        jmp kdbg_LBB0_3
kdbg_LBB0_209:
        mov rdi, r15
        lea rsi, [kdbg_L_str_114]
        call equal
        test eax, eax
        je kdbg_LBB0_212
        mov rdi, rbx
        jmp kdbg_LBB0_211
kdbg_LBB0_212:
        mov rdi, r15
        lea rsi, [kdbg_L_str_115]
        call equal
        test eax, eax
        je kdbg_LBB0_214
        lea rdi, [kdbg_L_str_116]
kdbg_LBB0_211:
        call load_program
        jmp kdbg_LBB0_208
kdbg_LBB0_214:
        mov rdi, r15
        lea rsi, [kdbg_L_str_117]
        call equal
        test eax, eax
        je kdbg_LBB0_217
        cmp qword[child], 0
        je kdbg_LBB0_219
        push 8
        pop rdi
        push 1
        pop rsi
        jmp kdbg_LBB0_226
kdbg_LBB0_217:
        mov rdi, r15
        lea rsi, [kdbg_L_str_118]
        call equal
        test eax, eax
        je kdbg_LBB0_220
        push 3
        jmp kdbg_LBB0_224
kdbg_LBB0_219:
        call launch
        jmp kdbg_LBB0_208
kdbg_LBB0_220:
        mov rdi, r15
        lea rsi, [kdbg_L_str_119]
        call equal
        test eax, eax
        je kdbg_LBB0_222
        push 4
        jmp kdbg_LBB0_224
kdbg_LBB0_222:
        mov rdi, r15
        lea rsi, [kdbg_L_str_120]
        call equal
        test eax, eax
        je kdbg_LBB0_227
        push 8
kdbg_LBB0_224:
        pop rdi
        xor esi, esi
kdbg_LBB0_226:
        call control
        jmp kdbg_LBB0_208
kdbg_LBB0_227:
        mov rdi, r15
        lea rsi, [kdbg_L_str_121]
        call equal
        test eax, eax
        je kdbg_LBB0_229
        mov rdi, rbx
        call step
        jmp kdbg_LBB0_208
kdbg_LBB0_229:
        mov rdi, r15
        lea rsi, [kdbg_L_str_122]
        call equal
        test eax, eax
        je kdbg_LBB0_232
        cmp byte[rbx], 0
        je kdbg_LBB0_235
        lea rdi, [kdbg_L_str_123]
        jmp kdbg_LBB0_207
kdbg_LBB0_232:
        mov rdi, r15
        lea rsi, [kdbg_L_str_124]
        call equal
        test eax, eax
        je kdbg_LBB0_236
        call forget_regs
        mov rdi, rbx
        call load_map
        cmp dword[state], 1
        jne kdbg_LBB0_208
        call snapshot
        jmp kdbg_LBB0_208
kdbg_LBB0_235:
        push 5
        jmp kdbg_LBB0_224
kdbg_LBB0_236:
        mov rdi, r15
        lea rsi, [kdbg_L_str_125]
        call equal
        test eax, eax
        je kdbg_LBB0_245
        cmp dword[state], 1
        jne kdbg_LBB0_256
        call snapshot
        cmp byte[valid], 1
        jne kdbg_LBB0_208
        mov al, byte[rbx]
        test al, al
        je kdbg_LBB0_208
        mov rcx, rbx
kdbg_LBB0_241:
        inc rcx
        test al, al
        je kdbg_LBB0_275
        lea edx, [rax - 65]
        cmp dl, 25
        ja kdbg_LBB0_244
        or al, 32
        mov byte[rcx - 1], al
kdbg_LBB0_244:
        mov al, byte[rcx]
        jmp kdbg_LBB0_241
kdbg_LBB0_245:
        mov rdi, r15
        lea rsi, [kdbg_L_str_128]
        call equal
        test eax, eax
        jne kdbg_LBB0_315
        mov rdi, r15
        lea rsi, [kdbg_L_str_129]
        call equal
        test eax, eax
        jne kdbg_LBB0_315
        cmp qword[child], 0
        je kdbg_LBB0_257
        mov rdi, r15
        lea rsi, [kdbg_L_str_130]
        call equal
        test eax, eax
        jne kdbg_LBB0_250
        mov rdi, r15
        lea rsi, [kdbg_L_str_131]
        call equal
        test eax, eax
        je kdbg_LBB0_257
kdbg_LBB0_250:
        xor r15d, r15d
        cmp r13b, 117
        sete r14b
        cmp dword[state], 1
        jne kdbg_LBB0_280
        mov rdi, qword[offset]
        add rdi, qword[base]
        mov qword[rbp - 624], rdi
        cmp byte[rbx], 0
        je kdbg_LBB0_254
        mov rdi, rbx
        lea rsi, [rbp - 624]
        call expression
        test eax, eax
        je kdbg_LBB0_208
        mov rdi, qword[rbp - 624]
kdbg_LBB0_254:
        mov r15b, r14b
        mov esi, r15d
        call read_live
        test eax, eax
        je kdbg_LBB0_208
        and dword[pages], 0
        jmp kdbg_LBB0_208
kdbg_LBB0_256:
        cmp qword[child], 0
        lea rdi, [kdbg_L_str_102]
        lea rax, [kdbg_L_str_101]
        cmove rdi, rax
        jmp kdbg_LBB0_207
kdbg_LBB0_257:
        mov rdi, r15
        lea rsi, [kdbg_L_str_132]
        call equal
        test eax, eax
        jne kdbg_LBB0_261
        mov rdi, r15
        lea rsi, [kdbg_L_str_130]
        call equal
        test eax, eax
        jne kdbg_LBB0_261
        mov rdi, r15
        lea rsi, [kdbg_L_str_131]
        call equal
        test eax, eax
        jne kdbg_LBB0_261
        mov rdi, r15
        lea rsi, [kdbg_L_str_133]
        call equal
        test eax, eax
        je kdbg_LBB0_288
kdbg_LBB0_261:
        mov byte[r14], r12b
        mov rdi, r15
        call spaces
        mov rbx, rax
        mov rdi, rax
kdbg_LBB0_262:
        movzx eax, byte[rdi]
        test eax, eax
        je kdbg_LBB0_269
        cmp eax, 9
        je kdbg_LBB0_268
        cmp eax, 32
        je kdbg_LBB0_268
        lea ecx, [rax - 65]
        cmp cl, 25
        ja kdbg_LBB0_267
        or al, 32
        mov byte[rdi], al
kdbg_LBB0_267:
        inc rdi
        jmp kdbg_LBB0_262
kdbg_LBB0_268:
        mov byte[rdi], 0
        inc rdi
kdbg_LBB0_269:
        call spaces
        mov r14b, byte[rbx]
        test r14b, r14b
        je kdbg_LBB0_208
        mov r15, rax
        mov rdi, rbx
        lea rsi, [kdbg_L_str_128]
        call equal
        test eax, eax
        jne kdbg_LBB0_315
        mov rdi, rbx
        lea rsi, [kdbg_L_str_129]
        call equal
        test eax, eax
        jne kdbg_LBB0_315
        mov rdi, rbx
        lea rsi, [kdbg_L_str_109]
        call equal
        test eax, eax
        jne kdbg_LBB0_274
        mov rdi, rbx
        lea rsi, [kdbg_L_str_108]
        call equal
        test eax, eax
        je kdbg_LBB0_282
kdbg_LBB0_274:
        lea rdi, [kdbg_L_str_139]
        call log_line
        lea rdi, [kdbg_L_str_140]
        call log_line
        lea rdi, [kdbg_L_str_141]
        call log_line
        lea rdi, [kdbg_L_str_142]
        call log_line
        lea rdi, [kdbg_L_str_143]
        jmp kdbg_LBB0_207
kdbg_LBB0_275:
        xor r14d, r14d
kdbg_LBB0_276:
        cmp r14, 144
        je kdbg_LBB0_281
        lea rax, [names]
        mov r15, qword[r14 + rax]
        mov rdi, r15
        mov rsi, rbx
        call equal
        add r14, 8
        test eax, eax
        je kdbg_LBB0_276
        mov rdi, r15
        call begin
        lea rdi, [kdbg_L_str_126]
        call append
        lea rax, [regs]
        mov rdi, qword[r14 + rax - 8]
        push 16
        pop rsi
        call hex
kdbg_LBB0_279:
        lea rdi, [line]
        jmp kdbg_LBB0_207
kdbg_LBB0_280:
        lea rdi, [kdbg_L_str_102]
        jmp kdbg_LBB0_207
kdbg_LBB0_281:
        lea rdi, [kdbg_L_str_127]
        jmp kdbg_LBB0_207
kdbg_LBB0_282:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_132]
        call equal
        test eax, eax
        je kdbg_LBB0_285
        mov rdi, r15
        lea rsi, [rbp - 80]
        call expression
        test eax, eax
        je kdbg_LBB0_208
        lea rdi, [kdbg_L_str_144]
        call begin
        mov rdi, qword[rbp - 80]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_145]
        call append
        mov rdi, qword[rbp - 80]
        call number
        jmp kdbg_LBB0_279
kdbg_LBB0_285:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_114]
        call equal
        test eax, eax
        je kdbg_LBB0_289
        mov rdi, r15
        jmp kdbg_LBB0_287
kdbg_LBB0_288:
        lea rdi, [kdbg_L_str_134]
        jmp kdbg_LBB0_207
kdbg_LBB0_289:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_117]
        call equal
        test eax, eax
        je kdbg_LBB0_291
        lea rdi, [path]
kdbg_LBB0_287:
        call load_image
        jmp kdbg_LBB0_208
kdbg_LBB0_291:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_124]
        call equal
        test eax, eax
        je kdbg_LBB0_293
        mov rdi, r15
        call load_map
        jmp kdbg_LBB0_208
kdbg_LBB0_293:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_133]
        call equal
        test eax, eax
        je kdbg_LBB0_302
        mov ecx, 528
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 624]
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB0_311
        mov rbx, rax
        cmp rax, 11
        push 11
        pop rax
        cmovae rbx, rax
        lea r14, [rbp - 616]
        xor r15d, r15d
kdbg_LBB0_296:
        cmp r15, rbx
        je kdbg_LBB0_208
        lea rdi, [kdbg_L_str_49]
        call begin
        imul r12, r15, 48
        mov rdi, qword[rbp + r12 - 624]
        push 16
        pop rsi
        call hex
        lea rdi, [kdbg_L_str_150]
        call append
        mov edi, dword[rbp + r12 - 584]
        call number
        lea rdi, [kdbg_L_str_151]
        call append
        xor r12d, r12d
kdbg_LBB0_298:
        cmp r12, 32
        je kdbg_LBB0_301
        mov al, byte[r14 + r12]
        test al, al
        je kdbg_LBB0_301
        movsx edi, al
        call put
        inc r12
        jmp kdbg_LBB0_298
kdbg_LBB0_301:
        lea rdi, [line]
        call log_line
        inc r15
        add r14, 48
        jmp kdbg_LBB0_296
kdbg_LBB0_302:
        mov rdi, rbx
        lea rsi, [kdbg_L_str_130]
        call equal
        test eax, eax
        jne kdbg_LBB0_304
        mov rdi, rbx
        lea rsi, [kdbg_L_str_131]
        call equal
        test eax, eax
        je kdbg_LBB0_313
kdbg_LBB0_304:
        cmp qword[size], 0
        je kdbg_LBB0_312
        cmp byte[r15], 0
        je kdbg_LBB0_310
        mov rdi, r15
        lea rsi, [rbp - 80]
        call expression
        test eax, eax
        je kdbg_LBB0_208
        mov rcx, qword[rbp - 80]
        mov rax, rcx
        sub rax, qword[base]
        setae sil
        mov rdx, qword[size]
        cmp rax, rdx
        setb dil
        test sil, dil
        jne kdbg_LBB0_309
        mov rax, rcx
        cmp rcx, rdx
        jae kdbg_LBB0_314
kdbg_LBB0_309:
        mov qword[offset], rax
        mov r14b, byte[rbx]
kdbg_LBB0_310:
        and dword[pages], 0
        xor eax, eax
        cmp r14b, 117
        sete al
        mov dword[code], eax
        jmp kdbg_LBB0_208
kdbg_LBB0_311:
        lea rdi, [kdbg_L_str_149]
        jmp kdbg_LBB0_207
kdbg_LBB0_312:
        lea rdi, [kdbg_L_str_146]
        jmp kdbg_LBB0_207
kdbg_LBB0_313:
        lea rdi, [kdbg_L_str_148]
        jmp kdbg_LBB0_207
kdbg_LBB0_314:
        lea rdi, [kdbg_L_str_147]
        jmp kdbg_LBB0_207
kdbg_LBB0_315:
        add rsp, 584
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
        lea rcx, [kdbg_L_str_3]
        mov qword[symbols], rcx
        mov qword[symbols+8], rax
        mov rcx, qword[entry]
        lea rdx, [kdbg_L_str_4]
        mov qword[symbols+16], rdx
        mov qword[symbols+24], rcx
        mov rcx, qword[size]
        lea rdx, [kdbg_L_str_5]
        mov qword[symbols+32], rdx
        mov qword[symbols+40], rcx
        add rax, qword[offset]
        lea rcx, [kdbg_L_str_6]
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
step:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov qword[rbp - 8], 1
        cmp qword[child], 0
        je kdbg_LBB4_6
        cmp dword[state], 1
        jne kdbg_LBB4_7
        cmp byte[rdi], 0
        je kdbg_LBB4_9
        lea rsi, [rbp - 8]
        call expression
        test eax, eax
        je kdbg_LBB4_14
        mov r8, qword[rbp - 8]
        mov rax, -4294967296
        lea rcx, [r8 + rax]
        inc rax
        cmp rcx, rax
        jae kdbg_LBB4_10
        lea rdi, [kdbg_L_str_103]
        jmp kdbg_LBB4_13
kdbg_LBB4_6:
        lea rdi, [kdbg_L_str_101]
        jmp kdbg_LBB4_8
kdbg_LBB4_7:
        lea rdi, [kdbg_L_str_102]
kdbg_LBB4_8:
        add rsp, 16
        pop rbp
        jmp log_line
kdbg_LBB4_9:
        push 1
        pop r8
kdbg_LBB4_10:
        mov rdx, qword[child]
        push 10
        pop rdi
        push 79
        pop rsi
        xor ecx, ecx
        call native_call
        test rax, rax
        js kdbg_LBB4_12
        call save_regs
        mov dword[state], 4
        jmp kdbg_LBB4_14
kdbg_LBB4_12:
        lea rdi, [kdbg_L_str_104]
kdbg_LBB4_13:
        call log_line
kdbg_LBB4_14:
        add rsp, 16
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
kdbg_LBB5_1:
        cmp eax, ecx
        je kdbg_LBB5_4
        mov dl, byte[rsi + rcx]
        test dl, dl
        je kdbg_LBB5_4
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kdbg_LBB5_1
kdbg_LBB5_4:
        mov byte[rdi + rcx], 0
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
        je kdbg_LBB6_1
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
        jle kdbg_LBB6_3
        and dword[pages], 0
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
kdbg_LBB6_5:
        movzx edx, byte[rbx + r14]
        cmp edx, 47
        je kdbg_LBB6_12
        test edx, edx
        je kdbg_LBB6_7
        jmp kdbg_LBB6_13
kdbg_LBB6_12:
        mov ecx, eax
kdbg_LBB6_13:
        cmp dl, 46
        cmove ecx, ebx
        inc rbx
        jmp kdbg_LBB6_5
kdbg_LBB6_7:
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
kdbg_LBB6_8:
        cmp r13d, 2
        je kdbg_LBB6_14
        test r13d, r13d
        lea rsi, [kdbg_L_str_16]
        lea rax, [kdbg_L_str_17]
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
        js kdbg_LBB6_11
        push 6
        pop rdi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        call load_map
        cmp qword[symbols+64], 0
        jne kdbg_LBB6_14
kdbg_LBB6_11:
        inc r13d
        jmp kdbg_LBB6_8
kdbg_LBB6_14:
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
kdbg_LBB6_15:
        movzx r15d, byte[rbx - 3]
        test r15d, r15d
        je kdbg_LBB6_18
        cmp r15d, 37
        je kdbg_LBB6_18
        movsx edi, r15b
        call put
        inc rbx
        jmp kdbg_LBB6_15
kdbg_LBB6_18:
        mov rdi, qword[child]
        push 16
        pop rsi
        call hex
        lea r14, [line]
        test r15b, r15b
        je kdbg_LBB6_20
        mov rdi, rbx
        call append
        jmp kdbg_LBB6_20
kdbg_LBB6_1:
        lea r14, [kdbg_L_str_8]
        jmp kdbg_LBB6_20
kdbg_LBB6_3:
        lea r14, [kdbg_L_str_9]
kdbg_LBB6_20:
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
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[rdi], 0
        je kdbg_LBB7_1
        mov rbx, rdi
        mov rsi, qword[scratch]
        test rsi, rsi
        jne kdbg_LBB7_6
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 16777216
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kdbg_LBB7_4
        mov rsi, rax
        mov qword[image], rax
        add rsi, 8388608
        mov qword[scratch], rsi
kdbg_LBB7_6:
        mov edx, 8388608
        mov rdi, rbx
        call load_bounded
        test rax, rax
        jle kdbg_LBB7_7
        mov r14, rax
        mov r15, qword[scratch]
        cmp rax, 8
        jb kdbg_LBB7_9
        push 8
        pop rsi
        mov rdi, r15
        call little
        mov rcx, 3544421212362126923
        cmp rax, rcx
        jne kdbg_LBB7_9
        cmp r14, 24
        jae kdbg_LBB7_13
        push -1
        pop rax
        jmp kdbg_LBB7_14
kdbg_LBB7_1:
        lea r12, [kdbg_L_str_11]
        jmp kdbg_LBB7_22
kdbg_LBB7_9:
        xor ecx, ecx
        xor edx, edx
        xor eax, eax
kdbg_LBB7_19:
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
        je kdbg_LBB7_21
        lea rdi, [path]
        mov rsi, rbx
        mov edx, 4095
        call copy
kdbg_LBB7_21:
        call builtins
        lea rdi, [kdbg_L_str_15]
        call begin
        lea rdi, [path]
        call append
        lea r12, [line]
        jmp kdbg_LBB7_22
kdbg_LBB7_7:
        lea r12, [kdbg_L_str_13]
        jmp kdbg_LBB7_22
kdbg_LBB7_4:
        lea r12, [kdbg_L_str_12]
        jmp kdbg_LBB7_22
kdbg_LBB7_13:
        lea rdi, [r15 + 16]
        push 8
        pop rsi
        call little
kdbg_LBB7_14:
        lea r12, [kdbg_L_str_14]
        cmp rax, 3
        ja kdbg_LBB7_22
        and eax, 2
        lea r13, [8*rax + 24]
        lea rdi, [r15 + 8]
        push 4
        pop rsi
        call little
        cmp rax, r13
        jne kdbg_LBB7_22
        lea rdi, [r15 + 12]
        push 4
        pop rsi
        call little
        cmp rax, r13
        jb kdbg_LBB7_22
        cmp rax, r14
        jae kdbg_LBB7_22
        mov rdx, 4299161600
        push 1
        pop rcx
        jmp kdbg_LBB7_19
kdbg_LBB7_22:
        mov rdi, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_line
snapshot:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call forget_regs
        mov rdx, qword[child]
        lea rbx, [regs]
        push 10
        pop rdi
        push 71
        pop rsi
        xor ecx, ecx
        mov r8, rbx
        call native_call
        test rax, rax
        js kdbg_LBB8_9
        mov byte[valid], 1
        lea rcx, [symbols+56]
        push 3
        pop rax
kdbg_LBB8_2:
        inc rax
        cmp qword[rcx + 8], 0
        lea rcx, [rcx + 16]
        jne kdbg_LBB8_2
        mov dword[map_end], eax
        xor edx, edx
        lea rsi, [names]
        xor edi, edi
kdbg_LBB8_4:
        cmp rdi, 17
        ja kdbg_LBB8_6
        cmp rax, 2048
        jae kdbg_LBB8_6
        inc rax
        mov r8, qword[rdx + rsi]
        mov r9, qword[rdx + rbx]
        mov qword[rcx - 8], r8
        mov qword[rcx], r9
        inc rdi
        add rcx, 16
        add rdx, 8
        jmp kdbg_LBB8_4
kdbg_LBB8_6:
        mov eax, eax
        shl rax, 4
        lea rcx, [symbols]
        and qword[rax + rcx], 0
        mov rdi, qword[regs]
        push 1
        pop rsi
        call read_live
        test eax, eax
        je kdbg_LBB8_8
        and dword[pages], 0
kdbg_LBB8_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kdbg_LBB8_9:
        lea rdi, [kdbg_L_str_23]
        add rsp, 8
        pop rbx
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
        jg kdbg_LBB10_2
        mov byte[rcx + rax], dil
        inc ecx
        mov dword[pos], ecx
kdbg_LBB10_2:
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
        lea r15, [kdbg_L_str_43]
kdbg_LBB11_1:
        cmp r14, -4
        je kdbg_LBB11_3
        mov ecx, r14d
        and cl, -4
        mov rax, rbx
        shr rax, cl
        and eax, 15
        movsx edi, byte[rax + r15]
        call put
        add r14, -4
        jmp kdbg_LBB11_1
kdbg_LBB11_3:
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
kdbg_LBB12_1:
        mov al, byte[rbx]
        test al, al
        je kdbg_LBB12_4
        cmp dword[pos], 91
        jg kdbg_LBB12_4
        inc rbx
        movsx edi, al
        call put
        jmp kdbg_LBB12_1
kdbg_LBB12_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
little:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
        mov rdx, rcx
kdbg_LBB13_1:
        sub rdx, 1
        jb kdbg_LBB13_3
        shl rax, 8
        movzx ecx, byte[rdi + rcx - 1]
        or rax, rcx
        mov rcx, rdx
        jmp kdbg_LBB13_1
kdbg_LBB13_3:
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
        push rax
        and qword[symbols+64], 0
        lea rbx, [map]
        mov edx, 131072
        mov rsi, rbx
        call load_bounded
        test rax, rax
        jle kdbg_LBB14_1
        mov byte[rax + rbx], 0
        push 1
        pop r12
        push 4
        pop rax
        mov dword[rbp - 44], eax
kdbg_LBB14_3:
        mov r15b, byte[rbx]
        mov r13d, dword[rbp - 44]
        movsxd r14, r13d
        test r15b, r15b
        je kdbg_LBB14_5
        cmp r13d, 2048
        jge kdbg_LBB14_5
        mov rdi, rbx
        call spaces
        mov r13, rax
kdbg_LBB14_8:
        inc rbx
        test r15b, r15b
        je kdbg_LBB14_13
        movzx eax, r15b
        cmp eax, 10
        je kdbg_LBB14_12
        cmp eax, 13
        je kdbg_LBB14_12
        mov r15b, byte[rbx]
        jmp kdbg_LBB14_8
kdbg_LBB14_12:
        mov byte[rbx - 1], 0
        jmp kdbg_LBB14_14
kdbg_LBB14_13:
        dec rbx
kdbg_LBB14_14:
        mov al, byte[r13]
        cmp al, 46
        jne kdbg_LBB14_22
        mov rax, r13
        inc rax
        mov cl, 46
        mov rdx, 4294967809
kdbg_LBB14_16:
        cmp cl, 32
        ja kdbg_LBB14_18
        movzx ecx, cl
        bt rdx, rcx
        jb kdbg_LBB14_19
kdbg_LBB14_18:
        mov cl, byte[rax]
        inc rax
        jmp kdbg_LBB14_16
kdbg_LBB14_22:
        test r12d, r12d
        mov r12d, 0
        je kdbg_LBB14_3
        push 1
        pop r12
        cmp al, 48
        jne kdbg_LBB14_3
        cmp byte[r13 + 1], 120
        jne kdbg_LBB14_3
        add r13, 2
        push -17
        pop rax
        xor r15d, r15d
kdbg_LBB14_26:
        movsx ecx, byte[r13]
        test ecx, ecx
        je kdbg_LBB14_32
        lea edx, [rcx - 48]
        cmp dl, 9
        ja kdbg_LBB14_29
        add ecx, -48
        jmp kdbg_LBB14_31
kdbg_LBB14_29:
        mov edx, ecx
        or edx, 32
        lea esi, [rdx - 97]
        cmp esi, 5
        ja kdbg_LBB14_32
        add edx, -87
        mov ecx, edx
kdbg_LBB14_31:
        shl r15, 4
        mov ecx, ecx
        or r15, rcx
        inc r13
        inc eax
        jmp kdbg_LBB14_26
kdbg_LBB14_19:
        mov byte[rax - 1], 0
        mov rdi, r13
        lea rsi, [kdbg_L_str_19]
        call equal
        push 1
        pop r12
        test eax, eax
        jne kdbg_LBB14_3
        mov rdi, r13
        lea rsi, [kdbg_L_str_20]
        call equal
        test eax, eax
        jne kdbg_LBB14_3
        mov rdi, r13
        lea rsi, [kdbg_L_str_21]
        call equal
        mov r12d, eax
        jmp kdbg_LBB14_3
kdbg_LBB14_32:
        push 1
        pop r12
        cmp eax, -16
        jb kdbg_LBB14_3
        cmp cl, 32
        je kdbg_LBB14_35
        movzx eax, cl
        cmp eax, 9
        jne kdbg_LBB14_3
kdbg_LBB14_35:
        mov rdi, r13
        call spaces
        mov rcx, rax
        mov rsi, 4294967809
kdbg_LBB14_36:
        movzx edx, byte[rcx]
        cmp rdx, 32
        ja kdbg_LBB14_38
        bt rsi, rdx
        jb kdbg_LBB14_39
kdbg_LBB14_38:
        inc rcx
        jmp kdbg_LBB14_36
kdbg_LBB14_39:
        mov byte[rcx], 0
        cmp byte[rax], 0
        push 1
        pop r12
        je kdbg_LBB14_3
        inc dword[rbp - 44]
        shl r14, 4
        lea rcx, [symbols]
        mov qword[r14 + rcx], rax
        mov qword[r14 + rcx + 8], r15
        jmp kdbg_LBB14_3
kdbg_LBB14_5:
        shl r14, 4
        lea rax, [symbols]
        and qword[r14 + rax], 0
        lea rdi, [kdbg_L_str_22]
        call begin
        add r13d, -4
        movsxd rdi, r13d
        call number
        lea rdi, [line]
        jmp kdbg_LBB14_6
kdbg_LBB14_1:
        lea rdi, [kdbg_L_str_18]
kdbg_LBB14_6:
        add rsp, 8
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
kdbg_LBB15_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je kdbg_LBB15_3
        cmp ecx, 9
        jne kdbg_LBB15_4
kdbg_LBB15_3:
        inc rax
        jmp kdbg_LBB15_1
kdbg_LBB15_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
kdbg_LBB16_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kdbg_LBB16_4
        cmp cl, dl
        jne kdbg_LBB16_4
        inc rax
        jmp kdbg_LBB16_1
kdbg_LBB16_4:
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
        jb kdbg_LBB17_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rdi, rax
        call number
kdbg_LBB17_2:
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
        push rbp
        mov rbp, rsp
        cmp qword[live_bytes], 0
        je kdbg_LBB18_2
        and qword[live_bytes], 0
        and dword[pages], 0
        mov rax, qword[entry]
        sub rax, qword[base]
        mov qword[offset], rax
        mov dword[code], 1
kdbg_LBB18_2:
        cmp byte[valid], 1
        jne kdbg_LBB18_4
        movsxd rax, dword[map_end]
        shl rax, 4
        lea rcx, [symbols]
        and qword[rax + rcx], 0
kdbg_LBB18_4:
        mov byte[valid], 0
        pop rbp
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
        jae kdbg_LBB19_1
        lea rdi, [kdbg_L_str_42]
        call log_line
        xor eax, eax
        jmp kdbg_LBB19_6
kdbg_LBB19_1:
        xor ecx, ecx
        lea rdx, [memory]
kdbg_LBB19_2:
        cmp rax, rcx
        je kdbg_LBB19_3
        mov sil, byte[rbp + rcx - 144]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kdbg_LBB19_2
kdbg_LBB19_3:
        sub r14, qword[base]
        mov qword[live_bytes], rax
        mov qword[offset], r14
        mov dword[code], ebx
        push 1
        pop rax
kdbg_LBB19_6:
        add rsp, 128
        pop rbx
        pop r14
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
        ja kdbg_LBB20_2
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
        jmp kdbg_LBB20_4
kdbg_LBB20_2:
        push 114
        pop rdi
        call put
        mov edi, ebx
        call number
        test r14d, r14d
        je kdbg_LBB20_3
        pop rbx
        pop r14
        pop rbp
        ret
kdbg_LBB20_3:
        mov al, 100
kdbg_LBB20_4:
        movsx edi, al
        pop rbx
        pop r14
        pop rbp
        jmp put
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
        je kdbg_LBB21_2
        cmp ebx, 2
        lea rax, [kdbg_L_str_105]
        lea rdi, [kdbg_L_str_106]
        cmove rdi, rax
        call log_line
kdbg_LBB21_2:
        xor eax, eax
        test ebx, ebx
        sete al
        add rsp, 8
        pop rbx
        pop rbp
        ret
save_regs:
        push rbp
        mov rbp, rsp
        cmp byte[valid], 1
        jne kdbg_LBB22_4
        xor eax, eax
        lea rcx, [regs]
        lea rdx, [last]
kdbg_LBB22_2:
        cmp rax, 144
        je kdbg_LBB22_3
        mov rsi, qword[rax + rcx]
        mov qword[rax + rdx], rsi
        add rax, 8
        jmp kdbg_LBB22_2
kdbg_LBB22_3:
        mov byte[changed], 1
kdbg_LBB22_4:
        pop rbp
        jmp forget_regs
control:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rdx, qword[child]
        test rdx, rdx
        je kdbg_LBB23_1
        mov eax, dword[state]
        cmp eax, 3
        jne kdbg_LBB23_5
        lea rdi, [kdbg_L_str_135]
        jmp kdbg_LBB23_2
kdbg_LBB23_1:
        lea rdi, [kdbg_L_str_101]
        jmp kdbg_LBB23_2
kdbg_LBB23_5:
        mov r14d, edi
        mov ecx, edi
        xor ecx, 5
        xor eax, 2
        or eax, ecx
        jne kdbg_LBB23_7
        lea rdi, [kdbg_L_str_102]
        jmp kdbg_LBB23_2
kdbg_LBB23_7:
        mov ebx, esi
        mov ecx, r14d
        push 10
        pop rdi
        push 62
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kdbg_LBB23_8
        cmp r14d, 4
        jne kdbg_LBB23_11
        mov dword[state], 1
        call snapshot
        lea rdi, [kdbg_L_str_44]
        jmp kdbg_LBB23_2
kdbg_LBB23_8:
        lea rdi, [kdbg_L_str_136]
        jmp kdbg_LBB23_2
kdbg_LBB23_11:
        call save_regs
        cmp r14d, 8
        je kdbg_LBB23_14
        cmp r14d, 3
        jne kdbg_LBB23_15
        and qword[child], 0
        and dword[state], 0
        lea rdi, [kdbg_L_str_137]
        jmp kdbg_LBB23_2
kdbg_LBB23_14:
        mov dword[restarting], ebx
        mov dword[state], 3
        pop rbx
        pop r14
        pop rbp
        ret
kdbg_LBB23_15:
        mov dword[state], 2
        lea rdi, [kdbg_L_str_138]
kdbg_LBB23_2:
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
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,104,101,97,112,32,109,101,109,111,114,121,32,102,111,114,32,105,109,97,103,101,32,98,117,102,102,101,114,115,46,0
kdbg_L_str_13:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,109,97,103,101,32,40,101,109,112,116,121,44,32,109,105,115,115,105,110,103,32,111,114,32,108,97,114,103,101,114,32,116,104,97,110,32,56,32,77,105,66,41,46,0
kdbg_L_str_14:
        db 73,110,118,97,108,105,100,32,75,54,52,65,80,80,48,49,32,104,101,97,100,101,114,32,111,114,32,101,110,116,114,121,32,111,102,102,115,101,116,46,0
kdbg_L_str_15:
        db 76,111,97,100,101,100,32,0
kdbg_L_str_16:
        db 46,109,97,112,0
kdbg_L_str_17:
        db 46,100,98,103,0
kdbg_L_str_18:
        db 67,97,110,110,111,116,32,108,111,97,100,32,109,97,112,32,40,108,105,109,105,116,32,49,50,56,32,75,105,66,41,46,0
kdbg_L_str_19:
        db 46,116,101,120,116,0
kdbg_L_str_20:
        db 46,100,97,116,97,0
kdbg_L_str_21:
        db 46,98,115,115,0
kdbg_L_str_22:
        db 83,121,109,98,111,108,115,32,108,111,97,100,101,100,58,32,0
kdbg_L_str_23:
        db 82,101,103,105,115,116,101,114,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
        align 16
names:
        dq kdbg_L_str_24
        dq kdbg_L_str_25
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
kdbg_L_str_24:
        db 114,105,112,0
kdbg_L_str_25:
        db 114,115,112,0
kdbg_L_str_26:
        db 114,102,108,97,103,115,0
kdbg_L_str_27:
        db 114,97,120,0
kdbg_L_str_28:
        db 114,98,120,0
kdbg_L_str_29:
        db 114,99,120,0
kdbg_L_str_30:
        db 114,100,120,0
kdbg_L_str_31:
        db 114,115,105,0
kdbg_L_str_32:
        db 114,100,105,0
kdbg_L_str_33:
        db 114,98,112,0
kdbg_L_str_34:
        db 114,56,0
kdbg_L_str_35:
        db 114,57,0
kdbg_L_str_36:
        db 114,49,48,0
kdbg_L_str_37:
        db 114,49,49,0
kdbg_L_str_38:
        db 114,49,50,0
kdbg_L_str_39:
        db 114,49,51,0
kdbg_L_str_40:
        db 114,49,52,0
kdbg_L_str_41:
        db 114,49,53,0
kdbg_L_str_42:
        db 67,97,110,110,111,116,32,114,101,97,100,32,112,114,111,99,101,115,115,32,109,101,109,111,114,121,32,97,116,32,116,104,105,115,32,97,100,100,114,101,115,115,46,0
kdbg_L_str_43:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
kdbg_L_str_44:
        db 83,117,115,112,101,110,100,101,100,0
kdbg_L_str_45:
        db 82,117,110,110,105,110,103,0
kdbg_L_str_46:
        db 83,116,101,112,112,105,110,103,0
kdbg_L_str_47:
        db 84,101,114,109,105,110,97,116,105,110,103,0
kdbg_L_str_48:
        db 78,111,32,112,114,111,103,114,97,109,32,108,111,97,100,101,100,0
kdbg_L_str_49:
        db 80,73,68,32,0
kdbg_L_str_50:
        db 32,32,0
kdbg_L_str_51:
        db 45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,0
kdbg_L_str_52:
        db 76,73,86,69,32,32,32,32,68,73,83,65,83,83,69,77,66,76,89,0
kdbg_L_str_53:
        db 76,73,86,69,32,32,32,32,68,65,84,65,0
kdbg_L_str_54:
        db 73,77,65,71,69,32,32,32,68,73,83,65,83,83,69,77,66,76,89,0
kdbg_L_str_55:
        db 73,77,65,71,69,32,32,32,68,65,84,65,0
kdbg_L_str_56:
        db 69,110,116,114,121,32,0
kdbg_L_str_57:
        db 32,32,32,83,105,122,101,32,0
kdbg_L_str_58:
        db 62,0
kdbg_L_str_59:
        db 115,121,115,99,97,108,108,0
kdbg_L_str_60:
        db 114,101,116,0
kdbg_L_str_61:
        db 110,111,112,0
kdbg_L_str_62:
        db 99,108,100,0
kdbg_L_str_63:
        db 108,101,97,118,101,0
kdbg_L_str_64:
        db 112,117,115,104,32,0
kdbg_L_str_65:
        db 112,111,112,32,0
kdbg_L_str_66:
        db 109,111,118,32,0
kdbg_L_str_67:
        db 44,32,0
kdbg_L_str_68:
        db 99,97,108,108,32,0
kdbg_L_str_69:
        db 106,109,112,32,0
        align 4
instruction.branch.rel:
        dd kdbg_L_str_70-instruction.branch.rel
        dd kdbg_L_str_71-instruction.branch.rel
        dd kdbg_L_str_72-instruction.branch.rel
        dd kdbg_L_str_73-instruction.branch.rel
        dd kdbg_L_str_74-instruction.branch.rel
        dd kdbg_L_str_75-instruction.branch.rel
        dd kdbg_L_str_76-instruction.branch.rel
        dd kdbg_L_str_77-instruction.branch.rel
        dd kdbg_L_str_78-instruction.branch.rel
        dd kdbg_L_str_79-instruction.branch.rel
        dd kdbg_L_str_80-instruction.branch.rel
        dd kdbg_L_str_81-instruction.branch.rel
        dd kdbg_L_str_82-instruction.branch.rel
        dd kdbg_L_str_83-instruction.branch.rel
        dd kdbg_L_str_84-instruction.branch.rel
        dd kdbg_L_str_85-instruction.branch.rel
kdbg_L_str_70:
        db 106,111,0
kdbg_L_str_71:
        db 106,110,111,0
kdbg_L_str_72:
        db 106,98,0
kdbg_L_str_73:
        db 106,97,101,0
kdbg_L_str_74:
        db 106,101,0
kdbg_L_str_75:
        db 106,110,101,0
kdbg_L_str_76:
        db 106,98,101,0
kdbg_L_str_77:
        db 106,97,0
kdbg_L_str_78:
        db 106,115,0
kdbg_L_str_79:
        db 106,110,115,0
kdbg_L_str_80:
        db 106,112,0
kdbg_L_str_81:
        db 106,110,112,0
kdbg_L_str_82:
        db 106,108,0
kdbg_L_str_83:
        db 106,103,101,0
kdbg_L_str_84:
        db 106,108,101,0
kdbg_L_str_85:
        db 106,103,0
kdbg_L_str_86:
        db 106,109,112,0
kdbg_L_str_87:
        db 108,101,97,32,0
kdbg_L_str_88:
        db 44,32,91,0
kdbg_L_str_89:
        db 116,101,115,116,32,0
kdbg_L_str_90:
        db 97,100,100,32,0
kdbg_L_str_91:
        db 115,117,98,32,0
kdbg_L_str_92:
        db 99,109,112,32,0
kdbg_L_str_93:
        db 120,111,114,32,0
        align 4
instruction.alu.rel:
        dd kdbg_L_str_90-instruction.alu.rel
        dd kdbg_L_str_94-instruction.alu.rel
        dd kdbg_L_str_95-instruction.alu.rel
        dd kdbg_L_str_96-instruction.alu.rel
        dd kdbg_L_str_97-instruction.alu.rel
        dd kdbg_L_str_91-instruction.alu.rel
        dd kdbg_L_str_93-instruction.alu.rel
        dd kdbg_L_str_92-instruction.alu.rel
kdbg_L_str_94:
        db 111,114,32,0
kdbg_L_str_95:
        db 97,100,99,32,0
kdbg_L_str_96:
        db 115,98,98,32,0
kdbg_L_str_97:
        db 97,110,100,32,0
kdbg_L_str_98:
        db 100,98,32,0
        align 16
reg_name.names:
        db 97,120,99,120,100,120,98,120,115,112,98,112,115,105,100,105,0
kdbg_L_str_99:
        db 83,116,101,112,32,99,111,109,112,108,101,116,101,46,0
kdbg_L_str_100:
        db 80,114,111,103,114,97,109,32,116,101,114,109,105,110,97,116,101,100,46,0
kdbg_L_str_101:
        db 78,111,32,112,114,111,103,114,97,109,32,108,111,97,100,101,100,46,32,85,115,101,32,34,108,111,97,100,34,32,99,111,109,109,97,110,100,46,0
kdbg_L_str_102:
        db 80,114,111,103,114,97,109,32,105,115,32,114,117,110,110,105,110,103,0
kdbg_L_str_103:
        db 73,110,118,97,108,105,100,32,115,116,101,112,32,99,111,117,110,116,46,0
kdbg_L_str_104:
        db 67,97,110,110,111,116,32,115,116,101,112,32,109,97,105,110,32,116,104,114,101,97,100,46,0
kdbg_L_str_105:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,46,0
kdbg_L_str_106:
        db 69,120,112,114,101,115,115,105,111,110,32,115,121,110,116,97,120,32,101,114,114,111,114,32,111,114,32,117,110,107,110,111,119,110,32,115,121,109,98,111,108,46,0
kdbg_L_str_107:
        db 62,32,0
kdbg_L_str_108:
        db 104,101,108,112,0
kdbg_L_str_109:
        db 104,0
kdbg_L_str_110:
        db 108,111,97,100,32,60,112,97,116,104,62,32,91,97,114,103,115,93,32,32,32,100,111,108,111,97,100,32,32,32,114,101,108,111,97,100,32,32,32,103,32,32,32,115,116,111,112,32,32,32,116,101,114,109,105,110,97,116,101,32,32,32,100,101,116,97,99,104,32,32,32,113,117,105,116,0
kdbg_L_str_111:
        db 114,32,91,114,101,103,105,115,116,101,114,93,32,32,32,63,32,60,104,101,120,32,101,120,112,114,101,115,115,105,111,110,62,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,102,105,108,101,62,32,32,32,112,115,0
kdbg_L_str_112:
        db 100,32,91,97,100,100,114,101,115,115,93,32,47,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,112,97,117,115,101,100,32,109,101,109,111,114,121,32,47,32,99,111,100,101,32,32,32,32,80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,0
kdbg_L_str_113:
        db 115,32,91,104,101,120,32,99,111,117,110,116,93,32,47,32,70,55,32,32,32,115,116,101,112,32,109,97,105,110,32,116,104,114,101,97,100,32,32,32,32,82,101,103,105,115,116,101,114,115,32,97,114,101,32,114,101,97,100,45,111,110,108,121,46,0
kdbg_L_str_114:
        db 108,111,97,100,0
kdbg_L_str_115:
        db 100,111,108,111,97,100,0
kdbg_L_str_116:
        db 47,80,82,79,71,82,65,77,83,47,83,67,65,78,67,79,68,69,46,66,73,78,0
kdbg_L_str_117:
        db 114,101,108,111,97,100,0
kdbg_L_str_118:
        db 100,101,116,97,99,104,0
kdbg_L_str_119:
        db 115,116,111,112,0
kdbg_L_str_120:
        db 116,101,114,109,105,110,97,116,101,0
kdbg_L_str_121:
        db 115,0
kdbg_L_str_122:
        db 103,0
kdbg_L_str_123:
        db 85,115,101,32,103,32,119,105,116,104,111,117,116,32,97,110,32,97,100,100,114,101,115,115,46,0
kdbg_L_str_124:
        db 108,111,97,100,45,115,121,109,98,111,108,115,0
kdbg_L_str_125:
        db 114,0
kdbg_L_str_126:
        db 32,61,32,0
kdbg_L_str_127:
        db 85,115,101,32,114,32,111,114,32,114,32,60,114,101,103,105,115,116,101,114,62,46,32,82,101,103,105,115,116,101,114,115,32,97,114,101,32,114,101,97,100,45,111,110,108,121,46,0
kdbg_L_str_128:
        db 113,117,105,116,0
kdbg_L_str_129:
        db 101,120,105,116,0
kdbg_L_str_130:
        db 100,0
kdbg_L_str_131:
        db 117,0
kdbg_L_str_132:
        db 63,0
kdbg_L_str_133:
        db 112,115,0
kdbg_L_str_134:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,46,0
kdbg_L_str_135:
        db 87,97,105,116,105,110,103,32,102,111,114,32,116,101,114,109,105,110,97,116,105,111,110,46,0
kdbg_L_str_136:
        db 67,104,105,108,100,32,99,111,110,116,114,111,108,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_137:
        db 80,114,111,103,114,97,109,32,100,101,116,97,99,104,101,100,46,0
kdbg_L_str_138:
        db 82,117,110,110,105,110,103,46,0
kdbg_L_str_139:
        db 108,111,97,100,32,60,102,105,108,101,62,32,32,32,32,114,101,108,111,97,100,32,32,32,32,108,111,97,100,45,115,121,109,98,111,108,115,32,60,71,78,85,32,109,97,112,62,32,32,32,32,112,115,32,32,32,32,113,117,105,116,0
kdbg_L_str_140:
        db 100,32,91,97,100,100,114,101,115,115,93,32,32,32,32,104,101,120,32,100,117,109,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,32,91,97,100,100,114,101,115,115,93,32,32,32,32,98,97,115,105,99,32,120,56,54,45,54,52,32,108,105,115,116,105,110,103,0
kdbg_L_str_141:
        db 63,32,60,101,120,112,114,101,115,115,105,111,110,62,32,32,32,32,104,101,120,32,99,111,110,115,116,97,110,116,115,44,32,115,121,109,98,111,108,115,44,32,98,97,115,101,44,32,101,110,116,114,121,44,32,115,105,122,101,44,32,36,44,32,43,32,45,32,42,32,47,32,40,32,41,0
kdbg_L_str_142:
        db 80,103,85,112,47,80,103,68,110,32,32,32,112,97,103,101,32,32,32,32,32,32,85,112,47,68,111,119,110,32,32,32,99,111,109,109,97,110,100,32,104,105,115,116,111,114,121,32,32,32,32,32,32,69,115,99,32,32,32,99,108,101,97,114,32,47,32,113,117,105,116,0
kdbg_L_str_143:
        db 79,102,102,108,105,110,101,32,105,109,97,103,101,115,32,111,110,108,121,46,32,76,105,118,101,32,114,101,103,105,115,116,101,114,115,44,32,101,120,101,99,117,116,105,111,110,32,99,111,110,116,114,111,108,32,97,110,100,32,98,114,101,97,107,112,111,105,110,116,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_144:
        db 61,32,0
kdbg_L_str_145:
        db 104,32,32,32,32,0
kdbg_L_str_146:
        db 78,111,32,105,109,97,103,101,32,108,111,97,100,101,100,46,0
kdbg_L_str_147:
        db 65,100,100,114,101,115,115,32,111,117,116,115,105,100,101,32,105,109,97,103,101,46,0
kdbg_L_str_148:
        db 85,110,115,117,112,112,111,114,116,101,100,32,99,111,109,109,97,110,100,46,32,84,121,112,101,32,104,101,108,112,32,102,111,114,32,116,104,101,32,97,118,97,105,108,97,98,108,101,32,111,102,102,108,105,110,101,32,99,111,109,109,97,110,100,115,46,0
kdbg_L_str_149:
        db 80,114,111,99,101,115,115,32,115,110,97,112,115,104,111,116,32,117,110,97,118,97,105,108,97,98,108,101,46,0
kdbg_L_str_150:
        db 32,32,32,116,104,114,101,97,100,115,32,0
kdbg_L_str_151:
        db 32,32,32,0
virtual at koldbg_bss
        align 4
state:
        rb 4
        align 8
child:
        rb 8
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
        align 16
executable:
        rb 4096
        align 16
args:
        rb 4096
        align 4
changed:
        rb 1
        align 4
pages:
        rb 4
        align 16
line:
        rb 93
        align 8
scratch:
        rb 8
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
map:
        rb 131073
        align 16
regs:
        rb 144
        align 4
valid:
        rb 1
        align 4
map_end:
        rb 4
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
input:
        rb 93
        align 4
caret:
        rb 4
        align 4
restarting:
        rb 4
        align 16
previous:
        rb 512
        align 4
len:
        rb 4
        align 4
back:
        rb 4
        align 16
history:
        rb 1488
        align 4
hist:
        rb 4
end virtual
