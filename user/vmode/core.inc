; Generated native x86-64 assembly.
vmode_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 3944
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 22413882
        mov ecx, 7078068
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_328
        lea rdx, [vmode_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 10
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [display_info]
        call query_display
        mov ecx, eax
        shr ecx, 16
        test rax, rax
        movzx edx, ax
        mov esi, 1024
        cmovg esi, edx
        mov qword[scanout], rax
        mov eax, 768
        cmovg eax, ecx
        mov dword[dimensions], esi
        mov dword[dimensions+4], eax
vmode_LBB0_2:
        mov byte[replace_field], 1
vmode_LBB0_3:
        xor r14d, r14d
vmode_LBB0_4:
        mov r15, qword[test_label]
        cmp qword[test_deadline], 0
        je vmode_LBB0_15
        mov esi, 220
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        add rax, -4
        cmp rax, -3
        jb vmode_LBB0_13
        cmp rbx, 3
        je vmode_LBB0_8
        cmp dword[sent], 0
        jne vmode_LBB0_13
vmode_LBB0_8:
        mov esi, 164
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, qword[test_deadline]
        jge vmode_LBB0_13
        cmp rbx, 3
        jne vmode_LBB0_15
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_12
        mov rbx, rax
        mov eax, dword[sent]
        test eax, eax
        setne cl
        test rbx, rbx
        sete dl
        or dl, cl
        jne vmode_LBB0_135
vmode_LBB0_12:
        lea rdi, [vmode_L_str_2]
        jmp vmode_LBB0_14
vmode_LBB0_13:
        lea rdi, [vmode_L_str_1]
vmode_LBB0_14:
        call stop_test
vmode_LBB0_15:
        cmp r15, qword[test_label]
        sete al
        test r14b, al
        jne vmode_LBB0_191
        xor edi, edi
        xor esi, esi
        mov edx, 570
        mov ecx, 342
        mov r8d, 15790320
        call box
        cmp dword[timing], 0
        je vmode_LBB0_24
        push 16
        pop rdi
        push 14
        pop rsi
        mov edx, 3303044
        lea rcx, [vmode_L_str_36]
        call draw_text
        mov edi, 378
        push 10
        pop rsi
        mov edx, 174
        mov ecx, 14869736
        lea r8, [vmode_L_str_37]
        call button
        cmp dword[sampled], 0
        push 94
        pop r14
        jne vmode_LBB0_51
        mov r8d, 6736
        push 13
        pop rbx
        mov rdi, rbx
        mov rsi, r14
        push 16
        pop rdx
        lea r15, [stats]
        mov rcx, r15
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[have_vectors], ecx
        je vmode_LBB0_49
        mov r8d, 6728
        mov rdi, rbx
        mov rsi, r14
        push 15
        pop rdx
        mov rcx, r15
        call native_call
        xor ecx, ecx
        mov bl, 1
        test rax, rax
        sete cl
        mov dword[have_uploads], ecx
        je vmode_LBB0_50
        cmp dword[paths], 2
        jne vmode_LBB0_22
        and dword[paths], 0
vmode_LBB0_22:
        mov r8d, 3136
        push 13
        pop rdi
        mov rsi, r14
        push 14
        pop rdx
        lea rcx, [stats]
        call native_call
        test rax, rax
        je vmode_LBB0_50
        xorps xmm0, xmm0
        movups dqword[stats+3120], xmm0
        movups dqword[stats+3104], xmm0
        mov r8d, 3104
        push 13
        pop rdi
        mov rsi, r14
        push 11
        pop rdx
        lea rcx, [stats]
        call native_call
        test rax, rax
        sete bl
        jmp vmode_LBB0_50
vmode_LBB0_24:
        movzx ebx, byte[display_info]
        cmp qword[scanout], 0
        push 16
        pop rdi
        jle vmode_LBB0_26
        cmp ebx, 1
        lea rcx, [vmode_L_str_9]
        lea rax, [vmode_L_str_8]
        cmove rcx, rax
        mov esi, edi
        mov edx, 1184274
        mov r14d, edi
        call draw_text
        lea r15, [rbp - 464]
        mov rdi, r15
        lea rsi, [vmode_L_str_10]
        call append
        mov edx, dword[scanout]
        movzx esi, dx
        shr edx, 16
        mov rdi, rax
        call size_text
        mov edi, r14d
        push 44
        pop rsi
        mov edx, 1184274
        mov rcx, r15
        jmp vmode_LBB0_27
vmode_LBB0_26:
        mov esi, edi
        mov edx, 11942471
        lea rcx, [vmode_L_str_7]
vmode_LBB0_27:
        call draw_text
        cmp ebx, 2
        sete cl
        mov rax, qword[scanout]
        test rax, rax
        setg dl
        and dl, cl
        cmp dl, 1
        jne vmode_LBB0_32
        push 16
        pop rdi
        push 78
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_11]
        call draw_text
        call viewport
        test eax, eax
        push 94
        pop rbx
        jne vmode_LBB0_38
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, qword[scanout]
        jne vmode_LBB0_38
        mov ecx, 65535
        push 13
        pop rdi
        mov rsi, rbx
        push 17
        pop rdx
        xor r8d, r8d
        call native_call
        test rax, rax
        mov r15d, 14348026
        jle vmode_LBB0_39
        mov rbx, rax
        lea r14, [rbp - 464]
        mov rdi, r14
        lea rsi, [vmode_L_str_12]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_13]
        call append
        push 16
        pop rdi
        push 104
        pop rsi
        mov edx, 3303044
        mov rcx, r14
        call draw_text
        jmp vmode_LBB0_39
vmode_LBB0_32:
        test rax, rax
        setg al
        cmp ebx, 1
        sete cl
        and cl, al
        cmp cl, 1
        jne vmode_LBB0_182
        bt dword[display_info], 8
        lea rcx, [vmode_L_str_16]
        lea rax, [vmode_L_str_17]
        cmovae rcx, rax
        mov edi, 296
        push 16
        pop rsi
        mov edx, 3303044
        call draw_text
        mov rbx, qword[display_info+8]
        test rbx, rbx
        je vmode_LBB0_35
        lea r14, [rbp - 464]
        mov rdi, r14
        lea rsi, [vmode_L_str_18]
        call append
        movzx esi, bx
        shr rbx, 16
        mov rdi, rax
        mov edx, ebx
        call size_text
        mov edi, 296
        push 44
        pop rsi
        mov edx, 1184274
        mov rcx, r14
        call draw_text
vmode_LBB0_35:
        push 16
        pop r13
        xor ebx, ebx
        lea r14, [rbp - 464]
vmode_LBB0_36:
        mov eax, ebx
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp rbx, 9
        je vmode_LBB0_46
        imul eax, eax, 549
        mov r14d, r13d
        sub r14d, eax
        lea rax, [presets]
        mov r15d, dword[rax + 8*rbx]
        mov r12d, dword[rax + 8*rbx + 4]
        lea rdi, [rbp - 464]
        mov esi, r15d
        mov edx, r12d
        call size_text
        movzx eax, bl
        mov cl, 3
        div cl
        movzx eax, al
        imul esi, eax, 38
        add esi, 84
        xor r15d, dword[dimensions]
        xor r12d, dword[dimensions+4]
        or r12d, r15d
        mov ecx, 14869736
        mov eax, 14348026
        cmove ecx, eax
        mov edi, r14d
        mov edx, 171
        lea r8, [rbp - 464]
        call button
        lea r14, [rbp - 464]
        inc rbx
        add r13d, 183
        jmp vmode_LBB0_36
vmode_LBB0_38:
        push 16
        pop rdi
        push 104
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_14]
        call draw_text
        mov r15d, 14348026
vmode_LBB0_39:
        mov edi, 176
        push 12
        pop rsi
        mov edx, 144
        mov ecx, 14869736
        lea r8, [vmode_L_str_15]
        call button
        call viewport
        test eax, eax
        js vmode_LBB0_154
        mov ebx, eax
        lea rcx, [vmode_L_str_106]
        cmp eax, 3
        push 16
        pop rsi
        je vmode_LBB0_43
        lea rcx, [vmode_L_str_107]
        cmp ebx, 2
        je vmode_LBB0_43
        cmp ebx, 1
        lea rcx, [vmode_L_str_109]
        lea rax, [vmode_L_str_108]
        cmove rcx, rax
vmode_LBB0_43:
        mov edi, 336
        mov edx, 3303044
        call draw_text
        cmp ebx, 2
        mov ecx, 14869736
        cmove ecx, r15d
        lea r8, [vmode_L_str_111]
        lea rax, [vmode_L_str_110]
        cmove r8, rax
        mov edi, 336
        push 40
        pop rsi
        mov edx, 216
        call button
        test byte[display_info+2], 1
        jne vmode_LBB0_116
        mov edi, 336
        mov esi, 138
        mov edx, 1184274
        cmp ebx, 2
        jne vmode_LBB0_127
        lea rcx, [vmode_L_str_130]
        jmp vmode_LBB0_153
vmode_LBB0_46:
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_19]
        call draw_text
        mov edi, 170
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_20]
        call draw_text
        mov esi, dword[dimensions]
        mov rdi, r14
        call number
        cmp dword[focus_axis], 0
        mov ecx, 16777215
        mov r15d, 14348026
        cmove ecx, r15d
        push 70
        pop rdi
        mov esi, 206
        push 84
        pop r12
        mov edx, r12d
        mov r8, r14
        call button
        mov esi, dword[dimensions+4]
        mov rdi, r14
        call number
        cmp dword[focus_axis], 1
        mov ecx, 16777215
        cmove ecx, r15d
        mov edi, 232
        mov esi, 206
        mov edx, r12d
        mov r8, r14
        call button
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB0_118
        bt eax, 9
        jb vmode_LBB0_143
        mov edi, ebx
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_26]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_17]
        call button
        mov rax, qword[outcome]
        test rax, rax
        lea rcx, [vmode_L_str_27]
        lea rdx, [vmode_L_str_29]
        cmovs rcx, rdx
        mov edx, 1184274
        mov esi, 11942471
        cmovs edx, esi
        cmp rax, -1
        lea rax, [vmode_L_str_28]
        cmove rcx, rax
        mov edi, ebx
        mov esi, 298
        jmp vmode_LBB0_144
vmode_LBB0_49:
        mov dword[have_uploads], 1
        mov bl, 1
vmode_LBB0_50:
        cmp qword[stats], 0
        setne al
        and al, bl
        cmp qword[stats+24], 0
        setne cl
        cmp qword[stats+8], 0
        setg dl
        and dl, cl
        and dl, al
        movzx eax, dl
        push 2
        pop rcx
        sub ecx, eax
        mov dword[sampled], ecx
vmode_LBB0_51:
        mov eax, dword[paths]
        lea r8, [vmode_L_str_38]
        test eax, eax
        je vmode_LBB0_53
        cmp dword[have_uploads], 0
        lea rdx, [vmode_L_str_40]
        mov r8, rdx
        lea rcx, [vmode_L_str_39]
        cmovne r8, rcx
        cmp eax, 1
        cmovne r8, rdx
vmode_LBB0_53:
        mov edi, 186
        push 10
        pop rsi
        mov edx, 176
        mov ecx, 14348026
        call button
        cmp dword[sampled], 1
        jne vmode_LBB0_74
        mov rsi, qword[stats]
        cmp rsi, 64
        push 64
        pop r12
        cmovb r12, rsi
        mov eax, dword[paths]
        cmp eax, 2
        push 46
        pop rbx
        mov qword[rbp - 72], rsi
        je vmode_LBB0_80
        test eax, eax
        lea rdx, [stats]
        jne vmode_LBB0_90
        mov eax, dword[have_vectors]
        mov dword[rbp - 156], eax
        mov rax, qword[stats+6728]
        mov qword[rbp - 192], rax
        mov rax, qword[stats+8]
        mov qword[rbp - 168], rax
        shr rax, 1
        mov qword[rbp - 184], rax
        sub esi, r12d
        mov qword[rbp - 176], r12
        shl r12, 2
        mov qword[rbp - 200], r12
        xor r8d, r8d
        mov dword[rbp - 96], 0
        mov dword[rbp - 100], 0
        mov qword[rbp - 144], 0
        xor r15d, r15d
        mov dword[rbp - 84], 0
        xor eax, eax
        mov dword[rbp - 80], 0
        xor r12d, r12d
        mov dword[rbp - 132], 0
        mov dword[rbp - 108], 0
        mov dword[rbp - 104], 0
        mov dword[rbp - 116], 0
        mov dword[rbp - 112], 0
        xor r14d, r14d
vmode_LBB0_57:
        mov dword[rbp - 128], r15d
        mov dword[rbp - 56], eax
        cmp qword[rbp - 200], r8
        je vmode_LBB0_76
        mov dword[rbp - 152], r14d
        mov eax, esi
        and eax, 63
        imul rax, rax, 48
        xor r13d, r13d
        mov qword[rbp - 72], rsi
        mov rcx, qword[rbp - 192]
        bt rcx, rsi
        setb r13b
        mov ecx, dword[rbp - 156]
        test ecx, ecx
        lea r14, [rax + rdx + 32]
        cmove r13d, ecx
        mov rdi, qword[r14 + 8]
        mov qword[rbp - 48], r8
        call tenths
        mov rcx, qword[rbp - 48]
        mov dword[rbp + rcx - 3472], eax
        mov rdi, qword[r14 + 16]
        call tenths
        mov r8, qword[rbp - 48]
        mov dword[rbp + r8 - 3216], eax
        mov rbx, qword[r14 + 40]
        mov eax, ebx
        and eax, 3
        xor r9d, r9d
        cmp rax, 1
        sete dil
        xor r10d, r10d
        cmp rax, 2
        sete r11b
        bt ebx, 2
        mov esi, dword[rbp - 84]
        adc esi, 0
        test bl, 8
        mov dword[rbp - 84], esi
        je vmode_LBB0_60
        mov eax, ebx
        and eax, 16
        mov ecx, eax
        shr ecx, 4
        mov edx, dword[rbp - 116]
        add edx, ecx
        cmp rax, 1
        mov eax, dword[rbp - 112]
        adc eax, 0
        cmp rbx, 65536
        mov dword[rbp - 116], edx
        mov dword[rbp - 112], eax
        jae vmode_LBB0_61
vmode_LBB0_60:
        mov r15d, r12d
        jmp vmode_LBB0_62
vmode_LBB0_61:
        mov r15d, r12d
        mov byte[rbp - 52], dil
        mov rdi, rbx
        shr rdi, 16
        mov r12d, r11d
        call tenths
        mov r11d, r12d
        mov dil, byte[rbp - 52]
        xor r10d, r10d
        xor r9d, r9d
        mov r8, qword[rbp - 48]
        mov edx, dword[rbp - 104]
        mov ecx, edx
        inc edx
        mov dword[rbp - 104], edx
        mov dword[rbp + 4*rcx - 2704], eax
vmode_LBB0_62:
        mov ecx, dword[rbp - 80]
        mov edx, dword[rbp - 96]
        mov r12d, ebx
        shr r12d, 5
        and r12d, 3
        cmp r12d, r15d
        cmovbe r12d, r15d
        test bl, bl
        cmovns r12d, r15d
        push 1
        pop rax
        cmovs edx, eax
        mov dword[rbp - 96], edx
        movzx eax, bh
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 80], ecx
        mov r9b, dil
        mov r10b, r11b
        mov rdi, qword[r14 + 24]
        test rdi, rdi
        je vmode_LBB0_72
        mov dword[rbp - 60], r10d
        mov dword[rbp - 52], r9d
        call tenths
        mov ecx, dword[rbp - 100]
        mov dword[rbp + 4*rcx - 2960], eax
        mov rax, qword[r14 + 32]
        test rax, rax
        push 46
        pop rbx
        mov r15d, dword[rbp - 128]
        je vmode_LBB0_65
        add rax, 1023
        shr rax, 10
        mov edx, dword[rbp - 108]
        mov ecx, edx
        inc edx
        mov dword[rbp - 108], edx
        mov dword[rbp + 4*rcx - 2448], eax
vmode_LBB0_65:
        lea rdx, [stats]
        mov rsi, qword[rbp - 72]
        mov r8, qword[rbp - 48]
        inc dword[rbp - 100]
        test r8, r8
        mov r9d, dword[rbp - 52]
        mov r10d, dword[rbp - 60]
        je vmode_LBB0_71
        lea eax, [rsi - 1]
        and eax, 63
        imul rax, rax, 48
        add rax, rdx
        add rax, 32
        cmp qword[rax + 24], 0
        je vmode_LBB0_71
        mov r14, qword[r14]
        sub r14, qword[rax]
        jbe vmode_LBB0_71
        mov rdi, r14
        call tenths
        mov rdx, qword[rbp - 144]
        mov ecx, edx
        inc edx
        mov qword[rbp - 144], rdx
        mov dword[rbp + 4*rcx - 2192], eax
        sub r14, qword[rbp - 168]
        jbe vmode_LBB0_70
        cmp qword[rbp - 184], r14
        adc dword[rbp - 132], 0
vmode_LBB0_70:
        lea rdx, [stats]
        mov rsi, qword[rbp - 72]
        mov eax, dword[rbp - 56]
        mov r8, qword[rbp - 48]
        mov r9d, dword[rbp - 52]
        mov r10d, dword[rbp - 60]
        jmp vmode_LBB0_73
vmode_LBB0_71:
        mov eax, dword[rbp - 56]
        jmp vmode_LBB0_73
vmode_LBB0_72:
        lea rdx, [stats]
        push 46
        pop rbx
        mov rsi, qword[rbp - 72]
        mov eax, dword[rbp - 56]
        mov r15d, dword[rbp - 128]
vmode_LBB0_73:
        mov r14d, dword[rbp - 152]
        add r14d, r13d
        add r15d, r9d
        add eax, r10d
        add r8, 4
        inc esi
        jmp vmode_LBB0_57
vmode_LBB0_74:
        push 16
        pop rdi
        push 52
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_41]
        jmp vmode_LBB0_75
vmode_LBB0_76:
        mov dword[rbp - 48], r12d
        lea r15, [rbp - 800]
        mov rdi, r15
        lea rsi, [vmode_L_str_42]
        call append
        mov r12, rax
        mov rdi, qword[rbp - 168]
        call tenths
        mov rdi, r12
        mov esi, eax
        call millis
        mov rdi, rax
        lea rsi, [vmode_L_str_43]
        call append
        mov rdi, rax
        mov r13, qword[rbp - 176]
        mov esi, r13d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_44]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 100]
        call number
        push 16
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        cmp dword[have_vectors], 0
        mov r12d, dword[rbp - 132]
        je vmode_LBB0_78
        mov rdi, r15
        lea rsi, [vmode_L_str_45]
        call append
        mov rdi, rax
        mov esi, r14d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_46]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        test r14d, r14d
        mov edx, 3303044
        mov eax, 1184274
        cmove edx, eax
        mov edi, 456
        mov esi, ebx
        mov rcx, r15
        call draw_text
vmode_LBB0_78:
        push 12
        pop rdi
        push 76
        pop rsi
        mov edx, 546
        push 24
        pop rcx
        mov r8d, 14348026
        call box
        push 16
        pop rbx
        mov edi, ebx
        push 80
        pop r14
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_47]
        call draw_text
        mov edi, 262
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_48]
        call draw_text
        mov edi, 412
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_49]
        call draw_text
        push 108
        pop rdi
        lea rsi, [vmode_L_str_50]
        lea rdx, [rbp - 3472]
        mov ecx, r13d
        push 1
        pop r14
        mov r8d, r14d
        call percentile
        mov edi, 134
        lea rsi, [vmode_L_str_51]
        lea rdx, [rbp - 3216]
        mov ecx, r13d
        mov r8d, r14d
        call percentile
        mov edi, 160
        lea rsi, [vmode_L_str_52]
        lea rdx, [rbp - 2960]
        mov ecx, dword[rbp - 100]
        push 2
        pop r8
        call percentile
        mov edi, 186
        lea rsi, [vmode_L_str_53]
        lea rdx, [rbp - 2192]
        mov rcx, qword[rbp - 144]
        mov r8d, r14d
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_54]
        lea rdx, [rbp - 2704]
        mov ecx, dword[rbp - 104]
        mov r8d, r14d
        call percentile
        mov rdi, r15
        lea rsi, [vmode_L_str_55]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 84]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_56]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 128]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_57]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 56]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_58]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 112]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_59]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 116]
        call number
        mov edi, ebx
        mov esi, 236
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov rdi, r15
        lea rsi, [vmode_L_str_60]
        call append
        mov esi, dword[stats+16]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_61]
        call append
        cmp dword[rbp - 96], 0
        je vmode_LBB0_119
        mov rdi, rax
        mov esi, dword[rbp - 48]
        call number
        jmp vmode_LBB0_120
vmode_LBB0_80:
        mov rcx, qword[stats+3136]
        cmp rcx, 64
        push 64
        pop rax
        cmovb rax, rcx
        mov qword[rbp - 128], rax
        sub rcx, rax
        mov qword[rbp - 152], rcx
        xor ebx, ebx
        mov dword[rbp - 60], 0
        xor ecx, ecx
        xor eax, eax
        mov dword[rbp - 48], 0
        xor r13d, r13d
        mov dword[rbp - 84], 0
        mov dword[rbp - 52], 0
        lea rdi, [stats]
vmode_LBB0_81:
        mov qword[rbp - 96], rcx
        mov qword[rbp - 80], rax
        cmp qword[rbp - 128], rbx
        je vmode_LBB0_89
        mov rax, qword[rbp - 152]
        add eax, ebx
        and eax, 63
        imul r14, rax, 56
        mov r12, qword[r14 + rdi + 3152]
        mov rdi, r12
        call tenths
        mov dword[rbp + 4*rbx - 1856], eax
        lea rax, [stats]
        mov dword[rbp - 56], r13d
        mov r13, qword[r14 + rax + 3160]
        mov rdi, r13
        call tenths
        mov dword[rbp + 4*rbx - 464], eax
        lea rax, [stats]
        mov r15, qword[r14 + rax + 3168]
        mov rdi, r15
        call tenths
        mov dword[rbp + 4*rbx - 720], eax
        add r13, r12
        add r13, r15
        mov rdi, r13
        mov r13d, dword[rbp - 56]
        call tenths
        lea rdi, [stats]
        mov dword[rbp + 4*rbx - 3984], eax
        mov r12d, dword[r14 + rdi + 3184]
        mov r15d, dword[r14 + rdi + 3188]
        mov eax, dword[rbp - 48]
        add eax, dword[r14 + rdi + 3192]
        mov dword[rbp - 48], eax
        mov eax, dword[r14 + rdi + 3196]
        cmp eax, 1
        sbb dword[rbp - 84], -1
        cmp eax, r13d
        cmova r13d, eax
        test r15, r15
        je vmode_LBB0_87
        lea rax, [r14 + rdi]
        add rax, 3144
        mov rcx, qword[rax + 32]
        mov rdx, qword[rbp - 72]
        sub rdx, rcx
        seta sil
        cmp rdx, 65
        setb dl
        and dl, sil
        cmp dl, 1
        jne vmode_LBB0_88
        and ecx, 63
        imul rcx, rcx, 48
        mov rdi, qword[rcx + rdi + 32]
        sub rdi, qword[rax]
        jb vmode_LBB0_86
        call tenths
        mov edx, dword[rbp - 60]
        mov ecx, edx
        inc edx
        mov dword[rbp - 60], edx
        mov dword[rbp + 4*rcx - 3728], eax
vmode_LBB0_86:
        lea rdi, [stats]
        jmp vmode_LBB0_88
vmode_LBB0_87:
        inc dword[rbp - 52]
vmode_LBB0_88:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
        add rcx, r12
        add rax, r15
        inc rbx
        jmp vmode_LBB0_81
vmode_LBB0_89:
        lea r14, [rbp - 1936]
        mov rdi, r14
        lea rsi, [vmode_L_str_69]
        call append
        mov rdi, rax
        mov r12, qword[rbp - 128]
        mov esi, r12d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_70]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 52]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_71]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 84]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_72]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        push 16
        pop rbx
        mov edi, ebx
        push 46
        pop rsi
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        push 12
        pop rdi
        push 76
        pop rsi
        mov edx, 546
        push 24
        pop rcx
        mov r8d, 14348026
        call box
        mov edi, ebx
        push 80
        pop r15
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_73]
        call draw_text
        mov edi, 262
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_48]
        call draw_text
        mov edi, 412
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_49]
        call draw_text
        push 108
        pop rdi
        lea rsi, [vmode_L_str_74]
        lea rdx, [rbp - 1856]
        mov ecx, r12d
        push 1
        pop r15
        mov r8d, r15d
        call percentile
        mov edi, 134
        lea rsi, [vmode_L_str_75]
        lea rdx, [rbp - 464]
        mov ecx, r12d
        mov r8d, r15d
        call percentile
        mov edi, 160
        lea rsi, [vmode_L_str_76]
        lea rdx, [rbp - 720]
        mov ecx, r12d
        mov r8d, r15d
        call percentile
        mov edi, 186
        lea rsi, [vmode_L_str_77]
        lea rdx, [rbp - 3984]
        mov ecx, r12d
        mov r8d, r15d
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_78]
        lea rdx, [rbp - 3728]
        mov r13d, dword[rbp - 60]
        mov ecx, r13d
        mov r8d, r15d
        call percentile
        mov rdi, r14
        lea rsi, [vmode_L_str_79]
        call append
        mov r15d, 1023
        mov rsi, qword[rbp - 96]
        add rsi, r15
        shr rsi, 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_80]
        call append
        mov rsi, qword[rbp - 80]
        add rsi, r15
        shr rsi, 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_81]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 48]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_67]
        call append
        mov edi, ebx
        mov esi, 242
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov rdi, r14
        lea rsi, [vmode_L_str_82]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_46]
        call append
        sub r12d, dword[rbp - 52]
        mov rdi, rax
        mov esi, r12d
        call number
        mov edi, ebx
        mov esi, 266
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov edi, ebx
        mov esi, 287
        mov edx, 1184274
        lea rcx, [vmode_L_str_83]
        call draw_text
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
        lea rcx, [vmode_L_str_84]
        jmp vmode_LBB0_75
vmode_LBB0_90:
        push 8
        pop rax
vmode_LBB0_91:
        cmp rax, 1056
        je vmode_LBB0_93
        and dword[rbp + rax - 1856], 0
        and qword[rbp + rax - 1864], 0
        add rax, 524
        jmp vmode_LBB0_91
vmode_LBB0_93:
        neg r12d
        xor r15d, r15d
        mov dword[rbp - 48], 0
vmode_LBB0_94:
        test r12d, r12d
        je vmode_LBB0_108
        lea eax, [rsi + r12]
        and eax, 63
        imul rax, rax, 48
        mov r14, qword[rax + rdx + 72]
        test r14b, 8
        je vmode_LBB0_97
        mov ecx, r14d
        shr ecx, 4
        and ecx, 1
        imul rcx, rcx, 524
        inc dword[rbp + rcx - 1856]
        cmp r14, 65536
        jae vmode_LBB0_99
vmode_LBB0_97:
        xor r14d, r14d
vmode_LBB0_98:
        inc r12d
        mov r15, r14
        jmp vmode_LBB0_94
vmode_LBB0_99:
        mov rbx, r12
        lea r12, [rax + rdx]
        add r12, 32
        shr r14, 16
        lea r13, [rcx + rbp]
        add r13, -1856
        mov rdi, r14
        call tenths
        mov ecx, dword[r13 + 4]
        lea edx, [rcx + 1]
        mov dword[r13 + 4], edx
        mov dword[r13 + 4*rcx + 12], eax
        mov rdi, qword[r12 + 24]
        test rdi, rdi
        sete al
        add rdi, r14
        setb cl
        or cl, al
        je vmode_LBB0_102
        xor r14d, r14d
vmode_LBB0_101:
        lea rdx, [stats]
        mov rsi, qword[rbp - 72]
        mov r12, rbx
        jmp vmode_LBB0_98
vmode_LBB0_102:
        call tenths
        mov ecx, dword[r13 + 8]
        lea edx, [rcx + 1]
        mov dword[r13 + 8], edx
        mov dword[r13 + 4*rcx + 268], eax
        add r14, qword[r12]
        mov eax, 0
        cmovae rax, r14
        test r15, r15
        je vmode_LBB0_107
        mov rdi, rax
        sub rdi, r15
        mov r12, rbx
        jbe vmode_LBB0_105
        call tenths
        mov edx, dword[rbp - 48]
        mov ecx, edx
        inc edx
        mov dword[rbp - 48], edx
        mov dword[rbp + 4*rcx - 464], eax
        jmp vmode_LBB0_106
vmode_LBB0_105:
        mov r14, rax
vmode_LBB0_106:
        lea rdx, [stats]
        mov rsi, qword[rbp - 72]
        jmp vmode_LBB0_98
vmode_LBB0_107:
        mov r14, rax
        jmp vmode_LBB0_101
vmode_LBB0_108:
        lea rdi, [rbp - 720]
        lea rsi, [vmode_L_str_85]
        call append
        lea r14, [rbp - 1852]
        xor r15d, r15d
vmode_LBB0_109:
        test r15, r15
        je vmode_LBB0_112
        cmp r15, 2
        je vmode_LBB0_113
        mov rdi, rax
        lea rsi, [vmode_L_str_86]
        call append
vmode_LBB0_112:
        mov esi, dword[r14]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_46]
        call append
        mov esi, dword[r14 - 4]
        mov rdi, rax
        call number
        inc r15
        add r14, 524
        jmp vmode_LBB0_109
vmode_LBB0_113:
        push 16
        pop r15
        mov edi, r15d
        push 46
        pop rsi
        mov edx, 1184274
        lea r12, [rbp - 720]
        mov rcx, r12
        call draw_text
        push 12
        pop rdi
        push 76
        pop rsi
        mov edx, 546
        push 24
        pop rcx
        mov r8d, 14348026
        call box
        mov edi, r15d
        push 80
        pop r14
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_87]
        call draw_text
        mov edi, 262
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_48]
        call draw_text
        mov edi, 412
        mov esi, r14d
        mov edx, 3303044
        lea rcx, [vmode_L_str_49]
        call draw_text
        mov ecx, dword[rbp - 1852]
        push 108
        pop rdi
        lea rsi, [vmode_L_str_88]
        lea rdx, [rbp - 1844]
        push 1
        pop r13
        mov r8d, r13d
        call percentile
        mov ecx, dword[rbp - 1328]
        mov edi, 134
        lea rsi, [vmode_L_str_89]
        lea rdx, [rbp - 1320]
        mov r8d, r13d
        call percentile
        mov ecx, dword[rbp - 1848]
        mov edi, 160
        lea rsi, [vmode_L_str_90]
        lea rdx, [rbp - 1588]
        push 2
        pop r14
        mov r8d, r14d
        call percentile
        mov ecx, dword[rbp - 1324]
        mov edi, 186
        lea rsi, [vmode_L_str_91]
        lea rdx, [rbp - 1064]
        mov r8d, r14d
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_92]
        lea rdx, [rbp - 464]
        mov ebx, dword[rbp - 48]
        mov ecx, ebx
        mov r8d, r13d
        call percentile
        mov rdi, r12
        lea rsi, [vmode_L_str_93]
        call append
        mov esi, dword[rbp - 1848]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_86]
        call append
        mov esi, dword[rbp - 1324]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_94]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov edi, r15d
        mov esi, 242
        mov edx, 1184274
        mov rcx, r12
        call draw_text
        mov rax, qword[stats+3104]
        mov rdx, -4294967296
        lea rcx, [rax + rdx]
        inc rdx
        cmp rcx, rdx
        setb cl
        mov rbx, qword[stats+3112]
        cmp rbx, rax
        seta al
        or al, cl
        jne vmode_LBB0_115
        mov rcx, qword[stats+3120]
        test rcx, rcx
        sete dl
        mov rax, qword[stats+3128]
        cmp rax, rcx
        seta sil
        or sil, dl
        je vmode_LBB0_130
vmode_LBB0_115:
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 266
        mov edx, 1184274
        lea rcx, [vmode_L_str_99]
        jmp vmode_LBB0_134
vmode_LBB0_116:
        cmp ebx, 3
        mov ecx, 14869736
        cmove ecx, r15d
        lea r8, [vmode_L_str_113]
        lea rax, [vmode_L_str_112]
        cmove r8, rax
        mov edi, 336
        mov esi, 134
        mov edx, 216
        call button
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_114]
        call draw_text
        mov rbx, qword[display_info]
        bt ebx, 12
        jb vmode_LBB0_128
        mov edi, 336
        mov esi, 188
        mov edx, 1184274
        lea rcx, [vmode_L_str_129]
        jmp vmode_LBB0_153
vmode_LBB0_118:
        mov edi, ebx
        mov esi, 250
        mov edx, 128
        mov ecx, 14348026
        lea r8, [vmode_L_str_21]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_22]
        call button
        mov rdi, r14
        lea rsi, [vmode_L_str_23]
        call append
        mov rdi, rax
        mov rax, qword[display_info+16]
        add rax, 99
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_24]
        call append
        mov edi, ebx
        mov esi, 298
        mov edx, 3303044
        mov rcx, r14
        jmp vmode_LBB0_144
vmode_LBB0_119:
        mov rdi, rax
        lea rsi, [vmode_L_str_62]
        call append
vmode_LBB0_120:
        mov rdi, rax
        lea rsi, [vmode_L_str_63]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 80]
        call number
        push 16
        pop rdi
        mov esi, 258
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov rdi, r15
        lea rsi, [vmode_L_str_64]
        call append
        mov rdi, rax
        mov esi, r12d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_46]
        call append
        mov rdi, rax
        mov rbx, qword[rbp - 144]
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_65]
        call append
        test ebx, ebx
        je vmode_LBB0_122
        dec ebx
        mov esi, dword[rbp + 4*rbx - 2192]
        mov rdi, rax
        call millis
        jmp vmode_LBB0_123
vmode_LBB0_122:
        mov rdi, rax
        lea rsi, [vmode_L_str_62]
        call append
vmode_LBB0_123:
        mov rdi, rax
        lea rsi, [vmode_L_str_66]
        call append
        mov rbx, rax
        mov esi, dword[rbp - 108]
        test esi, esi
        je vmode_LBB0_125
        lea rdi, [rbp - 2448]
        call sorted_p95
        mov rdi, rbx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_67]
        jmp vmode_LBB0_126
vmode_LBB0_125:
        mov rdi, rbx
        lea rsi, [vmode_L_str_62]
vmode_LBB0_126:
        call append
        test r12d, r12d
        mov edx, 11942471
        mov eax, 1184274
        cmove edx, eax
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 284
        lea rcx, [rbp - 800]
        call draw_text
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
        lea rcx, [vmode_L_str_68]
        jmp vmode_LBB0_75
vmode_LBB0_127:
        lea rcx, [vmode_L_str_131]
        call draw_text
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_132]
        jmp vmode_LBB0_153
vmode_LBB0_128:
        bt ebx, 19
        mov ecx, 14348026
        mov eax, 14869736
        cmovae ecx, eax
        lea r8, [vmode_L_str_117]
        lea rax, [vmode_L_str_118]
        cmovae r8, rax
        bt ebx, 20
        lea rax, [vmode_L_str_116]
        cmovb r8, rax
        bt ebx, 21
        lea rax, [vmode_L_str_115]
        cmovb r8, rax
        mov edi, 336
        mov esi, 184
        mov edx, 216
        call button
        mov eax, ebx
        not eax
        test eax, 67633152
        jne vmode_LBB0_145
        mov edi, 336
        mov esi, 210
        mov edx, 3303044
        lea rcx, [vmode_L_str_119]
        jmp vmode_LBB0_151
vmode_LBB0_130:
        mov rdx, 18446744073709552
vmode_LBB0_131:
        cmp rcx, rdx
        jb vmode_LBB0_133
        shr rcx, 1
        shr rax, 1
        jmp vmode_LBB0_131
vmode_LBB0_133:
        imul rax, rax, 1000
        xor edx, edx
        div rcx
        mov r14, rax
        lea r15, [rbp - 720]
        mov rdi, r15
        lea rsi, [vmode_L_str_95]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_46]
        call append
        mov esi, dword[stats+3104]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_96]
        call append
        mov rdi, rax
        mov eax, r14d
        xor edx, edx
        push 10
        pop rcx
        div ecx
        mov ebx, edx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_97]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_98]
        call append
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 266
        mov edx, 3303044
        mov rcx, r15
vmode_LBB0_134:
        call draw_text
        mov edi, ebx
        mov esi, 287
        mov edx, 1184274
        lea rcx, [vmode_L_str_100]
        call draw_text
        cmp dword[have_uploads], 0
        lea rcx, [vmode_L_str_101]
        lea rax, [vmode_L_str_102]
        cmove rcx, rax
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
vmode_LBB0_75:
        call draw_text
vmode_LBB0_190:
        mov edi, 570
        mov esi, 342
        call present
vmode_LBB0_191:
        cmp qword[test_deadline], 0
        push 1
        pop rdx
        push 40
        pop rax
        cmove rdx, rax
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov r15, qword[display_info]
        lea rdi, [display_info]
        call query_display
        mov qword[scanout], rax
        test rbx, rbx
        je vmode_LBB0_197
        mov rax, -9223372036854775792
        test rbx, rax
        jne vmode_LBB0_326
        test bl, 1
        je vmode_LBB0_214
        movzx r13d, byte[display_info]
        call key_event
        mov r14d, eax
        test r14w, r14w
        js vmode_LBB0_214
        mov r12d, r14d
        shr r12d, 8
        mov eax, r12d
        xor eax, 87
        mov ecx, r13d
        xor ecx, 2
        or ecx, eax
        jne vmode_LBB0_199
        and dword[sampled], 0
        and dword[paths], 0
        xor byte[timing], 1
        jmp vmode_LBB0_214
vmode_LBB0_197:
        mov r14b, 1
        cmp dword[timing], 0
        jne vmode_LBB0_4
        cmp qword[test_deadline], 0
        setne al
        cmp r15, qword[display_info]
        sete r14b
        and r14b, al
        jmp vmode_LBB0_4
vmode_LBB0_199:
        movzx r15d, r14b
        cmp dword[timing], 0
        je vmode_LBB0_203
        cmp r12d, 15
        je vmode_LBB0_211
        cmp r12d, 1
        jne vmode_LBB0_212
        and dword[timing], 0
        jmp vmode_LBB0_212
vmode_LBB0_203:
        cmp r12d, 88
        je vmode_LBB0_242
        cmp r12d, 48
        je vmode_LBB0_239
        cmp r12d, 1
        jne vmode_LBB0_243
        test byte[display_info+1], 4
        je vmode_LBB0_326
        push 3
vmode_LBB0_208:
        pop rdi
        xor esi, esi
        jmp vmode_LBB0_210
vmode_LBB0_211:
        call next_page
vmode_LBB0_212:
        cmp r12d, 57
        setne al
        cmp r15d, 32
        setne cl
        test al, cl
        jne vmode_LBB0_214
        and dword[sampled], 0
        jmp vmode_LBB0_214
vmode_LBB0_135:
        test rbx, rbx
        sete cl
        cmp eax, 48
        sete dl
        test cl, dl
        push 2
        pop r12
        jne vmode_LBB0_259
vmode_LBB0_136:
        cmp rbx, 3
        jg vmode_LBB0_265
        cmp eax, 47
        ja vmode_LBB0_265
        lea ecx, [rax - 24]
        xor esi, esi
        xor edi, edi
        cmp eax, 24
        setae sil
        setb dil
        cmovb ecx, eax
        xor r8d, r8d
        cmp ecx, 20
        setb r8b
        shl r8d, 8
        add edi, edi
        add esi, esi
        mov r9d, 1023
        xor r10d, r10d
        mov r11d, 256
vmode_LBB0_139:
        cmp r10, 1024
        je vmode_LBB0_141
        cmp r10, 256
        mov eax, r8d
        cmovb eax, r10d
        test ecx, ecx
        cmovne eax, r8d
        cmp r10, 768
        mov edx, eax
        cmovae edx, r9d
        cmp ecx, 19
        cmovne edx, eax
        mov eax, r10d
        and eax, 62
        lea r13, [test_step.wave]
        movsx eax, word[rax + r13]
        imul eax, edx
        cdq
        idiv r11d
        lea rdx, [rsi + 4*r10]
        lea r13, [samples]
        mov word[r13 + rdx], ax
        lea rax, [rdi + 4*r10]
        and word[r13 + rax], 0
        inc r10
        dec r9d
        jmp vmode_LBB0_139
vmode_LBB0_141:
        mov ecx, 4096
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [samples]
        mov r8, r12
        call native_call
        cmp rax, 4096
        jne vmode_LBB0_267
        inc rbx
        mov eax, dword[sent]
        inc eax
        mov dword[sent], eax
        jmp vmode_LBB0_136
vmode_LBB0_143:
        push 16
        pop rdi
        mov esi, 254
        mov edx, 1184274
        lea rcx, [vmode_L_str_25]
vmode_LBB0_144:
        call draw_text
        jmp vmode_LBB0_182
vmode_LBB0_145:
        test ebx, 17301504
        je vmode_LBB0_152
        lea rcx, [vmode_L_str_120]
        test ebx, 16777216
        mov edx, 11942471
        mov eax, 3303044
        cmove edx, eax
        jne vmode_LBB0_150
        bt ebx, 25
        lea rcx, [vmode_L_str_121]
        jb vmode_LBB0_150
        bt ebx, 23
        lea rcx, [vmode_L_str_122]
        jb vmode_LBB0_150
        bt ebx, 22
        lea rcx, [vmode_L_str_123]
        lea rax, [vmode_L_str_124]
        cmovae rcx, rax
vmode_LBB0_150:
        mov edi, 336
        mov esi, 210
vmode_LBB0_151:
        call draw_text
vmode_LBB0_152:
        bt dword[display_info], 18
        lea rcx, [vmode_L_str_125]
        lea rax, [vmode_L_str_126]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 256
        mov edx, 3303044
        call draw_text
        bt dword[display_info], 17
        lea rcx, [vmode_L_str_127]
        lea rax, [vmode_L_str_128]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 230
        mov edx, 3303044
vmode_LBB0_153:
        call draw_text
vmode_LBB0_154:
        test byte[display_info+1], 16
        jne vmode_LBB0_156
        xor r14d, r14d
        push 13
        pop rdi
        jmp vmode_LBB0_166
vmode_LBB0_156:
        lea rdi, [rbp - 720]
        call query_dp_link
        test rax, rax
        push 13
        pop rdi
        js vmode_LBB0_165
        mov r15, rax
        mov r12, qword[rbp - 720]
        mov r13d, r12d
        mov ebx, 255
        and r13d, ebx
        mov eax, r12d
        shr eax, 8
        and eax, ebx
        mov dword[rbp - 48], eax
        mov r14d, r12d
        shr r14d, 16
        and r14d, ebx
        lea rdi, [rbp - 1856]
        lea rsi, [vmode_L_str_133]
        call append
        dec r13d
        mov ecx, r12d
        add cl, 65
        cmp r13d, 3
        movzx ecx, cl
        push 63
        pop r13
        cmovae ecx, r13d
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [vmode_L_str_134]
        call append
        mov ecx, r12d
        shr ecx, 24
        add cl, 65
        cmp r12d, 436207616
        movzx ecx, cl
        cmovae ecx, r13d
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [vmode_L_str_135]
        call append
        mov rdi, rax
        mov esi, r14d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_136]
        call append
        mov r13, qword[rbp - 720]
        mov r14, r13
        shr r14, 48
        and r14d, ebx
        mov qword[rbp - 72], r13
        mov rcx, -72057594037927936
        and r13, rcx
        mov rcx, 72057594037927936
        cmp r13, rcx
        jne vmode_LBB0_159
        mov r12, qword[rbp - 72]
        shr r12, 32
        movzx ebx, r12b
        mov rdi, rax
        lea rsi, [vmode_L_str_137]
        call append
        dec ebx
        add r12b, 65
        cmp ebx, 3
        movzx ecx, r12b
        push 63
        pop rdx
        cmovae ecx, edx
        mov byte[rax], cl
        mov byte[rax + 1], 0
vmode_LBB0_159:
        mov rax, 72057594037927936
        cmp r13, rax
        sete byte[rbp - 80]
        push 16
        pop rdi
        mov esi, 138
        mov edx, 3303044
        lea r12, [rbp - 1856]
        mov rcx, r12
        call draw_text
        mov rdi, r12
        lea rsi, [vmode_L_str_138]
        call append
        mov rdi, rax
        mov rax, r15
        xor edx, edx
        mov ebx, 1000
        div rbx
        mov esi, eax
        call number
        mov rdi, rax
        mov byte[rax], 46
        mov rax, r15
        xor edx, edx
        push 100
        pop rcx
        div rcx
        xor edx, edx
        push 10
        pop rsi
        div rsi
        or dl, 48
        mov byte[rdi + 1], dl
        mov rax, r15
        xor edx, edx
        div rsi
        mov rcx, rdx
        xor edx, edx
        div rsi
        or dl, 48
        mov byte[rdi + 2], dl
        or cl, 48
        mov byte[rdi + 3], cl
        add rdi, 4
        lea rsi, [vmode_L_str_139]
        call append
        push 16
        pop rdi
        mov esi, 164
        mov edx, 1184274
        mov rcx, r12
        call draw_text
        mov rdi, r12
        lea rsi, [vmode_L_str_140]
        call append
        mov rdi, rax
        mov rax, qword[rbp - 712]
        xor edx, edx
        div rbx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_141]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 48]
        call number
        test r14d, r14d
        setne cl
        and cl, byte[rbp - 80]
        cmp cl, 1
        jne vmode_LBB0_161
        mov rdi, rax
        lea rsi, [vmode_L_str_142]
        call append
        mov rdi, rax
        mov esi, r14d
        call number
vmode_LBB0_161:
        push 16
        pop rdi
        mov esi, 190
        mov edx, 1184274
        lea rcx, [rbp - 1856]
        call draw_text
        mov rdx, qword[rbp - 704]
        mov eax, edx
        and eax, 7
        mov esi, edx
        shr esi, 3
        and esi, 7
        lea rcx, [vmode_L_str_151]
        cmp esi, 1
        je vmode_LBB0_164
        mov r8, qword[rbp - 72]
        shr r8, 40
        mov rcx, 72057594037927936
        cmp r13, rcx
        sete cl
        test r8b, r8b
        setne dil
        and dil, cl
        movzx ecx, r8b
        cmp rcx, 9
        setb r8b
        and r8b, dil
        cmp r8b, 1
        jne vmode_LBB0_233
        lea rdx, [draw_dp_link.faults]
        mov rcx, qword[rdx + 8*rcx]
vmode_LBB0_164:
        xor eax, 7
        lea edx, [rsi - 2]
        cmp edx, 4
        mov edx, 11942471
        mov edi, 1184274
        cmovb edx, edi
        or eax, esi
        mov eax, 3303044
        cmove edx, eax
        push 16
        pop r14
        mov edi, r14d
        mov esi, 216
        call draw_text
        lea r15, [rbp - 1856]
        mov rdi, r15
        lea rsi, [vmode_L_str_162]
        call append
        mov esi, dword[rbp - 700]
        mov rdi, rax
        call number
        mov edi, r14d
        mov esi, 242
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        push 13
        pop rdi
vmode_LBB0_165:
        mov r14b, byte[display_info+1]
        and r14b, 16
        shr r14b, 4
vmode_LBB0_166:
        mov esi, 220
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15d, eax
        shr r15d, 11
        and r15d, 31
        test rax, rax
        mov ecx, 0
        cmovs r15d, ecx
        test r15d, r15d
        setne cl
        or cl, r14b
        cmp cl, 1
        jne vmode_LBB0_182
        test rax, rax
        js vmode_LBB0_169
        movzx ebx, al
        jmp vmode_LBB0_170
vmode_LBB0_169:
        mov esi, 220
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
vmode_LBB0_170:
        lea rcx, [vmode_L_str_184]
        test rbx, rbx
        je vmode_LBB0_178
        cmp rbx, 1
        je vmode_LBB0_175
        cmp rbx, 2
        je vmode_LBB0_176
        cmp rbx, 3
        jne vmode_LBB0_177
        lea rcx, [vmode_L_str_187]
        jmp vmode_LBB0_178
vmode_LBB0_175:
        lea rcx, [vmode_L_str_185]
        jmp vmode_LBB0_178
vmode_LBB0_176:
        lea rcx, [vmode_L_str_186]
        jmp vmode_LBB0_178
vmode_LBB0_177:
        cmp rbx, 4
        lea rcx, [vmode_L_str_189]
        lea rax, [vmode_L_str_188]
        cmove rcx, rax
vmode_LBB0_178:
        lea eax, [r15 - 1]
        cmp eax, 20
        ja vmode_LBB0_180
        lea r12, [rbp - 1856]
        mov rdi, r12
        lea rsi, [vmode_L_str_190]
        call append
        mov ecx, r15d
        lea rdx, [draw_dp_audio.reasons]
        mov rsi, qword[rdx + 8*rcx]
        mov rdi, rax
        call append
        mov rcx, r12
vmode_LBB0_180:
        cmp rbx, 4
        mov edx, 11942471
        mov eax, 1184274
        cmovl edx, eax
        test r14b, r14b
        mov eax, 11942471
        cmove edx, eax
        cmp rbx, 3
        mov eax, 3303044
        cmove edx, eax
        push 16
        pop rdi
        mov esi, 268
        call draw_text
        test r14b, r14b
        je vmode_LBB0_182
        cmp qword[test_deadline], 0
        mov ecx, 14348026
        mov eax, 14869736
        cmove ecx, eax
        mov r8, qword[test_label]
        test r8, r8
        lea rax, [vmode_L_str_191]
        cmove r8, rax
        push 16
        pop rdi
        mov esi, 289
        mov edx, 320
        call button
vmode_LBB0_182:
        cmp qword[scanout], 0
        jle vmode_LBB0_190
        push 13
        pop rdi
        push 94
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test byte[display_info+1], 2
        jne vmode_LBB0_186
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea r15, [rbp - 464]
        mov rdi, r15
        lea rsi, [vmode_L_str_30]
        call append
        movzx esi, r14w
        shr r14d, 16
        mov rdi, rax
        mov edx, r14d
        call size_text
        mov edi, 368
        mov esi, 294
        mov edx, 194
        mov ecx, 14869736
        mov r8, r15
        call button
        bt dword[display_info], 11
        mov ecx, 14348026
        mov eax, 14869736
        cmovae ecx, eax
        lea r8, [vmode_L_str_31]
        lea rax, [vmode_L_str_32]
        cmovae r8, rax
        push 16
        pop rdi
        mov esi, 316
        mov edx, 320
        call button
        cmp qword[outcome], -2
        jne vmode_LBB0_186
        mov edi, 346
        mov esi, 320
        mov edx, 11942471
        lea rcx, [vmode_L_str_33]
        call draw_text
vmode_LBB0_186:
        test rbx, rbx
        jle vmode_LBB0_190
        cmp rbx, qword[scanout]
        je vmode_LBB0_190
        lea r14, [rbp - 464]
        mov rdi, r14
        lea rsi, [vmode_L_str_34]
        call append
        movzx esi, bx
        shr ebx, 16
        mov rdi, rax
        mov edx, ebx
        call size_text
        mov edi, 336
        mov esi, 210
        mov edx, 3303044
        mov rcx, r14
        call draw_text
        test byte[display_info+1], 2
        jne vmode_LBB0_190
        mov edi, 336
        mov esi, 250
        mov edx, 216
        mov ecx, 14869736
        lea r8, [vmode_L_str_35]
        call button
        jmp vmode_LBB0_190
vmode_LBB0_233:
        lea rcx, [vmode_L_str_152]
        cmp esi, 2
        je vmode_LBB0_164
        cmp esi, 3
        je vmode_LBB0_283
        cmp esi, 4
        je vmode_LBB0_285
        cmp esi, 5
        je vmode_LBB0_284
        cmp esi, 6
        jne vmode_LBB0_286
        lea rcx, [vmode_L_str_156]
        jmp vmode_LBB0_164
vmode_LBB0_239:
        mov rax, qword[display_info]
        mov ecx, eax
        and ecx, 67633152
        cmp ecx, 524288
        jne vmode_LBB0_243
        xor esi, esi
        bt eax, 22
        setae sil
        push 13
        jmp vmode_LBB0_241
vmode_LBB0_242:
        mov rax, qword[display_info]
        bt eax, 12
        jb vmode_LBB0_264
vmode_LBB0_243:
        cmp r13d, 2
        jne vmode_LBB0_250
        mov eax, r12d
        or eax, 8
        cmp eax, 335
        jne vmode_LBB0_250
        call viewport
        test eax, eax
        jne vmode_LBB0_252
        xor esi, esi
        cmp r12d, 335
        jne vmode_LBB0_249
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_214
        mov rsi, rax
        shr esi, 16
        inc esi
vmode_LBB0_249:
        push 17
        pop rdi
        jmp vmode_LBB0_210
vmode_LBB0_250:
        lea eax, [r12 - 67]
        cmp eax, 1
        ja vmode_LBB0_252
        xor edi, edi
        cmp r12d, 67
        sete dil
        xor edi, 3
        call toggle_viewport
        jmp vmode_LBB0_214
vmode_LBB0_252:
        cmp r12d, 62
        je vmode_LBB0_278
        cmp r12d, 63
        je vmode_LBB0_272
        cmp r12d, 64
        je vmode_LBB0_276
        cmp r12d, 65
        je vmode_LBB0_274
        cmp r12d, 66
        jne vmode_LBB0_280
        test byte[display_info+1], 16
        je vmode_LBB0_280
        call start_test
        jmp vmode_LBB0_214
vmode_LBB0_259:
        and qword[test_deadline], 0
        lea rax, [vmode_L_str_3]
        jmp vmode_LBB0_266
vmode_LBB0_264:
        xor esi, esi
        bt eax, 19
        setae sil
        push 12
vmode_LBB0_241:
        pop rdi
vmode_LBB0_210:
        call change
vmode_LBB0_214:
        xor r14d, r14d
        test bl, 2
        je vmode_LBB0_4
        call click_event
        mov ebx, eax
        movzx r15d, bx
        cmp dword[timing], 0
        je vmode_LBB0_218
        lea eax, [r15 - 378]
        cmp eax, 174
        setae al
        add ebx, -655360
        cmp ebx, 1572864
        setae cl
        or cl, al
        je vmode_LBB0_308
        cmp ebx, 1572864
        setae al
        add r15d, -186
        cmp r15d, 176
        setae cl
        xor r14d, r14d
        or cl, al
        jne vmode_LBB0_4
        jmp vmode_LBB0_310
vmode_LBB0_218:
        mov r12, qword[display_info]
        movzx r13d, r12b
        lea eax, [rbx - 786432]
        cmp eax, 1572863
        ja vmode_LBB0_221
        cmp r13d, 2
        jne vmode_LBB0_221
        lea eax, [r15 - 176]
        cmp eax, 143
        jbe vmode_LBB0_309
vmode_LBB0_221:
        lea r14d, [r15 - 336]
        cmp r14d, 215
        ja vmode_LBB0_227
        call viewport
        test eax, eax
        js vmode_LBB0_227
        lea eax, [rbx - 2621440]
        cmp eax, 1572863
        jbe vmode_LBB0_313
        bt r12d, 12
        setae al
        lea ecx, [rbx - 12058624]
        cmp ecx, 1572864
        setae cl
        or cl, al
        je vmode_LBB0_316
        mov eax, r12d
        and eax, 67633152
        cmp eax, 524288
        setne al
        lea ecx, [rbx - 13631488]
        cmp ecx, 1310720
        setae cl
        or cl, al
        je vmode_LBB0_318
        lea eax, [rbx - 8781824]
        cmp eax, 1572863
        jbe vmode_LBB0_321
vmode_LBB0_227:
        lea ecx, [r15 - 16]
        lea eax, [rbx - 18939904]
        cmp eax, 1572863
        ja vmode_LBB0_230
        mov eax, r12d
        and eax, 4096
        je vmode_LBB0_230
        cmp ecx, 319
        jbe vmode_LBB0_311
vmode_LBB0_230:
        cmp ecx, 320
        setae al
        lea edx, [rbx - 20709376]
        cmp edx, 1572864
        setae dl
        or dl, al
        mov eax, r12d
        shr eax, 9
        and eax, 1
        or al, dl
        je vmode_LBB0_312
        lea eax, [rbx - 19267584]
        cmp eax, 1572864
        setb al
        lea edx, [r15 - 368]
        cmp edx, 194
        setb dl
        and dl, al
        cmp dl, 1
        jne vmode_LBB0_260
        xor r14d, r14d
        bt r12d, 9
        jb vmode_LBB0_4
        jmp vmode_LBB0_317
vmode_LBB0_260:
        mov edx, r12d
        shr edx, 9
        and edx, 1
        cmp r14d, 216
        setae sil
        lea eax, [rbx - 16384000]
        cmp eax, 1572864
        setae dil
        or dil, sil
        xor r14d, r14d
        or dil, dl
        jne vmode_LBB0_268
        push 13
        pop rdi
        push 94
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[scanout]
        test rax, rax
        jle vmode_LBB0_4
        cmp rax, rcx
        je vmode_LBB0_4
        xor r14d, r14d
        push 5
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_4
vmode_LBB0_265:
        mov eax, eax
        sub rax, rbx
        cmp rax, 24
        lea rax, [vmode_L_str_6]
        lea rcx, [vmode_L_str_5]
        cmovl rax, rcx
vmode_LBB0_266:
        mov qword[test_label], rax
        jmp vmode_LBB0_15
vmode_LBB0_267:
        lea rdi, [vmode_L_str_4]
        jmp vmode_LBB0_14
vmode_LBB0_268:
        cmp r13d, 1
        jne vmode_LBB0_4
        cmp eax, 1572863
        ja vmode_LBB0_292
        cmp ecx, 127
        jbe vmode_LBB0_322
        add r15d, -158
        xor r14d, r14d
        cmp r15d, 127
        ja vmode_LBB0_4
        jmp vmode_LBB0_323
vmode_LBB0_272:
        test byte[display_info+1], 2
        jne vmode_LBB0_280
        call cycle_desktop
        jmp vmode_LBB0_214
vmode_LBB0_274:
        test byte[display_info+1], 16
        je vmode_LBB0_280
        xor edi, edi
        call stop_test
        mov esi, 220
        push 13
        pop r14
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        push 2
        pop rdx
        sbb rdx, 0
        mov esi, 220
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp vmode_LBB0_214
vmode_LBB0_276:
        test byte[display_info+1], 2
        jne vmode_LBB0_280
        call match_output
        jmp vmode_LBB0_214
vmode_LBB0_278:
        test byte[display_info+1], 2
        jne vmode_LBB0_280
        push 5
        jmp vmode_LBB0_208
vmode_LBB0_280:
        cmp r13d, 1
        jne vmode_LBB0_214
        and r14d, -41216
        cmp r14d, 7168
        jne vmode_LBB0_290
        call primary
        jmp vmode_LBB0_214
vmode_LBB0_283:
        lea rcx, [vmode_L_str_153]
        jmp vmode_LBB0_164
vmode_LBB0_284:
        lea rcx, [vmode_L_str_155]
        jmp vmode_LBB0_164
vmode_LBB0_285:
        lea rcx, [vmode_L_str_154]
        jmp vmode_LBB0_164
vmode_LBB0_286:
        lea rcx, [vmode_L_str_157]
        test dl, 1
        je vmode_LBB0_164
        lea rcx, [vmode_L_str_158]
        test dl, 2
        je vmode_LBB0_164
        lea rcx, [vmode_L_str_159]
        test dl, 4
        je vmode_LBB0_164
        test dl, 64
        lea rcx, [vmode_L_str_160]
        lea rdx, [vmode_L_str_161]
        cmove rcx, rdx
        jmp vmode_LBB0_164
vmode_LBB0_290:
        cmp r12d, 61
        jne vmode_LBB0_296
        call secondary
        jmp vmode_LBB0_214
vmode_LBB0_292:
        mov eax, ebx
        shr eax, 16
        shr r12d, 9
        and r12d, 1
        cmp r15d, 16
        setb dl
        xor r14d, r14d
        or dl, r12b
        jne vmode_LBB0_4
        lea edx, [rbx - 5505024]
        cmp edx, 6553600
        setb dl
        cmp r15d, 553
        setb sil
        and sil, dl
        cmp sil, 1
        jne vmode_LBB0_300
        add eax, -84
        xor edx, edx
        push 38
        pop rsi
        div esi
        mov edi, edx
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        mov cx, 183
        div cx
        xor r14d, r14d
        cmp edi, 23
        ja vmode_LBB0_4
        cmp dx, 170
        ja vmode_LBB0_4
        jmp vmode_LBB0_324
vmode_LBB0_296:
        test byte[display_info+1], 2
        jne vmode_LBB0_214
        cmp r12d, 14
        je vmode_LBB0_302
        cmp r12d, 15
        jne vmode_LBB0_303
        xor byte[focus_axis], 1
        mov byte[replace_field], 1
        jmp vmode_LBB0_214
vmode_LBB0_300:
        add ebx, -13500416
        xor r14d, r14d
        cmp ebx, 1572863
        ja vmode_LBB0_4
        lea eax, [r15 - 70]
        cmp eax, 84
        setb al
        lea ecx, [r15 - 232]
        cmp ecx, 84
        setb cl
        or cl, al
        xor r14d, r14d
        cmp cl, 1
        jne vmode_LBB0_4
        jmp vmode_LBB0_325
vmode_LBB0_302:
        mov ecx, dword[focus_axis]
        lea rsi, [dimensions]
        mov eax, dword[rsi + 4*rcx]
        xor edx, edx
        push 10
        pop rdi
        div edi
        mov dword[rsi + 4*rcx], eax
        mov byte[replace_field], 0
        jmp vmode_LBB0_214
vmode_LBB0_303:
        add r15d, -48
        cmp r15d, 9
        ja vmode_LBB0_214
        mov eax, dword[focus_axis]
        xor ecx, ecx
        cmp byte[replace_field], 0
        jne vmode_LBB0_306
        lea rcx, [dimensions]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 999
        ja vmode_LBB0_307
vmode_LBB0_306:
        imul ecx, ecx, 10
        add ecx, r15d
        lea rdx, [dimensions]
        mov dword[rdx + 4*rax], ecx
vmode_LBB0_307:
        mov byte[replace_field], 0
        and qword[outcome], 0
        jmp vmode_LBB0_214
vmode_LBB0_308:
        and dword[timing], 0
        jmp vmode_LBB0_3
vmode_LBB0_309:
        and dword[sampled], 0
        and dword[paths], 0
        mov dword[timing], 1
        jmp vmode_LBB0_3
vmode_LBB0_310:
        call next_page
        jmp vmode_LBB0_3
vmode_LBB0_311:
        call start_test
        jmp vmode_LBB0_3
vmode_LBB0_312:
        call match_output
        jmp vmode_LBB0_3
vmode_LBB0_313:
        push 2
vmode_LBB0_314:
        pop rdi
        call toggle_viewport
        jmp vmode_LBB0_3
vmode_LBB0_316:
        xor esi, esi
        bt r12d, 19
        setae sil
        push 12
        jmp vmode_LBB0_319
vmode_LBB0_317:
        call cycle_desktop
        jmp vmode_LBB0_3
vmode_LBB0_318:
        xor esi, esi
        bt r12d, 22
        setae sil
        push 13
vmode_LBB0_319:
        pop rdi
        call change
        jmp vmode_LBB0_3
vmode_LBB0_321:
        push 3
        jmp vmode_LBB0_314
vmode_LBB0_322:
        call primary
        jmp vmode_LBB0_3
vmode_LBB0_323:
        call secondary
        jmp vmode_LBB0_3
vmode_LBB0_324:
        lea ecx, [rsi + 2*rsi]
        movzx eax, ax
        add eax, ecx
        lea rcx, [presets]
        mov rax, qword[rcx + 8*rax]
        mov qword[dimensions], rax
        and qword[outcome], 0
        jmp vmode_LBB0_3
vmode_LBB0_325:
        xor eax, eax
        cmp r15d, 232
        setae al
        mov dword[focus_axis], eax
        jmp vmode_LBB0_2
vmode_LBB0_326:
        xor ebx, ebx
        xor edi, edi
        call stop_test
        test byte[display_info+1], 4
        je vmode_LBB0_329
        push 3
        pop rdi
        xor ebx, ebx
        xor esi, esi
        call change
        jmp vmode_LBB0_329
vmode_LBB0_328:
        push 1
        pop rbx
vmode_LBB0_329:
        mov eax, ebx
        add rsp, 3944
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stop_test:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp qword[test_deadline], 0
        je vmode_LBB1_3
        cmp dword[sent], 0
        je vmode_LBB1_3
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vmode_LBB1_3:
        and qword[test_deadline], 0
        mov qword[test_label], rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
change:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov ecx, esi
        push 13
        pop rdi
        push 94
        pop rsi
        xor r8d, r8d
        call native_call
        mov qword[outcome], rax
        lea rdi, [display_info]
        call query_display
        mov qword[scanout], rax
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 570
        lea r9, [pixels]
vmode_LBB3_1:
        mov r10, rax
        cmp esi, ecx
        jae vmode_LBB3_5
        jmp vmode_LBB3_2
vmode_LBB3_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
vmode_LBB3_2:
        cmp r10, rdx
        jb vmode_LBB3_4
        inc esi
        add rdi, 570
        jmp vmode_LBB3_1
vmode_LBB3_5:
        pop rbp
        ret
size_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        call number
        lea rsi, [vmode_L_str_105]
        mov rdi, rax
        call append
        mov rdi, rax
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp number
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
vmode_LBB5_1:
        mov cl, byte[rsi]
        test cl, cl
        je vmode_LBB5_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp vmode_LBB5_1
vmode_LBB5_3:
        mov byte[rax], 0
        pop rbp
        ret
viewport:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        cmp qword[scanout], 0
        setle cl
        mov edx, eax
        and edx, 8447
        cmp edx, 8194
        setne dl
        or dl, cl
        je vmode_LBB6_2
        push -1
        pop rax
        jmp vmode_LBB6_3
vmode_LBB6_2:
        mov ecx, eax
        shr ecx, 14
        and ecx, 3
        mov edx, ecx
        xor edx, 3
        and eax, 65536
        or eax, edx
        push -1
        pop rax
        cmovne eax, ecx
vmode_LBB6_3:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
vmode_LBB7_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja vmode_LBB7_1
        mov ecx, ecx
        mov rax, rcx
vmode_LBB7_3:
        sub rax, 1
        jb vmode_LBB7_5
        mov cl, byte[rbp + rcx - 11]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp vmode_LBB7_3
vmode_LBB7_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 10
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, r8
        mov r8d, ecx
        mov r14d, esi
        mov r15d, edi
        push 24
        pop rcx
        call box
        add r15d, 8
        add r14d, 4
        mov edi, r15d
        mov esi, r14d
        mov edx, 1184274
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
tenths:
        push rbp
        mov rbp, rsp
        mov eax, 999999
        mov rcx, 1844674407370955
        cmp rdi, rcx
        ja vmode_LBB9_2
        imul rax, rdi, 10000
        mov rcx, qword[stats+24]
        xor edx, edx
        div rcx
        inc rcx
        shr rcx, 1
        cmp rdx, rcx
        sbb rax, -1
        mov ecx, 999999
        cmp rax, rcx
        cmovae rax, rcx
vmode_LBB9_2:
        pop rbp
        ret
millis:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, esi
        push 10
        pop rcx
        xor edx, edx
        div ecx
        mov ebx, edx
        mov esi, eax
        call number
        mov byte[rax], 46
        or bl, 48
        mov byte[rax + 1], bl
        lea rdi, [rax + 2]
        lea rsi, [vmode_L_str_103]
        add rsp, 8
        pop rbx
        pop rbp
        jmp append
percentile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, r8d
        mov r15d, ecx
        mov r13, rdx
        mov rcx, rsi
        mov ebx, edi
        push 16
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        test r15d, r15d
        je vmode_LBB11_2
        mov rdi, r13
        mov esi, r15d
        call sorted_p95
        mov r12d, eax
        dec r15d
        shr r15d, 1
        mov esi, dword[r13 + 4*r15]
        lea r15, [rbp - 80]
        mov rdi, r15
        call millis
        mov edi, 262
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov rdi, r15
        mov esi, r12d
        call millis
        mov edi, r14d
        imul rdi, qword[stats+8]
        call tenths
        cmp r12d, eax
        mov eax, 11942471
        mov edx, 3303044
        cmova edx, eax
        mov edi, 412
        mov esi, ebx
        mov rcx, r15
        call draw_text
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vmode_LBB11_2:
        lea rcx, [vmode_L_str_104]
        mov edi, 262
        mov esi, ebx
        mov edx, 1184274
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
sorted_p95:
        push rbp
        mov rbp, rsp
        mov eax, esi
        push 1
        pop rcx
vmode_LBB12_1:
        cmp rcx, rax
        je vmode_LBB12_7
        mov edx, dword[rdi + 4*rcx]
        mov r8, rcx
vmode_LBB12_3:
        test r8, r8
        je vmode_LBB12_6
        lea r9d, [r8 - 1]
        mov r9d, dword[rdi + 4*r9]
        cmp r9d, edx
        jbe vmode_LBB12_6
        mov dword[rdi + 4*r8], r9d
        dec r8
        jmp vmode_LBB12_3
vmode_LBB12_6:
        mov r8d, r8d
        mov dword[rdi + 4*r8], edx
        inc rcx
        jmp vmode_LBB12_1
vmode_LBB12_7:
        imul eax, esi, 95
        dec eax
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov eax, dword[rdi + 4*rax]
        pop rbp
        ret
next_page:
        push rbp
        mov rbp, rsp
        mov eax, dword[paths]
        inc eax
        cmp dword[have_uploads], 1
        push 3
        pop rcx
        sbb ecx, 0
        xor edx, edx
        cmp eax, ecx
        cmovne edx, eax
        mov dword[paths], edx
        pop rbp
        ret
toggle_viewport:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call viewport
        cmp ebx, 3
        jne vmode_LBB14_3
        test eax, eax
        setns cl
        test byte[display_info+2], cl
        jne vmode_LBB14_2
vmode_LBB14_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
vmode_LBB14_3:
        test eax, eax
        js vmode_LBB14_4
vmode_LBB14_2:
        xor esi, esi
        cmp eax, ebx
        cmovne esi, ebx
        push 10
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp change
start_test:
        cmp qword[test_deadline], 0
        je vmode_LBB15_1
        xor edi, edi
        jmp stop_test
vmode_LBB15_1:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 80
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec rax
        mov ecx, 4294967294
        cmp rax, rcx
        ja vmode_LBB15_2
        push 13
        pop rdi
        mov esi, 220
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 4
        jl vmode_LBB15_5
        push 13
        pop rdi
        push 2
        pop rdx
        mov esi, 220
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp vmode_LBB15_6
vmode_LBB15_2:
        lea rax, [vmode_L_str_192]
        jmp vmode_LBB15_9
vmode_LBB15_5:
        cmp rax, 3
        je vmode_LBB15_8
vmode_LBB15_6:
        push 13
        pop rdi
        push 1
        pop rdx
        mov esi, 220
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB15_7
vmode_LBB15_8:
        and dword[sent], 0
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, 6000000000
        add rcx, rax
        mov qword[test_deadline], rcx
        lea rax, [vmode_L_str_194]
        jmp vmode_LBB15_9
vmode_LBB15_7:
        lea rax, [vmode_L_str_193]
vmode_LBB15_9:
        mov qword[test_label], rax
        pop rbp
        ret
match_output:
        push rbp
        mov rbp, rsp
        bt dword[display_info], 11
        push 6
        pop rdi
        sbb edi, -1
        xor esi, esi
        pop rbp
        jmp change
cycle_desktop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 39322400
        cmp eax, ecx
        mov esi, 31458080
        cmovne esi, ebx
        cmp eax, 50332672
        cmove esi, ecx
        push 6
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp change
primary:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB18_5
        bt eax, 9
        jb vmode_LBB18_4
        mov eax, dword[dimensions]
        test eax, eax
        sete cl
        mov esi, dword[dimensions+4]
        test esi, esi
        sete dl
        or dl, cl
        cmp dl, 1
        jne vmode_LBB18_7
        or qword[outcome], -1
vmode_LBB18_4:
        pop rbp
        ret
vmode_LBB18_5:
        push 2
        pop rdi
        xor esi, esi
vmode_LBB18_6:
        pop rbp
        jmp change
vmode_LBB18_7:
        shl esi, 16
        or esi, eax
        push 1
        pop rdi
        jmp vmode_LBB18_6
secondary:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB19_3
        bt eax, 9
        jb vmode_LBB19_6
        push 1
        jmp vmode_LBB19_4
vmode_LBB19_3:
        push 3
vmode_LBB19_4:
        pop rdi
        xor esi, esi
        pop rbp
        jmp change
vmode_LBB19_6:
        pop rbp
        ret
vmode_L_str:
        db 86,105,100,101,111,32,77,111,100,101,0
vmode_L_str_1:
        db 70,56,32,32,67,104,101,99,107,32,68,80,32,97,117,100,105,111,32,97,110,100,32,114,101,116,114,121,0
vmode_L_str_2:
        db 70,56,32,32,65,117,100,105,111,32,98,117,115,121,32,111,114,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_3:
        db 70,56,32,32,82,101,112,101,97,116,32,108,101,102,116,32,47,32,114,105,103,104,116,32,116,101,115,116,0
        align 16
test_step.wave:
        dw 0
        dw 799
        dw 1567
        dw 2276
        dw 2896
        dw 3406
        dw 3784
        dw 4017
        dw 4096
        dw 4017
        dw 3784
        dw 3406
        dw 2896
        dw 2276
        dw 1567
        dw 799
        dw 0
        dw 64737
        dw 63969
        dw 63260
        dw 62640
        dw 62130
        dw 61752
        dw 61519
        dw 61440
        dw 61519
        dw 61752
        dw 62130
        dw 62640
        dw 63260
        dw 63969
        dw 64737
vmode_L_str_4:
        db 70,56,32,32,80,108,97,121,98,97,99,107,32,102,97,105,108,101,100,0
vmode_L_str_5:
        db 70,56,32,32,76,101,102,116,32,40,99,97,110,99,101,108,41,0
vmode_L_str_6:
        db 70,56,32,32,82,105,103,104,116,32,40,99,97,110,99,101,108,41,0
vmode_L_str_7:
        db 78,111,32,97,99,116,105,118,101,32,100,105,115,112,108,97,121,32,115,117,114,102,97,99,101,46,0
vmode_L_str_8:
        db 86,105,114,116,73,79,32,71,80,85,0
vmode_L_str_9:
        db 85,69,70,73,32,71,79,80,0
vmode_L_str_10:
        db 67,117,114,114,101,110,116,58,32,0
vmode_L_str_11:
        db 70,105,114,109,119,97,114,101,32,115,101,108,101,99,116,115,32,116,104,101,32,111,117,116,112,117,116,32,109,111,100,101,32,97,116,32,98,111,111,116,46,0
vmode_L_str_12:
        db 66,111,116,116,111,109,32,0
vmode_L_str_13:
        db 32,32,69,110,100,58,32,117,115,101,32,112,111,105,110,116,101,114,32,32,72,111,109,101,58,32,114,101,115,101,116,0
vmode_L_str_14:
        db 67,116,114,108,43,65,108,116,43,70,57,32,99,121,99,108,101,115,32,70,105,116,44,32,70,105,108,108,32,97,110,100,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_15:
        db 70,49,49,32,32,84,105,109,105,110,103,0
vmode_L_str_16:
        db 77,97,110,117,97,108,32,115,105,122,101,0
vmode_L_str_17:
        db 70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_18:
        db 72,111,115,116,58,32,0
        align 16
presets:
        dd 800
        dd 600
        dd 1024
        dd 768
        dd 1280
        dd 800
        dd 1600
        dd 900
        dd 1920
        dd 1080
        dd 2048
        dd 1536
        dd 2560
        dd 1440
        dd 3840
        dd 2160
        dd 4096
        dd 3072
vmode_L_str_19:
        db 87,105,100,116,104,0
vmode_L_str_20:
        db 72,101,105,103,104,116,0
vmode_L_str_21:
        db 75,101,101,112,0
vmode_L_str_22:
        db 82,101,118,101,114,116,0
vmode_L_str_23:
        db 82,101,118,101,114,116,105,110,103,32,105,110,32,0
vmode_L_str_24:
        db 32,115,0
vmode_L_str_25:
        db 65,110,111,116,104,101,114,32,119,105,110,100,111,119,32,105,115,32,112,114,101,118,105,101,119,105,110,103,32,97,32,109,111,100,101,46,0
vmode_L_str_26:
        db 80,114,101,118,105,101,119,0
vmode_L_str_27:
        db 70,50,32,80,114,101,118,105,101,119,32,32,32,70,51,32,70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_28:
        db 69,110,116,101,114,32,97,32,115,105,122,101,32,102,114,111,109,32,51,50,48,32,120,32,50,52,48,32,116,111,32,52,48,57,54,32,120,32,51,48,55,50,46,0
vmode_L_str_29:
        db 84,104,101,32,100,105,115,112,108,97,121,32,99,111,117,108,100,32,110,111,116,32,115,119,105,116,99,104,32,109,111,100,101,115,46,0
vmode_L_str_30:
        db 70,53,32,68,101,115,107,116,111,112,58,32,0
vmode_L_str_31:
        db 70,54,32,82,101,115,116,111,114,101,32,49,48,50,52,32,120,32,55,54,56,32,100,101,115,107,116,111,112,0
vmode_L_str_32:
        db 70,54,32,77,97,116,99,104,32,100,101,115,107,116,111,112,32,116,111,32,111,117,116,112,117,116,0
vmode_L_str_33:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
vmode_L_str_34:
        db 65,114,101,97,58,32,0
vmode_L_str_35:
        db 70,52,32,67,108,101,97,114,32,115,99,114,101,101,110,32,108,105,109,105,116,115,0
vmode_L_str_36:
        db 71,79,80,32,102,114,97,109,101,32,116,105,109,105,110,103,0
vmode_L_str_37:
        db 70,49,49,32,47,32,69,115,99,32,32,32,66,97,99,107,0
vmode_L_str_38:
        db 84,97,98,32,32,70,108,105,112,32,112,97,116,104,115,0
vmode_L_str_39:
        db 84,97,98,32,32,85,112,108,111,97,100,115,0
vmode_L_str_40:
        db 84,97,98,32,32,83,117,109,109,97,114,121,0
vmode_L_str_41:
        db 78,111,32,99,97,108,105,98,114,97,116,101,100,32,71,79,80,32,115,97,109,112,108,101,115,32,97,118,97,105,108,97,98,108,101,46,0
vmode_L_str_42:
        db 66,117,100,103,101,116,32,0
vmode_L_str_43:
        db 32,32,32,32,32,70,114,97,109,101,115,32,0
vmode_L_str_44:
        db 32,32,32,32,32,68,114,97,103,32,115,97,109,112,108,101,115,32,0
vmode_L_str_45:
        db 65,86,88,50,32,0
vmode_L_str_46:
        db 47,0
vmode_L_str_47:
        db 67,80,85,32,116,105,109,105,110,103,115,0
vmode_L_str_48:
        db 77,101,100,105,97,110,0
vmode_L_str_49:
        db 57,53,116,104,32,112,99,116,0
vmode_L_str_50:
        db 67,111,109,112,111,115,105,116,105,111,110,0
vmode_L_str_51:
        db 70,114,97,109,101,98,117,102,102,101,114,32,115,117,98,109,105,116,0
vmode_L_str_52:
        db 68,114,97,103,32,115,97,109,112,108,101,32,116,111,32,115,117,98,109,105,116,0
vmode_L_str_53:
        db 68,114,97,103,32,102,114,97,109,101,32,105,110,116,101,114,118,97,108,0
vmode_L_str_54:
        db 83,117,98,109,105,116,32,116,111,32,102,108,105,112,32,111,98,115,101,114,118,101,100,0
vmode_L_str_55:
        db 80,97,114,116,105,97,108,32,0
vmode_L_str_56:
        db 32,32,32,32,32,80,105,112,101,32,112,97,99,101,100,32,0
vmode_L_str_57:
        db 32,32,32,32,32,87,97,116,99,104,100,111,103,32,0
vmode_L_str_58:
        db 32,32,32,67,80,85,32,99,111,112,121,32,0
vmode_L_str_59:
        db 32,32,32,71,80,85,32,0
vmode_L_str_60:
        db 68,101,102,101,114,114,101,100,32,0
vmode_L_str_61:
        db 32,32,32,32,80,101,97,107,32,104,101,108,112,101,114,115,32,32,32,67,111,109,112,111,115,101,32,0
vmode_L_str_62:
        db 45,45,0
vmode_L_str_63:
        db 32,32,32,79,117,116,112,117,116,32,0
vmode_L_str_64:
        db 68,114,97,103,32,62,49,46,53,120,32,0
vmode_L_str_65:
        db 32,32,32,77,97,120,32,0
vmode_L_str_66:
        db 32,32,32,87,111,114,107,32,80,57,53,32,0
vmode_L_str_67:
        db 32,75,105,66,0
vmode_L_str_68:
        db 83,112,97,99,101,58,32,115,97,109,112,108,101,32,32,32,32,70,108,105,112,32,105,110,99,108,117,100,101,115,32,112,111,108,108,105,110,103,44,32,101,120,99,108,117,100,101,115,32,112,97,110,101,108,32,114,101,115,112,111,110,115,101,46,0
vmode_L_str_69:
        db 67,97,108,108,115,32,0
vmode_L_str_70:
        db 32,32,32,32,78,111,32,119,114,105,116,101,115,32,0
vmode_L_str_71:
        db 32,32,32,32,80,97,114,97,108,108,101,108,32,0
vmode_L_str_72:
        db 32,32,32,32,80,101,97,107,32,104,101,108,112,101,114,115,32,0
vmode_L_str_73:
        db 87,105,110,100,111,119,32,117,112,108,111,97,100,115,0
vmode_L_str_74:
        db 80,97,103,101,32,118,97,108,105,100,97,116,105,111,110,0
vmode_L_str_75:
        db 67,111,109,112,97,114,101,32,97,110,100,32,99,111,112,121,0
vmode_L_str_76:
        db 68,97,109,97,103,101,32,116,114,97,99,107,105,110,103,0
vmode_L_str_77:
        db 84,111,116,97,108,32,117,112,108,111,97,100,0
vmode_L_str_78:
        db 87,114,105,116,101,32,116,111,32,110,101,120,116,32,115,117,98,109,105,116,0
vmode_L_str_79:
        db 73,110,112,117,116,32,0
vmode_L_str_80:
        db 32,75,105,66,32,32,32,87,114,111,116,101,32,0
vmode_L_str_81:
        db 32,75,105,66,32,32,32,66,117,108,107,32,0
vmode_L_str_82:
        db 78,101,120,116,32,115,117,98,109,105,116,32,112,97,105,114,115,32,0
vmode_L_str_83:
        db 78,101,120,116,32,115,117,98,109,105,116,32,109,97,121,32,105,110,99,108,117,100,101,32,111,116,104,101,114,32,119,105,110,100,111,119,115,32,111,114,32,115,107,105,112,32,104,105,100,100,101,110,32,112,105,120,101,108,115,46,0
vmode_L_str_84:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,115,117,109,109,97,114,121,32,32,32,32,82,101,100,32,101,120,99,101,101,100,115,32,111,110,101,32,102,114,97,109,101,46,0
vmode_L_str_85:
        db 67,111,110,102,105,114,109,101,100,32,47,32,115,117,98,109,105,116,116,101,100,32,32,32,32,67,80,85,32,0
vmode_L_str_86:
        db 32,32,32,32,71,80,85,32,0
vmode_L_str_87:
        db 70,108,105,112,32,111,98,115,101,114,118,101,100,0
vmode_L_str_88:
        db 67,80,85,32,115,117,98,109,105,116,32,116,111,32,102,108,105,112,0
vmode_L_str_89:
        db 71,80,85,32,115,117,98,109,105,116,32,116,111,32,102,108,105,112,0
vmode_L_str_90:
        db 67,80,85,32,100,114,97,103,32,115,97,109,112,108,101,32,116,111,32,102,108,105,112,0
vmode_L_str_91:
        db 71,80,85,32,100,114,97,103,32,115,97,109,112,108,101,32,116,111,32,102,108,105,112,0
vmode_L_str_92:
        db 68,114,97,103,32,102,108,105,112,32,105,110,116,101,114,118,97,108,0
vmode_L_str_93:
        db 67,111,110,102,105,114,109,101,100,32,100,114,97,103,115,32,32,32,32,67,80,85,32,0
vmode_L_str_94:
        db 32,32,32,32,73,110,116,101,114,118,97,108,115,32,0
vmode_L_str_95:
        db 76,97,115,116,32,100,114,97,103,32,32,32,82,101,117,115,101,32,0
vmode_L_str_96:
        db 32,32,32,83,107,105,112,112,101,100,32,0
vmode_L_str_97:
        db 46,0
vmode_L_str_98:
        db 37,32,111,102,32,98,121,116,101,115,0
vmode_L_str_99:
        db 76,97,115,116,32,100,114,97,103,32,32,32,78,111,32,116,105,108,101,100,32,99,108,105,101,110,116,32,100,97,116,97,0
vmode_L_str_100:
        db 82,101,100,32,62,50,32,102,114,97,109,101,115,32,100,114,97,103,44,32,62,49,32,111,116,104,101,114,46,32,73,110,99,108,117,100,101,115,32,112,111,108,108,105,110,103,44,32,101,120,99,108,117,100,101,115,32,112,97,110,101,108,46,0
vmode_L_str_101:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,117,112,108,111,97,100,115,32,32,32,32,70,49,50,32,102,111,114,32,102,108,105,112,115,32,105,110,32,86,77,79,68,69,0
vmode_L_str_102:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,115,117,109,109,97,114,121,32,32,32,32,70,49,50,32,102,111,114,32,102,108,105,112,115,32,105,110,32,86,77,79,68,69,0
vmode_L_str_103:
        db 32,109,115,0
vmode_L_str_104:
        db 78,111,32,115,97,109,112,108,101,115,0
vmode_L_str_105:
        db 32,120,32,0
vmode_L_str_106:
        db 86,105,101,119,58,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_107:
        db 86,105,101,119,58,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_108:
        db 86,105,101,119,58,32,70,105,108,108,0
vmode_L_str_109:
        db 86,105,101,119,58,32,70,105,116,0
vmode_L_str_110:
        db 70,57,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_111:
        db 70,57,32,32,83,104,111,119,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_112:
        db 70,49,48,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_113:
        db 70,49,48,32,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_114:
        db 79,110,108,121,32,116,104,101,32,116,97,115,107,98,97,114,32,109,111,118,101,115,46,0
vmode_L_str_115:
        db 70,49,50,32,32,70,108,105,112,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_116:
        db 70,49,50,32,32,70,108,105,112,32,108,105,118,101,32,47,32,79,102,102,0
vmode_L_str_117:
        db 70,49,50,32,32,70,108,105,112,32,97,114,109,101,100,32,47,32,79,102,102,0
vmode_L_str_118:
        db 70,49,50,32,32,84,114,121,32,112,97,103,101,32,102,108,105,112,115,0
vmode_L_str_119:
        db 67,80,85,32,99,111,112,121,32,111,110,108,121,0
vmode_L_str_120:
        db 71,80,85,32,99,111,112,121,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_121:
        db 66,32,32,68,117,97,108,32,71,80,85,32,99,111,112,121,32,47,32,79,102,102,0
vmode_L_str_122:
        db 66,32,32,71,80,85,32,99,111,112,121,32,108,105,118,101,32,47,32,79,102,102,0
vmode_L_str_123:
        db 66,32,32,84,101,115,116,105,110,103,32,71,80,85,32,99,111,112,121,0
vmode_L_str_124:
        db 66,32,32,84,114,121,32,71,80,85,32,99,111,112,121,0
vmode_L_str_125:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,80,65,84,32,87,67,0
vmode_L_str_126:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,100,101,102,97,117,108,116,0
vmode_L_str_127:
        db 67,117,114,115,111,114,58,32,73,110,116,101,108,32,104,97,114,100,119,97,114,101,0
vmode_L_str_128:
        db 67,117,114,115,111,114,58,32,115,111,102,116,119,97,114,101,0
vmode_L_str_129:
        db 78,111,32,98,108,97,99,107,32,98,111,114,100,101,114,115,46,0
vmode_L_str_130:
        db 53,37,32,109,97,114,103,105,110,32,111,110,32,101,97,99,104,32,101,100,103,101,0
vmode_L_str_131:
        db 84,97,115,107,98,97,114,32,111,102,102,32,115,99,114,101,101,110,63,0
vmode_L_str_132:
        db 80,114,101,115,115,32,70,57,32,102,111,114,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_133:
        db 73,110,116,101,108,32,68,80,45,0
vmode_L_str_134:
        db 32,32,32,80,105,112,101,32,0
vmode_L_str_135:
        db 32,32,32,0
vmode_L_str_136:
        db 32,98,112,99,0
vmode_L_str_137:
        db 32,32,32,65,85,88,32,0
vmode_L_str_138:
        db 82,101,102,114,101,115,104,58,32,0
vmode_L_str_139:
        db 32,72,122,0
vmode_L_str_140:
        db 76,105,110,107,58,32,0
vmode_L_str_141:
        db 32,77,72,122,32,120,0
vmode_L_str_142:
        db 32,32,32,82,101,116,114,121,32,0
        align 16
draw_dp_link.faults:
        dq 0
        dq vmode_L_str_143
        dq vmode_L_str_144
        dq vmode_L_str_145
        dq vmode_L_str_146
        dq vmode_L_str_147
        dq vmode_L_str_148
        dq vmode_L_str_149
        dq vmode_L_str_150
vmode_L_str_143:
        db 78,111,32,65,85,88,32,114,111,117,116,101,0
vmode_L_str_144:
        db 65,85,88,32,98,117,115,121,0
vmode_L_str_145:
        db 65,85,88,32,116,105,109,101,111,117,116,0
vmode_L_str_146:
        db 65,85,88,32,114,101,99,101,105,118,101,32,101,114,114,111,114,0
vmode_L_str_147:
        db 65,85,88,32,100,101,102,101,114,32,108,105,109,105,116,0
vmode_L_str_148:
        db 65,85,88,32,114,101,113,117,101,115,116,32,114,101,106,101,99,116,101,100,0
vmode_L_str_149:
        db 73,110,118,97,108,105,100,32,68,80,67,68,32,114,101,115,112,111,110,115,101,0
vmode_L_str_150:
        db 65,85,88,32,99,111,110,116,114,111,108,108,101,114,32,115,116,97,108,108,101,100,0
vmode_L_str_151:
        db 68,105,115,112,108,97,121,80,111,114,116,32,100,105,115,99,111,110,110,101,99,116,101,100,0
vmode_L_str_152:
        db 67,104,101,99,107,105,110,103,32,114,101,99,101,105,118,101,114,0
vmode_L_str_153:
        db 82,101,99,111,118,101,114,105,110,103,32,108,105,110,107,32,99,108,111,99,107,0
vmode_L_str_154:
        db 69,113,117,97,108,105,122,105,110,103,32,108,97,110,101,115,0
vmode_L_str_155:
        db 86,101,114,105,102,121,105,110,103,32,108,105,110,107,0
vmode_L_str_156:
        db 76,105,110,107,32,114,101,99,111,118,101,114,121,32,102,97,105,108,101,100,0
vmode_L_str_157:
        db 82,101,99,101,105,118,101,114,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_158:
        db 76,105,110,107,32,99,111,110,102,105,103,117,114,97,116,105,111,110,32,109,105,115,109,97,116,99,104,0
vmode_L_str_159:
        db 76,97,110,101,115,32,117,110,108,111,99,107,101,100,32,111,114,32,109,105,115,97,108,105,103,110,101,100,0
vmode_L_str_160:
        db 76,105,110,107,32,114,101,116,114,97,105,110,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_161:
        db 76,105,110,107,32,109,97,116,99,104,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_162:
        db 70,114,97,109,101,32,99,111,117,110,116,101,114,58,32,0
        align 16
draw_dp_audio.reasons:
        dq 0
        dq vmode_L_str_163
        dq vmode_L_str_164
        dq vmode_L_str_165
        dq vmode_L_str_166
        dq vmode_L_str_167
        dq vmode_L_str_168
        dq vmode_L_str_169
        dq vmode_L_str_170
        dq vmode_L_str_171
        dq vmode_L_str_172
        dq vmode_L_str_173
        dq vmode_L_str_174
        dq vmode_L_str_175
        dq vmode_L_str_176
        dq vmode_L_str_177
        dq vmode_L_str_178
        dq vmode_L_str_179
        dq vmode_L_str_180
        dq vmode_L_str_181
        dq vmode_L_str_182
        dq vmode_L_str_183
vmode_L_str_163:
        db 100,105,115,112,108,97,121,32,112,97,116,104,32,105,110,97,99,116,105,118,101,0
vmode_L_str_164:
        db 112,111,119,101,114,32,119,101,108,108,32,111,102,102,0
vmode_L_str_165:
        db 114,101,103,105,115,116,101,114,115,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_166:
        db 108,105,110,107,32,116,114,97,105,110,105,110,103,0
vmode_L_str_167:
        db 72,80,68,32,108,111,119,0
vmode_L_str_168:
        db 68,80,67,68,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_169:
        db 108,105,110,107,32,99,111,110,102,105,103,32,109,105,115,109,97,116,99,104,0
vmode_L_str_170:
        db 108,97,110,101,115,32,110,111,116,32,108,111,99,107,101,100,0
vmode_L_str_171:
        db 108,105,110,107,32,99,104,97,110,103,101,100,0
vmode_L_str_172:
        db 114,101,97,100,105,110,103,32,69,68,73,68,0
vmode_L_str_173:
        db 69,68,73,68,32,114,101,97,100,32,102,97,105,108,101,100,0
vmode_L_str_174:
        db 102,114,97,109,101,32,99,111,117,110,116,101,114,32,115,116,117,99,107,0
vmode_L_str_175:
        db 110,111,32,100,105,115,112,108,97,121,32,99,111,100,101,99,0
vmode_L_str_176:
        db 117,110,115,117,112,112,111,114,116,101,100,32,99,111,100,101,99,32,73,68,0
vmode_L_str_177:
        db 99,111,100,101,99,32,112,111,119,101,114,32,102,97,105,108,101,100,0
vmode_L_str_178:
        db 99,111,100,101,99,32,114,111,117,116,101,32,102,97,105,108,101,100,0
vmode_L_str_179:
        db 97,117,100,105,111,32,99,108,111,99,107,32,102,97,105,108,101,100,0
vmode_L_str_180:
        db 112,105,110,32,101,110,97,98,108,101,32,102,97,105,108,101,100,0
vmode_L_str_181:
        db 99,111,100,101,99,32,115,116,97,116,101,32,108,111,115,116,0
vmode_L_str_182:
        db 119,97,107,101,32,99,108,101,97,110,117,112,0
vmode_L_str_183:
        db 99,111,100,101,99,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_184:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,111,102,102,0
vmode_L_str_185:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,119,97,105,116,105,110,103,32,102,111,114,32,108,105,110,107,0
vmode_L_str_186:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,121,110,99,105,110,103,0
vmode_L_str_187:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,116,101,114,101,111,32,52,56,32,107,72,122,0
vmode_L_str_188:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,110,111,32,80,67,77,32,105,110,32,69,68,73,68,0
vmode_L_str_189:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,72,68,65,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_190:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,0
vmode_L_str_191:
        db 70,56,32,32,84,101,115,116,32,115,112,101,97,107,101,114,115,58,32,108,101,102,116,32,116,104,101,110,32,114,105,103,104,116,0
vmode_L_str_192:
        db 70,56,32,32,85,110,109,117,116,101,32,111,114,32,114,97,105,115,101,32,118,111,108,117,109,101,32,102,105,114,115,116,0
vmode_L_str_193:
        db 70,56,32,32,68,80,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_194:
        db 70,56,32,32,87,97,105,116,105,110,103,32,102,111,114,32,68,80,32,40,99,97,110,99,101,108,41,0
virtual at vmode_bss
        align 8
display_info:
        rb 24
        align 8
scanout:
        rb 8
        align 8
dimensions:
        rb 8
        align 4
replace_field:
        rb 1
        align 8
test_label:
        rb 8
        align 8
test_deadline:
        rb 8
        align 4
timing:
        rb 4
        align 4
sent:
        rb 4
        align 16
samples:
        rb 4096
        align 4
focus_axis:
        rb 4
        align 8
outcome:
        rb 8
        align 4
sampled:
        rb 4
        align 8
stats:
        rb 6736
        align 4
have_vectors:
        rb 4
        align 4
have_uploads:
        rb 4
        align 4
paths:
        rb 4
end virtual
