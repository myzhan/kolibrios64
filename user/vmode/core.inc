; Generated native x86-64 assembly.
vmode_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 3912
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 22413882
        mov ecx, 7078068
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_346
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
        mov qword[scanout], rax
        mov ecx, eax
        shr ecx, 16
        test rax, rax
        movzx eax, ax
        mov edx, 1024
        cmovg edx, eax
        mov dword[dimensions], edx
        mov eax, 768
        cmovg eax, ecx
        mov dword[dimensions+4], eax
        mov byte[replace_field], 1
vmode_LBB0_2:
        push 1
        pop r14
vmode_LBB0_3:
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
        je vmode_LBB0_7
        cmp dword[sent], 0
        jne vmode_LBB0_13
vmode_LBB0_7:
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
        je vmode_LBB0_138
        test eax, eax
        jne vmode_LBB0_138
vmode_LBB0_12:
        lea rdi, [vmode_L_str_2]
        jmp vmode_LBB0_14
vmode_LBB0_13:
        lea rdi, [vmode_L_str_1]
vmode_LBB0_14:
        call stop_test
vmode_LBB0_15:
        test r14d, r14d
        jne vmode_LBB0_17
        cmp r15, qword[test_label]
        je vmode_LBB0_193
vmode_LBB0_17:
        xor edi, edi
        xor esi, esi
        mov edx, 570
        mov ecx, 342
        mov r8d, 15790320
        call box
        cmp dword[timing], 0
        je vmode_LBB0_25
        push 16
        pop rdi
        push 14
        pop rsi
        mov edx, 3303044
        lea rcx, [vmode_L_str_34]
        call draw_text
        mov edi, 378
        push 10
        pop rsi
        mov edx, 174
        mov ecx, 14869736
        lea r8, [vmode_L_str_35]
        call button
        cmp dword[sampled], 0
        jne vmode_LBB0_50
        mov r8d, 6736
        push 13
        pop rbx
        mov rdi, rbx
        push 94
        pop r14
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
        je vmode_LBB0_47
        mov r8d, 6728
        mov rdi, rbx
        mov rsi, r14
        push 15
        pop rdx
        mov rcx, r15
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[have_uploads], ecx
        je vmode_LBB0_48
        cmp dword[paths], 2
        jne vmode_LBB0_23
        and dword[paths], 0
vmode_LBB0_23:
        mov r8d, 3136
        mov rdi, rbx
        mov rsi, r14
        push 14
        pop rdx
        lea r15, [stats]
        mov rcx, r15
        call native_call
        test rax, rax
        je vmode_LBB0_48
        xorps xmm0, xmm0
        movups dqword[stats+3120], xmm0
        movups dqword[stats+3104], xmm0
        mov r8d, 3104
        mov rdi, rbx
        mov rsi, r14
        push 11
        pop rdx
        mov rcx, r15
        call native_call
        jmp vmode_LBB0_49
vmode_LBB0_25:
        movzx ebx, byte[display_info]
        cmp qword[scanout], 0
        push 16
        pop rdi
        jle vmode_LBB0_27
        cmp ebx, 1
        lea rcx, [vmode_L_str_9]
        lea rax, [vmode_L_str_8]
        cmove rcx, rax
        mov esi, edi
        mov edx, 1184274
        mov r14d, edi
        call draw_text
        lea r15, [rbp - 512]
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
        jmp vmode_LBB0_28
vmode_LBB0_27:
        mov esi, edi
        mov edx, 11942471
        lea rcx, [vmode_L_str_7]
vmode_LBB0_28:
        call draw_text
        mov rax, qword[scanout]
        cmp ebx, 2
        jne vmode_LBB0_37
        test rax, rax
        jle vmode_LBB0_37
        push 16
        pop rbx
        mov edi, ebx
        push 78
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_11]
        call draw_text
        mov edi, ebx
        push 104
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_12]
        call draw_text
        mov edi, 176
        push 12
        pop rsi
        mov edx, 144
        mov ecx, 14869736
        lea r8, [vmode_L_str_13]
        call button
        call viewport
        test eax, eax
        mov r14d, 14348026
        js vmode_LBB0_152
        mov ebx, eax
        lea rcx, [vmode_L_str_104]
        cmp eax, 3
        je vmode_LBB0_34
        lea rcx, [vmode_L_str_105]
        cmp ebx, 2
        je vmode_LBB0_34
        cmp ebx, 1
        lea rcx, [vmode_L_str_107]
        lea rax, [vmode_L_str_106]
        cmove rcx, rax
vmode_LBB0_34:
        mov edi, 336
        push 16
        pop rsi
        mov edx, 3303044
        call draw_text
        cmp ebx, 2
        mov ecx, 14869736
        cmove ecx, r14d
        lea r8, [vmode_L_str_109]
        lea rax, [vmode_L_str_108]
        cmove r8, rax
        mov edi, 336
        push 40
        pop rsi
        mov edx, 216
        call button
        test byte[display_info+2], 1
        jne vmode_LBB0_122
        mov edi, 336
        mov esi, 138
        mov edx, 1184274
        cmp ebx, 2
        jne vmode_LBB0_133
        lea rcx, [vmode_L_str_128]
        jmp vmode_LBB0_151
vmode_LBB0_37:
        cmp ebx, 1
        jne vmode_LBB0_184
        test rax, rax
        jle vmode_LBB0_184
        bt dword[display_info], 8
        lea rcx, [vmode_L_str_14]
        lea rax, [vmode_L_str_15]
        cmovae rcx, rax
        mov edi, 296
        push 16
        pop rsi
        mov edx, 3303044
        call draw_text
        cmp qword[display_info+8], 0
        je vmode_LBB0_41
        lea rbx, [rbp - 512]
        mov rdi, rbx
        lea rsi, [vmode_L_str_16]
        call append
        mov rdx, qword[display_info+8]
        movzx esi, dx
        shr rdx, 16
        mov rdi, rax
        call size_text
        mov edi, 296
        push 44
        pop rsi
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
vmode_LBB0_41:
        push 16
        pop r13
        xor ebx, ebx
        lea r15, [rbp - 512]
vmode_LBB0_42:
        mov eax, ebx
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp rbx, 9
        je vmode_LBB0_44
        imul eax, eax, 549
        mov r14d, r13d
        sub r14d, eax
        lea rax, [presets]
        mov r15d, dword[rax + 8*rbx]
        mov r12d, dword[rax + 8*rbx + 4]
        lea rdi, [rbp - 512]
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
        lea r8, [rbp - 512]
        call button
        lea r15, [rbp - 512]
        inc rbx
        add r13d, 183
        jmp vmode_LBB0_42
vmode_LBB0_44:
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_17]
        call draw_text
        mov edi, 170
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_18]
        call draw_text
        mov esi, dword[dimensions]
        mov rdi, r15
        call number
        cmp dword[focus_axis], 0
        mov ecx, 16777215
        mov r14d, 14348026
        cmove ecx, r14d
        push 70
        pop rdi
        mov esi, 206
        push 84
        pop r12
        mov edx, r12d
        mov r8, r15
        call button
        mov esi, dword[dimensions+4]
        mov rdi, r15
        call number
        cmp dword[focus_axis], 1
        mov ecx, 16777215
        cmove ecx, r14d
        mov edi, 232
        mov esi, 206
        mov edx, r12d
        mov r8, r15
        call button
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB0_124
        bt eax, 9
        jb vmode_LBB0_141
        mov edi, ebx
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_24]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_15]
        call button
        mov rax, qword[outcome]
        test rax, rax
        lea rcx, [vmode_L_str_25]
        lea rdx, [vmode_L_str_27]
        cmovs rcx, rdx
        mov edx, 1184274
        mov esi, 11942471
        cmovs edx, esi
        cmp rax, -1
        lea rax, [vmode_L_str_26]
        cmove rcx, rax
        mov edi, ebx
        mov esi, 298
        jmp vmode_LBB0_142
vmode_LBB0_47:
        mov dword[have_uploads], 1
vmode_LBB0_48:
        xor eax, eax
vmode_LBB0_49:
        test rax, rax
        sete al
        cmp qword[stats], 0
        setne cl
        cmp qword[stats+24], 0
        setne dl
        and dl, cl
        cmp qword[stats+8], 0
        setne cl
        setns sil
        and cl, al
        and cl, dl
        and cl, sil
        movzx eax, cl
        push 2
        pop rcx
        sub ecx, eax
        mov dword[sampled], ecx
vmode_LBB0_50:
        mov eax, dword[paths]
        lea r8, [vmode_L_str_36]
        test eax, eax
        je vmode_LBB0_52
        cmp dword[have_uploads], 0
        lea rdx, [vmode_L_str_38]
        mov r8, rdx
        lea rcx, [vmode_L_str_37]
        cmovne r8, rcx
        cmp eax, 1
        cmovne r8, rdx
vmode_LBB0_52:
        mov edi, 186
        push 10
        pop rsi
        mov edx, 176
        mov ecx, 14348026
        call button
        cmp dword[sampled], 1
        jne vmode_LBB0_73
        mov rsi, qword[stats]
        cmp rsi, 64
        push 64
        pop rcx
        cmovb rcx, rsi
        mov eax, dword[paths]
        cmp eax, 2
        mov qword[rbp - 80], rsi
        je vmode_LBB0_79
        test eax, eax
        lea rdx, [stats]
        jne vmode_LBB0_89
        mov eax, dword[have_vectors]
        mov dword[rbp - 140], eax
        mov rax, qword[stats+6728]
        mov qword[rbp - 168], rax
        mov rax, qword[stats+8]
        mov qword[rbp - 160], rax
        shr rax, 1
        mov qword[rbp - 152], rax
        sub esi, ecx
        mov qword[rbp - 96], rcx
        shl rcx, 2
        mov qword[rbp - 176], rcx
        xor r8d, r8d
        mov dword[rbp - 56], 0
        mov dword[rbp - 60], 0
        xor eax, eax
        mov qword[rbp - 128], rax
        xor eax, eax
        mov dword[rbp - 120], 0
        xor r13d, r13d
        mov dword[rbp - 72], 0
        xor r14d, r14d
        mov dword[rbp - 100], 0
        mov dword[rbp - 88], 0
        mov dword[rbp - 104], 0
        mov dword[rbp - 112], 0
        mov dword[rbp - 108], 0
        xor ebx, ebx
        lea rdi, [rbp - 256]
vmode_LBB0_56:
        mov dword[rbp - 64], ebx
        mov dword[rbp - 52], eax
        cmp qword[rbp - 176], r8
        je vmode_LBB0_75
        mov dword[rbp - 136], r13d
        mov eax, esi
        and eax, 63
        imul r12, rax, 48
        xor r15d, r15d
        mov qword[rbp - 80], rsi
        mov rax, qword[rbp - 168]
        bt rax, rsi
        setb r15b
        mov eax, dword[rbp - 140]
        test eax, eax
        cmove r15d, eax
        mov rdi, qword[r12 + rdx + 40]
        mov qword[rbp - 48], r8
        call tenths
        mov rcx, qword[rbp - 48]
        mov dword[rbp + rcx - 3440], eax
        lea rax, [stats]
        mov rdi, qword[r12 + rax + 48]
        call tenths
        mov r8, qword[rbp - 48]
        lea rdx, [stats]
        mov dword[rbp + r8 - 3184], eax
        mov rbx, qword[r12 + rdx + 72]
        mov eax, ebx
        and eax, 3
        xor r10d, r10d
        cmp rax, 1
        sete cl
        xor r9d, r9d
        cmp rax, 2
        sete r11b
        bt ebx, 2
        mov edi, dword[rbp - 120]
        adc edi, 0
        test bl, 8
        mov dword[rbp - 120], edi
        mov byte[rbp - 84], cl
        je vmode_LBB0_59
        mov eax, ebx
        and eax, 16
        mov ecx, eax
        shr ecx, 4
        mov esi, dword[rbp - 112]
        add esi, ecx
        cmp rax, 1
        mov eax, dword[rbp - 108]
        adc eax, 0
        cmp rbx, 65536
        mov dword[rbp - 112], esi
        mov dword[rbp - 108], eax
        jae vmode_LBB0_60
vmode_LBB0_59:
        mov r13d, r14d
        jmp vmode_LBB0_61
vmode_LBB0_60:
        mov r13d, r14d
        mov rdi, rbx
        shr rdi, 16
        mov r14d, r11d
        call tenths
        mov r11d, r14d
        xor r10d, r10d
        xor r9d, r9d
        mov r8, qword[rbp - 48]
        lea rdx, [stats]
        mov esi, dword[rbp - 104]
        mov ecx, esi
        inc esi
        mov dword[rbp - 104], esi
        mov dword[rbp + 4*rcx - 2672], eax
vmode_LBB0_61:
        mov ecx, dword[rbp - 72]
        mov esi, dword[rbp - 56]
        mov r14d, ebx
        shr r14d, 5
        and r14d, 3
        cmp r14d, r13d
        cmovbe r14d, r13d
        test bl, bl
        push 1
        pop rax
        cmovs esi, eax
        mov dword[rbp - 56], esi
        cmovns r14d, r13d
        movzx eax, bh
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 72], ecx
        mov rdi, qword[r12 + rdx + 56]
        test rdi, rdi
        je vmode_LBB0_71
        mov r13d, r11d
        call tenths
        lea rdx, [stats]
        mov edi, dword[rbp - 60]
        mov ecx, edi
        mov dword[rbp + 4*rcx - 2928], eax
        mov rax, qword[r12 + rdx + 64]
        test rax, rax
        mov ebx, dword[rbp - 64]
        je vmode_LBB0_64
        add rax, 1023
        shr rax, 10
        mov esi, dword[rbp - 88]
        mov ecx, esi
        inc esi
        mov dword[rbp - 88], esi
        mov dword[rbp + 4*rcx - 2416], eax
vmode_LBB0_64:
        mov rsi, qword[rbp - 80]
        mov r8, qword[rbp - 48]
        inc edi
        test r8, r8
        mov r9d, 0
        mov r10d, 0
        mov r11d, r13d
        mov dword[rbp - 60], edi
        je vmode_LBB0_70
        lea eax, [rsi - 1]
        and eax, 63
        imul rax, rax, 48
        cmp qword[rax + rdx + 56], 0
        je vmode_LBB0_70
        lea rcx, [r12 + rdx]
        add rcx, 32
        add rax, rdx
        add rax, 32
        mov r12, qword[rcx]
        sub r12, qword[rax]
        jbe vmode_LBB0_70
        mov rdi, r12
        call tenths
        mov rdx, qword[rbp - 128]
        mov ecx, edx
        inc edx
        mov qword[rbp - 128], rdx
        mov dword[rbp + 4*rcx - 2160], eax
        sub r12, qword[rbp - 160]
        jbe vmode_LBB0_69
        cmp qword[rbp - 152], r12
        adc dword[rbp - 100], 0
vmode_LBB0_69:
        lea rdx, [stats]
        lea rdi, [rbp - 256]
        mov rsi, qword[rbp - 80]
        mov eax, dword[rbp - 52]
        mov r8, qword[rbp - 48]
        xor r9d, r9d
        xor r10d, r10d
        mov r11d, r13d
        jmp vmode_LBB0_72
vmode_LBB0_70:
        lea rdi, [rbp - 256]
        mov eax, dword[rbp - 52]
        jmp vmode_LBB0_72
vmode_LBB0_71:
        lea rdi, [rbp - 256]
        mov rsi, qword[rbp - 80]
        mov eax, dword[rbp - 52]
        mov ebx, dword[rbp - 64]
vmode_LBB0_72:
        add ebx, r15d
        mov cl, byte[rbp - 84]
        mov r10b, cl
        add eax, r10d
        mov r9b, r11b
        mov r13d, dword[rbp - 136]
        add r13d, r9d
        add r8, 4
        inc esi
        jmp vmode_LBB0_56
vmode_LBB0_73:
        push 16
        pop rdi
        push 52
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_39]
        jmp vmode_LBB0_74
vmode_LBB0_75:
        mov dword[rbp - 48], r14d
        lea rsi, [vmode_L_str_40]
        mov r15, rdi
        call append
        mov rbx, rax
        mov rdi, qword[stats+8]
        call tenths
        mov rdi, rbx
        mov esi, eax
        call millis
        mov rdi, rax
        lea rsi, [vmode_L_str_41]
        call append
        mov rdi, rax
        mov r12, qword[rbp - 96]
        mov esi, r12d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_42]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 60]
        call number
        push 16
        pop rdi
        push 46
        pop rbx
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        cmp dword[have_vectors], 0
        je vmode_LBB0_77
        mov rdi, r15
        lea rsi, [vmode_L_str_43]
        call append
        mov rdi, rax
        mov r14d, dword[rbp - 64]
        mov esi, r14d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_44]
        call append
        mov rdi, rax
        mov esi, r12d
        call number
        test r14d, r14d
        mov edx, 3303044
        mov eax, 1184274
        cmove edx, eax
        mov edi, 456
        mov esi, ebx
        mov rcx, r15
        call draw_text
vmode_LBB0_77:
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
        pop r14
        mov edi, r14d
        push 80
        pop rbx
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_45]
        call draw_text
        mov edi, 262
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_46]
        call draw_text
        mov edi, 412
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_47]
        call draw_text
        push 108
        pop rdi
        lea rsi, [vmode_L_str_48]
        lea rdx, [rbp - 3440]
        mov ecx, r12d
        push 1
        pop rbx
        mov r8d, ebx
        call percentile
        mov edi, 134
        lea rsi, [vmode_L_str_49]
        lea rdx, [rbp - 3184]
        mov ecx, r12d
        mov r8d, ebx
        call percentile
        mov edi, 160
        lea rsi, [vmode_L_str_50]
        lea rdx, [rbp - 2928]
        mov ecx, dword[rbp - 60]
        push 2
        pop r8
        call percentile
        mov edi, 186
        lea rsi, [vmode_L_str_51]
        lea rdx, [rbp - 2160]
        mov rcx, qword[rbp - 128]
        mov r8d, ebx
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_52]
        lea rdx, [rbp - 2672]
        mov ecx, dword[rbp - 104]
        mov r8d, ebx
        call percentile
        mov rdi, r15
        lea rsi, [vmode_L_str_53]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 120]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_54]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 52]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_55]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_56]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 108]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_57]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 112]
        call number
        mov edi, r14d
        mov esi, 236
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov rdi, r15
        lea rsi, [vmode_L_str_58]
        call append
        mov esi, dword[stats+16]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_59]
        call append
        cmp dword[rbp - 56], 0
        je vmode_LBB0_125
        mov rdi, rax
        mov esi, dword[rbp - 48]
        call number
        jmp vmode_LBB0_126
vmode_LBB0_79:
        mov rcx, qword[stats+3136]
        cmp rcx, 64
        push 64
        pop rax
        cmovb rax, rcx
        mov qword[rbp - 120], rax
        sub rcx, rax
        mov qword[rbp - 136], rcx
        xor ebx, ebx
        mov dword[rbp - 60], 0
        xor ecx, ecx
        xor eax, eax
        mov dword[rbp - 56], 0
        xor r13d, r13d
        mov dword[rbp - 64], 0
        mov dword[rbp - 84], 0
        lea rdx, [stats]
vmode_LBB0_80:
        mov qword[rbp - 72], rcx
        mov qword[rbp - 48], rax
        cmp qword[rbp - 120], rbx
        je vmode_LBB0_88
        mov rax, qword[rbp - 136]
        add eax, ebx
        and eax, 63
        imul r14, rax, 56
        mov r12, qword[r14 + rdx + 3152]
        mov rdi, r12
        call tenths
        mov dword[rbp + 4*rbx - 1824], eax
        lea rax, [stats]
        mov dword[rbp - 52], r13d
        mov r13, qword[r14 + rax + 3160]
        mov rdi, r13
        call tenths
        mov dword[rbp + 4*rbx - 512], eax
        lea rax, [stats]
        mov r15, qword[r14 + rax + 3168]
        mov rdi, r15
        call tenths
        mov dword[rbp + 4*rbx - 768], eax
        add r13, r12
        add r13, r15
        mov rdi, r13
        mov r13d, dword[rbp - 52]
        call tenths
        lea rdx, [stats]
        mov dword[rbp + 4*rbx - 3952], eax
        mov r12d, dword[r14 + rdx + 3184]
        mov r15d, dword[r14 + rdx + 3188]
        mov eax, dword[rbp - 56]
        add eax, dword[r14 + rdx + 3192]
        mov dword[rbp - 56], eax
        mov eax, dword[r14 + rdx + 3196]
        cmp eax, 1
        sbb dword[rbp - 64], -1
        cmp eax, r13d
        cmova r13d, eax
        test r15, r15
        je vmode_LBB0_86
        mov rax, qword[r14 + rdx + 3176]
        mov rcx, qword[rbp - 80]
        sub rcx, rax
        jbe vmode_LBB0_87
        cmp rcx, 64
        ja vmode_LBB0_87
        lea rcx, [r14 + rdx]
        add rcx, 3144
        and eax, 63
        imul rax, rax, 48
        mov rdi, qword[rax + rdx + 32]
        sub rdi, qword[rcx]
        jb vmode_LBB0_87
        call tenths
        lea rdx, [stats]
        mov esi, dword[rbp - 60]
        mov ecx, esi
        inc esi
        mov dword[rbp - 60], esi
        mov dword[rbp + 4*rcx - 3696], eax
        jmp vmode_LBB0_87
vmode_LBB0_86:
        inc dword[rbp - 84]
vmode_LBB0_87:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        add rcx, r12
        add rax, r15
        inc rbx
        jmp vmode_LBB0_80
vmode_LBB0_88:
        lea r15, [rbp - 1904]
        mov rdi, r15
        lea rsi, [vmode_L_str_67]
        call append
        mov rdi, rax
        mov r12, qword[rbp - 120]
        mov esi, r12d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_68]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 84]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_69]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 64]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_70]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        push 16
        pop r14
        mov edi, r14d
        push 46
        pop rsi
        mov edx, 1184274
        mov rcx, r15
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
        mov edi, r14d
        push 80
        pop rbx
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_71]
        call draw_text
        mov edi, 262
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_46]
        call draw_text
        mov edi, 412
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_47]
        call draw_text
        push 108
        pop rdi
        lea rsi, [vmode_L_str_72]
        lea rdx, [rbp - 1824]
        mov ecx, r12d
        push 1
        pop rbx
        mov r8d, ebx
        call percentile
        mov edi, 134
        lea rsi, [vmode_L_str_73]
        lea rdx, [rbp - 512]
        mov ecx, r12d
        mov r8d, ebx
        call percentile
        mov edi, 160
        lea rsi, [vmode_L_str_74]
        lea rdx, [rbp - 768]
        mov ecx, r12d
        mov r8d, ebx
        call percentile
        mov edi, 186
        lea rsi, [vmode_L_str_75]
        lea rdx, [rbp - 3952]
        mov ecx, r12d
        mov r8d, ebx
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_76]
        lea rdx, [rbp - 3696]
        mov r13d, dword[rbp - 60]
        mov ecx, r13d
        mov r8d, ebx
        call percentile
        mov rdi, r15
        lea rsi, [vmode_L_str_77]
        call append
        mov ebx, 1023
        mov rsi, qword[rbp - 72]
        add rsi, rbx
        shr rsi, 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_78]
        call append
        mov rsi, qword[rbp - 48]
        add rsi, rbx
        shr rsi, 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_79]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 56]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_65]
        call append
        mov edi, r14d
        mov esi, 242
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov rdi, r15
        lea rsi, [vmode_L_str_80]
        call append
        mov rdi, rax
        mov esi, r13d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_44]
        call append
        sub r12d, dword[rbp - 84]
        mov rdi, rax
        mov esi, r12d
        call number
        mov edi, r14d
        mov esi, 266
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov edi, r14d
        mov esi, 287
        mov edx, 1184274
        lea rcx, [vmode_L_str_81]
        call draw_text
        mov edi, r14d
        mov esi, 310
        mov edx, 1184274
        lea rcx, [vmode_L_str_82]
        jmp vmode_LBB0_74
vmode_LBB0_89:
        push 8
        pop rax
        lea rbx, [vmode_L_str_44]
vmode_LBB0_90:
        cmp rax, 1056
        je vmode_LBB0_92
        and dword[rbp + rax - 1824], 0
        and qword[rbp + rax - 1832], 0
        add rax, 524
        jmp vmode_LBB0_90
vmode_LBB0_92:
        neg ecx
        xor r15d, r15d
        mov dword[rbp - 48], 0
vmode_LBB0_93:
        test ecx, ecx
        je vmode_LBB0_109
        lea eax, [rsi + rcx]
        and eax, 63
        imul r12, rax, 48
        mov r14, qword[r12 + rdx + 72]
        test r14b, 8
        je vmode_LBB0_96
        mov eax, r14d
        shr eax, 4
        and eax, 1
        imul r13, rax, 524
        inc dword[rbp + r13 - 1824]
        cmp r14, 65536
        jae vmode_LBB0_97
vmode_LBB0_96:
        xor r14d, r14d
        jmp vmode_LBB0_107
vmode_LBB0_97:
        mov qword[rbp - 96], rcx
        shr r14, 16
        mov rdi, r14
        call tenths
        lea rbx, [1*r13 - 1824]
        add rbx, rbp
        mov ecx, dword[rbx + 4]
        lea edx, [rcx + 1]
        mov dword[rbx + 4], edx
        lea rdx, [stats]
        mov dword[rbx + 4*rcx + 12], eax
        mov rcx, qword[r12 + rdx + 56]
        mov rdi, rcx
        add rdi, r14
        setb al
        test rcx, rcx
        je vmode_LBB0_102
        test al, al
        jne vmode_LBB0_102
        add r12, rdx
        add r12, 32
        call tenths
        mov ecx, dword[rbp + r13 - 1816]
        lea edx, [rcx + 1]
        mov dword[rbp + r13 - 1816], edx
        mov dword[rbx + 4*rcx + 268], eax
        add r14, qword[r12]
        mov eax, 0
        cmovae rax, r14
        test r15, r15
        je vmode_LBB0_108
        mov rdi, rax
        sub rdi, r15
        lea rbx, [vmode_L_str_44]
        jbe vmode_LBB0_104
        call tenths
        mov edx, dword[rbp - 48]
        mov ecx, edx
        inc edx
        mov dword[rbp - 48], edx
        mov dword[rbp + 4*rcx - 512], eax
        jmp vmode_LBB0_105
vmode_LBB0_102:
        xor r14d, r14d
vmode_LBB0_103:
        lea rbx, [vmode_L_str_44]
        jmp vmode_LBB0_106
vmode_LBB0_104:
        mov r14, rax
vmode_LBB0_105:
        lea rdx, [stats]
vmode_LBB0_106:
        mov rsi, qword[rbp - 80]
        mov rcx, qword[rbp - 96]
vmode_LBB0_107:
        inc ecx
        mov r15, r14
        jmp vmode_LBB0_93
vmode_LBB0_108:
        mov r14, rax
        lea rdx, [stats]
        jmp vmode_LBB0_103
vmode_LBB0_109:
        lea rdi, [rbp - 768]
        lea rsi, [vmode_L_str_83]
        call append
        lea r14, [rbp - 1820]
        xor r15d, r15d
vmode_LBB0_110:
        test r15, r15
        je vmode_LBB0_113
        cmp r15, 2
        je vmode_LBB0_114
        mov rdi, rax
        lea rsi, [vmode_L_str_84]
        call append
vmode_LBB0_113:
        mov esi, dword[r14]
        mov rdi, rax
        call number
        mov rdi, rax
        mov rsi, rbx
        call append
        mov esi, dword[r14 - 4]
        mov rdi, rax
        call number
        inc r15
        add r14, 524
        jmp vmode_LBB0_110
vmode_LBB0_114:
        push 16
        pop r15
        mov edi, r15d
        push 46
        pop rsi
        mov edx, 1184274
        lea r12, [rbp - 768]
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
        pop rbx
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_85]
        call draw_text
        mov edi, 262
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_46]
        call draw_text
        mov edi, 412
        mov esi, ebx
        mov edx, 3303044
        lea rcx, [vmode_L_str_47]
        call draw_text
        mov ecx, dword[rbp - 1820]
        push 108
        pop rdi
        lea rsi, [vmode_L_str_86]
        lea rdx, [rbp - 1812]
        push 1
        pop rbx
        mov r8d, ebx
        call percentile
        mov ecx, dword[rbp - 1296]
        mov edi, 134
        lea rsi, [vmode_L_str_87]
        lea rdx, [rbp - 1288]
        mov r8d, ebx
        call percentile
        mov ecx, dword[rbp - 1816]
        mov edi, 160
        lea rsi, [vmode_L_str_88]
        lea rdx, [rbp - 1556]
        push 2
        pop r14
        mov r8d, r14d
        call percentile
        mov ecx, dword[rbp - 1292]
        mov edi, 186
        lea rsi, [vmode_L_str_89]
        lea rdx, [rbp - 1032]
        mov r8d, r14d
        call percentile
        mov edi, 212
        lea rsi, [vmode_L_str_90]
        lea rdx, [rbp - 512]
        mov r14d, dword[rbp - 48]
        mov ecx, r14d
        mov r8d, ebx
        call percentile
        mov rdi, r12
        lea rsi, [vmode_L_str_91]
        call append
        mov esi, dword[rbp - 1816]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_84]
        call append
        mov esi, dword[rbp - 1292]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_92]
        call append
        mov rdi, rax
        mov esi, r14d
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
        jb vmode_LBB0_121
        cmp qword[stats+3112], rax
        ja vmode_LBB0_121
        mov rcx, qword[stats+3120]
        test rcx, rcx
        je vmode_LBB0_121
        mov rax, qword[stats+3128]
        cmp rax, rcx
        ja vmode_LBB0_121
        mov rdx, 18446744073709552
vmode_LBB0_119:
        cmp rcx, rdx
        jb vmode_LBB0_136
        shr rcx, 1
        shr rax, 1
        jmp vmode_LBB0_119
vmode_LBB0_121:
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 266
        mov edx, 1184274
        lea rcx, [vmode_L_str_97]
        jmp vmode_LBB0_137
vmode_LBB0_122:
        cmp ebx, 3
        mov ecx, 14869736
        cmove ecx, r14d
        lea r8, [vmode_L_str_111]
        lea rax, [vmode_L_str_110]
        cmove r8, rax
        mov edi, 336
        mov esi, 134
        mov edx, 216
        call button
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_112]
        call draw_text
        mov rbx, qword[display_info]
        bt ebx, 12
        jb vmode_LBB0_134
        mov edi, 336
        mov esi, 188
        mov edx, 1184274
        lea rcx, [vmode_L_str_127]
        jmp vmode_LBB0_151
vmode_LBB0_124:
        mov edi, ebx
        mov esi, 250
        mov edx, 128
        mov ecx, 14348026
        lea r8, [vmode_L_str_19]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_20]
        call button
        mov rdi, r15
        lea rsi, [vmode_L_str_21]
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
        lea rsi, [vmode_L_str_22]
        call append
        mov edi, ebx
        mov esi, 298
        mov edx, 3303044
        mov rcx, r15
        jmp vmode_LBB0_142
vmode_LBB0_125:
        mov rdi, rax
        lea rsi, [vmode_L_str_60]
        call append
vmode_LBB0_126:
        lea rbx, [vmode_L_str_44]
        mov r15d, dword[rbp - 100]
        mov rdi, rax
        lea rsi, [vmode_L_str_61]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 72]
        call number
        push 16
        pop rdi
        mov esi, 258
        mov edx, 1184274
        lea r14, [rbp - 256]
        mov rcx, r14
        call draw_text
        mov rdi, r14
        lea rsi, [vmode_L_str_62]
        call append
        mov rdi, rax
        mov esi, r15d
        call number
        mov rdi, rax
        mov rsi, rbx
        call append
        mov rdi, rax
        mov rbx, qword[rbp - 128]
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_63]
        call append
        test ebx, ebx
        je vmode_LBB0_128
        dec ebx
        mov esi, dword[rbp + 4*rbx - 2160]
        mov rdi, rax
        call millis
        jmp vmode_LBB0_129
vmode_LBB0_128:
        mov rdi, rax
        lea rsi, [vmode_L_str_60]
        call append
vmode_LBB0_129:
        mov r14d, dword[rbp - 88]
        mov rdi, rax
        lea rsi, [vmode_L_str_64]
        call append
        mov rbx, rax
        test r14d, r14d
        je vmode_LBB0_131
        lea rdi, [rbp - 2416]
        mov esi, r14d
        call sorted_p95
        mov rdi, rbx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_65]
        jmp vmode_LBB0_132
vmode_LBB0_131:
        mov rdi, rbx
        lea rsi, [vmode_L_str_60]
vmode_LBB0_132:
        call append
        test r15d, r15d
        mov edx, 11942471
        mov eax, 1184274
        cmove edx, eax
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 284
        lea rcx, [rbp - 256]
        call draw_text
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
        lea rcx, [vmode_L_str_66]
        jmp vmode_LBB0_74
vmode_LBB0_133:
        lea rcx, [vmode_L_str_129]
        call draw_text
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_130]
        jmp vmode_LBB0_151
vmode_LBB0_134:
        bt ebx, 19
        mov ecx, 14348026
        mov eax, 14869736
        cmovae ecx, eax
        lea r8, [vmode_L_str_115]
        lea rax, [vmode_L_str_116]
        cmovae r8, rax
        bt ebx, 20
        lea rax, [vmode_L_str_114]
        cmovb r8, rax
        bt ebx, 21
        lea rax, [vmode_L_str_113]
        cmovb r8, rax
        mov edi, 336
        mov esi, 184
        mov edx, 216
        call button
        mov eax, ebx
        not eax
        test eax, 67633152
        jne vmode_LBB0_143
        mov edi, 336
        mov esi, 210
        mov edx, 3303044
        lea rcx, [vmode_L_str_117]
        jmp vmode_LBB0_149
vmode_LBB0_136:
        imul rax, rax, 1000
        xor edx, edx
        div rcx
        mov rbx, rax
        lea r14, [rbp - 768]
        mov rdi, r14
        lea rsi, [vmode_L_str_93]
        call append
        mov esi, dword[stats+3112]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_44]
        call append
        mov esi, dword[stats+3104]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_94]
        call append
        mov rdi, rax
        mov eax, ebx
        xor edx, edx
        push 10
        pop rcx
        div ecx
        mov ebx, edx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_95]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_96]
        call append
        push 16
        pop rbx
        mov edi, ebx
        mov esi, 266
        mov edx, 3303044
        mov rcx, r14
vmode_LBB0_137:
        call draw_text
        mov edi, ebx
        mov esi, 287
        mov edx, 1184274
        lea rcx, [vmode_L_str_98]
        call draw_text
        cmp dword[have_uploads], 0
        lea rcx, [vmode_L_str_99]
        lea rax, [vmode_L_str_100]
        cmove rcx, rax
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
vmode_LBB0_74:
        call draw_text
vmode_LBB0_192:
        mov edi, 570
        mov esi, 342
        call present
vmode_LBB0_193:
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
        mov r14, qword[display_info]
        lea rdi, [display_info]
        call query_display
        mov qword[scanout], rax
        test rbx, rbx
        je vmode_LBB0_200
        mov rax, -9223372036854775792
        test rbx, rax
        jne vmode_LBB0_344
        test bl, 1
        je vmode_LBB0_220
        movzx r12d, byte[display_info]
        call key_event
        test ax, ax
        js vmode_LBB0_220
        mov r15d, eax
        shr r15d, 8
        cmp r15d, 87
        jne vmode_LBB0_204
        cmp r12d, 2
        jne vmode_LBB0_204
        and dword[sampled], 0
        and dword[paths], 0
        xor byte[timing], 1
        jmp vmode_LBB0_220
vmode_LBB0_200:
        cmp dword[timing], 0
        je vmode_LBB0_202
        xor eax, eax
        jmp vmode_LBB0_203
vmode_LBB0_202:
        cmp qword[test_deadline], 0
        sete cl
        cmp r14, qword[display_info]
        setne al
        or al, cl
vmode_LBB0_203:
        movzx r14d, al
        jmp vmode_LBB0_3
vmode_LBB0_204:
        movzx r14d, al
        cmp dword[timing], 0
        je vmode_LBB0_208
        cmp r15d, 15
        je vmode_LBB0_216
        cmp r15d, 1
        jne vmode_LBB0_217
        and dword[timing], 0
        jmp vmode_LBB0_217
vmode_LBB0_208:
        cmp r15d, 88
        je vmode_LBB0_259
        cmp r15d, 48
        je vmode_LBB0_256
        cmp r15d, 1
        jne vmode_LBB0_263
        test byte[display_info+1], 4
        je vmode_LBB0_344
        push 3
vmode_LBB0_213:
        pop rdi
        xor esi, esi
        jmp vmode_LBB0_215
vmode_LBB0_216:
        call next_page
vmode_LBB0_217:
        cmp r15d, 57
        je vmode_LBB0_219
        cmp r14d, 32
        jne vmode_LBB0_220
vmode_LBB0_219:
        and dword[sampled], 0
        jmp vmode_LBB0_220
vmode_LBB0_138:
        test rbx, rbx
        jne vmode_LBB0_279
        cmp eax, 48
        push 2
        pop r12
        jne vmode_LBB0_280
        and qword[test_deadline], 0
        lea rax, [vmode_L_str_3]
        jmp vmode_LBB0_288
vmode_LBB0_141:
        push 16
        pop rdi
        mov esi, 254
        mov edx, 1184274
        lea rcx, [vmode_L_str_23]
vmode_LBB0_142:
        call draw_text
        jmp vmode_LBB0_184
vmode_LBB0_143:
        test ebx, 17301504
        je vmode_LBB0_150
        mov edx, 11942471
        lea rcx, [vmode_L_str_118]
        test ebx, 16777216
        mov eax, 3303044
        cmove edx, eax
        jne vmode_LBB0_148
        bt ebx, 25
        lea rcx, [vmode_L_str_119]
        jb vmode_LBB0_148
        bt ebx, 23
        lea rcx, [vmode_L_str_120]
        jb vmode_LBB0_148
        bt ebx, 22
        lea rcx, [vmode_L_str_121]
        lea rax, [vmode_L_str_122]
        cmovae rcx, rax
vmode_LBB0_148:
        mov edi, 336
        mov esi, 210
vmode_LBB0_149:
        call draw_text
vmode_LBB0_150:
        bt dword[display_info], 18
        lea rcx, [vmode_L_str_123]
        lea rax, [vmode_L_str_124]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 256
        mov edx, 3303044
        call draw_text
        bt dword[display_info], 17
        lea rcx, [vmode_L_str_125]
        lea rax, [vmode_L_str_126]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 230
        mov edx, 3303044
vmode_LBB0_151:
        call draw_text
vmode_LBB0_152:
        test byte[display_info+1], 16
        jne vmode_LBB0_154
        xor r14d, r14d
        jmp vmode_LBB0_167
vmode_LBB0_154:
        lea rdi, [rbp - 768]
        call query_dp_link
        test rax, rax
        js vmode_LBB0_166
        mov r14, rax
        mov rbx, qword[rbp - 768]
        mov r12d, ebx
        mov eax, 255
        and r12d, eax
        mov r15d, ebx
        shr r15d, 16
        and r15d, eax
        lea rdi, [rbp - 1824]
        lea rsi, [vmode_L_str_131]
        call append
        dec r12d
        mov ecx, ebx
        add cl, 65
        cmp r12d, 3
        movzx ecx, cl
        push 63
        pop r12
        cmovae ecx, r12d
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [vmode_L_str_132]
        call append
        mov ecx, ebx
        shr ecx, 24
        add cl, 65
        cmp ebx, 436207616
        movzx ecx, cl
        cmovae ecx, r12d
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [vmode_L_str_133]
        call append
        mov rdi, rax
        mov esi, r15d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_134]
        call append
        mov r12, qword[rbp - 768]
        mov qword[rbp - 48], r12
        mov rcx, -72057594037927936
        and r12, rcx
        mov rcx, 72057594037927936
        cmp r12, rcx
        jne vmode_LBB0_157
        mov r13, qword[rbp - 48]
        shr r13, 32
        movzx r15d, r13b
        mov rdi, rax
        lea rsi, [vmode_L_str_135]
        call append
        dec r15d
        add r13b, 65
        cmp r15d, 3
        movzx ecx, r13b
        push 63
        pop rdx
        cmovae ecx, edx
        mov byte[rax], cl
        mov byte[rax + 1], 0
vmode_LBB0_157:
        shr ebx, 8
        mov eax, 255
        and ebx, eax
        push 16
        pop r15
        mov edi, r15d
        mov esi, 138
        mov edx, 3303044
        lea r13, [rbp - 1824]
        mov rcx, r13
        call draw_text
        mov rdi, r13
        lea rsi, [vmode_L_str_136]
        call append
        mov rdi, rax
        mov rax, r14
        xor edx, edx
        mov ecx, 1000
        div rcx
        mov esi, eax
        call number
        mov rdi, rax
        mov byte[rax], 46
        mov rax, r14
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
        mov rax, r14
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
        lea rsi, [vmode_L_str_137]
        call append
        mov edi, r15d
        mov esi, 164
        mov edx, 1184274
        mov rcx, r13
        call draw_text
        mov rdi, r13
        lea rsi, [vmode_L_str_138]
        call append
        mov rdi, rax
        mov rax, qword[rbp - 760]
        xor edx, edx
        mov ecx, 1000
        div rcx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_139]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov rcx, 72057594037927936
        cmp r12, rcx
        mov r14, qword[rbp - 48]
        jne vmode_LBB0_160
        mov rbx, r14
        shr rbx, 48
        mov ecx, 255
        and ebx, ecx
        je vmode_LBB0_160
        mov rdi, rax
        lea rsi, [vmode_L_str_140]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
vmode_LBB0_160:
        push 16
        pop rdi
        mov esi, 190
        mov edx, 1184274
        lea rcx, [rbp - 1824]
        call draw_text
        mov rax, qword[rbp - 752]
        mov esi, eax
        shr esi, 3
        and esi, 7
        lea rcx, [vmode_L_str_149]
        cmp esi, 1
        je vmode_LBB0_165
        mov rcx, 72057594037927936
        cmp r12, rcx
        jne vmode_LBB0_250
        mov rcx, r14
        mov rdx, 280375465082880
        and rcx, rdx
        je vmode_LBB0_250
        shr r14, 40
        movzx ecx, r14b
        cmp ecx, 8
        ja vmode_LBB0_250
        lea rdx, [draw_dp_link.faults]
        mov rcx, qword[rdx + 8*rcx]
vmode_LBB0_165:
        and eax, 7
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
        pop rbx
        mov edi, ebx
        mov esi, 216
        call draw_text
        lea r14, [rbp - 1824]
        mov rdi, r14
        lea rsi, [vmode_L_str_160]
        call append
        mov esi, dword[rbp - 748]
        mov rdi, rax
        call number
        mov edi, ebx
        mov esi, 242
        mov edx, 1184274
        mov rcx, r14
        call draw_text
vmode_LBB0_166:
        mov r14b, byte[display_info+1]
        and r14b, 16
        shr r14b, 4
vmode_LBB0_167:
        push 13
        pop rdi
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
        test r14b, r14b
        jne vmode_LBB0_169
        test r15d, r15d
        je vmode_LBB0_184
vmode_LBB0_169:
        test rax, rax
        js vmode_LBB0_171
        movzx ebx, al
        jmp vmode_LBB0_172
vmode_LBB0_171:
        mov esi, 220
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
vmode_LBB0_172:
        lea rcx, [vmode_L_str_182]
        test rbx, rbx
        je vmode_LBB0_180
        cmp rbx, 1
        je vmode_LBB0_177
        cmp rbx, 2
        je vmode_LBB0_178
        cmp rbx, 3
        jne vmode_LBB0_179
        lea rcx, [vmode_L_str_185]
        jmp vmode_LBB0_180
vmode_LBB0_177:
        lea rcx, [vmode_L_str_183]
        jmp vmode_LBB0_180
vmode_LBB0_178:
        lea rcx, [vmode_L_str_184]
        jmp vmode_LBB0_180
vmode_LBB0_179:
        cmp rbx, 4
        lea rcx, [vmode_L_str_187]
        lea rax, [vmode_L_str_186]
        cmove rcx, rax
vmode_LBB0_180:
        lea eax, [r15 - 1]
        cmp eax, 20
        ja vmode_LBB0_182
        lea r12, [rbp - 1824]
        mov rdi, r12
        lea rsi, [vmode_L_str_188]
        call append
        mov ecx, r15d
        lea rdx, [draw_dp_audio.reasons]
        mov rsi, qword[rdx + 8*rcx]
        mov rdi, rax
        call append
        mov rcx, r12
vmode_LBB0_182:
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
        je vmode_LBB0_184
        cmp qword[test_deadline], 0
        mov ecx, 14348026
        mov eax, 14869736
        cmove ecx, eax
        mov r8, qword[test_label]
        test r8, r8
        lea rax, [vmode_L_str_189]
        cmove r8, rax
        push 16
        pop rdi
        mov esi, 289
        mov edx, 320
        call button
vmode_LBB0_184:
        cmp qword[scanout], 0
        jle vmode_LBB0_192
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
        jne vmode_LBB0_188
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea r15, [rbp - 512]
        mov rdi, r15
        lea rsi, [vmode_L_str_28]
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
        lea r8, [vmode_L_str_29]
        lea rax, [vmode_L_str_30]
        cmovae r8, rax
        push 16
        pop rdi
        mov esi, 316
        mov edx, 320
        call button
        cmp qword[outcome], -2
        jne vmode_LBB0_188
        mov edi, 346
        mov esi, 320
        mov edx, 11942471
        lea rcx, [vmode_L_str_31]
        call draw_text
vmode_LBB0_188:
        test rbx, rbx
        jle vmode_LBB0_192
        cmp rbx, qword[scanout]
        je vmode_LBB0_192
        lea r14, [rbp - 512]
        mov rdi, r14
        lea rsi, [vmode_L_str_32]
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
        jne vmode_LBB0_192
        mov edi, 336
        mov esi, 250
        mov edx, 216
        mov ecx, 14869736
        lea r8, [vmode_L_str_33]
        call button
        jmp vmode_LBB0_192
vmode_LBB0_250:
        lea rcx, [vmode_L_str_150]
        cmp esi, 2
        je vmode_LBB0_165
        cmp esi, 3
        je vmode_LBB0_296
        cmp esi, 4
        je vmode_LBB0_298
        cmp esi, 5
        je vmode_LBB0_297
        cmp esi, 6
        jne vmode_LBB0_299
        lea rcx, [vmode_L_str_154]
        jmp vmode_LBB0_165
vmode_LBB0_256:
        mov rcx, qword[display_info]
        mov edx, ecx
        and edx, 67633152
        cmp edx, 524288
        jne vmode_LBB0_260
        xor esi, esi
        bt ecx, 22
        setae sil
        push 13
        jmp vmode_LBB0_258
vmode_LBB0_259:
        mov rcx, qword[display_info]
        bt ecx, 12
        jb vmode_LBB0_271
vmode_LBB0_260:
        cmp r12d, 1
        jne vmode_LBB0_220
        and eax, -41216
        cmp eax, 7168
        jne vmode_LBB0_294
        call primary
        jmp vmode_LBB0_220
vmode_LBB0_263:
        lea ecx, [r15 - 67]
        cmp ecx, 1
        ja vmode_LBB0_272
        xor edi, edi
        cmp r15d, 67
        sete dil
        xor edi, 3
        call toggle_viewport
        jmp vmode_LBB0_220
vmode_LBB0_271:
        xor esi, esi
        bt ecx, 19
        setae sil
        push 12
vmode_LBB0_258:
        pop rdi
vmode_LBB0_215:
        call change
vmode_LBB0_220:
        push 1
        pop r14
        test bl, 2
        je vmode_LBB0_3
        call click_event
        mov ebx, eax
        movzx r15d, bx
        cmp dword[timing], 0
        je vmode_LBB0_225
        add ebx, -655360
        cmp ebx, 1572863
        ja vmode_LBB0_229
        lea eax, [r15 - 378]
        cmp eax, 173
        ja vmode_LBB0_229
        and dword[timing], 0
        jmp vmode_LBB0_3
vmode_LBB0_225:
        mov r12, qword[display_info]
        movzx r13d, r12b
        lea eax, [rbx - 786432]
        cmp eax, 1572863
        ja vmode_LBB0_232
        lea eax, [r15 - 176]
        cmp eax, 143
        ja vmode_LBB0_232
        cmp r13d, 2
        jne vmode_LBB0_232
        and dword[sampled], 0
        and dword[paths], 0
        mov dword[timing], 1
        jmp vmode_LBB0_3
vmode_LBB0_229:
        cmp ebx, 1572863
        ja vmode_LBB0_3
        add r15d, -186
        cmp r15d, 175
        ja vmode_LBB0_3
        call next_page
        jmp vmode_LBB0_3
vmode_LBB0_232:
        lea r14d, [r15 - 336]
        cmp r14d, 215
        ja vmode_LBB0_240
        call viewport
        test eax, eax
        js vmode_LBB0_240
        lea eax, [rbx - 2621440]
        cmp eax, 1572863
        jbe vmode_LBB0_336
        lea eax, [rbx - 12058624]
        cmp eax, 1572863
        ja vmode_LBB0_237
        mov eax, r12d
        and eax, 4096
        jne vmode_LBB0_339
vmode_LBB0_237:
        lea eax, [rbx - 13631488]
        cmp eax, 1310719
        ja vmode_LBB0_239
        mov eax, r12d
        and eax, 67633152
        cmp eax, 524288
        je vmode_LBB0_340
vmode_LBB0_239:
        lea eax, [rbx - 8781824]
        cmp eax, 1572863
        jbe vmode_LBB0_343
vmode_LBB0_240:
        lea ecx, [r15 - 16]
        cmp ecx, 319
        ja vmode_LBB0_243
        lea eax, [rbx - 18939904]
        cmp eax, 1572863
        ja vmode_LBB0_243
        mov eax, r12d
        and eax, 4096
        jne vmode_LBB0_334
vmode_LBB0_243:
        lea eax, [rbx - 20709376]
        cmp eax, 1572863
        ja vmode_LBB0_246
        cmp ecx, 319
        ja vmode_LBB0_246
        mov eax, r12d
        and eax, 512
        je vmode_LBB0_335
vmode_LBB0_246:
        lea eax, [rbx - 19267584]
        cmp eax, 1572863
        ja vmode_LBB0_265
        lea eax, [r15 - 368]
        cmp eax, 193
        ja vmode_LBB0_265
        bt r12d, 9
        push 1
        pop r14
        jb vmode_LBB0_3
        call cycle_desktop
        jmp vmode_LBB0_3
vmode_LBB0_265:
        lea eax, [rbx - 16384000]
        cmp eax, 1572863
        ja vmode_LBB0_290
        cmp r14d, 215
        ja vmode_LBB0_290
        mov edx, r12d
        and edx, 512
        jne vmode_LBB0_290
        push 13
        pop rdi
        push 94
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r14
        test rax, rax
        jle vmode_LBB0_3
        cmp rax, qword[scanout]
        je vmode_LBB0_3
        push 5
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_3
vmode_LBB0_272:
        cmp r15d, 62
        je vmode_LBB0_320
        cmp r15d, 63
        je vmode_LBB0_314
        cmp r15d, 64
        je vmode_LBB0_318
        cmp r15d, 65
        je vmode_LBB0_316
        cmp r15d, 66
        jne vmode_LBB0_260
        test byte[display_info+1], 16
        je vmode_LBB0_260
        call start_test
        jmp vmode_LBB0_220
vmode_LBB0_279:
        push 2
        pop r12
vmode_LBB0_280:
        cmp rbx, 3
        mov r10d, 256
        lea r11, [samples]
        jg vmode_LBB0_287
        cmp eax, 47
        ja vmode_LBB0_287
        lea ecx, [rax - 24]
        xor esi, esi
        xor edi, edi
        cmp eax, 24
        setae sil
        cmovb ecx, eax
        setb dil
        xor r8d, r8d
        cmp ecx, 20
        setb r8b
        shl r8d, 8
        add edi, edi
        add esi, esi
        xor r9d, r9d
vmode_LBB0_283:
        cmp r9, 1024
        je vmode_LBB0_285
        cmp r9, 256
        mov eax, r8d
        cmovb eax, r9d
        test ecx, ecx
        cmovne eax, r8d
        mov edx, r9d
        xor edx, 1023
        cmp r9, 768
        cmovb edx, eax
        cmp ecx, 19
        cmovne edx, eax
        mov eax, r9d
        and eax, 62
        lea r13, [test_step.wave]
        movsx eax, word[rax + r13]
        imul eax, edx
        cdq
        idiv r10d
        lea rdx, [rsi + 4*r9]
        mov word[r11 + rdx], ax
        lea rax, [rdi + 4*r9]
        and word[r11 + rax], 0
        inc r9
        jmp vmode_LBB0_283
vmode_LBB0_285:
        mov ecx, 4096
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r11
        mov r8, r12
        call native_call
        cmp rax, 4096
        jne vmode_LBB0_289
        inc rbx
        mov eax, dword[sent]
        inc eax
        mov dword[sent], eax
        jmp vmode_LBB0_280
vmode_LBB0_287:
        mov eax, eax
        sub rax, rbx
        cmp rax, 24
        lea rax, [vmode_L_str_6]
        lea rcx, [vmode_L_str_5]
        cmovl rax, rcx
vmode_LBB0_288:
        mov qword[test_label], rax
        jmp vmode_LBB0_15
vmode_LBB0_289:
        lea rdi, [vmode_L_str_4]
        jmp vmode_LBB0_14
vmode_LBB0_290:
        push 1
        pop r14
        cmp r13d, 1
        jne vmode_LBB0_3
        cmp eax, 1572863
        ja vmode_LBB0_307
        cmp ecx, 127
        ja vmode_LBB0_322
        call primary
        jmp vmode_LBB0_3
vmode_LBB0_294:
        cmp r15d, 61
        jne vmode_LBB0_303
        call secondary
        jmp vmode_LBB0_220
vmode_LBB0_296:
        lea rcx, [vmode_L_str_151]
        jmp vmode_LBB0_165
vmode_LBB0_297:
        lea rcx, [vmode_L_str_153]
        jmp vmode_LBB0_165
vmode_LBB0_298:
        lea rcx, [vmode_L_str_152]
        jmp vmode_LBB0_165
vmode_LBB0_299:
        lea rcx, [vmode_L_str_155]
        test al, 1
        je vmode_LBB0_165
        lea rcx, [vmode_L_str_156]
        test al, 2
        je vmode_LBB0_165
        lea rcx, [vmode_L_str_157]
        test al, 4
        je vmode_LBB0_165
        test al, 64
        lea rcx, [vmode_L_str_158]
        lea rdx, [vmode_L_str_159]
        cmove rcx, rdx
        jmp vmode_LBB0_165
vmode_LBB0_303:
        test byte[display_info+1], 2
        jne vmode_LBB0_220
        cmp r15d, 14
        je vmode_LBB0_324
        cmp r15d, 15
        jne vmode_LBB0_325
        xor byte[focus_axis], 1
        mov byte[replace_field], 1
        jmp vmode_LBB0_220
vmode_LBB0_307:
        cmp r15d, 16
        jb vmode_LBB0_3
        and r12d, 512
        jne vmode_LBB0_3
        lea eax, [rbx - 5505024]
        cmp eax, 6553599
        ja vmode_LBB0_330
        cmp r15d, 552
        ja vmode_LBB0_330
        shr ebx, 16
        add ebx, -84
        mov eax, ebx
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
        cmp edi, 23
        ja vmode_LBB0_3
        cmp dx, 170
        ja vmode_LBB0_3
        lea ecx, [rsi + 2*rsi]
        movzx eax, ax
        add eax, ecx
        lea rcx, [presets]
        mov rax, qword[rcx + 8*rax]
        mov qword[dimensions], rax
        and qword[outcome], 0
        jmp vmode_LBB0_3
vmode_LBB0_314:
        test byte[display_info+1], 2
        jne vmode_LBB0_260
        call cycle_desktop
        jmp vmode_LBB0_220
vmode_LBB0_316:
        test byte[display_info+1], 16
        je vmode_LBB0_260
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
        jmp vmode_LBB0_220
vmode_LBB0_318:
        test byte[display_info+1], 2
        jne vmode_LBB0_260
        call match_output
        jmp vmode_LBB0_220
vmode_LBB0_320:
        test byte[display_info+1], 2
        jne vmode_LBB0_260
        push 5
        jmp vmode_LBB0_213
vmode_LBB0_322:
        add r15d, -158
        cmp r15d, 127
        ja vmode_LBB0_3
        call secondary
        jmp vmode_LBB0_3
vmode_LBB0_324:
        mov ecx, dword[focus_axis]
        lea rsi, [dimensions]
        mov eax, dword[rsi + 4*rcx]
        xor edx, edx
        push 10
        pop rdi
        div edi
        mov dword[rsi + 4*rcx], eax
        mov byte[replace_field], 0
        jmp vmode_LBB0_220
vmode_LBB0_325:
        add r14d, -48
        cmp r14d, 9
        ja vmode_LBB0_220
        mov eax, dword[focus_axis]
        xor ecx, ecx
        cmp byte[replace_field], 0
        jne vmode_LBB0_328
        lea rcx, [dimensions]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 999
        ja vmode_LBB0_329
vmode_LBB0_328:
        imul ecx, ecx, 10
        add ecx, r14d
        lea rdx, [dimensions]
        mov dword[rdx + 4*rax], ecx
vmode_LBB0_329:
        mov byte[replace_field], 0
        and qword[outcome], 0
        jmp vmode_LBB0_220
vmode_LBB0_330:
        add ebx, -13500416
        cmp ebx, 1572863
        ja vmode_LBB0_3
        lea eax, [r15 - 70]
        cmp eax, 84
        jb vmode_LBB0_333
        lea eax, [r15 - 232]
        cmp eax, 83
        ja vmode_LBB0_3
vmode_LBB0_333:
        xor eax, eax
        cmp r15d, 232
        setae al
        mov dword[focus_axis], eax
        mov byte[replace_field], 1
        jmp vmode_LBB0_3
vmode_LBB0_334:
        call start_test
        jmp vmode_LBB0_2
vmode_LBB0_335:
        call match_output
        jmp vmode_LBB0_2
vmode_LBB0_336:
        push 2
vmode_LBB0_337:
        pop rdi
        call toggle_viewport
        jmp vmode_LBB0_2
vmode_LBB0_339:
        xor esi, esi
        bt r12d, 19
        setae sil
        push 12
        jmp vmode_LBB0_341
vmode_LBB0_340:
        xor esi, esi
        bt r12d, 22
        setae sil
        push 13
vmode_LBB0_341:
        pop rdi
        call change
        jmp vmode_LBB0_2
vmode_LBB0_343:
        push 3
        jmp vmode_LBB0_337
vmode_LBB0_344:
        xor ebx, ebx
        xor edi, edi
        call stop_test
        test byte[display_info+1], 4
        je vmode_LBB0_347
        push 3
        pop rdi
        xor ebx, ebx
        xor esi, esi
        call change
        jmp vmode_LBB0_347
vmode_LBB0_346:
        push 1
        pop rbx
vmode_LBB0_347:
        mov eax, ebx
        add rsp, 3912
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
        jb vmode_LBB3_2
        jmp vmode_LBB3_5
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
        lea rsi, [vmode_L_str_103]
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
tenths:
        push rbp
        mov rbp, rsp
        mov eax, 999999
        mov rcx, 1844674407370955
        cmp rdi, rcx
        ja vmode_LBB8_2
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
vmode_LBB8_2:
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
        lea rsi, [vmode_L_str_101]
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
        je vmode_LBB10_2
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
vmode_LBB10_2:
        lea rcx, [vmode_L_str_102]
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
vmode_LBB11_1:
        cmp rcx, rax
        jae vmode_LBB11_7
        mov edx, dword[rdi + 4*rcx]
        mov r8, rcx
vmode_LBB11_3:
        test r8, r8
        je vmode_LBB11_6
        lea r9d, [r8 - 1]
        mov r9d, dword[rdi + 4*r9]
        cmp r9d, edx
        jbe vmode_LBB11_6
        mov dword[rdi + 4*r8], r9d
        dec r8
        jmp vmode_LBB11_3
vmode_LBB11_6:
        mov r8d, r8d
        mov dword[rdi + 4*r8], edx
        inc rcx
        jmp vmode_LBB11_1
vmode_LBB11_7:
        imul eax, esi, 95
        dec eax
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov eax, dword[rdi + 4*rax]
        pop rbp
        ret
viewport:
        push rbp
        mov rbp, rsp
        cmp qword[scanout], 0
        push -1
        pop rax
        jle vmode_LBB12_4
        mov ecx, dword[display_info]
        movzx edx, cl
        cmp edx, 2
        jne vmode_LBB12_4
        mov edx, ecx
        and edx, 8192
        je vmode_LBB12_4
        mov edx, ecx
        shr edx, 14
        and edx, 3
        mov eax, edx
        xor eax, 3
        and ecx, 65536
        or ecx, eax
        push -1
        pop rax
        cmovne eax, edx
vmode_LBB12_4:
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
        jne vmode_LBB14_2
        test byte[display_info+2], 1
        je vmode_LBB14_3
vmode_LBB14_2:
        test eax, eax
        js vmode_LBB14_3
        xor esi, esi
        cmp eax, ebx
        cmovne esi, ebx
        push 10
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp change
vmode_LBB14_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
        lea rax, [vmode_L_str_190]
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
        lea rax, [vmode_L_str_192]
        jmp vmode_LBB15_9
vmode_LBB15_7:
        lea rax, [vmode_L_str_191]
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
        jb vmode_LBB18_8
        mov eax, dword[dimensions]
        test eax, eax
        je vmode_LBB18_7
        mov esi, dword[dimensions+4]
        test esi, esi
        je vmode_LBB18_7
        shl esi, 16
        or esi, eax
        push 1
        pop rdi
        jmp vmode_LBB18_6
vmode_LBB18_5:
        push 2
        pop rdi
        xor esi, esi
vmode_LBB18_6:
        pop rbp
        jmp change
vmode_LBB18_7:
        or qword[outcome], -1
vmode_LBB18_8:
        pop rbp
        ret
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
        db 67,116,114,108,43,65,108,116,43,70,57,32,99,121,99,108,101,115,32,70,105,116,44,32,70,105,108,108,32,97,110,100,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_13:
        db 70,49,49,32,32,84,105,109,105,110,103,0
vmode_L_str_14:
        db 77,97,110,117,97,108,32,115,105,122,101,0
vmode_L_str_15:
        db 70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_16:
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
vmode_L_str_17:
        db 87,105,100,116,104,0
vmode_L_str_18:
        db 72,101,105,103,104,116,0
vmode_L_str_19:
        db 75,101,101,112,0
vmode_L_str_20:
        db 82,101,118,101,114,116,0
vmode_L_str_21:
        db 82,101,118,101,114,116,105,110,103,32,105,110,32,0
vmode_L_str_22:
        db 32,115,0
vmode_L_str_23:
        db 65,110,111,116,104,101,114,32,119,105,110,100,111,119,32,105,115,32,112,114,101,118,105,101,119,105,110,103,32,97,32,109,111,100,101,46,0
vmode_L_str_24:
        db 80,114,101,118,105,101,119,0
vmode_L_str_25:
        db 70,50,32,80,114,101,118,105,101,119,32,32,32,70,51,32,70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_26:
        db 69,110,116,101,114,32,97,32,115,105,122,101,32,102,114,111,109,32,51,50,48,32,120,32,50,52,48,32,116,111,32,52,48,57,54,32,120,32,51,48,55,50,46,0
vmode_L_str_27:
        db 84,104,101,32,100,105,115,112,108,97,121,32,99,111,117,108,100,32,110,111,116,32,115,119,105,116,99,104,32,109,111,100,101,115,46,0
vmode_L_str_28:
        db 70,53,32,68,101,115,107,116,111,112,58,32,0
vmode_L_str_29:
        db 70,54,32,82,101,115,116,111,114,101,32,49,48,50,52,32,120,32,55,54,56,32,100,101,115,107,116,111,112,0
vmode_L_str_30:
        db 70,54,32,77,97,116,99,104,32,100,101,115,107,116,111,112,32,116,111,32,111,117,116,112,117,116,0
vmode_L_str_31:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
vmode_L_str_32:
        db 65,114,101,97,58,32,0
vmode_L_str_33:
        db 70,52,32,67,108,101,97,114,32,115,99,114,101,101,110,32,108,105,109,105,116,115,0
vmode_L_str_34:
        db 71,79,80,32,102,114,97,109,101,32,116,105,109,105,110,103,0
vmode_L_str_35:
        db 70,49,49,32,47,32,69,115,99,32,32,32,66,97,99,107,0
vmode_L_str_36:
        db 84,97,98,32,32,70,108,105,112,32,112,97,116,104,115,0
vmode_L_str_37:
        db 84,97,98,32,32,85,112,108,111,97,100,115,0
vmode_L_str_38:
        db 84,97,98,32,32,83,117,109,109,97,114,121,0
vmode_L_str_39:
        db 78,111,32,99,97,108,105,98,114,97,116,101,100,32,71,79,80,32,115,97,109,112,108,101,115,32,97,118,97,105,108,97,98,108,101,46,0
vmode_L_str_40:
        db 66,117,100,103,101,116,32,0
vmode_L_str_41:
        db 32,32,32,32,32,70,114,97,109,101,115,32,0
vmode_L_str_42:
        db 32,32,32,32,32,68,114,97,103,32,115,97,109,112,108,101,115,32,0
vmode_L_str_43:
        db 65,86,88,50,32,0
vmode_L_str_44:
        db 47,0
vmode_L_str_45:
        db 67,80,85,32,116,105,109,105,110,103,115,0
vmode_L_str_46:
        db 77,101,100,105,97,110,0
vmode_L_str_47:
        db 57,53,116,104,32,112,99,116,0
vmode_L_str_48:
        db 67,111,109,112,111,115,105,116,105,111,110,0
vmode_L_str_49:
        db 70,114,97,109,101,98,117,102,102,101,114,32,115,117,98,109,105,116,0
vmode_L_str_50:
        db 68,114,97,103,32,115,97,109,112,108,101,32,116,111,32,115,117,98,109,105,116,0
vmode_L_str_51:
        db 68,114,97,103,32,102,114,97,109,101,32,105,110,116,101,114,118,97,108,0
vmode_L_str_52:
        db 83,117,98,109,105,116,32,116,111,32,102,108,105,112,32,111,98,115,101,114,118,101,100,0
vmode_L_str_53:
        db 80,97,114,116,105,97,108,32,0
vmode_L_str_54:
        db 32,32,32,32,32,80,105,112,101,32,112,97,99,101,100,32,0
vmode_L_str_55:
        db 32,32,32,32,32,87,97,116,99,104,100,111,103,32,0
vmode_L_str_56:
        db 32,32,32,67,80,85,32,99,111,112,121,32,0
vmode_L_str_57:
        db 32,32,32,71,80,85,32,0
vmode_L_str_58:
        db 68,101,102,101,114,114,101,100,32,0
vmode_L_str_59:
        db 32,32,32,32,80,101,97,107,32,104,101,108,112,101,114,115,32,32,32,67,111,109,112,111,115,101,32,0
vmode_L_str_60:
        db 45,45,0
vmode_L_str_61:
        db 32,32,32,79,117,116,112,117,116,32,0
vmode_L_str_62:
        db 68,114,97,103,32,62,49,46,53,120,32,0
vmode_L_str_63:
        db 32,32,32,77,97,120,32,0
vmode_L_str_64:
        db 32,32,32,87,111,114,107,32,80,57,53,32,0
vmode_L_str_65:
        db 32,75,105,66,0
vmode_L_str_66:
        db 83,112,97,99,101,58,32,115,97,109,112,108,101,32,32,32,32,70,108,105,112,32,105,110,99,108,117,100,101,115,32,112,111,108,108,105,110,103,44,32,101,120,99,108,117,100,101,115,32,112,97,110,101,108,32,114,101,115,112,111,110,115,101,46,0
vmode_L_str_67:
        db 67,97,108,108,115,32,0
vmode_L_str_68:
        db 32,32,32,32,78,111,32,119,114,105,116,101,115,32,0
vmode_L_str_69:
        db 32,32,32,32,80,97,114,97,108,108,101,108,32,0
vmode_L_str_70:
        db 32,32,32,32,80,101,97,107,32,104,101,108,112,101,114,115,32,0
vmode_L_str_71:
        db 87,105,110,100,111,119,32,117,112,108,111,97,100,115,0
vmode_L_str_72:
        db 80,97,103,101,32,118,97,108,105,100,97,116,105,111,110,0
vmode_L_str_73:
        db 67,111,109,112,97,114,101,32,97,110,100,32,99,111,112,121,0
vmode_L_str_74:
        db 68,97,109,97,103,101,32,116,114,97,99,107,105,110,103,0
vmode_L_str_75:
        db 84,111,116,97,108,32,117,112,108,111,97,100,0
vmode_L_str_76:
        db 87,114,105,116,101,32,116,111,32,110,101,120,116,32,115,117,98,109,105,116,0
vmode_L_str_77:
        db 73,110,112,117,116,32,0
vmode_L_str_78:
        db 32,75,105,66,32,32,32,87,114,111,116,101,32,0
vmode_L_str_79:
        db 32,75,105,66,32,32,32,66,117,108,107,32,0
vmode_L_str_80:
        db 78,101,120,116,32,115,117,98,109,105,116,32,112,97,105,114,115,32,0
vmode_L_str_81:
        db 78,101,120,116,32,115,117,98,109,105,116,32,109,97,121,32,105,110,99,108,117,100,101,32,111,116,104,101,114,32,119,105,110,100,111,119,115,32,111,114,32,115,107,105,112,32,104,105,100,100,101,110,32,112,105,120,101,108,115,46,0
vmode_L_str_82:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,115,117,109,109,97,114,121,32,32,32,32,82,101,100,32,101,120,99,101,101,100,115,32,111,110,101,32,102,114,97,109,101,46,0
vmode_L_str_83:
        db 67,111,110,102,105,114,109,101,100,32,47,32,115,117,98,109,105,116,116,101,100,32,32,32,32,67,80,85,32,0
vmode_L_str_84:
        db 32,32,32,32,71,80,85,32,0
vmode_L_str_85:
        db 70,108,105,112,32,111,98,115,101,114,118,101,100,0
vmode_L_str_86:
        db 67,80,85,32,115,117,98,109,105,116,32,116,111,32,102,108,105,112,0
vmode_L_str_87:
        db 71,80,85,32,115,117,98,109,105,116,32,116,111,32,102,108,105,112,0
vmode_L_str_88:
        db 67,80,85,32,100,114,97,103,32,115,97,109,112,108,101,32,116,111,32,102,108,105,112,0
vmode_L_str_89:
        db 71,80,85,32,100,114,97,103,32,115,97,109,112,108,101,32,116,111,32,102,108,105,112,0
vmode_L_str_90:
        db 68,114,97,103,32,102,108,105,112,32,105,110,116,101,114,118,97,108,0
vmode_L_str_91:
        db 67,111,110,102,105,114,109,101,100,32,100,114,97,103,115,32,32,32,32,67,80,85,32,0
vmode_L_str_92:
        db 32,32,32,32,73,110,116,101,114,118,97,108,115,32,0
vmode_L_str_93:
        db 76,97,115,116,32,100,114,97,103,32,32,32,82,101,117,115,101,32,0
vmode_L_str_94:
        db 32,32,32,83,107,105,112,112,101,100,32,0
vmode_L_str_95:
        db 46,0
vmode_L_str_96:
        db 37,32,111,102,32,98,121,116,101,115,0
vmode_L_str_97:
        db 76,97,115,116,32,100,114,97,103,32,32,32,78,111,32,116,105,108,101,100,32,99,108,105,101,110,116,32,100,97,116,97,0
vmode_L_str_98:
        db 82,101,100,32,62,50,32,102,114,97,109,101,115,32,100,114,97,103,44,32,62,49,32,111,116,104,101,114,46,32,73,110,99,108,117,100,101,115,32,112,111,108,108,105,110,103,44,32,101,120,99,108,117,100,101,115,32,112,97,110,101,108,46,0
vmode_L_str_99:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,117,112,108,111,97,100,115,32,32,32,32,70,49,50,32,102,111,114,32,102,108,105,112,115,32,105,110,32,86,77,79,68,69,0
vmode_L_str_100:
        db 83,112,97,99,101,32,116,111,32,115,97,109,112,108,101,32,32,32,32,84,97,98,32,102,111,114,32,115,117,109,109,97,114,121,32,32,32,32,70,49,50,32,102,111,114,32,102,108,105,112,115,32,105,110,32,86,77,79,68,69,0
vmode_L_str_101:
        db 32,109,115,0
vmode_L_str_102:
        db 78,111,32,115,97,109,112,108,101,115,0
vmode_L_str_103:
        db 32,120,32,0
vmode_L_str_104:
        db 86,105,101,119,58,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_105:
        db 86,105,101,119,58,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_106:
        db 86,105,101,119,58,32,70,105,108,108,0
vmode_L_str_107:
        db 86,105,101,119,58,32,70,105,116,0
vmode_L_str_108:
        db 70,57,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_109:
        db 70,57,32,32,83,104,111,119,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_110:
        db 70,49,48,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_111:
        db 70,49,48,32,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_112:
        db 79,110,108,121,32,116,104,101,32,116,97,115,107,98,97,114,32,109,111,118,101,115,46,0
vmode_L_str_113:
        db 70,49,50,32,32,70,108,105,112,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_114:
        db 70,49,50,32,32,70,108,105,112,32,108,105,118,101,32,47,32,79,102,102,0
vmode_L_str_115:
        db 70,49,50,32,32,70,108,105,112,32,97,114,109,101,100,32,47,32,79,102,102,0
vmode_L_str_116:
        db 70,49,50,32,32,84,114,121,32,112,97,103,101,32,102,108,105,112,115,0
vmode_L_str_117:
        db 67,80,85,32,99,111,112,121,32,111,110,108,121,0
vmode_L_str_118:
        db 71,80,85,32,99,111,112,121,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_119:
        db 66,32,32,68,117,97,108,32,71,80,85,32,99,111,112,121,32,47,32,79,102,102,0
vmode_L_str_120:
        db 66,32,32,71,80,85,32,99,111,112,121,32,108,105,118,101,32,47,32,79,102,102,0
vmode_L_str_121:
        db 66,32,32,84,101,115,116,105,110,103,32,71,80,85,32,99,111,112,121,0
vmode_L_str_122:
        db 66,32,32,84,114,121,32,71,80,85,32,99,111,112,121,0
vmode_L_str_123:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,80,65,84,32,87,67,0
vmode_L_str_124:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,100,101,102,97,117,108,116,0
vmode_L_str_125:
        db 67,117,114,115,111,114,58,32,73,110,116,101,108,32,104,97,114,100,119,97,114,101,0
vmode_L_str_126:
        db 67,117,114,115,111,114,58,32,115,111,102,116,119,97,114,101,0
vmode_L_str_127:
        db 78,111,32,98,108,97,99,107,32,98,111,114,100,101,114,115,46,0
vmode_L_str_128:
        db 53,37,32,109,97,114,103,105,110,32,111,110,32,101,97,99,104,32,101,100,103,101,0
vmode_L_str_129:
        db 84,97,115,107,98,97,114,32,111,102,102,32,115,99,114,101,101,110,63,0
vmode_L_str_130:
        db 80,114,101,115,115,32,70,57,32,102,111,114,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_131:
        db 73,110,116,101,108,32,68,80,45,0
vmode_L_str_132:
        db 32,32,32,80,105,112,101,32,0
vmode_L_str_133:
        db 32,32,32,0
vmode_L_str_134:
        db 32,98,112,99,0
vmode_L_str_135:
        db 32,32,32,65,85,88,32,0
vmode_L_str_136:
        db 82,101,102,114,101,115,104,58,32,0
vmode_L_str_137:
        db 32,72,122,0
vmode_L_str_138:
        db 76,105,110,107,58,32,0
vmode_L_str_139:
        db 32,77,72,122,32,120,0
vmode_L_str_140:
        db 32,32,32,82,101,116,114,121,32,0
        align 16
draw_dp_link.faults:
        dq 0
        dq vmode_L_str_141
        dq vmode_L_str_142
        dq vmode_L_str_143
        dq vmode_L_str_144
        dq vmode_L_str_145
        dq vmode_L_str_146
        dq vmode_L_str_147
        dq vmode_L_str_148
vmode_L_str_141:
        db 78,111,32,65,85,88,32,114,111,117,116,101,0
vmode_L_str_142:
        db 65,85,88,32,98,117,115,121,0
vmode_L_str_143:
        db 65,85,88,32,116,105,109,101,111,117,116,0
vmode_L_str_144:
        db 65,85,88,32,114,101,99,101,105,118,101,32,101,114,114,111,114,0
vmode_L_str_145:
        db 65,85,88,32,100,101,102,101,114,32,108,105,109,105,116,0
vmode_L_str_146:
        db 65,85,88,32,114,101,113,117,101,115,116,32,114,101,106,101,99,116,101,100,0
vmode_L_str_147:
        db 73,110,118,97,108,105,100,32,68,80,67,68,32,114,101,115,112,111,110,115,101,0
vmode_L_str_148:
        db 65,85,88,32,99,111,110,116,114,111,108,108,101,114,32,115,116,97,108,108,101,100,0
vmode_L_str_149:
        db 68,105,115,112,108,97,121,80,111,114,116,32,100,105,115,99,111,110,110,101,99,116,101,100,0
vmode_L_str_150:
        db 67,104,101,99,107,105,110,103,32,114,101,99,101,105,118,101,114,0
vmode_L_str_151:
        db 82,101,99,111,118,101,114,105,110,103,32,108,105,110,107,32,99,108,111,99,107,0
vmode_L_str_152:
        db 69,113,117,97,108,105,122,105,110,103,32,108,97,110,101,115,0
vmode_L_str_153:
        db 86,101,114,105,102,121,105,110,103,32,108,105,110,107,0
vmode_L_str_154:
        db 76,105,110,107,32,114,101,99,111,118,101,114,121,32,102,97,105,108,101,100,0
vmode_L_str_155:
        db 82,101,99,101,105,118,101,114,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_156:
        db 76,105,110,107,32,99,111,110,102,105,103,117,114,97,116,105,111,110,32,109,105,115,109,97,116,99,104,0
vmode_L_str_157:
        db 76,97,110,101,115,32,117,110,108,111,99,107,101,100,32,111,114,32,109,105,115,97,108,105,103,110,101,100,0
vmode_L_str_158:
        db 76,105,110,107,32,114,101,116,114,97,105,110,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_159:
        db 76,105,110,107,32,109,97,116,99,104,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_160:
        db 70,114,97,109,101,32,99,111,117,110,116,101,114,58,32,0
        align 16
draw_dp_audio.reasons:
        dq 0
        dq vmode_L_str_161
        dq vmode_L_str_162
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
vmode_L_str_161:
        db 100,105,115,112,108,97,121,32,112,97,116,104,32,105,110,97,99,116,105,118,101,0
vmode_L_str_162:
        db 112,111,119,101,114,32,119,101,108,108,32,111,102,102,0
vmode_L_str_163:
        db 114,101,103,105,115,116,101,114,115,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_164:
        db 108,105,110,107,32,116,114,97,105,110,105,110,103,0
vmode_L_str_165:
        db 72,80,68,32,108,111,119,0
vmode_L_str_166:
        db 68,80,67,68,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_167:
        db 108,105,110,107,32,99,111,110,102,105,103,32,109,105,115,109,97,116,99,104,0
vmode_L_str_168:
        db 108,97,110,101,115,32,110,111,116,32,108,111,99,107,101,100,0
vmode_L_str_169:
        db 108,105,110,107,32,99,104,97,110,103,101,100,0
vmode_L_str_170:
        db 114,101,97,100,105,110,103,32,69,68,73,68,0
vmode_L_str_171:
        db 69,68,73,68,32,114,101,97,100,32,102,97,105,108,101,100,0
vmode_L_str_172:
        db 102,114,97,109,101,32,99,111,117,110,116,101,114,32,115,116,117,99,107,0
vmode_L_str_173:
        db 110,111,32,100,105,115,112,108,97,121,32,99,111,100,101,99,0
vmode_L_str_174:
        db 117,110,115,117,112,112,111,114,116,101,100,32,99,111,100,101,99,32,73,68,0
vmode_L_str_175:
        db 99,111,100,101,99,32,112,111,119,101,114,32,102,97,105,108,101,100,0
vmode_L_str_176:
        db 99,111,100,101,99,32,114,111,117,116,101,32,102,97,105,108,101,100,0
vmode_L_str_177:
        db 97,117,100,105,111,32,99,108,111,99,107,32,102,97,105,108,101,100,0
vmode_L_str_178:
        db 112,105,110,32,101,110,97,98,108,101,32,102,97,105,108,101,100,0
vmode_L_str_179:
        db 99,111,100,101,99,32,115,116,97,116,101,32,108,111,115,116,0
vmode_L_str_180:
        db 119,97,107,101,32,99,108,101,97,110,117,112,0
vmode_L_str_181:
        db 99,111,100,101,99,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_182:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,111,102,102,0
vmode_L_str_183:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,119,97,105,116,105,110,103,32,102,111,114,32,108,105,110,107,0
vmode_L_str_184:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,121,110,99,105,110,103,0
vmode_L_str_185:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,116,101,114,101,111,32,52,56,32,107,72,122,0
vmode_L_str_186:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,110,111,32,80,67,77,32,105,110,32,69,68,73,68,0
vmode_L_str_187:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,72,68,65,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_188:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,0
vmode_L_str_189:
        db 70,56,32,32,84,101,115,116,32,115,112,101,97,107,101,114,115,58,32,108,101,102,116,32,116,104,101,110,32,114,105,103,104,116,0
vmode_L_str_190:
        db 70,56,32,32,85,110,109,117,116,101,32,111,114,32,114,97,105,115,101,32,118,111,108,117,109,101,32,102,105,114,115,116,0
vmode_L_str_191:
        db 70,56,32,32,68,80,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_192:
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
