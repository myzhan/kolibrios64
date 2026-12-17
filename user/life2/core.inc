; Generated native x86-64 assembly.
life_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 2105352
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js life2_LBB0_108
        mov qword[active], rax
        mov qword[heap], rax
        add rax, 1052676
        mov qword[next], rax
        mov edi, 500
        mov esi, 400
        call reset
        push 1
        pop rbx
        mov dword[noise], ebx
        mov dword[running], ebx
        mov dword[speed], 50
        mov dword[tool], 9
        call clock_ticks
        or eax, ebx
        mov dword[rng], eax
        cmp byte[r14], 0
        je life2_LBB0_3
        mov rdi, r14
        call load_pattern_file
life2_LBB0_3:
        call clock_ticks
        mov qword[last_tick], rax
        push 2
        pop r13
life2_LBB0_4:
        call paint
        mov al, byte[exit_requested]
life2_LBB0_5:
        test al, 1
        jne life2_LBB0_108
        call pick_pending
        mov r15d, eax
        mov eax, dword[drag]
        xor ecx, ecx
        cmp r15d, 1
        setae cl
        or eax, dword[running]
        lea rdx, [rcx + 2*rcx - 1]
        cmovne rdx, r13
        xor r12d, r12d
        push 15
        pop rdi
        push 7
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
life2_LBB0_7:
        call key_event
        test ax, -256
        je life2_LBB0_67
        test ax, ax
        js life2_LBB0_7
        movzx edx, al
        lea esi, [rdx - 65]
        mov ecx, edx
        or ecx, 32
        cmp esi, 26
        cmovae ecx, edx
        mov edx, dword[edit]
        test edx, edx
        je life2_LBB0_13
        lea eax, [rcx - 48]
        cmp eax, 9
        ja life2_LBB0_33
        mov ecx, dword[digits]
        mov r12d, ebx
        cmp ecx, 3
        jg life2_LBB0_7
        imul edx, dword[value], 10
        test ecx, ecx
        cmove edx, ecx
        inc ecx
        mov dword[digits], ecx
        add edx, eax
        mov dword[value], edx
        jmp life2_LBB0_61
life2_LBB0_13:
        and eax, -33024
        cmp eax, 256
        je life2_LBB0_66
        cmp ecx, 32
        je life2_LBB0_41
        cmp ecx, 92
        je life2_LBB0_41
        cmp ecx, 97
        je life2_LBB0_50
        cmp ecx, 99
        je life2_LBB0_57
        cmp ecx, 102
        je life2_LBB0_51
        cmp ecx, 103
        je life2_LBB0_42
        cmp ecx, 104
        je life2_LBB0_54
        cmp ecx, 108
        je life2_LBB0_52
        cmp ecx, 124
        je life2_LBB0_41
        cmp ecx, 111
        je life2_LBB0_55
        cmp ecx, 113
        je life2_LBB0_65
        cmp ecx, 114
        je life2_LBB0_62
        cmp ecx, 115
        je life2_LBB0_64
        cmp ecx, 118
        je life2_LBB0_63
        cmp ecx, 119
        je life2_LBB0_53
        cmp ecx, 120
        je life2_LBB0_58
        cmp ecx, 121
        je life2_LBB0_56
        mov r12d, ebx
        cmp ecx, 109
        jne life2_LBB0_7
        and qword[notice], 0
        and dword[drag], 0
        xor eax, eax
        cmp dword[bar], 0
        sete al
        mov dword[bar], eax
        jmp life2_LBB0_61
life2_LBB0_33:
        cmp ecx, 8
        je life2_LBB0_39
        cmp ecx, 27
        je life2_LBB0_46
        mov r12d, ebx
        cmp ecx, 13
        jne life2_LBB0_7
        cmp edx, 12
        je life2_LBB0_43
        cmp edx, 14
        jne life2_LBB0_44
        mov eax, dword[value]
        cmp eax, 2
        cmovl eax, ebx
        mov ecx, 999
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[speed], eax
        jmp life2_LBB0_46
life2_LBB0_39:
        mov eax, dword[value]
        cdq
        push 10
        pop rcx
        idiv ecx
        mov dword[value], eax
        mov eax, dword[digits]
        mov r12d, ebx
        test eax, eax
        je life2_LBB0_7
        dec eax
        mov dword[digits], eax
        jmp life2_LBB0_61
life2_LBB0_41:
        cmp dword[running], 0
        je life2_LBB0_47
life2_LBB0_42:
        push 5
        jmp life2_LBB0_59
life2_LBB0_43:
        mov edi, dword[value]
        cmp edi, 5
        push 4
        pop rax
        cmovl edi, eax
        mov eax, 1024
        cmp edi, eax
        cmovge edi, eax
        mov esi, dword[height]
        call reset
        mov edx, dword[edit]
life2_LBB0_44:
        cmp edx, 13
        jne life2_LBB0_46
        mov esi, dword[value]
        cmp esi, 5
        push 4
        pop rax
        cmovl esi, eax
        mov edi, dword[width]
        mov eax, 1024
        cmp esi, eax
        cmovge esi, eax
        call reset
life2_LBB0_46:
        and dword[edit], 0
        jmp life2_LBB0_61
life2_LBB0_47:
        cmp ecx, 32
        push 15
        pop r14
        cmove r14d, ebx
life2_LBB0_48:
        test r14d, r14d
        jle life2_LBB0_61
        call generation
        dec r14d
        jmp life2_LBB0_48
life2_LBB0_50:
        push 3
        jmp life2_LBB0_59
life2_LBB0_51:
        push 14
        jmp life2_LBB0_59
life2_LBB0_52:
        and qword[notice], 0
        and dword[drag], 0
        mov dword[tool], 9
        jmp life2_LBB0_61
life2_LBB0_53:
        push 11
        jmp life2_LBB0_59
life2_LBB0_54:
        and qword[notice], 0
        and dword[drag], 0
        xor eax, eax
        cmp dword[wrap_x], 0
        sete al
        mov dword[wrap_x], eax
        jmp life2_LBB0_61
life2_LBB0_55:
        push 2
        jmp life2_LBB0_59
life2_LBB0_56:
        push 13
        jmp life2_LBB0_59
life2_LBB0_57:
        mov edi, ebx
        jmp life2_LBB0_60
life2_LBB0_58:
        push 12
life2_LBB0_59:
        pop rdi
life2_LBB0_60:
        call command
life2_LBB0_61:
        mov r12d, ebx
        jmp life2_LBB0_7
life2_LBB0_62:
        and qword[notice], 0
        and dword[drag], 0
        xor eax, eax
        cmp dword[noise], 0
        sete al
        mov dword[noise], eax
        jmp life2_LBB0_61
life2_LBB0_63:
        and qword[notice], 0
        and dword[drag], 0
        xor eax, eax
        cmp dword[wrap_y], 0
        sete al
        mov dword[wrap_y], eax
        jmp life2_LBB0_61
life2_LBB0_64:
        and qword[notice], 0
        and dword[drag], 0
        mov dword[tool], 10
        jmp life2_LBB0_61
life2_LBB0_65:
        and qword[notice], 0
        and dword[drag], 0
        mov byte[exit_requested], 1
        jmp life2_LBB0_61
life2_LBB0_66:
        and qword[notice], 0
        and dword[drag], 0
        mov byte[exit_requested], 1
        mov r12d, ebx
life2_LBB0_67:
        test r15d, r15d
        je life2_LBB0_70
        call pick_result
        test rax, rax
        je life2_LBB0_101
        mov rdi, rax
        call load_pattern_file
        mov r12d, ebx
        jmp life2_LBB0_101
life2_LBB0_70:
        mov dword[rbp - 52], r15d
        call pointer_sample
        cmp eax, -1
        je life2_LBB0_78
        mov r15, rax
        shr r15, 32
        movzx r13d, ax
        mov r14d, eax
        shr r14d, 16
        test r15w, 768
        je life2_LBB0_80
        mov ecx, dword[bar]
        test ecx, ecx
        sete dl
        cmp eax, 1310720
        setae al
        or al, dl
        jne life2_LBB0_85
        lea eax, [r13 + 2]
        xor edi, edi
        lea rdx, [edges]
life2_LBB0_74:
        cmp rdi, 15
        je life2_LBB0_79
        movsx ecx, word[rdx + 2*rdi]
        cmp r13d, ecx
        jl life2_LBB0_77
        movsx ecx, word[rdx + 2*rdi + 2]
        cmp eax, ecx
        jl life2_LBB0_89
life2_LBB0_77:
        inc rdi
        jmp life2_LBB0_74
life2_LBB0_78:
        and dword[drag], 0
life2_LBB0_79:
        xor ecx, ecx
        jmp life2_LBB0_100
life2_LBB0_80:
        mov edx, dword[drag]
        xor ecx, ecx
        test edx, edx
        je life2_LBB0_100
        test edx, r15d
        je life2_LBB0_90
        mov r15d, dword[last_x]
        mov esi, r13d
        xor esi, r15d
        mov r8d, dword[last_y]
        mov edi, r14d
        xor edi, r8d
        or edi, esi
        je life2_LBB0_100
        cmp dword[tool], 10
        jne life2_LBB0_94
        mov eax, dword[width]
        mov ecx, eax
        mov edx, r13d
        sub edx, r15d
        add edx, dword[pan_x]
        neg ecx
        cmp eax, edx
        cmovl edx, eax
        cmp ecx, edx
        cmovg edx, ecx
        mov dword[pan_x], edx
        mov eax, dword[height]
        mov ecx, eax
        mov edx, r14d
        sub edx, r8d
        add edx, dword[pan_y]
        neg ecx
        cmp eax, edx
        cmovl edx, eax
        cmp ecx, edx
        cmovg edx, ecx
        mov dword[pan_y], edx
        jmp life2_LBB0_98
life2_LBB0_85:
        mov eax, dword[tool]
        mov edx, eax
        xor edx, 9
        and qword[notice], 0
        or ecx, edx
        jne life2_LBB0_87
        and dword[drag], 0
        mov dword[bar], 1
        jmp life2_LBB0_99
life2_LBB0_87:
        xor ecx, ecx
        and r15d, 512
        setne cl
        inc ecx
        mov dword[drag], ecx
        mov dword[last_x], r13d
        mov dword[anchor_x], r13d
        mov dword[last_y], r14d
        mov dword[anchor_y], r14d
        mov ecx, ebx
        cmp eax, 9
        jne life2_LBB0_100
        and dword[noise], 0
        mov eax, 500
        sub eax, dword[width]
        cdq
        push -2
        pop rcx
        idiv ecx
        sub r13d, dword[pan_x]
        add r13d, eax
        call top
        sub r14d, eax
        shr r15d, 9
        xor r15d, 1
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        call cell
        jmp life2_LBB0_99
life2_LBB0_89:
        call command
        jmp life2_LBB0_99
life2_LBB0_90:
        cmp edx, 2
        jne life2_LBB0_93
        cmp dword[tool], 9
        jne life2_LBB0_93
        mov esi, dword[anchor_x]
        mov dword[rbp - 44], esi
        mov eax, 500
        sub eax, dword[width]
        cdq
        push -2
        pop rcx
        idiv ecx
        mov ecx, esi
        sub ecx, dword[pan_x]
        add ecx, eax
        mov dword[rbp - 48], ecx
        mov r15d, dword[anchor_y]
        call top
        mov esi, r15d
        sub esi, eax
        mov eax, r13d
        mov ecx, dword[rbp - 44]
        sub eax, ecx
        sub ecx, r13d
        cmovl ecx, eax
        mov eax, r14d
        sub eax, r15d
        sub r15d, r14d
        cmovl r15d, eax
        cmp ecx, r15d
        cmova r15d, ecx
        mov edi, dword[rbp - 48]
        mov edx, r15d
        call disk
life2_LBB0_93:
        and dword[drag], 0
        jmp life2_LBB0_99
life2_LBB0_94:
        cmp edx, 1
        jne life2_LBB0_98
        cmp eax, 1310719
        ja life2_LBB0_97
        cmp dword[bar], 0
        jne life2_LBB0_98
life2_LBB0_97:
        mov eax, 500
        sub eax, dword[width]
        cdq
        push 2
        pop rcx
        idiv ecx
        add eax, dword[pan_x]
        mov dword[rbp - 48], eax
        sub r15d, eax
        mov dword[rbp - 44], r8d
        call top
        mov esi, dword[rbp - 44]
        sub esi, eax
        mov edx, r13d
        sub edx, dword[rbp - 48]
        mov ecx, r14d
        sub ecx, eax
        mov edi, r15d
        call line
life2_LBB0_98:
        mov dword[last_x], r13d
        mov dword[last_y], r14d
life2_LBB0_99:
        mov ecx, ebx
life2_LBB0_100:
        or r12d, ecx
        push 2
        pop r13
        mov r15d, dword[rbp - 52]
life2_LBB0_101:
        call clock_ticks
        mov r14, rax
        cmp dword[running], 0
        je life2_LBB0_106
        mov eax, dword[drag]
        or eax, r15d
        jne life2_LBB0_106
        mov rax, r14
        sub rax, qword[last_tick]
        cmp rax, 10
        push 10
        pop rcx
        cmovae rax, rcx
        movsxd r15, dword[speed]
        imul r15, rax
        add r15, qword[credit]
        mov qword[credit], r15
life2_LBB0_104:
        cmp r15, 100
        jb life2_LBB0_107
        add r15, -100
        mov qword[credit], r15
        call generation
        mov r12d, ebx
        jmp life2_LBB0_104
life2_LBB0_106:
        and qword[credit], 0
life2_LBB0_107:
        mov qword[last_tick], r14
        test r12d, r12d
        sete cl
        mov al, byte[exit_requested]
        or cl, al
        test cl, 1
        je life2_LBB0_4
        jmp life2_LBB0_5
life2_LBB0_108:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reset:
        push rbp
        mov rbp, rsp
        and dword[drag], 0
        mov dword[width], edi
        and dword[pan_y], 0
        mov dword[height], esi
        and dword[pan_x], 0
        mov rdi, qword[active]
        mov edx, 1052676
        xor esi, esi
        pop rbp
        jmp memset
load_pattern_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rdi
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        lea rax, [life2_L_str]
        mov qword[notice], rax
        test rbx, rbx
        js life2_LBB2_14
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js life2_LBB2_2
        mov r14, qword[rbp - 112]
        jmp life2_LBB2_4
life2_LBB2_2:
        push -1
        pop r14
life2_LBB2_4:
        lea rax, [r14 - 1]
        cmp rax, 16777214
        ja life2_LBB2_13
        lea rdx, [r14 + 2105352]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js life2_LBB2_13
        xor ecx, ecx
        mov r12d, 32768
        push 5
        pop r15
life2_LBB2_7:
        mov r13, rcx
        cmp r14, rcx
        jle life2_LBB2_9
        mov rax, qword[heap]
        lea rdx, [rax + r13]
        add rdx, 2105352
        mov eax, r14d
        sub eax, r13d
        cmp eax, r12d
        cmovge eax, r12d
        movsxd rcx, eax
        mov rdi, r15
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        lea rcx, [rax + r13]
        test rax, rax
        jg life2_LBB2_7
life2_LBB2_9:
        cmp r14, r13
        jne life2_LBB2_12
        lea rax, [life2_L_str_1]
        mov qword[notice], rax
        mov edi, 2105352
        add rdi, qword[heap]
        mov rsi, r14
        call import_pattern
        test eax, eax
        je life2_LBB2_12
        and qword[notice], 0
life2_LBB2_12:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 2105352
        xor ecx, ecx
        xor r8d, r8d
        call native_call
life2_LBB2_13:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
life2_LBB2_14:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, 4301258752
        mov eax, 500
        sub eax, dword[width]
        push -2
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        mov r15d, dword[pan_x]
        call top
        xor ecx, ecx
        cmp dword[bar], 0
        push 20
        pop rdx
        cmove rdx, rcx
        imul rsi, rdx, 2000
        or rsi, r14
        imul edi, edx, 1026
        add edi, ebx
        sub edi, r15d
        imul r8d, eax, 1026
        sub edi, r8d
        add edi, 1026
        sub ebx, r15d
life2_LBB3_1:
        cmp rdx, 400
        je life2_LBB3_43
        mov r8, qword[active]
        mov r9d, edx
        sub r9d, eax
        xor r10d, r10d
life2_LBB3_3:
        cmp r10, 500
        je life2_LBB3_4
        lea r15d, [rbx + r10]
        mov r11d, 32896
        cmp r15d, dword[width]
        jae life2_LBB3_8
        cmp r9d, dword[height]
        jae life2_LBB3_8
        lea r11d, [rdi + r10]
        movsxd r11, r11d
        cmp byte[r8 + r11 + 1], 0
        mov r11d, 16777215
        cmove r11d, ecx
life2_LBB3_8:
        mov dword[rsi + 4*r10], r11d
        inc r10
        jmp life2_LBB3_3
life2_LBB3_4:
        inc rdx
        add rsi, 2000
        add rdi, 1026
        jmp life2_LBB3_1
life2_LBB3_43:
        cmp dword[bar], 0
        je life2_LBB3_44
        call toolbar_icons
        mov qword[rbp - 48], rax
        xor ecx, ecx
        mov rdx, r14
life2_LBB3_10:
        cmp rcx, 20
        je life2_LBB3_11
        xor esi, esi
life2_LBB3_15:
        cmp rsi, 500
        je life2_LBB3_16
        mov dword[rdx + 4*rsi], 13684944
        inc rsi
        jmp life2_LBB3_15
life2_LBB3_16:
        inc rcx
        add rdx, 2000
        jmp life2_LBB3_10
life2_LBB3_11:
        xor r10d, r10d
        lea rax, [edges]
        mov r8d, 16777215
life2_LBB3_12:
        cmp r10, 15
        je life2_LBB3_13
        mov r15d, 10000536
        cmp r10, 5
        jne life2_LBB3_20
        cmp dword[running], 0
        jne life2_LBB3_27
life2_LBB3_20:
        cmp r10, 6
        jne life2_LBB3_22
        cmp dword[noise], 0
        jne life2_LBB3_27
life2_LBB3_22:
        cmp r10, 8
        jne life2_LBB3_24
        cmp dword[wrap_x], 0
        jne life2_LBB3_27
life2_LBB3_24:
        cmp r10, 7
        sete dl
        cmp dword[wrap_y], 0
        setne sil
        test dl, sil
        jne life2_LBB3_27
        mov edx, dword[tool]
        cmp r10, rdx
        je life2_LBB3_27
        mov edx, dword[edit]
        cmp r10, rdx
        mov r15d, 15198183
        mov ecx, 10000536
        cmove r15d, ecx
life2_LBB3_27:
        movsx r12, word[rax + 2*r10]
        lea r11, [r10 + 1]
        movsx rbx, word[rax + 2*r10 + 2]
        lea r9, [rbx - 2]
        lea r13, [4*r12]
        lea rsi, [r14 + 4*r12]
        add rsi, 2000
        push 1
        pop rdx
life2_LBB3_28:
        cmp rdx, 19
        je life2_LBB3_29
        xor edi, edi
life2_LBB3_33:
        lea rcx, [r12 + rdi]
        cmp rcx, r9
        jge life2_LBB3_34
        test rdi, rdi
        mov ecx, r15d
        cmove ecx, r8d
        cmp rdx, 1
        cmove ecx, r8d
        mov dword[rsi + 4*rdi], ecx
        inc rdi
        jmp life2_LBB3_33
life2_LBB3_34:
        inc rdx
        add rsi, 2000
        jmp life2_LBB3_28
life2_LBB3_29:
        imul edx, r10d, 196
        cmp r10, 14
        mov ecx, 2548
        cmove rdx, rcx
        cmp r10, 13
        mov ecx, 2352
        cmove rdx, rcx
        sub rbx, r12
        add rbx, -2
        mov rcx, qword[rbp - 48]
        lea r10, [rcx + 4*rdx]
        lea r15, [r14 + r13]
        add r15, 6008
        xor r12d, r12d
life2_LBB3_30:
        cmp r12, 14
        je life2_LBB3_31
        xor edx, edx
life2_LBB3_37:
        cmp rdx, 14
        je life2_LBB3_39
        cmp rdx, rbx
        jge life2_LBB3_39
        mov esi, dword[r10 + 4*rdx]
        cmp esi, -1
        je life2_LBB3_42
        mov dword[r15 + 4*rdx], esi
life2_LBB3_42:
        inc rdx
        jmp life2_LBB3_37
life2_LBB3_39:
        inc r12
        add r10, 56
        add r15, 2000
        jmp life2_LBB3_30
life2_LBB3_31:
        mov r10, r11
        jmp life2_LBB3_12
life2_LBB3_13:
        cmp dword[edit], 12
        lea rbx, [value]
        lea rax, [width]
        cmove rax, rbx
        mov esi, dword[rax]
        mov edi, 247
        call number
        cmp dword[edit], 13
        lea rax, [height]
        cmove rax, rbx
        mov esi, dword[rax]
        mov edi, 296
        call number
        cmp dword[edit], 14
        lea rax, [speed]
        cmove rax, rbx
        mov esi, dword[rax]
        mov edi, 350
        call number
life2_LBB3_44:
        mov rdx, qword[notice]
        test rdx, rdx
        je life2_LBB3_52
        add r14, 774000
        mov eax, 387
life2_LBB3_46:
        cmp rax, 400
        je life2_LBB3_51
        xor ecx, ecx
life2_LBB3_48:
        cmp rcx, 500
        je life2_LBB3_49
        mov dword[r14 + 4*rcx], 13684944
        inc rcx
        jmp life2_LBB3_48
life2_LBB3_49:
        inc rax
        add r14, 2000
        jmp life2_LBB3_46
life2_LBB3_51:
        push 4
        pop rdi
        mov esi, 389
        call draw_label
life2_LBB3_52:
        mov edi, 500
        mov esi, 400
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
generation:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd r14, dword[width]
        mov edx, dword[wrap_y]
        mov rax, qword[active]
        movsxd r11, dword[height]
        imul edi, r11d, 1026
        xor esi, esi
        test r14d, r14d
        mov ecx, 0
        cmovg ecx, r14d
        movsxd rdi, edi
        lea r8, [rdi + rax]
        inc r8
        add edi, 1026
        inc rdi
life2_LBB4_1:
        cmp rcx, rsi
        je life2_LBB4_2
        test edx, edx
        je life2_LBB4_11
        mov r9b, byte[r8 + rsi]
        mov byte[rax + rsi + 1], r9b
        mov r9b, byte[rax + rsi + 1027]
        jmp life2_LBB4_13
life2_LBB4_11:
        mov byte[rax + rsi + 1], 0
        xor r9d, r9d
life2_LBB4_13:
        lea r10d, [rdi + rsi]
        movsxd r10, r10d
        mov byte[rax + r10], r9b
        inc rsi
        jmp life2_LBB4_1
life2_LBB4_2:
        lea rdx, [r11 + 1]
        mov esi, dword[wrap_x]
        lea rdi, [rax + 1]
        xor r8d, r8d
life2_LBB4_3:
        cmp r8, rdx
        jg life2_LBB4_4
        test esi, esi
        je life2_LBB4_15
        mov r9b, byte[rdi + r14 - 1]
        mov r10b, byte[rdi]
        jmp life2_LBB4_17
life2_LBB4_15:
        xor r9d, r9d
        xor r10d, r10d
life2_LBB4_17:
        mov byte[rdi - 1], r9b
        mov byte[rdi + r14], r10b
        inc r8
        add rdi, 1026
        jmp life2_LBB4_3
life2_LBB4_4:
        mov rdx, qword[next]
        xor esi, esi
        test r11d, r11d
        mov qword[rbp - 48], r11
        cmovg esi, r11d
        inc esi
        lea rdi, [rax + 2054]
        lea r8, [rdx + 1027]
        push 1
        pop r9
        mov r10d, 1026
life2_LBB4_5:
        cmp r9, rsi
        je life2_LBB4_6
        xor r11d, r11d
life2_LBB4_19:
        cmp rcx, r11
        je life2_LBB4_20
        movzx ebx, byte[rdi + r11 - 1028]
        movzx r12d, byte[rdi + r11 - 1026]
        add r12d, ebx
        movzx ebx, byte[rdi + r11 - 2054]
        movzx r13d, byte[rdi + r11 - 2053]
        add r13d, ebx
        add r13d, r12d
        movzx ebx, byte[rdi + r11 - 2052]
        movzx r12d, byte[rdi + r11 - 2]
        add r12d, ebx
        movzx r15d, byte[rdi + r11 - 1]
        add r15d, r12d
        add r15d, r13d
        movzx ebx, byte[rdi + r11]
        add ebx, r15d
        cmp ebx, 3
        je life2_LBB4_22
        cmp ebx, 2
        jne life2_LBB4_25
        cmp byte[rdi + r11 - 1027], 0
        setne bl
        jmp life2_LBB4_26
life2_LBB4_22:
        mov bl, 1
        jmp life2_LBB4_26
life2_LBB4_25:
        xor ebx, ebx
life2_LBB4_26:
        mov byte[r8 + r11], bl
        inc r11
        jmp life2_LBB4_19
life2_LBB4_20:
        inc r9
        add rdi, r10
        add r8, r10
        jmp life2_LBB4_5
life2_LBB4_6:
        mov qword[active], rdx
        mov qword[next], rax
        cmp dword[noise], 0
        je life2_LBB4_28
        call random_word
        mov ecx, 300
        xor edx, edx
        div ecx
        test edx, edx
        je life2_LBB4_8
life2_LBB4_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
life2_LBB4_8:
        call random_word
        mov ecx, eax
        mov r15, qword[rbp - 48]
        cmp r14d, r15d
        mov eax, r15d
        cmovl eax, r14d
        lea eax, [rax + 2*rax]
        push 4
        pop rsi
        cdq
        idiv esi
        cmp eax, 2
        push 1
        pop rsi
        cmovge esi, eax
        mov eax, ecx
        xor edx, edx
        div esi
        mov ebx, edx
        call random_word
        sub r14d, ebx
        xor edx, edx
        div r14d
        mov r14d, edx
        call random_word
        sub r15d, ebx
        xor edx, edx
        div r15d
        mov r15d, edx
        call random_word
        push 10
        pop rcx
        xor edx, edx
        div ecx
        cmp edx, 2
        ja life2_LBB4_27
        shr ebx, 1
        add r14d, ebx
        add r15d, ebx
        mov edi, r14d
        mov esi, r15d
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp disk
life2_LBB4_27:
        mov r12d, r14d
        add r12d, ebx
        call random_word
        and eax, 1
        neg eax
        and ebx, eax
        add ebx, r15d
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp line
import_pattern:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 32]
        and qword[r15], 0
        lea rdx, [measure]
        mov rcx, r15
        call life_pattern
        test eax, eax
        sete dl
        mov edi, dword[r15]
        mov ecx, dword[r15 + 4]
        mov eax, 1025
        cmp edi, eax
        setge sil
        cmp ecx, eax
        setge r8b
        or r8b, sil
        xor eax, eax
        or r8b, dl
        jne life2_LBB5_2
        mov eax, dword[width]
        mov esi, 1014
        cmp edi, esi
        cmovge edi, esi
        add edi, 10
        cmp eax, edi
        cmovg edi, eax
        mov eax, dword[height]
        cmp ecx, esi
        cmovl esi, ecx
        add esi, 10
        cmp eax, esi
        cmovg esi, eax
        call reset
        lea rdx, [put]
        mov rdi, r14
        mov rsi, rbx
        xor ecx, ecx
        call life_pattern
        and dword[noise], 0
        push 1
        pop rax
life2_LBB5_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
life_pattern:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov qword[rbp - 120], rcx
        mov qword[rbp - 56], rdx
        mov r15, rsi
        mov r12, rdi
        lea rbx, [rdi + rsi]
        lea rdx, [life2_L_str_2]
        mov rsi, rbx
        call prefix
        test eax, eax
        je life2_LBB6_2
        push 10
        jmp life2_LBB6_4
life2_LBB6_2:
        lea rdx, [life2_L_str_3]
        mov rdi, r12
        mov rsi, rbx
        call prefix
        test eax, eax
        je life2_LBB6_24
        push 12
life2_LBB6_4:
        pop rdx
        lea rax, [r12 + rdx]
        xor ecx, ecx
        mov rsi, 4294976000
life2_LBB6_6:
        lea rdi, [rax + rcx]
        cmp rdi, rbx
        jae life2_LBB6_10
        movzx edi, byte[rdi]
        cmp rdi, 32
        ja life2_LBB6_10
        bt rsi, rdi
        jae life2_LBB6_10
        inc rcx
        jmp life2_LBB6_6
life2_LBB6_10:
        sub r15, rdx
        xor r14d, r14d
        cmp r15, rcx
        je life2_LBB6_83
        cmp byte[rax + rcx], 10
        jne life2_LBB6_83
        cmp byte[r12 + 5], 66
        jne life2_LBB6_55
        mov rdx, rcx
        not rdx
        add rdx, r15
        cmp rdx, 4
        jl life2_LBB6_83
        movzx edx, word[rax + rcx + 1]
        mov dword[rbp - 44], edx
        test edx, edx
        je life2_LBB6_83
        movzx edx, word[rax + rcx + 3]
        test dx, dx
        je life2_LBB6_83
        movzx esi, dx
        mov r14d, esi
        mov edx, dword[rbp - 44]
        imul r14d, edx
        lea r13, [rax + rcx]
        add r13, 5
        shr edx, 1
        mov dword[rbp - 60], edx
        shr esi, 1
        mov dword[rbp - 104], esi
        xor r15d, r15d
        mov rcx, qword[rbp - 56]
life2_LBB6_17:
        cmp r13, rbx
        jae life2_LBB6_81
        mov r12d, r14d
        sub r12d, r15d
        jbe life2_LBB6_81
        mov al, byte[r13]
        test rcx, rcx
        je life2_LBB6_22
        test al, al
        jne life2_LBB6_22
        mov eax, r15d
        xor edx, edx
        div dword[rbp - 44]
        mov edi, edx
        sub edi, dword[rbp - 60]
        sub eax, dword[rbp - 104]
        mov esi, eax
        mov rdx, qword[rbp - 120]
        call qword[rbp - 56]
        mov rcx, qword[rbp - 56]
        mov al, byte[r13]
life2_LBB6_22:
        movzx eax, al
        cmp al, 2
        push 1
        pop rdx
        cmovb eax, edx
        movzx eax, al
        cmp r12d, eax
        jb life2_LBB6_81
        add r15d, eax
        inc r13
        jmp life2_LBB6_17
life2_LBB6_24:
        xor r14d, r14d
        cmp r15, 54
        jb life2_LBB6_83
        cmp byte[r12], 66
        jne life2_LBB6_83
        cmp byte[r12 + 1], 77
        jne life2_LBB6_83
        cmp dword[r12 + 14], 40
        jne life2_LBB6_83
        cmp word[r12 + 26], 1
        jne life2_LBB6_83
        cmp dword[r12 + 30], 0
        jne life2_LBB6_83
        mov eax, dword[r12 + 10]
        mov r13d, dword[r12 + 18]
        mov r8d, dword[r12 + 22]
        mov ecx, -65536
        lea edx, [rcx + r13]
        cmp edx, -65535
        setb dl
        test r8d, r8d
        sete sil
        mov dword[rbp - 72], r8d
        add ecx, r8d
        cmp ecx, -131071
        setb cl
        or cl, sil
        cmp eax, 54
        setb sil
        or sil, dl
        or sil, cl
        test sil, 1
        jne life2_LBB6_83
        mov eax, eax
        mov qword[rbp - 96], rax
        sub r15, rax
        jb life2_LBB6_83
        movzx esi, word[r12 + 28]
        movzx r8d, si
        mov eax, r8d
        and eax, -9
        cmp eax, 16
        je life2_LBB6_35
        cmp r8d, 32
        ja life2_LBB6_83
        mov eax, r8d
        mov rcx, 4294967570
        bt rcx, rax
        jae life2_LBB6_83
life2_LBB6_35:
        mov eax, dword[rbp - 72]
        mov r9d, eax
        neg r9d
        cmovs r9d, eax
        mov ecx, r13d
        imul ecx, r8d
        add ecx, 31
        shr ecx, 3
        and ecx, 268435452
        xor r14d, r14d
        mov rax, r15
        xor edx, edx
        mov qword[rbp - 152], rcx
        div rcx
        cmp rax, r9
        jb life2_LBB6_83
        xor r10d, r10d
        cmp si, 8
        ja life2_LBB6_39
        mov r10d, dword[r12 + 46]
        push 1
        pop rax
        mov ecx, r8d
        shl eax, cl
        test r10d, r10d
        cmove r10d, eax
        xor r14d, r14d
        cmp r10d, eax
        ja life2_LBB6_83
        mov rax, qword[rbp - 96]
        add eax, -54
        lea ecx, [4*r10]
        cmp eax, ecx
        jb life2_LBB6_83
life2_LBB6_39:
        push 1
        pop r14
        cmp qword[rbp - 56], 0
        je life2_LBB6_83
        add qword[rbp - 96], r12
        mov r11d, r8d
        shr r11d, 3
        push -1
        pop rax
        mov ecx, r8d
        shl eax, cl
        not eax
        mov dword[rbp - 60], eax
        mov eax, r13d
        shr eax, 1
        mov ecx, r9d
        shr ecx, 1
        mov dword[rbp - 124], ecx
        neg eax
        mov dword[rbp - 128], eax
        add r13, r13
        xor ebx, ebx
        mov qword[rbp - 144], r9
        mov qword[rbp - 160], r13
        mov word[rbp - 66], si
life2_LBB6_41:
        cmp ebx, r9d
        je life2_LBB6_81
        mov r14d, ebx
        not r14d
        add r14d, r9d
        cmp dword[rbp - 72], 0
        cmovs r14d, ebx
        imul r14, qword[rbp - 152]
        add r14, qword[rbp - 96]
        mov eax, ebx
        sub eax, dword[rbp - 124]
        mov dword[rbp - 132], eax
        xor r9d, r9d
        mov edi, dword[rbp - 128]
        xor r15d, r15d
        xor edx, edx
        mov dword[rbp - 136], ebx
        mov qword[rbp - 168], r14
life2_LBB6_43:
        cmp r13, r15
        je life2_LBB6_54
        cmp si, 8
        mov dword[rbp - 44], edx
        ja life2_LBB6_47
        mov eax, edx
        shr eax, 3
        movzx eax, byte[r14 + rax]
        and edx, 7
        add edx, r8d
        mov cl, 8
        sub cl, dl
        shr eax, cl
        and eax, dword[rbp - 60]
        cmp eax, r10d
        jae life2_LBB6_53
        mov eax, eax
        movzx ecx, byte[r12 + 4*rax + 54]
        movzx edx, byte[r12 + 4*rax + 55]
        add edx, ecx
        movzx eax, byte[r12 + 4*rax + 56]
        jmp life2_LBB6_50
life2_LBB6_47:
        cmp r8d, 16
        jne life2_LBB6_49
        mov eax, r15d
        and eax, -2
        movzx eax, word[r14 + rax]
        mov ecx, eax
        and ecx, 31
        mov edx, eax
        shr edx, 5
        and edx, 31
        add edx, ecx
        shr eax, 10
        and eax, 31
        add eax, edx
        imul eax, eax, 255
        xor edx, edx
        mov cx, 31
        div cx
        movzx eax, ax
        jmp life2_LBB6_51
life2_LBB6_49:
        mov eax, r9d
        movzx ecx, byte[r14 + rax]
        movzx edx, byte[r14 + rax + 1]
        add edx, ecx
        movzx eax, byte[r14 + rax + 2]
life2_LBB6_50:
        add eax, edx
life2_LBB6_51:
        cmp eax, 384
        jb life2_LBB6_53
        mov esi, dword[rbp - 132]
        mov rdx, qword[rbp - 120]
        mov ebx, r8d
        mov r13, r10
        mov r14d, r11d
        mov dword[rbp - 112], edi
        mov qword[rbp - 104], r15
        mov r15, r9
        call qword[rbp - 56]
        mov r9, r15
        mov r15, qword[rbp - 104]
        mov edi, dword[rbp - 112]
        mov r11d, r14d
        mov r14, qword[rbp - 168]
        mov r10, r13
        mov r8d, ebx
        mov ebx, dword[rbp - 136]
        movzx esi, word[rbp - 66]
        mov r13, qword[rbp - 160]
life2_LBB6_53:
        mov edx, dword[rbp - 44]
        add edx, r8d
        add r15, 2
        inc edi
        add r9d, r11d
        jmp life2_LBB6_43
life2_LBB6_54:
        inc ebx
        mov r9, qword[rbp - 144]
        jmp life2_LBB6_41
life2_LBB6_55:
        lea rdx, [rbp - 76]
        and dword[rdx], 0
        lea rdx, [rbp - 64]
        and dword[rdx], 0
        lea r12, [rax + rcx]
        inc r12
        push 1
        pop r14
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 112], rbx
life2_LBB6_56:
        cmp r12, rbx
        jae life2_LBB6_83
        cmp byte[r12], 0
        je life2_LBB6_83
        mov qword[rbp - 88], r12
        xor r13d, r13d
life2_LBB6_59:
        lea r15, [r12 + r13]
        cmp r15, rbx
        jae life2_LBB6_63
        movzx eax, byte[r15]
        cmp eax, 13
        ja life2_LBB6_62
        mov edx, 9217
        bt edx, eax
        jb life2_LBB6_63
life2_LBB6_62:
        inc r13
        jmp life2_LBB6_59
life2_LBB6_63:
        cmp r12, r15
        jae life2_LBB6_76
        cmp byte[r12], 35
        jne life2_LBB6_69
        cmp r13, 2
        jl life2_LBB6_76
        movzx eax, byte[r12 + 1]
        or eax, 32
        cmp eax, 112
        jne life2_LBB6_76
        lea rax, [r12 + 2]
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 88]
        mov rsi, r15
        lea rdx, [rbp - 76]
        call coordinate
        test eax, eax
        je life2_LBB6_82
        lea rdi, [rbp - 88]
        mov rsi, r15
        lea rdx, [rbp - 64]
        call coordinate
        mov rcx, qword[rbp - 56]
        test eax, eax
        jne life2_LBB6_76
        jmp life2_LBB6_82
life2_LBB6_69:
        mov ebx, dword[rbp - 76]
        mov eax, dword[rbp - 64]
        mov dword[rbp - 44], eax
        mov r14, r12
life2_LBB6_70:
        cmp r14, r15
        jae life2_LBB6_75
        test rcx, rcx
        je life2_LBB6_74
        cmp byte[r14], 42
        jne life2_LBB6_74
        mov edi, ebx
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 120]
        call qword[rbp - 56]
        mov rcx, qword[rbp - 56]
life2_LBB6_74:
        inc r14
        inc ebx
        jmp life2_LBB6_70
life2_LBB6_75:
        mov qword[rbp - 88], r14
        mov eax, dword[rbp - 44]
        inc eax
        mov dword[rbp - 64], eax
        push 1
        pop r14
        mov rbx, qword[rbp - 112]
life2_LBB6_76:
        cmp r15, rbx
        jae life2_LBB6_78
        xor r15d, r15d
        cmp byte[r12 + r13], 13
        sete r15b
        add r15, r12
        add r15, r13
life2_LBB6_78:
        cmp r15, rbx
        jae life2_LBB6_80
        xor eax, eax
        cmp byte[r15], 10
        sete al
        add r15, rax
life2_LBB6_80:
        mov r12, r15
        jmp life2_LBB6_56
life2_LBB6_81:
        push 1
        pop r14
        jmp life2_LBB6_83
life2_LBB6_82:
        xor r14d, r14d
life2_LBB6_83:
        mov eax, r14d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
life2_LCPI7_0:
        dd 1
        dd 1
        db 4 dup 0
        db 4 dup 0
measure:
        push rbp
        mov rbp, rsp
        movd xmm0, esi
        movd xmm1, edi
        punpckldq xmm1, xmm0
        pxor xmm0, xmm0
        pxor xmm2, xmm2
        pcmpgtd xmm2, xmm1
        paddd xmm1, xmm1
        psubd xmm0, xmm1
        movq xmm3, qword[rdx]
        por xmm1, dqword[life2_LCPI7_0]
        pand xmm0, xmm2
        pandn xmm2, xmm1
        por xmm2, xmm0
        movdqa xmm0, xmm3
        pcmpgtd xmm0, xmm2
        pand xmm3, xmm0
        pandn xmm0, xmm2
        por xmm0, xmm3
        movq qword[rdx], xmm0
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        mov eax, dword[width]
        push 2
        pop rcx
        cdq
        idiv ecx
        add edi, eax
        mov eax, dword[height]
        cdq
        idiv ecx
        add esi, eax
        push 1
        pop rdx
        pop rbp
        jmp cell
prefix:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
life2_LBB9_1:
        mov r8b, byte[rdx]
        test r8b, r8b
        je life2_LBB9_2
        xor eax, eax
        cmp rdi, rsi
        je life2_LBB9_3
        cmp byte[rdi], r8b
        jne life2_LBB9_3
        inc rdx
        inc rdi
        jmp life2_LBB9_1
life2_LBB9_2:
        mov eax, ecx
life2_LBB9_3:
        pop rbp
        ret
coordinate:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
life2_LBB10_1:
        cmp rcx, rsi
        jae life2_LBB10_2
        movzx r9d, byte[rcx]
        cmp r9d, 32
        je life2_LBB10_5
        cmp r9d, 9
        jne life2_LBB10_6
life2_LBB10_5:
        inc rcx
        jmp life2_LBB10_1
life2_LBB10_2:
        xor r8d, r8d
        jmp life2_LBB10_9
life2_LBB10_6:
        cmp r9d, 45
        sete r8b
        cmp r9d, 43
        je life2_LBB10_8
        cmp r9d, 45
        jne life2_LBB10_9
life2_LBB10_8:
        inc rcx
life2_LBB10_9:
        cmp rcx, rsi
        je life2_LBB10_18
        mov r9b, byte[rcx]
        add r9b, -58
        cmp r9b, -10
        jb life2_LBB10_18
        xor eax, eax
life2_LBB10_12:
        cmp rcx, rsi
        jae life2_LBB10_17
        movzx r9d, byte[rcx]
        lea r10d, [r9 - 48]
        cmp r10b, 9
        ja life2_LBB10_17
        cmp eax, 100000
        jg life2_LBB10_15
        imul eax, eax, 10
        inc rcx
        add eax, r9d
        add eax, -48
        jmp life2_LBB10_12
life2_LBB10_17:
        mov qword[rdi], rcx
        mov ecx, eax
        neg ecx
        test r8b, r8b
        cmove ecx, eax
        mov dword[rdx], ecx
        push 1
        pop rax
        jmp life2_LBB10_18
life2_LBB10_15:
        xor eax, eax
life2_LBB10_18:
        pop rbp
        ret
cell:
        cmp edi, dword[width]
        jae life2_LBB11_3
        cmp esi, dword[height]
        jae life2_LBB11_3
        push rbp
        mov rbp, rsp
        mov rax, qword[active]
        imul ecx, esi, 1026
        add edi, 1026
        add edi, ecx
        movsxd rcx, edi
        mov byte[rax + rcx + 1], dl
        pop rbp
life2_LBB11_3:
        ret
top:
        push rbp
        mov rbp, rsp
        cmp dword[bar], 0
        mov ecx, 400
        mov eax, 420
        cmove eax, ecx
        sub eax, dword[height]
        push 2
        pop rcx
        cdq
        idiv ecx
        add eax, dword[pan_y]
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov byte[rbp - 1], 0
        xor ecx, ecx
        push 10
        pop r8
life2_LBB13_1:
        mov eax, esi
        cdq
        idiv r8d
        add dl, 48
        mov byte[rbp + rcx - 2], dl
        add esi, -10
        lea rdx, [rcx - 1]
        cmp esi, -20
        ja life2_LBB13_3
        mov esi, eax
        cmp rcx, -3
        mov rcx, rdx
        jne life2_LBB13_1
life2_LBB13_3:
        add rdx, rbp
        dec rdx
        push 6
        pop rsi
        call draw_label
        add rsp, 16
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        call glyphs
        mov ecx, r14d
        mov edx, r15d
        imul rcx, rcx, 2000
        lea rdx, [rcx + 4*rdx]
        mov rcx, 4301258752
        add rcx, rdx
life2_LBB14_1:
        cmp byte[rbx], 0
        je life2_LBB14_10
        mov rdx, rcx
        xor esi, esi
life2_LBB14_3:
        cmp rsi, 9
        je life2_LBB14_11
        lea rdi, [rax + rsi]
        xor r8d, r8d
life2_LBB14_5:
        cmp r8, 6
        je life2_LBB14_6
        movzx r9d, byte[rbx]
        lea r9, [r9 + 8*r9]
        movzx r9d, byte[rdi + r9]
        bt r9d, r8d
        jae life2_LBB14_9
        and dword[rdx + 4*r8], 0
life2_LBB14_9:
        inc r8
        jmp life2_LBB14_5
life2_LBB14_6:
        inc rsi
        add rdx, 2000
        jmp life2_LBB14_3
life2_LBB14_11:
        inc rbx
        add rcx, 24
        jmp life2_LBB14_1
life2_LBB14_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
command:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and qword[notice], 0
        and dword[drag], 0
        lea eax, [rdi - 12]
        cmp eax, 3
        jb life2_LBB15_26
        lea eax, [rdi - 9]
        cmp eax, 2
        jb life2_LBB15_24
        cmp edi, 11
        je life2_LBB15_25
        cmp edi, 1
        je life2_LBB15_13
        cmp edi, 2
        je life2_LBB15_15
        cmp edi, 3
        je life2_LBB15_17
        cmp edi, 4
        je life2_LBB15_19
        cmp edi, 5
        je life2_LBB15_20
        cmp edi, 6
        je life2_LBB15_21
        cmp edi, 7
        je life2_LBB15_23
        cmp edi, 8
        je life2_LBB15_22
        test edi, edi
        jne life2_LBB15_30
        xor eax, eax
        cmp dword[bar], 0
        sete al
        mov dword[bar], eax
        jmp life2_LBB15_30
life2_LBB15_26:
        mov dword[bar], 1
        mov dword[edit], edi
        cmp edi, 12
        jne life2_LBB15_28
        mov eax, dword[width]
        jmp life2_LBB15_29
life2_LBB15_24:
        mov dword[tool], edi
        jmp life2_LBB15_30
life2_LBB15_28:
        cmp edi, 13
        lea rax, [height]
        lea rcx, [speed]
        cmove rcx, rax
        mov eax, dword[rcx]
life2_LBB15_29:
        mov dword[value], eax
        and dword[digits], 0
        jmp life2_LBB15_30
life2_LBB15_21:
        xor eax, eax
        cmp dword[noise], 0
        sete al
        mov dword[noise], eax
        jmp life2_LBB15_30
life2_LBB15_13:
        mov edi, dword[width]
        mov esi, dword[height]
        jmp life2_LBB15_14
life2_LBB15_22:
        xor eax, eax
        cmp dword[wrap_x], 0
        sete al
        mov dword[wrap_x], eax
        jmp life2_LBB15_30
life2_LBB15_23:
        xor eax, eax
        cmp dword[wrap_y], 0
        sete al
        mov dword[wrap_y], eax
        jmp life2_LBB15_30
life2_LBB15_17:
        lea rbx, [rbp - 16]
        mov rdi, rbx
        call about_data
        mov rsi, qword[rbx]
        mov rdi, rax
        call import_pattern
        test eax, eax
        je life2_LBB15_30
        mov dword[running], 1
        jmp life2_LBB15_30
life2_LBB15_20:
        xor eax, eax
        cmp dword[running], 0
        sete al
        mov dword[running], eax
        and qword[credit], 0
        jmp life2_LBB15_30
life2_LBB15_19:
        mov byte[exit_requested], 1
        jmp life2_LBB15_30
life2_LBB15_25:
        cmp dword[bar], 0
        mov eax, 400
        mov esi, 380
        cmove esi, eax
        mov edi, 500
life2_LBB15_14:
        add rsp, 8
        pop rbx
        pop rbp
        jmp reset
life2_LBB15_15:
        call open_file_dialog
        test rax, rax
        jns life2_LBB15_30
        lea rax, [life2_L_str_4]
        mov qword[notice], rax
life2_LBB15_30:
        add rsp, 8
        pop rbx
        pop rbp
        ret
disk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, edx
        mov ebx, esi
        sub ebx, edx
        xor eax, eax
        test ebx, ebx
        cmovle ebx, eax
        mov r9d, dword[height]
        dec r9d
        mov qword[rbp - 56], rsi
        lea ecx, [r12 + rsi]
        cmp r9d, ecx
        cmovge r9d, ecx
        mov dword[rbp - 48], r9d
        mov ecx, edi
        sub ecx, edx
        test ecx, ecx
        cmovle ecx, eax
        mov dword[rbp - 44], ecx
        mov r15d, dword[width]
        dec r15d
        lea eax, [r12 + rdi]
        cmp r15d, eax
        cmovge r15d, eax
        imul r12d, r12d
        neg edi
        mov qword[rbp - 64], rdi
life2_LBB16_1:
        cmp ebx, dword[rbp - 48]
        jg life2_LBB16_8
        mov r14d, ebx
        sub r14d, dword[rbp - 56]
        imul r14d, r14d
        mov eax, dword[rbp - 44]
        mov r13d, eax
life2_LBB16_3:
        cmp r13d, r15d
        jg life2_LBB16_4
        lea eax, [rdi + r13]
        imul eax, eax
        add eax, r14d
        cmp eax, r12d
        ja life2_LBB16_7
        mov edi, r13d
        mov esi, ebx
        xor edx, edx
        call cell
        mov rdi, qword[rbp - 64]
life2_LBB16_7:
        inc r13d
        jmp life2_LBB16_3
life2_LBB16_4:
        inc ebx
        jmp life2_LBB16_1
life2_LBB16_8:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, esi
        mov r12d, edi
        xor eax, eax
        mov edi, ecx
        sub edi, esi
        setg al
        xor r8d, r8d
        mov esi, edx
        sub esi, r12d
        setg r8b
        mov r14d, r12d
        mov dword[rbp - 44], edx
        sub r14d, edx
        cmovl r14d, esi
        mov edx, r15d
        mov dword[rbp - 64], ecx
        sub edx, ecx
        cmovl edx, edi
        mov ecx, edx
        neg ecx
        mov dword[rbp - 56], ecx
        mov ebx, r14d
        mov dword[rbp - 60], edx
        sub ebx, edx
        lea ecx, [2*r8 - 1]
        mov dword[rbp - 52], ecx
        lea eax, [2*rax - 1]
        mov dword[rbp - 48], eax
        xor r13d, r13d
life2_LBB17_1:
        mov edi, r12d
        mov esi, r15d
        push 1
        pop rdx
        call cell
        cmp r15d, dword[rbp - 64]
        jne life2_LBB17_4
        cmp r12d, dword[rbp - 44]
        je life2_LBB17_3
life2_LBB17_4:
        lea eax, [rbx + rbx]
        cmp eax, dword[rbp - 56]
        mov ecx, dword[rbp - 60]
        cmovl ecx, r13d
        mov edx, dword[rbp - 52]
        cmovl edx, r13d
        sub ebx, ecx
        add r12d, edx
        cmp eax, r14d
        mov eax, r14d
        cmovg eax, r13d
        mov ecx, dword[rbp - 48]
        cmovg ecx, r13d
        add eax, ebx
        add r15d, ecx
        mov ebx, eax
        jmp life2_LBB17_1
life2_LBB17_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
random_word:
        push rbp
        mov rbp, rsp
        mov eax, dword[rng]
        mov ecx, eax
        shl ecx, 13
        xor ecx, eax
        mov edx, ecx
        shr edx, 17
        xor edx, ecx
        mov eax, edx
        shl eax, 5
        xor eax, edx
        mov dword[rng], eax
        pop rbp
        ret
life2_L_str:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,112,97,116,116,101,114,110,0
life2_L_str_1:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,112,97,116,116,101,114,110,0
life2_L_str_2:
        db 35,76,105,102,101,32,49,46,48,53,0
life2_L_str_3:
        db 35,76,105,102,101,66,105,110,32,50,46,48,0
        align 16
edges:
        dw 1
        dw 10
        dw 28
        dw 46
        dw 64
        dw 87
        dw 105
        dw 123
        dw 141
        dw 164
        dw 182
        dw 205
        dw 228
        dw 277
        dw 331
        dw 395
life2_L_str_4:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,70,105,108,101,115,0
virtual at life2_bss
        align 8
active:
        rb 8
        align 8
heap:
        rb 8
        align 8
next:
        rb 8
        align 4
noise:
        rb 4
        align 4
running:
        rb 4
        align 4
speed:
        rb 4
        align 4
tool:
        rb 4
        align 4
rng:
        rb 4
        align 8
last_tick:
        rb 8
        align 4
exit_requested:
        rb 1
        align 4
drag:
        rb 4
        align 8
credit:
        rb 8
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 4
pan_y:
        rb 4
        align 4
pan_x:
        rb 4
        align 8
notice:
        rb 8
        align 4
bar:
        rb 4
        align 4
wrap_x:
        rb 4
        align 4
wrap_y:
        rb 4
        align 4
edit:
        rb 4
        align 4
value:
        rb 4
        align 4
digits:
        rb 4
        align 4
last_x:
        rb 4
        align 4
anchor_x:
        rb 4
        align 4
last_y:
        rb 4
        align 4
anchor_y:
        rb 4
end virtual
