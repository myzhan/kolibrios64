; Generated native x86-64 assembly.
vmode_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1160
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 22413882
        mov ecx, 7078068
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_230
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
        pop r13
vmode_LBB0_3:
        mov r14d, r13d
vmode_LBB0_4:
        mov r15, qword[test_label]
        cmp qword[test_deadline], 0
        je vmode_LBB0_16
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
        jb vmode_LBB0_14
        cmp rbx, 3
        je vmode_LBB0_8
        cmp dword[sent], 0
        jne vmode_LBB0_14
vmode_LBB0_8:
        mov esi, 164
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, qword[test_deadline]
        jge vmode_LBB0_14
        cmp rbx, 3
        jne vmode_LBB0_16
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_13
        mov rbx, rax
        mov eax, dword[sent]
        je vmode_LBB0_73
        test eax, eax
        jne vmode_LBB0_73
vmode_LBB0_13:
        lea rdi, [vmode_L_str_2]
        jmp vmode_LBB0_15
vmode_LBB0_14:
        lea rdi, [vmode_L_str_1]
vmode_LBB0_15:
        call stop_test
vmode_LBB0_16:
        test r14d, r14d
        jne vmode_LBB0_18
        cmp r15, qword[test_label]
        je vmode_LBB0_114
vmode_LBB0_18:
        xor edi, edi
        xor esi, esi
        mov edx, 570
        mov ecx, 342
        mov r8d, 15790320
        call box
        cmp dword[timing], 0
        je vmode_LBB0_34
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
        mov r8d, 3104
        push 13
        pop rdi
        push 94
        pop rsi
        push 11
        pop rdx
        lea r14, [stats]
        mov rcx, r14
        call native_call
        test rax, rax
        jne vmode_LBB0_36
        mov rsi, qword[stats]
        test rsi, rsi
        je vmode_LBB0_36
        cmp qword[stats+24], 0
        je vmode_LBB0_36
        cmp qword[stats+8], 0
        je vmode_LBB0_36
        cmp rsi, 64
        mov rcx, rsi
        push 64
        pop rax
        cmovae rcx, rax
        sub esi, ecx
        mov qword[rbp - 88], rcx
        lea eax, [4*rcx]
        mov qword[rbp - 96], rax
        xor r15d, r15d
        mov dword[rbp - 56], 0
        xor r12d, r12d
        mov dword[rbp - 60], 0
        mov dword[rbp - 64], 0
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
vmode_LBB0_24:
        cmp qword[rbp - 96], r15
        je vmode_LBB0_37
        mov dword[rbp - 76], r12d
        mov qword[rbp - 72], rsi
        mov eax, esi
        and eax, 63
        imul rbx, rax, 48
        mov rdi, qword[rbx + r14 + 40]
        call tenths
        mov dword[rbp + r15 - 944], eax
        mov rdi, qword[rbx + r14 + 48]
        call tenths
        mov dword[rbp + r15 - 352], eax
        mov rdi, qword[rbx + r14 + 56]
        mov rax, qword[rbx + r14 + 72]
        mov ecx, eax
        and ecx, 3
        xor r12d, r12d
        cmp rcx, 1
        sete r14b
        xor r13d, r13d
        cmp rcx, 2
        sete dl
        bt eax, 2
        adc dword[rbp - 60], 0
        movzx eax, ah
        mov ecx, dword[rbp - 56]
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 56], ecx
        test rdi, rdi
        je vmode_LBB0_30
        mov byte[rbp - 41], dl
        call tenths
        mov edx, dword[rbp - 52]
        mov ecx, edx
        inc edx
        mov dword[rbp - 52], edx
        mov dword[rbp + 4*rcx - 688], eax
        test r15, r15
        je vmode_LBB0_31
        mov rsi, qword[rbp - 72]
        lea eax, [rsi - 1]
        and eax, 63
        imul rax, rax, 48
        lea rdx, [stats]
        cmp qword[rax + rdx + 56], 0
        je vmode_LBB0_32
        lea rcx, [rbx + rdx]
        add rcx, 32
        add rax, rdx
        add rax, 32
        mov rdi, qword[rcx]
        sub rdi, qword[rax]
        jbe vmode_LBB0_32
        call tenths
        mov rsi, qword[rbp - 72]
        mov edx, dword[rbp - 48]
        mov ecx, edx
        inc edx
        mov dword[rbp - 48], edx
        mov dword[rbp + 4*rcx - 1200], eax
        jmp vmode_LBB0_32
vmode_LBB0_30:
        mov rsi, qword[rbp - 72]
        jmp vmode_LBB0_33
vmode_LBB0_31:
        mov rsi, qword[rbp - 72]
vmode_LBB0_32:
        mov dl, byte[rbp - 41]
vmode_LBB0_33:
        mov r12b, r14b
        add dword[rbp - 64], r12d
        mov r13b, dl
        mov r12d, dword[rbp - 76]
        add r12d, r13d
        add r15, 4
        inc esi
        lea r14, [stats]
        jmp vmode_LBB0_24
vmode_LBB0_34:
        movzx ebx, byte[display_info]
        cmp qword[scanout], 0
        jle vmode_LBB0_38
        cmp ebx, 1
        lea rcx, [vmode_L_str_9]
        lea rax, [vmode_L_str_8]
        cmove rcx, rax
        push 16
        pop r14
        mov edi, r14d
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        lea r15, [rbp - 352]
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
        jmp vmode_LBB0_39
vmode_LBB0_36:
        push 16
        pop rdi
        push 52
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_36]
        call draw_text
        jmp vmode_LBB0_113
vmode_LBB0_37:
        lea r15, [rbp - 432]
        mov rdi, r15
        lea rsi, [vmode_L_str_37]
        call append
        mov rbx, rax
        mov rdi, qword[stats+8]
        call tenths
        mov rdi, rbx
        mov esi, eax
        call millis
        mov rdi, rax
        lea rsi, [vmode_L_str_38]
        call append
        mov rdi, rax
        mov r13, qword[rbp - 88]
        mov esi, r13d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_39]
        call append
        mov rdi, rax
        mov r14d, dword[rbp - 52]
        mov esi, r14d
        call number
        push 16
        pop rbx
        mov edi, ebx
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
        mov edi, ebx
        push 80
        pop r15
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_40]
        call draw_text
        mov edi, 262
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_41]
        call draw_text
        mov edi, 412
        mov esi, r15d
        mov edx, 3303044
        lea rcx, [vmode_L_str_42]
        call draw_text
        push 108
        pop rdi
        lea rsi, [vmode_L_str_43]
        lea rdx, [rbp - 944]
        mov ecx, r13d
        call percentile
        mov edi, 134
        lea rsi, [vmode_L_str_44]
        lea rdx, [rbp - 352]
        mov ecx, r13d
        call percentile
        mov edi, 160
        lea rsi, [vmode_L_str_45]
        lea rdx, [rbp - 688]
        mov ecx, r14d
        call percentile
        mov edi, 186
        lea rsi, [vmode_L_str_46]
        lea rdx, [rbp - 1200]
        mov ecx, dword[rbp - 48]
        call percentile
        lea r14, [rbp - 432]
        mov rdi, r14
        lea rsi, [vmode_L_str_47]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 60]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_48]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 64]
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_49]
        call append
        mov rdi, rax
        mov esi, r12d
        call number
        mov edi, ebx
        mov esi, 222
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov rdi, r14
        lea rsi, [vmode_L_str_50]
        call append
        mov esi, dword[stats+16]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_51]
        call append
        mov rdi, rax
        mov esi, dword[rbp - 56]
        call number
        mov edi, ebx
        mov esi, 248
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov edi, ebx
        mov esi, 284
        mov edx, 1184274
        lea rcx, [vmode_L_str_52]
        call draw_text
        mov edi, ebx
        mov esi, 310
        mov edx, 1184274
        lea rcx, [vmode_L_str_53]
        call draw_text
        push 1
        pop r13
        jmp vmode_LBB0_113
vmode_LBB0_38:
        push 16
        pop rdi
        mov esi, edi
        mov edx, 11942471
        lea rcx, [vmode_L_str_7]
vmode_LBB0_39:
        call draw_text
        mov rax, qword[scanout]
        cmp ebx, 2
        jne vmode_LBB0_48
        test rax, rax
        jle vmode_LBB0_48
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
        js vmode_LBB0_63
        mov ebx, eax
        lea rcx, [vmode_L_str_57]
        cmp eax, 3
        je vmode_LBB0_45
        lea rcx, [vmode_L_str_58]
        cmp ebx, 2
        je vmode_LBB0_45
        cmp ebx, 1
        lea rcx, [vmode_L_str_60]
        lea rax, [vmode_L_str_59]
        cmove rcx, rax
vmode_LBB0_45:
        mov edi, 336
        push 16
        pop rsi
        mov edx, 3303044
        call draw_text
        cmp ebx, 2
        mov ecx, 14869736
        mov r14d, 14348026
        cmove ecx, r14d
        lea r8, [vmode_L_str_62]
        lea rax, [vmode_L_str_61]
        cmove r8, rax
        mov edi, 336
        push 40
        pop rsi
        mov edx, 216
        call button
        test byte[display_info+2], 1
        jne vmode_LBB0_58
        mov edi, 336
        mov esi, 138
        mov edx, 1184274
        cmp ebx, 2
        jne vmode_LBB0_61
        lea rcx, [vmode_L_str_71]
        jmp vmode_LBB0_62
vmode_LBB0_48:
        cmp ebx, 1
        jne vmode_LBB0_105
        test rax, rax
        jle vmode_LBB0_105
        bt dword[display_info], 8
        lea rcx, [vmode_L_str_14]
        lea rax, [vmode_L_str_15]
        cmovae rcx, rax
        mov edi, 296
        push 16
        pop rbx
        mov esi, ebx
        mov edx, 3303044
        call draw_text
        cmp qword[display_info+8], 0
        je vmode_LBB0_52
        lea r14, [rbp - 352]
        mov rdi, r14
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
        mov rcx, r14
        call draw_text
vmode_LBB0_52:
        mov r13d, ebx
        xor ebx, ebx
vmode_LBB0_53:
        mov eax, ebx
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp rbx, 9
        je vmode_LBB0_55
        imul eax, eax, 549
        mov r14d, r13d
        sub r14d, eax
        lea rax, [presets]
        mov r15d, dword[rax + 8*rbx]
        mov r12d, dword[rax + 8*rbx + 4]
        lea rdi, [rbp - 352]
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
        lea r8, [rbp - 352]
        call button
        inc rbx
        add r13d, 183
        jmp vmode_LBB0_53
vmode_LBB0_55:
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
        lea r15, [rbp - 352]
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
        jb vmode_LBB0_60
        bt eax, 9
        push 1
        pop r13
        jb vmode_LBB0_76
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
        jmp vmode_LBB0_77
vmode_LBB0_58:
        cmp ebx, 3
        mov ecx, 14869736
        cmove ecx, r14d
        lea r8, [vmode_L_str_64]
        lea rax, [vmode_L_str_63]
        cmove r8, rax
        mov edi, 336
        mov esi, 134
        mov edx, 216
        call button
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_65]
        call draw_text
        mov edi, 336
        mov esi, 188
        mov edx, 1184274
        lea rcx, [vmode_L_str_66]
        call draw_text
        mov rax, qword[display_info]
        bt eax, 12
        jae vmode_LBB0_63
        bt eax, 18
        lea rcx, [vmode_L_str_67]
        lea rax, [vmode_L_str_68]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 256
        mov edx, 3303044
        call draw_text
        bt dword[display_info], 17
        lea rcx, [vmode_L_str_69]
        lea rax, [vmode_L_str_70]
        cmovae rcx, rax
        mov edi, 336
        mov esi, 230
        mov edx, 3303044
        jmp vmode_LBB0_62
vmode_LBB0_60:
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
        call draw_text
        push 1
        pop r13
        jmp vmode_LBB0_105
vmode_LBB0_61:
        lea rcx, [vmode_L_str_72]
        call draw_text
        mov edi, 336
        mov esi, 164
        mov edx, 1184274
        lea rcx, [vmode_L_str_73]
vmode_LBB0_62:
        call draw_text
vmode_LBB0_63:
        test byte[display_info+1], 16
        jne vmode_LBB0_65
        xor r14d, r14d
        jmp vmode_LBB0_88
vmode_LBB0_65:
        lea rdi, [rbp - 688]
        call query_dp_link
        test rax, rax
        js vmode_LBB0_87
        mov r14, rax
        mov r12, qword[rbp - 688]
        mov r13d, r12d
        mov eax, 255
        and r13d, eax
        mov ebx, r12d
        shr ebx, 8
        and ebx, eax
        mov r15d, r12d
        shr r15d, 16
        and r15d, eax
        lea rdi, [rbp - 944]
        lea rsi, [vmode_L_str_74]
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
        lea rsi, [vmode_L_str_75]
        call append
        mov ecx, r12d
        shr ecx, 24
        add cl, 65
        cmp r12d, 436207616
        movzx ecx, cl
        cmovae ecx, r13d
        mov byte[rax], cl
        lea rdi, [rax + 1]
        lea rsi, [vmode_L_str_76]
        call append
        mov rdi, rax
        mov esi, r15d
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_77]
        call append
        push 16
        pop r15
        mov edi, r15d
        mov esi, 138
        mov edx, 3303044
        lea r13, [rbp - 944]
        mov rcx, r13
        call draw_text
        mov rdi, r13
        lea rsi, [vmode_L_str_78]
        call append
        mov rdi, rax
        mov rax, r14
        xor edx, edx
        mov r12d, 1000
        div r12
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
        lea rsi, [vmode_L_str_79]
        call append
        mov edi, r15d
        mov esi, 164
        mov edx, 1184274
        mov rcx, r13
        call draw_text
        mov rdi, r13
        lea rsi, [vmode_L_str_80]
        call append
        mov rdi, rax
        mov rax, qword[rbp - 680]
        xor edx, edx
        div r12
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_81]
        call append
        mov rdi, rax
        mov esi, ebx
        call number
        mov edi, r15d
        mov esi, 190
        mov edx, 1184274
        mov rcx, r13
        call draw_text
        mov rax, qword[rbp - 672]
        mov esi, eax
        shr esi, 3
        and esi, 7
        lea rcx, [vmode_L_str_82]
        cmp esi, 1
        je vmode_LBB0_86
        cmp esi, 2
        je vmode_LBB0_85
        cmp esi, 3
        je vmode_LBB0_78
        cmp esi, 4
        je vmode_LBB0_80
        cmp esi, 5
        je vmode_LBB0_79
        cmp esi, 6
        jne vmode_LBB0_81
        lea rcx, [vmode_L_str_87]
        jmp vmode_LBB0_86
vmode_LBB0_73:
        test rbx, rbx
        jne vmode_LBB0_142
        cmp eax, 48
        mov r12d, 256
        jne vmode_LBB0_143
        and qword[test_deadline], 0
        lea rax, [vmode_L_str_3]
        jmp vmode_LBB0_151
vmode_LBB0_76:
        push 16
        pop rdi
        mov esi, 254
        mov edx, 1184274
        lea rcx, [vmode_L_str_23]
vmode_LBB0_77:
        call draw_text
        jmp vmode_LBB0_105
vmode_LBB0_78:
        lea rcx, [vmode_L_str_84]
        jmp vmode_LBB0_86
vmode_LBB0_79:
        lea rcx, [vmode_L_str_86]
        jmp vmode_LBB0_86
vmode_LBB0_80:
        lea rcx, [vmode_L_str_85]
        jmp vmode_LBB0_86
vmode_LBB0_81:
        lea rcx, [vmode_L_str_88]
        test al, 1
        je vmode_LBB0_86
        lea rcx, [vmode_L_str_89]
        test al, 2
        je vmode_LBB0_86
        lea rcx, [vmode_L_str_90]
        test al, 4
        je vmode_LBB0_86
        test al, 64
        lea rcx, [vmode_L_str_91]
        lea rdx, [vmode_L_str_92]
        cmove rcx, rdx
        jmp vmode_LBB0_86
vmode_LBB0_85:
        lea rcx, [vmode_L_str_83]
vmode_LBB0_86:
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
        mov edi, r15d
        mov esi, 216
        call draw_text
        lea rbx, [rbp - 944]
        mov rdi, rbx
        lea rsi, [vmode_L_str_93]
        call append
        mov esi, dword[rbp - 668]
        mov rdi, rax
        call number
        mov edi, r15d
        mov esi, 242
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        push 1
        pop r13
vmode_LBB0_87:
        mov r14b, byte[display_info+1]
        and r14b, 16
        shr r14b, 4
vmode_LBB0_88:
        mov esi, 220
        push 13
        pop rdi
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
        jne vmode_LBB0_90
        test r15d, r15d
        je vmode_LBB0_105
vmode_LBB0_90:
        test rax, rax
        js vmode_LBB0_92
        movzx ebx, al
        jmp vmode_LBB0_93
vmode_LBB0_92:
        mov esi, 220
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
vmode_LBB0_93:
        lea rcx, [vmode_L_str_115]
        test rbx, rbx
        je vmode_LBB0_101
        cmp rbx, 1
        je vmode_LBB0_98
        cmp rbx, 2
        je vmode_LBB0_99
        cmp rbx, 3
        jne vmode_LBB0_100
        lea rcx, [vmode_L_str_118]
        jmp vmode_LBB0_101
vmode_LBB0_98:
        lea rcx, [vmode_L_str_116]
        jmp vmode_LBB0_101
vmode_LBB0_99:
        lea rcx, [vmode_L_str_117]
        jmp vmode_LBB0_101
vmode_LBB0_100:
        cmp rbx, 4
        lea rcx, [vmode_L_str_120]
        lea rax, [vmode_L_str_119]
        cmove rcx, rax
vmode_LBB0_101:
        lea eax, [r15 - 1]
        cmp eax, 20
        ja vmode_LBB0_103
        lea r12, [rbp - 944]
        mov rdi, r12
        lea rsi, [vmode_L_str_121]
        call append
        mov ecx, r15d
        lea rdx, [draw_dp_audio.reasons]
        mov rsi, qword[rdx + 8*rcx]
        mov rdi, rax
        call append
        mov rcx, r12
vmode_LBB0_103:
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
        je vmode_LBB0_105
        cmp qword[test_deadline], 0
        mov ecx, 14348026
        mov eax, 14869736
        cmove ecx, eax
        mov r8, qword[test_label]
        test r8, r8
        lea rax, [vmode_L_str_122]
        cmove r8, rax
        push 16
        pop rdi
        mov esi, 289
        mov edx, 320
        call button
vmode_LBB0_105:
        cmp qword[scanout], 0
        jle vmode_LBB0_113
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
        jne vmode_LBB0_109
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea r15, [rbp - 352]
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
        jne vmode_LBB0_109
        mov edi, 346
        mov esi, 320
        mov edx, 11942471
        lea rcx, [vmode_L_str_31]
        call draw_text
vmode_LBB0_109:
        test rbx, rbx
        jle vmode_LBB0_113
        cmp rbx, qword[scanout]
        je vmode_LBB0_113
        lea r14, [rbp - 352]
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
        jne vmode_LBB0_113
        mov edi, 336
        mov esi, 250
        mov edx, 216
        mov ecx, 14869736
        lea r8, [vmode_L_str_33]
        call button
vmode_LBB0_113:
        mov edi, 570
        mov esi, 342
        call present
vmode_LBB0_114:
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
        je vmode_LBB0_121
        mov rax, -9223372036854775792
        test rbx, rax
        jne vmode_LBB0_228
        test bl, 1
        je vmode_LBB0_176
        movzx r14d, byte[display_info]
        call key_event
        test ax, ax
        js vmode_LBB0_176
        mov ecx, eax
        shr ecx, 8
        mov edx, dword[timing]
        cmp ecx, 87
        jne vmode_LBB0_125
        cmp r14d, 2
        jne vmode_LBB0_125
        xor edx, 1
        mov dword[timing], edx
        jmp vmode_LBB0_176
vmode_LBB0_121:
        cmp dword[timing], 0
        je vmode_LBB0_123
        xor eax, eax
        jmp vmode_LBB0_124
vmode_LBB0_123:
        cmp qword[test_deadline], 0
        sete cl
        cmp r14, qword[display_info]
        setne al
        or al, cl
vmode_LBB0_124:
        movzx r14d, al
        jmp vmode_LBB0_4
vmode_LBB0_125:
        test edx, edx
        je vmode_LBB0_128
        cmp ecx, 1
        jne vmode_LBB0_176
        and dword[timing], 0
        jmp vmode_LBB0_176
vmode_LBB0_128:
        cmp ecx, 1
        jne vmode_LBB0_133
        test byte[display_info+1], 4
        je vmode_LBB0_228
        push 3
vmode_LBB0_131:
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_176
vmode_LBB0_133:
        lea edx, [rcx - 67]
        cmp edx, 1
        ja vmode_LBB0_135
        xor edi, edi
        cmp ecx, 67
        sete dil
        xor edi, 3
        call toggle_viewport
        jmp vmode_LBB0_176
vmode_LBB0_135:
        cmp ecx, 62
        je vmode_LBB0_159
        cmp ecx, 63
        je vmode_LBB0_153
        cmp ecx, 64
        je vmode_LBB0_157
        cmp ecx, 65
        je vmode_LBB0_155
        cmp ecx, 66
        jne vmode_LBB0_161
        test byte[display_info+1], 16
        je vmode_LBB0_161
        call start_test
        jmp vmode_LBB0_176
vmode_LBB0_142:
        mov r12d, 256
vmode_LBB0_143:
        cmp rbx, 3
        lea r10, [samples]
        lea r11, [test_step.wave]
        jg vmode_LBB0_150
        cmp eax, 47
        ja vmode_LBB0_150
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
vmode_LBB0_146:
        cmp r9, 1024
        je vmode_LBB0_148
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
        movsx eax, word[rax + r11]
        imul eax, edx
        cdq
        idiv r12d
        lea rdx, [rsi + 4*r9]
        mov word[r10 + rdx], ax
        lea rax, [rdi + 4*r9]
        and word[r10 + rax], 0
        inc r9
        jmp vmode_LBB0_146
vmode_LBB0_148:
        mov ecx, 4096
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r10
        push 2
        pop r8
        call native_call
        cmp rax, 4096
        jne vmode_LBB0_152
        inc rbx
        mov eax, dword[sent]
        inc eax
        mov dword[sent], eax
        jmp vmode_LBB0_143
vmode_LBB0_150:
        mov eax, eax
        sub rax, rbx
        cmp rax, 24
        lea rax, [vmode_L_str_6]
        lea rcx, [vmode_L_str_5]
        cmovl rax, rcx
vmode_LBB0_151:
        mov qword[test_label], rax
        jmp vmode_LBB0_16
vmode_LBB0_152:
        lea rdi, [vmode_L_str_4]
        jmp vmode_LBB0_15
vmode_LBB0_153:
        test byte[display_info+1], 2
        jne vmode_LBB0_161
        call cycle_desktop
        jmp vmode_LBB0_176
vmode_LBB0_155:
        test byte[display_info+1], 16
        je vmode_LBB0_161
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
        jmp vmode_LBB0_176
vmode_LBB0_157:
        test byte[display_info+1], 2
        jne vmode_LBB0_161
        call match_output
        jmp vmode_LBB0_176
vmode_LBB0_159:
        test byte[display_info+1], 2
        jne vmode_LBB0_161
        push 5
        jmp vmode_LBB0_131
vmode_LBB0_161:
        cmp r14d, 1
        jne vmode_LBB0_176
        mov edx, eax
        and edx, -41216
        cmp edx, 7168
        jne vmode_LBB0_164
        call primary
        jmp vmode_LBB0_176
vmode_LBB0_164:
        cmp ecx, 61
        jne vmode_LBB0_166
        call secondary
        jmp vmode_LBB0_176
vmode_LBB0_166:
        test byte[display_info+1], 2
        jne vmode_LBB0_176
        cmp ecx, 14
        je vmode_LBB0_170
        cmp ecx, 15
        jne vmode_LBB0_171
        xor byte[focus_axis], 1
        mov byte[replace_field], 1
        jmp vmode_LBB0_176
vmode_LBB0_170:
        mov ecx, dword[focus_axis]
        lea rsi, [dimensions]
        mov eax, dword[rsi + 4*rcx]
        xor edx, edx
        push 10
        pop rdi
        div edi
        mov dword[rsi + 4*rcx], eax
        mov byte[replace_field], 0
        jmp vmode_LBB0_176
vmode_LBB0_171:
        movzx eax, al
        add eax, -48
        cmp eax, 9
        ja vmode_LBB0_176
        mov ecx, dword[focus_axis]
        xor edx, edx
        cmp byte[replace_field], 0
        jne vmode_LBB0_174
        lea rdx, [dimensions]
        mov edx, dword[rdx + 4*rcx]
        cmp edx, 999
        ja vmode_LBB0_175
vmode_LBB0_174:
        imul edx, edx, 10
        add edx, eax
        lea rax, [dimensions]
        mov dword[rax + 4*rcx], edx
vmode_LBB0_175:
        mov byte[replace_field], 0
        and qword[outcome], 0
vmode_LBB0_176:
        mov r14d, r13d
        test bl, 2
        je vmode_LBB0_4
        call click_event
        mov ebx, eax
        movzx r15d, bx
        cmp dword[timing], 0
        je vmode_LBB0_180
        add ebx, -655360
        mov r14d, r13d
        cmp ebx, 1572863
        ja vmode_LBB0_4
        add r15d, -378
        mov r14d, r13d
        cmp r15d, 173
        jbe vmode_LBB0_215
        jmp vmode_LBB0_4
vmode_LBB0_180:
        mov r12, qword[display_info]
        movzx r13d, r12b
        lea eax, [rbx - 786432]
        cmp eax, 1572863
        ja vmode_LBB0_183
        lea eax, [r15 - 176]
        cmp eax, 143
        ja vmode_LBB0_183
        cmp r13d, 2
        je vmode_LBB0_221
vmode_LBB0_183:
        lea r14d, [r15 - 336]
        cmp r14d, 215
        ja vmode_LBB0_187
        call viewport
        test eax, eax
        js vmode_LBB0_187
        lea eax, [rbx - 2621440]
        cmp eax, 1572863
        jbe vmode_LBB0_224
        lea eax, [rbx - 8781824]
        cmp eax, 1572863
        jbe vmode_LBB0_225
vmode_LBB0_187:
        lea ecx, [r15 - 16]
        cmp ecx, 319
        ja vmode_LBB0_190
        lea eax, [rbx - 18939904]
        cmp eax, 1572863
        ja vmode_LBB0_190
        mov eax, r12d
        and eax, 4096
        jne vmode_LBB0_222
vmode_LBB0_190:
        lea eax, [rbx - 20709376]
        cmp eax, 1572863
        ja vmode_LBB0_193
        cmp ecx, 319
        ja vmode_LBB0_193
        mov eax, r12d
        and eax, 512
        je vmode_LBB0_223
vmode_LBB0_193:
        lea eax, [rbx - 19267584]
        cmp eax, 1572863
        ja vmode_LBB0_196
        lea eax, [r15 - 368]
        cmp eax, 193
        ja vmode_LBB0_196
        bt r12d, 9
        push 1
        pop r13
        mov r14d, r13d
        jb vmode_LBB0_4
        jmp vmode_LBB0_216
vmode_LBB0_196:
        lea eax, [rbx - 16384000]
        cmp eax, 1572863
        ja vmode_LBB0_201
        cmp r14d, 215
        ja vmode_LBB0_201
        mov edx, r12d
        and edx, 512
        jne vmode_LBB0_201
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
        pop r13
        mov r14d, r13d
        test rax, rax
        jle vmode_LBB0_4
        mov r14d, r13d
        cmp rax, qword[scanout]
        jne vmode_LBB0_217
        jmp vmode_LBB0_4
vmode_LBB0_201:
        push 1
        pop rdx
        mov r14d, edx
        cmp r13d, 1
        mov r13d, edx
        jne vmode_LBB0_4
        cmp eax, 1572863
        ja vmode_LBB0_205
        cmp ecx, 127
        jbe vmode_LBB0_218
        add r15d, -158
        mov r14d, r13d
        cmp r15d, 127
        ja vmode_LBB0_4
        jmp vmode_LBB0_219
vmode_LBB0_205:
        mov r14d, r13d
        cmp r15d, 16
        jb vmode_LBB0_4
        mov r14d, r13d
        and r12d, 512
        jne vmode_LBB0_4
        lea eax, [rbx - 5505024]
        cmp eax, 6553599
        ja vmode_LBB0_211
        cmp r15d, 552
        ja vmode_LBB0_211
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
        mov r14d, r13d
        cmp edi, 23
        ja vmode_LBB0_4
        mov r14d, r13d
        cmp dx, 170
        jbe vmode_LBB0_220
        jmp vmode_LBB0_4
vmode_LBB0_211:
        add ebx, -13500416
        mov r14d, r13d
        cmp ebx, 1572863
        ja vmode_LBB0_4
        lea eax, [r15 - 70]
        cmp eax, 84
        jb vmode_LBB0_214
        lea eax, [r15 - 232]
        mov r14d, r13d
        cmp eax, 83
        ja vmode_LBB0_4
vmode_LBB0_214:
        xor eax, eax
        cmp r15d, 232
        setae al
        mov dword[focus_axis], eax
        mov byte[replace_field], 1
        jmp vmode_LBB0_3
vmode_LBB0_215:
        and dword[timing], 0
        jmp vmode_LBB0_3
vmode_LBB0_216:
        call cycle_desktop
        jmp vmode_LBB0_3
vmode_LBB0_217:
        push 5
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_3
vmode_LBB0_218:
        call primary
        jmp vmode_LBB0_3
vmode_LBB0_219:
        call secondary
        jmp vmode_LBB0_3
vmode_LBB0_220:
        lea ecx, [rsi + 2*rsi]
        movzx eax, ax
        add eax, ecx
        lea rcx, [presets]
        mov rax, qword[rcx + 8*rax]
        mov qword[dimensions], rax
        and qword[outcome], 0
        jmp vmode_LBB0_3
vmode_LBB0_221:
        mov dword[timing], 1
        jmp vmode_LBB0_2
vmode_LBB0_222:
        call start_test
        jmp vmode_LBB0_2
vmode_LBB0_223:
        call match_output
        jmp vmode_LBB0_2
vmode_LBB0_224:
        push 2
        jmp vmode_LBB0_226
vmode_LBB0_225:
        push 3
vmode_LBB0_226:
        pop rdi
        call toggle_viewport
        jmp vmode_LBB0_2
vmode_LBB0_228:
        xor ebx, ebx
        xor edi, edi
        call stop_test
        test byte[display_info+1], 4
        je vmode_LBB0_231
        push 3
        pop rdi
        xor ebx, ebx
        xor esi, esi
        call change
        jmp vmode_LBB0_231
vmode_LBB0_230:
        push 1
        pop rbx
vmode_LBB0_231:
        mov eax, ebx
        add rsp, 1160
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
        lea rsi, [vmode_L_str_56]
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
        lea rsi, [vmode_L_str_54]
        add rsp, 8
        pop rbx
        pop rbp
        jmp append
percentile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov r15d, ecx
        mov r14, rdx
        mov rcx, rsi
        mov ebx, edi
        push 16
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        test r15d, r15d
        je vmode_LBB10_8
        mov eax, r15d
        push 1
        pop rcx
vmode_LBB10_2:
        cmp rcx, rax
        je vmode_LBB10_9
        mov edx, dword[r14 + 4*rcx]
        mov rsi, rcx
vmode_LBB10_4:
        test rsi, rsi
        je vmode_LBB10_7
        lea edi, [rsi - 1]
        mov edi, dword[r14 + 4*rdi]
        cmp edi, edx
        jbe vmode_LBB10_7
        mov dword[r14 + 4*rsi], edi
        dec rsi
        jmp vmode_LBB10_4
vmode_LBB10_7:
        mov esi, esi
        mov dword[r14 + 4*rsi], edx
        inc rcx
        jmp vmode_LBB10_2
vmode_LBB10_9:
        lea eax, [r15 - 1]
        shr eax, 1
        mov esi, dword[r14 + 4*rax]
        lea r12, [rbp - 80]
        mov rdi, r12
        call millis
        mov edi, 262
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r12
        call draw_text
        imul eax, r15d, 95
        dec eax
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov r14d, dword[r14 + 4*rax]
        mov rdi, r12
        mov esi, r14d
        call millis
        mov rdi, qword[stats+8]
        call tenths
        cmp r14d, eax
        mov eax, 11942471
        mov edx, 3303044
        cmova edx, eax
        mov edi, 412
        mov esi, ebx
        mov rcx, r12
        call draw_text
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vmode_LBB10_8:
        lea rcx, [vmode_L_str_55]
        mov edi, 262
        mov esi, ebx
        mov edx, 1184274
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
viewport:
        push rbp
        mov rbp, rsp
        cmp qword[scanout], 0
        push -1
        pop rax
        jle vmode_LBB11_4
        mov ecx, dword[display_info]
        movzx edx, cl
        cmp edx, 2
        jne vmode_LBB11_4
        mov edx, ecx
        and edx, 8192
        je vmode_LBB11_4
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
vmode_LBB11_4:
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
        jne vmode_LBB12_2
        test byte[display_info+2], 1
        je vmode_LBB12_3
vmode_LBB12_2:
        test eax, eax
        js vmode_LBB12_3
        xor esi, esi
        cmp eax, ebx
        cmovne esi, ebx
        push 10
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp change
vmode_LBB12_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
start_test:
        cmp qword[test_deadline], 0
        je vmode_LBB13_1
        xor edi, edi
        jmp stop_test
vmode_LBB13_1:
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
        ja vmode_LBB13_2
        push 13
        pop rdi
        mov esi, 220
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 4
        jl vmode_LBB13_5
        push 13
        pop rdi
        push 2
        pop rdx
        mov esi, 220
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp vmode_LBB13_6
vmode_LBB13_2:
        lea rax, [vmode_L_str_123]
        jmp vmode_LBB13_9
vmode_LBB13_5:
        cmp rax, 3
        je vmode_LBB13_8
vmode_LBB13_6:
        push 13
        pop rdi
        push 1
        pop rdx
        mov esi, 220
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB13_7
vmode_LBB13_8:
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
        lea rax, [vmode_L_str_125]
        jmp vmode_LBB13_9
vmode_LBB13_7:
        lea rax, [vmode_L_str_124]
vmode_LBB13_9:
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
        jb vmode_LBB16_5
        bt eax, 9
        jb vmode_LBB16_8
        mov eax, dword[dimensions]
        test eax, eax
        je vmode_LBB16_7
        mov esi, dword[dimensions+4]
        test esi, esi
        je vmode_LBB16_7
        shl esi, 16
        or esi, eax
        push 1
        pop rdi
        jmp vmode_LBB16_6
vmode_LBB16_5:
        push 2
        pop rdi
        xor esi, esi
vmode_LBB16_6:
        pop rbp
        jmp change
vmode_LBB16_7:
        or qword[outcome], -1
vmode_LBB16_8:
        pop rbp
        ret
secondary:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB17_3
        bt eax, 9
        jb vmode_LBB17_6
        push 1
        jmp vmode_LBB17_4
vmode_LBB17_3:
        push 3
vmode_LBB17_4:
        pop rdi
        xor esi, esi
        pop rbp
        jmp change
vmode_LBB17_6:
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
        db 78,111,32,99,97,108,105,98,114,97,116,101,100,32,71,79,80,32,115,97,109,112,108,101,115,32,97,118,97,105,108,97,98,108,101,46,0
vmode_L_str_37:
        db 66,117,100,103,101,116,32,0
vmode_L_str_38:
        db 32,32,32,32,32,70,114,97,109,101,115,32,0
vmode_L_str_39:
        db 32,32,32,32,32,68,114,97,103,32,115,97,109,112,108,101,115,32,0
vmode_L_str_40:
        db 67,80,85,32,116,105,109,105,110,103,115,0
vmode_L_str_41:
        db 77,101,100,105,97,110,0
vmode_L_str_42:
        db 57,53,116,104,32,112,99,116,0
vmode_L_str_43:
        db 67,111,109,112,111,115,105,116,105,111,110,0
vmode_L_str_44:
        db 70,114,97,109,101,98,117,102,102,101,114,32,115,117,98,109,105,116,0
vmode_L_str_45:
        db 68,114,97,103,32,115,97,109,112,108,101,32,116,111,32,115,117,98,109,105,116,0
vmode_L_str_46:
        db 68,114,97,103,32,102,114,97,109,101,32,105,110,116,101,114,118,97,108,0
vmode_L_str_47:
        db 80,97,114,116,105,97,108,32,0
vmode_L_str_48:
        db 32,32,32,32,32,80,105,112,101,32,112,97,99,101,100,32,0
vmode_L_str_49:
        db 32,32,32,32,32,87,97,116,99,104,100,111,103,32,0
vmode_L_str_50:
        db 67,111,97,108,101,115,99,101,100,32,112,97,115,115,101,115,32,115,105,110,99,101,32,98,111,111,116,58,32,0
vmode_L_str_51:
        db 32,32,32,32,80,101,97,107,32,104,101,108,112,101,114,115,32,0
vmode_L_str_52:
        db 68,114,97,103,32,116,104,105,115,32,119,105,110,100,111,119,44,32,116,104,101,110,32,112,114,101,115,115,32,83,112,97,99,101,32,102,111,114,32,97,32,110,101,119,32,115,110,97,112,115,104,111,116,46,0
vmode_L_str_53:
        db 84,105,109,105,110,103,32,101,110,100,115,32,97,116,32,67,80,85,32,115,117,98,109,105,115,115,105,111,110,46,32,80,97,110,101,108,32,108,97,116,101,110,99,121,32,105,115,32,101,120,99,108,117,100,101,100,46,0
vmode_L_str_54:
        db 32,109,115,0
vmode_L_str_55:
        db 78,111,32,115,97,109,112,108,101,115,0
vmode_L_str_56:
        db 32,120,32,0
vmode_L_str_57:
        db 86,105,101,119,58,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_58:
        db 86,105,101,119,58,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_59:
        db 86,105,101,119,58,32,70,105,108,108,0
vmode_L_str_60:
        db 86,105,101,119,58,32,70,105,116,0
vmode_L_str_61:
        db 70,57,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_62:
        db 70,57,32,32,83,104,111,119,32,83,97,102,101,32,65,114,101,97,0
vmode_L_str_63:
        db 70,49,48,32,32,82,101,115,116,111,114,101,32,70,105,116,0
vmode_L_str_64:
        db 70,49,48,32,32,73,110,115,101,116,32,112,97,110,101,108,0
vmode_L_str_65:
        db 79,110,108,121,32,116,104,101,32,116,97,115,107,98,97,114,32,109,111,118,101,115,46,0
vmode_L_str_66:
        db 78,111,32,98,108,97,99,107,32,98,111,114,100,101,114,115,46,0
vmode_L_str_67:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,80,65,84,32,87,67,0
vmode_L_str_68:
        db 70,114,97,109,101,98,117,102,102,101,114,58,32,100,101,102,97,117,108,116,0
vmode_L_str_69:
        db 67,117,114,115,111,114,58,32,73,110,116,101,108,32,104,97,114,100,119,97,114,101,0
vmode_L_str_70:
        db 67,117,114,115,111,114,58,32,115,111,102,116,119,97,114,101,0
vmode_L_str_71:
        db 53,37,32,109,97,114,103,105,110,32,111,110,32,101,97,99,104,32,101,100,103,101,0
vmode_L_str_72:
        db 84,97,115,107,98,97,114,32,111,102,102,32,115,99,114,101,101,110,63,0
vmode_L_str_73:
        db 80,114,101,115,115,32,70,57,32,102,111,114,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_74:
        db 73,110,116,101,108,32,68,80,45,0
vmode_L_str_75:
        db 32,32,32,80,105,112,101,32,0
vmode_L_str_76:
        db 32,32,32,0
vmode_L_str_77:
        db 32,98,112,99,0
vmode_L_str_78:
        db 82,101,102,114,101,115,104,58,32,0
vmode_L_str_79:
        db 32,72,122,0
vmode_L_str_80:
        db 76,105,110,107,58,32,0
vmode_L_str_81:
        db 32,77,72,122,32,120,0
vmode_L_str_82:
        db 68,105,115,112,108,97,121,80,111,114,116,32,100,105,115,99,111,110,110,101,99,116,101,100,0
vmode_L_str_83:
        db 67,104,101,99,107,105,110,103,32,114,101,99,101,105,118,101,114,0
vmode_L_str_84:
        db 82,101,99,111,118,101,114,105,110,103,32,108,105,110,107,32,99,108,111,99,107,0
vmode_L_str_85:
        db 69,113,117,97,108,105,122,105,110,103,32,108,97,110,101,115,0
vmode_L_str_86:
        db 86,101,114,105,102,121,105,110,103,32,108,105,110,107,0
vmode_L_str_87:
        db 76,105,110,107,32,114,101,99,111,118,101,114,121,32,102,97,105,108,101,100,0
vmode_L_str_88:
        db 82,101,99,101,105,118,101,114,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_89:
        db 76,105,110,107,32,99,111,110,102,105,103,117,114,97,116,105,111,110,32,109,105,115,109,97,116,99,104,0
vmode_L_str_90:
        db 76,97,110,101,115,32,117,110,108,111,99,107,101,100,32,111,114,32,109,105,115,97,108,105,103,110,101,100,0
vmode_L_str_91:
        db 76,105,110,107,32,114,101,116,114,97,105,110,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_92:
        db 76,105,110,107,32,109,97,116,99,104,101,100,32,97,110,100,32,108,111,99,107,101,100,0
vmode_L_str_93:
        db 70,114,97,109,101,32,99,111,117,110,116,101,114,58,32,0
        align 16
draw_dp_audio.reasons:
        dq 0
        dq vmode_L_str_94
        dq vmode_L_str_95
        dq vmode_L_str_96
        dq vmode_L_str_97
        dq vmode_L_str_98
        dq vmode_L_str_99
        dq vmode_L_str_100
        dq vmode_L_str_101
        dq vmode_L_str_102
        dq vmode_L_str_103
        dq vmode_L_str_104
        dq vmode_L_str_105
        dq vmode_L_str_106
        dq vmode_L_str_107
        dq vmode_L_str_108
        dq vmode_L_str_109
        dq vmode_L_str_110
        dq vmode_L_str_111
        dq vmode_L_str_112
        dq vmode_L_str_113
        dq vmode_L_str_114
vmode_L_str_94:
        db 100,105,115,112,108,97,121,32,112,97,116,104,32,105,110,97,99,116,105,118,101,0
vmode_L_str_95:
        db 112,111,119,101,114,32,119,101,108,108,32,111,102,102,0
vmode_L_str_96:
        db 114,101,103,105,115,116,101,114,115,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_97:
        db 108,105,110,107,32,116,114,97,105,110,105,110,103,0
vmode_L_str_98:
        db 72,80,68,32,108,111,119,0
vmode_L_str_99:
        db 68,80,67,68,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_100:
        db 108,105,110,107,32,99,111,110,102,105,103,32,109,105,115,109,97,116,99,104,0
vmode_L_str_101:
        db 108,97,110,101,115,32,110,111,116,32,108,111,99,107,101,100,0
vmode_L_str_102:
        db 108,105,110,107,32,99,104,97,110,103,101,100,0
vmode_L_str_103:
        db 114,101,97,100,105,110,103,32,69,68,73,68,0
vmode_L_str_104:
        db 69,68,73,68,32,114,101,97,100,32,102,97,105,108,101,100,0
vmode_L_str_105:
        db 102,114,97,109,101,32,99,111,117,110,116,101,114,32,115,116,117,99,107,0
vmode_L_str_106:
        db 110,111,32,100,105,115,112,108,97,121,32,99,111,100,101,99,0
vmode_L_str_107:
        db 117,110,115,117,112,112,111,114,116,101,100,32,99,111,100,101,99,32,73,68,0
vmode_L_str_108:
        db 99,111,100,101,99,32,112,111,119,101,114,32,102,97,105,108,101,100,0
vmode_L_str_109:
        db 99,111,100,101,99,32,114,111,117,116,101,32,102,97,105,108,101,100,0
vmode_L_str_110:
        db 97,117,100,105,111,32,99,108,111,99,107,32,102,97,105,108,101,100,0
vmode_L_str_111:
        db 112,105,110,32,101,110,97,98,108,101,32,102,97,105,108,101,100,0
vmode_L_str_112:
        db 99,111,100,101,99,32,115,116,97,116,101,32,108,111,115,116,0
vmode_L_str_113:
        db 119,97,107,101,32,99,108,101,97,110,117,112,0
vmode_L_str_114:
        db 99,111,100,101,99,32,110,111,116,32,114,101,115,112,111,110,100,105,110,103,0
vmode_L_str_115:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,111,102,102,0
vmode_L_str_116:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,119,97,105,116,105,110,103,32,102,111,114,32,108,105,110,107,0
vmode_L_str_117:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,121,110,99,105,110,103,0
vmode_L_str_118:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,115,116,101,114,101,111,32,52,56,32,107,72,122,0
vmode_L_str_119:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,110,111,32,80,67,77,32,105,110,32,69,68,73,68,0
vmode_L_str_120:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,72,68,65,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_121:
        db 70,55,32,68,80,32,97,117,100,105,111,58,32,0
vmode_L_str_122:
        db 70,56,32,32,84,101,115,116,32,115,112,101,97,107,101,114,115,58,32,108,101,102,116,32,116,104,101,110,32,114,105,103,104,116,0
vmode_L_str_123:
        db 70,56,32,32,85,110,109,117,116,101,32,111,114,32,114,97,105,115,101,32,118,111,108,117,109,101,32,102,105,114,115,116,0
vmode_L_str_124:
        db 70,56,32,32,68,80,32,117,110,97,118,97,105,108,97,98,108,101,0
vmode_L_str_125:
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
        align 8
stats:
        rb 3104
end virtual
