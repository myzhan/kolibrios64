; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor ecx, ecx
        cmp rax, 1
        sete cl
        mov dword[_ZL8attached], ecx
        jne cmm_LBB0_1
        test rbx, rbx
        je cmm_LBB0_144
        cmp byte[rbx], 0
        je cmm_LBB0_144
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call _ZL4samePKcS0_
        test al, al
        jne cmm_LBB0_144
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call _ZL4samePKcS0_
        test al, al
        je cmm_LBB0_108
cmm_LBB0_144:
        lea rdi, [cmm_L_str_4]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL6reportPKc
cmm_LBB0_1:
        test rbx, rbx
        je cmm_LBB0_3
        cmp byte[rbx], 0
        je cmm_LBB0_3
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        lea rdi, [cmm_L_str]
        call _ZL10cmm_lengthPKc
        add eax, r14d
        cmp eax, 4095
        jbe cmm_LBB0_103
cmm_LBB0_142:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_3:
        lea rdi, [cmm_L_str_6]
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_7]
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_8]
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_9]
        call _ZL6reportPKc
        cmp dword[cmm_frame_pixels], 189600
        jb cmm_LBB0_143
        lea r15, [cmm_L_str_12]
        push 13
        pop r13
cmm_LBB0_5:
        cmp dword[frame_w], 600
        jne cmm_LBB0_9
        cmp dword[frame_h], 316
        jne cmm_LBB0_9
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_9
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_11
cmm_LBB0_9:
        mov edx, 20709976
        mov ecx, 11141312
        mov rdi, r13
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_143
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 600
        mov dword[frame_h], 316
cmm_LBB0_11:
        mov rdi, r13
        push 35
        pop rsi
        mov rdx, r15
        push 32
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 600
        mov ecx, 316
        mov r8d, 2106411
        call _ZL7DrawBariiiij
        lea rax, [cmm_L_str_13]
        mov qword[rsp], rax
        push 10
        pop rbx
        mov edi, ebx
        push 14
        pop r14
        mov esi, r14d
        push 66
        pop r12
        mov edx, r12d
        push 23
        pop r15
        mov ecx, r15d
        push 3
        pop r8
        mov r9d, 6719709
        call _ZL14DrawCaptButtoniiiijjjPKc
        lea rax, [cmm_L_str_14]
        mov qword[rsp], rax
        mov edi, ebx
        push 44
        pop r13
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        push 4
        pop r8
        mov r9d, 6719709
        call _ZL14DrawCaptButtoniiiijjjPKc
        lea rax, [cmm_L_str_15]
        mov qword[rsp], rax
        mov edi, 476
        mov esi, r14d
        push 114
        pop r14
        mov edx, r14d
        push 24
        pop r15
        mov ecx, r15d
        push 2
        pop r8
        mov r9d, 6719709
        call _ZL14DrawCaptButtoniiiijjjPKc
        cmp byte[_ZL8compiled], 0
        mov r9d, 4541271
        mov eax, 6719709
        cmovne r9d, eax
        lea rax, [cmm_L_str_16]
        mov qword[rsp], rax
        mov edi, 476
        mov esi, r13d
        mov edx, r14d
        mov ecx, r15d
        push 5
        pop r8
        call _ZL14DrawCaptButtoniiiijjjPKc
        xor edi, edi
        lea rsi, [_ZL9directory]
        call _ZL10draw_fieldiPKc
        push 1
        pop rdi
        lea rsi, [_ZL8filename]
        call _ZL10draw_fieldiPKc
        mov edi, ebx
        push 80
        pop rsi
        mov edx, 580
        mov ecx, 204
        mov r8d, 3158064
        call _ZL7DrawBariiiij
        mov eax, dword[_ZL3row]
        test eax, eax
        push -1
        pop rcx
        cmovs eax, ecx
        movsxd rbx, eax
        inc rbx
        lea r12, [_ZL9log_lines]
        push 86
        pop r14
        push 16
        pop r15
cmm_LBB0_12:
        sub rbx, 1
        jb cmm_LBB0_14
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        mov rcx, r12
        call _ZL9WriteTextiiijPKc
        add r14d, 16
        add r12, 71
        jmp cmm_LBB0_12
cmm_LBB0_14:
        push 10
        pop rdi
        mov esi, 292
        mov edx, 10799082
        lea rcx, [cmm_L_str_17]
        call _ZL9WriteTextiiijPKc
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB0_15
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB0_18
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB0_18:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r14d, dword[_ZL5mouse.2]
        mov eax, r14d
        and eax, 7
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea r12, [2*rcx - 1]
cmm_LBB0_19:
        mov esi, 2067
        push 15
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14b, 7
        je cmm_LBB0_25
        test rax, rax
        jne cmm_LBB0_25
        mov r15d, dword[_ZL5mouse.0]
        mov r13d, dword[_ZL5mouse.1]
        mov ebx, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r15d, dword[_ZL5mouse.0]
        jne cmm_LBB0_24
        cmp r13d, dword[_ZL5mouse.1]
        jne cmm_LBB0_24
        mov eax, dword[_ZL5mouse.2]
        xor ebx, eax
        and ebx, 7
        and eax, 1792
        or eax, ebx
        je cmm_LBB0_19
cmm_LBB0_24:
        mov byte[_ZL17cmm_pending_mouse], 1
        lea r15, [cmm_L_str_12]
        push 13
        pop r13
cmm_LBB0_29:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB0_30
cmm_LBB0_35:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _ZL13cmm_mouse_getv
        mov eax, dword[_ZL5mouse.0]
        add eax, -78
        cmp eax, 388
        setb cl
        mov eax, dword[_ZL5mouse.1]
        lea edx, [rax - 14]
        cmp edx, 54
        setb dl
        and dl, cl
        and dl, byte[_ZL5mouse.2+1]
        cmp dl, 1
        jne cmm_LBB0_5
        cmp eax, 42
        push 4
        pop rax
        sbb eax, 0
cmm_LBB0_100:
        add eax, -3
cmm_LBB0_101:
        mov dword[_ZL5focus], eax
cmm_LBB0_75:
        mov byte[_ZL7replace], 0
        jmp cmm_LBB0_5
cmm_LBB0_15:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop r13
        mov rdi, r13
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea r15, [cmm_L_str_12]
        jmp cmm_LBB0_5
cmm_LBB0_30:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB0_31:
        test rcx, rcx
        je cmm_LBB0_35
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB0_34
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB0_81
cmm_LBB0_34:
        add rcx, -20
        jmp cmm_LBB0_31
cmm_LBB0_25:
        test rax, rax
        push 13
        pop r13
        js cmm_LBB0_143
        test al, 16
        lea r15, [cmm_L_str_12]
        jne cmm_LBB0_142
        bt eax, 11
        jb cmm_LBB0_5
        test al, 2
        jne cmm_LBB0_29
        test al, 1
        je cmm_LBB0_5
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        mov esi, eax
        test al, al
        je cmm_LBB0_39
cmm_LBB0_60:
        movzx edx, cl
        mov rdi, rax
        shr rdi, 56
        cmp edx, 28
        movzx esi, sil
        mov r8d, esi
        push 13
        pop r9
        cmove r8d, r9d
        test dil, 1
        cmove r8d, esi
        cmp edx, 53
        mov r14d, r8d
        push 47
        pop rsi
        cmove r14d, esi
        test dil, 1
        cmove r14d, r8d
        test cl, cl
        js cmm_LBB0_5
        cmp edx, 14
        je cmm_LBB0_62
        cmp edx, 15
        je cmm_LBB0_99
        cmp edx, 28
        je cmm_LBB0_88
        cmp edx, 30
        je cmm_LBB0_74
        cmp edx, 63
        je cmm_LBB0_88
        push 5
        pop rcx
        cmp edx, 64
        je cmm_LBB0_84
        cmp edx, 1
        je cmm_LBB0_142
        jmp cmm_LBB0_72
cmm_LBB0_81:
        mov eax, dword[rcx + rdi - 4]
        cmp ax, 2
        je cmm_LBB0_88
        movzx ecx, ax
        cmp ecx, 1
        je cmm_LBB0_142
        mov eax, ecx
        add eax, -3
        cmp eax, 1
        jbe cmm_LBB0_101
cmm_LBB0_84:
        cmp ecx, 5
        jne cmm_LBB0_5
        test byte[_ZL8compiled], 1
        je cmm_LBB0_5
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [_ZL6output]
        lea rcx, [cmm_L_str_10]
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jns cmm_LBB0_5
        lea rdi, [cmm_L_str_11]
        call _ZL9error_msgPKc
        jmp cmm_LBB0_5
cmm_LBB0_88:
        xor eax, eax
        mov byte[_ZL7command], al
        mov byte[_ZL6output], al
        mov byte[_ZL5input], al
        mov byte[_ZL8compiled], al
        and dword[_ZL3col], 0
        and dword[_ZL3row], 0
        xor eax, eax
cmm_LBB0_89:
        cmp rax, 852
        je cmm_LBB0_91
        lea rcx, [_ZL9log_lines]
        mov byte[rax + rcx], 0
        add rax, 71
        jmp cmm_LBB0_89
cmm_LBB0_91:
        mov byte[_ZL7monitor], 1
        lea rdi, [_ZL9directory]
        call _ZL10cmm_lengthPKc
        cmp byte[_ZL8filename], 0
        je cmm_LBB0_97
        mov r14d, eax
        lea rdi, [_ZL5input]
        lea rsi, [_ZL9directory]
        call _ZL6appendPcPKci
        test al, al
        je cmm_LBB0_97
        test r14d, r14d
        je cmm_LBB0_96
        movsxd rax, r14d
        lea rcx, [_ZL5input]
        cmp byte[rax + rcx - 1], 47
        je cmm_LBB0_96
        lea rdi, [_ZL5input]
        lea rsi, [cmm_L_str_18]
        call _ZL6appendPcPKci
        test al, al
        je cmm_LBB0_97
cmm_LBB0_96:
        lea rdi, [_ZL5input]
        lea rsi, [_ZL8filename]
        call _ZL6appendPcPKci
        test al, al
        je cmm_LBB0_97
        call _ZL7compilev
        jmp cmm_LBB0_5
cmm_LBB0_97:
        lea rdi, [cmm_L_str_19]
        call _ZL9error_msgPKc
        jmp cmm_LBB0_5
cmm_LBB0_39:
        cmp cl, 71
        je cmm_LBB0_53
        movzx edx, cl
        cmp edx, 72
        je cmm_LBB0_51
        cmp edx, 73
        je cmm_LBB0_55
        cmp edx, 75
        je cmm_LBB0_43
        cmp edx, 83
        je cmm_LBB0_57
        cmp edx, 79
        je cmm_LBB0_54
        cmp edx, 80
        je cmm_LBB0_52
        cmp edx, 81
        je cmm_LBB0_56
        cmp edx, 82
        je cmm_LBB0_58
        cmp edx, 77
        jne cmm_LBB0_59
        mov sil, -77
        jmp cmm_LBB0_60
cmm_LBB0_74:
        bt rax, 42
        jb cmm_LBB0_75
cmm_LBB0_72:
        lea eax, [r14 - 32]
        cmp al, 95
        setae al
        cmp r14b, 34
        sete cl
        or cl, al
        jne cmm_LBB0_5
        xor ebx, ebx
        jmp cmm_LBB0_63
cmm_LBB0_99:
        cmp dword[_ZL5focus], 1
        mov eax, 0
        adc eax, 3
        jmp cmm_LBB0_100
cmm_LBB0_62:
        mov bl, 1
cmm_LBB0_63:
        cmp dword[_ZL5focus], 0
        lea r12, [_ZL8filename]
        lea rax, [_ZL9directory]
        cmove r12, rax
        cmp byte[_ZL7replace], 1
        jne cmm_LBB0_76
        mov rdi, r12
        call _ZL10cmm_lengthPKc
        test bl, bl
        je cmm_LBB0_78
        sub eax, 1
        jb cmm_LBB0_77
        jmp cmm_LBB0_80
cmm_LBB0_76:
        xor eax, eax
        test bl, bl
        je cmm_LBB0_79
cmm_LBB0_77:
        xor eax, eax
        jmp cmm_LBB0_80
cmm_LBB0_52:
        mov sil, -79
        jmp cmm_LBB0_60
cmm_LBB0_51:
        mov sil, -78
        jmp cmm_LBB0_60
cmm_LBB0_58:
        mov sil, -71
        jmp cmm_LBB0_60
cmm_LBB0_56:
        mov sil, -73
        jmp cmm_LBB0_60
cmm_LBB0_43:
        mov sil, -80
        jmp cmm_LBB0_60
cmm_LBB0_59:
        xor esi, esi
        jmp cmm_LBB0_60
cmm_LBB0_54:
        mov sil, -75
        jmp cmm_LBB0_60
cmm_LBB0_57:
        mov sil, -74
        jmp cmm_LBB0_60
cmm_LBB0_53:
        mov sil, -76
        jmp cmm_LBB0_60
cmm_LBB0_55:
        mov sil, -72
        jmp cmm_LBB0_60
cmm_LBB0_78:
        cmp eax, 510
        jg cmm_LBB0_80
cmm_LBB0_79:
        movsxd rcx, eax
        inc eax
        mov byte[r12 + rcx], r14b
cmm_LBB0_80:
        cdqe
        xor ecx, ecx
        mov byte[r12 + rax], cl
        mov byte[_ZL8compiled], cl
        mov byte[_ZL7replace], 1
        jmp cmm_LBB0_5
cmm_LBB0_103:
        lea r14, [_ZL7command]
        lea rsi, [cmm_L_str]
        mov rdi, r14
        call _ZL3putPcPKc
        mov rdi, rax
        mov rsi, rbx
        call _ZL3putPcPKc
        mov byte[rax], 0
        lea rdx, [cmm_L_str_1]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        jmp cmm_LBB0_141
cmm_LBB0_108:
        lea r14, [rbp - 48]
        mov qword[r14], rbx
        lea r15, [cmm_L_str_20]
        lea r12, [cmm_L_str_21]
cmm_LBB0_109:
        mov rdi, r14
        call _ZL6getargPPc
        test rax, rax
        je cmm_LBB0_138
        mov rbx, rax
        mov r13b, byte[rax]
        test r13b, r13b
        je cmm_LBB0_124
        mov rdi, rbx
        mov rsi, r15
        call _ZL4samePKcS0_
        test al, al
        jne cmm_LBB0_113
        mov rdi, rbx
        mov rsi, r12
        call _ZL4samePKcS0_
        test al, al
        je cmm_LBB0_114
cmm_LBB0_113:
        mov byte[_ZL7monitor], 1
        jmp cmm_LBB0_109
cmm_LBB0_114:
        mov rdi, rbx
        lea rsi, [cmm_L_str_22]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB0_125
        cmp byte[rbx + 2], 0
        je cmm_LBB0_117
        add rbx, 2
        xor eax, eax
        jmp cmm_LBB0_119
cmm_LBB0_125:
        mov rdi, rbx
        lea rsi, [cmm_L_str_23]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB0_128
        mov rdi, rbx
        lea rsi, [cmm_L_str_24]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB0_128
        mov rdi, rbx
        lea rsi, [cmm_L_str_25]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB0_135
cmm_LBB0_128:
        cmp byte[rbx + 1], 100
        jne cmm_LBB0_130
        mov byte[rbx + 1], 68
cmm_LBB0_130:
        mov rdi, rbx
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB0_124
        cmp byte[rbx + 2], 0
        jne cmm_LBB0_109
        mov rdi, r14
        call _ZL6getargPPc
        test rax, rax
        je cmm_LBB0_124
        cmp byte[rax], 0
        je cmm_LBB0_124
        mov rdi, rax
        call _ZL8argumentPKc
        jmp cmm_LBB0_123
cmm_LBB0_117:
        mov rdi, r14
        call _ZL6getargPPc
        test rax, rax
        je cmm_LBB0_124
        mov rbx, rax
        cmp byte[rax], 0
        sete al
cmm_LBB0_119:
        test al, al
        jne cmm_LBB0_124
        cmp byte[_ZL6output], 0
        jne cmm_LBB0_124
        lea rdi, [_ZL6output]
cmm_LBB0_122:
        mov rsi, rbx
        call _ZL6appendPcPKci
cmm_LBB0_123:
        test al, al
        jne cmm_LBB0_109
        jmp cmm_LBB0_124
cmm_LBB0_135:
        cmp r13b, 45
        je cmm_LBB0_124
        cmp byte[_ZL5input], 0
        jne cmm_LBB0_124
        lea rdi, [_ZL5input]
        jmp cmm_LBB0_122
cmm_LBB0_138:
        cmp byte[_ZL5input], 0
        je cmm_LBB0_124
        call _ZL7compilev
        mov esi, eax
        jmp cmm_LBB0_140
cmm_LBB0_124:
        lea rdi, [cmm_L_str_5]
        call _ZL9error_msgPKc
        push 1
        pop rsi
cmm_LBB0_140:
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
cmm_LBB0_141:
        xor r8d, r8d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB0_143:
        call _ZL11ExitProcessv
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB1_1
        push -1
        pop rax
cmm_LBB1_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB1_3
        jmp cmm_LBB1_4
cmm_LBB1_1:
        xor eax, eax
cmm_LBB1_4:
        pop rbp
        ret
_ZL3putPcPKc:
        push rbp
        mov rbp, rsp
        mov rax, rdi
cmm_LBB2_1:
        mov cl, byte[rsi]
        test cl, cl
        je cmm_LBB2_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp cmm_LBB2_1
cmm_LBB2_3:
        pop rbp
        ret
_ZL4samePKcS0_:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB3_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cmm_LBB3_4
        cmp cl, dl
        jne cmm_LBB3_4
        inc rax
        jmp cmm_LBB3_1
cmm_LBB3_4:
        cmp cl, dl
        sete al
        pop rbp
        ret
_ZL6reportPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[_ZL8attached], 0
        je cmm_LBB4_5
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        mov r13d, 512
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB4_2:
        test r14d, r14d
        je cmm_LBB4_4
        cmp r14d, r13d
        mov eax, 512
        cmovl eax, r14d
        movsxd rcx, eax
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        add rbx, rax
        sub r14d, eax
        test rax, rax
        jg cmm_LBB4_2
cmm_LBB4_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_5:
        mov r9d, dword[_ZL3col]
        mov r8d, dword[_ZL3row]
        lea rax, [_ZL9log_lines+71]
        push 11
        pop rcx
        push -71
        pop rdx
        lea rsi, [_ZL9log_lines]
cmm_LBB4_6:
        mov dil, byte[rbx]
        test dil, dil
        je cmm_LBB4_4
        inc rbx
        cmp dil, 13
        je cmm_LBB4_6
        cmp dil, 10
        sete r10b
        cmp r9d, 70
        sete r11b
        or r11b, r10b
        je cmm_LBB4_9
        and dword[_ZL3col], 0
        cmp r8d, 11
        jne cmm_LBB4_18
        mov r8, rax
        xor r9d, r9d
cmm_LBB4_13:
        cmp r9, 11
        je cmm_LBB4_14
        inc r9
        mov r10, rdx
cmm_LBB4_16:
        test r10, r10
        je cmm_LBB4_12
        mov r11b, byte[r8 + r10 + 71]
        mov byte[r8 + r10], r11b
        inc r10
        jmp cmm_LBB4_16
cmm_LBB4_12:
        add r8, 71
        jmp cmm_LBB4_13
cmm_LBB4_9:
        movsxd r10, r8d
        jmp cmm_LBB4_20
cmm_LBB4_18:
        inc r8d
        mov dword[_ZL3row], r8d
        jmp cmm_LBB4_19
cmm_LBB4_14:
        mov r8d, ecx
cmm_LBB4_19:
        movsxd r10, r8d
        imul r11, r10, 71
        xor r9d, r9d
        mov byte[r11 + rsi], 0
        cmp dil, 10
        je cmm_LBB4_6
cmm_LBB4_20:
        movsxd r11, r9d
        inc r9d
        mov dword[_ZL3col], r9d
        imul r10, r10, 71
        add r10, rsi
        mov byte[r11 + r10], dil
        mov byte[r11 + r10 + 1], 0
        jmp cmm_LBB4_6
_ZL7compilev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 584
        mov byte[_ZL8compiled], 0
        push -1
        pop rax
        xor ecx, ecx
        lea r15, [_ZL5input]
        xor r12d, r12d
        mov ebx, eax
cmm_LBB5_1:
        movzx edx, byte[rcx + r15]
        cmp edx, 47
        je cmm_LBB5_28
        test edx, edx
        je cmm_LBB5_3
        jmp cmm_LBB5_29
cmm_LBB5_28:
        lea r12d, [rcx + 1]
        mov ebx, eax
cmm_LBB5_29:
        cmp dl, 46
        cmove ebx, ecx
        inc rcx
        jmp cmm_LBB5_1
cmm_LBB5_3:
        test ebx, ebx
        jns cmm_LBB5_5
        lea r14, [_ZL5input]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov ebx, eax
        lea rsi, [cmm_L_str_34]
        mov rdi, r14
        call _ZL6appendPcPKci
        test al, al
        je cmm_LBB5_26
cmm_LBB5_5:
        movsxd rax, ebx
        mov cl, byte[rax + r15 + 1]
        and cl, -33
        cmp cl, 67
        jne cmm_LBB5_26
        cmp byte[rax + r15 + 2], 0
        jne cmm_LBB5_26
        cmp ebx, r12d
        je cmm_LBB5_26
        cmp byte[_ZL6output], 0
        jne cmm_LBB5_12
        xor ecx, ecx
        test ebx, ebx
        cmovle ebx, ecx
        lea rdi, [_ZL6output]
cmm_LBB5_10:
        cmp rbx, rcx
        je cmm_LBB5_11
        mov dl, byte[rcx + r15]
        mov byte[rcx + rdi], dl
        inc rcx
        jmp cmm_LBB5_10
cmm_LBB5_11:
        mov byte[rax + rdi], 0
        lea rsi, [cmm_L_str_35]
        call _ZL6appendPcPKci
        test al, al
        je cmm_LBB5_26
cmm_LBB5_12:
        lea rbx, [_ZL6output]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 5
        jl cmm_LBB5_26
        lea ecx, [rax - 4]
        cmp byte[rcx + rbx], 46
        jne cmm_LBB5_26
        lea ecx, [rax - 3]
        mov cl, byte[rcx + rbx]
        and cl, -33
        cmp cl, 66
        jne cmm_LBB5_26
        lea ecx, [rax - 2]
        mov cl, byte[rcx + rbx]
        and cl, -33
        cmp cl, 73
        jne cmm_LBB5_26
        dec eax
        mov al, byte[rax + rbx]
        and al, -33
        cmp al, 78
        jne cmm_LBB5_26
        test r12d, r12d
        je cmm_LBB5_22
        xor eax, eax
        test r12d, r12d
        mov ecx, 0
        cmovg ecx, r12d
cmm_LBB5_19:
        cmp rcx, rax
        je cmm_LBB5_20
        mov dl, byte[rax + r15]
        mov byte[rbp + rax - 624], dl
        inc rax
        jmp cmm_LBB5_19
cmm_LBB5_20:
        movsxd rax, r12d
        mov byte[rbp + rax - 624], 0
        lea rdi, [cmm_L_str_25]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
        lea rdi, [rbp - 624]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
cmm_LBB5_22:
        lea rdi, [cmm_L_str_36]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
        lea rdi, [cmm_L_str_37]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
        lea rdi, [cmm_L_str_22]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
        lea rdi, [_ZL6output]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_26
        cmp byte[_ZL7monitor], 1
        jne cmm_LBB5_34
        lea rdi, [cmm_L_str_27]
        call _ZL6reportPKc
        lea rdi, [_ZL5input]
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_28]
        call _ZL6reportPKc
cmm_LBB5_34:
        mov rax, qword[_ZL6source]
        test rax, rax
        jne cmm_LBB5_36
        mov edi, 262145
        call _ZL16cmm_try_allocatem
        mov qword[_ZL6source], rax
cmm_LBB5_36:
        mov cl, 1
        cmp qword[_ZL7storage], 0
        jne cmm_LBB5_38
        mov edi, 591872
        call _ZL16cmm_try_allocatem
        mov rcx, rax
        mov qword[_ZL7storage], rax
        mov rax, qword[_ZL6source]
        test rcx, rcx
        setne cl
cmm_LBB5_38:
        lea rbx, [cmm_L_str_38]
        test cl, cl
        je cmm_LBB5_44
        test rax, rax
        je cmm_LBB5_44
        lea rsi, [_ZL5input]
        push 34
        pop rdi
        lea rdx, [rbp - 624]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        lea rbx, [cmm_L_str_39]
        test eax, eax
        jne cmm_LBB5_44
        test byte[rbp - 624], 24
        jne cmm_LBB5_44
        mov rcx, qword[rbp - 592]
        cmp rcx, 262144
        jbe cmm_LBB5_45
        lea rbx, [cmm_L_str_40]
        jmp cmm_LBB5_44
cmm_LBB5_26:
        lea rdi, [cmm_L_str_26]
cmm_LBB5_27:
        call _ZL9error_msgPKc
        push 1
        pop rax
cmm_LBB5_179:
        add rsp, 584
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB5_45:
        lea rbx, [cmm_L_str_41]
        test rcx, rcx
        je cmm_LBB5_44
        mov rdx, qword[_ZL6source]
        lea rsi, [_ZL5input]
        push 31
        pop rdi
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB5_44
        mov r14, qword[_ZL6source]
        mov rax, qword[rbp - 592]
        mov byte[r14 + rax], 0
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp qword[rbp - 592], rax
        jne cmm_LBB5_48
        mov edi, 65536
        add rdi, qword[_ZL7storage]
        mov qword[_ZL10translated], rdi
        lea rsi, [cmm_L_str_43]
        call _ZL3putPcPKc
        lea rsi, [cmm_L_str_44]
        mov rdi, rax
        call _ZL3putPcPKc
        mov qword[rbp - 48], rax
        mov al, 1
        mov dword[rbp - 56], eax
        lea rbx, [cmm_L_str_51]
        mov qword[rbp - 88], 0
        mov dword[rbp - 60], 0
        mov dword[rbp - 76], 0
cmm_LBB5_50:
        mov rax, qword[rbp - 48]
cmm_LBB5_51:
        mov r15, r14
cmm_LBB5_52:
        mov qword[rbp - 48], rax
cmm_LBB5_53:
        movzx r12d, byte[r15]
        cmp r12, 32
        ja cmm_LBB5_56
        mov rax, 4294977024
        bt rax, r12
        jb cmm_LBB5_180
        test r12, r12
        je cmm_LBB5_143
cmm_LBB5_56:
        mov rdi, r15
        lea rsi, [cmm_L_str_45]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_60
cmm_LBB5_57:
        movzx eax, r12b
        test al, al
        je cmm_LBB5_53
        cmp eax, 10
        je cmm_LBB5_53
        mov rax, qword[rbp - 48]
        mov byte[rax], r12b
        inc rax
        mov qword[rbp - 48], rax
        mov r12b, byte[r15 + 1]
        inc r15
        jmp cmm_LBB5_57
cmm_LBB5_60:
        mov rdi, r15
        lea rsi, [cmm_L_str_46]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB5_61
        test byte[rbp - 56], 1
        je cmm_LBB5_87
        mov rdi, r15
        lea rsi, [cmm_L_str_49]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_87
        mov r13b, byte[r15 + 4]
        movsx edi, r13b
        call _ZL5identc
        test al, al
        jne cmm_LBB5_87
        lea r14, [r15 + 4]
        add r15, 11
cmm_LBB5_71:
        test r13b, r13b
        je cmm_LBB5_44
        lea r12, [r15 - 7]
        mov rdi, r12
        lea rsi, [cmm_L_str_50]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB5_76
        cmp r13b, 10
        jne cmm_LBB5_75
        mov rax, qword[rbp - 48]
        mov byte[rax], 10
        inc rax
        mov qword[rbp - 48], rax
cmm_LBB5_75:
        mov r13b, byte[r15 - 6]
        inc r15
        jmp cmm_LBB5_71
cmm_LBB5_79:
        inc r14
cmm_LBB5_76:
        cmp r14, r12
        jae cmm_LBB5_80
        movzx eax, byte[r14]
        cmp rax, 32
        ja cmm_LBB5_80
        mov rcx, 4294977024
        bt rcx, rax
        jb cmm_LBB5_79
cmm_LBB5_80:
        mov rdi, r14
        lea r13, [cmm_L_str_66]
        mov rsi, r13
        call _ZL6startsPKcS0_
        test al, al
        lea rax, [cmm_L_str_65]
        cmovne rax, r13
cmm_LBB5_81:
        cmp r14, r12
        jae cmm_LBB5_86
        mov rcx, r14
        movzx edx, byte[r14]
        cmp rdx, 32
        ja cmm_LBB5_84
        lea r14, [rcx + 1]
        mov rsi, 4294977024
        bt rsi, rdx
        jb cmm_LBB5_81
cmm_LBB5_84:
        mov sil, byte[rax]
        test sil, sil
        je cmm_LBB5_44
        inc rax
        inc rcx
        mov r14, rcx
        cmp dl, sil
        jne cmm_LBB5_44
        jmp cmm_LBB5_81
cmm_LBB5_86:
        cmp byte[rax], 0
        jne cmm_LBB5_44
        jmp cmm_LBB5_53
cmm_LBB5_61:
        mov rcx, qword[rbp - 48]
        mov byte[rcx], r12b
        mov al, byte[r15 + 1]
        add r15, 2
        mov byte[rcx + 1], al
        add rcx, 4
        mov qword[rbp - 48], rcx
cmm_LBB5_62:
        mov r14b, byte[r15]
        test r14b, r14b
        je cmm_LBB5_63
        mov rdi, r15
        lea rsi, [cmm_L_str_47]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB5_66
        cmp r14b, 10
        sete al
        mov ecx, dword[rbp - 56]
        or cl, al
        mov dword[rbp - 56], ecx
        inc r15
        mov rax, qword[rbp - 48]
        mov byte[rax - 2], r14b
        inc rax
        mov qword[rbp - 48], rax
        jmp cmm_LBB5_62
cmm_LBB5_66:
        mov rcx, qword[rbp - 48]
        mov byte[rcx - 2], r14b
        mov al, byte[r15 + 1]
        add r15, 2
        mov byte[rcx - 1], al
        jmp cmm_LBB5_53
cmm_LBB5_180:
        cmp r12b, 10
        sete al
        mov ecx, dword[rbp - 56]
        or cl, al
        mov dword[rbp - 56], ecx
        inc r15
        mov rax, qword[rbp - 48]
        mov byte[rax], r12b
        inc rax
        jmp cmm_LBB5_52
cmm_LBB5_87:
        mov ecx, dword[rbp - 76]
        test ecx, ecx
        sete r14b
        xor eax, eax
        cmp r12b, 123
        sete al
        add ecx, eax
        xor eax, eax
        cmp r12b, 125
        sete al
        sub ecx, eax
        mov dword[rbp - 76], ecx
        cmp r12d, 39
        je cmm_LBB5_89
        cmp r12d, 34
        jne cmm_LBB5_100
cmm_LBB5_89:
        mov rax, qword[rbp - 48]
        mov byte[rax], r12b
cmm_LBB5_90:
        mov rax, qword[rbp - 48]
        inc rax
        lea r14, [r15 + 1]
        mov cl, byte[r15 + 1]
        test cl, cl
        je cmm_LBB5_97
        cmp cl, r12b
        je cmm_LBB5_97
        cmp cl, 92
        jne cmm_LBB5_96
        cmp byte[r15 + 2], 0
        je cmm_LBB5_94
        add r15, 2
        mov rax, qword[rbp - 48]
        mov byte[rax + 1], 92
        add rax, 2
        mov cl, byte[r15]
        mov r14, r15
        jmp cmm_LBB5_96
cmm_LBB5_94:
        mov cl, 92
cmm_LBB5_96:
        mov byte[rax], cl
        mov r15, r14
        mov qword[rbp - 48], rax
        jmp cmm_LBB5_90
cmm_LBB5_97:
        mov dword[rbp - 56], 0
        test cl, cl
        je cmm_LBB5_51
        add r15, 2
        mov rax, qword[rbp - 48]
        mov byte[rax + 1], cl
        add rax, 2
        jmp cmm_LBB5_99
cmm_LBB5_100:
        movsx edi, r12b
        call _ZL5identc
        test al, al
        je cmm_LBB5_142
        mov eax, dword[rbp - 56]
        and al, r14b
        mov dword[rbp - 56], eax
        lea rcx, [r15 + 1]
        mov rax, 30064771072
        mov qword[rbp - 96], rax
        mov qword[rbp - 72], 0
cmm_LBB5_102:
        mov r13, qword[rbp - 72]
        mov r14, rcx
        mov rax, 4294967296
        add qword[rbp - 96], rax
        mov r12b, byte[r15 + r13]
        movsx edi, r12b
        call _ZL5identc
        mov qword[rbp - 104], r13
        lea rcx, [r13 + 1]
        mov qword[rbp - 72], rcx
        lea rcx, [r14 + 1]
        test al, al
        jne cmm_LBB5_102
        mov r13, r14
        mov rax, qword[rbp - 72]
        lea r14, [r15 + rax]
        dec r14
cmm_LBB5_104:
        cmp r12b, 32
        ja cmm_LBB5_107
        movzx eax, r12b
        mov rcx, 4294977024
        bt rcx, rax
        jae cmm_LBB5_107
        mov r12b, byte[r13]
        inc r13
        jmp cmm_LBB5_104
cmm_LBB5_142:
        inc r15
        mov rax, qword[rbp - 48]
        mov byte[rax], r12b
        inc rax
cmm_LBB5_99:
        mov dword[rbp - 56], 0
        mov r14, r15
        jmp cmm_LBB5_51
cmm_LBB5_107:
        cmp qword[rbp - 72], 5
        jne cmm_LBB5_114
        mov rdi, r15
        lea rsi, [cmm_L_str_52]
        call _ZL6startsPKcS0_
        cmp r12b, 40
        jne cmm_LBB5_114
        test al, al
        jne cmm_LBB5_110
cmm_LBB5_114:
        cmp r12b, 40
        setne al
        mov ecx, dword[rbp - 56]
        xor cl, 1
        or cl, al
        jne cmm_LBB5_131
        mov rdi, r13
        call _ZL10skip_spacePKc
        mov r12, rax
        mov al, byte[rax]
        cmp al, 41
        je cmm_LBB5_121
cmm_LBB5_116:
        movsx edi, al
        call _ZL5identc
        test al, al
        je cmm_LBB5_131
        dec r12
cmm_LBB5_118:
        movsx edi, byte[r12 + 1]
        inc r12
        call _ZL5identc
        test al, al
        jne cmm_LBB5_118
        mov rdi, r12
        call _ZL10skip_spacePKc
        mov r12, rax
        movzx eax, byte[rax]
        cmp eax, 44
        jne cmm_LBB5_120
        inc r12
        mov rdi, r12
        call _ZL10skip_spacePKc
        mov r12, rax
        mov al, byte[rax]
        jmp cmm_LBB5_116
cmm_LBB5_120:
        cmp eax, 41
        jne cmm_LBB5_131
cmm_LBB5_121:
        inc r12
        mov rdi, r12
        call _ZL10skip_spacePKc
        cmp byte[rax], 123
        je cmm_LBB5_125
        mov r12, rax
        mov rdi, rax
        lea rsi, [cmm_L_str_55]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB5_125
        mov rdi, r12
        lea rsi, [cmm_L_str_67]
        call _ZL6startsPKcS0_
        test al, al
        jne cmm_LBB5_125
        mov rdi, r12
        lea rsi, [cmm_L_str_68]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_131
cmm_LBB5_125:
        mov rdi, qword[_ZL10translated]
        mov rax, rdi
        sub rax, qword[_ZL7storage]
        mov rdx, qword[rbp - 96]
        sar rdx, 32
        cmp rax, rdx
        jl cmm_LBB5_126
        sub rdi, rdx
        mov qword[_ZL10translated], rdi
        lea rsi, [cmm_L_str_55]
        call _ZL3putPcPKc
        mov rsi, qword[rbp - 104]
        test esi, esi
        mov ecx, 0
        cmovle esi, ecx
        xor ecx, ecx
cmm_LBB5_128:
        cmp rsi, rcx
        je cmm_LBB5_130
        mov dl, byte[r15 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB5_128
cmm_LBB5_130:
        add rax, rcx
        mov rdi, rax
        lea rsi, [cmm_L_str_56]
        call _ZL3putPcPKc
cmm_LBB5_131:
        cmp qword[rbp - 72], 5
        je cmm_LBB5_132
        cmp qword[rbp - 72], 4
        jne cmm_LBB5_135
        mov rdi, r15
        lea rsi, [cmm_L_str_57]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_135
        mov rdi, qword[rbp - 48]
        lea rsi, [cmm_L_str_58]
        call _ZL3putPcPKc
        mov dword[rbp - 56], 0
        jmp cmm_LBB5_51
cmm_LBB5_110:
        mov rdi, r13
        call _ZL10skip_spacePKc
        mov r14, rax
        mov al, 1
        mov dword[rbp - 60], eax
        cmp byte[r14], 41
        je cmm_LBB5_132
        mov rdi, r14
        lea rsi, [cmm_L_str_53]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_112
        add r14, 4
        mov rdi, r14
        call _ZL10skip_spacePKc
        cmp byte[rax], 41
        sete al
        mov dword[rbp - 60], eax
        jmp cmm_LBB5_132
cmm_LBB5_112:
        mov dword[rbp - 60], 0
cmm_LBB5_132:
        mov rdi, r15
        lea rsi, [cmm_L_str_53]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_135
        lea rdi, [r13 - 1]
        lea rsi, [cmm_L_str_52]
        call _ZL6startsPKcS0_
        test al, al
        je cmm_LBB5_135
        movsx edi, byte[r13 + 3]
        call _ZL5identc
        xor al, 1
        mov rcx, qword[rbp - 88]
        or cl, al
        mov qword[rbp - 88], rcx
cmm_LBB5_135:
        mov rax, qword[rbp - 72]
        lea r14, [r15 + rax]
        dec r14
cmm_LBB5_136:
        cmp r15, r14
        jae cmm_LBB5_137
        mov al, byte[r15]
        inc r15
        mov rcx, qword[rbp - 48]
        mov byte[rcx], al
        inc rcx
        mov qword[rbp - 48], rcx
        jmp cmm_LBB5_136
cmm_LBB5_137:
        mov dword[rbp - 56], 0
        jmp cmm_LBB5_50
cmm_LBB5_48:
        lea rbx, [cmm_L_str_42]
cmm_LBB5_44:
        mov rdi, rbx
        jmp cmm_LBB5_27
cmm_LBB5_143:
        lea rsi, [cmm_L_str_59]
        mov rdi, qword[rbp - 48]
        call _ZL3putPcPKc
        test byte[rbp - 88], 1
        jne cmm_LBB5_145
        lea rsi, [cmm_L_str_60]
        mov rdi, rax
        call _ZL3putPcPKc
cmm_LBB5_145:
        lea rcx, [cmm_L_str_61]
        lea rsi, [cmm_L_str_62]
        test byte[rbp - 60], 1
        cmovne rsi, rcx
        mov rdi, rax
        call _ZL3putPcPKc
        test byte[rbp - 88], 1
        je cmm_LBB5_147
        lea rsi, [cmm_L_str_63]
        mov rdi, rax
        call _ZL3putPcPKc
cmm_LBB5_147:
        lea rsi, [cmm_L_str_64]
        mov rdi, rax
        call _ZL3putPcPKc
        mov byte[rax], 0
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[rbp - 56], rax
        lea r15, [cmm_L_str_69]
cmm_LBB5_148:
        cmp dword[rbp - 48], 32
        je cmm_LBB5_160
        mov word[_ZL4temp], 21295
        mov byte[_ZL4temp+2], 67
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        add eax, ecx
        xor ecx, ecx
        lea rdx, [_ZL4temp+3]
cmm_LBB5_150:
        cmp rcx, 24
        je cmm_LBB5_151
        mov esi, eax
        shr esi, cl
        and esi, 15
        mov sil, byte[rsi + r15]
        mov byte[rdx], sil
        inc rdx
        add rcx, 4
        jmp cmm_LBB5_150
cmm_LBB5_151:
        lea rdi, [_ZL4temp+9]
        lea rsi, [cmm_L_str_34]
        call _ZL3putPcPKc
        mov byte[rax], 0
        push 11
        pop rdi
        push 6
        pop rsi
        lea rdx, [_ZL4temp]
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, -4
        je cmm_LBB5_159
        test rax, rax
        jne cmm_LBB5_160
        mov rdi, qword[_ZL10translated]
        call _ZL10cmm_lengthPKc
        mov r13d, eax
        movsxd r14, eax
        xor r12d, r12d
        xor ebx, ebx
cmm_LBB5_154:
        cmp r12, r14
        jge cmm_LBB5_156
        test rbx, rbx
        jne cmm_LBB5_156
        mov rdx, qword[_ZL10translated]
        add rdx, r12
        mov eax, 16384
        cmp r13d, eax
        mov ecx, 16384
        cmovl ecx, r13d
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        add r12, 16384
        add r13d, -16384
        jmp cmm_LBB5_154
cmm_LBB5_156:
        test rbx, rbx
        jne cmm_LBB5_158
        push 11
        pop rdi
        push 8
        pop rsi
        lea rdx, [_ZL4temp]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        test rax, rax
        je cmm_LBB5_161
cmm_LBB5_158:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rbx, -4
        jne cmm_LBB5_160
cmm_LBB5_159:
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        jmp cmm_LBB5_148
cmm_LBB5_160:
        lea rdi, [cmm_L_str_70]
        jmp cmm_LBB5_27
cmm_LBB5_63:
        lea rbx, [cmm_L_str_48]
        jmp cmm_LBB5_44
cmm_LBB5_161:
        lea rdi, [_ZL4temp]
        call _ZL8argumentPKc
        test al, al
        je cmm_LBB5_162
        cmp dword[_ZL8attached], 0
        push 30
        pop rsi
        push 10
        pop rdi
        cmove rsi, rdi
        lea rdx, [cmm_L_str_29]
        lea rcx, [_ZL7command]
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        jmp cmm_LBB5_164
cmm_LBB5_162:
        push -1
        pop rbx
cmm_LBB5_164:
        test rbx, rbx
        js cmm_LBB5_169
        cmp dword[_ZL8attached], 0
        jne cmm_LBB5_169
        push 14
        pop r14
        lea r15, [rbp - 624]
cmm_LBB5_167:
        mov ecx, 512
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_169
        mov byte[rbp + rax - 624], 0
        mov rdi, r15
        call _ZL6reportPKc
        jmp cmm_LBB5_167
cmm_LBB5_169:
        test rbx, rbx
        js cmm_LBB5_170
        mov rdi, rbx
        call WaitProcess
        mov rbx, rax
        jmp cmm_LBB5_172
cmm_LBB5_170:
        push -1
        pop rbx
cmm_LBB5_172:
        lea rsi, [_ZL4temp]
        push 2
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB5_174
        lea rdi, [cmm_L_str_30]
        call _ZL6reportPKc
cmm_LBB5_174:
        test rbx, rbx
        js cmm_LBB5_175
        je cmm_LBB5_178
        lea rdi, [cmm_L_str_32]
        jmp cmm_LBB5_27
cmm_LBB5_175:
        lea rdi, [cmm_L_str_31]
        jmp cmm_LBB5_27
cmm_LBB5_178:
        lea rdi, [cmm_L_str_33]
        call _ZL6reportPKc
        lea rdi, [_ZL6output]
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_28]
        call _ZL6reportPKc
        mov byte[_ZL8compiled], 1
        xor eax, eax
        jmp cmm_LBB5_179
cmm_LBB5_126:
        lea rbx, [cmm_L_str_54]
        jmp cmm_LBB5_44
_ZL9error_msgPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [cmm_L_str_33]
        call _ZL6reportPKc
        mov rdi, rbx
        call _ZL6reportPKc
        lea rdi, [cmm_L_str_28]
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL6reportPKc
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB7_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB7_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov r14d, ecx
        mov r13d, edx
        mov r15d, esi
        mov r12d, edi
        mov rax, qword[rbp + 16]
        mov qword[rbp - 64], rax
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB8_1:
        cmp rax, rcx
        je cmm_LBB8_4
        cmp dword[rdx], r8d
        je cmm_LBB8_5
        inc rcx
        add rdx, 20
        jmp cmm_LBB8_1
cmm_LBB8_4:
        mov ecx, eax
cmm_LBB8_5:
        cmp ecx, 512
        je cmm_LBB8_9
        cmp ecx, eax
        jne cmm_LBB8_8
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB8_8:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r12d
        mov dword[rax + rcx + 4], r15d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], r8d
        mov edi, r12d
        mov esi, r15d
        mov edx, r13d
        mov ecx, r14d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        lea eax, [r13 - 1]
        mov dword[rbp - 48], eax
        lea eax, [r14 - 1]
        mov dword[rbp - 44], eax
        push 1
        pop rcx
        mov edi, r12d
        mov esi, r15d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov qword[rbp - 56], r13
        mov r13, r15
        inc r15d
        lea ecx, [r14 - 2]
        mov edi, r12d
        mov esi, r15d
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 56]
        lea edi, [rax + r12]
        dec edi
        mov esi, r15d
        mov r15, r13
        mov r13, qword[rbp - 56]
        push 1
        pop rdx
        mov ecx, dword[rbp - 44]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r14 + r15]
        dec esi
        mov edi, r12d
        mov edx, dword[rbp - 48]
        push 1
        pop rcx
        mov r8d, 8421504
        call _ZL7DrawBariiiij
cmm_LBB8_9:
        mov rdi, qword[rbp - 64]
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB8_10:
        cmp ecx, 24
        jae cmm_LBB8_12
        mov eax, ebx
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB8_10
cmm_LBB8_12:
        shr r14d, 1
        lea ebx, [r15 + r14]
        add ebx, -6
        shl esi, 3
        sub r13d, esi
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        mov rcx, r15
        lea r15d, [r12 + rax]
        inc r15d
        lea edi, [r12 + rax + 2]
        lea esi, [rcx + r14 - 5]
        mov edx, r8d
        mov r14, qword[rbp - 64]
        mov rcx, r14
        call _ZL9WriteTextiiijPKc
        mov edi, r15d
        mov esi, ebx
        mov edx, 16777215
        mov rcx, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL10draw_fieldiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r12d, edi
        imul ebx, edi, 30
        lea r13d, [rbx + 14]
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        push 78
        pop rdi
        push 24
        pop rcx
        mov esi, r13d
        mov edx, 388
        xor r8d, r8d
        call _ZL7DrawBariiiij
        lea esi, [rbx + 37]
        cmp r12d, dword[_ZL5focus]
        mov eax, 65535
        mov r8d, 10066329
        cmove r8d, eax
        push 1
        pop rcx
        push 78
        pop rdi
        mov edx, 388
        call _ZL7DrawBariiiij
        cmp r15d, 48
        mov eax, r15d
        lea rcx, [r14 + rax - 47]
        cmovl rcx, r14
        add ebx, 18
        push 84
        pop rdi
        mov esi, ebx
        mov edx, 65535
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL7DrawBariiiij:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB10_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB10_5
        jmp cmm_LBB10_2
cmm_LBB10_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB10_2:
        cmp r11, rdx
        jl cmm_LBB10_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB10_1
cmm_LBB10_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB11_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB11_2:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB11_12
        cmp r12d, eax
        jge cmm_LBB11_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB11_5:
        cmp rdx, 16
        je cmm_LBB11_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB11_7:
        cmp r14d, 8
        je cmm_LBB11_8
        bt r15d, r14d
        jae cmm_LBB11_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call _ZL7DrawBariiiij
cmm_LBB11_11:
        inc r14d
        jmp cmm_LBB11_7
cmm_LBB11_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB11_5
cmm_LBB11_13:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB11_2
cmm_LBB11_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL6appendPcPKci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZL10cmm_lengthPKc
        cdqe
cmm_LBB13_1:
        mov cl, byte[rbx]
        test cl, cl
        je cmm_LBB13_6
        cmp cl, 32
        jb cmm_LBB13_6
        cmp rax, 510
        jg cmm_LBB13_6
        cmp cl, 34
        je cmm_LBB13_6
        mov byte[r14 + rax], cl
        mov byte[r14 + rax + 1], 0
        inc rax
        inc rbx
        jmp cmm_LBB13_1
cmm_LBB13_6:
        test cl, cl
        sete al
        pop rbx
        pop r14
        pop rbp
        ret
_ZL6getargPPc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
cmm_LBB14_1:
        movzx edx, byte[rcx]
        cmp edx, 9
        je cmm_LBB14_19
        cmp edx, 13
        je cmm_LBB14_19
        cmp edx, 32
        jne cmm_LBB14_4
cmm_LBB14_19:
        inc rcx
        jmp cmm_LBB14_1
cmm_LBB14_4:
        test edx, edx
        jne cmm_LBB14_5
        xor eax, eax
        jmp cmm_LBB14_18
cmm_LBB14_5:
        xor eax, eax
        mov r8, rcx
        mov rsi, rcx
cmm_LBB14_6:
        test dl, dl
        je cmm_LBB14_16
        test eax, eax
        je cmm_LBB14_8
        cmp dl, 34
        jne cmm_LBB14_12
        jmp cmm_LBB14_14
cmm_LBB14_8:
        cmp dl, 34
        je cmm_LBB14_14
        movzx r9d, dl
        cmp r9d, 9
        je cmm_LBB14_16
        cmp r9d, 13
        je cmm_LBB14_16
        cmp r9d, 32
        je cmm_LBB14_16
cmm_LBB14_12:
        mov byte[rsi], dl
        inc rsi
        jmp cmm_LBB14_15
cmm_LBB14_14:
        xor eax, 1
cmm_LBB14_15:
        mov dl, byte[r8 + 1]
        inc r8
        jmp cmm_LBB14_6
cmm_LBB14_16:
        cmp dl, 1
        sbb r8, -1
        mov qword[rdi], r8
        mov byte[rsi], 0
        test eax, eax
        lea rax, [cmm_L_str_10]
        cmove rax, rcx
cmm_LBB14_18:
        pop rbp
        ret
_ZL6startsPKcS0_:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB15_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je cmm_LBB15_3
        cmp byte[rdi + rax], cl
        lea rax, [rax + 1]
        je cmm_LBB15_1
cmm_LBB15_3:
        test cl, cl
        sete al
        pop rbp
        ret
_ZL8argumentPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rbx, [_ZL7command]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        add eax, r15d
        add eax, -4093
        cmp eax, -4097
        jae cmm_LBB16_2
cmm_LBB16_1:
        xor eax, eax
cmm_LBB16_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB16_2:
        mov rax, 4294967296
        movsxd rcx, r15d
        mov word[rcx + rbx], 8736
        add r15d, 2
        movsxd rdx, r15d
        mov rcx, rdx
        shl rcx, 32
        xor esi, esi
cmm_LBB16_3:
        movzx edi, byte[r14 + rsi]
        test edi, edi
        je cmm_LBB16_7
        cmp edi, 34
        je cmm_LBB16_1
        cmp dil, 32
        jb cmm_LBB16_1
        lea r8, [rdx + rsi]
        mov byte[rbx + r8], dil
        add rcx, rax
        inc rsi
        jmp cmm_LBB16_3
cmm_LBB16_7:
        mov rdx, rcx
        sar rdx, 32
        mov byte[rdx + rbx], 34
        add rax, rcx
        sar rax, 32
        mov byte[rax + rbx], 0
        mov al, 1
        jmp cmm_LBB16_8
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB18_1:
        cmp rcx, rdi
        jae cmm_LBB18_4
        cmp ebx, 22
        je cmm_LBB18_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB18_1
cmm_LBB18_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB18_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB18_11
cmm_LBB18_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB18_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB18_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB18_10
cmm_LBB18_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB18_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB18_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB18_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB18_11
_ZL5identc:
        push rbp
        mov rbp, rsp
        cmp dil, 95
        sete al
        lea ecx, [rdi - 48]
        cmp cl, 10
        setb cl
        or cl, al
        mov al, 1
        jne cmm_LBB19_2
        or dil, 32
        add dil, -97
        cmp dil, 26
        setb al
cmm_LBB19_2:
        pop rbp
        ret
_ZL10skip_spacePKc:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, 4294977024
cmm_LBB20_1:
        movzx edx, byte[rax]
        cmp rdx, 32
        ja cmm_LBB20_4
        bt rcx, rdx
        jae cmm_LBB20_4
        inc rax
        jmp cmm_LBB20_1
cmm_LBB20_4:
        pop rbp
        ret
cmm_L_str:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,83,67,67,46,66,73,78,32,0
cmm_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
cmm_L_str_2:
        db 45,104,0
cmm_L_str_3:
        db 45,45,104,101,108,112,0
cmm_L_str_4:
        db 83,109,97,108,108,32,67,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,13,10,115,99,99,32,91,45,109,93,32,91,45,100,78,65,77,69,91,61,118,97,108,117,101,93,93,32,91,45,73,32,100,105,114,93,32,91,45,111,32,111,117,116,112,117,116,46,98,105,110,93,32,115,111,117,114,99,101,91,46,99,93,13,10,0
cmm_L_str_5:
        db 117,115,97,103,101,58,32,115,99,99,32,91,45,111,32,111,117,116,112,117,116,46,98,105,110,93,32,115,111,117,114,99,101,46,99,0
cmm_L_str_6:
        db 83,109,97,108,108,32,67,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,13,10,0
cmm_L_str_7:
        db 67,111,112,121,114,105,103,104,116,32,49,57,56,50,45,49,57,57,56,32,74,46,32,69,46,32,72,101,110,100,114,105,120,44,32,72,32,84,32,87,97,108,104,101,105,109,13,10,0
cmm_L_str_8:
        db 75,111,108,105,98,114,105,79,83,32,112,111,114,116,32,50,48,48,56,32,45,32,106,97,99,101,107,109,46,112,108,64,103,109,97,105,108,46,99,111,109,13,10,13,10,0
cmm_L_str_9:
        db 80,114,101,115,115,32,70,53,32,116,111,32,98,117,105,108,100,32,116,104,101,32,111,114,105,103,105,110,97,108,32,101,120,97,109,112,108,101,46,0
cmm_L_str_10:
        db 1 dup 0
cmm_L_str_11:
        db 99,97,110,110,111,116,32,108,97,117,110,99,104,32,111,117,116,112,117,116,0
cmm_L_str_12:
        db 83,109,97,108,108,32,67,32,99,111,109,112,105,108,101,114,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,0
cmm_L_str_13:
        db 80,97,116,104,32,45,62,0
cmm_L_str_14:
        db 70,105,108,101,32,45,62,0
cmm_L_str_15:
        db 70,53,32,67,111,109,112,105,108,101,0
cmm_L_str_16:
        db 70,54,32,82,117,110,0
cmm_L_str_17:
        db 84,97,98,32,115,101,108,101,99,116,115,32,97,32,102,105,101,108,100,32,32,32,69,110,116,101,114,32,99,111,109,112,105,108,101,115,32,32,32,67,116,114,108,43,65,32,114,101,112,108,97,99,101,115,32,32,32,69,115,99,32,99,108,111,115,101,115,0
cmm_L_str_18:
        db 47,0
cmm_L_str_19:
        db 105,110,118,97,108,105,100,32,105,110,112,117,116,32,112,97,116,104,0
cmm_L_str_20:
        db 45,109,0
cmm_L_str_21:
        db 45,77,0
cmm_L_str_22:
        db 45,111,0
cmm_L_str_23:
        db 45,68,0
cmm_L_str_24:
        db 45,100,0
cmm_L_str_25:
        db 45,73,0
cmm_L_str_26:
        db 101,120,112,101,99,116,101,100,32,46,67,32,105,110,112,117,116,32,97,110,100,32,46,66,73,78,32,111,117,116,112,117,116,0
cmm_L_str_27:
        db 67,111,109,112,105,108,105,110,103,32,0
cmm_L_str_28:
        db 13,10,0
cmm_L_str_29:
        db 47,80,82,79,71,82,65,77,83,47,84,67,67,46,66,73,78,0
cmm_L_str_30:
        db 83,67,67,58,32,99,97,110,110,111,116,32,114,101,109,111,118,101,32,116,101,109,112,111,114,97,114,121,32,115,111,117,114,99,101,13,10,0
cmm_L_str_31:
        db 99,97,110,110,111,116,32,114,117,110,32,84,105,110,121,67,67,0
cmm_L_str_32:
        db 99,111,109,112,105,108,97,116,105,111,110,32,102,97,105,108,101,100,0
cmm_L_str_33:
        db 83,67,67,58,32,0
cmm_L_str_34:
        db 46,67,0
cmm_L_str_35:
        db 46,66,73,78,0
cmm_L_str_36:
        db 45,73,47,75,79,76,73,66,82,73,79,83,47,68,69,86,69,76,79,80,47,83,67,67,47,69,88,65,77,80,76,69,0
cmm_L_str_37:
        db 45,119,0
cmm_L_str_38:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_39:
        db 99,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,0
cmm_L_str_40:
        db 115,111,117,114,99,101,32,101,120,99,101,101,100,115,32,50,53,54,32,75,105,66,0
cmm_L_str_41:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,111,117,114,99,101,0
cmm_L_str_42:
        db 98,105,110,97,114,121,32,115,111,117,114,99,101,0
cmm_L_str_43:
        db 35,100,101,102,105,110,101,32,109,97,105,110,32,115,99,99,95,109,97,105,110,10,35,100,101,102,105,110,101,32,95,95,83,77,65,76,76,95,67,95,95,32,49,10,35,100,101,102,105,110,101,32,89,69,83,32,49,10,35,100,101,102,105,110,101,32,78,79,32,48,10,35,100,101,102,105,110,101,32,67,82,32,49,51,10,35,100,101,102,105,110,101,32,76,70,32,49,48,10,35,100,101,102,105,110,101,32,66,69,76,76,32,55,10,35,100,101,102,105,110,101,32,83,80,65,67,69,32,51,50,10,35,100,101,102,105,110,101,32,78,69,87,76,73,78,69,32,49,48,10,35,100,101,102,105,110,101,32,69,82,82,32,40,45,50,41,10,0
cmm_L_str_44:
        db 35,108,105,110,101,32,49,10,0
cmm_L_str_45:
        db 47,47,0
cmm_L_str_46:
        db 47,42,0
cmm_L_str_47:
        db 42,47,0
cmm_L_str_48:
        db 117,110,116,101,114,109,105,110,97,116,101,100,32,99,111,109,109,101,110,116,0
cmm_L_str_49:
        db 35,97,115,109,0
cmm_L_str_50:
        db 35,101,110,100,97,115,109,0
cmm_L_str_51:
        db 117,110,115,117,112,112,111,114,116,101,100,32,35,97,115,109,32,98,108,111,99,107,0
cmm_L_str_52:
        db 109,97,105,110,0
cmm_L_str_53:
        db 118,111,105,100,0
cmm_L_str_54:
        db 116,111,111,32,109,97,110,121,32,102,117,110,99,116,105,111,110,32,110,97,109,101,115,0
cmm_L_str_55:
        db 105,110,116,32,0
cmm_L_str_56:
        db 40,41,59,10,0
cmm_L_str_57:
        db 105,110,116,0
cmm_L_str_58:
        db 108,111,110,103,0
cmm_L_str_59:
        db 10,35,117,110,100,101,102,32,109,97,105,110,10,105,110,116,32,109,97,105,110,40,105,110,116,32,97,114,103,99,44,99,104,97,114,32,42,42,97,114,103,118,41,123,0
cmm_L_str_60:
        db 114,101,116,117,114,110,32,0
cmm_L_str_61:
        db 115,99,99,95,109,97,105,110,40,41,59,0
cmm_L_str_62:
        db 115,99,99,95,109,97,105,110,40,97,114,103,99,44,97,114,103,118,41,59,0
cmm_L_str_63:
        db 114,101,116,117,114,110,32,48,59,0
cmm_L_str_64:
        db 125,10,0
cmm_L_str_65:
        db 117,115,101,51,50,111,114,103,48,120,48,100,98,39,77,69,78,85,69,84,48,49,39,100,100,48,120,48,49,100,100,95,109,97,105,110,100,100,73,95,69,78,68,100,100,48,120,49,48,48,48,48,48,100,100,48,120,55,102,102,102,48,100,100,48,120,48,44,48,120,48,105,110,99,108,117,100,101,39,73,78,84,82,73,78,83,46,65,83,77,39,0
cmm_L_str_66:
        db 73,95,69,78,68,58,0
cmm_L_str_67:
        db 99,104,97,114,32,0
cmm_L_str_68:
        db 117,110,115,105,103,110,101,100,32,0
cmm_L_str_69:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
cmm_L_str_70:
        db 99,97,110,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,115,111,117,114,99,101,0
align 16
cmm_initial:
        align 16
        _ZL8filename = cmm_rw + ($ - cmm_initial)
        db 69,88,65,77,80,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 16
        _ZL9directory = cmm_rw + ($ - cmm_initial)
        db 47,75,79,76,73,66,82,73,79,83,47,68,69,86,69,76,79,80,47,83,67,67,47,69,88,65,77,80,76,69,47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL8attached:
        rb 4
        align 16
_ZL7command:
        rb 4096
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 4
_ZL5focus:
        rb 4
        align 4
_ZL7replace:
        rb 1
        align 4
_ZL8compiled:
        rb 1
        align 16
_ZL6output:
        rb 512
        align 4
_ZL3row:
        rb 4
        align 16
_ZL9log_lines:
        rb 852
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL7monitor:
        rb 1
        align 16
_ZL5input:
        rb 512
        align 4
_ZL3col:
        rb 4
        align 16
_ZL4temp:
        rb 20
        align 8
_ZL6source:
        rb 8
        align 8
_ZL7storage:
        rb 8
        align 8
_ZL10translated:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
