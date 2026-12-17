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
        mov r15d, edi
        xor r12d, r12d
        lea r13, [memory_pattern]
        push 4
        pop r14
gmon_LBB0_1:
        cmp r12, 8192
        je gmon_LBB0_11
        mov eax, dword[worker_state]
        cmp eax, 1
        jne gmon_LBB0_11
        cmp ebx, 3
        jne gmon_LBB0_9
        mov rax, r12
        mov rcx, -6510615555426900571
        xor rax, rcx
        mov rcx, r13
        xor edx, edx
gmon_LBB0_5:
        cmp rdx, 8192
        je gmon_LBB0_6
        mov rsi, rax
        xor rsi, rdx
        mov qword[rcx], rsi
        inc rdx
        add rcx, 8
        jmp gmon_LBB0_5
gmon_LBB0_9:
        mov edi, ebx
        call test_batch
        lea rcx, [gmon_L__const_run_test_expected]
        cmp rax, qword[rcx + 8*r15]
        jne gmon_LBB0_12
gmon_LBB0_10:
        inc r12
        jmp gmon_LBB0_1
gmon_LBB0_6:
        mov rcx, r13
        xor edx, edx
gmon_LBB0_7:
        cmp rdx, 8192
        je gmon_LBB0_10
        mov rsi, qword[rcx]
        mov rdi, rax
        xor rdi, rdx
        inc rdx
        add rcx, 8
        cmp rsi, rdi
        je gmon_LBB0_7
gmon_LBB0_12:
        mov dword[worker_state], r14d
gmon_LBB0_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gmon_LBB0_11:
        xor r14d, r14d
        push 1
        pop rax
        push 3
        pop rcx
        lock cmpxchg	dword[worker_state], ecx
        jne gmon_LBB0_12
        jmp gmon_LBB0_13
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
        pop r12
        test rax, rax
        jne gmon_LBB1_154
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 30146870
        mov ecx, 9830700
        xor r8d, r8d
        call native_call
        test rax, rax
        jne gmon_LBB1_154
        xor r14d, r14d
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
        je gmon_LBB1_3
gmon_LBB1_154:
        mov eax, r12d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gmon_LBB1_3:
        mov dword[interval], 300
        mov rax, 41376465109909349
        mov qword[colors], rax
        mov dword[colors+8], 16756588
        lea rbx, [rbp - 96]
        xor edi, edi
        mov rsi, rbx
        call cpu_id
        mov ebx, dword[rbx]
        lea rax, [gmon_L__const_cpu_info_order]
        lea rdx, [vendor]
        xor esi, esi
gmon_LBB1_4:
        cmp rsi, 12
        je gmon_LBB1_5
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
        jmp gmon_LBB1_4
gmon_LBB1_5:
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
        je gmon_LBB1_7
        cmp ecx, 15
        jne gmon_LBB1_8
gmon_LBB1_7:
        mov esi, eax
        shr esi, 12
        and esi, 240
        or edx, esi
gmon_LBB1_8:
        mov dword[model], edx
        cmp ecx, 15
        jne gmon_LBB1_10
        shr eax, 20
        movzx eax, al
        add eax, 15
        mov dword[family], eax
gmon_LBB1_10:
        mov eax, dword[rbp - 84]
        shr eax, 23
        and eax, 1
        mov dword[mmx], eax
        cmp ebx, 22
        jb gmon_LBB1_12
        push 22
        pop rdi
        mov rsi, r14
        call cpu_id
        movzx eax, word[r14]
        mov dword[mhz], eax
gmon_LBB1_12:
        call clock_ticks
        mov qword[rbp - 64], rax
        push 12
        pop r15
gmon_LBB1_13:
        call clock_ticks
        mov qword[rbp - 104], rax
        cmp rax, qword[rbp - 64]
        lea r12, [gmon_L_str_4]
        jb gmon_LBB1_34
        lea rdi, [rbp - 96]
        call runtime_clock
        push 13
        pop rbx
        mov rdi, rbx
        push 114
        pop rsi
        lea rdx, [board]
        push 96
        pop rcx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[board_available], ecx
        cmp dword[tab], 4
        setne al
        or cl, al
        jne gmon_LBB1_16
        and dword[tab], 0
gmon_LBB1_16:
        mov rax, qword[rbp - 80]
        mov dword[cpu_count], eax
        mov rdx, qword[previous]
        test rdx, rdx
        je gmon_LBB1_22
        mov rcx, qword[rbp - 96]
        sub rcx, rdx
        jbe gmon_LBB1_22
        mov rdx, qword[rbp - 88]
        sub rdx, qword[previous+8]
        setae sil
        test rax, rax
        setne dil
        and dil, sil
        cmp dil, 1
        jne gmon_LBB1_22
        imul rcx, rax
        push 100
        pop rax
        cmp rdx, rcx
        jae gmon_LBB1_21
        imul rax, rdx, 100
        xor edx, edx
        div rcx
gmon_LBB1_21:
        mov dword[cpu_percent], eax
gmon_LBB1_22:
        mov rax, qword[rbp - 80]
        mov qword[previous+16], rax
        movups xmm0, dqword[rbp - 96]
        movups dqword[previous], xmm0
        lea rdi, [free_bytes]
        call memory_info
        test rax, rax
        je gmon_LBB1_25
        mov rcx, rax
        sub rax, qword[free_bytes]
        jb gmon_LBB1_25
        imul rax, rax, 100
        xor edx, edx
        div rcx
        mov dword[ram_percent], eax
gmon_LBB1_25:
        mov rdi, rbx
        push 65
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[temperature], rax
        test rax, rax
        jns gmon_LBB1_27
        mov rdi, rbx
        push 64
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[temperature], rax
gmon_LBB1_27:
        mov cl, byte[cpu_percent]
        mov esi, dword[position]
        lea rdx, [history]
        mov byte[rsi + rdx], cl
        mov cl, byte[ram_percent]
        mov byte[rsi + rdx + 286], cl
        test rax, rax
        js gmon_LBB1_28
        mov cl, 100
        cmp rax, 100000
        ja gmon_LBB1_31
        xor edx, edx
        mov ecx, 1000
        div ecx
        mov ecx, eax
        jmp gmon_LBB1_31
gmon_LBB1_28:
        mov cl, -1
gmon_LBB1_31:
        lea rax, [history]
        mov byte[rsi + rax + 572], cl
        lea eax, [rsi + 1]
        xor edx, edx
        mov ecx, 286
        div ecx
        mov dword[position], edx
        mov eax, dword[filled]
        cmp eax, 285
        ja gmon_LBB1_33
        inc eax
        mov dword[filled], eax
gmon_LBB1_33:
        mov eax, dword[interval]
        add rax, qword[rbp - 104]
        mov qword[rbp - 64], rax
gmon_LBB1_34:
        xor edi, edi
        xor esi, esi
        mov edx, 310
        mov ecx, 460
        mov r8d, 5275856
        call box
        mov edx, dword[colors]
        mov edi, r15d
        push 10
        pop rbx
        mov esi, ebx
        lea rcx, [gmon_L_str_1]
        call draw_text
        mov edx, dword[cpu_percent]
        mov r8d, dword[colors]
        mov edi, 142
        mov esi, ebx
        push 37
        pop rbx
        mov ecx, ebx
        call value
        mov edx, dword[colors+4]
        mov edi, r15d
        push 34
        pop r14
        mov esi, r14d
        lea rcx, [gmon_L_str_2]
        call draw_text
        mov edx, dword[ram_percent]
        mov r8d, dword[colors+4]
        mov edi, 142
        mov esi, r14d
        mov ecx, ebx
        call value
        mov edx, dword[colors+8]
        mov edi, r15d
        push 58
        pop rbx
        mov esi, ebx
        lea rcx, [gmon_L_str_3]
        call draw_text
        mov rax, qword[temperature]
        test rax, rax
        js gmon_LBB1_35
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
        jmp gmon_LBB1_37
gmon_LBB1_35:
        mov edx, dword[colors+8]
        mov edi, 142
        mov esi, ebx
        mov rcx, r12
        call draw_text
gmon_LBB1_37:
        push 16
        pop r12
        xor ebx, ebx
        mov r14d, r15d
gmon_LBB1_38:
        cmp rbx, 12
        je gmon_LBB1_39
        lea rax, [colors]
        mov r8d, dword[rbx + rax]
        mov edi, 280
        mov esi, r14d
        mov edx, r12d
        mov ecx, r15d
        call box
        add r14d, 24
        add rbx, 4
        jmp gmon_LBB1_38
gmon_LBB1_39:
        mov edi, r15d
        push 88
        pop rsi
        mov edx, 286
        push 102
        pop rcx
        mov r8d, 4223168
        call box
        xor ebx, ebx
gmon_LBB1_40:
        cmp ebx, 101
        jae gmon_LBB1_41
        lea esi, [rbx + 88]
        mov edi, r15d
        mov edx, 286
        push 1
        pop rcx
        mov r8d, 6327504
        call box
        add ebx, 10
        jmp gmon_LBB1_40
gmon_LBB1_41:
        mov eax, dword[filled]
        mov r15d, dword[position]
        mov ecx, 298
        sub ecx, eax
        mov qword[rbp - 72], rcx
        mov dword[rbp - 56], eax
        sub r15d, eax
        add r15d, 286
        xor ebx, ebx
gmon_LBB1_42:
        cmp rbx, 3
        je gmon_LBB1_43
        lea rax, [colors]
        mov eax, dword[rax + 4*rbx]
        mov dword[rbp - 48], eax
        mov ecx, 255
        xor r12d, r12d
        mov r13d, r15d
gmon_LBB1_54:
        mov eax, r13d
        xor edx, edx
        mov esi, 286
        div esi
        cmp dword[rbp - 56], r12d
        je gmon_LBB1_58
        imul eax, eax, 286
        mov edx, r15d
        sub edx, eax
        add edx, r12d
        imul rax, rbx, 286
        lea rsi, [history]
        add rax, rsi
        movzx r14d, byte[rdx + rax]
        cmp r14d, 255
        je gmon_LBB1_57
        cmp ecx, r14d
        mov eax, r14d
        cmovb eax, ecx
        mov edx, r14d
        cmova edx, ecx
        cmp ecx, 255
        cmove eax, r14d
        cmove edx, r14d
        mov rcx, qword[rbp - 72]
        lea edi, [rcx + r12]
        mov esi, 188
        sub esi, edx
        neg eax
        lea ecx, [rdx + rax]
        inc ecx
        push 1
        pop rdx
        mov r8d, dword[rbp - 48]
        call box
gmon_LBB1_57:
        inc r12d
        inc r13d
        mov ecx, r14d
        jmp gmon_LBB1_54
gmon_LBB1_58:
        inc rbx
        jmp gmon_LBB1_42
gmon_LBB1_43:
        mov eax, dword[board_available]
        test eax, eax
        push 57
        pop rcx
        mov ebx, ecx
        push 72
        pop rcx
        cmove ebx, ecx
        lea r12d, [rbx - 2]
        push 12
        pop r13
        lea r14, [tabs.rel]
        xor r15d, r15d
gmon_LBB1_44:
        cmp eax, 1
        push 5
        pop rax
        sbb rax, 0
        cmp r15, rax
        jae gmon_LBB1_45
        movsxd rcx, dword[r14]
        lea rax, [tabs.rel]
        add rcx, rax
        mov eax, dword[tab]
        xor r8d, r8d
        cmp r15, rax
        sete r8b
        mov edi, r13d
        mov esi, 202
        mov edx, r12d
        call button
        inc r15
        mov eax, dword[board_available]
        add r14, 4
        add r13d, ebx
        jmp gmon_LBB1_44
gmon_LBB1_45:
        mov eax, dword[tab]
        test eax, eax
        je gmon_LBB1_60
        cmp eax, 4
        push 12
        pop r15
        je gmon_LBB1_66
        cmp eax, 2
        je gmon_LBB1_65
        cmp eax, 3
        je gmon_LBB1_118
        cmp eax, 1
        jne gmon_LBB1_120
        mov r14d, r15d
        lea r12, [profiles.rel]
        mov rbx, r12
        xor r15d, r15d
        push 70
        pop r13
gmon_LBB1_51:
        cmp r15, 4
        je gmon_LBB1_52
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
        jmp gmon_LBB1_51
gmon_LBB1_66:
        mov eax, dword[board+72]
        mov edx, -2147483648
        xor eax, edx
        mov ecx, dword[board+76]
        xor ecx, edx
        xor r14d, r14d
        or ecx, eax
        setne r12b
        xor ecx, ecx
        xor eax, eax
        cmp eax, dword[board+80]
        setno cl
        add ecx, 9
        cmp eax, dword[board+88]
        push 11
        pop rax
        cmovno ecx, eax
        mov eax, dword[board]
        cmp eax, 20992
        mov dword[rbp - 72], ecx
        je gmon_LBB1_83
        cmp eax, 24576
        je gmon_LBB1_84
        cmp eax, 28672
        je gmon_LBB1_85
        cmp eax, 33280
        je gmon_LBB1_86
        cmp eax, 33306
        je gmon_LBB1_87
        cmp eax, 34048
        je gmon_LBB1_88
        lea rcx, [gmon_L_str_58]
        cmp eax, 65536
        je gmon_LBB1_94
        cmp eax, 34578
        je gmon_LBB1_81
        cmp eax, 34582
        je gmon_LBB1_82
        cmp eax, 34896
        je gmon_LBB1_89
        cmp eax, 34912
        je gmon_LBB1_90
        cmp eax, 40992
        je gmon_LBB1_91
        cmp eax, 45168
        je gmon_LBB1_92
        cmp eax, 34565
        jne gmon_LBB1_93
        lea rcx, [gmon_L_str_59]
        jmp gmon_LBB1_94
gmon_LBB1_118:
        mov edi, r15d
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str]
        call draw_text
        mov edi, r15d
        mov esi, 264
        mov edx, 16777215
        lea rcx, [gmon_L_str_22]
        call draw_text
        mov edi, r15d
        mov esi, 286
        mov edx, 16777215
        lea rcx, [gmon_L_str_23]
        jmp gmon_LBB1_119
gmon_LBB1_65:
        mov edi, r15d
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str_19]
        call draw_text
        mov edx, dword[interval]
        mov edi, r15d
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
        lea rcx, [gmon_L_str_20]
        xor r8d, r8d
        call button
        mov edi, 146
        mov esi, 270
        mov edx, ebx
        lea rcx, [gmon_L_str_21]
        xor r8d, r8d
        call button
        jmp gmon_LBB1_120
gmon_LBB1_52:
        mov ebx, dword[worker_state]
        xor r8d, r8d
        cmp rbx, 1
        sete r8b
        lea rcx, [gmon_L_str_13]
        lea rax, [gmon_L_str_12]
        cmove rcx, rax
        push 12
        pop r15
        mov edi, r15d
        mov esi, 280
        push 102
        pop rdx
        call button
        lea rax, [draw.states.rel]
        movsxd rcx, dword[rax + 4*rbx]
        add rcx, rax
        push 126
        pop rdi
        mov esi, 284
        mov edx, 16777215
gmon_LBB1_119:
        call draw_text
        jmp gmon_LBB1_120
gmon_LBB1_60:
        push 12
        pop r15
        mov edi, r15d
        mov esi, 242
        mov edx, 16777215
        lea rcx, [gmon_L_str_5]
        call draw_text
        mov edi, 150
        mov esi, 242
        mov edx, 16777215
        lea rcx, [vendor]
        call draw_text
        mov edi, r15d
        mov esi, 264
        mov edx, 16777215
        lea rcx, [gmon_L_str_6]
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
        mov edi, r15d
        mov esi, 286
        mov edx, 16777215
        lea rcx, [gmon_L_str_7]
        call draw_text
        mov edx, dword[cpu_count]
        mov edi, 150
        mov esi, 286
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov edi, r15d
        mov esi, 308
        mov edx, 16777215
        lea rcx, [gmon_L_str_8]
        call draw_text
        mov edx, dword[mhz]
        test rdx, rdx
        lea rbx, [gmon_L_str_4]
        mov edi, 150
        mov esi, 308
        je gmon_LBB1_62
        xor ecx, ecx
        mov r8d, 16777215
        call value
        jmp gmon_LBB1_63
gmon_LBB1_62:
        mov edx, 16777215
        mov rcx, rbx
        call draw_text
gmon_LBB1_63:
        mov edi, r15d
        mov esi, 330
        mov edx, 16777215
        lea rcx, [gmon_L_str_9]
        call draw_text
        cmp dword[mmx], 0
        lea rcx, [gmon_L_str_10]
        cmove rcx, rbx
        mov edi, 150
        mov esi, 330
        mov edx, 16777215
        call draw_text
        mov edi, r15d
        mov esi, 352
        mov edx, 16777215
        lea rcx, [gmon_L_str_11]
        call draw_text
        mov rdx, qword[free_bytes]
        shr rdx, 10
        mov edi, 150
        mov esi, 352
        xor ecx, ecx
        mov r8d, 16777215
        call value
gmon_LBB1_120:
        mov edi, 310
        mov esi, 460
        call present
        mov rcx, qword[rbp - 64]
        mov eax, ecx
        mov rdx, qword[rbp - 104]
        sub eax, edx
        cmp rcx, rdx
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
        xor r12d, r12d
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne gmon_LBB1_154
        test r13b, 1
        je gmon_LBB1_129
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je gmon_LBB1_154
        cmp eax, 15104
        jb gmon_LBB1_126
        mov eax, dword[board_available]
        add eax, 62
        cmp ecx, eax
        ja gmon_LBB1_126
        lea eax, [rcx - 59]
        mov dword[tab], eax
gmon_LBB1_126:
        cmp ecx, 28
        jne gmon_LBB1_129
        cmp dword[tab], 1
        jne gmon_LBB1_129
        call toggle_test
gmon_LBB1_129:
        mov r14d, dword[interval]
        test r13b, 2
        je gmon_LBB1_13
        call click_event
        mov r13d, eax
        movzx r12d, r13w
        lea eax, [r12 - 298]
        cmp eax, -287
        ja gmon_LBB1_132
        mov eax, dword[interval]
        jmp gmon_LBB1_152
gmon_LBB1_132:
        shr r13d, 16
        cmp r12d, 280
        setae cl
        lea eax, [r13 - 12]
        cmp eax, 60
        setb dl
        and dl, cl
        cmp dl, 1
        jne gmon_LBB1_138
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, ah
        cmp cl, 11
        ja gmon_LBB1_141
        movzx eax, al
        lea rcx, [colors]
        mov edx, dword[rcx + 4*rax]
        lea rsi, [palette]
        xor ecx, ecx
gmon_LBB1_135:
        cmp rcx, -6
        je gmon_LBB1_138
        dec rcx
        cmp dword[rsi], edx
        lea rsi, [rsi + 4]
        jne gmon_LBB1_135
        mov rdx, rcx
        neg rdx
        cmp rcx, -6
        mov ecx, 0
        cmovne rcx, rdx
        lea rdx, [palette]
        mov ecx, dword[rdx + 4*rcx]
        lea rdx, [colors]
        mov dword[rdx + 4*rax], ecx
gmon_LBB1_138:
        lea eax, [r13 - 202]
        cmp eax, 23
        ja gmon_LBB1_141
        mov ecx, dword[board_available]
        test ecx, ecx
        sete al
        cmp r12d, 297
        setb dl
        or dl, al
        cmp dl, 1
        jne gmon_LBB1_141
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
        jmp gmon_LBB1_142
gmon_LBB1_141:
        mov eax, dword[tab]
gmon_LBB1_142:
        cmp eax, 1
        jne gmon_LBB1_149
        lea eax, [r13 - 242]
        cmp eax, 23
        ja gmon_LBB1_147
        mov eax, dword[worker_state]
        cmp eax, 1
        je gmon_LBB1_147
        mov eax, dword[worker_state]
        cmp eax, 2
        je gmon_LBB1_147
        lea eax, [r12 - 12]
        xor edx, edx
        push 72
        pop rcx
        div ecx
        mov dword[profile], eax
        mov dword[worker_state], 0
gmon_LBB1_147:
        lea eax, [r13 - 280]
        cmp eax, 24
        setb al
        cmp r12d, 114
        setb cl
        and cl, al
        push 1
        pop rax
        cmp cl, 1
        jne gmon_LBB1_149
        call toggle_test
        mov eax, dword[tab]
gmon_LBB1_149:
        cmp eax, 2
        sete al
        add r13d, -270
        cmp r13d, 24
        setb cl
        and cl, al
        mov eax, dword[interval]
        cmp cl, 1
        jne gmon_LBB1_152
        lea ecx, [r12 - 104]
        cmp ecx, 34
        setb cl
        cmp eax, 11
        setae sil
        and sil, cl
        lea ecx, [rax - 10]
        test sil, sil
        cmove ecx, eax
        add r12d, -146
        cmp r12d, 34
        setb dil
        cmp ecx, 3000
        setb dl
        and dl, dil
        or sil, dl
        cmp sil, 1
        jne gmon_LBB1_152
        lea eax, [rcx + 10]
        test dl, dl
        cmove eax, ecx
        mov dword[interval], eax
gmon_LBB1_152:
        cmp eax, r14d
        je gmon_LBB1_13
        call clock_ticks
        mov ecx, dword[interval]
        add rcx, rax
        mov qword[rbp - 64], rcx
        jmp gmon_LBB1_13
gmon_LBB1_84:
        lea rcx, [gmon_L_str_63]
        jmp gmon_LBB1_94
gmon_LBB1_81:
        lea rcx, [gmon_L_str_60]
        jmp gmon_LBB1_94
gmon_LBB1_88:
        lea rcx, [gmon_L_str_67]
        jmp gmon_LBB1_94
gmon_LBB1_91:
        lea rcx, [gmon_L_str_70]
        jmp gmon_LBB1_94
gmon_LBB1_90:
        lea rcx, [gmon_L_str_69]
        jmp gmon_LBB1_94
gmon_LBB1_87:
        lea rcx, [gmon_L_str_66]
        jmp gmon_LBB1_94
gmon_LBB1_83:
        lea rcx, [gmon_L_str_62]
        jmp gmon_LBB1_94
gmon_LBB1_89:
        lea rcx, [gmon_L_str_68]
        jmp gmon_LBB1_94
gmon_LBB1_92:
        lea rcx, [gmon_L_str_71]
        jmp gmon_LBB1_94
gmon_LBB1_82:
        lea rcx, [gmon_L_str_61]
        jmp gmon_LBB1_94
gmon_LBB1_86:
        lea rcx, [gmon_L_str_65]
        jmp gmon_LBB1_94
gmon_LBB1_85:
        lea rcx, [gmon_L_str_64]
        jmp gmon_LBB1_94
gmon_LBB1_93:
        lea rcx, [gmon_L_str_72]
gmon_LBB1_94:
        mov edi, r15d
        mov esi, 236
        mov edx, 16777215
        call draw_text
        mov edi, r15d
        mov esi, 256
        mov edx, 16777215
        lea rcx, [gmon_L_str_54]
        call draw_text
        mov edi, 166
        mov esi, 256
        mov edx, 16777215
        lea rcx, [gmon_L_str_55]
        call draw_text
        mov r14b, r12b
        lea rbx, [2*r14 + 3]
        mov r12d, 276
        lea r14, [board+60]
        xor r13d, r13d
        mov qword[rbp - 48], rbx
gmon_LBB1_95:
        cmp rbx, r13
        je gmon_LBB1_96
        lea rdx, [r13 + 1]
        cmp r13, 2
        mov r15, rdx
        ja gmon_LBB1_110
        push 12
        pop rdi
        mov esi, r12d
        xor ecx, ecx
        mov r8d, 16777215
        call value
        mov qword[rbp - 56], r14
        mov r14d, dword[r14 - 52]
        mov ebx, r14d
        push 52
        pop rdi
        neg ebx
        jno gmon_LBB1_104
        mov esi, r12d
        mov edx, 16777215
        lea rcx, [gmon_L_str_4]
        jmp gmon_LBB1_103
gmon_LBB1_104:
        test r14d, r14d
        jns gmon_LBB1_106
        mov esi, r12d
        mov edx, 16777215
        lea rcx, [gmon_L_str_20]
        call draw_text
        push 60
        pop rdi
        mov r14d, ebx
gmon_LBB1_106:
        mov eax, r14d
        xor edx, edx
        mov ecx, 1000
        div ecx
        test edx, edx
        je gmon_LBB1_108
        mov ebx, edi
        mov esi, r12d
        mov rdx, rax
        xor ecx, ecx
        mov r8d, 16777215
        call value
        xor eax, eax
        cmp r14d, 10000
        setae al
        cmp r14d, 100000
        lea edi, [8*rax + 8]
        push 24
        pop rax
        cmovae edi, eax
        add edi, ebx
        mov esi, r12d
        mov edx, 16777215
        lea rcx, [gmon_L_str_73]
gmon_LBB1_103:
        call draw_text
gmon_LBB1_109:
        mov rbx, qword[rbp - 48]
        mov r14, qword[rbp - 56]
gmon_LBB1_110:
        mov edi, 166
        mov esi, r12d
        mov rdx, r15
        xor ecx, ecx
        mov r8d, 16777215
        call value
        lea rax, [r14 - 40]
        cmp r13, 3
        cmovae rax, r14
        mov edx, dword[rax]
        mov edi, 206
        mov esi, r12d
        call sensor_value
        mov r13, r15
        add r14, 4
        add r12d, 16
        push 12
        pop r15
        jmp gmon_LBB1_95
gmon_LBB1_108:
        mov esi, r12d
        mov rdx, rax
        push 67
        pop rcx
        mov r8d, 16777215
        call value
        jmp gmon_LBB1_109
gmon_LBB1_96:
        mov edi, r15d
        mov esi, 360
        mov edx, 16777215
        lea rcx, [gmon_L_str_56]
        call draw_text
        mov ecx, dword[rbp - 72]
        cmp ecx, 10
        push 3
        pop rax
        sbb eax, -1
        mov dword[rbp - 48], eax
        mov eax, ecx
        mov qword[rbp - 56], rax
        xor ebx, ebx
        xor r12d, r12d
gmon_LBB1_97:
        cmp qword[rbp - 56], r12
        je gmon_LBB1_120
        mov eax, r12d
        xor edx, edx
        div dword[rbp - 48]
        mov r13d, edx
        mov ecx, dword[board]
        cmp ecx, 65536
        jne gmon_LBB1_111
        lea rdx, [draw_board.uguru_volts.rel]
        jmp gmon_LBB1_113
gmon_LBB1_111:
        cmp r12, 8
        sete dl
        and ecx, 65280
        cmp ecx, 34560
        sete sil
        lea rcx, [gmon_L_str_57]
        test dl, sil
        jne gmon_LBB1_114
        lea rdx, [draw_board.volts.rel]
gmon_LBB1_113:
        movsxd rcx, dword[rbx + rdx]
        add rcx, rdx
gmon_LBB1_114:
        imul r14d, eax, 96
        lea edi, [r14 + 12]
        shl r13d, 4
        add r13d, 382
        mov esi, r13d
        mov edx, 16777215
        call draw_text
        cmp r12, 8
        ja gmon_LBB1_116
        lea rax, [board]
        mov edx, dword[rax + 4*r12 + 32]
        jmp gmon_LBB1_117
gmon_LBB1_116:
        xor eax, eax
        cmp r12, 9
        setne al
        lea rcx, [board]
        mov edx, dword[rcx + 8*rax + 80]
gmon_LBB1_117:
        add r14d, 52
        mov edi, r14d
        mov esi, r13d
        call sensor_value
        inc r12
        add rbx, 4
        jmp gmon_LBB1_97
toggle_test:
        mov eax, dword[worker_state]
        cmp eax, 2
        je gmon_LBB2_5
        cmp eax, 1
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
        mov dword[worker_state], 1
        mov ecx, dword[profile]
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
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 310
        lea r9, [pixels]
gmon_LBB3_1:
        mov r10, rax
        cmp esi, ecx
        jae gmon_LBB3_5
        jmp gmon_LBB3_2
gmon_LBB3_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
gmon_LBB3_2:
        cmp r10, rdx
        jb gmon_LBB3_4
        inc esi
        add rdi, 310
        jmp gmon_LBB3_1
gmon_LBB3_5:
        pop rbp
        ret
value:
        mov r9, rdx
        mov byte[number+23], 0
        test cl, cl
        je gmon_LBB4_2
        mov byte[number+22], cl
        push 22
        jmp gmon_LBB4_3
gmon_LBB4_2:
        push 23
gmon_LBB4_3:
        pop r10
        push rbp
        mov rbp, rsp
        push rbx
        dec r10d
        push 10
        pop r11
        lea rcx, [number]
gmon_LBB4_5:
        mov rax, r9
        xor edx, edx
        div r11
        or dl, 48
        mov ebx, r10d
        mov byte[rbx + rcx], dl
        dec r10d
        cmp r9, 9
        mov r9, rax
        ja gmon_LBB4_5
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
sensor_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        mov r15d, edx
        neg r15d
        jno gmon_LBB6_1
        lea rcx, [gmon_L_str_4]
        mov edi, r14d
        mov esi, ebx
        mov edx, 16777215
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
gmon_LBB6_1:
        test edx, edx
        js gmon_LBB6_2
        mov edx, edx
        mov edi, r14d
        mov esi, ebx
        jmp gmon_LBB6_4
gmon_LBB6_2:
        lea rcx, [gmon_L_str_20]
        mov edi, r14d
        mov esi, ebx
        mov edx, 16777215
        call draw_text
        add r14d, 8
        mov edi, r14d
        mov esi, ebx
        mov rdx, r15
gmon_LBB6_4:
        xor ecx, ecx
        mov r8d, 16777215
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp value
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
gmon_L_str_1:
        db 67,80,85,32,108,111,97,100,0
gmon_L_str_2:
        db 77,101,109,111,114,121,32,117,115,101,100,0
gmon_L_str_3:
        db 67,80,85,32,116,101,109,112,101,114,97,116,117,114,101,0
gmon_L_str_4:
        db 78,47,65,0
        align 4
tabs.rel:
        dd gmon_L_str_24-tabs.rel
        dd gmon_L_str_25-tabs.rel
        dd gmon_L_str_26-tabs.rel
        dd gmon_L_str_27-tabs.rel
        dd gmon_L_str_28-tabs.rel
gmon_L_str_5:
        db 67,80,85,32,118,101,110,100,111,114,0
gmon_L_str_6:
        db 70,97,109,105,108,121,32,47,32,109,111,100,101,108,0
gmon_L_str_7:
        db 79,110,108,105,110,101,32,67,80,85,115,0
gmon_L_str_8:
        db 66,97,115,101,32,77,72,122,0
gmon_L_str_9:
        db 77,77,88,0
gmon_L_str_10:
        db 89,101,115,0
gmon_L_str_11:
        db 70,114,101,101,32,109,101,109,111,114,121,32,75,105,66,0
        align 4
profiles.rel:
        dd gmon_L_str_29-profiles.rel
        dd gmon_L_str_30-profiles.rel
        dd gmon_L_str_31-profiles.rel
        dd gmon_L_str_32-profiles.rel
gmon_L_str_12:
        db 83,116,111,112,0
gmon_L_str_13:
        db 83,116,97,114,116,0
        align 4
draw.states.rel:
        dd gmon_L_str_14-draw.states.rel
        dd gmon_L_str_15-draw.states.rel
        dd gmon_L_str_16-draw.states.rel
        dd gmon_L_str_17-draw.states.rel
        dd gmon_L_str_18-draw.states.rel
gmon_L_str_14:
        db 82,101,97,100,121,0
gmon_L_str_15:
        db 82,117,110,110,105,110,103,0
gmon_L_str_16:
        db 83,116,111,112,112,105,110,103,0
gmon_L_str_17:
        db 80,97,115,115,101,100,0
gmon_L_str_18:
        db 70,97,105,108,101,100,0
gmon_L_str_19:
        db 85,112,100,97,116,101,32,105,110,116,101,114,118,97,108,32,40,49,48,32,109,115,41,0
gmon_L_str_20:
        db 45,0
gmon_L_str_21:
        db 43,0
gmon_L_str_22:
        db 79,114,105,103,105,110,97,108,32,98,121,32,73,108,105,97,32,77,105,104,97,105,108,111,118,0
gmon_L_str_23:
        db 78,97,116,105,118,101,32,120,56,54,45,54,52,32,112,111,114,116,0
gmon_L_str_24:
        db 73,110,102,111,0
gmon_L_str_25:
        db 84,101,115,116,115,0
gmon_L_str_26:
        db 67,111,110,102,105,103,0
gmon_L_str_27:
        db 65,98,111,117,116,0
gmon_L_str_28:
        db 66,111,97,114,100,0
gmon_L_str_29:
        db 73,110,116,101,103,101,114,0
gmon_L_str_30:
        db 120,56,55,0
gmon_L_str_31:
        db 83,83,69,50,0
gmon_L_str_32:
        db 77,101,109,111,114,121,0
        align 4
draw_board.volts.rel:
        dd gmon_L_str_33-draw_board.volts.rel
        dd gmon_L_str_34-draw_board.volts.rel
        dd gmon_L_str_35-draw_board.volts.rel
        dd gmon_L_str_36-draw_board.volts.rel
        dd gmon_L_str_37-draw_board.volts.rel
        dd gmon_L_str_38-draw_board.volts.rel
        dd gmon_L_str_39-draw_board.volts.rel
        dd gmon_L_str_40-draw_board.volts.rel
        dd gmon_L_str_41-draw_board.volts.rel
        dd gmon_L_str_42-draw_board.volts.rel
gmon_L_str_33:
        db 73,78,48,0
gmon_L_str_34:
        db 73,78,49,0
gmon_L_str_35:
        db 73,78,50,0
gmon_L_str_36:
        db 73,78,51,0
gmon_L_str_37:
        db 73,78,52,0
gmon_L_str_38:
        db 73,78,53,0
gmon_L_str_39:
        db 73,78,54,0
gmon_L_str_40:
        db 73,78,55,0
gmon_L_str_41:
        db 73,78,56,0
gmon_L_str_42:
        db 73,78,57,0
        align 4
draw_board.uguru_volts.rel:
        dd gmon_L_str_43-draw_board.uguru_volts.rel
        dd gmon_L_str_44-draw_board.uguru_volts.rel
        dd gmon_L_str_45-draw_board.uguru_volts.rel
        dd gmon_L_str_46-draw_board.uguru_volts.rel
        dd gmon_L_str_47-draw_board.uguru_volts.rel
        dd gmon_L_str_48-draw_board.uguru_volts.rel
        dd gmon_L_str_49-draw_board.uguru_volts.rel
        dd gmon_L_str_50-draw_board.uguru_volts.rel
        dd gmon_L_str_51-draw_board.uguru_volts.rel
        dd gmon_L_str_52-draw_board.uguru_volts.rel
        dd gmon_L_str_53-draw_board.uguru_volts.rel
gmon_L_str_43:
        db 86,99,111,114,0
gmon_L_str_44:
        db 68,68,82,0
gmon_L_str_45:
        db 86,84,84,0
gmon_L_str_46:
        db 78,66,0
gmon_L_str_47:
        db 83,66,0
gmon_L_str_48:
        db 72,84,0
gmon_L_str_49:
        db 65,71,80,0
gmon_L_str_50:
        db 43,53,86,0
gmon_L_str_51:
        db 51,46,51,86,0
gmon_L_str_52:
        db 53,86,83,66,0
gmon_L_str_53:
        db 51,86,68,0
gmon_L_str_54:
        db 84,101,109,112,101,114,97,116,117,114,101,0
gmon_L_str_55:
        db 70,97,110,32,82,80,77,0
gmon_L_str_56:
        db 65,68,67,32,105,110,112,117,116,115,32,40,109,86,41,0
gmon_L_str_57:
        db 86,66,65,84,0
gmon_L_str_58:
        db 65,98,105,116,32,117,71,117,114,117,0
gmon_L_str_59:
        db 73,84,56,55,48,53,70,32,47,32,83,105,83,57,53,48,0
gmon_L_str_60:
        db 73,84,56,55,49,50,70,0
gmon_L_str_61:
        db 73,84,56,55,49,54,70,0
gmon_L_str_62:
        db 87,56,51,54,50,55,72,70,0
gmon_L_str_63:
        db 87,56,51,54,57,55,72,70,0
gmon_L_str_64:
        db 87,56,51,54,51,55,72,70,0
gmon_L_str_65:
        db 87,56,51,54,50,55,84,72,70,0
gmon_L_str_66:
        db 87,56,51,54,50,55,84,72,70,45,65,0
gmon_L_str_67:
        db 87,56,51,54,56,55,84,72,70,0
gmon_L_str_68:
        db 87,56,51,54,50,55,69,72,70,0
gmon_L_str_69:
        db 87,56,51,54,50,55,69,72,71,0
gmon_L_str_70:
        db 87,56,51,54,50,55,68,72,71,0
gmon_L_str_71:
        db 87,56,51,54,50,55,68,72,71,45,80,0
gmon_L_str_72:
        db 66,111,97,114,100,32,109,111,110,105,116,111,114,0
gmon_L_str_73:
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
        align 4
worker_state:
        rb 4
        align 16
memory_pattern:
        rb 65536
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
        align 4
ram_percent:
        rb 4
        align 8
temperature:
        rb 8
        align 16
history:
        rb 858
        align 4
position:
        rb 4
        align 4
filled:
        rb 4
        align 4
profile:
        rb 4
        align 16
number:
        rb 24
end virtual
