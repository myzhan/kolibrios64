; Generated native x86-64 assembly.
Options:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[rdi], 64
        jne cmm_LBB0_8
        push 1
        pop rcx
        xor eax, eax
        push -48
        pop rdx
        push -87
        pop r8
cmm_LBB0_2:
        cmp rcx, 12
        je cmm_LBB0_7
        movzx r9d, byte[rdi + rcx]
        lea r11d, [r9 - 48]
        mov r10, rdx
        cmp r11b, 10
        jb cmm_LBB0_6
        lea r11d, [r9 - 97]
        mov r10, r8
        cmp r11b, 5
        ja cmm_LBB0_5
cmm_LBB0_6:
        shl rax, 4
        add rax, r10
        add rax, r9
        inc rcx
        jmp cmm_LBB0_2
cmm_LBB0_7:
        mov qword[rsi], rax
        push 1
        pop rax
        jmp cmm_LBB0_8
cmm_LBB0_5:
        xor eax, eax
cmm_LBB0_8:
        pop rbp
        ret
DrawSelection:
        test edi, edi
        jle cmm_LBB1_8
        cmp dword[cmm_popup+7184], edi
        jl cmm_LBB1_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        dec edi
        imul rax, rdi, 24
        lea rcx, [cmm_popup]
        mov r15d, dword[rax + rcx + 4112]
        sub r15d, dword[cmm_popup+7192]
        lea eax, [r15 + 2]
        cmp eax, 2
        jl cmm_LBB1_7
        add eax, 24
        mov ecx, dword[cmm_popup+7180]
        add ecx, -2
        cmp eax, ecx
        jle cmm_LBB1_4
cmm_LBB1_7:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
cmm_LBB1_8:
        ret
cmm_LBB1_4:
        push 9
        pop rbx
        push 5
        pop r12
        push 1
        pop r14
cmm_LBB1_5:
        cmp ebx, -1
        je cmm_LBB1_7
        mov edi, dword[cmm_popup+7168]
        add edi, r12d
        lea esi, [r15 + r12]
        add esi, 5
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 15597568
        call DrawBar
        add ebx, -2
        inc r12d
        jmp cmm_LBB1_5
DrawBar:
        test edx, edx
        jle cmm_LBB2_9
        test ecx, ecx
        jle cmm_LBB2_9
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
cmm_LBB2_3:
        cmp rsi, rcx
        jge cmm_LBB2_8
        mov r11, rax
cmm_LBB2_5:
        cmp r11, rdx
        jge cmm_LBB2_6
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB2_5
cmm_LBB2_6:
        inc rsi
        add rdi, r9
        jmp cmm_LBB2_3
cmm_LBB2_8:
        pop rbx
        pop rbp
cmm_LBB2_9:
        ret
cmm_entry:
        test rdi, rdi
        je cmm_LBB3_131
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r15, rdi
        cmp byte[rdi], 0
        je cmm_LBB3_130
        lea rsi, [rbp - 136]
        and qword[rsi], 0
        mov rdi, r15
        call Options
        test eax, eax
        je cmm_LBB3_4
        mov r12, qword[rbp - 136]
        mov eax, r12d
        mov r13d, r12d
        movzx ecx, r12b
        mov qword[rbp - 96], rcx
        shr r12, 28
        shr eax, 12
        movzx ebx, ax
        shr r13d, 8
        and r13d, 15
        add r15, 12
        xor eax, eax
        mov qword[rbp - 104], rax
        jmp cmm_LBB3_7
cmm_LBB3_4:
        lea rdx, [cmm_L_str]
        push 10
        pop rdi
        push 41
        pop rsi
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov rcx, rax
        mov qword[rbp - 104], rax
        test rax, rax
        jle cmm_LBB3_130
        cmp rdx, 16
        jb cmm_LBB3_130
        mov rax, qword[rbp - 104]
        mov ecx, dword[rax]
        mov qword[rbp - 96], rcx
        mov r12d, dword[rax + 4]
        mov ebx, dword[rax + 8]
        mov r13d, dword[rax + 12]
        and dword[rax], 0
cmm_LBB3_7:
        cmp r13d, 3
        ja cmm_LBB3_130
        cmp dword[rbp - 96], 0
        js cmm_LBB3_130
        cmp dword[rbp - 96], 128
        jg cmm_LBB3_130
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp eax, 3407872
        jb cmm_LBB3_130
        movzx r8d, ax
        cmp r8d, 128
        jb cmm_LBB3_130
        mov esi, eax
        shr esi, 16
        mov ecx, 800
        cmp r8d, ecx
        cmovb ecx, r8d
        mov dword[frame_w], ecx
        lea ecx, [rsi - 24]
        cmp eax, 40960000
        mov eax, 600
        cmovb eax, ecx
        mov dword[frame_h], eax
        and qword[cmm_popup+7192], 0
        and dword[cmm_popup+7184], 0
        cmp eax, 28
        jl cmm_LBB3_130
        mov dword[rbp - 88], ebx
        xor eax, eax
        lea r10, [cmm_popup]
cmm_LBB3_14:
        mov cl, byte[r15 + rax]
        test cl, cl
        je cmm_LBB3_17
        cmp rax, 4095
        je cmm_LBB3_38
        mov byte[rax + r10], cl
        inc rax
        jmp cmm_LBB3_14
cmm_LBB3_17:
        mov byte[rax + r10], 0
        xor r11d, r11d
        mov r15d, 9217
        mov rbx, r10
        mov dword[rbp - 48], 0
        xor r9d, r9d
        xor edx, edx
cmm_LBB3_18:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB3_36
        mov rdi, rbx
        inc rbx
        xor r14d, r14d
cmm_LBB3_20:
        cmp al, 13
        ja cmm_LBB3_26
        movzx ecx, al
        bt r15d, ecx
        jb cmm_LBB3_22
cmm_LBB3_26:
        cmp al, 124
        jne cmm_LBB3_29
        test r14, r14
        jne cmm_LBB3_29
        mov byte[rbx - 1], 0
        mov r14, rbx
cmm_LBB3_29:
        mov al, byte[rbx]
        inc rbx
        jmp cmm_LBB3_20
cmm_LBB3_22:
        dec rbx
cmm_LBB3_23:
        cmp al, 13
        je cmm_LBB3_25
        movzx eax, al
        cmp eax, 10
        jne cmm_LBB3_30
cmm_LBB3_25:
        mov byte[rbx], 0
        mov al, byte[rbx + 1]
        inc rbx
        jmp cmm_LBB3_23
cmm_LBB3_30:
        movzx eax, byte[rdi]
        test eax, eax
        je cmm_LBB3_18
        cmp eax, 45
        jne cmm_LBB3_34
        cmp byte[rdi + 1], 0
        jne cmm_LBB3_34
        add r9d, 4
        jmp cmm_LBB3_18
cmm_LBB3_34:
        cmp edx, 128
        je cmm_LBB3_38
        mov eax, edx
        inc edx
        mov dword[rbp - 60], edx
        imul rax, rax, 24
        mov qword[rax + r10 + 4096], rdi
        mov qword[rax + r10 + 4104], r14
        mov dword[rax + r10 + 4112], r9d
        add r9d, 24
        mov dword[rbp - 56], r9d
        mov dword[rbp - 80], r8d
        mov qword[rbp - 72], rsi
        mov qword[rbp - 112], r11
        call cmm_length
        mov dword[rbp - 52], eax
        mov rdi, r14
        call cmm_length
        mov r11, qword[rbp - 112]
        lea r10, [cmm_popup]
        mov r9d, dword[rbp - 56]
        mov edx, dword[rbp - 60]
        mov rsi, qword[rbp - 72]
        mov r8d, dword[rbp - 80]
        mov ecx, dword[rbp - 48]
        mov edi, dword[rbp - 52]
        cmp edi, ecx
        cmovg ecx, edi
        mov dword[rbp - 48], ecx
        cmp eax, r11d
        cmovg r11d, eax
        jmp cmm_LBB3_18
cmm_LBB3_36:
        test edx, edx
        je cmm_LBB3_38
        lea eax, [r11 + 2]
        test r11d, r11d
        cmove eax, r11d
        add eax, dword[rbp - 48]
        lea eax, [8*rax + 30]
        mov ecx, dword[frame_w]
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[cmm_popup+7176], ecx
        add r9d, 4
        mov eax, dword[frame_h]
        cmp r9d, eax
        cmovge r9d, eax
        mov dword[cmm_popup+7180], r9d
        and qword[cmm_popup+7168], 0
        push 15
        pop rdi
        mov r15, rsi
        mov esi, 67108864
        mov ebx, edx
        xor edx, edx
        xor ecx, ecx
        mov r14d, r8d
        xor r8d, r8d
        call cmm_call
        mov rax, qword[rbp - 96]
        lea edi, [rax - 1]
        cmp ebx, eax
        mov ecx, 0
        cmovl edi, ecx
        mov dword[cmm_popup+7184], ebx
        test eax, eax
        cmovle edi, ecx
        call cmm_menu_select
        mov rsi, r15
        mov r8d, r14d
cmm_LBB3_38:
        cmp dword[cmm_popup+7184], 0
        je cmm_LBB3_130
        cmp qword[rbp - 104], 0
        je cmm_LBB3_41
        or dword[cmm_popup+7188], -1
cmm_LBB3_41:
        mov ebx, dword[cmm_popup+7176]
        xor ecx, ecx
        mov eax, 0
        test r12d, r12d
        jle cmm_LBB3_44
        mov eax, r13d
        and eax, 1
        neg eax
        and eax, ebx
        sub r12d, eax
        mov eax, 0
        js cmm_LBB3_44
        mov eax, r8d
        sub eax, ebx
        cmp r12d, eax
        cmovl eax, r12d
cmm_LBB3_44:
        mov r14d, dword[cmm_popup+7180]
        mov edx, dword[rbp - 88]
        test edx, edx
        jle cmm_LBB3_47
        shl r13d, 30
        sar r13d, 31
        and r13d, r14d
        sub edx, r13d
        js cmm_LBB3_47
        sub esi, r14d
        cmp edx, esi
        cmovl esi, edx
        mov ecx, esi
cmm_LBB3_47:
        cmp ecx, 25
        push 24
        pop rsi
        cmovge esi, ecx
        cmp ebx, 129
        mov r15d, 128
        cmovge r15d, ebx
        lea ecx, [rax + r15]
        mov edi, r8d
        sub edi, r15d
        cmp ecx, r8d
        cmovle edi, eax
        sub eax, edi
        mov dword[cmm_popup+7168], eax
        mov dword[frame_w], r15d
        mov dword[frame_h], r14d
        mov eax, r14d
        shl eax, 16
        or eax, r15d
        movsxd rdx, eax
        shl esi, 16
        add esi, -1572864
        or esi, edi
        movsxd rcx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        push 1
        pop r8
        call cmm_call
        test rax, rax
        jne cmm_LBB3_130
        cmp r14d, -23
        push -24
        pop rax
        cmovge eax, r14d
        add eax, 24
        mov ecx, r15d
        xor edx, edx
        lea rsi, [frame]
cmm_LBB3_49:
        cmp edx, eax
        je cmm_LBB3_58
        xor edi, edi
cmm_LBB3_51:
        cmp ecx, edi
        je cmm_LBB3_52
        cmp edx, 24
        jb cmm_LBB3_54
        mov r8d, dword[cmm_popup+7168]
        cmp edi, r8d
        jge cmm_LBB3_56
cmm_LBB3_54:
        xor r8d, r8d
        jmp cmm_LBB3_57
cmm_LBB3_56:
        add r8d, ebx
        cmp edi, r8d
        setl r8b
cmm_LBB3_57:
        mov byte[rsi + rdi], r8b
        inc rdi
        jmp cmm_LBB3_51
cmm_LBB3_52:
        inc edx
        add rsi, rdi
        jmp cmm_LBB3_49
cmm_LBB3_58:
        lea rdx, [frame]
        push 13
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB3_130
        lea rdx, [sc]
        push 13
        pop rbx
        push 120
        pop rsi
        push 40
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB3_60:
        cmp dword[cmm_popup+7184], 0
        je cmm_LBB3_127
        mov ebx, dword[cmm_popup+7168]
        mov r12d, dword[cmm_popup+7172]
        mov r13d, dword[cmm_popup+7176]
        mov r15d, dword[cmm_popup+7180]
        mov r8d, dword[sc+20]
        mov edi, ebx
        mov esi, r12d
        mov edx, r13d
        mov ecx, r15d
        call DrawBar
        lea eax, [r13 - 1]
        mov dword[rbp - 48], eax
        lea eax, [r15 - 1]
        mov dword[rbp - 88], eax
        mov r8d, dword[sc+12]
        mov dword[rbp - 72], r8d
        mov eax, dword[sc+8]
        mov dword[rbp - 80], eax
        mov edi, ebx
        mov esi, r12d
        mov edx, r13d
        push 1
        pop rcx
        call DrawBar
        lea r14d, [r12 + 1]
        lea ecx, [r15 - 2]
        mov edi, ebx
        mov esi, r14d
        push 1
        pop rdx
        mov r8d, dword[rbp - 72]
        call DrawBar
        lea edi, [rbx + r13]
        dec edi
        mov esi, r14d
        push 1
        pop rdx
        mov ecx, dword[rbp - 88]
        mov r14d, dword[rbp - 80]
        mov r8d, r14d
        call DrawBar
        lea esi, [r15 + r12]
        dec esi
        mov edi, ebx
        mov edx, dword[rbp - 48]
        push 1
        pop rcx
        mov r8d, r14d
        call DrawBar
        lea eax, [r12 + 2]
        mov qword[rbp - 88], rax
        mov eax, r12d
        add eax, 6
        mov dword[rbp - 60], eax
        lea eax, [r15 + r12]
        add eax, -2
        mov dword[rbp - 72], eax
        lea eax, [rbx + 4]
        mov dword[rbp - 56], eax
        lea eax, [r13 - 8]
        mov dword[rbp - 112], eax
        lea eax, [rbx + 2]
        mov dword[rbp - 120], eax
        mov eax, r13d
        add eax, -4
        mov dword[rbp - 116], eax
        mov eax, ebx
        add eax, 13
        mov dword[rbp - 52], eax
        lea eax, [rbx + r13]
        add eax, -13
        mov dword[rbp - 124], eax
        xor edx, edx
        lea r14, [cmm_popup+4112]
        xor eax, eax
cmm_LBB3_62:
        movsxd rcx, dword[cmm_popup+7184]
        cmp rdx, rcx
        jge cmm_LBB3_74
        mov r15, qword[r14 - 16]
        mov rcx, qword[r14 - 8]
        mov qword[rbp - 80], rcx
        mov r12d, dword[r14]
        mov rcx, qword[rbp - 88]
        lea r13d, [r12 + rcx]
        sub r13d, dword[cmm_popup+7192]
        cmp r12d, eax
        mov qword[rbp - 48], rdx
        jle cmm_LBB3_67
        cmp r13d, dword[rbp - 60]
        jl cmm_LBB3_67
        cmp r13d, dword[rbp - 72]
        jge cmm_LBB3_67
        lea esi, [r13 - 2]
        mov r8d, dword[sc+8]
        mov edi, dword[rbp - 56]
        mov edx, dword[rbp - 112]
        push 1
        pop rcx
        call DrawBar
        mov rdx, qword[rbp - 48]
cmm_LBB3_67:
        cmp r13d, dword[rbp - 88]
        jl cmm_LBB3_73
        lea eax, [r13 + 24]
        cmp eax, dword[rbp - 72]
        jg cmm_LBB3_73
        mov ebx, dword[cmm_popup+7188]
        cmp rdx, rbx
        jne cmm_LBB3_71
        mov r8d, dword[sc+24]
        mov edi, dword[rbp - 120]
        mov esi, r13d
        mov edx, dword[rbp - 116]
        push 24
        pop rcx
        call DrawBar
        mov rdx, qword[rbp - 48]
cmm_LBB3_71:
        xor eax, eax
        cmp rdx, rbx
        setne al
        add r13d, 4
        lea rcx, [sc]
        mov edx, dword[rcx + 4*rax + 28]
        mov edi, dword[rbp - 52]
        mov esi, r13d
        mov rcx, r15
        call WriteText
        mov rdx, qword[rbp - 48]
        cmp qword[rbp - 80], 0
        je cmm_LBB3_73
        xor r15d, r15d
        cmp rdx, rbx
        setne r15b
        mov rbx, qword[rbp - 80]
        mov rdi, rbx
        call cmm_length
        shl eax, 3
        mov edi, dword[rbp - 124]
        sub edi, eax
        lea rax, [sc]
        mov edx, dword[rax + 8*r15 + 28]
        mov esi, r13d
        mov rcx, rbx
        call WriteText
        mov rdx, qword[rbp - 48]
cmm_LBB3_73:
        add r12d, 24
        inc rdx
        add r14, 24
        mov eax, r12d
        jmp cmm_LBB3_62
cmm_LBB3_74:
        mov rdi, qword[rbp - 96]
        call DrawSelection
        call cmm_present
        mov esi, 100665375
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne cmm_LBB3_130
        mov eax, r14d
        and eax, 100663311
        mov ebx, dword[cmm_popup+7188]
        cmp rax, 1
        jne cmm_LBB3_84
        test ebx, ebx
        jns cmm_LBB3_84
        call GetKeyScancode
        cmp al, 71
        je cmm_LBB3_119
        movzx eax, al
        cmp eax, 72
        je cmm_LBB3_83
        cmp eax, 79
        je cmm_LBB3_83
        cmp eax, 80
        je cmm_LBB3_119
        cmp eax, 1
        je cmm_LBB3_130
        cmp eax, 28
        jne cmm_LBB3_60
        jmp cmm_LBB3_130
cmm_LBB3_84:
        test rax, rax
        je cmm_LBB3_60
        bt r14d, 25
        jb cmm_LBB3_86
        mov r12d, dword[cmm_popup+7184]
        test r14d, 67108870
        je cmm_LBB3_110
        push 3
        pop rdi
        call cmm_read_input
        mov rcx, rax
        shr rcx, 32
        mov ebx, ecx
        and ebx, 1792
        bt r14d, 26
        jb cmm_LBB3_90
        test ebx, ebx
        je cmm_LBB3_60
cmm_LBB3_90:
        mov edx, eax
        cwde
        sub eax, dword[cmm_popup+7168]
        sar edx, 16
        sub edx, dword[cmm_popup+7172]
        test cx, 1792
        je cmm_LBB3_93
        bt ecx, 8
        jae cmm_LBB3_126
        cmp eax, 1
        jg cmm_LBB3_94
        jmp cmm_LBB3_126
cmm_LBB3_83:
        mov edi, dword[cmm_popup+7184]
        dec edi
        call cmm_menu_select
        jmp cmm_LBB3_60
cmm_LBB3_86:
        and dword[cmm_popup+7196], 0
cmm_LBB3_126:
        and dword[cmm_popup+7184], 0
        jmp cmm_LBB3_60
cmm_LBB3_110:
        test r14b, 8
        jne cmm_LBB3_111
        call GetKeyScancode
        cmp al, 1
        je cmm_LBB3_126
        movzx eax, al
        cmp eax, 80
        je cmm_LBB3_123
        cmp eax, 71
        je cmm_LBB3_119
        cmp eax, 72
        je cmm_LBB3_121
        cmp eax, 79
        je cmm_LBB3_120
        cmp eax, 28
        jne cmm_LBB3_60
        inc ebx
        mov dword[cmm_popup+7196], ebx
        jmp cmm_LBB3_126
cmm_LBB3_119:
        xor edi, edi
        call cmm_menu_select
        jmp cmm_LBB3_60
cmm_LBB3_111:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        add ebx, r12d
        cdq
        idiv r12d
        add ebx, edx
cmm_LBB3_124:
        mov eax, ebx
cmm_LBB3_122:
        cdq
        idiv r12d
        mov edi, edx
        call cmm_menu_select
        jmp cmm_LBB3_60
cmm_LBB3_93:
        cmp eax, 2
        jl cmm_LBB3_60
cmm_LBB3_94:
        mov esi, dword[cmm_popup+7176]
        add esi, -2
        cmp eax, esi
        jge cmm_LBB3_125
        cmp edx, 2
        jl cmm_LBB3_125
        mov eax, dword[cmm_popup+7180]
        lea esi, [rax - 2]
        cmp edx, esi
        jge cmm_LBB3_125
        add edx, -2
        mov esi, dword[cmm_popup+7192]
        add eax, -4
        test r12d, r12d
        mov edi, 0
        cmovle r12d, edi
        lea r9, [cmm_popup+4112]
        xor edi, edi
cmm_LBB3_98:
        mov r8b, 1
        cmp r12, rdi
        je cmm_LBB3_107
        mov r10d, dword[r9]
        sub r10d, esi
        js cmm_LBB3_105
        lea r11d, [r10 + 24]
        cmp r11d, eax
        jg cmm_LBB3_105
        cmp edx, r10d
        jl cmm_LBB3_105
        cmp edx, r11d
        jl cmm_LBB3_103
cmm_LBB3_105:
        inc rdi
        add r9, 24
        jmp cmm_LBB3_98
cmm_LBB3_125:
        test cx, 1792
        jne cmm_LBB3_126
        jmp cmm_LBB3_60
cmm_LBB3_120:
        dec r12d
        mov edi, r12d
        call cmm_menu_select
        jmp cmm_LBB3_60
cmm_LBB3_121:
        lea eax, [rbx + r12]
        dec eax
        jmp cmm_LBB3_122
cmm_LBB3_123:
        inc ebx
        jmp cmm_LBB3_124
cmm_LBB3_103:
        test cx, 1792
        je cmm_LBB3_104
        inc edi
        mov dword[cmm_popup+7196], edi
        jmp cmm_LBB3_107
cmm_LBB3_104:
        call cmm_menu_select
        xor r8d, r8d
cmm_LBB3_107:
        test r8b, r8b
        je cmm_LBB3_60
        cmp dword[cmm_popup+7196], 0
        je cmm_LBB3_60
        test ebx, ebx
        jne cmm_LBB3_126
        jmp cmm_LBB3_60
cmm_LBB3_127:
        mov eax, dword[cmm_popup+7196]
        and dword[cmm_popup+7196], 0
        movsxd rsi, eax
        mov rcx, qword[rbp - 104]
        test rcx, rcx
        je cmm_LBB3_129
        mov dword[rcx], eax
cmm_LBB3_129:
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB3_130:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB3_131:
        ret
GetKeyScancode:
        push rbp
        mov rbp, rsp
        call cmm_box_event
        shr rax, 32
        movzx eax, al
        pop rbp
        ret
cmm_menu_select:
        push rbp
        mov rbp, rsp
        mov dword[cmm_popup+7188], edi
        lea rax, [cmm_popup]
        movsxd rcx, edi
        imul rcx, rcx, 24
        mov eax, dword[rcx + rax + 4112]
        mov ecx, dword[cmm_popup+7192]
        cmp eax, ecx
        jge cmm_LBB5_2
        mov dword[cmm_popup+7192], eax
        mov ecx, eax
cmm_LBB5_2:
        lea esi, [rax + 24]
        mov edx, dword[cmm_popup+7180]
        add ecx, edx
        add ecx, -4
        cmp esi, ecx
        jle cmm_LBB5_4
        sub eax, edx
        add eax, 28
        mov dword[cmm_popup+7192], eax
cmm_LBB5_4:
        pop rbp
        ret
cmm_length:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB6_1
        push -1
        pop rax
cmm_LBB6_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB6_3
        jmp cmm_LBB6_4
cmm_LBB6_1:
        xor eax, eax
cmm_LBB6_4:
        pop rbp
        ret
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        mov qword[rbp - 64], rsi
        test rcx, rcx
        je cmm_LBB7_14
        mov rax, qword[rbp - 64]
        cmp dword[frame_h], eax
        jle cmm_LBB7_14
        mov r12d, edi
        mov eax, dword[frame_w]
        cmp eax, edi
        jle cmm_LBB7_14
        push 1
        pop r13
cmm_LBB7_4:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB7_14
        cmp r12d, eax
        jge cmm_LBB7_14
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB7_7:
        cmp rdx, 16
        je cmm_LBB7_15
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rdx + rax]
        xor r14d, r14d
cmm_LBB7_9:
        cmp r14d, 8
        je cmm_LBB7_10
        bt r15d, r14d
        jae cmm_LBB7_13
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call DrawBar
cmm_LBB7_13:
        inc r14d
        jmp cmm_LBB7_9
cmm_LBB7_10:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB7_7
cmm_LBB7_15:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB7_4
cmm_LBB7_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 76,77,69,78,85,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
cmm_popup:
        rb 7200
        align 4
sc:
        rb 40
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
