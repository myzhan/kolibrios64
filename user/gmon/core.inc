; Generated native x86-64 assembly.
run_test:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        mov r14d, edi
        and r14d, 3
        xor r12d, r12d
        lea r13, [memory_pattern]
        push 4
        pop r15
gmon_LBB0_1:
        test bl, 4
        jne gmon_LBB0_3
        cmp r12, 8191
        ja gmon_LBB0_12
gmon_LBB0_3:
        mov eax, dword[worker_state]
        cmp eax, 1
        jne gmon_LBB0_12
        cmp r14d, 3
        jne gmon_LBB0_10
        mov rax, r12
        mov rcx, -6510615555426900571
        xor rax, rcx
        mov rcx, r13
        xor edx, edx
gmon_LBB0_6:
        cmp rdx, 8192
        je gmon_LBB0_7
        mov rsi, rax
        xor rsi, rdx
        mov qword[rcx], rsi
        inc rdx
        add rcx, 8
        jmp gmon_LBB0_6
gmon_LBB0_10:
        mov edi, r14d
        call test_batch
        lea rcx, [gmon_L__const_run_test_expected]
        cmp rax, qword[rcx + 8*r14]
        jne gmon_LBB0_13
gmon_LBB0_11:
        inc r12
        mov qword[verified], r12
        jmp gmon_LBB0_1
gmon_LBB0_7:
        mov rcx, r13
        xor edx, edx
gmon_LBB0_8:
        cmp rdx, 8192
        je gmon_LBB0_11
        mov rsi, qword[rcx]
        mov rdi, rax
        xor rdi, rdx
        inc rdx
        add rcx, 8
        cmp rsi, rdi
        je gmon_LBB0_8
gmon_LBB0_13:
        mov dword[worker_state], r15d
gmon_LBB0_14:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gmon_LBB0_12:
        xor r15d, r15d
        push 1
        pop rax
        push 3
        pop rcx
        lock cmpxchg	dword[worker_state], ecx
        jne gmon_LBB0_13
        jmp gmon_LBB0_14
gmon_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        lea rdx, [gmon_L_str]
        push 35
        pop rsi
        push 13
        pop rcx
        mov rdi, rcx
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        jne gmon_LBB1_168
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 30146870
        mov ecx, 9830700
        xor r8d, r8d
        call native_call
        test rax, rax
        jne gmon_LBB1_168
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne gmon_LBB1_168
        mov dword[interval], 300
        mov rax, 41376465109909349
        mov qword[colors], rax
        mov dword[colors+8], 16756588
        xor r14d, r14d
        push 13
        pop rdi
        push 118
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gmon_LBB1_5
        add rax, 500000
        mov ecx, 1000000
        xor edx, edx
        div rcx
        mov qword[tsc_mhz], rax
gmon_LBB1_5:
        lea rbx, [rbp - 96]
        xor edi, edi
        mov rsi, rbx
        call cpu_id
        mov r15d, dword[rbx]
        lea rax, [gmon_L__const_cpu_info_order]
        lea rdx, [vendor]
        xor esi, esi
gmon_LBB1_6:
        cmp rsi, 12
        je gmon_LBB1_8
        mov ecx, esi
        and ecx, -4
        mov ecx, dword[rcx + rax]
        mov edi, dword[rbp + 4*rcx - 96]
        mov ecx, r14d
        and cl, 24
        shr edi, cl
        mov byte[rsi + rdx], dil
        inc rsi
        add r14d, 8
        jmp gmon_LBB1_6
gmon_LBB1_8:
        push 1
        pop rdi
        lea r14, [rbp - 96]
        mov rsi, r14
        call cpu_id
        mov eax, dword[r14]
        mov ecx, eax
        shr ecx, 8
        and ecx, 15
        mov dword[family], ecx
        mov edx, eax
        shr edx, 4
        and edx, 15
        cmp ecx, 6
        je gmon_LBB1_10
        cmp ecx, 15
        jne gmon_LBB1_11
gmon_LBB1_10:
        mov esi, eax
        shr esi, 12
        and esi, 240
        or edx, esi
gmon_LBB1_11:
        mov dword[model], edx
        cmp ecx, 15
        jne gmon_LBB1_13
        shr eax, 20
        movzx eax, al
        add eax, 15
        mov dword[family], eax
gmon_LBB1_13:
        mov eax, dword[rbp - 84]
        shr eax, 23
        and eax, 1
        mov dword[mmx], eax
        cmp r15d, 22
        jb gmon_LBB1_15
        push 22
        pop rdi
        mov rsi, r14
        call cpu_id
        movzx eax, word[r14]
        mov dword[mhz], eax
gmon_LBB1_15:
        call clock_ticks
        mov rbx, rax
        lea r15, [colors]
        lea r13, [reltable.gmon_main]
        lea r14, [board]
gmon_LBB1_16:
        call clock_ticks
        mov qword[rbp - 104], rax
        cmp rax, rbx
        jb gmon_LBB1_46
        lea rdi, [rbp - 96]
        call runtime_clock
        push 13
        pop rbx
        mov rdi, rbx
        push 114
        pop rsi
        mov rdx, r14
        push 96
        pop rcx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[board_available], ecx
        cmp dword[tab], 4
        push 100
        pop r12
        jne gmon_LBB1_20
        test rax, rax
        je gmon_LBB1_20
        and dword[tab], 0
gmon_LBB1_20:
        mov rax, qword[rbp - 80]
        mov dword[cpu_count], eax
        mov rdx, qword[previous]
        test rdx, rdx
        je gmon_LBB1_27
        mov rcx, qword[rbp - 96]
        sub rcx, rdx
        jbe gmon_LBB1_27
        mov rdx, qword[rbp - 88]
        sub rdx, qword[previous+8]
        jb gmon_LBB1_27
        test rax, rax
        je gmon_LBB1_27
        imul rcx, rax
        mov eax, r12d
        cmp rdx, rcx
        jae gmon_LBB1_26
        imul rax, rdx, 100
        xor edx, edx
        div rcx
gmon_LBB1_26:
        mov dword[cpu_percent], eax
gmon_LBB1_27:
        mov rax, qword[rbp - 80]
        mov qword[previous+16], rax
        movups xmm0, dqword[rbp - 96]
        movups dqword[previous], xmm0
        lea rdi, [free_bytes]
        call memory_info
        mov qword[total_bytes], rax
        test rax, rax
        je gmon_LBB1_30
        mov rcx, rax
        sub rax, qword[free_bytes]
        jb gmon_LBB1_30
        imul rax, rax, 100
        xor edx, edx
        div rcx
        mov dword[ram_percent], eax
gmon_LBB1_30:
        mov rdi, rbx
        push 65
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[temperature], rax
        test rax, rax
        jns gmon_LBB1_32
        mov rdi, rbx
        push 64
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[temperature], rax
gmon_LBB1_32:
        mov dl, byte[cpu_percent]
        mov ecx, dword[position]
        lea rsi, [history]
        mov byte[rcx + rsi], dl
        mov dl, byte[ram_percent]
        mov byte[rcx + rsi + 286], dl
        test rax, rax
        js gmon_LBB1_35
        mov dl, 100
        cmp rax, 100000
        ja gmon_LBB1_36
        xor edx, edx
        mov esi, 1000
        div esi
        mov edx, eax
        jmp gmon_LBB1_36
gmon_LBB1_35:
        mov dl, -1
gmon_LBB1_36:
        lea rax, [history]
        lea rsi, [rcx + rax]
        add rsi, 858
        mov byte[rsi - 286], dl
        mov edi, dword[board_available]
        xor r8d, r8d
gmon_LBB1_37:
        cmp r8, 3
        je gmon_LBB1_43
        mov eax, 255
        test edi, edi
        je gmon_LBB1_42
        mov edx, dword[r14 + 4*r8 + 8]
        test edx, edx
        js gmon_LBB1_42
        mov eax, r12d
        cmp edx, 100000
        ja gmon_LBB1_42
        mov eax, edx
        xor edx, edx
        mov r9d, 1000
        div r9d
gmon_LBB1_42:
        mov byte[rsi], al
        inc r8
        add rsi, 286
        jmp gmon_LBB1_37
gmon_LBB1_43:
        inc ecx
        mov eax, ecx
        xor edx, edx
        mov ecx, 286
        div ecx
        mov dword[position], edx
        mov eax, dword[filled]
        cmp eax, ecx
        jae gmon_LBB1_45
        inc eax
        mov dword[filled], eax
gmon_LBB1_45:
        mov ebx, dword[interval]
        add rbx, qword[rbp - 104]
gmon_LBB1_46:
        mov qword[rbp - 112], rbx
        xor edi, edi
        xor esi, esi
        mov edx, 310
        mov ecx, 460
        mov r8d, 5275856
        call box
        cmp dword[tab], 4
        jne gmon_LBB1_53
        push 10
        pop r12
        xor ebx, ebx
gmon_LBB1_48:
        cmp rbx, 12
        je gmon_LBB1_56
        mov edx, dword[rbx + r15]
        movsxd rcx, dword[rbx + r13]
        add rcx, r13
        push 12
        pop rdi
        mov esi, r12d
        call draw_text
        mov eax, dword[rbx + r14 + 8]
        cmp eax, -2147483648
        jne gmon_LBB1_51
        mov edx, dword[rbx + r15]
        mov edi, 142
        mov esi, r12d
        lea rcx, [gmon_L_str_4]
        call draw_text
        jmp gmon_LBB1_52
gmon_LBB1_51:
        cdq
        mov ecx, 1000
        idiv ecx
        mov edi, 142
        mov esi, r12d
        mov edx, eax
        push 67
        pop rcx
        call sensor_value
gmon_LBB1_52:
        add rbx, 4
        add r12d, 24
        jmp gmon_LBB1_48
gmon_LBB1_53:
        mov edx, dword[colors]
        push 12
        pop r14
        mov edi, r14d
        push 10
        pop rbx
        mov esi, ebx
        lea rcx, [gmon_L_str_5]
        call draw_text
        mov edx, dword[cpu_percent]
        mov r8d, dword[colors]
        mov edi, 142
        mov esi, ebx
        push 37
        pop r12
        mov ecx, r12d
        call value
        mov edx, dword[colors+4]
        mov edi, r14d
        push 34
        pop rbx
        mov esi, ebx
        lea rcx, [gmon_L_str_6]
        call draw_text
        mov edx, dword[ram_percent]
        mov r8d, dword[colors+4]
        mov edi, 142
        mov esi, ebx
        mov ecx, r12d
        call value
        mov edx, dword[colors+8]
        mov edi, r14d
        push 58
        pop rbx
        mov esi, ebx
        lea rcx, [gmon_L_str_7]
        call draw_text
        mov rax, qword[temperature]
        test rax, rax
        js gmon_LBB1_55
        xor edx, edx
        mov ecx, 1000
        div rcx
        mov r8d, dword[colors+8]
        mov edi, 142
        mov esi, ebx
        mov rdx, rax
        push 67
        pop rcx
        call value
        jmp gmon_LBB1_56
gmon_LBB1_55:
        mov edx, dword[colors+8]
        mov edi, 142
        mov esi, ebx
        lea rcx, [gmon_L_str_4]
        call draw_text
gmon_LBB1_56:
        xor ebx, ebx
        push 12
        pop r14
        push 16
        pop r12
gmon_LBB1_57:
        cmp rbx, 12
        je gmon_LBB1_59
        mov r8d, dword[rbx + r15]
        mov edi, 280
        mov esi, r14d
        mov edx, r12d
        push 12
        pop rcx
        call box
        add r14d, 24
        add rbx, 4
        jmp gmon_LBB1_57
gmon_LBB1_59:
        push 12
        pop rdi
        push 88
        pop rsi
        mov edx, 286
        push 102
        pop rcx
        mov r8d, 4223168
        call box
        xor ebx, ebx
gmon_LBB1_60:
        cmp ebx, 101
        jae gmon_LBB1_62
        lea esi, [rbx + 88]
        push 12
        pop rdi
        mov edx, 286
        push 1
        pop rcx
        mov r8d, 6327504
        call box
        add ebx, 10
        jmp gmon_LBB1_60
gmon_LBB1_62:
        xor ecx, ecx
gmon_LBB1_63:
        cmp rcx, 3
        je gmon_LBB1_70
        xor eax, eax
        cmp dword[tab], 4
        sete al
        lea rax, [rax + 2*rax]
        add rax, rcx
        mov qword[rbp - 56], rcx
        mov r12d, dword[r15 + 4*rcx]
        mov esi, 255
        mov r13d, 298
        mov ebx, 286
        mov ecx, dword[filled]
        imul r15, rax, 286
        lea rax, [history]
        add r15, rax
gmon_LBB1_65:
        lea eax, [r13 - 298]
        cmp eax, ecx
        jae gmon_LBB1_69
        mov r8d, dword[position]
        lea eax, [r8 + rbx]
        sub eax, ecx
        xor edx, edx
        mov edi, 286
        div edi
        imul eax, eax, 286
        sub r8d, eax
        mov edi, r13d
        sub edi, ecx
        lea eax, [rdi + r8]
        add eax, -12
        movzx r14d, byte[rax + r15]
        cmp r14d, 255
        je gmon_LBB1_68
        cmp esi, r14d
        mov eax, r14d
        cmovb eax, esi
        mov ecx, r14d
        cmova ecx, esi
        cmp esi, 255
        cmove ecx, r14d
        mov esi, 188
        sub esi, ecx
        neg eax
        add ecx, eax
        inc ecx
        push 1
        pop rdx
        mov r8d, r12d
        call box
        mov ecx, dword[filled]
gmon_LBB1_68:
        inc r13d
        inc ebx
        mov esi, r14d
        jmp gmon_LBB1_65
gmon_LBB1_69:
        mov rcx, qword[rbp - 56]
        inc rcx
        lea r15, [colors]
        jmp gmon_LBB1_63
gmon_LBB1_70:
        mov eax, dword[board_available]
        test eax, eax
        push 57
        pop rcx
        mov ebx, ecx
        push 72
        pop rcx
        cmove ebx, ecx
        lea r14d, [rbx - 2]
        push 12
        pop r12
        lea r15, [reltable.gmon_main.84]
        xor r13d, r13d
gmon_LBB1_71:
        cmp eax, 1
        push 5
        pop rax
        sbb rax, 0
        cmp r13, rax
        jae gmon_LBB1_73
        movsxd rcx, dword[r15]
        lea rax, [reltable.gmon_main.84]
        add rcx, rax
        mov eax, dword[tab]
        xor r8d, r8d
        cmp r13, rax
        sete r8b
        mov edi, r12d
        mov esi, 202
        mov edx, r14d
        call button
        inc r13
        mov eax, dword[board_available]
        add r15, 4
        add r12d, ebx
        jmp gmon_LBB1_71
gmon_LBB1_73:
        mov eax, dword[tab]
        test eax, eax
        je gmon_LBB1_107
        cmp eax, 4
        lea r15, [colors]
        lea r14, [board]
        je gmon_LBB1_81
        cmp eax, 2
        je gmon_LBB1_105
        cmp eax, 3
        je gmon_LBB1_104
        cmp eax, 1
        jne gmon_LBB1_117
        push 12
        pop r14
        lea r12, [reltable.gmon_main.85]
        mov rbx, r12
        xor r15d, r15d
        push 70
        pop r13
gmon_LBB1_79:
        cmp r15, 4
        je gmon_LBB1_106
        movsxd rcx, dword[rbx]
        add rcx, r12
        mov eax, dword[profile]
        xor r8d, r8d
        cmp r15, rax
        sete r8b
        mov edi, r14d
        mov esi, 242
        mov edx, r13d
        call button
        inc r15
        add rbx, 4
        add r14d, 72
        jmp gmon_LBB1_79
gmon_LBB1_81:
        mov eax, dword[board+72]
        mov edx, -2147483648
        xor eax, edx
        mov ecx, dword[board+76]
        xor ecx, edx
        xor ebx, ebx
        or ecx, eax
        setne bl
        mov eax, dword[board+88]
        mov dword[rbp - 64], eax
        mov eax, dword[board+80]
        mov dword[rbp - 60], eax
        mov edi, dword[board]
        call board_name
        push 12
        pop r14
        mov edi, r14d
        mov esi, 236
        mov edx, 16777215
        mov rcx, rax
        call draw_text
        mov edi, r14d
        mov esi, 256
        mov edx, 16777215
        lea rcx, [gmon_L_str_79]
        call draw_text
        mov edi, 166
        mov esi, 256
        mov edx, 16777215
        lea rcx, [gmon_L_str_80]
        call draw_text
        lea rax, [2*rbx + 3]
        mov qword[rbp - 56], rax
        mov r13d, 276
        lea r12, [board+60]
        xor r14d, r14d
gmon_LBB1_82:
        cmp qword[rbp - 56], r14
        je gmon_LBB1_93
        lea rdx, [r14 + 1]
        cmp r14, 2
        mov rbx, rdx
        ja gmon_LBB1_92
        push 12
        pop rdi
        mov esi, r13d
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov esi, dword[r12 - 52]
        push 52
        pop rdi
        cmp esi, -2147483648
        jne gmon_LBB1_87
        mov esi, r13d
        mov edx, 16777215
        lea rcx, [gmon_L_str_4]
        jmp gmon_LBB1_86
gmon_LBB1_87:
        test esi, esi
        jns gmon_LBB1_89
        mov dword[rbp - 44], esi
        mov esi, r13d
        mov edx, 16777215
        lea rcx, [gmon_L_str_30]
        call draw_text
        mov esi, dword[rbp - 44]
        neg esi
        push 60
        pop rdi
gmon_LBB1_89:
        mov eax, esi
        xor edx, edx
        mov ecx, 1000
        div ecx
        test edx, edx
        je gmon_LBB1_91
        mov dword[rbp - 68], edi
        mov dword[rbp - 44], esi
        mov esi, r13d
        mov rdx, rax
        xor ecx, ecx
        mov r8d, 16777215
        call value
        xor eax, eax
        mov ecx, dword[rbp - 44]
        cmp ecx, 10000
        setae al
        cmp ecx, 100000
        lea edi, [8*rax + 8]
        push 24
        pop rax
        cmovae edi, eax
        add edi, dword[rbp - 68]
        mov esi, r13d
        mov edx, 16777215
        lea rcx, [gmon_L_str_83]
gmon_LBB1_86:
        call draw_text
gmon_LBB1_92:
        mov edi, 166
        mov esi, r13d
        mov rdx, rbx
        xor ecx, ecx
        mov r8d, 16777215
        call value
        lea rax, [r12 - 40]
        cmp r14, 3
        cmovae rax, r12
        mov edx, dword[rax]
        mov edi, 206
        mov esi, r13d
        xor ecx, ecx
        call sensor_value
        mov r14, rbx
        add r12, 4
        add r13d, 16
        jmp gmon_LBB1_82
gmon_LBB1_91:
        mov esi, r13d
        mov rdx, rax
        push 67
        pop rcx
        mov r8d, 16777215
        call value
        jmp gmon_LBB1_92
gmon_LBB1_93:
        xor r14d, r14d
        mov eax, -2147483648
        cmp dword[rbp - 60], eax
        setne r14b
        add r14d, 9
        cmp dword[rbp - 64], eax
        push 11
        pop rax
        cmovne r14d, eax
        push 12
        pop rdi
        mov esi, 360
        mov edx, 16777215
        lea rcx, [gmon_L_str_81]
        call draw_text
        mov qword[rbp - 56], r14
        cmp r14d, 10
        push 3
        pop rax
        sbb eax, -1
        mov dword[rbp - 44], eax
        lea rcx, [draw_board.uguru_volts]
        xor r12d, r12d
gmon_LBB1_94:
        cmp qword[rbp - 56], r12
        lea r14, [board]
        je gmon_LBB1_117
        mov eax, r12d
        xor edx, edx
        div dword[rbp - 44]
        mov r13d, edx
        mov edx, dword[board]
        mov rbx, rcx
        cmp edx, 65536
        je gmon_LBB1_99
        cmp r12, 8
        jne gmon_LBB1_98
        and edx, 65280
        lea rcx, [gmon_L_str_82]
        cmp edx, 34560
        je gmon_LBB1_100
gmon_LBB1_98:
        lea rcx, [draw_board.volts]
        lea rcx, [rcx + 8*r12]
gmon_LBB1_99:
        mov rcx, qword[rcx]
gmon_LBB1_100:
        imul r14d, eax, 96
        lea edi, [r14 + 12]
        shl r13d, 4
        add r13d, 382
        mov esi, r13d
        mov edx, 16777215
        call draw_text
        cmp r12, 8
        ja gmon_LBB1_102
        lea rax, [board]
        mov edx, dword[rax + 4*r12 + 32]
        jmp gmon_LBB1_103
gmon_LBB1_102:
        xor eax, eax
        cmp r12, 9
        setne al
        lea rcx, [board]
        mov edx, dword[rcx + 8*rax + 80]
gmon_LBB1_103:
        add r14d, 52
        mov edi, r14d
        mov esi, r13d
        xor ecx, ecx
        call sensor_value
        inc r12
        mov rcx, rbx
        add rcx, 8
        jmp gmon_LBB1_94
gmon_LBB1_104:
        push 12
        pop rbx
        mov edi, ebx
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str]
        call draw_text
        mov edi, ebx
        mov esi, 264
        mov edx, 16777215
        lea rcx, [gmon_L_str_32]
        call draw_text
        mov edi, ebx
        mov esi, 286
        mov edx, 16777215
        lea rcx, [gmon_L_str_33]
        jmp gmon_LBB1_116
gmon_LBB1_105:
        push 12
        pop rbx
        mov edi, ebx
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str_29]
        call draw_text
        mov edx, dword[interval]
        mov edi, ebx
        mov esi, 275
        xor ecx, ecx
        mov r8d, 16777215
        call value
        push 104
        pop rdi
        mov esi, 270
        push 34
        pop rbx
        mov edx, ebx
        lea rcx, [gmon_L_str_30]
        xor r8d, r8d
        call button
        mov edi, 146
        mov esi, 270
        mov edx, ebx
        lea rcx, [gmon_L_str_31]
        xor r8d, r8d
        call button
        jmp gmon_LBB1_117
gmon_LBB1_106:
        mov ebx, dword[worker_state]
        xor r8d, r8d
        cmp ebx, 1
        sete r8b
        lea rcx, [gmon_L_str_19]
        lea rax, [gmon_L_str_18]
        cmove rcx, rax
        push 12
        pop r14
        mov edi, r14d
        mov esi, 280
        push 102
        pop rdx
        call button
        lea rax, [reltable.gmon_main.86]
        movsxd rcx, dword[rax + 4*rbx]
        add rcx, rax
        push 126
        pop rbx
        mov edi, ebx
        mov esi, 284
        mov edx, 16777215
        call draw_text
        mov r8d, dword[continuous]
        mov edi, r14d
        mov esi, 320
        mov edx, 134
        lea rcx, [gmon_L_str_25]
        call button
        mov edi, r14d
        mov esi, 360
        mov edx, 16777215
        lea rcx, [gmon_L_str_26]
        call draw_text
        mov rdx, qword[verified]
        mov edi, ebx
        mov esi, 360
        xor ecx, ecx
        mov r8d, 16777215
        call value
        cmp dword[continuous], 0
        lea rcx, [gmon_L_str_27]
        lea rax, [gmon_L_str_28]
        cmove rcx, rax
        mov edi, r14d
        mov esi, 396
        mov edx, 16777215
        call draw_text
        lea r15, [colors]
        lea r14, [board]
        jmp gmon_LBB1_117
gmon_LBB1_107:
        push 12
        pop rbx
        mov edi, ebx
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str_8]
        call draw_text
        mov edi, 150
        mov esi, 242
        mov edx, 16777215
        lea rcx, [vendor]
        call draw_text
        mov edi, ebx
        mov esi, 264
        mov edx, 16777215
        lea rcx, [gmon_L_str_9]
        call draw_text
        mov edx, dword[family]
        mov edi, 150
        mov esi, 264
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edx, dword[model]
        mov edi, 196
        mov esi, 264
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edi, ebx
        mov esi, 286
        mov edx, 16777215
        lea rcx, [gmon_L_str_10]
        call draw_text
        mov edx, dword[cpu_count]
        mov edi, 150
        mov esi, 286
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edi, ebx
        mov esi, 308
        mov edx, 16777215
        lea rcx, [gmon_L_str_11]
        call draw_text
        mov edx, dword[mhz]
        test rdx, rdx
        lea r15, [colors]
        lea r14, [board]
        mov edi, 150
        mov esi, 308
        je gmon_LBB1_109
        xor ecx, ecx
        mov r8d, 16777215
        call value
        lea r12, [gmon_L_str_4]
        jmp gmon_LBB1_110
gmon_LBB1_109:
        mov edx, 16777215
        lea r12, [gmon_L_str_4]
        mov rcx, r12
        call draw_text
gmon_LBB1_110:
        mov edi, ebx
        mov esi, 330
        mov edx, 16777215
        lea rcx, [gmon_L_str_12]
        call draw_text
        cmp dword[mmx], 0
        lea rcx, [gmon_L_str_13]
        cmove rcx, r12
        mov edi, 150
        mov esi, 330
        mov edx, 16777215
        call draw_text
        mov edi, ebx
        mov esi, 352
        mov edx, 16777215
        lea rcx, [gmon_L_str_14]
        call draw_text
        mov rdx, qword[free_bytes]
        shr rdx, 10
        mov edi, 150
        mov esi, 352
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edi, ebx
        mov esi, 374
        mov edx, 16777215
        lea rcx, [gmon_L_str_15]
        call draw_text
        mov rdx, qword[total_bytes]
        shr rdx, 10
        mov edi, 150
        mov esi, 374
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edi, ebx
        mov esi, 396
        mov edx, 16777215
        lea rcx, [gmon_L_str_16]
        call draw_text
        mov rdx, qword[tsc_mhz]
        mov edi, 150
        mov esi, 396
        test rdx, rdx
        je gmon_LBB1_112
        xor ecx, ecx
        mov r8d, 16777215
        call value
        jmp gmon_LBB1_113
gmon_LBB1_112:
        mov edx, 16777215
        mov rcx, r12
        call draw_text
gmon_LBB1_113:
        push 12
        pop rdi
        mov esi, 418
        mov edx, 16777215
        lea rcx, [gmon_L_str_17]
        call draw_text
        cmp dword[board_available], 0
        je gmon_LBB1_115
        mov edi, dword[board]
        call board_name
        mov r12, rax
gmon_LBB1_115:
        mov edi, 150
        mov esi, 418
        mov edx, 16777215
        mov rcx, r12
gmon_LBB1_116:
        call draw_text
gmon_LBB1_117:
        mov edi, 310
        mov esi, 460
        call present
        mov rbx, qword[rbp - 112]
        mov eax, ebx
        mov rcx, qword[rbp - 104]
        sub eax, ecx
        cmp rbx, rcx
        push 1
        pop rcx
        cmovbe eax, ecx
        cmp eax, 10
        push 10
        pop rcx
        mov edx, ecx
        cmovb edx, eax
        cmp dword[tab], 1
        cmovne edx, eax
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        lea r13, [reltable.gmon_main]
        jne gmon_LBB1_167
        test r12b, 1
        je gmon_LBB1_129
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je gmon_LBB1_167
        cmp eax, 15104
        jb gmon_LBB1_123
        mov eax, dword[board_available]
        add eax, 62
        cmp ecx, eax
        ja gmon_LBB1_123
        lea eax, [rcx - 59]
        mov dword[tab], eax
gmon_LBB1_123:
        mov eax, dword[tab]
        cmp ecx, 28
        jne gmon_LBB1_126
        cmp eax, 1
        jne gmon_LBB1_126
        mov edi, dword[worker_state]
        call toggle_test
        jmp gmon_LBB1_129
gmon_LBB1_126:
        cmp ecx, 46
        jne gmon_LBB1_129
        cmp eax, 1
        jne gmon_LBB1_129
        call toggle_mode
gmon_LBB1_129:
        test r12b, 2
        je gmon_LBB1_16
        mov r14d, dword[interval]
        call click_event
        mov r13d, eax
        movzx r12d, r13w
        lea eax, [r12 - 298]
        cmp eax, -287
        ja gmon_LBB1_135
        mov eax, dword[interval]
gmon_LBB1_132:
        lea r13, [reltable.gmon_main]
gmon_LBB1_133:
        cmp eax, r14d
        lea r14, [board]
        je gmon_LBB1_16
        call clock_ticks
        mov ebx, dword[interval]
        add rbx, rax
        jmp gmon_LBB1_16
gmon_LBB1_135:
        shr r13d, 16
        cmp r12d, 280
        jb gmon_LBB1_142
        lea eax, [r13 - 12]
        cmp eax, 59
        ja gmon_LBB1_142
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, ah
        cmp cl, 11
        ja gmon_LBB1_145
        movzx eax, al
        mov edx, dword[r15 + 4*rax]
        lea rsi, [palette]
        xor ecx, ecx
gmon_LBB1_139:
        cmp rcx, -6
        je gmon_LBB1_142
        dec rcx
        lea rdi, [rsi + 4]
        cmp dword[rsi], edx
        mov rsi, rdi
        jne gmon_LBB1_139
        mov rdx, rcx
        neg rdx
        cmp rcx, -6
        mov ecx, 0
        cmovne rcx, rdx
        lea rdx, [palette]
        mov ecx, dword[rdx + 4*rcx]
        mov dword[r15 + 4*rax], ecx
gmon_LBB1_142:
        lea eax, [r13 - 202]
        cmp eax, 23
        ja gmon_LBB1_145
        mov ecx, dword[board_available]
        cmp r12d, 297
        jb gmon_LBB1_153
        test ecx, ecx
        je gmon_LBB1_153
gmon_LBB1_145:
        mov eax, dword[tab]
gmon_LBB1_146:
        cmp eax, 1
        jne gmon_LBB1_162
        lea eax, [r13 - 242]
        cmp eax, 23
        ja gmon_LBB1_156
        lea eax, [r12 - 12]
        xor edx, edx
        push 72
        pop rcx
        div ecx
        cmp edx, 69
        ja gmon_LBB1_156
        mov ecx, dword[worker_state]
        cmp ecx, 2
        je gmon_LBB1_156
        cmp ecx, 1
        jne gmon_LBB1_154
        cmp eax, dword[profile]
        jne gmon_LBB1_156
        push 1
        pop rax
        push 2
        pop rcx
        lock cmpxchg	dword[worker_state], ecx
        jmp gmon_LBB1_156
gmon_LBB1_153:
        lea eax, [r12 - 12]
        test ecx, ecx
        push 57
        pop rcx
        push 72
        pop rdx
        cmove ecx, edx
        xor edx, edx
        div ecx
        mov dword[tab], eax
        jmp gmon_LBB1_146
gmon_LBB1_154:
        mov dword[profile], eax
        mov qword[verified], 0
        mov dword[worker_state], 0
        cmp dword[continuous], 0
        je gmon_LBB1_156
        xor edi, edi
        call toggle_test
gmon_LBB1_156:
        cmp r12d, 145
        ja gmon_LBB1_159
        lea eax, [r13 - 320]
        cmp eax, 23
        ja gmon_LBB1_159
        call toggle_mode
gmon_LBB1_159:
        cmp r12d, 113
        ja gmon_LBB1_162
        lea eax, [r13 - 280]
        cmp eax, 23
        ja gmon_LBB1_162
        mov edi, dword[worker_state]
        call toggle_test
gmon_LBB1_162:
        add r13d, -270
        mov eax, dword[interval]
        cmp r13d, 23
        ja gmon_LBB1_132
        cmp dword[tab], 2
        lea r13, [reltable.gmon_main]
        jne gmon_LBB1_133
        lea ecx, [r12 - 104]
        cmp ecx, 34
        setb sil
        cmp eax, 11
        setae dil
        lea ecx, [rax - 10]
        test sil, dil
        cmove ecx, eax
        add r12d, -146
        cmp r12d, 34
        setb r8b
        cmp ecx, 3000
        setb dl
        and dl, r8b
        test sil, dil
        jne gmon_LBB1_166
        test dl, dl
        je gmon_LBB1_133
gmon_LBB1_166:
        lea eax, [rcx + 10]
        test dl, dl
        cmove eax, ecx
        mov dword[interval], eax
        jmp gmon_LBB1_133
gmon_LBB1_167:
        push 1
        pop rax
        push 2
        pop rcx
        lock cmpxchg	dword[worker_state], ecx
        xor ebx, ebx
gmon_LBB1_168:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
toggle_test:
        cmp edi, 2
        je gmon_LBB2_5
        cmp edi, 1
        jne gmon_LBB2_3
        push 1
        pop rax
        push 2
        pop rcx
        lock cmpxchg	dword[worker_state], ecx
        ret
gmon_LBB2_3:
        push rbp
        mov rbp, rsp
        mov qword[verified], 0
        mov dword[worker_state], 1
        mov ecx, dword[continuous]
        shl ecx, 2
        or ecx, dword[profile]
        lea rdx, [worker_entry]
        push 10
        pop rdi
        push 2
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        pop rbp
        js gmon_LBB2_4
gmon_LBB2_5:
        ret
gmon_LBB2_4:
        mov dword[worker_state], 4
        ret
toggle_mode:
        push rbp
        mov rbp, rsp
        mov eax, dword[worker_state]
        add eax, -3
        cmp eax, -3
        ja gmon_LBB3_2
        xor byte[continuous], 1
        mov qword[verified], 0
        mov dword[worker_state], 0
gmon_LBB3_2:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 310
        lea r9, [pixels]
gmon_LBB4_1:
        mov r10, rax
        cmp esi, ecx
        jb gmon_LBB4_2
        jmp gmon_LBB4_5
gmon_LBB4_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
gmon_LBB4_2:
        cmp r10, rdx
        jb gmon_LBB4_4
        inc esi
        add rdi, 310
        jmp gmon_LBB4_1
gmon_LBB4_5:
        pop rbp
        ret
sensor_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14d, edi
        cmp edx, -2147483648
        jne gmon_LBB5_1
        lea rcx, [gmon_L_str_4]
        mov edi, r14d
        mov esi, ebx
        mov edx, 16777215
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
gmon_LBB5_1:
        mov r15d, ecx
        mov r12d, edx
        test edx, edx
        js gmon_LBB5_2
        mov edx, r12d
        movsx ecx, r15b
        mov edi, r14d
        mov esi, ebx
        jmp gmon_LBB5_4
gmon_LBB5_2:
        lea rcx, [gmon_L_str_30]
        mov edi, r14d
        mov esi, ebx
        mov edx, 16777215
        call draw_text
        add r14d, 8
        neg r12d
        movsx ecx, r15b
        mov edi, r14d
        mov esi, ebx
        mov rdx, r12
gmon_LBB5_4:
        mov r8d, 16777215
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp value
value:
        mov r9, rdx
        mov byte[number+23], 0
        test cl, cl
        je gmon_LBB6_2
        mov byte[number+22], cl
        push 22
        jmp gmon_LBB6_3
gmon_LBB6_2:
        push 23
gmon_LBB6_3:
        pop r10
        push rbp
        mov rbp, rsp
        push rbx
        dec r10d
        push 10
        pop r11
        lea rcx, [number]
gmon_LBB6_5:
        mov rax, r9
        xor edx, edx
        div r11
        or dl, 48
        mov ebx, r10d
        mov byte[rbx + rcx], dl
        dec r10d
        cmp r9, 9
        mov r9, rax
        ja gmon_LBB6_5
        add rcx, rbx
        mov edx, r8d
        pop rbx
        pop rbp
        jmp draw_text
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r14d, esi
        mov r15d, edi
        test r8d, r8d
        mov eax, 4223168
        mov r8d, 2643102
        cmove r8d, eax
        push 24
        pop rcx
        call box
        add r15d, 6
        add r14d, 4
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
board_name:
        push rbp
        mov rbp, rsp
        cmp edi, 20992
        je gmon_LBB8_18
        cmp edi, 24576
        je gmon_LBB8_19
        cmp edi, 28672
        je gmon_LBB8_20
        cmp edi, 33280
        je gmon_LBB8_21
        cmp edi, 33306
        je gmon_LBB8_22
        cmp edi, 34048
        je gmon_LBB8_23
        cmp edi, 65536
        je gmon_LBB8_7
        cmp edi, 34578
        je gmon_LBB8_16
        cmp edi, 34582
        je gmon_LBB8_17
        cmp edi, 34896
        je gmon_LBB8_24
        cmp edi, 34912
        je gmon_LBB8_25
        cmp edi, 40992
        je gmon_LBB8_26
        cmp edi, 45168
        je gmon_LBB8_27
        cmp edi, 34565
        jne gmon_LBB8_28
        lea rax, [gmon_L_str_40]
        jmp gmon_LBB8_29
gmon_LBB8_7:
        lea rax, [gmon_L_str_39]
        jmp gmon_LBB8_29
gmon_LBB8_19:
        lea rax, [gmon_L_str_44]
        jmp gmon_LBB8_29
gmon_LBB8_16:
        lea rax, [gmon_L_str_41]
        jmp gmon_LBB8_29
gmon_LBB8_23:
        lea rax, [gmon_L_str_48]
        jmp gmon_LBB8_29
gmon_LBB8_26:
        lea rax, [gmon_L_str_51]
        jmp gmon_LBB8_29
gmon_LBB8_25:
        lea rax, [gmon_L_str_50]
        jmp gmon_LBB8_29
gmon_LBB8_22:
        lea rax, [gmon_L_str_47]
        jmp gmon_LBB8_29
gmon_LBB8_18:
        lea rax, [gmon_L_str_43]
        jmp gmon_LBB8_29
gmon_LBB8_24:
        lea rax, [gmon_L_str_49]
        jmp gmon_LBB8_29
gmon_LBB8_27:
        lea rax, [gmon_L_str_52]
        jmp gmon_LBB8_29
gmon_LBB8_17:
        lea rax, [gmon_L_str_42]
        jmp gmon_LBB8_29
gmon_LBB8_21:
        lea rax, [gmon_L_str_46]
        jmp gmon_LBB8_29
gmon_LBB8_20:
        lea rax, [gmon_L_str_45]
        jmp gmon_LBB8_29
gmon_LBB8_28:
        lea rax, [gmon_L_str_53]
gmon_LBB8_29:
        pop rbp
        ret
        align 16
gmon_L__const_run_test_expected:
        dq 8843348789571330048
        dq 4096
        dq 8192
gmon_L_str:
        db 71,104,111,115,116,32,77,111,110,105,116,111,114,0
        align 4
gmon_L__const_cpu_info_order:
        dd 1
        dd 3
        dd 2
        align 4
reltable.gmon_main:
        dd gmon_L_str_1-reltable.gmon_main
        dd gmon_L_str_2-reltable.gmon_main
        dd gmon_L_str_3-reltable.gmon_main
gmon_L_str_1:
        db 84,101,109,112,101,114,97,116,117,114,101,32,49,0
gmon_L_str_2:
        db 84,101,109,112,101,114,97,116,117,114,101,32,50,0
gmon_L_str_3:
        db 84,101,109,112,101,114,97,116,117,114,101,32,51,0
gmon_L_str_4:
        db 78,47,65,0
gmon_L_str_5:
        db 67,80,85,32,108,111,97,100,0
gmon_L_str_6:
        db 77,101,109,111,114,121,32,117,115,101,100,0
gmon_L_str_7:
        db 67,80,85,32,116,101,109,112,101,114,97,116,117,114,101,0
        align 4
reltable.gmon_main.84:
        dd gmon_L_str_34-reltable.gmon_main.84
        dd gmon_L_str_35-reltable.gmon_main.84
        dd gmon_L_str_36-reltable.gmon_main.84
        dd gmon_L_str_37-reltable.gmon_main.84
        dd gmon_L_str_38-reltable.gmon_main.84
gmon_L_str_8:
        db 67,80,85,32,118,101,110,100,111,114,0
gmon_L_str_9:
        db 70,97,109,105,108,121,32,47,32,109,111,100,101,108,0
gmon_L_str_10:
        db 79,110,108,105,110,101,32,67,80,85,115,0
gmon_L_str_11:
        db 66,97,115,101,32,77,72,122,0
gmon_L_str_12:
        db 77,77,88,0
gmon_L_str_13:
        db 89,101,115,0
gmon_L_str_14:
        db 70,114,101,101,32,109,101,109,111,114,121,32,75,105,66,0
gmon_L_str_15:
        db 84,111,116,97,108,32,109,101,109,111,114,121,32,75,105,66,0
gmon_L_str_16:
        db 84,83,67,32,77,72,122,0
gmon_L_str_17:
        db 77,111,110,105,116,111,114,32,99,104,105,112,0
        align 4
reltable.gmon_main.85:
        dd gmon_L_str_54-reltable.gmon_main.85
        dd gmon_L_str_55-reltable.gmon_main.85
        dd gmon_L_str_56-reltable.gmon_main.85
        dd gmon_L_str_57-reltable.gmon_main.85
gmon_L_str_18:
        db 83,116,111,112,0
gmon_L_str_19:
        db 83,116,97,114,116,0
        align 4
reltable.gmon_main.86:
        dd gmon_L_str_20-reltable.gmon_main.86
        dd gmon_L_str_21-reltable.gmon_main.86
        dd gmon_L_str_22-reltable.gmon_main.86
        dd gmon_L_str_23-reltable.gmon_main.86
        dd gmon_L_str_24-reltable.gmon_main.86
gmon_L_str_20:
        db 82,101,97,100,121,0
gmon_L_str_21:
        db 82,117,110,110,105,110,103,0
gmon_L_str_22:
        db 83,116,111,112,112,105,110,103,0
gmon_L_str_23:
        db 80,97,115,115,101,100,0
gmon_L_str_24:
        db 70,97,105,108,101,100,0
gmon_L_str_25:
        db 67,111,110,116,105,110,117,111,117,115,32,40,67,41,0
gmon_L_str_26:
        db 66,97,116,99,104,101,115,0
gmon_L_str_27:
        db 67,108,105,99,107,32,97,32,116,101,115,116,32,116,111,32,115,116,97,114,116,32,111,114,32,115,116,111,112,46,0
gmon_L_str_28:
        db 83,105,110,103,108,101,32,114,117,110,58,32,56,49,57,50,32,99,104,101,99,107,101,100,32,98,97,116,99,104,101,115,46,0
gmon_L_str_29:
        db 85,112,100,97,116,101,32,105,110,116,101,114,118,97,108,32,40,49,48,32,109,115,41,0
gmon_L_str_30:
        db 45,0
gmon_L_str_31:
        db 43,0
gmon_L_str_32:
        db 79,114,105,103,105,110,97,108,32,98,121,32,73,108,105,97,32,77,105,104,97,105,108,111,118,0
gmon_L_str_33:
        db 78,97,116,105,118,101,32,120,56,54,45,54,52,32,112,111,114,116,0
gmon_L_str_34:
        db 73,110,102,111,0
gmon_L_str_35:
        db 84,101,115,116,115,0
gmon_L_str_36:
        db 67,111,110,102,105,103,0
gmon_L_str_37:
        db 65,98,111,117,116,0
gmon_L_str_38:
        db 66,111,97,114,100,0
gmon_L_str_39:
        db 65,98,105,116,32,117,71,117,114,117,0
gmon_L_str_40:
        db 73,84,56,55,48,53,70,32,47,32,83,105,83,57,53,48,0
gmon_L_str_41:
        db 73,84,56,55,49,50,70,0
gmon_L_str_42:
        db 73,84,56,55,49,54,70,0
gmon_L_str_43:
        db 87,56,51,54,50,55,72,70,0
gmon_L_str_44:
        db 87,56,51,54,57,55,72,70,0
gmon_L_str_45:
        db 87,56,51,54,51,55,72,70,0
gmon_L_str_46:
        db 87,56,51,54,50,55,84,72,70,0
gmon_L_str_47:
        db 87,56,51,54,50,55,84,72,70,45,65,0
gmon_L_str_48:
        db 87,56,51,54,56,55,84,72,70,0
gmon_L_str_49:
        db 87,56,51,54,50,55,69,72,70,0
gmon_L_str_50:
        db 87,56,51,54,50,55,69,72,71,0
gmon_L_str_51:
        db 87,56,51,54,50,55,68,72,71,0
gmon_L_str_52:
        db 87,56,51,54,50,55,68,72,71,45,80,0
gmon_L_str_53:
        db 66,111,97,114,100,32,109,111,110,105,116,111,114,0
gmon_L_str_54:
        db 73,110,116,101,103,101,114,0
gmon_L_str_55:
        db 120,56,55,0
gmon_L_str_56:
        db 83,83,69,50,0
gmon_L_str_57:
        db 77,101,109,111,114,121,0
        align 16
draw_board.volts:
        dq gmon_L_str_58
        dq gmon_L_str_59
        dq gmon_L_str_60
        dq gmon_L_str_61
        dq gmon_L_str_62
        dq gmon_L_str_63
        dq gmon_L_str_64
        dq gmon_L_str_65
        dq gmon_L_str_66
        dq gmon_L_str_67
gmon_L_str_58:
        db 73,78,48,0
gmon_L_str_59:
        db 73,78,49,0
gmon_L_str_60:
        db 73,78,50,0
gmon_L_str_61:
        db 73,78,51,0
gmon_L_str_62:
        db 73,78,52,0
gmon_L_str_63:
        db 73,78,53,0
gmon_L_str_64:
        db 73,78,54,0
gmon_L_str_65:
        db 73,78,55,0
gmon_L_str_66:
        db 73,78,56,0
gmon_L_str_67:
        db 73,78,57,0
        align 16
draw_board.uguru_volts:
        dq gmon_L_str_68
        dq gmon_L_str_69
        dq gmon_L_str_70
        dq gmon_L_str_71
        dq gmon_L_str_72
        dq gmon_L_str_73
        dq gmon_L_str_74
        dq gmon_L_str_75
        dq gmon_L_str_76
        dq gmon_L_str_77
        dq gmon_L_str_78
gmon_L_str_68:
        db 86,99,111,114,0
gmon_L_str_69:
        db 68,68,82,0
gmon_L_str_70:
        db 86,84,84,0
gmon_L_str_71:
        db 78,66,0
gmon_L_str_72:
        db 83,66,0
gmon_L_str_73:
        db 72,84,0
gmon_L_str_74:
        db 65,71,80,0
gmon_L_str_75:
        db 43,53,86,0
gmon_L_str_76:
        db 51,46,51,86,0
gmon_L_str_77:
        db 53,86,83,66,0
gmon_L_str_78:
        db 51,86,68,0
gmon_L_str_79:
        db 84,101,109,112,101,114,97,116,117,114,101,0
gmon_L_str_80:
        db 70,97,110,32,82,80,77,0
gmon_L_str_81:
        db 65,68,67,32,105,110,112,117,116,115,32,40,109,86,41,0
gmon_L_str_82:
        db 86,66,65,84,0
gmon_L_str_83:
        db 46,53,67,0
        align 16
palette:
        dd 15728485
        dd 9633709
        dd 16756588
        dd 16740464
        dd 15116031
        dd 16777215
virtual at gmon_bss
        align 16
memory_pattern:
        rb 65536
        align 8
verified:
        rb 8
        align 4
worker_state:
        rb 4
        align 4
interval:
        rb 4
        align 4
colors:
        rb 12
        align 4
tab:
        rb 4
        align 4
board_available:
        rb 4
        align 8
tsc_mhz:
        rb 8
        align 1
vendor:
        rb 13
        align 4
family:
        rb 4
        align 4
model:
        rb 4
        align 4
mmx:
        rb 4
        align 4
mhz:
        rb 4
        align 4
board:
        rb 96
        align 4
cpu_count:
        rb 4
        align 8
previous:
        rb 24
        align 4
cpu_percent:
        rb 4
        align 8
free_bytes:
        rb 8
        align 8
total_bytes:
        rb 8
        align 4
ram_percent:
        rb 4
        align 8
temperature:
        rb 8
        align 16
history:
        rb 1716
        align 4
position:
        rb 4
        align 4
filled:
        rb 4
        align 4
profile:
        rb 4
        align 4
continuous:
        rb 4
        align 16
number:
        rb 24
end virtual
