; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
manual_LBB0_1:
        cmp rdx, rcx
        je manual_LBB0_3
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp manual_LBB0_1
manual_LBB0_3:
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
manual_LBB1_1:
        cmp rdx, rcx
        je manual_LBB1_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp manual_LBB1_1
manual_LBB1_3:
        pop rbp
        ret
xmalloc:
        push rbp
        mov rbp, rsp
        call malloc
        test rax, rax
        je manual_LBB2_2
        pop rbp
        ret
manual_LBB2_2:
        lea rdi, [manual_L_str]
        call fail
malloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 16
        pop rax
        lea rcx, [pool]
        xor r15d, r15d
manual_LBB3_1:
        cmp rax, rdi
        jae manual_LBB3_4
        cmp r15, 8
        ja manual_LBB3_4
        add rax, rax
        inc r15
        add rcx, 8
        jmp manual_LBB3_1
manual_LBB3_4:
        cmp rax, rdi
        jae manual_LBB3_7
        cmp rdi, 67108864
        jbe manual_LBB3_9
        xor ebx, ebx
        jmp manual_LBB3_16
manual_LBB3_7:
        mov rbx, qword[rcx]
        test rbx, rbx
        je manual_LBB3_10
        mov rax, qword[rbx]
        mov qword[rcx], rax
        jmp manual_LBB3_15
manual_LBB3_9:
        add edi, 15
        and edi, 268435440
        mov r15, rdi
        mov rax, rdi
manual_LBB3_10:
        mov rcx, qword[used]
        lea r12, [rax + rcx]
        add r12, 16
        cmp r12, qword[capacity]
        jbe manual_LBB3_11
        lea r14, [r12 + 65535]
        and r14, -65536
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB3_16
        mov qword[heap_base], rax
        mov qword[capacity], r14
        mov rcx, qword[used]
        jmp manual_LBB3_14
manual_LBB3_11:
        mov rax, qword[heap_base]
manual_LBB3_14:
        lea rbx, [rax + rcx]
        mov qword[used], r12
        mov qword[rax + rcx + 8], r15
manual_LBB3_15:
        add rbx, 16
manual_LBB3_16:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fail:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [diagnostics]
        call write_string
        call flush_console
        push 1
        pop rdi
        call quit
xrealloc:
        test rdi, rdi
        je manual_LBB5_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov rcx, qword[rdi - 8]
        push 16
        pop r15
        shl r15, cl
        cmp rcx, 10
        cmovae r15, rcx
        cmp rsi, r15
        jbe manual_LBB5_2
        mov rdi, rsi
        call xmalloc
        mov r14, rax
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r15
        call memcpy
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja manual_LBB5_5
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx - 16], rdx
        add rbx, -16
        mov qword[rcx + 8*rax], rbx
        jmp manual_LBB5_5
manual_LBB5_6:
        mov rdi, rsi
        jmp xmalloc
manual_LBB5_2:
        mov r14, rbx
manual_LBB5_5:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je manual_LBB6_3
        mov rax, qword[rdi - 8]
        cmp rax, 9
        ja manual_LBB6_3
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rdi - 16], rdx
        add rdi, -16
        mov qword[rcx + 8*rax], rdi
manual_LBB6_3:
        pop rbp
        ret
xstrdup:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        lea rdi, [rax + 1]
        call xmalloc
        mov rdi, rax
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp strcpy
strcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
manual_LBB8_1:
        mov dl, byte[rsi + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        test dl, dl
        jne manual_LBB8_1
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
manual_LBB9_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne manual_LBB9_1
        pop rbp
        ret
lookup_abbrev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        test rdi, rdi
        je manual_LBB10_1
        mov rbx, rdi
        push 1
        pop r15
        lea r14, [abbrev_list]
manual_LBB10_3:
        lea eax, [r15 - 1]
        cdqe
        mov rsi, qword[r14 + 8*rax]
        test rsi, rsi
        je manual_LBB10_7
        mov rdi, rbx
        call strcmp
        test eax, eax
        je manual_LBB10_6
        add r15d, 2
        jmp manual_LBB10_3
manual_LBB10_1:
        lea rbx, [manual_L_str_85]
        jmp manual_LBB10_7
manual_LBB10_6:
        movsxd rax, r15d
        mov rbx, qword[r14 + 8*rax]
manual_LBB10_7:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
        push -1
        pop rdx
        pop rbp
        jmp strncmp
print_sig:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        push 13
        pop r14
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r10, rax
        mov edx, ebx
        sar edx, 16
        mov ecx, ebx
        shr ecx, 8
        mov eax, 255
        and ecx, eax
        and ebx, eax
        mov r9d, r10d
        sar r9d, 16
        mov r11d, r10d
        shr r11d, 8
        and r11d, eax
        and r10d, eax
        lea rsi, [manual_L_str_86]
        lea r14, [rbp - 80]
        mov rdi, r14
        mov r8d, ebx
        xor eax, eax
        push r10
        push r11
        call sprintf
        pop rax
        pop rcx
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_198]
        mov rdx, r14
        xor eax, eax
        call fprintf
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
sprintf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 248
        lea r10, [rbp - 256]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je manual_LBB13_2
        movaps dqword[rbp - 208], xmm0
        movaps dqword[rbp - 192], xmm1
        movaps dqword[rbp - 176], xmm2
        movaps dqword[rbp - 160], xmm3
        movaps dqword[rbp - 144], xmm4
        movaps dqword[rbp - 128], xmm5
        movaps dqword[rbp - 112], xmm6
        movaps dqword[rbp - 96], xmm7
manual_LBB13_2:
        xorps xmm0, xmm0
        lea rbx, [rbp - 80]
        movaps dqword[rbx + 16], xmm0
        movaps dqword[rbx], xmm0
        mov qword[rbx + 32], rdi
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        mov rdi, rbx
        call format_to
        mov rax, qword[rbx + 32]
        mov byte[rax], 0
        add rsp, 248
        pop rbx
        pop rbp
        ret
fprintf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea r10, [rbp - 208]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je manual_LBB14_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
manual_LBB14_2:
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        call format_to
        add rsp, 208
        pop rbp
        ret
include_file_html:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_87]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
man_page_html:
        push rbp
        mov rbp, rsp
        mov rdi, qword[manual_output]
        test rsi, rsi
        je manual_LBB16_1
        mov rcx, rsi
        lea rsi, [manual_L_str_89]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
manual_LBB16_1:
        lea rsi, [manual_L_str_88]
        xor eax, eax
        pop rbp
        jmp fprintf
ftp_html:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_90]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
www_html:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_91]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
mailto_html:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_92]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
url_html:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_93]
        mov rdx, rcx
        xor eax, eax
        pop rbp
        jmp fprintf
stdinit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        lea r14, [standardchar]
        mov r15, r14
manual_LBB21_1:
        cmp dword[r15], 0
        je manual_LBB21_5
        mov rdi, qword[r15 + 8]
        test rdi, rdi
        je manual_LBB21_4
        call xstrdup
        mov qword[r15 + 8], rax
manual_LBB21_4:
        movsxd rbx, ebx
        imul rax, rbx, 24
        add rax, r14
        mov qword[r15 + 16], rax
        inc ebx
        mov r15, rax
        jmp manual_LBB21_1
manual_LBB21_5:
        lea rax, [standardchar]
        mov qword[chardef], rax
        xor ebx, ebx
        lea r14, [standardstring]
        mov r15, r14
manual_LBB21_6:
        cmp dword[r15], 0
        je manual_LBB21_10
        mov rdi, qword[r15 + 8]
        test rdi, rdi
        je manual_LBB21_9
        call xstrdup
        mov qword[r15 + 8], rax
manual_LBB21_9:
        movsxd rbx, ebx
        imul rax, rbx, 24
        add rax, r14
        mov qword[r15 + 16], rax
        inc ebx
        mov r15, rax
        jmp manual_LBB21_6
manual_LBB21_10:
        lea rax, [standardstring]
        mov qword[strdef], rax
        mov eax, dword[nroff]
        xor ecx, ecx
        test eax, eax
        sete cl
        xor edx, edx
        lea rsi, [standardint]
        mov rdi, rsi
manual_LBB21_11:
        mov r8d, dword[rdi]
        cmp r8d, -667
        je manual_LBB21_15
        mov r9d, eax
        cmp r8d, -666
        je manual_LBB21_16
        test r8d, r8d
        je manual_LBB21_14
        jmp manual_LBB21_17
manual_LBB21_15:
        mov r9d, ecx
manual_LBB21_16:
        mov dword[rdi], r9d
manual_LBB21_17:
        movsxd rdx, edx
        imul r8, rdx, 24
        add r8, rsi
        mov qword[rdi + 16], r8
        mov qword[intdef], r8
        inc edx
        mov rdi, r8
        jmp manual_LBB21_11
manual_LBB21_14:
        lea rax, [standardint]
        mov qword[intdef], rax
        and qword[defdef], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
scan_expression:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[rbp - 44], 0
        mov r13, rsi
        mov r14, rdi
        movzx r12d, byte[rdi]
        cmp r12d, 116
        je manual_LBB22_22
        cmp r12d, 34
        je manual_LBB22_9
        cmp r12d, 39
        je manual_LBB22_9
        cmp r12d, 110
        je manual_LBB22_6
        cmp r12d, 33
        jne manual_LBB22_8
        inc r14
        lea rbx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call scan_expression
        mov r15, rax
        xor edi, edi
        cmp dword[rbx], 0
        sete dil
        jmp manual_LBB22_100
manual_LBB22_6:
        inc r14
        mov edi, dword[nroff]
        jmp manual_LBB22_7
manual_LBB22_8:
        cmp r12b, 32
        jge manual_LBB22_29
manual_LBB22_9:
        mov qword[rbp - 64], r13
        and qword[rbp - 56], 0
        and qword[rbp - 80], 0
        xor eax, eax
        cmp r12b, 92
        sete al
        lea rcx, [rax + 2*rax]
        lea rbx, [r14 + rcx + 1]
        lea rax, [rax + 8*rax]
        lea r15, [r14 + rax]
        add r15, 3
        lea r13, [r14 + 2*rcx]
        add r13, 2
        mov qword[rbp - 72], rbx
manual_LBB22_10:
        cmp byte[rbx], r12b
        je manual_LBB22_14
        cmp r12b, 92
        jne manual_LBB22_13
        mov rdi, rbx
        mov rsi, r14
        push 4
        pop rdx
        call strncmp
        test eax, eax
        je manual_LBB22_14
manual_LBB22_13:
        inc rbx
        inc r15
        inc r13
        jmp manual_LBB22_10
manual_LBB22_14:
        mov byte[rbx], 10
        push 1
        pop rsi
        lea rdx, [rbp - 56]
        mov rdi, qword[rbp - 72]
        call scan_troff
        mov byte[rbx], r12b
        mov rbx, r13
manual_LBB22_15:
        cmp byte[rbx], r12b
        je manual_LBB22_19
        cmp r12b, 92
        jne manual_LBB22_18
        mov rdi, rbx
        mov rsi, r14
        push 4
        pop rdx
        call strncmp
        test eax, eax
        je manual_LBB22_19
manual_LBB22_18:
        inc rbx
        inc r15
        jmp manual_LBB22_15
manual_LBB22_19:
        mov byte[rbx], 10
        lea r14, [rbp - 80]
        mov rdi, r13
        push 1
        pop r13
        mov esi, r13d
        mov rdx, r14
        call scan_troff
        mov edi, r13d
        mov byte[rbx], r12b
        mov r13, qword[rbp - 56]
        mov r14, qword[r14]
        mov rax, r13
        or rax, r14
        je manual_LBB22_99
        test r14, r14
        setne al
        test r13, r13
        setne cl
        and cl, al
        cmp cl, 1
        jne manual_LBB22_23
        mov rdi, r13
        mov rsi, r14
        call strcmp
        xor edi, edi
        test eax, eax
        sete dil
        jmp manual_LBB22_24
manual_LBB22_22:
        inc r14
        push 1
        pop rdi
        sub edi, dword[nroff]
manual_LBB22_7:
        mov r15, r14
        jmp manual_LBB22_100
manual_LBB22_23:
        xor edi, edi
        test r13, r13
        je manual_LBB22_26
manual_LBB22_24:
        mov rax, qword[r13 - 8]
        cmp rax, 9
        ja manual_LBB22_26
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r13 - 16], rdx
        add r13, -16
        mov qword[rcx + 8*rax], r13
manual_LBB22_26:
        test r14, r14
        je manual_LBB22_99
        mov rax, qword[r14 - 8]
        cmp rax, 9
        ja manual_LBB22_99
        mov rcx, r14
        add rcx, -16
        lea rdx, [pool]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r14 - 16], rsi
        mov qword[rdx + 8*rax], rcx
        jmp manual_LBB22_99
manual_LBB22_29:
        cmp r12b, 92
        jne manual_LBB22_31
        cmp byte[r14 + 1], 40
        je manual_LBB22_9
manual_LBB22_31:
        mov qword[rbp - 64], r13
        push 1
        pop r13
        mov r15b, 99
        mov r9d, 4093
        push 2
        pop r10
        mov r11d, 118786
        mov ebx, r13d
manual_LBB22_32:
        test r12b, r12b
        je manual_LBB22_98
        cmp r12b, 32
        je manual_LBB22_98
        movsx eax, r12b
        add eax, -14
        cmp eax, -6
        ja manual_LBB22_98
        movzx eax, r12b
        lea ecx, [rax - 46]
        cmp ecx, 46
        ja manual_LBB22_47
        bt r9, rcx
        jae manual_LBB22_44
        lea rax, [r14 + 1]
        xor ecx, ecx
manual_LBB22_38:
        mov dword[rbp - 56], ecx
        movsx edx, byte[r14]
        lea esi, [rdx - 48]
        cmp esi, 9
        ja manual_LBB22_40
        imul ecx, ecx, 10
        inc r14
        add esi, ecx
        inc rax
        mov ecx, esi
        jmp manual_LBB22_38
manual_LBB22_40:
        xor edi, edi
        mov esi, r13d
        cmp dl, 46
        jne manual_LBB22_54
        xor edi, edi
        mov esi, r13d
manual_LBB22_42:
        movsx edx, byte[rax]
        lea r8d, [rdx - 48]
        cmp r8d, 9
        ja manual_LBB22_53
        imul edx, edi, 10
        add r8d, edx
        imul esi, esi, 10
        inc rax
        mov edi, r8d
        jmp manual_LBB22_42
manual_LBB22_44:
        bt r11, rcx
        jb manual_LBB22_77
        cmp rcx, 46
        jne manual_LBB22_47
        inc r14
        mov rdi, r14
        call scan_escape
        mov r11d, 118786
        push 2
        pop r10
        mov r9d, 4093
        mov r14, rax
        imul ebx, dword[intresult]
        mov dword[rbp - 56], ebx
        movsx eax, byte[rax]
        and eax, -33
        add eax, -65
        cmp eax, 26
        adc r14, 0
        jmp manual_LBB22_79
manual_LBB22_47:
        lea ecx, [rax - 37]
        cmp ecx, 2
        jb manual_LBB22_77
        lea ecx, [rax - 42]
        cmp ecx, 2
        jb manual_LBB22_77
        cmp eax, 40
        je manual_LBB22_78
        cmp eax, 45
        je manual_LBB22_75
        cmp eax, 41
        je manual_LBB22_98
        inc r14
        jmp manual_LBB22_94
manual_LBB22_53:
        mov r14, rax
manual_LBB22_54:
        mov eax, edx
        and al, -33
        movsx eax, al
        add eax, -91
        cmp eax, -26
        jb manual_LBB22_58
        cmp dl, 105
        jne manual_LBB22_57
        imul r8d, ecx, 10
        imul ecx, edi, 10
        mov eax, esi
        cdq
        idiv r10d
        add eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        add ecx, r8d
        xor edi, edi
manual_LBB22_57:
        inc r14
manual_LBB22_58:
        mov eax, esi
        cdq
        idiv r10d
        add eax, edi
        cdq
        idiv esi
        mov esi, eax
        add esi, ecx
        imul esi, ebx
        mov dword[rbp - 56], esi
manual_LBB22_59:
        cmp r15b, 37
        je manual_LBB22_87
        movzx eax, r15b
        cmp eax, 38
        je manual_LBB22_81
        cmp eax, 42
        je manual_LBB22_96
        cmp eax, 43
        je manual_LBB22_95
        cmp eax, 45
        je manual_LBB22_86
        cmp eax, 47
        je manual_LBB22_83
        cmp eax, 58
        je manual_LBB22_80
        cmp eax, 60
        je manual_LBB22_82
        cmp eax, 61
        je manual_LBB22_74
        cmp eax, 62
        je manual_LBB22_89
        cmp eax, 76
        je manual_LBB22_85
        cmp eax, 77
        je manual_LBB22_74
        cmp eax, 78
        je manual_LBB22_90
        cmp eax, 99
        je manual_LBB22_97
        movsx edx, r15b
        xor r15d, r15d
        lea rdi, [diagnostics]
        lea rsi, [manual_L_str_110]
        xor eax, eax
        call fprintf
        mov r11d, 118786
        push 2
        pop r10
        mov r9d, 4093
        jmp manual_LBB22_93
manual_LBB22_74:
        xor eax, eax
        cmp dword[rbp - 44], esi
        sete al
        jmp manual_LBB22_91
manual_LBB22_75:
        test r15b, r15b
        je manual_LBB22_77
        inc r14
        push -1
        pop rbx
        jmp manual_LBB22_94
manual_LBB22_77:
        lea rcx, [r14 + 1]
        add r12b, 16
        cmp byte[r14 + 1], 61
        movzx edx, r12b
        cmove eax, edx
        cmovne rcx, r14
        inc rcx
        mov r14, rcx
        mov r15d, eax
        jmp manual_LBB22_94
manual_LBB22_78:
        inc r14
        mov rdi, r14
        lea rsi, [rbp - 56]
        call scan_expression
        mov r11d, 118786
        push 2
        pop r10
        mov r9d, 4093
        mov r14, rax
        imul ebx, dword[rbp - 56]
        mov dword[rbp - 56], ebx
manual_LBB22_79:
        mov esi, ebx
        jmp manual_LBB22_59
manual_LBB22_80:
        xor eax, eax
        or esi, dword[rbp - 44]
        setne al
        jmp manual_LBB22_91
manual_LBB22_81:
        cmp dword[rbp - 44], 0
        setne al
        test esi, esi
        setne cl
        and cl, al
        movzx eax, cl
        jmp manual_LBB22_91
manual_LBB22_82:
        xor eax, eax
        cmp dword[rbp - 44], esi
        setl al
        jmp manual_LBB22_91
manual_LBB22_83:
        test esi, esi
        je manual_LBB22_92
        mov eax, dword[rbp - 44]
        cdq
        idiv esi
        jmp manual_LBB22_91
manual_LBB22_85:
        xor eax, eax
        cmp dword[rbp - 44], esi
        setle al
        jmp manual_LBB22_91
manual_LBB22_86:
        sub dword[rbp - 44], esi
        jmp manual_LBB22_92
manual_LBB22_87:
        test esi, esi
        je manual_LBB22_92
        mov eax, dword[rbp - 44]
        cdq
        idiv esi
        mov dword[rbp - 44], edx
        jmp manual_LBB22_92
manual_LBB22_89:
        xor eax, eax
        cmp dword[rbp - 44], esi
        setg al
        jmp manual_LBB22_91
manual_LBB22_90:
        xor eax, eax
        cmp dword[rbp - 44], esi
        setge al
manual_LBB22_91:
        mov dword[rbp - 44], eax
manual_LBB22_92:
        xor r15d, r15d
manual_LBB22_93:
        mov ebx, r13d
manual_LBB22_94:
        mov r12b, byte[r14]
        jmp manual_LBB22_32
manual_LBB22_95:
        add dword[rbp - 44], esi
        jmp manual_LBB22_92
manual_LBB22_96:
        imul esi, dword[rbp - 44]
manual_LBB22_97:
        mov dword[rbp - 44], esi
        jmp manual_LBB22_92
manual_LBB22_98:
        xor eax, eax
        cmp r12b, 41
        sete al
        add r14, rax
        mov edi, dword[rbp - 44]
        mov r15, r14
manual_LBB22_99:
        mov r13, qword[rbp - 64]
manual_LBB22_100:
        mov dword[r13], edi
        mov rax, r15
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strncmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
manual_LBB23_1:
        cmp rdx, rcx
        je manual_LBB23_6
        movsx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je manual_LBB23_5
        cmp r8b, r9b
        jne manual_LBB23_5
        inc rcx
        jmp manual_LBB23_1
manual_LBB23_5:
        movsx eax, r9b
        sub r8d, eax
        mov eax, r8d
manual_LBB23_6:
        pop rbp
        ret
scan_troff:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov eax, dword[scan_troff.depth]
        inc eax
        mov dword[scan_troff.depth], eax
        cmp eax, 65
        jae manual_LBB24_100
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        mov rax, qword[buffer]
        mov qword[rbp - 80], rax
        mov eax, dword[buffpos]
        mov dword[rbp - 68], eax
        mov eax, dword[buffmax]
        mov dword[rbp - 64], eax
        mov eax, dword[newline_for_fun]
        mov dword[rbp - 72], eax
        mov eax, dword[scaninbuff]
        mov dword[rbp - 60], eax
        and dword[newline_for_fun], 0
        test rdx, rdx
        je manual_LBB24_6
        mov rdi, qword[rbx]
        test rdi, rdi
        je manual_LBB24_4
        mov qword[buffer], rdi
        call strlen
        lea ecx, [rax + 1]
        jmp manual_LBB24_5
manual_LBB24_4:
        mov edi, 1000
        call xmalloc
        mov qword[buffer], rax
        mov ecx, 1000
        xor eax, eax
manual_LBB24_5:
        mov dword[buffpos], eax
        mov dword[buffmax], ecx
        mov dword[scaninbuff], 1
manual_LBB24_6:
        lea r12, [rbp - 592]
        lea r13, [tabstops]
        xor eax, eax
        mov dword[rbp - 44], 0
manual_LBB24_7:
        cmp byte[end_requested], 0
        movsxd rdx, eax
        jne manual_LBB24_91
        movsx ecx, byte[r14]
        test ecx, ecx
        je manual_LBB24_91
        cmp cl, 10
        jne manual_LBB24_12
        test r15d, r15d
        je manual_LBB24_12
        cmp dword[newline_for_fun], 0
        je manual_LBB24_91
manual_LBB24_12:
        cmp cl, byte[escapesym]
        jne manual_LBB24_16
        test eax, eax
        je manual_LBB24_15
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
manual_LBB24_15:
        inc r14
        mov rdi, r14
        call scan_escape
        mov r14, rax
        xor eax, eax
        jmp manual_LBB24_7
manual_LBB24_16:
        cmp cl, byte[controlsym]
        jne manual_LBB24_21
        cmp byte[r14 - 1], 10
        je manual_LBB24_18
manual_LBB24_21:
        cmp byte[mandoc_line], 1
        jne manual_LBB24_30
        lea esi, [rcx - 65]
        cmp esi, 25
        ja manual_LBB24_30
        movsx esi, byte[r14 + 1]
        add esi, -123
        cmp esi, -26
        jb manual_LBB24_30
        movsx esi, byte[r14 + 2]
        test esi, esi
        je manual_LBB24_30
        cmp sil, 32
        setne dil
        add esi, -14
        cmp esi, -5
        setb sil
        test dil, sil
        je manual_LBB24_26
manual_LBB24_30:
        mov sil, byte[r14 - 1]
        cmp cl, byte[nobreaksym]
        jne manual_LBB24_32
        cmp sil, 10
        jne manual_LBB24_38
manual_LBB24_18:
        test eax, eax
        je manual_LBB24_20
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
manual_LBB24_20:
        inc r14
manual_LBB24_28:
        mov rdi, r14
        call scan_request
        mov r14, rax
        mov eax, 0
        test r15d, r15d
        je manual_LBB24_7
        cmp byte[r14 - 1], 10
        lea rax, [r14 - 1]
        cmove r14, rax
        xor eax, eax
        jmp manual_LBB24_7
manual_LBB24_32:
        cmp sil, 10
        jne manual_LBB24_38
        cmp dword[still_dd], 0
        je manual_LBB24_38
        mov esi, ecx
        and esi, -33
        add esi, -91
        cmp esi, -26
        setb sil
        mov edi, ecx
        add edi, -58
        cmp edi, -10
        setb dil
        test sil, dil
        jne manual_LBB24_38
        test eax, eax
        je manual_LBB24_37
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
manual_LBB24_37:
        lea rdi, [manual_L_str_346]
        call out_html
        and dword[curpos], 0
        and dword[still_dd], 0
        mov cl, byte[r14]
        xor eax, eax
manual_LBB24_38:
        movsxd rdx, eax
        cmp cl, 9
        je manual_LBB24_56
        movzx esi, cl
        cmp esi, 10
        je manual_LBB24_51
        cmp esi, 32
        je manual_LBB24_74
        cmp esi, 34
        je manual_LBB24_50
        cmp esi, 62
        je manual_LBB24_49
        cmp esi, 60
        je manual_LBB24_46
        cmp esi, 38
        jne manual_LBB24_83
        lea ecx, [rax + 1]
        mov byte[rbp + rdx - 592], 38
        movsxd rcx, ecx
        mov dword[rbp + rcx - 592], 997223777
        add eax, 5
        jmp manual_LBB24_86
manual_LBB24_50:
        lea ecx, [rax + 1]
        mov byte[rbp + rdx - 592], 38
        movsxd rcx, ecx
        mov dword[rbp + rcx - 592], 1953461617
        lea ecx, [rax + 5]
        add eax, 6
        jmp manual_LBB24_48
manual_LBB24_46:
        lea ecx, [rax + 1]
        mov byte[rbp + rdx - 592], 38
        movsxd rcx, ecx
        mov word[rbp + rcx - 592], 29804
        jmp manual_LBB24_47
manual_LBB24_49:
        lea ecx, [rax + 1]
        mov byte[rbp + rdx - 592], 38
        movsxd rcx, ecx
        mov word[rbp + rcx - 592], 29799
manual_LBB24_47:
        lea ecx, [rax + 3]
        add eax, 4
manual_LBB24_48:
        movsxd rcx, ecx
        mov byte[rbp + rcx - 592], 59
        jmp manual_LBB24_86
manual_LBB24_56:
        mov qword[rbp - 56], rbx
        mov byte[contained_tab], 1
        test eax, eax
        je manual_LBB24_58
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
manual_LBB24_58:
        mov ecx, dword[curpos]
        lea eax, [rcx + 1]
        mov dword[tabstops+76], eax
        mov eax, dword[maxtstop]
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        shl rax, 2
        xor ebx, ebx
manual_LBB24_59:
        cmp rax, rbx
        je manual_LBB24_60
        cmp dword[rbx + r13], ecx
        jg manual_LBB24_63
        add rbx, 4
        jmp manual_LBB24_59
manual_LBB24_83:
        lea esi, [rcx - 127]
        cmp sil, -95
        jae manual_LBB24_85
        test cl, cl
        js manual_LBB24_85
        jmp manual_LBB24_86
manual_LBB24_74:
        cmp byte[r14 - 1], 10
        je manual_LBB24_76
        cmp dword[rbp - 44], 0
        jne manual_LBB24_76
manual_LBB24_85:
        inc eax
        mov byte[rbp + rdx - 592], cl
        jmp manual_LBB24_86
manual_LBB24_51:
        cmp byte[r14 - 1], 10
        sete sil
        mov ecx, dword[fillout]
        test ecx, ecx
        setne dil
        and dil, sil
        cmp dil, 1
        jne manual_LBB24_53
        lea esi, [rax + 1]
        mov byte[rbp + rdx - 592], 60
        movsxd rdx, esi
        mov word[rbp + rdx - 592], 15952
        add eax, 3
manual_LBB24_53:
        test ecx, ecx
        setne cl
        and cl, byte[contained_tab]
        cmp cl, 1
        jne manual_LBB24_55
        movsxd rcx, eax
        inc eax
        mov byte[rbp + rcx - 592], 60
        cdqe
        mov word[rbp + rax - 592], 21058
        lea eax, [rcx + 3]
        add ecx, 4
        cdqe
        mov byte[rbp + rax - 592], 62
        mov eax, ecx
manual_LBB24_55:
        mov byte[contained_tab], 0
        and dword[curpos], 0
        movsxd rcx, eax
        inc eax
        mov byte[rbp + rcx - 592], 10
        mov dword[rbp - 44], 0
        jmp manual_LBB24_87
manual_LBB24_26:
        test eax, eax
        je manual_LBB24_28
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
        jmp manual_LBB24_28
manual_LBB24_60:
        xor eax, eax
manual_LBB24_66:
        mov rbx, qword[rbp - 56]
        jmp manual_LBB24_90
manual_LBB24_76:
        test eax, eax
        je manual_LBB24_78
        mov byte[rbp + rdx - 592], 0
        mov rdi, r12
        call out_html
manual_LBB24_78:
        cmp dword[rbp - 44], 0
        sete al
        mov edx, dword[fillout]
        test edx, edx
        setne cl
        and cl, al
        mov eax, edx
        cmp cl, 1
        jne manual_LBB24_80
        lea rdi, [manual_L_str_350]
        call out_html
        and dword[curpos], 0
        mov eax, dword[fillout]
manual_LBB24_80:
        test eax, eax
        je manual_LBB24_82
        mov dword[rbp - 44], eax
        lea rdi, [manual_L_str_351]
        call out_html
        xor eax, eax
        jmp manual_LBB24_86
manual_LBB24_63:
        cmp dword[fillout], 0
        je manual_LBB24_64
        lea rdi, [manual_L_str_347]
        call out_html
        mov eax, dword[curpos]
manual_LBB24_71:
        cmp eax, dword[rbx + r13]
        jge manual_LBB24_72
        lea rdi, [manual_L_str_348]
        call out_html
        mov eax, dword[curpos]
        inc eax
        mov dword[curpos], eax
        jmp manual_LBB24_71
manual_LBB24_72:
        lea rdi, [manual_L_str_349]
        mov rbx, qword[rbp - 56]
        jmp manual_LBB24_89
manual_LBB24_82:
        mov byte[rbp - 592], 32
        mov dword[rbp - 44], 0
        push 1
        pop rax
manual_LBB24_86:
        inc dword[curpos]
manual_LBB24_87:
        cmp eax, 481
        jl manual_LBB24_90
        mov eax, eax
        mov byte[rbp + rax - 592], 0
        mov rdi, r12
manual_LBB24_89:
        call out_html
        xor eax, eax
manual_LBB24_90:
        inc r14
        jmp manual_LBB24_7
manual_LBB24_64:
        xor eax, eax
manual_LBB24_65:
        cmp ecx, dword[rbx + r13]
        jge manual_LBB24_66
        movsxd rdx, eax
        inc eax
        mov byte[rbp + rdx - 592], 32
        cmp eax, 481
        jl manual_LBB24_69
        mov eax, eax
        mov byte[rbp + rax - 592], 0
        mov rdi, r12
        call out_html
        xor eax, eax
        mov ecx, dword[curpos]
manual_LBB24_69:
        inc ecx
        mov dword[curpos], ecx
        jmp manual_LBB24_65
manual_LBB24_91:
        test eax, eax
        je manual_LBB24_93
        mov byte[rbp + rdx - 592], 0
        lea rdi, [rbp - 592]
        call out_html
manual_LBB24_93:
        mov rax, qword[buffer]
        test rax, rax
        je manual_LBB24_95
        movsxd rcx, dword[buffpos]
        mov byte[rax + rcx], 0
manual_LBB24_95:
        test r15d, r15d
        je manual_LBB24_97
        cmp byte[r14], 1
        sbb r14, -1
manual_LBB24_97:
        mov eax, dword[rbp - 72]
        mov dword[newline_for_fun], eax
        test rbx, rbx
        je manual_LBB24_99
        mov rax, qword[buffer]
        mov qword[rbx], rax
        mov rax, qword[rbp - 80]
        mov qword[buffer], rax
        mov eax, dword[rbp - 68]
        mov dword[buffpos], eax
        mov eax, dword[rbp - 64]
        mov dword[buffmax], eax
        mov eax, dword[rbp - 60]
        mov dword[scaninbuff], eax
manual_LBB24_99:
        dec dword[scan_troff.depth]
        mov rax, r14
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB24_100:
        lea rdi, [manual_L_str_345]
        call fail
scan_escape:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        and dword[intresult], 0
        mov al, byte[rdi]
        movzx ecx, al
        lea edx, [rcx - 37]
        cmp edx, 2
        jb manual_LBB25_43
        cmp ecx, 10
        je manual_LBB25_43
        cmp ecx, 32
        je manual_LBB25_40
        cmp ecx, 33
        je manual_LBB25_43
        cmp ecx, 125
        je manual_LBB25_50
        cmp ecx, 36
        je manual_LBB25_88
        cmp ecx, 40
        je manual_LBB25_67
        cmp ecx, 42
        je manual_LBB25_86
        cmp ecx, 48
        je manual_LBB25_40
        cmp ecx, 60
        je manual_LBB25_92
        cmp ecx, 62
        je manual_LBB25_41
        xor r14d, r14d
        cmp ecx, 76
        je manual_LBB25_61
        cmp ecx, 92
        je manual_LBB25_56
        cmp ecx, 94
        je manual_LBB25_43
        cmp ecx, 97
        je manual_LBB25_43
        cmp ecx, 98
        je manual_LBB25_61
        cmp ecx, 99
        je manual_LBB25_72
        cmp ecx, 100
        je manual_LBB25_43
        cmp ecx, 101
        je manual_LBB25_91
        cmp ecx, 102
        je manual_LBB25_80
        cmp ecx, 104
        je manual_LBB25_61
        cmp ecx, 107
        je manual_LBB25_42
        cmp ecx, 108
        je manual_LBB25_60
        cmp ecx, 110
        je manual_LBB25_47
        cmp ecx, 111
        je manual_LBB25_61
        cmp ecx, 112
        je manual_LBB25_54
        cmp ecx, 114
        je manual_LBB25_43
        cmp ecx, 115
        je manual_LBB25_83
        cmp ecx, 116
        je manual_LBB25_55
        cmp ecx, 117
        je manual_LBB25_43
        cmp ecx, 118
        je manual_LBB25_61
        cmp ecx, 119
        je manual_LBB25_73
        cmp ecx, 120
        je manual_LBB25_61
        cmp ecx, 122
        je manual_LBB25_52
        cmp ecx, 123
        je manual_LBB25_66
        cmp ecx, 124
        je manual_LBB25_59
        cmp ecx, 34
        jne manual_LBB25_58
manual_LBB25_37:
        inc rbx
        test al, al
        je manual_LBB25_93
        cmp al, 10
        je manual_LBB25_94
        mov al, byte[rbx]
        jmp manual_LBB25_37
manual_LBB25_40:
        inc dword[curpos]
        lea r14, [manual_L_str_304]
        jmp manual_LBB25_44
manual_LBB25_41:
        inc dword[curpos]
        lea r14, [manual_L_str_320]
        jmp manual_LBB25_44
manual_LBB25_42:
        lea rax, [rbx + 3]
        cmp byte[rbx + 1], 40
        lea rbx, [rbx + 1]
        cmove rbx, rax
manual_LBB25_43:
        lea r14, [manual_L_str_310]
manual_LBB25_44:
        cmp byte[skip_escape], 0
        jne manual_LBB25_46
manual_LBB25_45:
        mov rdi, r14
        call out_html
manual_LBB25_46:
        inc rbx
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB25_47:
        movzx ecx, byte[rbx + 1]
        cmp ecx, 43
        je manual_LBB25_102
        cmp ecx, 45
        jne manual_LBB25_105
        push -1
        jmp manual_LBB25_103
manual_LBB25_50:
        mov eax, dword[newline_for_fun]
        lea r14, [manual_L_str_316]
        test eax, eax
        je manual_LBB25_44
        dec eax
        mov dword[newline_for_fun], eax
        jmp manual_LBB25_44
manual_LBB25_52:
        mov al, byte[rbx + 1]
        cmp al, 92
        jne manual_LBB25_95
        add rbx, 2
        mov rdi, rbx
        call scan_escape
        mov rbx, rax
        dec rbx
        lea r14, [manual_L_str_308]
        jmp manual_LBB25_44
manual_LBB25_54:
        and dword[curpos], 0
        lea r14, [manual_L_str_317]
        jmp manual_LBB25_44
manual_LBB25_55:
        mov eax, dword[curpos]
        add eax, 8
        and eax, 65528
        mov dword[curpos], eax
        lea r14, [manual_L_str_318]
        jmp manual_LBB25_44
manual_LBB25_56:
        cmp byte[single_escape], 1
        jne manual_LBB25_58
        dec rbx
        jmp manual_LBB25_90
manual_LBB25_58:
        lea r14, [rbp - 45]
        mov byte[r14], al
        mov byte[r14 + 1], 0
        inc dword[curpos]
        jmp manual_LBB25_44
manual_LBB25_59:
        lea r14, [manual_L_str_305]
        jmp manual_LBB25_44
manual_LBB25_60:
        and dword[curpos], 0
        lea r14, [manual_L_str_314]
manual_LBB25_61:
        mov r13b, byte[rbx + 1]
        add rbx, 2
        mov r12b, byte[output_possible]
        mov r15b, byte[skip_escape]
        mov byte[output_possible], 0
        mov byte[skip_escape], 1
manual_LBB25_62:
        mov al, byte[rbx]
        cmp al, r13b
        je manual_LBB25_65
        inc rbx
        cmp al, byte[escapesym]
        jne manual_LBB25_62
        mov rdi, rbx
        call scan_escape
        mov rbx, rax
        jmp manual_LBB25_62
manual_LBB25_65:
        and r12b, 1
        mov byte[output_possible], r12b
        and r15b, 1
        mov byte[skip_escape], r15b
        je manual_LBB25_45
        jmp manual_LBB25_46
manual_LBB25_66:
        inc dword[newline_for_fun]
        lea r14, [manual_L_str_315]
        jmp manual_LBB25_44
manual_LBB25_67:
        movsx eax, byte[rbx + 1]
        shl eax, 8
        movsx ecx, byte[rbx + 2]
        add rbx, 2
        add eax, ecx
        je manual_LBB25_90
        mov rdx, qword[chardef]
        cmp dword[rdx], 10794
        jne manual_LBB25_145
manual_LBB25_69:
        test rdx, rdx
        je manual_LBB25_137
        cmp dword[rdx], eax
        je manual_LBB25_138
        mov rdx, qword[rdx + 16]
        jmp manual_LBB25_69
manual_LBB25_72:
        mov byte[no_newline_output], 1
        jmp manual_LBB25_90
manual_LBB25_73:
        mov r13b, byte[rbx + 1]
        add rbx, 2
        mov r12b, byte[output_possible]
        mov r14b, byte[skip_escape]
        mov byte[output_possible], 0
        mov byte[skip_escape], 1
        xor r15d, r15d
manual_LBB25_74:
        mov al, byte[rbx]
        cmp al, r13b
        je manual_LBB25_78
        inc rbx
        cmp al, byte[escapesym]
        jne manual_LBB25_77
        mov rdi, rbx
        call scan_escape
        mov rbx, rax
manual_LBB25_77:
        inc r15d
        jmp manual_LBB25_74
manual_LBB25_78:
        and r12b, 1
        mov byte[output_possible], r12b
        mov dword[intresult], r15d
        and r14b, 1
        mov byte[skip_escape], r14b
        jne manual_LBB25_46
        xor r14d, r14d
        jmp manual_LBB25_45
manual_LBB25_80:
        movzx eax, byte[rbx + 1]
        cmp eax, 40
        je manual_LBB25_118
        cmp eax, 92
        jne manual_LBB25_122
        add rbx, 2
        mov rdi, rbx
        call scan_escape
        mov rbx, rax
        dec rbx
        mov edi, dword[intresult]
        jmp manual_LBB25_123
manual_LBB25_83:
        movzx eax, byte[rbx + 1]
        cmp eax, 45
        je manual_LBB25_119
        cmp eax, 43
        jne manual_LBB25_125
        push 1
        jmp manual_LBB25_120
manual_LBB25_86:
        movsx eax, byte[rbx + 1]
        cmp eax, 40
        jne manual_LBB25_96
        movsx ecx, byte[rbx + 2]
        shl ecx, 8
        movsx eax, byte[rbx + 3]
        add rbx, 3
        add eax, ecx
        je manual_LBB25_90
        jmp manual_LBB25_97
manual_LBB25_88:
        mov rax, qword[argument]
        test rax, rax
        je manual_LBB25_90
        movsx rcx, byte[rbx + 1]
        inc rbx
        mov rax, qword[rax + 8*rcx - 392]
        test rax, rax
        lea r14, [manual_L_str_307]
        cmovne r14, rax
        jmp manual_LBB25_44
manual_LBB25_90:
        xor r14d, r14d
        jmp manual_LBB25_44
manual_LBB25_91:
        inc dword[curpos]
        lea r14, [manual_L_str_303]
        jmp manual_LBB25_44
manual_LBB25_92:
        inc dword[curpos]
        lea r14, [manual_L_str_319]
        jmp manual_LBB25_44
manual_LBB25_93:
        dec rbx
manual_LBB25_94:
        dec rbx
        lea r14, [manual_L_str_306]
        jmp manual_LBB25_44
manual_LBB25_95:
        inc rbx
        mov byte[rbp - 45], al
        mov byte[rbp - 44], 0
        lea r14, [manual_L_str_309]
        jmp manual_LBB25_44
manual_LBB25_96:
        inc rbx
        shl eax, 8
        or eax, 32
manual_LBB25_97:
        lea rcx, [strdef]
        xor r14d, r14d
manual_LBB25_98:
        mov rcx, qword[rcx]
        test rcx, rcx
        je manual_LBB25_44
        cmp dword[rcx], eax
        je manual_LBB25_101
        add rcx, 16
        jmp manual_LBB25_98
manual_LBB25_101:
        mov eax, dword[rcx + 4]
        add dword[curpos], eax
        mov r14, qword[rcx + 8]
        jmp manual_LBB25_44
manual_LBB25_102:
        push 1
manual_LBB25_103:
        pop rax
        mov cl, byte[rbx + 2]
        add rbx, 2
        jmp manual_LBB25_106
manual_LBB25_105:
        inc rbx
        xor eax, eax
manual_LBB25_106:
        cmp cl, 40
        jne manual_LBB25_108
        movsx edx, byte[rbx + 1]
        shl edx, 8
        movsx ecx, byte[rbx + 2]
        add rbx, 2
        add ecx, edx
        jmp manual_LBB25_109
manual_LBB25_108:
        movsx ecx, cl
        shl ecx, 8
        or ecx, 32
manual_LBB25_109:
        lea rdx, [intdef]
manual_LBB25_110:
        mov rdx, qword[rdx]
        test rdx, rdx
        je manual_LBB25_113
        cmp dword[rdx], ecx
        je manual_LBB25_117
        add rdx, 16
        jmp manual_LBB25_110
manual_LBB25_113:
        lea r14, [manual_L_str_313]
        cmp ecx, 11878
        je manual_LBB25_139
        cmp ecx, 11891
        jne manual_LBB25_44
        mov eax, dword[current_size]
        jmp manual_LBB25_116
manual_LBB25_117:
        imul eax, dword[rdx + 8]
        add eax, dword[rdx + 4]
        mov dword[rdx + 4], eax
        mov dword[intresult], eax
        lea r14, [manual_L_str_313]
        jmp manual_LBB25_44
manual_LBB25_118:
        movsx eax, byte[rbx + 2]
        shl eax, 8
        movsx edi, byte[rbx + 3]
        add rbx, 3
        add edi, eax
        jmp manual_LBB25_123
manual_LBB25_119:
        push -1
manual_LBB25_120:
        pop r14
        mov al, byte[rbx + 2]
        add rbx, 2
        xor r15d, r15d
        jmp manual_LBB25_126
manual_LBB25_122:
        inc rbx
        movsx edi, al
manual_LBB25_123:
        cmp byte[skip_escape], 0
        jne manual_LBB25_46
        call change_to_font
        mov r14, rax
        jmp manual_LBB25_45
manual_LBB25_125:
        inc rbx
        xor r14d, r14d
        mov r15b, 1
manual_LBB25_126:
        cmp al, 48
        je manual_LBB25_131
        movzx ecx, al
        cmp ecx, 92
        jne manual_LBB25_133
        inc rbx
        mov rdi, rbx
        call scan_escape
        mov rbx, rax
        mov edi, dword[intresult]
        test r15b, r15b
        push 1
        pop rax
        cmovne r14d, eax
manual_LBB25_129:
        test r14d, r14d
        sete al
        test edi, edi
        je manual_LBB25_132
        mov ecx, edi
        add ecx, -10
        jmp manual_LBB25_141
manual_LBB25_131:
        inc rbx
        test r14d, r14d
        sete al
manual_LBB25_132:
        xor edi, edi
        xor ecx, ecx
        jmp manual_LBB25_141
manual_LBB25_133:
        xor edi, edi
manual_LBB25_134:
        movsx eax, al
        lea ecx, [rax - 58]
        cmp ecx, -10
        jb manual_LBB25_129
        xor ecx, ecx
        test edi, edi
        sete cl
        xor edx, edx
        cmp edi, 4
        setl dl
        test r15b, r15b
        cmovne ecx, edx
        test cl, cl
        je manual_LBB25_140
        imul ecx, edi, 10
        lea edi, [rcx + rax]
        add edi, -48
        mov al, byte[rbx + 1]
        inc rbx
        jmp manual_LBB25_134
manual_LBB25_137:
        mov esi, 256
        cdq
        idiv esi
        mov byte[charb], al
        lea r14, [charb]
        mov byte[charb+1], cl
        mov byte[charb+2], 0
        add dword[curpos], 2
        jmp manual_LBB25_44
manual_LBB25_138:
        mov eax, dword[rdx + 4]
        add dword[curpos], eax
        mov r14, qword[rdx + 8]
        jmp manual_LBB25_44
manual_LBB25_139:
        mov eax, dword[current_font]
manual_LBB25_116:
        mov dword[intresult], eax
        jmp manual_LBB25_44
manual_LBB25_140:
        test r14d, r14d
        sete al
        lea ecx, [rdi - 10]
manual_LBB25_141:
        cmp byte[skip_escape], 0
        je manual_LBB25_143
        lea r14, [manual_L_str_312]
        jmp manual_LBB25_144
manual_LBB25_143:
        imul edi, r14d
        test al, al
        cmovne edi, ecx
        call change_to_size
        mov r14, rax
manual_LBB25_144:
        dec rbx
        jmp manual_LBB25_44
manual_LBB25_145:
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_321]
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
run_man2html:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 272
        mov rbx, rdi
        xorps xmm0, xmm0
        movaps dqword[rbp - 48], xmm0
        push 32
        pop rsi
        call strchr
        test rax, rax
        je manual_LBB26_1
        push 34
        pop rsi
        mov rdi, rbx
        call strchr
        test rax, rax
        jne manual_LBB26_1
        xor r12d, r12d
        push 8
        pop rdi
        lea rdx, [rbp - 176]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB26_5
        lea r14, [args]
        mov rdi, r14
        mov rsi, rbx
        call strcpy
        mov qword[rbp - 48], r14
        mov rdi, rbx
        call strlen
        add rbx, rax
        push 1
        pop r12
        jmp manual_LBB26_5
manual_LBB26_1:
        xor r12d, r12d
manual_LBB26_5:
        lea rax, [args]
manual_LBB26_6:
        mov cl, byte[rbx]
        test cl, cl
        je manual_LBB26_24
        jmp manual_LBB26_7
manual_LBB26_9:
        mov cl, byte[rbx + 1]
        inc rbx
manual_LBB26_7:
        cmp cl, 32
        je manual_LBB26_9
        movsx edx, cl
        add edx, -14
        cmp edx, -5
        jae manual_LBB26_9
        test cl, cl
        je manual_LBB26_24
        cmp r12, 2
        je manual_LBB26_55
        lea rcx, [r12 + 1]
        mov qword[rbp + 8*r12 - 48], rax
        xor edx, edx
manual_LBB26_13:
        movsx esi, byte[rbx]
        test esi, esi
        je manual_LBB26_21
        test edx, edx
        jne manual_LBB26_17
        cmp sil, 32
        je manual_LBB26_22
        mov edi, esi
        add edi, -14
        cmp edi, -6
        ja manual_LBB26_22
manual_LBB26_17:
        cmp sil, 34
        jne manual_LBB26_19
        xor edx, 1
        jmp manual_LBB26_20
manual_LBB26_19:
        mov byte[rax], sil
        inc rax
manual_LBB26_20:
        inc rbx
        jmp manual_LBB26_13
manual_LBB26_21:
        test edx, edx
        jne manual_LBB26_56
manual_LBB26_22:
        mov rdx, qword[rbp + 8*r12 - 48]
        cmp byte[rdx], 0
        je manual_LBB26_56
        mov byte[rax], 0
        inc rax
        mov r12, rcx
        jmp manual_LBB26_6
manual_LBB26_24:
        test r12, r12
        jne manual_LBB26_25
        lea rdi, [manual_L_str_186]
        call fail
manual_LBB26_56:
        lea rdi, [manual_L_str_185]
        call fail
manual_LBB26_25:
        mov rbx, qword[rbp - 48]
        cmp r12, 1
        jne manual_LBB26_58
        lea rax, [rbx + 1]
        mov r15, rbx
manual_LBB26_27:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je manual_LBB26_32
        test ecx, ecx
        je manual_LBB26_29
        jmp manual_LBB26_33
manual_LBB26_32:
        mov r15, rax
manual_LBB26_33:
        inc rax
        jmp manual_LBB26_27
manual_LBB26_55:
        lea rdi, [manual_L_str_184]
        call fail
manual_LBB26_58:
        mov r14, qword[rbp - 40]
manual_LBB26_39:
        xor eax, eax
manual_LBB26_40:
        movsx ecx, byte[rbx + rax]
        test ecx, ecx
        je manual_LBB26_43
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        movsx ecx, byte[r14 + rax]
        lea edx, [rcx - 65]
        lea edi, [rcx + 32]
        cmp edx, 26
        cmovae edi, ecx
        cmp esi, edi
        jne manual_LBB26_44
        inc rax
        jmp manual_LBB26_40
manual_LBB26_29:
        cmp byte[r15], 0
        je manual_LBB26_31
        mov rdi, r15
        call strlen
        add rax, -4083
        cmp rax, -4098
        ja manual_LBB26_34
manual_LBB26_31:
        lea rdi, [manual_L_str_187]
        call fail
manual_LBB26_43:
        cmp byte[r14 + rax], 0
        jne manual_LBB26_44
        lea rdi, [manual_L_str_193]
        call fail
manual_LBB26_44:
        lea rax, [output_file]
        mov qword[manual_output], rax
        mov qword[output_file+8], r14
        mov qword[fname], rbx
        mov rdi, rbx
        xor esi, esi
        call read_page
        test rax, rax
        jne manual_LBB26_45
        lea rdi, [manual_L_str_499]
        call fail
manual_LBB26_45:
        mov rbx, rax
        call stdinit
        lea rdi, [rbx + 1]
        xor esi, esi
        xor edx, edx
        call scan_troff
        call dl_down
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        xor edi, edi
        call change_to_size
        mov rdi, rax
        call out_html
        cmp dword[fillout], 0
        jne manual_LBB26_47
        mov dword[fillout], 1
        lea rdi, [manual_L_str_500]
        call out_html
manual_LBB26_47:
        lea rdi, [NEWLINE]
        call out_html
        cmp byte[output_possible], 1
        jne manual_LBB26_63
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_501]
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call manidx_need
        mov rax, qword[manidx]
        movsxd rcx, dword[mip]
        mov byte[rax + rcx], 0
        mov rdi, qword[manual_output]
        mov rdx, qword[manidx]
        lea rsi, [manual_L_str_502]
        xor eax, eax
        call fprintf
        cmp dword[subs], 0
        je manual_LBB26_50
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_503]
        xor eax, eax
        call fprintf
manual_LBB26_50:
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_504]
        xor eax, eax
        call fprintf
        call print_sig
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_505]
        xor eax, eax
        call fprintf
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja manual_LBB26_52
        mov rcx, rbx
        add rcx, -16
        lea rdx, [pool]
        mov rsi, qword[rdx + 8*rax]
        mov qword[rbx - 16], rsi
        mov qword[rdx + 8*rax], rcx
manual_LBB26_52:
        mov rdi, qword[manual_output]
        call fclose
        mov rax, qword[manual_output]
        and qword[rax + 8], 0
        cmp r12, 1
        jne manual_LBB26_54
        lea rbx, [manual_L_str_194]
        push 8
        pop rdi
        lea rdx, [rbp - 176]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -3
        lea rdx, [manual_L_str_195]
        cmovne rdx, rbx
        lea rcx, [temp]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns manual_LBB26_54
        lea rdi, [manual_L_str_196]
        call fail
manual_LBB26_34:
        lea r14, [temp]
        mov rdi, r14
        mov rsi, r15
        call strcat
        lea rsi, [manual_L_str_188]
        mov rdi, r14
        call strcat
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        jne manual_LBB26_37
        push 13
        pop rdi
        push 73
        pop rsi
        push 2
        pop rdx
        push 96
        pop r8
        xor ecx, ecx
        call native_call
        test rax, rax
        jns manual_LBB26_37
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        jne manual_LBB26_37
        lea rdi, [manual_L_str_189]
        call fail
manual_LBB26_37:
        lea rsi, [manual_L_str_190]
        push 8
        pop rdi
        lea rdx, [rbp - 304]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -3
        jne manual_LBB26_39
        lea rdx, [manual_L_str_191]
        push 11
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns manual_LBB26_39
        lea rdi, [manual_L_str_192]
        call fail
manual_LBB26_63:
        lea rdi, [manual_L_str_506]
        call fail
manual_LBB26_54:
        xor edi, edi
        call exit
strchr:
        push rbp
        mov rbp, rsp
        mov rax, rdi
manual_LBB27_1:
        movsx ecx, byte[rax]
        cmp esi, ecx
        je manual_LBB27_4
        inc rax
        test cl, cl
        jne manual_LBB27_1
        xor eax, eax
manual_LBB27_4:
        pop rbp
        ret
strcat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call strlen
        lea rdi, [rax + r14]
        mov rsi, rbx
        call strcpy
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
fclose:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [input_file]
        cmp rdi, rax
        je manual_LBB29_11
        mov rbx, rdi
        mov rdx, qword[rdi + 8]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB29_12
        mov rax, qword[rbx + 16]
        push 11
        pop r14
        push 7
        pop r15
        lea r12, [pool]
manual_LBB29_3:
        test rax, rax
        je manual_LBB29_4
        mov r13, rax
        lea rdx, [rax + 12]
        movsxd rcx, dword[rax + 8]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB29_13
        mov rcx, qword[r13 - 8]
        mov rax, qword[r13]
        cmp rcx, 9
        ja manual_LBB29_3
        mov rdx, qword[r12 + 8*rcx]
        mov qword[r13 - 16], rdx
        add r13, -16
        mov qword[r12 + 8*rcx], r13
        jmp manual_LBB29_3
manual_LBB29_4:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB29_5
        lea rax, [output_file]
        cmp rbx, rax
        je manual_LBB29_10
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp free
manual_LBB29_11:
        movsxd rsi, dword[input_file]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
manual_LBB29_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB29_13:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [manual_L_str_508]
        call fail
manual_LBB29_12:
        lea rdi, [manual_L_str_507]
        call fail
manual_LBB29_5:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [manual_L_str_509]
        call fail
exit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        test edi, edi
        jne manual_LBB30_3
        cmp qword[output_file+8], 0
        je manual_LBB30_3
        lea rdi, [output_file]
        call fclose
manual_LBB30_3:
        call flush_console
        mov edi, ebx
        call quit
write_string:
        test rsi, rsi
        je manual_LBB31_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
manual_LBB31_2:
        mov al, byte[rbx]
        test al, al
        je manual_LBB31_4
        inc rbx
        movsx esi, al
        mov rdi, r14
        call write_char
        jmp manual_LBB31_2
manual_LBB31_4:
        pop rbx
        pop r14
        pop rbp
manual_LBB31_5:
        ret
flush_console:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        lea r12, [console]
        push 14
        pop rbx
        push 1
        pop r14
manual_LBB32_1:
        mov eax, dword[pending]
        sub eax, r15d
        jle manual_LBB32_4
        movsxd rdx, r15d
        add rdx, r12
        movsxd rcx, eax
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        add r15d, eax
        test rax, rax
        jg manual_LBB32_1
        push 1
        pop rdi
        call quit
manual_LBB32_4:
        and dword[pending], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
write_char:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov rax, qword[rdi + 32]
        test rax, rax
        je manual_LBB33_2
        lea rcx, [rax + 1]
        mov qword[r14 + 32], rcx
        mov byte[rax], bl
        jmp manual_LBB33_13
manual_LBB33_2:
        cmp qword[r14 + 8], 0
        je manual_LBB33_3
        mov rax, qword[r14 + 24]
        test rax, rax
        je manual_LBB33_7
        mov ecx, dword[rax + 8]
        cmp ecx, 8176
        jne manual_LBB33_12
manual_LBB33_7:
        mov edi, 8192
        call malloc
        test rax, rax
        je manual_LBB33_14
        and qword[rax], 0
        and dword[rax + 8], 0
        mov rcx, qword[r14 + 24]
        test rcx, rcx
        je manual_LBB33_10
        mov qword[rcx], rax
        jmp manual_LBB33_11
manual_LBB33_3:
        movsxd rax, dword[pending]
        lea ecx, [rax + 1]
        mov dword[pending], ecx
        lea rdx, [console]
        mov byte[rax + rdx], bl
        cmp ecx, 512
        setne al
        cmp bl, 10
        setne cl
        test cl, al
        jne manual_LBB33_13
        pop rbx
        pop r14
        pop rbp
        jmp flush_console
manual_LBB33_10:
        mov qword[r14 + 16], rax
manual_LBB33_11:
        mov qword[r14 + 24], rax
        xor ecx, ecx
manual_LBB33_12:
        lea edx, [rcx + 1]
        mov dword[rax + 8], edx
        movsxd rcx, ecx
        mov byte[rax + rcx + 12], bl
manual_LBB33_13:
        pop rbx
        pop r14
        pop rbp
        ret
manual_LBB33_14:
        push 1
        pop rdi
        call quit
format_to:
        test rsi, rsi
        je manual_LBB34_53
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13, rdx
        mov rbx, rsi
        mov r14, rdi
        lea rdi, [manual_L_str_197]
        mov qword[rbp - 48], rdx
manual_LBB34_2:
        movzx eax, byte[rbx]
        cmp eax, 37
        je manual_LBB34_5
        test eax, eax
        je manual_LBB34_52
        inc rbx
        movsx esi, al
        mov rdi, r14
        call write_char
        lea rdi, [manual_L_str_197]
        jmp manual_LBB34_2
manual_LBB34_5:
        inc rbx
        xor r12d, r12d
        mov rcx, rbx
manual_LBB34_6:
        movsx eax, byte[rcx]
        lea edx, [rax - 58]
        cmp edx, -10
        jb manual_LBB34_8
        imul edx, r12d, 10
        lea r12d, [rdx + rax]
        add r12d, -48
        inc rcx
        jmp manual_LBB34_6
manual_LBB34_8:
        lea rbx, [rcx + 1]
        cmp al, 108
        cmovne rbx, rcx
        movzx ecx, byte[rbx]
        cmp ecx, 99
        je manual_LBB34_24
        cmp ecx, 100
        je manual_LBB34_18
        cmp ecx, 120
        je manual_LBB34_15
        cmp ecx, 117
        je manual_LBB34_15
        cmp ecx, 115
        jne manual_LBB34_23
        mov ecx, dword[r13]
        cmp rcx, 40
        ja manual_LBB34_32
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_33
manual_LBB34_15:
        mov ecx, dword[r13]
        cmp al, 108
        jne manual_LBB34_21
        cmp ecx, 40
        ja manual_LBB34_28
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_29
manual_LBB34_18:
        mov ecx, dword[r13]
        cmp al, 108
        jne manual_LBB34_26
        cmp ecx, 40
        ja manual_LBB34_37
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_38
manual_LBB34_21:
        cmp ecx, 40
        ja manual_LBB34_30
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_31
manual_LBB34_23:
        mov rdi, r14
        push 37
        pop rsi
        call write_char
        lea rdi, [manual_L_str_197]
        cmp byte[rbx], 37
        jne manual_LBB34_2
        jmp manual_LBB34_51
manual_LBB34_24:
        mov ecx, dword[r13]
        cmp rcx, 40
        ja manual_LBB34_35
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_36
manual_LBB34_26:
        cmp ecx, 40
        ja manual_LBB34_39
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp manual_LBB34_40
manual_LBB34_28:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_29:
        mov r13, qword[rax]
        jmp manual_LBB34_43
manual_LBB34_30:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_31:
        mov r13d, dword[rax]
        jmp manual_LBB34_43
manual_LBB34_32:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_33:
        mov rsi, qword[rax]
        mov rdi, r14
        call write_string
        jmp manual_LBB34_34
manual_LBB34_35:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_36:
        movsx esi, byte[rax]
        mov rdi, r14
        call write_char
manual_LBB34_34:
        lea rdi, [manual_L_str_197]
        jmp manual_LBB34_51
manual_LBB34_37:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_38:
        mov r13, qword[rax]
        jmp manual_LBB34_41
manual_LBB34_39:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
manual_LBB34_40:
        movsxd r13, dword[rax]
manual_LBB34_41:
        test r13, r13
        jns manual_LBB34_43
        mov rdi, r14
        push 45
        pop rsi
        call write_char
        lea rdi, [manual_L_str_197]
        neg r13
        dec r12d
manual_LBB34_43:
        mov qword[rbp - 56], rbx
        cmp byte[rbx], 120
        push 10
        pop rcx
        push 16
        pop rax
        cmove rcx, rax
        xor r15d, r15d
manual_LBB34_44:
        mov rax, r13
        xor edx, edx
        div rcx
        mov ebx, r15d
        mov dl, byte[rdx + rdi]
        lea r15d, [rbx + 1]
        movsxd rsi, ebx
        mov byte[rbp + rsi - 80], dl
        cmp rcx, r13
        mov r13, rax
        jbe manual_LBB34_44
        mov r13, qword[rbp - 48]
manual_LBB34_46:
        cmp r12d, r15d
        jle manual_LBB34_49
        dec r12d
        mov rdi, r14
        push 48
        pop rsi
        call write_char
        jmp manual_LBB34_46
manual_LBB34_48:
        movsxd rax, ebx
        movsx esi, byte[rbp + rax - 80]
        mov rdi, r14
        call write_char
        dec ebx
manual_LBB34_49:
        cmp ebx, -1
        jne manual_LBB34_48
        lea rdi, [manual_L_str_197]
        mov rbx, qword[rbp - 56]
manual_LBB34_51:
        inc rbx
        jmp manual_LBB34_2
manual_LBB34_52:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
manual_LBB34_53:
        ret
change_to_font:
        push rbp
        mov rbp, rsp
        cmp edi, 4
        jb manual_LBB35_14
        lea eax, [rdi - 49]
        cmp eax, 4
        jb manual_LBB35_8
        cmp edi, 17239
        je manual_LBB35_9
        cmp edi, 66
        je manual_LBB35_11
        cmp edi, 73
        je manual_LBB35_12
        cmp edi, 76
        je manual_LBB35_9
        cmp edi, 48
        jne manual_LBB35_13
        push 49
        pop rdi
manual_LBB35_8:
        add edi, -49
        jmp manual_LBB35_14
manual_LBB35_9:
        push 3
        jmp manual_LBB35_10
manual_LBB35_11:
        push 2
        jmp manual_LBB35_10
manual_LBB35_12:
        push 1
manual_LBB35_10:
        pop rdi
manual_LBB35_14:
        mov eax, dword[current_font]
        lea eax, [rdi + 4*rax]
        mov dword[current_font], edi
        cdqe
        lea rcx, [switchfont]
        mov rax, qword[rcx + 8*rax]
        pop rbp
        ret
manual_LBB35_13:
        xor edi, edi
        jmp manual_LBB35_14
change_to_size:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea r15d, [rdi - 48]
        cmp r15d, 10
        jae manual_LBB36_1
manual_LBB36_3:
        mov r14d, dword[current_size]
manual_LBB36_4:
        cmp r15d, r14d
        jne manual_LBB36_5
        lea rax, [manual_L_str_322]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB36_5:
        mov ebx, dword[current_font]
        mov byte[sizebuf], 0
        lea rdi, [sizebuf]
        and dword[current_font], 0
        lea eax, [4*rbx]
        cdqe
        lea rcx, [switchfont]
        mov rsi, qword[rcx + 8*rax]
        call strcat
        test r14d, r14d
        je manual_LBB36_7
        lea rdi, [sizebuf]
        lea rsi, [manual_L_str_323]
        call strcat
manual_LBB36_7:
        mov dword[current_size], r15d
        test r15d, r15d
        je manual_LBB36_12
        lea r14, [sizebuf]
        lea rsi, [manual_L_str_324]
        mov rdi, r14
        call strcat
        mov rdi, r14
        call strlen
        movsxd rcx, eax
        shl rax, 32
        test r15d, r15d
        jle manual_LBB36_10
        mov byte[rcx + r14], 43
        jmp manual_LBB36_11
manual_LBB36_1:
        test edi, edi
        jne manual_LBB36_14
        mov r15d, edi
        jmp manual_LBB36_3
manual_LBB36_10:
        mov byte[rcx + r14], 45
        neg r15d
manual_LBB36_11:
        add r15b, 48
        mov rcx, 4294967296
        add rcx, rax
        sar rcx, 32
        mov byte[rcx + r14], r15b
        mov rcx, 8589934592
        add rcx, rax
        sar rcx, 32
        mov byte[rcx + r14], 34
        mov rcx, 12884901888
        add rcx, rax
        sar rcx, 32
        mov byte[rcx + r14], 62
        mov rcx, 17179869184
        add rcx, rax
        sar rcx, 32
        mov byte[rcx + r14], 0
manual_LBB36_12:
        mov edi, ebx
        call change_to_font
        lea rdi, [sizebuf]
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp strcat
manual_LBB36_14:
        mov r14d, dword[current_size]
        add edi, r14d
        cmp edi, -8
        push -9
        pop rax
        cmovge eax, edi
        cmp eax, 9
        push 9
        pop r15
        cmovl r15d, eax
        jmp manual_LBB36_4
out_html:
        test rdi, rdi
        je manual_LBB37_160
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rbx, rdi
        cmp byte[no_newline_output], 1
        jne manual_LBB37_10
        mov al, 1
        push -1
        pop rcx
manual_LBB37_3:
        movsxd rdx, ecx
        inc ecx
        movsxd rsi, ecx
        mov sil, byte[rbx + rsi]
        test sil, sil
        je manual_LBB37_8
        test al, 1
        jne manual_LBB37_6
        mov byte[rbx + rdx], sil
manual_LBB37_6:
        cmp sil, 10
        jne manual_LBB37_3
        mov byte[no_newline_output], 0
        xor eax, eax
        jmp manual_LBB37_3
manual_LBB37_8:
        test al, 1
        jne manual_LBB37_10
        mov byte[rbx + rdx], 0
manual_LBB37_10:
        cmp dword[scaninbuff], 0
        je manual_LBB37_17
manual_LBB37_11:
        mov al, byte[rbx]
        test al, al
        je manual_LBB37_159
        mov edx, dword[buffpos]
        inc edx
        mov ecx, dword[buffmax]
        cmp edx, ecx
        jl manual_LBB37_14
        mov rdi, qword[buffer]
        add ecx, ecx
        movsxd rsi, ecx
        call xrealloc
        shl dword[buffmax], 1
        mov qword[buffer], rax
        mov al, byte[rbx]
manual_LBB37_14:
        cmp al, 7
        je manual_LBB37_16
        mov rcx, qword[buffer]
        movsxd rdx, dword[buffpos]
        lea esi, [rdx + 1]
        mov dword[buffpos], esi
        mov byte[rcx + rdx], al
manual_LBB37_16:
        inc rbx
        jmp manual_LBB37_11
manual_LBB37_17:
        cmp byte[output_possible], 1
        jne manual_LBB37_159
        lea r12, [outbuffer]
manual_LBB37_19:
        movzx ecx, byte[rbx]
        cmp ecx, 7
        je manual_LBB37_161
        test ecx, ecx
        je manual_LBB37_159
        movsxd rdx, dword[obp]
        lea eax, [rdx + 1]
        mov dword[obp], eax
        mov byte[rdx + r12], cl
        cmp byte[rbx], 10
        sete cl
        jmp manual_LBB37_22
manual_LBB37_161:
        mov eax, dword[obp]
        xor ecx, ecx
manual_LBB37_22:
        cmp eax, 1001
        setge dl
        or dl, cl
        cmp dl, 1
        jne manual_LBB37_158
        cdqe
        mov byte[rax + r12], 0
        mov rdi, r12
        call strlen
        add dword[out_length], eax
        lea r14, [outbuffer+1]
        mov rdi, r14
        lea rsi, [manual_L_str_325]
        call strstr
        mov qword[rbp - 96], rax
        mov qword[rbp - 160], rax
        and qword[rbp - 152], 0
        mov rdi, r12
        lea rsi, [manual_L_str_326]
        call strstr
        mov qword[rbp - 48], rax
        mov qword[rbp - 144], rax
        mov rdi, r12
        lea rsi, [manual_L_str_327]
        call strstr
        mov qword[rbp - 80], rax
        mov qword[rbp - 136], rax
        mov rdi, r14
        push 40
        pop rsi
        call strchr
        mov r15, rax
        mov qword[rbp - 128], rax
        mov rdi, r14
        lea rsi, [manual_L_str_328]
        call strstr
        mov r13, rax
        mov qword[rbp - 120], rax
        xor ecx, ecx
        xor eax, eax
manual_LBB37_24:
        cmp rcx, 6
        je manual_LBB37_25
        cmp qword[rbp + 8*rcx - 160], 1
        sbb eax, -1
        inc rcx
        jmp manual_LBB37_24
manual_LBB37_25:
        mov qword[rbp - 168], rbx
        mov rdi, r15
        mov qword[rbp - 88], r15
        mov qword[rbp - 104], 0
        mov r14, qword[rbp - 48]
        mov r8, qword[rbp - 80]
        mov r9, 4503599627370509
manual_LBB37_26:
        test eax, eax
        je manual_LBB37_157
        mov qword[rbp - 48], r14
        xor eax, eax
        push -1
        pop rcx
        mov r14d, ecx
manual_LBB37_28:
        mov ecx, r14d
        cmp rax, 6
        je manual_LBB37_34
        mov rdx, qword[rbp + 8*rax - 160]
        test rdx, rdx
        je manual_LBB37_33
        test r14d, r14d
        js manual_LBB37_32
        cmp rdx, qword[rbp + 8*rcx - 160]
        jae manual_LBB37_33
manual_LBB37_32:
        mov r14d, eax
manual_LBB37_33:
        inc rax
        jmp manual_LBB37_28
manual_LBB37_34:
        lea eax, [r14 - 2]
        cmp eax, 2
        mov qword[rbp - 80], r8
        jb manual_LBB37_84
        test r14d, r14d
        je manual_LBB37_116
        cmp r14d, 1
        je manual_LBB37_97
        cmp r14d, 4
        je manual_LBB37_46
        cmp r14d, 5
        jne manual_LBB37_39
        mov rax, r13
manual_LBB37_41:
        mov r15, rax
        cmp rax, r12
        jbe manual_LBB37_43
        lea rax, [r15 - 1]
        cmp byte[r15 - 1], 59
        jne manual_LBB37_41
manual_LBB37_43:
        mov qword[rbp - 64], rdi
        cmp r15, r12
        je manual_LBB37_45
        mov bl, byte[r15]
        mov r14, r13
        xor r13d, r13d
        mov byte[r15], r13b
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_329]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov byte[r15], bl
        mov byte[r14 + 2], r13b
        mov r12, 4503599627370509
        mov r13, r14
        mov rdi, r15
        call include_file_html
        mov r9, r12
        mov r15, qword[rbp - 64]
        lea rax, [r14 + 6]
        jmp manual_LBB37_114
manual_LBB37_84:
        mov r15, qword[rbp + 8*rcx - 160]
        mov rax, r15
manual_LBB37_85:
        movsx ecx, byte[rax]
        test ecx, ecx
        je manual_LBB37_90
        mov edx, ecx
        and edx, -33
        add edx, -91
        cmp edx, -26
        setb dl
        lea esi, [rcx - 58]
        cmp esi, -10
        setb sil
        and sil, dl
        cmp sil, 1
        jne manual_LBB37_89
        movzx ecx, cl
        add ecx, -43
        cmp ecx, 52
        ja manual_LBB37_90
        bt r9, rcx
        jae manual_LBB37_90
manual_LBB37_89:
        inc rax
        jmp manual_LBB37_85
manual_LBB37_90:
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], r13
        lea r13, [rax - 1]
        cmp byte[rax - 1], 46
        cmovne r13, rax
        mov rax, r13
        sub rax, r15
        cmp rax, 5
        jl manual_LBB37_96
        mov al, byte[r15]
        mov byte[rbp - 65], al
        xor ebx, ebx
        mov byte[r15], bl
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_334]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov al, byte[rbp - 65]
        mov byte[r15], al
        mov r12b, byte[r13]
        mov byte[r13], bl
        mov rdi, r15
        cmp r14d, 3
        jne manual_LBB37_93
        call ftp_html
        jmp manual_LBB37_94
manual_LBB37_96:
        lea r14, [r15 + 3]
        mov byte[r15 + 3], 0
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_335]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov byte[r15 + 3], 46
        mov r15, qword[rbp - 64]
        mov rax, r14
        mov r9, 4503599627370509
        mov r14, qword[rbp - 48]
        jmp manual_LBB37_95
manual_LBB37_116:
        push -3
        pop rsi
        mov rdx, qword[rbp - 96]
manual_LBB37_117:
        mov r15, rdx
        mov rax, rsi
        cmp rdx, r12
        jbe manual_LBB37_120
        movsx ecx, byte[r15 - 1]
        mov edx, ecx
        and edx, -33
        add edx, -91
        cmp edx, -26
        jb manual_LBB37_120
        lea rdx, [r15 - 1]
        add ecx, -123
        lea rsi, [rax + 1]
        cmp ecx, -27
        ja manual_LBB37_117
manual_LBB37_120:
        push 3
        pop r14
        mov rsi, 5764607815092011008
manual_LBB37_121:
        mov rcx, qword[rbp - 96]
        movsx ecx, byte[rcx + r14]
        test ecx, ecx
        je manual_LBB37_127
        cmp cl, 32
        je manual_LBB37_127
        lea edx, [rcx - 14]
        cmp edx, -6
        ja manual_LBB37_127
        cmp cl, 62
        ja manual_LBB37_126
        movzx ecx, cl
        bt rsi, rcx
        jb manual_LBB37_127
manual_LBB37_126:
        inc r14
        jmp manual_LBB37_121
manual_LBB37_127:
        mov qword[rbp - 64], rdi
        cmp rax, 4
        setae al
        cmp r14, 4
        setl cl
        or cl, al
        jne manual_LBB37_130
        add r14, qword[rbp - 96]
        mov qword[rbp - 56], r13
        mov r13b, byte[r15]
        xor ebx, ebx
        mov byte[r15], bl
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_338]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov byte[r15], r13b
        mov r13, qword[rbp - 56]
        mov r12b, byte[r14]
        mov byte[r14], bl
        mov rdi, r15
        call url_html
        jmp manual_LBB37_112
manual_LBB37_46:
        mov rbx, r9
        push 41
        pop rsi
        mov r15, rdi
        call strchr
        test rax, rax
        je manual_LBB37_47
        mov qword[rbp - 56], r13
        mov r13, rax
        sub r13, r15
        cmp r13, 6
        mov r8, r15
        jg manual_LBB37_49
        movsx r14d, byte[r8 - 1]
        cmp r14d, 62
        je manual_LBB37_54
        mov ecx, r14d
        and ecx, -33
        add ecx, -65
        cmp ecx, 26
        jb manual_LBB37_54
        lea ecx, [r14 - 48]
        cmp ecx, 9
        jbe manual_LBB37_54
manual_LBB37_49:
        mov rdx, r12
        mov rbx, 4503599627370509
manual_LBB37_50:
        mov r14, qword[rbp - 48]
        mov r13, qword[rbp - 56]
        jmp manual_LBB37_81
manual_LBB37_97:
        xor eax, eax
        mov r8, qword[rbp - 104]
manual_LBB37_98:
        lea r15, [r8 + rax]
        cmp r15, r12
        jbe manual_LBB37_103
        mov cl, byte[r8 + rax - 1]
        movsx edx, cl
        mov esi, edx
        and esi, -33
        add esi, -91
        cmp esi, -26
        setb sil
        add edx, -58
        cmp edx, -10
        setb dl
        and dl, sil
        cmp dl, 1
        jne manual_LBB37_102
        movzx ecx, cl
        add ecx, -37
        cmp ecx, 58
        ja manual_LBB37_103
        mov rdx, 288230376151712577
        bt rdx, rcx
        jae manual_LBB37_103
manual_LBB37_102:
        dec rax
        jmp manual_LBB37_98
manual_LBB37_103:
        lea rcx, [r8 + 1]
manual_LBB37_104:
        movsx edx, byte[rcx]
        test edx, edx
        je manual_LBB37_109
        mov esi, edx
        and esi, -33
        add esi, -91
        cmp esi, -26
        setb sil
        lea r8d, [rdx - 58]
        cmp r8d, -10
        setb r8b
        and r8b, sil
        cmp r8b, 1
        jne manual_LBB37_108
        movzx edx, dl
        add edx, -43
        cmp edx, 52
        ja manual_LBB37_109
        bt r9, rdx
        jae manual_LBB37_109
manual_LBB37_108:
        inc rcx
        jmp manual_LBB37_104
manual_LBB37_109:
        mov qword[rbp - 64], rdi
        lea r14, [rcx - 1]
        cmp byte[rcx - 1], 46
        cmovne r14, rcx
        neg rax
        cmp rax, 2
        jl manual_LBB37_115
        mov rax, r14
        sub rax, qword[rbp - 104]
        cmp rax, 5
        jl manual_LBB37_115
        mov qword[rbp - 56], r13
        mov r13b, byte[r15]
        xor ebx, ebx
        mov byte[r15], bl
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_336]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov byte[r15], r13b
        mov r13, qword[rbp - 56]
        mov r12b, byte[r14]
        mov byte[r14], bl
        mov rdi, r15
        call mailto_html
manual_LBB37_112:
        mov r9, 4503599627370509
        mov byte[r14], r12b
        jmp manual_LBB37_113
manual_LBB37_39:
        mov r15, rdi
        mov rax, r12
        mov r14, qword[rbp - 48]
        jmp manual_LBB37_82
manual_LBB37_93:
        call www_html
manual_LBB37_94:
        mov r14, qword[rbp - 48]
        mov byte[r13], r12b
        mov r15, qword[rbp - 64]
        mov rax, r13
        mov r9, 4503599627370509
manual_LBB37_95:
        mov r8, qword[rbp - 80]
        mov r13, qword[rbp - 56]
        jmp manual_LBB37_82
manual_LBB37_130:
        mov r15, qword[rbp - 96]
        lea r14, [r15 + 1]
        mov byte[r15 + 1], 0
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_339]
        mov rdx, r12
        xor eax, eax
        mov rbx, r9
        call fprintf
        mov r9, rbx
        mov byte[r15 + 1], 47
        mov r12, r14
        mov r14, qword[rbp - 48]
        mov r8, qword[rbp - 80]
        mov r15, qword[rbp - 64]
        jmp manual_LBB37_131
manual_LBB37_115:
        mov r14, qword[rbp - 104]
        mov byte[r14], 0
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_337]
        mov rdx, r12
        xor eax, eax
        mov rbx, r9
        call fprintf
        mov r9, rbx
        mov byte[r14], 64
        mov qword[rbp - 152], r12
        mov r15, qword[rbp - 64]
        mov rax, r14
        mov qword[rbp - 104], r12
        jmp manual_LBB37_114
manual_LBB37_47:
        mov rdx, r12
        mov r14, qword[rbp - 48]
        mov r8, r15
manual_LBB37_81:
        mov byte[r8], 0
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_333]
        xor eax, eax
        mov r15, r8
        call fprintf
        mov rax, r15
        mov byte[r15], 40
        dec r15
        mov qword[rbp - 128], r15
        mov qword[rbp - 88], r15
        mov r8, qword[rbp - 80]
        mov r9, rbx
        jmp manual_LBB37_82
manual_LBB37_45:
        lea r14, [r13 + 5]
        mov byte[r13 + 5], 0
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_330]
        mov rdx, r12
        xor eax, eax
        mov rbx, r9
        call fprintf
        mov r9, rbx
        mov byte[r13 + 5], 59
manual_LBB37_113:
        mov r15, qword[rbp - 64]
        mov rax, r14
manual_LBB37_114:
        mov r14, qword[rbp - 48]
        mov r8, qword[rbp - 80]
manual_LBB37_82:
        cmp qword[rbp - 96], 0
        je manual_LBB37_129
        mov r12, rax
manual_LBB37_131:
        cmp qword[rbp - 96], r12
        jae manual_LBB37_133
        lea rdi, [r12 + 1]
        lea rsi, [manual_L_str_340]
        mov rbx, r9
        call strstr
        mov r9, rbx
        mov r8, qword[rbp - 80]
        mov qword[rbp - 96], rax
        mov qword[rbp - 160], rax
        jmp manual_LBB37_133
manual_LBB37_129:
        mov r12, rax
        mov qword[rbp - 96], 0
manual_LBB37_133:
        mov rax, qword[rbp - 104]
        test rax, rax
        mov rbx, r9
        je manual_LBB37_134
        cmp rax, r12
        jae manual_LBB37_137
        lea rdi, [r12 + 1]
        push 64
        pop rsi
        call strchr
        mov r9, rbx
        mov r8, qword[rbp - 80]
        mov qword[rbp - 104], rax
        mov qword[rbp - 152], rax
        jmp manual_LBB37_137
manual_LBB37_134:
        mov qword[rbp - 104], 0
manual_LBB37_137:
        test r14, r14
        je manual_LBB37_138
        cmp r14, r12
        mov rax, qword[rbp - 88]
        jae manual_LBB37_141
        mov rdi, r12
        lea rsi, [manual_L_str_341]
        call strstr
        mov r9, rbx
        mov r8, qword[rbp - 80]
        mov r14, rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 144], r14
        jmp manual_LBB37_141
manual_LBB37_138:
        xor r14d, r14d
        mov rax, qword[rbp - 88]
manual_LBB37_141:
        test r8, r8
        je manual_LBB37_142
        cmp r8, r12
        jae manual_LBB37_145
        mov rdi, r12
        lea rsi, [manual_L_str_342]
        call strstr
        mov r9, rbx
        mov r8, rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 136], r8
        jmp manual_LBB37_145
manual_LBB37_142:
        xor r8d, r8d
manual_LBB37_145:
        test rax, rax
        je manual_LBB37_146
        cmp rax, r12
        jae manual_LBB37_149
        lea rdi, [r12 + 1]
        push 40
        pop rsi
        mov r15, r8
        call strchr
        mov r9, rbx
        mov r8, r15
        mov r15, rax
        mov qword[rbp - 128], rax
        jmp manual_LBB37_149
manual_LBB37_146:
        xor eax, eax
manual_LBB37_149:
        mov qword[rbp - 88], rax
        test r13, r13
        je manual_LBB37_150
        cmp r13, r12
        jae manual_LBB37_153
        lea rdi, [r12 + 1]
        lea rsi, [manual_L_str_343]
        mov r13, r8
        call strstr
        mov r9, rbx
        mov r8, r13
        mov r13, rax
        mov qword[rbp - 120], rax
        jmp manual_LBB37_153
manual_LBB37_150:
        xor r13d, r13d
manual_LBB37_153:
        xor ecx, ecx
        xor eax, eax
manual_LBB37_154:
        cmp rcx, 6
        je manual_LBB37_155
        cmp qword[rbp + 8*rcx - 160], 1
        sbb eax, -1
        inc rcx
        jmp manual_LBB37_154
manual_LBB37_155:
        mov rdi, r15
        jmp manual_LBB37_26
manual_LBB37_54:
        mov rbx, rax
        mov qword[rbp - 64], r8
        movsx r15d, byte[r8 + 1]
        lea rdi, [manual_L_str_331]
        mov esi, r15d
        call strchr
        test rax, rax
        je manual_LBB37_55
        cmp r13, 2
        mov r8, qword[rbp - 64]
        je manual_LBB37_64
        add r15d, -58
        cmp r13, 3
        jne manual_LBB37_58
        cmp r15d, -10
        jb manual_LBB37_49
        movsx eax, byte[r8 + 2]
        mov ecx, eax
        and ecx, -33
        add ecx, -91
        cmp ecx, -27
        ja manual_LBB37_64
        xor ecx, ecx
        jmp manual_LBB37_62
manual_LBB37_55:
        mov rdx, r12
        jmp manual_LBB37_80
manual_LBB37_58:
        cmp r15d, -10
        setb cl
        mov al, byte[r8 + 2]
manual_LBB37_62:
        cmp al, 88
        jne manual_LBB37_49
        test cl, cl
        jne manual_LBB37_49
manual_LBB37_64:
        lea rax, [r8 - 1]
manual_LBB37_65:
        cmp rax, r12
        jbe manual_LBB37_72
        cmp r14b, 62
        jne manual_LBB37_72
manual_LBB37_67:
        cmp rax, r12
        je manual_LBB37_68
        cmp byte[rax], 60
        je manual_LBB37_70
        dec rax
        jmp manual_LBB37_67
manual_LBB37_68:
        mov rcx, r12
        jmp manual_LBB37_71
manual_LBB37_70:
        mov rcx, rax
manual_LBB37_71:
        xor edx, edx
        cmp rax, r12
        setne dl
        sub rcx, rdx
        mov r14b, byte[rcx]
        mov rax, rcx
        jmp manual_LBB37_65
manual_LBB37_72:
        movsx ecx, r14b
        mov edx, ecx
        and edx, -33
        add edx, -91
        cmp edx, -26
        setb dl
        add ecx, -58
        cmp ecx, -10
        setb cl
        test dl, cl
        mov r13, 4503599627370509
        je manual_LBB37_74
        mov rbx, r13
        mov rdx, r12
        jmp manual_LBB37_50
manual_LBB37_74:
        lea rcx, [rax + 1]
        mov qword[rbp - 88], rcx
        mov rdi, 1125899906850819
manual_LBB37_75:
        mov r15, rax
        cmp rax, r12
        jbe manual_LBB37_79
        lea rax, [r15 - 1]
        mov cl, byte[r15 - 1]
        movsx edx, cl
        mov esi, edx
        and esi, -33
        add esi, -91
        cmp esi, -26
        setb sil
        add edx, -58
        cmp edx, -10
        setb dl
        and dl, sil
        cmp dl, 1
        jne manual_LBB37_75
        movzx ecx, cl
        add ecx, -45
        cmp ecx, 50
        ja manual_LBB37_79
        bt rdi, rcx
        jb manual_LBB37_75
manual_LBB37_79:
        mov r14b, byte[r15]
        xor eax, eax
        mov byte[r15], al
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_332]
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov byte[r15], r14b
        mov r14b, byte[rbx]
        xor eax, eax
        mov byte[rbx], al
        mov r13, qword[rbp - 88]
        mov r12b, byte[r13]
        mov byte[r13], al
        mov rsi, r15
        call man_page_html
        mov rdx, r13
        mov byte[r13], r12b
        mov byte[rbx], r14b
manual_LBB37_80:
        mov rbx, 4503599627370509
        mov r14, qword[rbp - 48]
        mov r13, qword[rbp - 56]
        mov r8, qword[rbp - 64]
        jmp manual_LBB37_81
manual_LBB37_157:
        mov rdi, qword[manual_output]
        lea rsi, [manual_L_str_344]
        mov rdx, r12
        xor eax, eax
        call fprintf
        and dword[obp], 0
        mov rbx, qword[rbp - 168]
        lea r12, [outbuffer]
manual_LBB37_158:
        inc rbx
        jmp manual_LBB37_19
manual_LBB37_159:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
manual_LBB37_160:
        ret
strstr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rsi
        call strlen
        test rax, rax
        je manual_LBB38_4
        mov r15, rax
manual_LBB38_2:
        cmp byte[rbx], 0
        je manual_LBB38_3
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call strncmp
        test eax, eax
        je manual_LBB38_4
        inc rbx
        jmp manual_LBB38_2
manual_LBB38_3:
        xor ebx, ebx
manual_LBB38_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
scan_request:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r14, rdi
        add r14, 2
manual_LBB39_1:
        movzx r10d, byte[r14 - 2]
        cmp r10d, 9
        je manual_LBB39_3
        cmp r10d, 32
        jne manual_LBB39_4
manual_LBB39_3:
        inc r14
        jmp manual_LBB39_1
manual_LBB39_4:
        cmp r10d, 10
        jne manual_LBB39_6
        dec r14
        mov rbx, r14
        jmp manual_LBB39_392
manual_LBB39_6:
        movsx edi, r10b
        lea r15, [r14 - 1]
        movsx edx, byte[r14 - 1]
        xor r13d, r13d
        cmp edx, 10
        setne r13b
        inc r13d
        lea rsi, [r14 - 4]
        lea rax, [r14 - 2]
        mov qword[rbp - 48], rax
manual_LBB39_7:
        movsxd r12, r13d
        movzx ecx, byte[r14 + r12 - 2]
        cmp ecx, 32
        je manual_LBB39_9
        cmp ecx, 9
        jne manual_LBB39_10
manual_LBB39_9:
        inc r13d
        jmp manual_LBB39_7
manual_LBB39_10:
        mov dword[rbp - 64], r13d
        mov r9b, byte[escapesym]
        cmp r10b, r9b
        jne manual_LBB39_15
        cmp dl, 36
        jne manual_LBB39_128
manual_LBB39_12:
        mov rdi, qword[rbp - 48]
manual_LBB39_13:
        call skip_till_newline
        jmp manual_LBB39_14
manual_LBB39_15:
        lea rbx, [r14 + r12]
        add rbx, -2
        mov eax, edi
        shl eax, 8
        lea r8d, [rax + rdx]
        mov dword[rbp - 60], r8d
        add eax, edx
        add eax, -9537
        cmp eax, 21
        jbe manual_LBB39_129
manual_LBB39_16:
        mov al, 1
        mov dword[rbp - 56], eax
        lea eax, [r8 - 21058]
        cmp eax, 49
        jbe manual_LBB39_132
manual_LBB39_17:
        lea eax, [r8 - 26981]
        cmp eax, 2
        jb manual_LBB39_155
        movsx eax, cl
        lea r11d, [r8 - 29293]
        cmp r11d, 2
        jb manual_LBB39_160
        cmp r8d, 16740
        je manual_LBB39_146
        cmp r8d, 16754
        je manual_LBB39_400
        cmp r8d, 16756
        je manual_LBB39_178
        cmp r8d, 16906
        je manual_LBB39_145
        cmp r8d, 16928
        je manual_LBB39_145
        cmp r8d, 16969
        je manual_LBB39_220
        cmp r8d, 16978
        je manual_LBB39_220
        cmp r8d, 16996
        je manual_LBB39_411
        cmp r8d, 16997
        je manual_LBB39_175
        cmp r8d, 17003
        je manual_LBB39_141
        cmp r8d, 17004
        je manual_LBB39_288
        cmp r8d, 17012
        je manual_LBB39_177
        cmp r8d, 17016
        je manual_LBB39_270
        cmp r8d, 17252
        je manual_LBB39_140
        cmp r8d, 17261
        je manual_LBB39_140
        cmp r8d, 17492
        je manual_LBB39_405
        cmp r8d, 17508
        je manual_LBB39_141
        cmp r8d, 17516
        je manual_LBB39_393
        cmp r8d, 17521
        je manual_LBB39_340
        cmp r8d, 17524
        je manual_LBB39_337
        cmp r8d, 17526
        je manual_LBB39_131
        cmp r8d, 17764
        je manual_LBB39_408
        cmp r8d, 17771
        je manual_LBB39_141
        cmp r8d, 17772
        je manual_LBB39_213
        cmp r8d, 17773
        je manual_LBB39_146
        cmp r8d, 17782
        je manual_LBB39_131
        cmp r8d, 18028
        je manual_LBB39_394
        cmp r8d, 18034
        je manual_LBB39_131
        cmp r8d, 18512
        je manual_LBB39_243
        cmp r8d, 18698
        je manual_LBB39_145
        cmp r8d, 18720
        je manual_LBB39_145
        cmp r8d, 18754
        je manual_LBB39_220
        cmp r8d, 18768
        je manual_LBB39_357
        cmp r8d, 18770
        je manual_LBB39_220
        cmp r8d, 18776
        je manual_LBB39_171
        cmp r8d, 18787
        je manual_LBB39_140
        cmp r8d, 18804
        je manual_LBB39_402
        cmp r8d, 19536
        je manual_LBB39_157
        cmp r8d, 19561
        je manual_LBB39_131
        cmp r8d, 19827
        je manual_LBB39_140
        cmp r8d, 20068
        je manual_LBB39_229
        cmp r8d, 20077
        je manual_LBB39_233
        cmp r8d, 20079
        je manual_LBB39_131
        cmp r8d, 20083
        je manual_LBB39_131
        cmp r8d, 20304
        je manual_LBB39_219
        cmp r8d, 20323
        je manual_LBB39_336
        cmp r8d, 20335
        je manual_LBB39_210
        cmp r8d, 20336
        je manual_LBB39_335
        cmp r8d, 20338
        je manual_LBB39_140
        cmp r8d, 20339
        je manual_LBB39_141
        cmp r8d, 20548
        je manual_LBB39_12
        cmp r8d, 20560
        je manual_LBB39_157
        cmp r8d, 20577
        je manual_LBB39_141
        cmp r8d, 20582
        je manual_LBB39_141
        cmp r8d, 20592
        je manual_LBB39_396
        cmp r8d, 20593
        je manual_LBB39_211
        cmp r8d, 20844
        je manual_LBB39_183
        cmp r8d, 21314
        je manual_LBB39_179
        cmp r8d, 21320
        je manual_LBB39_371
        cmp r8d, 21325
        je manual_LBB39_293
        cmp r8d, 21331
        je manual_LBB39_209
        cmp r8d, 21352
        je manual_LBB39_372
        cmp r8d, 21357
        je manual_LBB39_12
        cmp r8d, 21361
        je manual_LBB39_232
        cmp r8d, 21363
        je manual_LBB39_208
        cmp r8d, 21369
        je manual_LBB39_140
        cmp r8d, 21576
        je manual_LBB39_338
        cmp r8d, 21584
        je manual_LBB39_369
        cmp r8d, 21587
        je manual_LBB39_365
        cmp r8d, 21592
        je manual_LBB39_360
        cmp r8d, 21614
        je manual_LBB39_131
        cmp r8d, 21880
        je manual_LBB39_180
        cmp r8d, 22113
        je manual_LBB39_146
        cmp r8d, 22627
        je manual_LBB39_204
        cmp r8d, 22639
        je manual_LBB39_212
        cmp r8d, 22642
        je manual_LBB39_273
        cmp r8d, 24941
        je manual_LBB39_256
        cmp r8d, 24947
        je manual_LBB39_194
        cmp r8d, 25202
        je manual_LBB39_297
        cmp r8d, 25394
        je manual_LBB39_181
        cmp r8d, 25443
        je manual_LBB39_182
        cmp r8d, 25445
        je manual_LBB39_241
        cmp r8d, 25701
        je manual_LBB39_231
        cmp r8d, 25705
        je manual_LBB39_202
        cmp r8d, 25715
        je manual_LBB39_193
        cmp r8d, 25955
        je manual_LBB39_236
        cmp r8d, 25964
        je manual_LBB39_354
        cmp r8d, 25967
        je manual_LBB39_350
        cmp r8d, 25976
        je manual_LBB39_230
        cmp r8d, 26211
        je manual_LBB39_319
        cmp r8d, 26217
        je manual_LBB39_351
        cmp r8d, 26228
        je manual_LBB39_254
        cmp r8d, 26983
        je manual_LBB39_344
        cmp r8d, 26990
        je manual_LBB39_12
        cmp r8d, 28238
        je manual_LBB39_131
        cmp r8d, 28262
        je manual_LBB39_332
        cmp r8d, 28274
        je manual_LBB39_315
        cmp r8d, 28280
        je manual_LBB39_12
        cmp r8d, 28787
        je manual_LBB39_299
        cmp r8d, 29551
        je manual_LBB39_321
        cmp r8d, 29552
        je manual_LBB39_238
        cmp r8d, 29793
        je manual_LBB39_301
        cmp r8d, 29801
        je manual_LBB39_244
        cmp r8d, 29805
        je manual_LBB39_290
        cmp r8d, 24930
        je manual_LBB39_562
        lea r15, [defdef]
manual_LBB39_125:
        mov r15, qword[r15]
        test r15, r15
        je manual_LBB39_455
        cmp dword[r15], r8d
        je manual_LBB39_568
        add r15, 16
        jmp manual_LBB39_125
manual_LBB39_128:
        mov rdi, r15
        call scan_escape
manual_LBB39_14:
        mov rbx, rax
manual_LBB39_388:
        cmp dword[fillout], 0
        je manual_LBB39_391
        lea rdi, [NEWLINE]
        call out_html
        mov r14d, dword[curpos]
        inc r14d
manual_LBB39_390:
        mov dword[curpos], r14d
manual_LBB39_391:
        mov byte[NEWLINE], 10
manual_LBB39_392:
        mov rax, rbx
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB39_129:
        mov r11d, 2220041
        bt r11d, eax
        jae manual_LBB39_143
        xor eax, eax
        cmp cl, 10
        sete al
        add rax, r12
        lea rdi, [r14 + rax]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
        jmp manual_LBB39_272
manual_LBB39_131:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        jmp manual_LBB39_148
manual_LBB39_132:
        mov r11d, 129
        bt r11, rax
        jb manual_LBB39_220
        mov r11, 34359738376
        bt r11, rax
        jb manual_LBB39_154
        mov r11, 562949953552384
        bt r11, rax
        jae manual_LBB39_17
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        mov rdx, r14
        call fill_words
        mov dword[rbp - 64], 1
        cmp dword[r14], 0
        jle manual_LBB39_137
        mov rdi, qword[rbp - 304]
        lea rbx, [rbp - 64]
        mov rsi, rbx
        call scan_expression
        cmp dword[rbx], 0
        js manual_LBB39_154
manual_LBB39_137:
        mov eax, dword[itemdepth]
        inc eax
        mov dword[itemdepth], eax
        cmp eax, 29
        ja manual_LBB39_139
        mov eax, eax
        lea rcx, [dl_set]
        and dword[rcx + 4*rax], 0
manual_LBB39_139:
        lea rdi, [manual_L_str_454]
        call out_html
        jmp manual_LBB39_339
manual_LBB39_140:
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        jmp manual_LBB39_147
manual_LBB39_141:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rdi, [r14 + rcx]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
manual_LBB39_142:
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        jmp manual_LBB39_150
manual_LBB39_143:
        mov r11d, 655874
        bt r11d, eax
        jae manual_LBB39_16
        mov eax, dword[current_font]
        lea eax, [4*rax + 1]
        mov dword[current_font], 1
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        add rax, r12
        lea rdi, [r14 + rax]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        mov rdi, qword[r15 + 8*rax]
        jmp manual_LBB39_151
manual_LBB39_145:
        call change_to_font
        mov rdi, rax
        call out_html
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rdi, [r14 + rcx]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
        mov rbx, rax
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        jmp manual_LBB39_149
manual_LBB39_146:
        mov eax, dword[current_font]
        lea eax, [4*rax + 1]
        mov dword[current_font], 1
manual_LBB39_147:
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rdi, [r14 + rcx]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
manual_LBB39_148:
        xor edx, edx
        call scan_troff_mandoc
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        mov rdi, qword[r15 + 8*rax]
manual_LBB39_149:
        call out_html
manual_LBB39_150:
        lea rdi, [NEWLINE]
manual_LBB39_151:
        call out_html
manual_LBB39_152:
        cmp dword[fillout], 0
        je manual_LBB39_390
manual_LBB39_153:
        inc dword[curpos]
        jmp manual_LBB39_388
manual_LBB39_154:
        call dl_endlevel
        jmp manual_LBB39_339
manual_LBB39_155:
        lea r14, [rbp - 60]
        mov rdi, rbx
        mov rsi, r14
        call scan_expression
        xor ecx, ecx
        cmp dword[r14], 0
        sete cl
        mov dword[ifelseval], ecx
        je manual_LBB39_504
        mov byte[rax], 10
        inc rax
        push 1
        pop rsi
        mov rdi, rax
        jmp manual_LBB39_356
manual_LBB39_157:
        call dl_end
        cmp dword[fillout], 0
        je manual_LBB39_398
        lea rdi, [manual_L_str_375]
        jmp manual_LBB39_159
manual_LBB39_160:
        shl eax, 8
        movsxd rdx, r13d
        movsx ecx, byte[r14 + rdx - 1]
        add ecx, eax
        mov dword[rbp - 60], ecx
manual_LBB39_161:
        mov al, byte[r14 + rdx]
        movsx esi, al
        cmp sil, 32
        setne al
        lea edi, [rsi - 14]
        cmp edi, -5
        setb dil
        inc r14
        cmp sil, 10
        je manual_LBB39_163
        and al, dil
        je manual_LBB39_161
manual_LBB39_163:
        shl esi, 8
        movsx eax, byte[r14 + rdx]
        add eax, esi
        mov dword[rbp - 64], eax
manual_LBB39_164:
        movzx esi, byte[r14 + rdx - 1]
        test esi, esi
        je manual_LBB39_167
        cmp esi, 10
        je manual_LBB39_167
        inc r14
        jmp manual_LBB39_164
manual_LBB39_167:
        add r14, rdx
        lea rdx, [strdef]
manual_LBB39_168:
        mov rdx, qword[rdx]
        test rdx, rdx
        je manual_LBB39_437
        cmp dword[rdx], eax
        je manual_LBB39_433
        add rdx, 16
        jmp manual_LBB39_168
manual_LBB39_171:
        lea rsi, [rbp - 304]
        lea rdx, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        call fill_words
        mov rbx, rax
        push 4
        pop rcx
        lea r14, [idxlabel]
manual_LBB39_172:
        movsxd rax, ecx
        mov cl, byte[rax + r14]
        cmp cl, 90
        jne manual_LBB39_174
        lea ecx, [rax - 1]
        mov byte[rax + r14], 65
        jmp manual_LBB39_172
manual_LBB39_174:
        inc rbx
        inc cl
        mov byte[rax + r14], cl
        lea rdi, [manual_L_str_373]
        call out_html
        mov rdi, r14
        call out_html
        lea rdi, [manual_L_str_374]
        jmp manual_LBB39_296
manual_LBB39_175:
        cmp dword[fillout], 0
        je manual_LBB39_601
        lea rdi, [manual_L_str_416]
        jmp manual_LBB39_240
manual_LBB39_177:
        mov rdi, qword[rbp - 48]
        call trans_char
        lea rdi, [manual_L_str_405]
        jmp manual_LBB39_843
manual_LBB39_178:
        lea rdi, [manual_L_str_396]
        jmp manual_LBB39_296
manual_LBB39_179:
        push -1
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        cdqe
        lea r14, [switchfont]
        mov rdi, qword[r14 + 8*rax]
        call out_html
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        mov rdi, qword[r14 + 8*rax]
        call out_html
        jmp manual_LBB39_294
manual_LBB39_180:
        lea rdi, [manual_L_str_395]
        jmp manual_LBB39_814
manual_LBB39_181:
        cmp cl, 10
        movzx eax, cl
        push 39
        pop rcx
        cmovne ecx, eax
        mov byte[nobreaksym], cl
        jmp manual_LBB39_815
manual_LBB39_182:
        cmp cl, 10
        movzx eax, cl
        push 46
        pop rcx
        cmovne ecx, eax
        mov byte[controlsym], cl
        jmp manual_LBB39_815
manual_LBB39_183:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        mov rax, rbx
manual_LBB39_184:
        movsx ecx, byte[rax]
        test ecx, ecx
        je manual_LBB39_186
        cmp cl, 32
        setne dl
        mov esi, ecx
        add esi, -14
        cmp esi, -5
        setb sil
        and sil, dl
        cmp sil, 1
        jne manual_LBB39_192
manual_LBB39_186:
        test cl, cl
        je manual_LBB39_851
        cmp cl, 32
        je manual_LBB39_190
        movsx ecx, cl
        add ecx, -14
        cmp ecx, -6
        ja manual_LBB39_190
        mov cl, byte[rax + 1]
        inc rax
        jmp manual_LBB39_186
manual_LBB39_190:
        movsx ecx, byte[rax - 2]
        add ecx, -91
        cmp ecx, -26
        jb manual_LBB39_850
        movsx ecx, byte[rax - 1]
        add ecx, -123
        cmp ecx, -27
        ja manual_LBB39_184
        jmp manual_LBB39_850
manual_LBB39_192:
        inc rax
        jmp manual_LBB39_184
manual_LBB39_193:
        mov dword[rbp - 56], 0
manual_LBB39_194:
        mov r14d, dword[curpos]
        movsxd rax, r13d
manual_LBB39_195:
        movsx edx, byte[r15 + rax - 1]
        inc r15
        cmp edx, 32
        je manual_LBB39_195
        shl edx, 8
        lea rcx, [r15 + rax]
        dec rcx
        movsx ebx, byte[rcx]
        add ebx, edx
        mov dword[rbp - 60], ebx
        xor edx, edx
manual_LBB39_197:
        movsxd rsi, edx
        mov dword[rbp - 64], esi
        add rsi, rax
        movzx edi, byte[r15 + rsi - 2]
        test edi, edi
        je manual_LBB39_200
        cmp edi, 10
        je manual_LBB39_200
        inc edx
        jmp manual_LBB39_197
manual_LBB39_200:
        cmp edx, 3
        jge manual_LBB39_248
        lea rbx, [r15 + rsi]
        add rbx, -2
        jmp manual_LBB39_388
manual_LBB39_202:
        shl eax, 8
        movsxd rdx, r13d
        movsx esi, byte[r14 + rdx - 1]
        add esi, eax
        mov dword[rbp - 60], esi
        cmp cl, 10
        jne manual_LBB39_461
        lea rbx, [r14 + rdx]
        dec rbx
        jmp manual_LBB39_388
manual_LBB39_204:
        cmp byte[scan_request.inXo], 1
        jne manual_LBB39_388
        cmp dword[still_dd], 0
        je manual_LBB39_207
        lea rdi, [manual_L_str_404]
        call out_html
manual_LBB39_207:
        mov byte[scan_request.inXo], 0
        jmp manual_LBB39_388
manual_LBB39_208:
        mov byte[scan_request.mandoc_command], 1
manual_LBB39_209:
        push 1
        pop r15
        mov dword[rbp - 56], 0
        jmp manual_LBB39_373
manual_LBB39_210:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        lea rdi, [manual_L_str_423]
        jmp manual_LBB39_271
manual_LBB39_211:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        lea rdi, [manual_L_str_425]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        lea rdi, [manual_L_str_426]
        jmp manual_LBB39_149
manual_LBB39_212:
        mov byte[scan_request.inXo], 1
        jmp manual_LBB39_388
manual_LBB39_213:
        mov eax, dword[itemdepth]
        test rax, rax
        je manual_LBB39_217
        cmp eax, 29
        ja manual_LBB39_216
        lea rcx, [dl_set]
        movsxd rax, dword[rcx + 4*rax]
        lea rcx, [dl_close]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        mov eax, dword[itemdepth]
manual_LBB39_216:
        dec eax
        mov dword[itemdepth], eax
manual_LBB39_217:
        cmp dword[fillout], 0
        je manual_LBB39_601
        lea rdi, [manual_L_str_400]
        jmp manual_LBB39_240
manual_LBB39_219:
        mov r13, qword[rbp - 48]
        mov byte[r13], 66
        mov byte[r15], 73
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        lea rdi, [manual_L_str_368]
        call out_html
        inc dword[curpos]
        mov r10b, byte[r13]
        mov dl, byte[r15]
        mov cl, byte[rbx]
        mov dword[rbp - 56], 0
manual_LBB39_220:
        mov byte[rbp - 104], r10b
        mov byte[rbp - 103], dl
        xor eax, eax
        cmp cl, 10
        sete al
        add rax, r12
        lea rdi, [r14 + rax]
        add rdi, -2
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        push 10
        pop rcx
        mov rdx, r14
        call fill_words
        mov rbx, rax
        mov r13d, dword[r14]
        xor r15d, r15d
        test r13d, r13d
        cmovle r13d, r15d
        push 1
        pop r14
manual_LBB39_221:
        cmp r13, r15
        je manual_LBB39_225
        cmp byte[rbp - 56], 0
        jne manual_LBB39_224
        lea rdi, [manual_L_str_369]
        call out_html
        inc dword[curpos]
manual_LBB39_224:
        mov r12, qword[rbp + 8*r15 - 304]
        mov byte[r12 - 1], 32
        mov eax, r15d
        and eax, 1
        movsx edi, byte[rbp + rax - 104]
        call change_to_font
        mov rdi, rax
        call out_html
        mov rdi, r12
        mov esi, r14d
        xor edx, edx
        call scan_troff
        inc r15
        jmp manual_LBB39_221
manual_LBB39_225:
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        cmp byte[rbp - 56], 0
        jne manual_LBB39_227
        lea rdi, [manual_L_str_370]
        call out_html
        inc dword[curpos]
manual_LBB39_227:
        inc rbx
manual_LBB39_228:
        lea rdi, [NEWLINE]
        call out_html
        mov eax, dword[fillout]
        mov ecx, dword[curpos]
        inc ecx
        test eax, eax
        cmove ecx, eax
        mov dword[curpos], ecx
        jmp manual_LBB39_388
manual_LBB39_229:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        lea rdi, [manual_L_str_432]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        jmp manual_LBB39_142
manual_LBB39_230:
        mov byte[end_requested], 1
        mov rbx, qword[rbp - 48]
        jmp manual_LBB39_388
manual_LBB39_231:
        mov dword[rbp - 56], 0
        jmp manual_LBB39_257
manual_LBB39_232:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        lea rdi, [manual_L_str_429]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        lea rdi, [manual_L_str_430]
        jmp manual_LBB39_149
manual_LBB39_233:
        mov rdi, qword[rbp - 48]
        call trans_char
        cmp dword[scan_request.mandoc_synopsis], 0
        je manual_LBB39_832
        cmp dword[scan_request.count], 0
        je manual_LBB39_805
        lea rdi, [manual_L_str_433]
        call out_html
        jmp manual_LBB39_831
manual_LBB39_236:
        cmp cl, 10
        jne manual_LBB39_476
        mov byte[escapesym], 92
        jmp manual_LBB39_388
manual_LBB39_238:
        cmp dword[fillout], 0
        je manual_LBB39_601
        lea rdi, [manual_L_str_364]
        jmp manual_LBB39_240
manual_LBB39_241:
        cmp cl, 10
        jne manual_LBB39_477
        mov dword[rbp - 60], 1
        mov r15b, 1
        push 1
        pop r12
        jmp manual_LBB39_481
manual_LBB39_243:
        call dl_begin
        mov dword[still_dd], 1
        jmp manual_LBB39_339
manual_LBB39_244:
        lea rdi, [manual_L_str_365]
        call out_html
        lea r14, [rbp - 64]
        mov rdi, rbx
        mov rsi, r14
        call scan_expression
        mov rbx, rax
        mov r15d, dword[r14]
        xor r12d, r12d
        test r15d, r15d
        cmovg r12d, r15d
        lea r14, [manual_L_str_366]
manual_LBB39_245:
        sub r12d, 1
        jb manual_LBB39_247
        mov rdi, r14
        call out_html
        jmp manual_LBB39_245
manual_LBB39_247:
        mov dword[curpos], r15d
        jmp manual_LBB39_815
manual_LBB39_248:
        add r15, rax
        cmp byte[rcx], 32
        cmove r15, rcx
        dec r15
manual_LBB39_249:
        mov al, byte[r15 + 1]
        inc r15
        movsx ecx, al
        cmp cl, 32
        setne dl
        add ecx, -14
        cmp ecx, -5
        setb cl
        and cl, dl
        cmp cl, 1
        jne manual_LBB39_249
        xor ecx, ecx
        cmp al, 34
        sete cl
        add r15, rcx
        lea r12, [strdef]
manual_LBB39_251:
        mov r12, qword[r12]
        test r12, r12
        je manual_LBB39_446
        cmp dword[r12], ebx
        je manual_LBB39_566
        add r12, 16
        jmp manual_LBB39_251
manual_LBB39_254:
        cmp cl, 10
        jne manual_LBB39_490
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        jmp manual_LBB39_814
manual_LBB39_256:
        mov al, 1
        mov dword[rbp - 56], eax
manual_LBB39_257:
        lea rsi, [rbp - 304]
        lea r12, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        mov rdx, r12
        call fill_words
        mov r15, rax
        movsx eax, byte[rbx]
        shl eax, 8
        movsxd rcx, r13d
        movsx ecx, byte[r14 + rcx - 1]
        add ecx, eax
        mov dword[rbp - 48], ecx
        mov dword[rbp - 60], ecx
        mov dword[rbp - 64], 2
        cmp dword[r12], 1
        jne manual_LBB39_259
        lea r14, [manual_L_str_394]
        mov qword[rbp - 296], r14
        push 2
        jmp manual_LBB39_260
manual_LBB39_259:
        mov rax, qword[rbp - 296]
        lea r14, [rax - 1]
        mov qword[rbp - 296], r14
        mov byte[rax - 1], 46
        mov dword[rbp - 64], 3
        push 3
manual_LBB39_260:
        pop r12
        inc r15
        mov rbx, r15
manual_LBB39_262:
        cmp byte[rbx], 0
        je manual_LBB39_265
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        call strncmp
        test eax, eax
        je manual_LBB39_265
        mov rdi, rbx
        call skip_till_newline
        mov rbx, rax
        jmp manual_LBB39_262
manual_LBB39_265:
        lea r12, [defdef]
        mov edx, dword[rbp - 56]
        mov ecx, dword[rbp - 48]
manual_LBB39_266:
        mov r12, qword[r12]
        xor r13d, r13d
        test r12, r12
        je manual_LBB39_269
        cmp dword[r12], ecx
        je manual_LBB39_415
        add r12, 16
        jmp manual_LBB39_266
manual_LBB39_269:
        xor eax, eax
        jmp manual_LBB39_417
manual_LBB39_270:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        lea rdi, [manual_L_str_406]
manual_LBB39_271:
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
manual_LBB39_272:
        mov rbx, rax
        jmp manual_LBB39_152
manual_LBB39_273:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor edx, edx
        cmp byte[rbx], 10
        sete dl
        movsxd rax, r13d
        lea rbx, [r14 + rax]
        add rbx, -4
        lea rcx, [r14 + rax]
        add rcx, -3
        lea rsi, [r14 + rax]
        add rsi, -2
manual_LBB39_274:
        mov dil, byte[rsi + rdx]
        movsx r8d, dil
        cmp dil, 32
        setne al
        add r8d, -14
        cmp r8d, -5
        setb r8b
        inc rbx
        inc rcx
        inc rsi
        cmp dil, 10
        je manual_LBB39_276
        and al, r8b
        je manual_LBB39_274
manual_LBB39_276:
        add rbx, rdx
        xor eax, eax
manual_LBB39_277:
        movsx r8d, dil
        mov r9d, r8d
        and r9d, -33
        add r9d, -65
        cmp r9d, 26
        setb r9b
        add r8d, -48
        cmp r8d, 10
        setb r8b
        or r8b, r9b
        cmp r8b, 1
        jne manual_LBB39_280
        cmp rax, 96
        jae manual_LBB39_280
        lea r8, [rdx + rax]
        mov byte[rbp + rax - 304], dil
        inc rax
        mov dil, byte[rsi + r8]
        inc rbx
        jmp manual_LBB39_277
manual_LBB39_280:
        add rcx, rdx
        add rcx, rax
manual_LBB39_281:
        mov dl, byte[rcx]
        movsx edx, dl
        cmp dl, 32
        setne sil
        lea edi, [rdx - 14]
        cmp edi, -5
        setb dil
        inc rcx
        inc rbx
        cmp dl, 10
        je manual_LBB39_283
        and sil, dil
        je manual_LBB39_281
manual_LBB39_283:
        mov esi, edx
        add esi, -58
        cmp esi, -10
        jb manual_LBB39_498
        mov byte[rbp + rax - 304], 40
manual_LBB39_285:
        movsx esi, dl
        mov edi, esi
        and edi, -33
        add edi, -65
        cmp edi, 26
        setb dil
        add esi, -48
        cmp esi, 10
        setb sil
        or sil, dil
        cmp sil, 1
        jne manual_LBB39_492
        cmp rax, 95
        ja manual_LBB39_492
        inc rbx
        mov byte[rbp + rax - 303], dl
        mov dl, byte[rcx]
        inc rcx
        inc rax
        jmp manual_LBB39_285
manual_LBB39_288:
        push 10
        pop rsi
        mov rdi, rbx
        call strchr
        mov r14, rax
        test rax, rax
        je manual_LBB39_591
        mov r15b, byte[r14]
        mov byte[r14], 0
        jmp manual_LBB39_592
manual_LBB39_290:
        movsxd rax, r13d
manual_LBB39_291:
        cmp byte[r14 + rax - 2], 10
        lea rax, [rax + 1]
        jne manual_LBB39_291
        add r14, rax
        add r14, -3
        mov byte[r14], 0
        lea rdi, [diagnostics]
        lea rsi, [manual_L_str_367]
        mov rdx, rbx
        xor eax, eax
        call fprintf
        mov byte[r14], 10
        jmp manual_LBB39_442
manual_LBB39_293:
        xor eax, eax
        cmp cl, 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        push -1
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        mov rdi, rbx
        call trans_char
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff
        mov rbx, rax
manual_LBB39_294:
        push 48
        pop rdi
        call change_to_size
manual_LBB39_295:
        mov rdi, rax
manual_LBB39_296:
        call out_html
        jmp manual_LBB39_388
manual_LBB39_297:
        cmp dword[still_dd], 0
        lea rax, [manual_L_str_356]
        lea rdi, [manual_L_str_355]
        cmove rdi, rax
        call out_html
        and dword[curpos], 0
        mov al, byte[rbx]
        cmp al, byte[escapesym]
        jne manual_LBB39_815
        movsxd rax, r13d
        lea rdi, [r14 + rax]
        dec rdi
        call scan_escape
        mov rbx, rax
        jmp manual_LBB39_815
manual_LBB39_299:
        cmp cl, 10
        jne manual_LBB39_500
        push 48
        pop rdi
        jmp manual_LBB39_812
manual_LBB39_301:
        xor r15d, r15d
        lea r12, [tabstops]
manual_LBB39_302:
        mov dword[rbp - 64], r15d
        mov eax, r15d
        lea r14, [r12 + 4*rax]
        lea eax, [r15 - 1]
        movsxd r13, eax
manual_LBB39_303:
        cmp cl, 10
        je manual_LBB39_314
        mov rdi, rbx
        mov rsi, r14
        call scan_expression
        test r15d, r15d
        je manual_LBB39_308
        movzx ecx, byte[rbx]
        cmp ecx, 45
        je manual_LBB39_307
        cmp ecx, 43
        jne manual_LBB39_308
manual_LBB39_307:
        mov ecx, dword[r12 + 4*r13]
        add dword[r14], ecx
manual_LBB39_308:
        mov rbx, rax
manual_LBB39_309:
        movzx ecx, byte[rbx]
        cmp ecx, 32
        je manual_LBB39_311
        cmp ecx, 9
        jne manual_LBB39_312
manual_LBB39_311:
        inc rbx
        jmp manual_LBB39_309
manual_LBB39_312:
        cmp r15d, 18
        ja manual_LBB39_303
        inc r15d
        jmp manual_LBB39_302
manual_LBB39_314:
        mov dword[maxtstop], r15d
        jmp manual_LBB39_387
manual_LBB39_315:
        shl eax, 8
        movsxd rcx, r13d
        lea r15, [r14 + rcx]
        movsx r14d, byte[r14 + rcx - 1]
        add r14d, eax
        mov dword[rbp - 60], r14d
        lea rbx, [intdef]
manual_LBB39_316:
        mov rbx, qword[rbx]
        test rbx, rbx
        je manual_LBB39_447
        cmp dword[rbx], r14d
        je manual_LBB39_449
        add rbx, 16
        jmp manual_LBB39_316
manual_LBB39_319:
        cmp cl, 10
        jne manual_LBB39_505
        mov byte[fieldsym], 0
        xor eax, eax
        jmp manual_LBB39_506
manual_LBB39_321:
        and dword[curpos], 0
        movsxd r13, r13d
        lea rcx, [r14 + r13]
        dec rcx
manual_LBB39_322:
        movzx r12d, byte[rbx]
        test r12d, r12d
        je manual_LBB39_325
        cmp r12d, 10
        je manual_LBB39_325
        inc rbx
        inc rcx
        jmp manual_LBB39_322
manual_LBB39_325:
        mov byte[rbx], 0
        mov eax, dword[include_page.nesting]
        inc eax
        mov dword[include_page.nesting], eax
        cmp eax, 16
        ja manual_LBB39_853
        mov qword[rbp - 56], rcx
manual_LBB39_327:
        mov al, byte[r14 + r13 - 2]
        movsx eax, al
        cmp al, 32
        setne cl
        add eax, -14
        cmp eax, -5
        setb al
        and al, cl
        inc r13
        cmp al, 1
        jne manual_LBB39_327
        lea rdi, [r14 + r13]
        add rdi, -3
        mov qword[rbp - 48], rdi
        call strlen
        mov r15, rax
        neg r15
        add rax, r13
        add rax, r14
        add rax, -4
manual_LBB39_329:
        test r15, r15
        je manual_LBB39_852
        mov cl, byte[rax]
        movsx ecx, cl
        cmp cl, 32
        setne dl
        add ecx, -14
        cmp ecx, -5
        setb cl
        test dl, cl
        jne manual_LBB39_413
        mov byte[rax], 0
        inc r15
        dec rax
        jmp manual_LBB39_329
manual_LBB39_332:
        cmp dword[fillout], 0
        je manual_LBB39_334
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        push 48
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        lea rdi, [manual_L_str_363]
        call out_html
manual_LBB39_334:
        and dword[curpos], 0
        and dword[fillout], 0
        jmp manual_LBB39_12
manual_LBB39_335:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        lea rdi, [manual_L_str_421]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        mov rdi, qword[r15 + 8*rax]
        call out_html
        lea rdi, [manual_L_str_422]
        call out_html
        lea rdi, [NEWLINE]
        call out_html
        cmp dword[fillout], r14d
        jne manual_LBB39_153
        jmp manual_LBB39_390
manual_LBB39_336:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        lea rdi, [manual_L_str_424]
        jmp manual_LBB39_151
manual_LBB39_337:
        mov byte[scan_request.mandoc_command], 1
manual_LBB39_338:
        cmp byte[output_possible], 0
        je manual_LBB39_341
manual_LBB39_339:
        mov rdi, qword[rbp - 48]
        call skip_till_newline
        mov rbx, rax
        jmp manual_LBB39_387
manual_LBB39_340:
        mov rdi, qword[rbp - 48]
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        lea rdi, [manual_L_str_419]
        call out_html
        xor r14d, r14d
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        lea rdi, [manual_L_str_420]
        jmp manual_LBB39_149
manual_LBB39_341:
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        call fill_words
        mov rbx, rax
        mov byte[rax], 0
        mov r15d, dword[r14]
        cmp r15d, 2
        jl manual_LBB39_824
        mov byte[output_possible], 1
        lea rdi, [manual_L_str_383]
        call out_html
        mov r14, qword[rbp - 304]
        mov rdi, r14
        call out_html
        lea rdi, [manual_L_str_384]
        call out_html
        lea rdi, [manual_L_str_385]
        call out_html
        lea rdi, [manual_L_str_386]
        call out_html
        mov rdi, r14
        call out_html
        lea rdi, [manual_L_str_387]
        call out_html
        cmp r15d, 5
        jb manual_LBB39_630
        mov rdi, qword[rbp - 272]
        call out_html
        mov r14, qword[rbp - 296]
        jmp manual_LBB39_819
manual_LBB39_344:
        push 3
        pop r14
        mov dword[rbp - 60], 3
        movsxd rax, r13d
manual_LBB39_345:
        mov cl, byte[rsi + rax + 2]
        inc rsi
        cmp cl, 32
        je manual_LBB39_345
        lea r15, [rsi + rax]
        cmp cl, r9b
        jne manual_LBB39_444
        cmp byte[r15 + 2], 34
        jne manual_LBB39_444
manual_LBB39_348:
        cmp byte[rsi + rax + 1], 10
        lea rsi, [rsi + 1]
        jne manual_LBB39_348
        add rsi, rax
        lea r15, [manual_L_str_362]
        mov rbx, rsi
        jmp manual_LBB39_608
manual_LBB39_350:
        mov byte[escapesym], 0
        jmp manual_LBB39_12
manual_LBB39_351:
        cmp dword[fillout], 0
        jne manual_LBB39_353
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        push 48
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        lea rdi, [manual_L_str_361]
        call out_html
manual_LBB39_353:
        and dword[curpos], 0
        mov dword[fillout], 1
        jmp manual_LBB39_12
manual_LBB39_354:
        cmp dword[ifelseval], 0
        je manual_LBB39_815
        movsxd rax, r13d
        mov byte[r14 + rax - 3], 10
        push 1
        pop rsi
        mov rdi, rbx
manual_LBB39_356:
        xor edx, edx
        call scan_troff
        jmp manual_LBB39_14
manual_LBB39_357:
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        mov rdx, r14
        call fill_words
        mov rbx, rax
        call dl_begin
        cmp dword[r14], 0
        je manual_LBB39_359
        mov rdi, qword[rbp - 304]
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
manual_LBB39_359:
        inc rbx
        lea rdi, [manual_L_str_371]
        jmp manual_LBB39_386
manual_LBB39_360:
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        mov rdx, r14
        call fill_words
        mov rbx, rax
        mov byte[rax], 0
        mov eax, dword[current_font]
        lea eax, [4*rax + 1]
        mov dword[current_font], 1
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        mov r12d, dword[r14]
        cmp r12d, 2
        jl manual_LBB39_362
        mov rax, qword[rbp - 296]
        mov byte[rax - 1], 0
manual_LBB39_362:
        mov rdi, qword[rbp - 304]
        call lookup_abbrev
        mov r14, rax
        mov rdi, rax
        call strlen
        add dword[curpos], eax
        mov rdi, r14
        call out_html
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        mov rdi, qword[r15 + 8*rax]
        call out_html
        cmp r12d, 2
        jl manual_LBB39_364
        mov rdi, qword[rbp - 296]
        call out_html
manual_LBB39_364:
        mov byte[rbx], 10
        inc rbx
        jmp manual_LBB39_388
manual_LBB39_365:
        and dword[rbp - 116], 0
        and qword[rbp - 104], 0
        mov r14, qword[rbp - 48]
manual_LBB39_366:
        cmp byte[r14], 10
        lea r14, [r14 + 1]
        jne manual_LBB39_366
        cmp byte[r14], 46
        jne manual_LBB39_507
        dec r14
        jmp manual_LBB39_442
manual_LBB39_369:
        call dl_begin
        mov rdi, qword[rbp - 48]
        call skip_till_newline
        mov rbx, rax
        cmp byte[rax], 0
        je manual_LBB39_617
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff
        mov rbx, rax
        lea rdi, [manual_L_str_372]
        jmp manual_LBB39_386
manual_LBB39_371:
        xor r15d, r15d
        jmp manual_LBB39_373
manual_LBB39_372:
        xor r15d, r15d
        mov byte[scan_request.mandoc_command], 1
manual_LBB39_373:
        xor eax, eax
        cmp cl, 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rbx, [r14 + rcx]
        add rbx, -2
        call dl_down
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        xor edi, edi
        call change_to_size
        mov rdi, rax
        call out_html
        cmp dword[fillout], 0
        jne manual_LBB39_375
        mov dword[fillout], 1
        lea rdi, [manual_L_str_376]
        call out_html
manual_LBB39_375:
        mov rdi, rbx
        call trans_char
        and qword[rbp - 304], 0
        mov al, byte[manual_label+3]
        inc al
        mov byte[manual_label+3], al
        cmp al, 91
        jl manual_LBB39_377
        mov byte[manual_label+3], 65
        inc byte[manual_label+2]
manual_LBB39_377:
        mov ecx, r15d
        cmp r15d, dword[subs]
        je manual_LBB39_379
        push 6
        pop rdi
        call manidx_need
        movsxd rdi, dword[mip]
        add rdi, qword[manidx]
        xor r14d, r14d
        cmp dword[subs], 0
        sete r14b
        lea rax, [manual_L_str_457]
        lea rsi, [manual_L_str_456]
        cmove rsi, rax
        call strcpy
        mov ecx, r15d
        mov eax, dword[mip]
        neg r14d
        add eax, r14d
        add eax, 6
        mov dword[mip], eax
manual_LBB39_379:
        mov dword[subs], ecx
        push 1
        pop rsi
        lea r14, [rbp - 304]
        mov rdi, rbx
        mov rdx, r14
        call scan_troff
        mov r14, qword[r14]
        mov rdi, r14
        call strlen
        lea edi, [rax + 100]
        call manidx_need
        movsxd rdi, dword[mip]
        add rdi, qword[manidx]
        lea rsi, [manual_L_str_458]
        lea rdx, [manual_label]
        mov rcx, r14
        xor eax, eax
        call sprintf
        test r14, r14
        je manual_LBB39_382
        mov rax, qword[r14 - 8]
        cmp rax, 9
        ja manual_LBB39_382
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14 - 16], rdx
        add r14, -16
        mov qword[rcx + 8*rax], r14
manual_LBB39_382:
        mov rax, qword[manidx]
        mov ecx, dword[mip]
manual_LBB39_383:
        movsxd rdx, ecx
        cmp byte[rax + rdx], 0
        je manual_LBB39_385
        inc ecx
        mov dword[mip], ecx
        jmp manual_LBB39_383
manual_LBB39_385:
        lea rdi, [manual_L_str_377]
        call out_html
        lea rdi, [manual_label]
        call out_html
        lea rax, [manual_L_str_379]
        lea rdi, [manual_L_str_378]
        cmp byte[rbp - 56], 0
        cmovne rdi, rax
        lea r15, [manual_L_str_380]
        lea rax, [manual_L_str_382]
        lea r14, [manual_L_str_381]
        cmovne r14, rax
        call out_html
        push 8
        pop rdx
        mov rdi, rbx
        mov rsi, r15
        call strncmp
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[scan_request.mandoc_synopsis], ecx
        lea rax, [scan_troff]
        lea rcx, [scan_troff_mandoc]
        cmp byte[scan_request.mandoc_command], 0
        cmove rcx, rax
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call rcx
        mov rbx, rax
        mov rdi, r14
manual_LBB39_386:
        call out_html
manual_LBB39_387:
        and dword[curpos], 0
        jmp manual_LBB39_388
manual_LBB39_393:
        lea rdi, [NEWLINE]
        call out_html
        lea rdi, [manual_L_str_407]
        call out_html
        mov eax, dword[current_font]
        lea eax, [4*rax + 3]
        mov dword[current_font], 3
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        movsxd rcx, r13d
        add rcx, rax
        lea rdi, [r14 + rcx]
        add rdi, -2
        xor r14d, r14d
        push 1
        pop rsi
        xor edx, edx
        call scan_troff_mandoc
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        mov rdi, qword[r15 + 8*rax]
        call out_html
        lea rdi, [manual_L_str_408]
        jmp manual_LBB39_151
manual_LBB39_394:
        mov rdi, qword[rbp - 48]
        call trans_char
        lea rdi, [manual_L_str_417]
        call out_html
        cmp byte[rbx], 10
        je manual_LBB39_842
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        cdqe
        lea r14, [switchfont]
        mov rdi, qword[r14 + 8*rax]
        call out_html
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov ecx, dword[current_font]
        and dword[current_font], 0
        mov rbx, rax
        shl ecx, 2
        movsxd rax, ecx
        jmp manual_LBB39_841
manual_LBB39_396:
        cmp dword[fillout], 0
        je manual_LBB39_398
        lea rdi, [manual_L_str_418]
manual_LBB39_159:
        call out_html
        jmp manual_LBB39_399
manual_LBB39_398:
        lea rdi, [NEWLINE]
        call out_html
        mov byte[NEWLINE], 10
manual_LBB39_399:
        mov rdi, qword[rbp - 48]
        and dword[curpos], 0
        jmp manual_LBB39_13
manual_LBB39_400:
        mov eax, dword[current_font]
        lea eax, [4*rax + 1]
        mov dword[current_font], 1
        cdqe
        lea r14, [switchfont]
        mov rdi, qword[r14 + 8*rax]
        call out_html
        mov rdi, qword[rbp - 48]
        call trans_char
        cmp byte[rbx], 10
        jne manual_LBB39_839
        lea rdi, [manual_L_str_431]
        jmp manual_LBB39_838
manual_LBB39_402:
        mov eax, dword[itemdepth]
        cmp rax, 29
        ja manual_LBB39_844
        lea rcx, [dl_set]
        mov eax, dword[rcx + 4*rax]
        lea ecx, [rax - 2]
        cmp ecx, 2
        jae manual_LBB39_779
        lea rdi, [manual_L_str_403]
        call out_html
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        jmp manual_LBB39_842
manual_LBB39_405:
        mov dword[maxtstop], 20
        push 8
        pop rax
        xor ecx, ecx
        lea rdx, [tabstops]
        mov rdi, qword[rbp - 48]
manual_LBB39_406:
        cmp rcx, 80
        je manual_LBB39_13
        mov dword[rcx + rdx], eax
        add eax, 8
        add rcx, 4
        jmp manual_LBB39_406
manual_LBB39_408:
        mov eax, dword[scan_request.mandoc_bd_options]
        test al, 1
        je manual_LBB39_782
        cmp dword[fillout], 0
        mov rbx, qword[rbp - 48]
        jne manual_LBB39_783
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        push 48
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        lea rdi, [manual_L_str_414]
        call out_html
        mov eax, dword[scan_request.mandoc_bd_options]
        jmp manual_LBB39_783
manual_LBB39_411:
        push 10
        pop rsi
        mov rdi, rbx
        call strchr
        mov r14, rax
        test rax, rax
        je manual_LBB39_618
        mov r15b, byte[r14]
        mov byte[r14], 0
        jmp manual_LBB39_619
manual_LBB39_413:
        mov r14, qword[fname]
        mov rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne manual_LBB39_551
        xor edx, edx
        jmp manual_LBB39_585
manual_LBB39_415:
        mov eax, 0
        test dl, dl
        je manual_LBB39_417
        mov rdi, qword[r12 + 8]
        call strlen
manual_LBB39_417:
        lea ecx, [rbx + rax]
        sub ecx, r15d
        lea ecx, [2*rcx + 4]
        movsxd rdi, ecx
        mov r14, rax
        call xmalloc
        mov rdx, r14
        mov r14, rax
        test edx, edx
        mov eax, 0
        cmovg eax, edx
manual_LBB39_418:
        cmp rax, r13
        je manual_LBB39_420
        mov rcx, qword[r12 + 8]
        mov cl, byte[rcx + r13]
        mov byte[r14 + r13], cl
        inc r13
        jmp manual_LBB39_418
manual_LBB39_420:
        mov dword[rbp - 64], eax
        test edx, edx
        jle manual_LBB39_422
        cmp byte[r14 + rax - 1], 10
        je manual_LBB39_427
manual_LBB39_422:
        mov ecx, eax
        inc ecx
        mov dword[rbp - 64], ecx
        mov byte[r14 + rax], 10
        mov eax, ecx
        jmp manual_LBB39_427
manual_LBB39_423:
        mov dl, byte[r15]
        cmp dl, 92
        jne manual_LBB39_426
        cmp byte[r15 + 1], 92
        jne manual_LBB39_426
        inc r15
manual_LBB39_426:
        lea eax, [rcx + 1]
        mov dword[rbp - 64], eax
        mov byte[r14 + rcx], dl
        inc r15
manual_LBB39_427:
        movsxd rcx, eax
        cmp r15, rbx
        jne manual_LBB39_423
        mov byte[r14 + rcx], 0
        test r12, r12
        je manual_LBB39_443
        mov rax, qword[r12 + 8]
        test rax, rax
        je manual_LBB39_432
        mov rcx, qword[rax - 8]
        cmp rcx, 9
        ja manual_LBB39_432
        lea rdx, [pool]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax - 16], rsi
        add rax, -16
        mov qword[rdx + 8*rcx], rax
manual_LBB39_432:
        mov qword[r12 + 8], r14
        jmp manual_LBB39_815
manual_LBB39_433:
        mov rsi, qword[rdx + 8]
        test rsi, rsi
        je manual_LBB39_436
        mov rdi, qword[rsi - 8]
        cmp rdi, 9
        ja manual_LBB39_436
        lea r8, [pool]
        mov r9, qword[r8 + 8*rdi]
        mov qword[rsi - 16], r9
        add rsi, -16
        mov qword[r8 + 8*rdi], rsi
manual_LBB39_436:
        and dword[rdx], 0
manual_LBB39_437:
        lea rdx, [strdef]
manual_LBB39_438:
        mov rdx, qword[rdx]
        test rdx, rdx
        je manual_LBB39_442
        cmp dword[rdx], ecx
        je manual_LBB39_441
        add rdx, 16
        jmp manual_LBB39_438
manual_LBB39_441:
        mov dword[rdx], eax
manual_LBB39_442:
        mov rbx, r14
        jmp manual_LBB39_388
manual_LBB39_443:
        push 24
        pop rdi
        call xmalloc
        mov ecx, dword[rbp - 48]
        mov dword[rax], ecx
        mov rcx, qword[defdef]
        mov qword[rax + 16], rcx
        mov qword[rax + 8], r14
        mov qword[defdef], rax
        jmp manual_LBB39_815
manual_LBB39_444:
        lea rbx, [rsi + rax]
        inc rbx
        cmp cl, 10
        jne manual_LBB39_603
        lea r15, [manual_L_str_362]
        jmp manual_LBB39_608
manual_LBB39_446:
        mov byte[single_escape], 1
        and dword[curpos], 0
        push 24
        pop rdi
        call xmalloc
        mov r13d, r14d
        mov r14, rax
        mov dword[rax], ebx
        and dword[rax + 4], 0
        mov rax, qword[strdef]
        mov qword[r14 + 16], rax
        and qword[r14 + 8], 0
        mov qword[strdef], r14
        lea r12, [rbp - 304]
        and qword[r12], 0
        push 1
        pop rsi
        mov rdi, r15
        mov rdx, r12
        call scan_troff
        mov rbx, rax
        mov rax, qword[r12]
        mov qword[r14 + 8], rax
        mov eax, dword[curpos]
        mov dword[r14 + 4], eax
        mov r14d, r13d
        jmp manual_LBB39_796
manual_LBB39_447:
        push 24
        pop rdi
        call xmalloc
        mov rbx, rax
        mov dword[rax], r14d
        and qword[rax + 4], 0
        mov rax, qword[intdef]
        mov qword[rbx + 16], rax
        mov qword[intdef], rbx
        jmp manual_LBB39_449
manual_LBB39_448:
        inc r15
manual_LBB39_449:
        movzx eax, byte[r15]
        cmp eax, 32
        je manual_LBB39_448
        cmp eax, 9
        je manual_LBB39_448
        lea rsi, [rbx + 4]
        mov rdi, r15
        call scan_expression
        mov cl, byte[rax]
        cmp cl, 10
        je manual_LBB39_504
manual_LBB39_452:
        cmp cl, 32
        je manual_LBB39_454
        movzx ecx, cl
        cmp ecx, 9
        jne manual_LBB39_503
manual_LBB39_454:
        mov cl, byte[rax + 1]
        inc rax
        jmp manual_LBB39_452
manual_LBB39_455:
        cmp byte[scan_request.mandoc_command], 1
        jne manual_LBB39_12
        lea eax, [rdi - 91]
        cmp eax, -26
        setb al
        lea ecx, [rdx - 123]
        cmp ecx, -26
        setb cl
        or cl, al
        cmp cl, 1
        jne manual_LBB39_458
        add edi, -123
        cmp edi, -26
        setb al
        add edx, -91
        cmp edx, -26
        setb cl
        or cl, al
        jne manual_LBB39_12
manual_LBB39_458:
        xor eax, eax
manual_LBB39_459:
        cmp rax, 2
        je manual_LBB39_807
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx]
        cmp cl, 1
        sbb rdx, -1
        mov qword[rbp - 48], rdx
        mov byte[rbp + rax - 304], cl
        inc rax
        jmp manual_LBB39_459
manual_LBB39_461:
        add r14, rdx
        dec r14
manual_LBB39_462:
        test cl, cl
        je manual_LBB39_465
        movzx eax, cl
        cmp eax, 10
        je manual_LBB39_465
        mov cl, byte[r14]
        inc r14
        jmp manual_LBB39_462
manual_LBB39_465:
        lea r15, [manual_L_str_354]
        push 3
        pop r12
        mov rbx, r14
manual_LBB39_466:
        mov r13b, byte[rbx]
        test r13b, r13b
        je manual_LBB39_472
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        call strncmp
        test eax, eax
        je manual_LBB39_472
manual_LBB39_468:
        inc rbx
        test r13b, r13b
        je manual_LBB39_471
        cmp r13b, 10
        je manual_LBB39_466
        mov r13b, byte[rbx]
        jmp manual_LBB39_468
manual_LBB39_471:
        dec rbx
        jmp manual_LBB39_466
manual_LBB39_472:
        mov byte[rbx], 0
        lea rdx, [strdef]
        mov r15d, dword[rbp - 60]
manual_LBB39_473:
        mov rdx, qword[rdx]
        test rdx, rdx
        je manual_LBB39_628
        cmp dword[rdx], r15d
        je manual_LBB39_786
        add rdx, 16
        jmp manual_LBB39_473
manual_LBB39_476:
        mov byte[escapesym], cl
        jmp manual_LBB39_388
manual_LBB39_477:
        and dword[rbp - 60], 0
        movsxd rax, r13d
        xor r12d, r12d
manual_LBB39_478:
        lea edx, [rcx - 48]
        cmp dl, 9
        ja manual_LBB39_480
        movzx ecx, cl
        imul edx, r12d, 10
        lea r12d, [rcx + rdx]
        add r12d, -48
        mov dword[rbp - 60], r12d
        mov cl, byte[r14 + rax - 1]
        inc rax
        jmp manual_LBB39_478
manual_LBB39_480:
        test r12d, r12d
        setg r15b
        lea rbx, [r14 + rax]
        add rbx, -2
manual_LBB39_481:
        mov rdi, rbx
        call skip_till_newline
        mov rbx, rax
        test r15b, r15b
        je manual_LBB39_388
        lea rdi, [manual_L_str_357]
        call out_html
        push 1
        pop r14
        lea r15, [rbp - 304]
        push 4
        pop r13
manual_LBB39_483:
        test r12d, r12d
        je manual_LBB39_489
        cmp byte[rbx], 0
        je manual_LBB39_489
        and qword[rbp - 304], 0
        mov rdi, rbx
        mov esi, r14d
        mov rdx, r15
        call scan_troff
        mov rbx, rax
        mov r12, qword[rbp - 304]
        test r12, r12
        je manual_LBB39_488
        mov rdi, r12
        lea rsi, [manual_L_str_358]
        mov rdx, r13
        call strncmp
        test eax, eax
        je manual_LBB39_488
        mov rdi, r12
        call out_html
        lea rdi, [manual_L_str_359]
        call out_html
        dec dword[rbp - 60]
manual_LBB39_488:
        mov r12d, dword[rbp - 60]
        jmp manual_LBB39_483
manual_LBB39_489:
        lea rdi, [manual_L_str_360]
        jmp manual_LBB39_386
manual_LBB39_490:
        cmp cl, r9b
        jne manual_LBB39_629
        lea r14, [rbp - 304]
        mov rdi, rbx
        mov rsi, r14
        call scan_expression
        mov rbx, rax
        dec rbx
        mov edi, dword[r14]
        call change_to_font
        jmp manual_LBB39_813
manual_LBB39_492:
        mov byte[rbp + rax - 303], 41
        add rax, 2
        jmp manual_LBB39_498
manual_LBB39_493:
        cmp rax, 97
        jg manual_LBB39_499
        cmp dl, 32
        je manual_LBB39_497
        movsx ecx, dl
        add ecx, -14
        cmp ecx, -6
        ja manual_LBB39_497
        mov byte[rbp + rax - 304], dl
        inc rax
manual_LBB39_497:
        mov dl, byte[rbx + 1]
        inc rbx
manual_LBB39_498:
        cmp dl, 10
        jne manual_LBB39_493
manual_LBB39_499:
        mov word[rbp + rax - 304], 10
        lea rdi, [rbp - 304]
        push 1
        pop rsi
        xor edx, edx
        call scan_troff_mandoc
        jmp manual_LBB39_228
manual_LBB39_500:
        and dword[rbp - 64], 0
        and dword[rbp - 60], 0
        cmp ecx, 43
        je manual_LBB39_808
        cmp ecx, 45
        jne manual_LBB39_811
        push -1
        jmp manual_LBB39_809
manual_LBB39_503:
        add rbx, 8
        mov rdi, rax
        mov rsi, rbx
        call scan_expression
manual_LBB39_504:
        mov rdi, rax
        jmp manual_LBB39_13
manual_LBB39_505:
        mov byte[fieldsym], cl
        movsxd rax, r13d
        mov al, byte[r14 + rax - 1]
manual_LBB39_506:
        mov byte[padsym], al
        jmp manual_LBB39_815
manual_LBB39_507:
        mov eax, dword[current_font]
        mov ecx, dword[current_size]
        mov dword[rbp - 144], ecx
        mov ecx, dword[fillout]
        mov dword[rbp - 140], ecx
        and dword[current_font], 0
        mov qword[rbp - 312], rax
        lea eax, [4*rax]
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        xor edi, edi
        call change_to_size
        mov rdi, rax
        call out_html
        cmp dword[fillout], 0
        jne manual_LBB39_509
        mov dword[fillout], 1
        lea rdi, [manual_L_str_459]
        call out_html
manual_LBB39_509:
        mov rdi, r14
manual_LBB39_510:
        movzx eax, byte[rdi]
        test eax, eax
        je manual_LBB39_513
        cmp eax, 10
        je manual_LBB39_513
        inc rdi
        jmp manual_LBB39_510
manual_LBB39_513:
        xor r13d, r13d
        cmp byte[rdi - 1], 59
        jne manual_LBB39_635
        mov cl, 9
        mov qword[rbp - 128], 0
        mov dword[rbp - 136], 0
        mov dword[rbp - 68], 0
        mov dword[rbp - 132], 0
        mov qword[rbp - 80], rdi
manual_LBB39_515:
        mov byte[rbp - 56], cl
        cmp r14, rdi
        jae manual_LBB39_636
        lea rsi, [r14 - 1]
manual_LBB39_517:
        mov rbx, rsi
        mov rdx, r14
        inc rsi
        mov al, byte[rbx + 1]
        movsx eax, al
        cmp al, 32
        setne cl
        add eax, -14
        cmp eax, -5
        setb al
        and al, cl
        inc r14
        cmp al, 1
        jne manual_LBB39_517
        mov qword[rbp - 112], rdx
        mov qword[rbp - 48], r14
        lea r13, [tableopt]
        lea r12, [tableoptl]
        xor r15d, r15d
manual_LBB39_519:
        cmp r15, 8
        je manual_LBB39_522
        mov rdi, qword[r13]
        movsxd rdx, dword[r12]
        mov r14, rsi
        call strncmp
        test eax, eax
        je manual_LBB39_526
        inc r15
        add r12, 4
        add r13, 8
        mov rsi, r14
        jmp manual_LBB39_519
manual_LBB39_522:
        mov dword[rbp - 84], 8
manual_LBB39_523:
        mov cl, byte[rbp - 56]
manual_LBB39_524:
        xor r13d, r13d
        mov rdi, qword[rbp - 80]
manual_LBB39_525:
        inc rsi
        mov r14, rsi
        jmp manual_LBB39_515
manual_LBB39_526:
        mov dword[rbp - 84], r15d
        movsxd rax, dword[r12]
        mov rsi, r14
        add rsi, rax
        test r15d, r15d
        je manual_LBB39_550
        cmp r15d, 1
        mov cl, byte[rbp - 56]
        je manual_LBB39_545
        cmp r15d, 2
        je manual_LBB39_547
        cmp r15d, 3
        je manual_LBB39_546
        cmp r15d, 4
        je manual_LBB39_536
        cmp r15d, 5
        je manual_LBB39_542
        cmp r15d, 6
        je manual_LBB39_537
        cmp r15d, 7
        jne manual_LBB39_524
manual_LBB39_534:
        cmp byte[rbx + rax + 1], 41
        lea rbx, [rbx + 1]
        jne manual_LBB39_534
        add rbx, rax
        mov rsi, rbx
        jmp manual_LBB39_524
manual_LBB39_536:
        push 2
        jmp manual_LBB39_548
manual_LBB39_537:
        mov rdx, qword[rbp - 112]
manual_LBB39_538:
        cmp byte[rsi], 40
        mov rcx, rdx
        lea rsi, [rsi + 1]
        lea rdx, [rdx + 1]
        jne manual_LBB39_538
        mov rdi, qword[rbp - 80]
manual_LBB39_540:
        movsx edx, byte[rcx + rax + 1]
        add edx, -58
        inc rcx
        cmp edx, -10
        jae manual_LBB39_540
        add rcx, rax
        mov rsi, rcx
        mov cl, byte[rbp - 56]
        xor r13d, r13d
        jmp manual_LBB39_525
manual_LBB39_542:
        mov rcx, qword[rbp - 48]
        xor r13d, r13d
        mov rdi, qword[rbp - 80]
manual_LBB39_543:
        cmp byte[rcx + rax - 1], 40
        lea rax, [rax + 1]
        jne manual_LBB39_543
        lea rsi, [rcx + rax]
        mov cl, byte[rcx + rax - 1]
        jmp manual_LBB39_525
manual_LBB39_545:
        push 1
        pop rax
        mov dword[rbp - 136], eax
        jmp manual_LBB39_524
manual_LBB39_546:
        push 1
        pop rax
        mov dword[rbp - 132], eax
        jmp manual_LBB39_524
manual_LBB39_547:
        push 1
manual_LBB39_548:
        pop rax
        mov dword[rbp - 68], eax
        jmp manual_LBB39_524
manual_LBB39_550:
        push 1
        pop rax
        mov qword[rbp - 128], rax
        jmp manual_LBB39_523
manual_LBB39_551:
        xor edx, edx
        xor r13d, r13d
manual_LBB39_552:
        lea rax, [r13 + 1]
manual_LBB39_553:
        movzx ecx, byte[r14 + rax - 1]
        test ecx, ecx
        je manual_LBB39_557
        cmp ecx, 47
        je manual_LBB39_556
        inc rax
        jmp manual_LBB39_553
manual_LBB39_556:
        mov rdx, r13
        mov r13, rax
        jmp manual_LBB39_552
manual_LBB39_557:
        mov qword[rbp - 112], rdx
        lea rsi, [manual_L_str_436]
        push 3
        pop rdx
        mov rdi, qword[rbp - 48]
        call strncmp
        test eax, eax
        jne manual_LBB39_584
        push 47
        pop rsi
        mov rdi, qword[rbp - 48]
        call strchr
        test rax, rax
        sete al
        mov rsi, qword[rbp - 112]
        cmp r13, rsi
        setbe cl
        or cl, al
        jne manual_LBB39_584
        lea rdi, [r14 + rsi]
        lea rsi, [manual_L_str_437]
        push 3
        pop rdx
        call strncmp
        mov rdx, r13
        test eax, eax
        cmove rdx, qword[rbp - 112]
        jmp manual_LBB39_585
manual_LBB39_560:
        movzx eax, cl
        cmp eax, 10
        je manual_LBB39_563
        mov cl, byte[r14 + r12 - 1]
        inc r12
manual_LBB39_562:
        test cl, cl
        jne manual_LBB39_560
manual_LBB39_563:
        mov byte[r14 + r12 - 2], 0
        cmp dword[scaninbuff], 0
        setne cl
        mov eax, dword[buffpos]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne manual_LBB39_565
        cdqe
        mov rcx, qword[buffer]
        mov byte[rcx + rax], 0
        mov rdi, qword[manual_output]
        mov rdx, qword[buffer]
        lea rsi, [manual_L_str_352]
        xor eax, eax
        call fprintf
manual_LBB39_565:
        lea rdi, [diagnostics]
        lea rsi, [manual_L_str_353]
        mov rdx, r14
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
manual_LBB39_566:
        mov byte[single_escape], 1
        and dword[curpos], 0
        cmp byte[rbp - 56], 0
        je manual_LBB39_795
        lea rdx, [r12 + 8]
        push 1
        pop rsi
        mov rdi, r15
        call scan_troff
        mov rbx, rax
        mov eax, dword[curpos]
        add dword[r12 + 4], eax
        jmp manual_LBB39_796
manual_LBB39_568:
        lea rsi, [rbp - 304]
        lea r14, [rbp - 96]
        push 10
        pop rcx
        mov rdi, rbx
        mov rdx, r14
        call fill_words
        mov rbx, rax
        mov qword[rbp - 48], rax
        mov byte[rax], 0
        movsxd r14, dword[r14]
        push 1
        pop rax
manual_LBB39_569:
        cmp rax, r14
        jge manual_LBB39_571
        mov rcx, qword[rbp + 8*rax - 304]
        mov byte[rcx - 1], 0
        inc rax
        jmp manual_LBB39_569
manual_LBB39_571:
        xor r12d, r12d
        test r14d, r14d
        mov r13d, 0
        cmovg r13d, r14d
manual_LBB39_572:
        cmp r13, r12
        je manual_LBB39_577
        and qword[rbp - 104], 0
        mov rdi, qword[rbp + 8*r12 - 304]
        cmp byte[scan_request.mandoc_command], 1
        jne manual_LBB39_575
        push 1
        pop rsi
        lea rdx, [rbp - 104]
        call scan_troff_mandoc
        jmp manual_LBB39_576
manual_LBB39_575:
        push 1
        pop rsi
        lea rdx, [rbp - 104]
        call scan_troff
manual_LBB39_576:
        mov rax, qword[rbp - 104]
        mov qword[rbp + 8*r12 - 304], rax
        inc r12
        jmp manual_LBB39_572
manual_LBB39_577:
        mov eax, r14d
manual_LBB39_578:
        cmp rax, 19
        ja manual_LBB39_580
        and qword[rbp + 8*rax - 304], 0
        inc rax
        jmp manual_LBB39_578
manual_LBB39_580:
        mov r14, qword[r15 + 8]
        mov rdi, r14
        call strlen
        lea ecx, [rax + 2]
        shl rax, 32
        mov rdx, 4294967296
        add rdx, rax
        sar rdx, 32
        mov byte[r14 + rdx], 97
        xor edx, edx
manual_LBB39_581:
        mov rsi, qword[r15 + 8]
        movsxd rdx, edx
        mov dil, byte[rsi + rdx]
        lea r8d, [rcx + rdx]
        movsxd r8, r8d
        mov byte[rsi + r8], dil
        inc edx
        test dil, dil
        jne manual_LBB39_581
        mov r14, qword[argument]
        lea rcx, [rbp - 304]
        mov qword[argument], rcx
        mov r12d, dword[newline_for_fun]
        mov rcx, qword[r15 + 8]
        sar rax, 32
        lea rdi, [rcx + rax]
        add rdi, 2
        cmp byte[scan_request.mandoc_command], 1
        jne manual_LBB39_797
        xor esi, esi
        xor edx, edx
        call scan_troff_mandoc
        jmp manual_LBB39_798
manual_LBB39_584:
        mov rdx, r13
manual_LBB39_585:
        mov rdi, rdx
        sub rdi, r15
        cmp rdi, 4096
        jae manual_LBB39_854
        mov r13, rdx
        inc rdi
        call xmalloc
        mov qword[fname], rax
        mov rdi, rax
        mov rsi, r14
        mov rdx, r13
        call memcpy
        add r13, qword[fname]
        mov rdi, r13
        mov rsi, qword[rbp - 48]
        call strcpy
        mov rdi, qword[fname]
        push 1
        pop rsi
        call read_page
        test rax, rax
        je manual_LBB39_855
        mov r15, rax
        lea rdi, [rax + 1]
        xor esi, esi
        xor edx, edx
        call scan_troff
        mov rax, qword[r15 - 8]
        cmp rax, 9
        ja manual_LBB39_589
        mov rcx, r15
        add rcx, -16
        lea rdx, [pool]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r15 - 16], rsi
        mov qword[rdx + 8*rax], rcx
manual_LBB39_589:
        mov rdi, qword[fname]
        call free
        mov qword[fname], r14
        dec dword[include_page.nesting]
        test r12b, r12b
        je manual_LBB39_388
        mov byte[rbx], 10
        mov rbx, qword[rbp - 56]
        jmp manual_LBB39_388
manual_LBB39_591:
        xor r15d, r15d
manual_LBB39_592:
        lea rsi, [manual_L_str_397]
        mov rdi, rbx
        call strstr
        test rax, rax
        je manual_LBB39_594
        push 2
        pop rax
        jmp manual_LBB39_595
manual_LBB39_594:
        lea rsi, [manual_L_str_398]
        mov rdi, rbx
        call strstr
        xor ecx, ecx
        test rax, rax
        setne cl
        lea eax, [2*rcx + 1]
manual_LBB39_595:
        mov ecx, dword[itemdepth]
        inc ecx
        mov dword[itemdepth], ecx
        cmp ecx, 29
        ja manual_LBB39_597
        mov ecx, ecx
        lea rdx, [dl_set]
        mov dword[rdx + 4*rcx], eax
        mov eax, eax
        lea rcx, [dl_open]
        mov rdi, qword[rcx + 8*rax]
        call out_html
manual_LBB39_597:
        test r14, r14
        je manual_LBB39_599
        mov byte[r14], r15b
manual_LBB39_599:
        cmp dword[fillout], 0
        je manual_LBB39_601
        lea rdi, [manual_L_str_399]
manual_LBB39_240:
        call out_html
        jmp manual_LBB39_602
manual_LBB39_601:
        lea rdi, [NEWLINE]
        call out_html
        mov byte[NEWLINE], 10
manual_LBB39_602:
        and dword[curpos], 0
        jmp manual_LBB39_815
manual_LBB39_603:
        mov dword[rbp - 60], 1
        mov byte[rsi + rax], 46
        mov eax, dword[rbp - 60]
manual_LBB39_604:
        movzx ecx, byte[rbx]
        test ecx, ecx
        je manual_LBB39_607
        cmp ecx, 10
        je manual_LBB39_607
        inc rbx
        inc eax
        mov dword[rbp - 60], eax
        jmp manual_LBB39_604
manual_LBB39_607:
        movsxd r14, eax
manual_LBB39_608:
        inc rbx
manual_LBB39_609:
        mov r12b, byte[rbx]
        test r12b, r12b
        je manual_LBB39_616
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call strncmp
        test eax, eax
        je manual_LBB39_616
manual_LBB39_611:
        inc rbx
        test r12b, r12b
        je manual_LBB39_614
        cmp r12b, 10
        je manual_LBB39_609
        mov r12b, byte[rbx]
        jmp manual_LBB39_611
manual_LBB39_614:
        dec rbx
        jmp manual_LBB39_609
manual_LBB39_615:
        inc rbx
        cmp al, 10
        je manual_LBB39_388
manual_LBB39_616:
        mov al, byte[rbx]
        test al, al
        je manual_LBB39_388
        jmp manual_LBB39_615
manual_LBB39_617:
        mov dword[still_dd], 1
        jmp manual_LBB39_387
manual_LBB39_618:
        xor r15d, r15d
manual_LBB39_619:
        lea rdi, [NEWLINE]
        call out_html
        and dword[scan_request.mandoc_bd_options], 0
        lea rsi, [manual_L_str_409]
        mov rdi, rbx
        call strstr
        test rax, rax
        je manual_LBB39_621
        mov dword[scan_request.mandoc_bd_options], 2
        lea rdi, [manual_L_str_410]
        call out_html
manual_LBB39_621:
        lea rsi, [manual_L_str_411]
        mov rdi, rbx
        call strstr
        test rax, rax
        jne manual_LBB39_623
        lea rsi, [manual_L_str_412]
        mov rdi, rbx
        call strstr
        test rax, rax
        je manual_LBB39_626
manual_LBB39_623:
        cmp dword[fillout], 0
        je manual_LBB39_625
        or byte[scan_request.mandoc_bd_options], 1
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        push 48
        pop rdi
        call change_to_size
        mov rdi, rax
        call out_html
        lea rdi, [manual_L_str_413]
        call out_html
manual_LBB39_625:
        and dword[curpos], 0
        and dword[fillout], 0
manual_LBB39_626:
        test r14, r14
        je manual_LBB39_815
        mov byte[r14], r15b
        jmp manual_LBB39_815
manual_LBB39_628:
        push 24
        pop rdi
        call xmalloc
        mov rdx, rax
        mov dword[rax], r15d
        and dword[rax + 4], 0
        mov rax, qword[strdef]
        mov qword[rdx + 16], rax
        and qword[rdx + 8], 0
        mov qword[strdef], rdx
        jmp manual_LBB39_790
manual_LBB39_629:
        mov edi, eax
        call change_to_font
        mov rdi, rax
        call out_html
        movsxd rax, r13d
        lea rbx, [r14 + rax]
        dec rbx
        jmp manual_LBB39_815
manual_LBB39_630:
        mov r14, qword[rbp - 296]
        test r14, r14
        je manual_LBB39_817
        push 1
        pop r13
        lea r12, [section_list]
manual_LBB39_632:
        lea eax, [r13 - 1]
        cdqe
        mov rsi, qword[r12 + 8*rax]
        test rsi, rsi
        je manual_LBB39_816
        mov rdi, r14
        call strcmp
        test eax, eax
        je manual_LBB39_816
        add r13d, 2
        jmp manual_LBB39_632
manual_LBB39_635:
        mov byte[rbp - 56], 9
        mov byte[rbp - 80], 1
        mov byte[rbp - 128], 1
        mov dword[rbp - 68], 0
        mov qword[rbp - 112], 0
        jmp manual_LBB39_637
manual_LBB39_636:
        inc rdi
        cmp dword[rbp - 128], 0
        sete byte[rbp - 80]
        cmp dword[rbp - 132], 0
        setne al
        mov qword[rbp - 112], rax
        cmp dword[rbp - 136], 0
        sete byte[rbp - 128]
        mov r14, rdi
manual_LBB39_637:
        lea rax, [rbp - 104]
        lea rdx, [rbp - 116]
        mov rdi, r14
        mov r14, rax
        mov rsi, rax
        call scan_format
        mov rbx, rax
        mov r15, qword[r14]
        mov rdi, r15
        call next_row
        mov r12, qword[r15]
        lea rax, [rbp - 84]
        and dword[rax], 0
manual_LBB39_638:
        mov cl, byte[rbp - 56]
manual_LBB39_639:
        test r13d, r13d
        jne manual_LBB39_721
        movzx eax, byte[rbx]
        cmp eax, 46
        je manual_LBB39_661
        cmp eax, 61
        je manual_LBB39_645
        cmp eax, 84
        je manual_LBB39_655
        cmp eax, 95
        je manual_LBB39_645
        mov r13, rbx
        test eax, eax
        je manual_LBB39_721
        jmp manual_LBB39_678
manual_LBB39_645:
        mov edx, ecx
        mov cl, byte[rbx + 1]
        cmp cl, dl
        setne dl
        cmp cl, 10
        setne sil
        test dl, sil
        jne manual_LBB39_653
        cmp cl, 10
        jne manual_LBB39_648
        cmp byte[rbx - 1], 10
        je manual_LBB39_717
manual_LBB39_648:
        test r12, r12
        je manual_LBB39_671
        mov dword[r12 + 12], eax
manual_LBB39_650:
        mov r12, qword[r12 + 48]
        test r12, r12
        je manual_LBB39_652
        cmp dword[r12 + 12], 83
        je manual_LBB39_650
manual_LBB39_652:
        mov cl, byte[rbx + 1]
        jmp manual_LBB39_672
manual_LBB39_653:
        cmp al, 84
        je manual_LBB39_656
        mov r13, rbx
        mov cl, byte[rbp - 56]
        jmp manual_LBB39_678
manual_LBB39_655:
        mov cl, byte[rbx + 1]
manual_LBB39_656:
        mov r13, rbx
        cmp cl, 123
        mov cl, byte[rbp - 56]
        jne manual_LBB39_678
        mov r13, rbx
        add r13, 2
        mov rdi, r13
        lea rsi, [manual_L_str_460]
        call strstr
        mov rbx, rax
        mov byte[rax + 1], 0
        and qword[rbp - 304], 0
        mov rdi, r13
        xor esi, esi
        lea r13, [rbp - 304]
        mov rdx, r13
        call scan_troff
        lea rdi, [itemreset]
        xor esi, esi
        mov rdx, r13
        call scan_troff
        mov byte[rbx + 1], 84
        mov rax, qword[rbp - 304]
        test r12, r12
        je manual_LBB39_665
        mov qword[r12], rax
        mov cl, byte[rbp - 56]
manual_LBB39_659:
        mov r12, qword[r12 + 48]
        test r12, r12
        je manual_LBB39_669
        cmp dword[r12 + 12], 83
        je manual_LBB39_659
        jmp manual_LBB39_670
manual_LBB39_661:
        movsx ecx, byte[rbx + 1]
        cmp ecx, 84
        jne manual_LBB39_676
        movzx edx, byte[rbx + 2]
        cmp edx, 69
        je manual_LBB39_675
        cmp edx, 38
        jne manual_LBB39_676
        cmp byte[rbx - 1], 10
        jne manual_LBB39_676
        jmp manual_LBB39_711
manual_LBB39_665:
        test rax, rax
        je manual_LBB39_668
        mov rcx, qword[rax - 8]
        cmp rcx, 9
        ja manual_LBB39_668
        lea rsi, [pool]
        mov rdx, qword[rsi + 8*rcx]
        mov qword[rax - 16], rdx
        add rax, -16
        mov qword[rsi + 8*rcx], rax
manual_LBB39_668:
        xor r12d, r12d
        mov cl, byte[rbp - 56]
        jmp manual_LBB39_670
manual_LBB39_669:
        xor r12d, r12d
manual_LBB39_670:
        mov rax, rbx
        add rbx, 4
        cmp byte[rax + 3], 10
        jmp manual_LBB39_708
manual_LBB39_671:
        xor r12d, r12d
manual_LBB39_672:
        cmp cl, 10
        jne manual_LBB39_674
        mov rdi, r15
        call next_row
        mov r15, rax
        mov r12, qword[rax]
manual_LBB39_674:
        mov cl, byte[rbp - 56]
        add rbx, 2
        jmp manual_LBB39_710
manual_LBB39_675:
        cmp byte[rbx - 1], 10
        je manual_LBB39_713
manual_LBB39_676:
        cmp byte[rbx - 1], 10
        sete dl
        add ecx, -58
        cmp ecx, -10
        setb cl
        and cl, dl
        mov r13, rbx
        cmp cl, 1
        mov cl, byte[rbp - 56]
        jne manual_LBB39_678
manual_LBB39_677:
        cmp byte[rbx], 10
        lea rbx, [rbx + 1]
        jne manual_LBB39_677
        jmp manual_LBB39_710
manual_LBB39_678:
        test al, al
        je manual_LBB39_684
        cmp al, cl
        jne manual_LBB39_681
        cmp byte[r13 - 1], 92
        jne manual_LBB39_684
manual_LBB39_681:
        cmp al, 10
        jne manual_LBB39_683
        cmp byte[r13 - 1], 92
        jne manual_LBB39_684
manual_LBB39_683:
        mov al, byte[r13 + 1]
        inc r13
        jmp manual_LBB39_678
manual_LBB39_684:
        and dword[rbp - 84], 0
        cmp byte[r13], cl
        jne manual_LBB39_686
        mov dword[rbp - 84], 1
        mov byte[r13], 10
manual_LBB39_686:
        cmp byte[rbx], 92
        jne manual_LBB39_693
        cmp byte[rbx + 2], 10
        jne manual_LBB39_693
        movzx eax, byte[rbx + 1]
        mov ecx, eax
        and cl, -2
        cmp cl, 94
        jne manual_LBB39_693
        test r12, r12
        je manual_LBB39_702
        mov dword[r12 + 12], eax
        mov cl, byte[rbp - 56]
manual_LBB39_691:
        mov r12, qword[r12 + 48]
        test r12, r12
        je manual_LBB39_703
        cmp dword[r12 + 12], 83
        je manual_LBB39_691
        jmp manual_LBB39_704
manual_LBB39_693:
        mov qword[rbp - 48], r15
        and qword[rbp - 304], 0
        mov rdi, rbx
        push 1
        pop rsi
        lea r15, [rbp - 304]
        mov rdx, r15
        call scan_troff
        mov rbx, rax
        lea rdi, [itemreset]
        xor esi, esi
        mov rdx, r15
        call scan_troff
        mov rax, qword[rbp - 304]
        test r12, r12
        je manual_LBB39_697
        mov qword[r12], rax
        mov cl, byte[rbp - 56]
        mov r15, qword[rbp - 48]
manual_LBB39_695:
        mov r12, qword[r12 + 48]
        test r12, r12
        je manual_LBB39_701
        cmp dword[r12 + 12], 83
        je manual_LBB39_695
        jmp manual_LBB39_705
manual_LBB39_697:
        test rax, rax
        mov r15, qword[rbp - 48]
        je manual_LBB39_700
        mov rcx, qword[rax - 8]
        cmp rcx, 9
        ja manual_LBB39_700
        lea rsi, [pool]
        mov rdx, qword[rsi + 8*rcx]
        mov qword[rax - 16], rdx
        add rax, -16
        mov qword[rsi + 8*rcx], rax
manual_LBB39_700:
        xor r12d, r12d
        mov cl, byte[rbp - 56]
        jmp manual_LBB39_705
manual_LBB39_701:
        xor r12d, r12d
        jmp manual_LBB39_705
manual_LBB39_702:
        xor r12d, r12d
        mov cl, byte[rbp - 56]
        jmp manual_LBB39_704
manual_LBB39_703:
        xor r12d, r12d
manual_LBB39_704:
        add rbx, 3
manual_LBB39_705:
        cmp dword[rbp - 84], 0
        je manual_LBB39_707
        mov byte[r13], cl
manual_LBB39_707:
        cmp byte[rbx - 1], 10
manual_LBB39_708:
        mov r13d, 0
        jne manual_LBB39_639
        mov rdi, r15
        call next_row
        mov cl, byte[rbp - 56]
        mov r15, rax
        mov r12, qword[rax]
manual_LBB39_710:
        xor r13d, r13d
        jmp manual_LBB39_639
manual_LBB39_711:
        cmp byte[rbx], 10
        lea rbx, [rbx + 1]
        jne manual_LBB39_711
        mov qword[rbp - 96], r15
        mov r14, qword[r15 + 8]
        and qword[r15 + 8], 0
        mov rdi, rbx
        lea rsi, [rbp - 96]
        lea rdx, [rbp - 84]
        call scan_format
        mov rbx, rax
        mov r15, qword[rbp - 96]
        mov qword[r15 + 8], r14
        mov qword[r14 + 16], r15
        mov rdi, r15
        call next_row
        mov r12, qword[r15]
        xor r13d, r13d
        lea r14, [rbp - 104]
        jmp manual_LBB39_638
manual_LBB39_713:
        cmp byte[rbx], 10
        lea rbx, [rbx + 1]
        jne manual_LBB39_713
        mov rax, qword[r15 + 8]
        test rax, rax
        je manual_LBB39_716
        and qword[rax + 16], 0
manual_LBB39_716:
        and qword[r15 + 8], 0
        mov rdi, r15
        call clear_table
        push 1
        pop rax
        mov r13d, eax
        jmp manual_LBB39_638
manual_LBB39_717:
        mov r14, qword[r15 + 8]
        push 24
        pop rdi
        call xmalloc
        test r14, r14
        je manual_LBB39_719
        mov rcx, qword[r15 + 8]
        mov qword[rcx + 16], rax
        mov qword[rax + 16], r15
        mov rax, qword[rcx + 16]
        mov qword[rax + 8], rcx
        mov qword[r15 + 8], rax
        jmp manual_LBB39_720
manual_LBB39_719:
        mov qword[rbp - 104], rax
        mov qword[r15 + 8], rax
        and qword[rax + 8], 0
        mov rax, qword[r15 + 8]
        mov qword[rax + 16], r15
manual_LBB39_720:
        lea r14, [rbp - 104]
        push 56
        pop rdi
        call xmalloc
        mov rcx, qword[r15 + 8]
        mov qword[rcx], rax
        mov rcx, qword[emptyfield+48]
        mov qword[rax + 48], rcx
        movups xmm0, dqword[emptyfield+32]
        movups dqword[rax + 32], xmm0
        movups xmm0, dqword[emptyfield+16]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[emptyfield]
        movups dqword[rax], xmm0
        movsx ecx, byte[rbx]
        mov dword[rax + 12], ecx
        mov ecx, dword[rbp - 116]
        mov dword[rax + 20], ecx
        mov r12, qword[r15]
        add rbx, 2
        xor r13d, r13d
        jmp manual_LBB39_638
manual_LBB39_721:
        cmp byte[rbp - 80], 0
        jne manual_LBB39_723
        lea rdi, [manual_L_str_461]
        call out_html
manual_LBB39_723:
        cmp dword[rbp - 68], 2
        jne manual_LBB39_725
        lea rdi, [manual_L_str_462]
        call out_html
manual_LBB39_725:
        lea rdi, [manual_L_str_463]
        call out_html
        cmp dword[rbp - 68], 0
        setne al
        or al, byte[rbp - 112]
        test al, 1
        je manual_LBB39_730
        lea rdi, [manual_L_str_464]
        call out_html
        cmp byte[rbp - 112], 0
        jne manual_LBB39_728
        lea rdi, [manual_L_str_465]
        call out_html
manual_LBB39_728:
        cmp byte[rbp - 128], 0
        jne manual_LBB39_730
        lea rdi, [manual_L_str_466]
        call out_html
manual_LBB39_730:
        lea rdi, [manual_L_str_467]
        call out_html
        mov eax, dword[rbp - 116]
        mov dword[rbp - 48], eax
        lea r12, [manual_L_str_480]
manual_LBB39_731:
        mov r14, qword[r14]
        test r14, r14
        je manual_LBB39_772
        lea rdi, [manual_L_str_468]
        call out_html
        xor r13d, r13d
        mov qword[rbp - 56], r14
manual_LBB39_733:
        mov r14, qword[r14]
        test r14, r14
        je manual_LBB39_771
        mov eax, dword[r14 + 12]
        cmp eax, 83
        je manual_LBB39_770
        cmp eax, 94
        je manual_LBB39_770
        lea rdi, [manual_L_str_469]
        call out_html
        mov eax, dword[r14 + 12]
        cmp eax, 67
        je manual_LBB39_740
        lea rdi, [manual_L_str_470]
        cmp eax, 82
        je manual_LBB39_741
        cmp eax, 78
        jne manual_LBB39_742
        add dword[r14 + 40], 4
        lea rdi, [manual_L_str_470]
        jmp manual_LBB39_741
manual_LBB39_740:
        lea rdi, [manual_L_str_471]
manual_LBB39_741:
        call out_html
manual_LBB39_742:
        cmp dword[r14 + 16], 0
        jne manual_LBB39_745
        cmp dword[r14 + 24], 2
        jl manual_LBB39_745
        lea rdi, [manual_L_str_472]
        call out_html
manual_LBB39_745:
        cmp dword[r14 + 20], 2
        jl manual_LBB39_747
        lea rdi, [manual_L_str_473]
        call out_html
        mov edx, dword[r14 + 20]
        lea r15, [rbp - 96]
        mov rdi, r15
        lea rsi, [manual_L_str_474]
        xor eax, eax
        call sprintf
        mov rdi, r15
        call out_html
manual_LBB39_747:
        cmp dword[r14 + 24], 2
        jl manual_LBB39_749
        lea rdi, [manual_L_str_475]
        call out_html
        mov edx, dword[r14 + 24]
        lea r15, [rbp - 96]
        mov rdi, r15
        lea rsi, [manual_L_str_476]
        xor eax, eax
        call sprintf
        mov rdi, r15
        call out_html
manual_LBB39_749:
        add r13d, dword[r14 + 20]
        lea rdi, [manual_L_str_477]
        call out_html
        mov edi, dword[r14 + 8]
        test edi, edi
        je manual_LBB39_751
        call change_to_size
        mov rdi, rax
        call out_html
manual_LBB39_751:
        mov edi, dword[r14 + 28]
        test edi, edi
        je manual_LBB39_753
        call change_to_font
        mov rdi, rax
        call out_html
manual_LBB39_753:
        mov eax, dword[r14 + 12]
        lea rdi, [manual_L_str_478]
        cmp eax, 61
        je manual_LBB39_757
        cmp eax, 95
        jne manual_LBB39_756
        lea rdi, [manual_L_str_479]
        jmp manual_LBB39_757
manual_LBB39_756:
        mov rdi, qword[r14]
        test rdi, rdi
        je manual_LBB39_758
manual_LBB39_757:
        call out_html
manual_LBB39_758:
        mov eax, dword[r14 + 40]
        test eax, eax
        je manual_LBB39_762
        xor r15d, r15d
manual_LBB39_760:
        cmp r15d, eax
        jge manual_LBB39_762
        mov rdi, r12
        call out_html
        inc r15d
        mov eax, dword[r14 + 40]
        jmp manual_LBB39_760
manual_LBB39_762:
        cmp dword[r14 + 28], 0
        je manual_LBB39_764
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
manual_LBB39_764:
        cmp dword[r14 + 8], 0
        je manual_LBB39_766
        xor edi, edi
        call change_to_size
        mov rdi, rax
        call out_html
manual_LBB39_766:
        cmp r13d, dword[rbp - 48]
        jl manual_LBB39_769
        mov eax, dword[r14 + 12]
        cmp eax, 65
        setl cl
        cmp eax, 95
        sete al
        or al, cl
        jne manual_LBB39_769
        lea rdi, [manual_L_str_481]
        call out_html
manual_LBB39_769:
        lea rdi, [manual_L_str_482]
        call out_html
manual_LBB39_770:
        add r14, 48
        jmp manual_LBB39_733
manual_LBB39_771:
        lea rdi, [manual_L_str_483]
        call out_html
        mov r14, qword[rbp - 56]
        add r14, 16
        jmp manual_LBB39_731
manual_LBB39_772:
        cmp dword[rbp - 68], 0
        sete al
        or al, byte[rbp - 112]
        test al, 1
        jne manual_LBB39_774
        lea rdi, [manual_L_str_484]
        call out_html
manual_LBB39_774:
        lea rdi, [manual_L_str_485]
        call out_html
        cmp dword[rbp - 68], 2
        jne manual_LBB39_776
        lea rdi, [manual_L_str_486]
        call out_html
manual_LBB39_776:
        lea rax, [manual_L_str_488]
        lea rdi, [manual_L_str_487]
        cmp byte[rbp - 80], 0
        cmovne rdi, rax
        call out_html
        mov eax, dword[rbp - 140]
        test eax, eax
        jne manual_LBB39_778
        lea rdi, [manual_L_str_489]
        call out_html
        mov eax, dword[rbp - 140]
manual_LBB39_778:
        mov dword[fillout], eax
        mov edi, dword[rbp - 144]
        call change_to_size
        mov rdi, rax
        call out_html
        mov rdi, qword[rbp - 312]
        call change_to_font
        jmp manual_LBB39_295
manual_LBB39_779:
        cmp eax, 1
        jne manual_LBB39_844
        lea rdi, [manual_L_str_401]
        call out_html
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        cdqe
        lea r15, [switchfont]
        mov rdi, qword[r15 + 8*rax]
        call out_html
        cmp byte[rbx], 10
        jne manual_LBB39_846
        movsxd rax, r13d
        lea rdi, [r14 + rax]
        dec rdi
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
        jmp manual_LBB39_847
manual_LBB39_782:
        mov rbx, qword[rbp - 48]
manual_LBB39_783:
        test al, 2
        je manual_LBB39_785
        lea rdi, [manual_L_str_415]
        call out_html
manual_LBB39_785:
        and dword[curpos], 0
        mov dword[fillout], 1
        jmp manual_LBB39_815
manual_LBB39_786:
        mov rax, qword[rdx + 8]
        test rax, rax
        je manual_LBB39_789
        mov rcx, qword[rax - 8]
        cmp rcx, 9
        ja manual_LBB39_789
        lea rsi, [pool]
        mov rdi, qword[rsi + 8*rcx]
        mov qword[rax - 16], rdi
        add rax, -16
        mov qword[rsi + 8*rcx], rax
manual_LBB39_789:
        and dword[rdx + 4], 0
        and qword[rdx + 8], 0
manual_LBB39_790:
        add rdx, 8
        mov rdi, r14
        xor esi, esi
        call scan_troff
        mov byte[rbx], 46
        inc rbx
        mov al, 46
manual_LBB39_791:
        test al, al
        je manual_LBB39_794
        cmp al, 10
        je manual_LBB39_388
        mov al, byte[rbx]
        inc rbx
        jmp manual_LBB39_791
manual_LBB39_794:
        dec rbx
        jmp manual_LBB39_388
manual_LBB39_795:
        mov r13d, r14d
        lea r14, [rbp - 304]
        and qword[r14], 0
        push 1
        pop rsi
        mov rdi, r15
        mov rdx, r14
        call scan_troff
        mov rbx, rax
        mov rdi, qword[r12 + 8]
        call free
        mov eax, dword[curpos]
        mov dword[r12 + 4], eax
        mov rax, qword[r14]
        mov r14d, r13d
        mov qword[r12 + 8], rax
manual_LBB39_796:
        mov byte[single_escape], 0
        mov dword[curpos], r14d
        jmp manual_LBB39_388
manual_LBB39_797:
        xor esi, esi
        xor edx, edx
        call scan_troff
manual_LBB39_798:
        inc rbx
        mov dword[newline_for_fun], r12d
        mov qword[argument], r14
        xor eax, eax
        lea rcx, [pool]
manual_LBB39_799:
        cmp r13, rax
        je manual_LBB39_804
        mov rdx, qword[rbp + 8*rax - 304]
        test rdx, rdx
        je manual_LBB39_803
        mov rsi, qword[rdx - 8]
        cmp rsi, 9
        ja manual_LBB39_803
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rdx - 16], rdi
        add rdx, -16
        mov qword[rcx + 8*rsi], rdx
manual_LBB39_803:
        inc rax
        jmp manual_LBB39_799
manual_LBB39_804:
        mov rax, qword[rbp - 48]
        mov byte[rax], 10
        jmp manual_LBB39_388
manual_LBB39_805:
        push 10
        pop rsi
        mov rdi, rbx
        call strchr
        mov r14, rax
        test rax, rax
        je manual_LBB39_825
        mov r15b, byte[r14]
        mov byte[r14], 0
        jmp manual_LBB39_826
manual_LBB39_807:
        lea rdi, [rbp - 304]
        mov word[rdi + 2], 32
        call out_html
        mov rdi, rbx
        call trans_char
        xor eax, eax
        cmp byte[rbx], 10
        sete al
        add rax, r12
        lea rbx, [r14 + rax]
        add rbx, -2
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        lea rcx, [switchfont]
        mov rdi, qword[rcx + 8*rax]
        call out_html
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff
        mov rbx, rax
        jmp manual_LBB39_228
manual_LBB39_808:
        push 1
manual_LBB39_809:
        pop rax
        mov dword[rbp - 64], eax
        movsxd rax, r13d
        lea rbx, [r14 + rax]
        dec rbx
manual_LBB39_811:
        lea r14, [rbp - 60]
        mov rdi, rbx
        mov rsi, r14
        call scan_expression
        mov rbx, rax
        mov eax, dword[rbp - 64]
        mov ecx, dword[r14]
        cmp eax, 1
        mov edx, eax
        adc edx, 0
        lea edi, [rcx - 10]
        cmp ecx, 6
        cmovl edi, ecx
        test eax, eax
        cmovne edi, ecx
        imul edi, edx
manual_LBB39_812:
        call change_to_size
manual_LBB39_813:
        mov rdi, rax
manual_LBB39_814:
        call out_html
manual_LBB39_815:
        mov rdi, rbx
        jmp manual_LBB39_13
manual_LBB39_816:
        movsxd rax, r13d
        mov rdi, qword[r12 + 8*rax]
        test rdi, rdi
        cmove rdi, r14
        jmp manual_LBB39_818
manual_LBB39_817:
        lea rdi, [manual_L_str_498]
manual_LBB39_818:
        call out_html
manual_LBB39_819:
        lea rdi, [manual_L_str_388]
        call out_html
        mov rdi, r14
        call out_html
        cmp r15d, 2
        jne manual_LBB39_821
        lea rdi, [manual_L_str_390]
        call out_html
        jmp manual_LBB39_822
manual_LBB39_821:
        lea rdi, [manual_L_str_389]
        call out_html
        mov rdi, qword[rbp - 288]
        push 1
        pop rsi
        xor edx, edx
        call scan_troff
manual_LBB39_822:
        lea rdi, [manual_L_str_391]
        call out_html
        xor esi, esi
        call man_page_html
        mov byte[rbx], 10
        lea rdi, [manual_L_str_392]
        call out_html
        cmp byte[scan_request.mandoc_command], 1
        jne manual_LBB39_824
        lea rdi, [manual_L_str_393]
        call out_html
manual_LBB39_824:
        inc rbx
        jmp manual_LBB39_387
manual_LBB39_825:
        xor r15d, r15d
manual_LBB39_826:
        mov rax, qword[scan_request.mandoc_name]
        test rax, rax
        je manual_LBB39_829
        mov rcx, qword[rax - 8]
        cmp rcx, 9
        ja manual_LBB39_829
        lea rdx, [pool]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax - 16], rsi
        add rax, -16
        mov qword[rdx + 8*rcx], rax
manual_LBB39_829:
        mov rdi, rbx
        call xstrdup
        mov qword[scan_request.mandoc_name], rax
        test r14, r14
        je manual_LBB39_831
        mov byte[r14], r15b
manual_LBB39_831:
        inc dword[scan_request.count]
manual_LBB39_832:
        mov eax, dword[current_font]
        lea eax, [4*rax + 2]
        mov dword[current_font], 2
        cdqe
        lea r14, [switchfont]
        mov rdi, qword[r14 + 8*rax]
        call out_html
manual_LBB39_833:
        movzx eax, byte[rbx]
        cmp eax, 9
        je manual_LBB39_835
        cmp eax, 32
        jne manual_LBB39_836
manual_LBB39_835:
        inc rbx
        jmp manual_LBB39_833
manual_LBB39_836:
        cmp eax, 10
        jne manual_LBB39_839
        mov rdi, qword[scan_request.mandoc_name]
        test rdi, rdi
        je manual_LBB39_840
manual_LBB39_838:
        call out_html
        jmp manual_LBB39_840
manual_LBB39_839:
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
manual_LBB39_840:
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
manual_LBB39_841:
        mov rdi, qword[r14 + 8*rax]
        call out_html
manual_LBB39_842:
        lea rdi, [NEWLINE]
manual_LBB39_843:
        call out_html
manual_LBB39_844:
        cmp dword[fillout], 0
        jne manual_LBB39_153
        xor r14d, r14d
        jmp manual_LBB39_390
manual_LBB39_846:
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
manual_LBB39_847:
        mov rbx, rax
        mov eax, dword[current_font]
        and dword[current_font], 0
        shl eax, 2
        cdqe
        mov rdi, qword[r15 + 8*rax]
        call out_html
        lea rdi, [NEWLINE]
        call out_html
        cmp byte[scan_request.inXo], 1
        jne manual_LBB39_849
        mov dword[still_dd], 1
        jmp manual_LBB39_844
manual_LBB39_849:
        lea rdi, [manual_L_str_402]
        jmp manual_LBB39_843
manual_LBB39_850:
        mov byte[rax], 10
manual_LBB39_851:
        lea rdi, [manual_L_str_427]
        call out_html
        push 1
        pop rsi
        mov rdi, rbx
        xor edx, edx
        call scan_troff_mandoc
        mov rbx, rax
        lea rdi, [manual_L_str_428]
        call out_html
        jmp manual_LBB39_228
manual_LBB39_852:
        lea rdi, [manual_L_str_435]
        call fail
manual_LBB39_853:
        lea rdi, [manual_L_str_434]
        call fail
manual_LBB39_854:
        lea rdi, [manual_L_str_438]
        call fail
manual_LBB39_855:
        lea rdi, [manual_L_str_439]
        call fail
skip_till_newline:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
manual_LBB40_1:
        mov dl, byte[rax]
        test dl, dl
        je manual_LBB40_9
        cmp dl, 10
        setne sil
        test ecx, ecx
        setg dil
        or dil, sil
        cmp dil, 1
        jne manual_LBB40_9
        cmp dl, 92
        jne manual_LBB40_8
        movzx edx, byte[rax + 1]
        inc rax
        cmp edx, 123
        je manual_LBB40_7
        cmp edx, 125
        jne manual_LBB40_8
        dec ecx
        jmp manual_LBB40_8
manual_LBB40_7:
        inc ecx
manual_LBB40_8:
        inc rax
        jmp manual_LBB40_1
manual_LBB40_9:
        test ecx, ecx
        sets sil
        mov edx, dword[newline_for_fun]
        test edx, edx
        setne dil
        and dil, sil
        cmp dil, 1
        jne manual_LBB40_11
        add edx, ecx
        xor ecx, ecx
        test edx, edx
        cmovg ecx, edx
        mov dword[newline_for_fun], ecx
manual_LBB40_11:
        inc rax
        pop rbp
        ret
trans_char:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
manual_LBB41_1:
        mov dl, byte[rdi]
        test dl, dl
        je manual_LBB41_9
        cmp dl, 10
        sete sil
        test ecx, ecx
        sete r8b
        test r8b, sil
        jne manual_LBB41_9
        test ecx, ecx
        je manual_LBB41_4
manual_LBB41_7:
        xor ecx, ecx
manual_LBB41_8:
        inc rdi
        jmp manual_LBB41_1
manual_LBB41_4:
        mov ecx, eax
        cmp dl, byte[escapesym]
        je manual_LBB41_8
        cmp dl, 34
        jne manual_LBB41_7
        mov byte[rdi], 7
        jmp manual_LBB41_7
manual_LBB41_9:
        pop rbp
        ret
fill_words:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        and dword[rdx], 0
        mov qword[rsi], rdi
        xor r9d, r9d
        push 1
        pop rdi
        xor r8d, r8d
manual_LBB42_1:
        mov r10b, byte[rax]
        test r10b, r10b
        je manual_LBB42_27
        test r9d, r9d
        jne manual_LBB42_4
        cmp r10b, 10
        je manual_LBB42_27
manual_LBB42_4:
        test r9d, r9d
        jne manual_LBB42_18
        cmp r10b, 34
        jne manual_LBB42_7
        mov byte[rax], 7
        xor r10d, r10d
        test r8d, r8d
        sete r10b
        xor r9d, r9d
        mov r8d, r10d
        jmp manual_LBB42_26
manual_LBB42_7:
        cmp r10b, byte[escapesym]
        jne manual_LBB42_9
        mov r9d, edi
        jmp manual_LBB42_26
manual_LBB42_18:
        xor r9d, r9d
        cmp r10b, 34
        jne manual_LBB42_26
        mov byte[rax - 1], cl
        movsxd r10, dword[rdx]
        cmp r10, 18
        jg manual_LBB42_22
        lea r11, [rax - 1]
        cmp qword[rsi + 8*r10], r11
        je manual_LBB42_22
        inc r10d
        mov dword[rdx], r10d
        jmp manual_LBB42_22
manual_LBB42_24:
        inc rax
manual_LBB42_22:
        movzx r11d, byte[rax]
        test r11d, r11d
        je manual_LBB42_25
        cmp r11d, 10
        jne manual_LBB42_24
manual_LBB42_25:
        movsxd r10, r10d
        mov qword[rsi + 8*r10], rax
        dec rax
        jmp manual_LBB42_26
manual_LBB42_9:
        cmp r10b, 32
        jne manual_LBB42_10
        test r8d, r8d
        je manual_LBB42_14
        xor r9d, r9d
        mov r8d, edi
        jmp manual_LBB42_26
manual_LBB42_10:
        cmp r10b, 9
        setne r9b
        test r8d, r8d
        setne r10b
        or r10b, r9b
        je manual_LBB42_14
        xor r9d, r9d
        jmp manual_LBB42_26
manual_LBB42_14:
        mov byte[rax], cl
        movsxd r8, dword[rdx]
        cmp r8, 18
        jg manual_LBB42_17
        cmp qword[rsi + 8*r8], rax
        je manual_LBB42_17
        inc r8d
        mov dword[rdx], r8d
        movsxd r8, r8d
manual_LBB42_17:
        lea r9, [rax + 1]
        mov qword[rsi + 8*r8], r9
        xor r9d, r9d
        xor r8d, r8d
manual_LBB42_26:
        inc rax
        jmp manual_LBB42_1
manual_LBB42_27:
        movsxd rcx, dword[rdx]
        cmp rax, qword[rsi + 8*rcx]
        je manual_LBB42_29
        inc ecx
        mov dword[rdx], ecx
manual_LBB42_29:
        pop rbp
        ret
dl_begin:
        mov eax, dword[itemdepth]
        cmp rax, 29
        ja manual_LBB43_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [dl_set]
        cmp dword[rbx + 4*rax], 0
        jne manual_LBB43_3
        lea rdi, [manual_L_str_447]
        call out_html
        movsxd rax, dword[itemdepth]
        mov dword[rbx + 4*rax], 1
manual_LBB43_3:
        add rsp, 8
        pop rbx
        pop rbp
manual_LBB43_4:
        lea rdi, [manual_L_str_445]
        jmp out_html
dl_end:
        mov eax, dword[itemdepth]
        cmp rax, 29
        ja manual_LBB44_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [dl_set]
        cmp dword[rbx + 4*rax], 1
        jne manual_LBB44_3
        lea rdi, [manual_L_str_451]
        call out_html
        movsxd rax, dword[itemdepth]
        and dword[rbx + 4*rax], 0
manual_LBB44_3:
        add rsp, 8
        pop rbx
        pop rbp
manual_LBB44_4:
        ret
dl_endlevel:
        cmp dword[itemdepth], 0
        je manual_LBB45_2
        push rbp
        mov rbp, rsp
        call dl_end
        lea rdi, [manual_L_str_455]
        call out_html
        dec dword[itemdepth]
        pop rbp
manual_LBB45_2:
        ret
dl_down:
        push rbp
        mov rbp, rsp
manual_LBB46_1:
        cmp dword[itemdepth], 0
        je manual_LBB46_3
        call dl_endlevel
        jmp manual_LBB46_1
manual_LBB46_3:
        pop rbp
        jmp dl_end
scan_troff_mandoc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14b, byte[mandoc_line]
        mov byte[mandoc_line], 1
        xor r15d, r15d
manual_LBB47_1:
        movzx eax, byte[rbx + r15]
        test eax, eax
        je manual_LBB47_4
        cmp eax, 10
        je manual_LBB47_4
        inc r15
        jmp manual_LBB47_1
manual_LBB47_4:
        cmp r15, 3
        jb manual_LBB47_10
        movsx eax, byte[rbx + r15 - 1]
        lea ecx, [rax - 33]
        cmp ecx, 93
        ja manual_LBB47_10
        mov ecx, eax
        and ecx, 95
        add ecx, -65
        cmp ecx, 26
        setb cl
        add eax, -48
        cmp eax, 10
        setb al
        or al, cl
        je manual_LBB47_7
manual_LBB47_10:
        mov rdi, rbx
        call scan_troff
manual_LBB47_11:
        and r14b, 1
        mov byte[mandoc_line], r14b
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB47_7:
        mov al, byte[rbx + r15 - 2]
        movsx edi, al
        cmp dil, 32
        setne al
        mov ecx, edi
        add ecx, -14
        cmp ecx, -5
        setb cl
        cmp dil, 10
        je manual_LBB47_10
        and al, cl
        jne manual_LBB47_10
        mov byte[rbx + r15 - 2], 10
        mov rdi, rbx
        call scan_troff
        mov cl, byte[rbx + r15 - 1]
        mov byte[rbx + r15 - 2], cl
        mov byte[rbx + r15 - 1], 32
        jmp manual_LBB47_11
read_page:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14d, esi
        mov r15, rdi
        xor ebx, ebx
        push 8
        pop rdi
        lea rdx, [rbp - 192]
        mov rsi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB48_21
        xor ebx, ebx
        test byte[rbp - 184], 16
        jne manual_LBB48_21
        cmp qword[rbp - 192], 8388608
        ja manual_LBB48_21
        xor ebx, ebx
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[input_file], eax
        test eax, eax
        js manual_LBB48_21
        mov dword[rbp - 44], r14d
        mov r13, qword[rbp - 192]
        lea rdi, [r13 + 16]
        call xmalloc
        mov rbx, rax
        mov byte[rax], 10
        mov qword[rbp - 56], rax
        lea r14, [rax + 1]
        xor r15d, r15d
        push 5
        pop r12
manual_LBB48_5:
        mov rcx, r13
        sub rcx, r15
        jbe manual_LBB48_9
        lea rdx, [r14 + r15]
        movsxd rsi, dword[input_file]
        mov rdi, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        js manual_LBB48_22
        add r15, rax
        test rax, rax
        jne manual_LBB48_5
        lea rdi, [manual_L_str_441]
        call fail
manual_LBB48_9:
        lea rdi, [input_file]
        call fclose
        push 1
        pop rax
        mov rcx, rax
manual_LBB48_10:
        cmp rcx, r13
        ja manual_LBB48_11
        movzx edx, byte[rbx + rcx]
        cmp edx, 13
        je manual_LBB48_20
        test edx, edx
        je manual_LBB48_23
        mov byte[rbx + rax], dl
        inc rax
manual_LBB48_20:
        inc rcx
        jmp manual_LBB48_10
manual_LBB48_11:
        cmp dword[rbp - 44], 0
        je manual_LBB48_13
        cmp byte[rbx + rax - 1], 10
        je manual_LBB48_14
manual_LBB48_13:
        mov byte[rbx + rax], 10
        inc rax
manual_LBB48_14:
        mov rcx, qword[rbp - 56]
        add rcx, rax
        push -14
        pop rax
manual_LBB48_15:
        test rax, rax
        je manual_LBB48_21
        mov byte[rcx + rax + 14], 0
        inc rax
        jmp manual_LBB48_15
manual_LBB48_21:
        mov rax, rbx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
manual_LBB48_22:
        lea rdi, [manual_L_str_444]
        call fail
manual_LBB48_23:
        lea rdi, [manual_L_str_442]
        call fail
manidx_need:
        add edi, dword[mip]
        cmp edi, dword[manidxlen]
        jl manual_LBB49_2
        push rbp
        mov rbp, rsp
        add edi, 10000
        mov dword[manidxlen], edi
        mov rax, qword[manidx]
        movsxd rsi, edi
        mov rdi, rax
        call xrealloc
        mov qword[manidx], rax
        pop rbp
manual_LBB49_2:
        ret
scan_format:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rdx
        mov r12, rdi
        mov qword[rbp - 64], rsi
        mov rdi, qword[rsi]
        test rdi, rdi
        je manual_LBB50_2
        call clear_table
manual_LBB50_2:
        push 24
        pop rdi
        call xmalloc
        mov r15, rax
        xorps xmm0, xmm0
        movups dqword[rax + 8], xmm0
        push 56
        pop rdi
        call xmalloc
        mov r14, rax
        mov qword[r15], rax
        movups xmm0, dqword[emptyfield]
        movups dqword[rax], xmm0
        movups xmm0, dqword[emptyfield+16]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[emptyfield+32]
        movups dqword[rax + 32], xmm0
        mov rax, qword[emptyfield+48]
        mov qword[r14 + 48], rax
        mov rbx, 287948901175001088
        mov qword[rbp - 48], r15
manual_LBB50_3:
        movzx ecx, byte[r12]
        cmp rcx, 57
        jbe manual_LBB50_32
manual_LBB50_4:
        lea eax, [rcx - 82]
        cmp eax, 2
        jb manual_LBB50_37
        lea eax, [rcx - 86]
        cmp eax, 2
        jb manual_LBB50_49
        lea eax, [rcx - 94]
        cmp eax, 2
        jb manual_LBB50_37
        lea eax, [rcx - 114]
        cmp eax, 2
        jb manual_LBB50_37
        lea eax, [rcx - 118]
        cmp eax, 2
        jb manual_LBB50_49
        cmp ecx, 65
        je manual_LBB50_37
        cmp ecx, 66
        je manual_LBB50_40
        cmp ecx, 67
        je manual_LBB50_37
        cmp ecx, 69
        je manual_LBB50_55
        cmp ecx, 70
        je manual_LBB50_41
        cmp ecx, 73
        je manual_LBB50_40
        cmp ecx, 76
        je manual_LBB50_37
        cmp ecx, 78
        je manual_LBB50_37
        cmp ecx, 80
        je manual_LBB50_43
        cmp ecx, 84
        je manual_LBB50_42
        cmp ecx, 97
        je manual_LBB50_37
        cmp ecx, 98
        je manual_LBB50_40
        cmp ecx, 99
        je manual_LBB50_37
        cmp ecx, 101
        je manual_LBB50_55
        cmp ecx, 102
        je manual_LBB50_41
        cmp ecx, 105
        je manual_LBB50_40
        cmp ecx, 108
        je manual_LBB50_37
        cmp ecx, 110
        je manual_LBB50_37
        cmp ecx, 112
        je manual_LBB50_43
        cmp ecx, 116
        je manual_LBB50_42
        cmp ecx, 124
        jne manual_LBB50_55
        cmp dword[r14 + 12], 0
        je manual_LBB50_54
        inc dword[r14 + 32]
        jmp manual_LBB50_55
manual_LBB50_37:
        cmp dword[r14 + 12], 0
        je manual_LBB50_39
        push 56
        pop rdi
        call xmalloc
        mov qword[r14 + 48], rax
        mov rcx, qword[emptyfield+48]
        mov qword[rax + 48], rcx
        movups xmm0, dqword[emptyfield+32]
        movups dqword[rax + 32], xmm0
        movups xmm0, dqword[emptyfield+16]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[emptyfield]
        movups dqword[rax], xmm0
        mov cl, byte[r12]
        mov r14, rax
manual_LBB50_39:
        movsx eax, cl
        lea ecx, [rax - 97]
        lea edx, [rax - 32]
        cmp ecx, 26
        cmovae edx, eax
        mov dword[r14 + 12], edx
        jmp manual_LBB50_55
manual_LBB50_32:
        bt rbx, rcx
        jae manual_LBB50_33
        xor eax, eax
manual_LBB50_57:
        movsx ecx, cl
        lea edx, [rcx - 58]
        cmp edx, -10
        jb manual_LBB50_59
        imul eax, eax, 10
        add eax, ecx
        add eax, -48
        mov cl, byte[r12 + 1]
        inc r12
        jmp manual_LBB50_57
manual_LBB50_59:
        mov dword[r14 + 40], eax
        jmp manual_LBB50_3
manual_LBB50_40:
        lea eax, [rcx - 97]
        lea edx, [rcx - 32]
        cmp al, 26
        cmovae edx, ecx
        mov dword[r14 + 28], edx
        jmp manual_LBB50_55
manual_LBB50_49:
        mov cl, byte[r12 + 1]
        cmp cl, 40
        jne manual_LBB50_50
        add r12, 2
        lea rsi, [r14 + 44]
        mov rdi, r12
        call scan_expression
        mov r12, rax
        jmp manual_LBB50_3
manual_LBB50_33:
        mov rax, 17592186045440
        bt rax, rcx
        jae manual_LBB50_34
        push 24
        pop rdi
        call xmalloc
        mov r13, rax
        mov qword[r15 + 16], rax
        mov qword[rax + 8], r15
        and qword[rax + 16], 0
        push 56
        pop rdi
        call xmalloc
        mov r14, rax
        mov qword[r13], rax
        movups xmm0, dqword[emptyfield]
        movups dqword[rax], xmm0
        movups xmm0, dqword[emptyfield+16]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[emptyfield+32]
        movups dqword[rax + 32], xmm0
        mov rax, qword[emptyfield+48]
        mov qword[r14 + 48], rax
        inc r12
        mov r15, r13
        jmp manual_LBB50_3
manual_LBB50_43:
        lea rdx, [r12 + 1]
        mov al, byte[r12 + 1]
        lea rcx, [r12 + 2]
        xor esi, esi
        cmp al, 43
        sete sil
        cmove rdx, rcx
        mov cl, byte[rsi + r12 + 1]
        xor r12d, r12d
        cmp cl, 45
        sete r12b
        add r12, rdx
        xor edx, edx
manual_LBB50_44:
        movsx esi, byte[r12]
        lea edi, [rsi - 58]
        cmp edi, -10
        jb manual_LBB50_46
        imul edx, edx, 10
        inc r12
        add edx, esi
        add edx, -48
        jmp manual_LBB50_44
manual_LBB50_46:
        xor esi, esi
        cmp al, 43
        sete sil
        cmp cl, 45
        push -1
        pop rax
        cmove esi, eax
        test esi, esi
        je manual_LBB50_48
        imul edx, esi
        mov dword[r14 + 8], edx
        jmp manual_LBB50_3
manual_LBB50_50:
        inc r12
        xor eax, eax
manual_LBB50_51:
        movsx ecx, cl
        lea edx, [rcx - 58]
        cmp edx, -10
        jb manual_LBB50_53
        imul eax, eax, 10
        add eax, ecx
        add eax, -48
        mov cl, byte[r12 + 1]
        inc r12
        jmp manual_LBB50_51
manual_LBB50_53:
        mov dword[r14 + 44], eax
        jmp manual_LBB50_3
manual_LBB50_42:
        mov dword[r14 + 16], 116
manual_LBB50_55:
        inc r12
        jmp manual_LBB50_3
manual_LBB50_41:
        movsx eax, byte[r12 + 1]
        lea ecx, [rax - 97]
        lea edx, [rax - 32]
        cmp ecx, 26
        cmovae edx, eax
        mov dword[r14 + 28], edx
        lea rax, [r12 + 2]
        mov cl, byte[r12 + 2]
        movsx ecx, cl
        lea edx, [rcx - 14]
        add r12, 3
        cmp edx, -5
        cmovae r12, rax
        cmp cl, 32
        cmove r12, rax
        jmp manual_LBB50_3
manual_LBB50_48:
        mov dword[r14 + 8], -10
        jmp manual_LBB50_3
manual_LBB50_34:
        mov rax, 70368744177665
        bt rax, rcx
        jb manual_LBB50_35
        jmp manual_LBB50_4
manual_LBB50_54:
        inc dword[r14 + 36]
        jmp manual_LBB50_55
manual_LBB50_35:
        cmp cl, 46
        jne manual_LBB50_36
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 48]
manual_LBB50_62:
        lea rax, [r12 + 1]
        cmp byte[r12], 10
        mov r12, rax
        jne manual_LBB50_62
        jmp manual_LBB50_63
manual_LBB50_36:
        mov rax, r12
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 48]
manual_LBB50_63:
        and dword[r8], 0
        xor edx, edx
        mov rcx, r9
manual_LBB50_64:
        test rcx, rcx
        je manual_LBB50_71
        xor esi, esi
        mov rdi, r9
manual_LBB50_66:
        mov rdi, qword[rdi]
        test rdi, rdi
        je manual_LBB50_68
        inc esi
        add rdi, 48
        jmp manual_LBB50_66
manual_LBB50_68:
        cmp esi, edx
        jle manual_LBB50_70
        mov dword[r8], esi
        mov edx, esi
manual_LBB50_70:
        mov rcx, qword[rcx + 16]
        jmp manual_LBB50_64
manual_LBB50_71:
        mov rcx, qword[rbp - 64]
        mov qword[rcx], r9
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        mov rax, qword[rdi + 16]
        xor r13d, r13d
manual_LBB51_1:
        test rax, rax
        je manual_LBB51_4
        mov rbx, rax
        cmp qword[rax + 16], 0
        jne manual_LBB51_12
        test r13b, 1
        cmove r12, rbx
        mov r13b, 1
        xor eax, eax
        mov r14, rbx
        jmp manual_LBB51_1
manual_LBB51_4:
        push 24
        pop rdi
        call xmalloc
        mov rbx, rax
        mov qword[r14 + 16], rax
        mov qword[rax + 8], r14
        mov r15, qword[r14]
        and qword[rax + 16], 0
        test r15, r15
        je manual_LBB51_5
        push 56
        pop rdi
        call xmalloc
        mov r14, rax
        jmp manual_LBB51_7
manual_LBB51_5:
        xor r14d, r14d
manual_LBB51_7:
        mov qword[rbx], r14
manual_LBB51_8:
        cmp r15, r14
        je manual_LBB51_12
        movups xmm0, dqword[r15]
        movups xmm1, dqword[r15 + 16]
        movups xmm2, dqword[r15 + 32]
        movups dqword[r14], xmm0
        mov rax, qword[r15 + 48]
        mov qword[r14 + 48], rax
        and qword[r14], 0
        movups dqword[r14 + 32], xmm2
        movups dqword[r14 + 16], xmm1
        mov r15, qword[r15 + 48]
        test r15, r15
        je manual_LBB51_10
        push 56
        pop rdi
        call xmalloc
        mov qword[r14 + 48], rax
        mov r14, rax
        jmp manual_LBB51_8
manual_LBB51_10:
        mov r14, qword[r14 + 48]
        jmp manual_LBB51_8
manual_LBB51_12:
        test r13b, 1
        cmovne rbx, r12
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clear_table:
        push rbp
        mov rbp, rsp
manual_LBB52_1:
        mov rdx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        jne manual_LBB52_1
        lea rax, [pool]
manual_LBB52_3:
        test rdx, rdx
        je manual_LBB52_13
        mov rcx, rdx
        mov rsi, qword[rdx]
manual_LBB52_5:
        test rsi, rsi
        je manual_LBB52_11
        mov rdx, rsi
        mov rdi, qword[rsi]
        mov rsi, qword[rsi + 48]
        test rdi, rdi
        je manual_LBB52_9
        mov r8, qword[rdi - 8]
        cmp r8, 9
        ja manual_LBB52_9
        mov r9, qword[rax + 8*r8]
        mov qword[rdi - 16], r9
        add rdi, -16
        mov qword[rax + 8*r8], rdi
manual_LBB52_9:
        mov rdi, qword[rdx - 8]
        cmp rdi, 9
        ja manual_LBB52_5
        mov r8, qword[rax + 8*rdi]
        mov qword[rdx - 16], r8
        add rdx, -16
        mov qword[rax + 8*rdi], rdx
        jmp manual_LBB52_5
manual_LBB52_11:
        mov rsi, qword[rcx - 8]
        mov rdx, qword[rcx + 16]
        cmp rsi, 9
        ja manual_LBB52_3
        mov rdi, qword[rax + 8*rsi]
        mov qword[rcx - 16], rdi
        add rcx, -16
        mov qword[rax + 8*rsi], rcx
        jmp manual_LBB52_3
manual_LBB52_13:
        pop rbp
        ret
manual_L_str_197:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
        align 16
dl_open:
        dq manual_L_str_446
        dq manual_L_str_447
        dq manual_L_str_448
        dq manual_L_str_449
        align 16
dl_close:
        dq manual_L_str_450
        dq manual_L_str_451
        dq manual_L_str_452
        dq manual_L_str_453
        align 16
tableopt:
        dq manual_L_str_490
        dq manual_L_str_491
        dq manual_L_str_492
        dq manual_L_str_493
        dq manual_L_str_494
        dq manual_L_str_495
        dq manual_L_str_496
        dq manual_L_str_497
        dq 0
        align 16
tableoptl:
        dd 6
        dd 6
        dd 3
        dd 6
        dd 9
        dd 3
        dd 8
        dd 5
        dd 0
        align 8
emptyfield:
        dq 0
        dd 0
        dd 0
        dd 0
        dd 1
        dd 1
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dq 0
align 16
manual_initial:
        manual_L_str = manual_rw + ($ - manual_initial)
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,10,0
        manual_L_str_1 = manual_rw + ($ - manual_initial)
        db 71,83,66,71,0
        manual_L_str_2 = manual_rw + ($ - manual_initial)
        db 71,101,116,116,105,110,103,32,83,116,97,114,116,101,100,32,0
        manual_L_str_3 = manual_rw + ($ - manual_initial)
        db 83,85,66,71,0
        manual_L_str_4 = manual_rw + ($ - manual_initial)
        db 67,117,115,116,111,109,105,122,105,110,103,32,83,117,110,79,83,0
        manual_L_str_5 = manual_rw + ($ - manual_initial)
        db 83,72,66,71,0
        manual_L_str_6 = manual_rw + ($ - manual_initial)
        db 66,97,115,105,99,32,84,114,111,117,98,108,101,115,104,111,111,116,105,110,103,0
        manual_L_str_7 = manual_rw + ($ - manual_initial)
        db 83,86,66,71,0
        manual_L_str_8 = manual_rw + ($ - manual_initial)
        db 83,117,110,86,105,101,119,32,85,115,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_9 = manual_rw + ($ - manual_initial)
        db 77,77,66,71,0
        manual_L_str_10 = manual_rw + ($ - manual_initial)
        db 77,97,105,108,32,97,110,100,32,77,101,115,115,97,103,101,115,0
        manual_L_str_11 = manual_rw + ($ - manual_initial)
        db 68,77,66,71,0
        manual_L_str_12 = manual_rw + ($ - manual_initial)
        db 68,111,105,110,103,32,77,111,114,101,32,119,105,116,104,32,83,117,110,79,83,0
        manual_L_str_13 = manual_rw + ($ - manual_initial)
        db 85,78,66,71,0
        manual_L_str_14 = manual_rw + ($ - manual_initial)
        db 85,115,105,110,103,32,116,104,101,32,78,101,116,119,111,114,107,0
        manual_L_str_15 = manual_rw + ($ - manual_initial)
        db 71,68,66,71,0
        manual_L_str_16 = manual_rw + ($ - manual_initial)
        db 71,97,109,101,115,44,32,68,101,109,111,115,32,38,97,109,112,59,32,79,116,104,101,114,32,80,117,114,115,117,105,116,115,0
        manual_L_str_17 = manual_rw + ($ - manual_initial)
        db 67,72,65,78,71,69,0
        manual_L_str_18 = manual_rw + ($ - manual_initial)
        db 83,117,110,79,83,32,52,46,49,32,82,101,108,101,97,115,101,32,77,97,110,117,97,108,0
        manual_L_str_19 = manual_rw + ($ - manual_initial)
        db 73,78,83,84,65,76,76,0
        manual_L_str_20 = manual_rw + ($ - manual_initial)
        db 73,110,115,116,97,108,108,105,110,103,32,83,117,110,79,83,32,52,46,49,0
        manual_L_str_21 = manual_rw + ($ - manual_initial)
        db 65,68,77,73,78,0
        manual_L_str_22 = manual_rw + ($ - manual_initial)
        db 83,121,115,116,101,109,32,97,110,100,32,78,101,116,119,111,114,107,32,65,100,109,105,110,105,115,116,114,97,116,105,111,110,0
        manual_L_str_23 = manual_rw + ($ - manual_initial)
        db 83,69,67,85,82,0
        manual_L_str_24 = manual_rw + ($ - manual_initial)
        db 83,101,99,117,114,105,116,121,32,70,101,97,116,117,114,101,115,32,71,117,105,100,101,0
        manual_L_str_25 = manual_rw + ($ - manual_initial)
        db 80,82,79,77,0
        manual_L_str_26 = manual_rw + ($ - manual_initial)
        db 80,82,79,77,32,85,115,101,114,39,115,32,77,97,110,117,97,108,0
        manual_L_str_27 = manual_rw + ($ - manual_initial)
        db 68,73,65,71,0
        manual_L_str_28 = manual_rw + ($ - manual_initial)
        db 83,117,110,32,83,121,115,116,101,109,32,68,105,97,103,110,111,115,116,105,99,115,0
        manual_L_str_29 = manual_rw + ($ - manual_initial)
        db 83,85,78,68,73,65,71,0
        manual_L_str_30 = manual_rw + ($ - manual_initial)
        db 83,117,110,100,105,97,103,32,85,115,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_31 = manual_rw + ($ - manual_initial)
        db 77,65,78,80,65,71,69,83,0
        manual_L_str_32 = manual_rw + ($ - manual_initial)
        db 83,117,110,79,83,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_33 = manual_rw + ($ - manual_initial)
        db 82,69,70,77,65,78,0
        manual_L_str_34 = manual_rw + ($ - manual_initial)
        db 83,117,110,79,83,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_35 = manual_rw + ($ - manual_initial)
        db 83,83,73,0
        manual_L_str_36 = manual_rw + ($ - manual_initial)
        db 83,117,110,32,83,121,115,116,101,109,32,73,110,116,114,111,100,117,99,116,105,111,110,0
        manual_L_str_37 = manual_rw + ($ - manual_initial)
        db 83,83,79,0
        manual_L_str_38 = manual_rw + ($ - manual_initial)
        db 83,121,115,116,101,109,32,83,101,114,118,105,99,101,115,32,79,118,101,114,118,105,101,119,0
        manual_L_str_39 = manual_rw + ($ - manual_initial)
        db 84,69,88,84,0
        manual_L_str_40 = manual_rw + ($ - manual_initial)
        db 69,100,105,116,105,110,103,32,84,101,120,116,32,70,105,108,101,115,0
        manual_L_str_41 = manual_rw + ($ - manual_initial)
        db 68,79,67,83,0
        manual_L_str_42 = manual_rw + ($ - manual_initial)
        db 70,111,114,109,97,116,116,105,110,103,32,68,111,99,117,109,101,110,116,115,0
        manual_L_str_43 = manual_rw + ($ - manual_initial)
        db 84,82,79,70,70,0
        manual_L_str_44 = manual_rw + ($ - manual_initial)
        db 85,115,105,110,103,32,60,66,62,110,114,111,102,102,60,47,66,62,32,97,110,100,32,60,66,62,116,114,111,102,102,60,47,66,62,0
        manual_L_str_45 = manual_rw + ($ - manual_initial)
        db 73,78,68,69,88,0
        manual_L_str_46 = manual_rw + ($ - manual_initial)
        db 71,108,111,98,97,108,32,73,110,100,101,120,0
        manual_L_str_47 = manual_rw + ($ - manual_initial)
        db 67,80,71,0
        manual_L_str_48 = manual_rw + ($ - manual_initial)
        db 67,32,80,114,111,103,114,97,109,109,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_49 = manual_rw + ($ - manual_initial)
        db 67,82,69,70,0
        manual_L_str_50 = manual_rw + ($ - manual_initial)
        db 67,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_51 = manual_rw + ($ - manual_initial)
        db 65,83,83,89,0
        manual_L_str_52 = manual_rw + ($ - manual_initial)
        db 65,115,115,101,109,98,108,121,32,76,97,110,103,117,97,103,101,32,82,101,102,101,114,101,110,99,101,0
        manual_L_str_53 = manual_rw + ($ - manual_initial)
        db 80,85,76,0
        manual_L_str_54 = manual_rw + ($ - manual_initial)
        db 80,114,111,103,114,97,109,109,105,110,103,32,85,116,105,108,105,116,105,101,115,32,97,110,100,32,76,105,98,114,97,114,105,101,115,0
        manual_L_str_55 = manual_rw + ($ - manual_initial)
        db 68,69,66,85,71,0
        manual_L_str_56 = manual_rw + ($ - manual_initial)
        db 68,101,98,117,103,103,105,110,103,32,84,111,111,108,115,0
        manual_L_str_57 = manual_rw + ($ - manual_initial)
        db 78,69,84,80,0
        manual_L_str_58 = manual_rw + ($ - manual_initial)
        db 78,101,116,119,111,114,107,32,80,114,111,103,114,97,109,109,105,110,103,0
        manual_L_str_59 = manual_rw + ($ - manual_initial)
        db 68,82,73,86,69,82,0
        manual_L_str_60 = manual_rw + ($ - manual_initial)
        db 87,114,105,116,105,110,103,32,68,101,118,105,99,101,32,68,114,105,118,101,114,115,0
        manual_L_str_61 = manual_rw + ($ - manual_initial)
        db 83,84,82,69,65,77,83,0
        manual_L_str_62 = manual_rw + ($ - manual_initial)
        db 83,84,82,69,65,77,83,32,80,114,111,103,114,97,109,109,105,110,103,0
        manual_L_str_63 = manual_rw + ($ - manual_initial)
        db 83,66,68,75,0
        manual_L_str_64 = manual_rw + ($ - manual_initial)
        db 83,66,117,115,32,68,101,118,101,108,111,112,101,114,39,115,32,75,105,116,0
        manual_L_str_65 = manual_rw + ($ - manual_initial)
        db 87,68,68,83,0
        manual_L_str_66 = manual_rw + ($ - manual_initial)
        db 87,114,105,116,105,110,103,32,68,101,118,105,99,101,32,68,114,105,118,101,114,115,32,102,111,114,32,116,104,101,32,83,66,117,115,0
        manual_L_str_67 = manual_rw + ($ - manual_initial)
        db 70,80,79,73,78,84,0
        manual_L_str_68 = manual_rw + ($ - manual_initial)
        db 70,108,111,97,116,105,110,103,45,80,111,105,110,116,32,80,114,111,103,114,97,109,109,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_69 = manual_rw + ($ - manual_initial)
        db 83,86,80,71,0
        manual_L_str_70 = manual_rw + ($ - manual_initial)
        db 83,117,110,86,105,101,119,32,49,32,80,114,111,103,114,97,109,109,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_71 = manual_rw + ($ - manual_initial)
        db 83,86,83,80,71,0
        manual_L_str_72 = manual_rw + ($ - manual_initial)
        db 83,117,110,86,105,101,119,32,49,32,83,121,115,116,101,109,32,80,114,111,103,114,97,109,109,101,114,39,115,32,71,117,105,100,101,0
        manual_L_str_73 = manual_rw + ($ - manual_initial)
        db 80,73,88,82,67,84,0
        manual_L_str_74 = manual_rw + ($ - manual_initial)
        db 80,105,120,114,101,99,116,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_75 = manual_rw + ($ - manual_initial)
        db 67,71,73,0
        manual_L_str_76 = manual_rw + ($ - manual_initial)
        db 83,117,110,67,71,73,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_77 = manual_rw + ($ - manual_initial)
        db 67,79,82,69,0
        manual_L_str_78 = manual_rw + ($ - manual_initial)
        db 83,117,110,67,111,114,101,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,0
        manual_L_str_79 = manual_rw + ($ - manual_initial)
        db 52,65,83,83,89,0
        manual_L_str_80 = manual_rw + ($ - manual_initial)
        db 83,117,110,45,52,32,65,115,115,101,109,98,108,121,32,76,97,110,103,117,97,103,101,32,82,101,102,101,114,101,110,99,101,0
        manual_L_str_81 = manual_rw + ($ - manual_initial)
        db 83,65,82,67,72,0
        manual_L_str_82 = manual_rw + ($ - manual_initial)
        db 60,70,79,78,84,32,83,73,90,69,61,34,45,49,34,62,83,80,65,82,67,60,47,70,79,78,84,62,32,65,114,99,104,105,116,101,99,116,117,114,101,32,77,97,110,117,97,108,0
        manual_L_str_83 = manual_rw + ($ - manual_initial)
        db 75,82,0
        manual_L_str_84 = manual_rw + ($ - manual_initial)
        db 84,104,101,32,67,32,80,114,111,103,114,97,109,109,105,110,103,32,76,97,110,103,117,97,103,101,0
        align 16
        abbrev_list = manual_rw + ($ - manual_initial)
        dq manual_L_str_1
        dq manual_L_str_2
        dq manual_L_str_3
        dq manual_L_str_4
        dq manual_L_str_5
        dq manual_L_str_6
        dq manual_L_str_7
        dq manual_L_str_8
        dq manual_L_str_9
        dq manual_L_str_10
        dq manual_L_str_11
        dq manual_L_str_12
        dq manual_L_str_13
        dq manual_L_str_14
        dq manual_L_str_15
        dq manual_L_str_16
        dq manual_L_str_17
        dq manual_L_str_18
        dq manual_L_str_19
        dq manual_L_str_20
        dq manual_L_str_21
        dq manual_L_str_22
        dq manual_L_str_23
        dq manual_L_str_24
        dq manual_L_str_25
        dq manual_L_str_26
        dq manual_L_str_27
        dq manual_L_str_28
        dq manual_L_str_29
        dq manual_L_str_30
        dq manual_L_str_31
        dq manual_L_str_32
        dq manual_L_str_33
        dq manual_L_str_34
        dq manual_L_str_35
        dq manual_L_str_36
        dq manual_L_str_37
        dq manual_L_str_38
        dq manual_L_str_39
        dq manual_L_str_40
        dq manual_L_str_41
        dq manual_L_str_42
        dq manual_L_str_43
        dq manual_L_str_44
        dq manual_L_str_45
        dq manual_L_str_46
        dq manual_L_str_47
        dq manual_L_str_48
        dq manual_L_str_49
        dq manual_L_str_50
        dq manual_L_str_51
        dq manual_L_str_52
        dq manual_L_str_53
        dq manual_L_str_54
        dq manual_L_str_55
        dq manual_L_str_56
        dq manual_L_str_57
        dq manual_L_str_58
        dq manual_L_str_59
        dq manual_L_str_60
        dq manual_L_str_61
        dq manual_L_str_62
        dq manual_L_str_63
        dq manual_L_str_64
        dq manual_L_str_65
        dq manual_L_str_66
        dq manual_L_str_67
        dq manual_L_str_68
        dq manual_L_str_69
        dq manual_L_str_70
        dq manual_L_str_71
        dq manual_L_str_72
        dq manual_L_str_73
        dq manual_L_str_74
        dq manual_L_str_75
        dq manual_L_str_76
        dq manual_L_str_77
        dq manual_L_str_78
        dq manual_L_str_79
        dq manual_L_str_80
        dq manual_L_str_81
        dq manual_L_str_82
        dq manual_L_str_83
        dq manual_L_str_84
        dq 0
        dq 0
        manual_L_str_86 = manual_rw + ($ - manual_initial)
        db 84,105,109,101,58,32,37,48,52,100,45,37,48,50,100,45,37,48,50,100,32,37,48,50,100,58,37,48,50,100,58,37,48,50,100,0
        manual_L_str_87 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,102,105,108,101,58,47,117,115,114,47,105,110,99,108,117,100,101,47,37,115,34,62,37,115,60,47,65,62,38,103,116,59,0
        manual_L_str_88 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,46,47,34,62,82,101,116,117,114,110,32,116,111,32,77,97,105,110,32,67,111,110,116,101,110,116,115,60,47,65,62,0
        manual_L_str_89 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,46,47,37,115,46,104,116,109,108,34,62,37,115,60,47,65,62,0
        manual_L_str_90 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,102,116,112,58,47,47,37,115,34,62,37,115,60,47,65,62,0
        manual_L_str_91 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,104,116,116,112,58,47,47,37,115,34,62,37,115,60,47,65,62,0
        manual_L_str_92 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,109,97,105,108,116,111,58,37,115,34,62,37,115,60,47,65,62,0
        manual_L_str_93 = manual_rw + ($ - manual_initial)
        db 60,65,32,72,82,69,70,61,34,37,115,34,62,37,115,60,47,65,62,0
        align 4
        nroff = manual_rw + ($ - manual_initial)
        dd 1
        align 16
        standardchar = manual_rw + ($ - manual_initial)
        dd 10794
        dd 1
        dq manual_L_str_199
        dq 0
        dd 10817
        dd 1
        dq manual_L_str_200
        dq 0
        dd 10818
        dd 1
        dq manual_L_str_201
        dq 0
        dd 10819
        dd 2
        dq manual_L_str_202
        dq 0
        dd 10820
        dd 5
        dq manual_L_str_203
        dq 0
        dd 10821
        dd 1
        dq manual_L_str_204
        dq 0
        dd 10822
        dd 3
        dq manual_L_str_205
        dq 0
        dd 10823
        dd 5
        dq manual_L_str_206
        dq 0
        dd 10824
        dd 5
        dq manual_L_str_207
        dq 0
        dd 10825
        dd 1
        dq manual_L_str_208
        dq 0
        dd 10827
        dd 1
        dq manual_L_str_209
        dq 0
        dd 10828
        dd 6
        dq manual_L_str_210
        dq 0
        dd 10829
        dd 1
        dq manual_L_str_211
        dq 0
        dd 10830
        dd 1
        dq manual_L_str_212
        dq 0
        dd 10831
        dd 1
        dq manual_L_str_213
        dq 0
        dd 10832
        dd 2
        dq manual_L_str_214
        dq 0
        dd 10833
        dd 3
        dq manual_L_str_215
        dq 0
        dd 10834
        dd 1
        dq manual_L_str_216
        dq 0
        dd 10835
        dd 5
        dq manual_L_str_217
        dq 0
        dd 10836
        dd 1
        dq manual_L_str_218
        dq 0
        dd 10837
        dd 1
        dq manual_L_str_219
        dq 0
        dd 10839
        dd 5
        dq manual_L_str_220
        dq 0
        dd 10840
        dd 1
        dq manual_L_str_221
        dq 0
        dd 10841
        dd 1
        dq manual_L_str_222
        dq 0
        dd 10842
        dd 1
        dq manual_L_str_223
        dq 0
        dd 10849
        dd 5
        dq manual_L_str_224
        dq 0
        dd 10850
        dd 4
        dq manual_L_str_225
        dq 0
        dd 10851
        dd 2
        dq manual_L_str_226
        dq 0
        dd 10852
        dd 5
        dq manual_L_str_227
        dq 0
        dd 10853
        dd 7
        dq manual_L_str_228
        dq 0
        dd 10854
        dd 3
        dq manual_L_str_229
        dq 0
        dd 10855
        dd 5
        dq manual_L_str_230
        dq 0
        dd 10856
        dd 5
        dq manual_L_str_231
        dq 0
        dd 10857
        dd 4
        dq manual_L_str_232
        dq 0
        dd 10859
        dd 5
        dq manual_L_str_233
        dq 0
        dd 10860
        dd 6
        dq manual_L_str_234
        dq 0
        dd 10861
        dd 1
        dq manual_L_str_235
        dq 0
        dd 10862
        dd 2
        dq manual_L_str_236
        dq 0
        dd 10863
        dd 1
        dq manual_L_str_237
        dq 0
        dd 10864
        dd 2
        dq manual_L_str_238
        dq 0
        dd 10865
        dd 3
        dq manual_L_str_239
        dq 0
        dd 10866
        dd 3
        dq manual_L_str_240
        dq 0
        dd 10867
        dd 5
        dq manual_L_str_241
        dq 0
        dd 10868
        dd 3
        dq manual_L_str_242
        dq 0
        dd 10869
        dd 7
        dq manual_L_str_243
        dq 0
        dd 10871
        dd 5
        dq manual_L_str_244
        dq 0
        dd 10872
        dd 3
        dq manual_L_str_245
        dq 0
        dd 10873
        dd 3
        dq manual_L_str_246
        dq 0
        dd 10874
        dd 4
        dq manual_L_str_247
        dq 0
        dd 11053
        dd 1
        dq manual_L_str_248
        dq 0
        dd 12594
        dd 1
        dq manual_L_str_249
        dq 0
        dd 12596
        dd 1
        dq manual_L_str_250
        dq 0
        dd 13108
        dd 1
        dq manual_L_str_251
        dq 0
        dd 18025
        dd 3
        dq manual_L_str_252
        dq 0
        dd 18028
        dd 3
        dq manual_L_str_253
        dq 0
        dd 24929
        dd 1
        dq manual_L_str_254
        dq 0
        dd 24944
        dd 1
        dq manual_L_str_255
        dq 0
        dd 25202
        dd 1
        dq manual_L_str_256
        dq 0
        dd 25205
        dd 1
        dq manual_L_str_257
        dq 0
        dd 25206
        dd 1
        dq manual_L_str_258
        dq 0
        dd 25449
        dd 1
        dq manual_L_str_259
        dq 0
        dd 25455
        dd 1
        dq manual_L_str_260
        dq 0
        dd 25460
        dd 1
        dq manual_L_str_261
        dq 0
        dd 25701
        dd 1
        dq manual_L_str_262
        dq 0
        dd 25703
        dd 1
        dq manual_L_str_263
        dq 0
        dd 25705
        dd 1
        dq manual_L_str_264
        dq 0
        dd 25965
        dd 3
        dq manual_L_str_265
        dq 0
        dd 25966
        dd 1
        dq manual_L_str_266
        dq 0
        dd 25969
        dd 1
        dq manual_L_str_267
        dq 0
        dd 25971
        dd 1
        dq manual_L_str_268
        dq 0
        dd 26214
        dd 2
        dq manual_L_str_269
        dq 0
        dd 26217
        dd 2
        dq manual_L_str_270
        dq 0
        dd 26220
        dd 2
        dq manual_L_str_271
        dq 0
        dd 26221
        dd 1
        dq manual_L_str_272
        dq 0
        dd 26465
        dd 1
        dq manual_L_str_273
        dq 0
        dd 26745
        dd 1
        dq manual_L_str_274
        dq 0
        dd 27747
        dd 2
        dq manual_L_str_275
        dq 0
        dd 26982
        dd 8
        dq manual_L_str_276
        dq 0
        dd 26995
        dd 8
        dq manual_L_str_277
        dq 0
        dd 27750
        dd 2
        dq manual_L_str_278
        dq 0
        dd 27755
        dd 1
        dq manual_L_str_279
        dq 0
        dd 28009
        dd 1
        dq manual_L_str_280
        dq 0
        dd 28021
        dd 1
        dq manual_L_str_281
        dq 0
        dd 28271
        dd 1
        dq manual_L_str_282
        dq 0
        dd 28530
        dd 1
        dq manual_L_str_283
        dq 0
        dd 28772
        dd 1
        dq manual_L_str_284
        dq 0
        dd 28780
        dd 1
        dq manual_L_str_285
        dq 0
        dd 29283
        dd 2
        dq manual_L_str_286
        dq 0
        dd 29286
        dd 2
        dq manual_L_str_287
        dq 0
        dd 29287
        dd 1
        dq manual_L_str_288
        dq 0
        dd 29291
        dd 1
        dq manual_L_str_289
        dq 0
        dd 29294
        dd 1
        dq manual_L_str_290
        dq 0
        dd 29301
        dd 1
        dq manual_L_str_291
        dq 0
        dd 29539
        dd 1
        dq manual_L_str_292
        dq 0
        dd 29548
        dd 1
        dq manual_L_str_293
        dq 0
        dd 29553
        dd 2
        dq manual_L_str_294
        dq 0
        dd 29811
        dd 1
        dq manual_L_str_295
        dq 0
        dd 30060
        dd 1
        dq manual_L_str_296
        dq 0
        dd 15933
        dd 1
        dq manual_L_str_297
        dq 0
        dd 15421
        dd 1
        dq manual_L_str_298
        dq 0
        db 24 dup 0
        align 16
        standardstring = manual_rw + ($ - manual_initial)
        dd 21024
        dd 1
        dq manual_L_str_299
        dq 0
        dd 27761
        dd 2
        dq manual_L_str_300
        dq 0
        dd 29297
        dd 2
        dq manual_L_str_301
        dq 0
        db 24 dup 0
        escapesym = manual_rw + ($ - manual_initial)
        db 92
        nobreaksym = manual_rw + ($ - manual_initial)
        db 39
        controlsym = manual_rw + ($ - manual_initial)
        db 46
        align 16
        tabstops = manual_rw + ($ - manual_initial)
        dd 8
        dd 16
        dd 24
        dd 32
        dd 40
        dd 48
        dd 56
        dd 64
        dd 72
        dd 80
        dd 88
        dd 96
        db 32 dup 0
        align 4
        maxtstop = manual_rw + ($ - manual_initial)
        dd 12
        align 4
        fillout = manual_rw + ($ - manual_initial)
        dd 1
        manual_L_str_95 = manual_rw + ($ - manual_initial)
        db 60,73,62,0
        manual_L_str_96 = manual_rw + ($ - manual_initial)
        db 60,66,62,0
        manual_L_str_97 = manual_rw + ($ - manual_initial)
        db 60,84,84,62,0
        manual_L_str_98 = manual_rw + ($ - manual_initial)
        db 60,47,73,62,0
        manual_L_str_100 = manual_rw + ($ - manual_initial)
        db 60,47,73,62,60,66,62,0
        manual_L_str_101 = manual_rw + ($ - manual_initial)
        db 60,47,73,62,60,84,84,62,0
        manual_L_str_102 = manual_rw + ($ - manual_initial)
        db 60,47,66,62,0
        manual_L_str_103 = manual_rw + ($ - manual_initial)
        db 60,47,66,62,60,73,62,0
        manual_L_str_105 = manual_rw + ($ - manual_initial)
        db 60,47,66,62,60,84,84,62,0
        manual_L_str_106 = manual_rw + ($ - manual_initial)
        db 60,47,84,84,62,0
        manual_L_str_107 = manual_rw + ($ - manual_initial)
        db 60,47,84,84,62,60,73,62,0
        manual_L_str_108 = manual_rw + ($ - manual_initial)
        db 60,47,84,84,62,60,66,62,0
        align 16
        switchfont = manual_rw + ($ - manual_initial)
        dq manual_L_str_94
        dq manual_L_str_95
        dq manual_L_str_96
        dq manual_L_str_97
        dq manual_L_str_98
        dq manual_L_str_99
        dq manual_L_str_100
        dq manual_L_str_101
        dq manual_L_str_102
        dq manual_L_str_103
        dq manual_L_str_104
        dq manual_L_str_105
        dq manual_L_str_106
        dq manual_L_str_107
        dq manual_L_str_108
        dq manual_L_str_109
        align 16
        itemreset = manual_rw + ($ - manual_initial)
        db 92,102,82,92,115,48,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        manual_L_str_110 = manual_rw + ($ - manual_initial)
        db 109,97,110,50,104,116,109,108,58,32,85,110,107,110,111,119,110,32,111,112,101,114,97,116,111,114,32,37,99,46,10,0
        manual_L_str_111 = manual_rw + ($ - manual_initial)
        db 49,0
        manual_L_str_112 = manual_rw + ($ - manual_initial)
        db 85,115,101,114,32,67,111,109,109,97,110,100,115,32,0
        manual_L_str_113 = manual_rw + ($ - manual_initial)
        db 49,67,0
        manual_L_str_114 = manual_rw + ($ - manual_initial)
        db 85,115,101,114,32,67,111,109,109,97,110,100,115,0
        manual_L_str_115 = manual_rw + ($ - manual_initial)
        db 49,71,0
        manual_L_str_116 = manual_rw + ($ - manual_initial)
        db 85,115,101,114,32,67,111,109,109,97,110,100,115,0
        manual_L_str_117 = manual_rw + ($ - manual_initial)
        db 49,83,0
        manual_L_str_118 = manual_rw + ($ - manual_initial)
        db 85,115,101,114,32,67,111,109,109,97,110,100,115,0
        manual_L_str_119 = manual_rw + ($ - manual_initial)
        db 49,86,0
        manual_L_str_120 = manual_rw + ($ - manual_initial)
        db 85,115,101,114,32,67,111,109,109,97,110,100,115,32,0
        manual_L_str_121 = manual_rw + ($ - manual_initial)
        db 50,0
        manual_L_str_122 = manual_rw + ($ - manual_initial)
        db 83,121,115,116,101,109,32,67,97,108,108,115,0
        manual_L_str_123 = manual_rw + ($ - manual_initial)
        db 50,86,0
        manual_L_str_124 = manual_rw + ($ - manual_initial)
        db 83,121,115,116,101,109,32,67,97,108,108,115,0
        manual_L_str_125 = manual_rw + ($ - manual_initial)
        db 51,0
        manual_L_str_126 = manual_rw + ($ - manual_initial)
        db 67,32,76,105,98,114,97,114,121,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_127 = manual_rw + ($ - manual_initial)
        db 51,67,0
        manual_L_str_128 = manual_rw + ($ - manual_initial)
        db 67,111,109,112,97,116,105,98,105,108,105,116,121,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_129 = manual_rw + ($ - manual_initial)
        db 51,70,0
        manual_L_str_130 = manual_rw + ($ - manual_initial)
        db 70,111,114,116,114,97,110,32,76,105,98,114,97,114,121,32,82,111,117,116,105,110,101,115,0
        manual_L_str_131 = manual_rw + ($ - manual_initial)
        db 51,75,0
        manual_L_str_132 = manual_rw + ($ - manual_initial)
        db 75,101,114,110,101,108,32,86,77,32,76,105,98,114,97,114,121,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_133 = manual_rw + ($ - manual_initial)
        db 51,76,0
        manual_L_str_134 = manual_rw + ($ - manual_initial)
        db 76,105,103,104,116,119,101,105,103,104,116,32,80,114,111,99,101,115,115,101,115,32,76,105,98,114,97,114,121,0
        manual_L_str_135 = manual_rw + ($ - manual_initial)
        db 51,77,0
        manual_L_str_136 = manual_rw + ($ - manual_initial)
        db 77,97,116,104,101,109,97,116,105,99,97,108,32,76,105,98,114,97,114,121,0
        manual_L_str_137 = manual_rw + ($ - manual_initial)
        db 51,78,0
        manual_L_str_138 = manual_rw + ($ - manual_initial)
        db 78,101,116,119,111,114,107,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_139 = manual_rw + ($ - manual_initial)
        db 51,82,0
        manual_L_str_140 = manual_rw + ($ - manual_initial)
        db 82,80,67,32,83,101,114,118,105,99,101,115,32,76,105,98,114,97,114,121,0
        manual_L_str_141 = manual_rw + ($ - manual_initial)
        db 51,83,0
        manual_L_str_142 = manual_rw + ($ - manual_initial)
        db 83,116,97,110,100,97,114,100,32,73,47,79,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_143 = manual_rw + ($ - manual_initial)
        db 51,86,0
        manual_L_str_144 = manual_rw + ($ - manual_initial)
        db 67,32,76,105,98,114,97,114,121,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_145 = manual_rw + ($ - manual_initial)
        db 51,88,0
        manual_L_str_146 = manual_rw + ($ - manual_initial)
        db 77,105,115,99,101,108,108,97,110,101,111,117,115,32,76,105,98,114,97,114,121,32,70,117,110,99,116,105,111,110,115,0
        manual_L_str_147 = manual_rw + ($ - manual_initial)
        db 52,0
        manual_L_str_148 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_149 = manual_rw + ($ - manual_initial)
        db 52,70,0
        manual_L_str_150 = manual_rw + ($ - manual_initial)
        db 80,114,111,116,111,99,111,108,32,70,97,109,105,108,105,101,115,0
        manual_L_str_151 = manual_rw + ($ - manual_initial)
        db 52,73,0
        manual_L_str_152 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_153 = manual_rw + ($ - manual_initial)
        db 52,77,0
        manual_L_str_154 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_155 = manual_rw + ($ - manual_initial)
        db 52,78,0
        manual_L_str_156 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_157 = manual_rw + ($ - manual_initial)
        db 52,80,0
        manual_L_str_158 = manual_rw + ($ - manual_initial)
        db 80,114,111,116,111,99,111,108,115,0
        manual_L_str_159 = manual_rw + ($ - manual_initial)
        db 52,83,0
        manual_L_str_160 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_161 = manual_rw + ($ - manual_initial)
        db 52,86,0
        manual_L_str_162 = manual_rw + ($ - manual_initial)
        db 68,101,118,105,99,101,115,32,97,110,100,32,78,101,116,119,111,114,107,32,73,110,116,101,114,102,97,99,101,115,0
        manual_L_str_163 = manual_rw + ($ - manual_initial)
        db 53,0
        manual_L_str_164 = manual_rw + ($ - manual_initial)
        db 70,105,108,101,32,70,111,114,109,97,116,115,0
        manual_L_str_165 = manual_rw + ($ - manual_initial)
        db 53,86,0
        manual_L_str_166 = manual_rw + ($ - manual_initial)
        db 70,105,108,101,32,70,111,114,109,97,116,115,0
        manual_L_str_167 = manual_rw + ($ - manual_initial)
        db 54,0
        manual_L_str_168 = manual_rw + ($ - manual_initial)
        db 71,97,109,101,115,32,97,110,100,32,68,101,109,111,115,0
        manual_L_str_169 = manual_rw + ($ - manual_initial)
        db 55,0
        manual_L_str_170 = manual_rw + ($ - manual_initial)
        db 69,110,118,105,114,111,110,109,101,110,116,115,44,32,84,97,98,108,101,115,44,32,97,110,100,32,84,114,111,102,102,32,77,97,99,114,111,115,0
        manual_L_str_171 = manual_rw + ($ - manual_initial)
        db 55,86,0
        manual_L_str_172 = manual_rw + ($ - manual_initial)
        db 69,110,118,105,114,111,110,109,101,110,116,115,44,32,84,97,98,108,101,115,44,32,97,110,100,32,84,114,111,102,102,32,77,97,99,114,111,115,0
        manual_L_str_173 = manual_rw + ($ - manual_initial)
        db 56,0
        manual_L_str_174 = manual_rw + ($ - manual_initial)
        db 77,97,105,110,116,101,110,97,110,99,101,32,67,111,109,109,97,110,100,115,0
        manual_L_str_175 = manual_rw + ($ - manual_initial)
        db 56,67,0
        manual_L_str_176 = manual_rw + ($ - manual_initial)
        db 77,97,105,110,116,101,110,97,110,99,101,32,67,111,109,109,97,110,100,115,0
        manual_L_str_177 = manual_rw + ($ - manual_initial)
        db 56,83,0
        manual_L_str_178 = manual_rw + ($ - manual_initial)
        db 77,97,105,110,116,101,110,97,110,99,101,32,67,111,109,109,97,110,100,115,0
        manual_L_str_179 = manual_rw + ($ - manual_initial)
        db 56,86,0
        manual_L_str_180 = manual_rw + ($ - manual_initial)
        db 77,97,105,110,116,101,110,97,110,99,101,32,67,111,109,109,97,110,100,115,0
        manual_L_str_181 = manual_rw + ($ - manual_initial)
        db 76,0
        manual_L_str_182 = manual_rw + ($ - manual_initial)
        db 76,111,99,97,108,32,67,111,109,109,97,110,100,115,0
        manual_L_str_183 = manual_rw + ($ - manual_initial)
        db 77,105,115,99,46,32,82,101,102,101,114,101,110,99,101,32,77,97,110,117,97,108,32,80,97,103,101,115,0
        align 16
        section_list = manual_rw + ($ - manual_initial)
        dq manual_L_str_111
        dq manual_L_str_112
        dq manual_L_str_113
        dq manual_L_str_114
        dq manual_L_str_115
        dq manual_L_str_116
        dq manual_L_str_117
        dq manual_L_str_118
        dq manual_L_str_119
        dq manual_L_str_120
        dq manual_L_str_121
        dq manual_L_str_122
        dq manual_L_str_123
        dq manual_L_str_124
        dq manual_L_str_125
        dq manual_L_str_126
        dq manual_L_str_127
        dq manual_L_str_128
        dq manual_L_str_129
        dq manual_L_str_130
        dq manual_L_str_131
        dq manual_L_str_132
        dq manual_L_str_133
        dq manual_L_str_134
        dq manual_L_str_135
        dq manual_L_str_136
        dq manual_L_str_137
        dq manual_L_str_138
        dq manual_L_str_139
        dq manual_L_str_140
        dq manual_L_str_141
        dq manual_L_str_142
        dq manual_L_str_143
        dq manual_L_str_144
        dq manual_L_str_145
        dq manual_L_str_146
        dq manual_L_str_147
        dq manual_L_str_148
        dq manual_L_str_149
        dq manual_L_str_150
        dq manual_L_str_151
        dq manual_L_str_152
        dq manual_L_str_153
        dq manual_L_str_154
        dq manual_L_str_155
        dq manual_L_str_156
        dq manual_L_str_157
        dq manual_L_str_158
        dq manual_L_str_159
        dq manual_L_str_160
        dq manual_L_str_161
        dq manual_L_str_162
        dq manual_L_str_163
        dq manual_L_str_164
        dq manual_L_str_165
        dq manual_L_str_166
        dq manual_L_str_167
        dq manual_L_str_168
        dq manual_L_str_169
        dq manual_L_str_170
        dq manual_L_str_171
        dq manual_L_str_172
        dq manual_L_str_173
        dq manual_L_str_174
        dq manual_L_str_175
        dq manual_L_str_176
        dq manual_L_str_177
        dq manual_L_str_178
        dq manual_L_str_179
        dq manual_L_str_180
        dq manual_L_str_181
        dq manual_L_str_182
        dq 0
        dq manual_L_str_183
        dq 0
        dq 0
        manual_label = manual_rw + ($ - manual_initial)
        db 108,98,65,65,0
        manual_L_str_184 = manual_rw + ($ - manual_initial)
        db 84,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,10,0
        manual_L_str_185 = manual_rw + ($ - manual_initial)
        db 73,110,118,97,108,105,100,32,112,97,116,104,10,0
        manual_L_str_186 = manual_rw + ($ - manual_initial)
        db 109,97,110,50,104,116,109,108,32,49,46,54,102,45,49,10,85,115,97,103,101,58,32,109,97,110,50,104,116,109,108,32,105,110,112,117,116,32,91,111,117,116,112,117,116,46,104,116,109,108,93,10,0
        manual_L_str_187 = manual_rw + ($ - manual_initial)
        db 73,110,118,97,108,105,100,32,102,105,108,101,110,97,109,101,10,0
        align 16
        temp = manual_rw + ($ - manual_initial)
        db 47,116,109,112,48,47,49,47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        manual_L_str_188 = manual_rw + ($ - manual_initial)
        db 46,104,116,109,108,0
        manual_L_str_189 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,109,111,117,110,116,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,10,0
        manual_L_str_190 = manual_rw + ($ - manual_initial)
        db 47,116,109,112,48,47,49,0
        manual_L_str_191 = manual_rw + ($ - manual_initial)
        db 47,116,109,112,48,47,49,0
        manual_L_str_192 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,100,105,114,101,99,116,111,114,121,10,0
        manual_L_str_193 = manual_rw + ($ - manual_initial)
        db 67,104,111,111,115,101,32,97,32,100,105,102,102,101,114,101,110,116,32,111,117,116,112,117,116,32,112,97,116,104,10,0
        manual_L_str_194 = manual_rw + ($ - manual_initial)
        db 47,83,89,83,47,78,69,84,87,79,82,75,47,87,69,66,86,73,69,87,0
        manual_L_str_195 = manual_rw + ($ - manual_initial)
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
        manual_L_str_196 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,108,97,117,110,99,104,32,87,101,98,86,105,101,119,10,0
        manual_L_str_198 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,10,84,104,105,115,32,100,111,99,117,109,101,110,116,32,119,97,115,32,99,114,101,97,116,101,100,32,98,121,10,60,65,32,72,82,69,70,61,34,104,116,116,112,58,47,47,103,105,116,104,117,98,46,99,111,109,47,104,97,109,97,110,111,47,109,97,110,50,104,116,109,108,47,34,62,109,97,110,50,104,116,109,108,60,47,65,62,44,10,117,115,105,110,103,32,116,104,101,32,109,97,110,117,97,108,32,112,97,103,101,115,46,60,66,82,62,10,37,115,10,0
        manual_L_str_199 = manual_rw + ($ - manual_initial)
        db 42,0
        manual_L_str_200 = manual_rw + ($ - manual_initial)
        db 65,0
        manual_L_str_201 = manual_rw + ($ - manual_initial)
        db 66,0
        manual_L_str_202 = manual_rw + ($ - manual_initial)
        db 88,105,0
        manual_L_str_203 = manual_rw + ($ - manual_initial)
        db 68,101,108,116,97,0
        manual_L_str_204 = manual_rw + ($ - manual_initial)
        db 69,0
        manual_L_str_205 = manual_rw + ($ - manual_initial)
        db 80,104,105,0
        manual_L_str_206 = manual_rw + ($ - manual_initial)
        db 71,97,109,109,97,0
        manual_L_str_207 = manual_rw + ($ - manual_initial)
        db 84,104,101,116,97,0
        manual_L_str_208 = manual_rw + ($ - manual_initial)
        db 73,0
        manual_L_str_209 = manual_rw + ($ - manual_initial)
        db 75,0
        manual_L_str_210 = manual_rw + ($ - manual_initial)
        db 76,97,109,98,100,97,0
        manual_L_str_211 = manual_rw + ($ - manual_initial)
        db 77,0
        manual_L_str_212 = manual_rw + ($ - manual_initial)
        db 78,0
        manual_L_str_213 = manual_rw + ($ - manual_initial)
        db 79,0
        manual_L_str_214 = manual_rw + ($ - manual_initial)
        db 80,105,0
        manual_L_str_215 = manual_rw + ($ - manual_initial)
        db 80,115,105,0
        manual_L_str_216 = manual_rw + ($ - manual_initial)
        db 80,0
        manual_L_str_217 = manual_rw + ($ - manual_initial)
        db 83,105,103,109,97,0
        manual_L_str_218 = manual_rw + ($ - manual_initial)
        db 84,0
        manual_L_str_219 = manual_rw + ($ - manual_initial)
        db 89,0
        manual_L_str_220 = manual_rw + ($ - manual_initial)
        db 79,109,101,103,97,0
        manual_L_str_221 = manual_rw + ($ - manual_initial)
        db 88,0
        manual_L_str_222 = manual_rw + ($ - manual_initial)
        db 72,0
        manual_L_str_223 = manual_rw + ($ - manual_initial)
        db 90,0
        manual_L_str_224 = manual_rw + ($ - manual_initial)
        db 97,108,112,104,97,0
        manual_L_str_225 = manual_rw + ($ - manual_initial)
        db 98,101,116,97,0
        manual_L_str_226 = manual_rw + ($ - manual_initial)
        db 120,105,0
        manual_L_str_227 = manual_rw + ($ - manual_initial)
        db 100,101,108,116,97,0
        manual_L_str_228 = manual_rw + ($ - manual_initial)
        db 101,112,115,105,108,111,110,0
        manual_L_str_229 = manual_rw + ($ - manual_initial)
        db 112,104,105,0
        manual_L_str_230 = manual_rw + ($ - manual_initial)
        db 103,97,109,109,97,0
        manual_L_str_231 = manual_rw + ($ - manual_initial)
        db 116,104,101,116,97,0
        manual_L_str_232 = manual_rw + ($ - manual_initial)
        db 105,111,116,97,0
        manual_L_str_233 = manual_rw + ($ - manual_initial)
        db 107,97,112,112,97,0
        manual_L_str_234 = manual_rw + ($ - manual_initial)
        db 108,97,109,98,100,97,0
        manual_L_str_235 = manual_rw + ($ - manual_initial)
        db 38,35,49,56,49,59,0
        manual_L_str_236 = manual_rw + ($ - manual_initial)
        db 110,117,0
        manual_L_str_237 = manual_rw + ($ - manual_initial)
        db 111,0
        manual_L_str_238 = manual_rw + ($ - manual_initial)
        db 112,105,0
        manual_L_str_239 = manual_rw + ($ - manual_initial)
        db 112,115,105,0
        manual_L_str_240 = manual_rw + ($ - manual_initial)
        db 114,104,111,0
        manual_L_str_241 = manual_rw + ($ - manual_initial)
        db 115,105,103,109,97,0
        manual_L_str_242 = manual_rw + ($ - manual_initial)
        db 116,97,117,0
        manual_L_str_243 = manual_rw + ($ - manual_initial)
        db 117,112,115,105,108,111,110,0
        manual_L_str_244 = manual_rw + ($ - manual_initial)
        db 111,109,101,103,97,0
        manual_L_str_245 = manual_rw + ($ - manual_initial)
        db 99,104,105,0
        manual_L_str_246 = manual_rw + ($ - manual_initial)
        db 101,116,97,0
        manual_L_str_247 = manual_rw + ($ - manual_initial)
        db 122,101,116,97,0
        manual_L_str_248 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,55,59,0
        manual_L_str_249 = manual_rw + ($ - manual_initial)
        db 38,35,49,56,57,59,0
        manual_L_str_250 = manual_rw + ($ - manual_initial)
        db 38,35,49,56,56,59,0
        manual_L_str_251 = manual_rw + ($ - manual_initial)
        db 38,35,49,57,48,59,0
        manual_L_str_252 = manual_rw + ($ - manual_initial)
        db 102,102,105,0
        manual_L_str_253 = manual_rw + ($ - manual_initial)
        db 102,102,108,0
        manual_L_str_254 = manual_rw + ($ - manual_initial)
        db 38,35,49,56,48,59,0
        manual_L_str_255 = manual_rw + ($ - manual_initial)
        db 126,0
        manual_L_str_256 = manual_rw + ($ - manual_initial)
        db 124,0
        manual_L_str_257 = manual_rw + ($ - manual_initial)
        db 42,0
        manual_L_str_258 = manual_rw + ($ - manual_initial)
        db 124,0
        manual_L_str_259 = manual_rw + ($ - manual_initial)
        db 111,0
        manual_L_str_260 = manual_rw + ($ - manual_initial)
        db 38,35,49,54,57,59,0
        manual_L_str_261 = manual_rw + ($ - manual_initial)
        db 38,35,49,54,50,59,0
        manual_L_str_262 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,54,59,0
        manual_L_str_263 = manual_rw + ($ - manual_initial)
        db 43,0
        manual_L_str_264 = manual_rw + ($ - manual_initial)
        db 38,35,50,52,55,59,0
        manual_L_str_265 = manual_rw + ($ - manual_initial)
        db 45,45,45,0
        manual_L_str_266 = manual_rw + ($ - manual_initial)
        db 45,0
        manual_L_str_267 = manual_rw + ($ - manual_initial)
        db 61,0
        manual_L_str_268 = manual_rw + ($ - manual_initial)
        db 38,35,50,49,54,59,0
        manual_L_str_269 = manual_rw + ($ - manual_initial)
        db 102,102,0
        manual_L_str_270 = manual_rw + ($ - manual_initial)
        db 102,105,0
        manual_L_str_271 = manual_rw + ($ - manual_initial)
        db 102,108,0
        manual_L_str_272 = manual_rw + ($ - manual_initial)
        db 38,35,49,56,48,59,0
        manual_L_str_273 = manual_rw + ($ - manual_initial)
        db 96,0
        manual_L_str_274 = manual_rw + ($ - manual_initial)
        db 45,0
        manual_L_str_275 = manual_rw + ($ - manual_initial)
        db 124,38,35,49,55,53,59,0
        manual_L_str_276 = manual_rw + ($ - manual_initial)
        db 73,110,102,105,110,105,116,121,0
        manual_L_str_277 = manual_rw + ($ - manual_initial)
        db 73,110,116,101,103,114,97,108,0
        manual_L_str_278 = manual_rw + ($ - manual_initial)
        db 124,95,0
        manual_L_str_279 = manual_rw + ($ - manual_initial)
        db 60,70,79,78,84,32,83,73,90,69,61,34,43,50,34,62,123,60,47,70,79,78,84,62,0
        manual_L_str_280 = manual_rw + ($ - manual_initial)
        db 45,0
        manual_L_str_281 = manual_rw + ($ - manual_initial)
        db 38,35,50,49,53,59,0
        manual_L_str_282 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,50,59,0
        manual_L_str_283 = manual_rw + ($ - manual_initial)
        db 124,0
        manual_L_str_284 = manual_rw + ($ - manual_initial)
        db 100,0
        manual_L_str_285 = manual_rw + ($ - manual_initial)
        db 43,0
        manual_L_str_286 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,53,59,124,0
        manual_L_str_287 = manual_rw + ($ - manual_initial)
        db 95,124,0
        manual_L_str_288 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,52,59,0
        manual_L_str_289 = manual_rw + ($ - manual_initial)
        db 60,70,79,78,84,32,83,73,90,69,61,34,43,50,34,62,125,60,47,70,79,78,84,62,0
        manual_L_str_290 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,53,59,0
        manual_L_str_291 = manual_rw + ($ - manual_initial)
        db 95,0
        manual_L_str_292 = manual_rw + ($ - manual_initial)
        db 38,35,49,54,55,59,0
        manual_L_str_293 = manual_rw + ($ - manual_initial)
        db 47,0
        manual_L_str_294 = manual_rw + ($ - manual_initial)
        db 91,93,0
        manual_L_str_295 = manual_rw + ($ - manual_initial)
        db 115,0
        manual_L_str_296 = manual_rw + ($ - manual_initial)
        db 95,0
        manual_L_str_297 = manual_rw + ($ - manual_initial)
        db 38,103,116,59,0
        manual_L_str_298 = manual_rw + ($ - manual_initial)
        db 38,108,116,59,0
        manual_L_str_299 = manual_rw + ($ - manual_initial)
        db 38,35,49,55,52,59,0
        manual_L_str_300 = manual_rw + ($ - manual_initial)
        db 96,96,0
        manual_L_str_301 = manual_rw + ($ - manual_initial)
        db 39,39,0
        align 16
        standardint = manual_rw + ($ - manual_initial)
        dd 28192
        dd 4294966630
        dd 0
        db 4 dup 0
        dq 0
        dd 29728
        dd 4294966629
        dd 0
        db 4 dup 0
        dq 0
        dd 28448
        dd 1
        dd 0
        db 4 dup 0
        dq 0
        dd 25888
        dd 0
        dd 0
        db 4 dup 0
        dq 0
        dd 11884
        dd 70
        dd 0
        db 4 dup 0
        dq 0
        dd 11812
        dd 0
        dd 0
        db 4 dup 0
        dq 0
        dd 11841
        dd 4294966630
        dd 0
        db 4 dup 0
        dq 0
        dd 11860
        dd 4294966629
        dd 0
        db 4 dup 0
        dq 0
        dd 11862
        dd 1
        dd 0
        db 4 dup 0
        dq 0
        db 24 dup 0
        manual_L_str_303 = manual_rw + ($ - manual_initial)
        db 92,0
        manual_L_str_304 = manual_rw + ($ - manual_initial)
        db 38,110,98,115,112,59,0
        manual_L_str_314 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,0
        manual_L_str_317 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,10,0
        manual_L_str_318 = manual_rw + ($ - manual_initial)
        db 9,0
        manual_L_str_319 = manual_rw + ($ - manual_initial)
        db 38,108,116,59,0
        manual_L_str_320 = manual_rw + ($ - manual_initial)
        db 38,103,116,59,0
        manual_L_str_321 = manual_rw + ($ - manual_initial)
        db 99,104,97,114,100,101,102,32,99,111,114,114,117,112,116,101,100,10,0
        manual_L_str_323 = manual_rw + ($ - manual_initial)
        db 60,47,70,79,78,84,62,0
        manual_L_str_324 = manual_rw + ($ - manual_initial)
        db 60,70,79,78,84,32,83,73,90,69,61,34,0
        manual_L_str_325 = manual_rw + ($ - manual_initial)
        db 58,47,47,0
        manual_L_str_326 = manual_rw + ($ - manual_initial)
        db 119,119,119,46,0
        manual_L_str_327 = manual_rw + ($ - manual_initial)
        db 102,116,112,46,0
        manual_L_str_328 = manual_rw + ($ - manual_initial)
        db 46,104,38,103,116,59,0
        manual_L_str_329 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_330 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_331 = manual_rw + ($ - manual_initial)
        db 49,50,51,52,53,54,55,56,57,110,108,0
        manual_L_str_332 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_333 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_334 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_335 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_336 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_337 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_338 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_339 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_340 = manual_rw + ($ - manual_initial)
        db 58,47,47,0
        manual_L_str_341 = manual_rw + ($ - manual_initial)
        db 119,119,119,46,0
        manual_L_str_342 = manual_rw + ($ - manual_initial)
        db 102,116,112,46,0
        manual_L_str_343 = manual_rw + ($ - manual_initial)
        db 46,104,38,103,116,59,0
        manual_L_str_344 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_345 = manual_rw + ($ - manual_initial)
        db 77,97,110,117,97,108,32,110,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,10,0
        manual_L_str_346 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        manual_L_str_347 = manual_rw + ($ - manual_initial)
        db 60,84,84,62,0
        manual_L_str_348 = manual_rw + ($ - manual_initial)
        db 38,110,98,115,112,59,0
        manual_L_str_349 = manual_rw + ($ - manual_initial)
        db 60,47,84,84,62,0
        manual_L_str_350 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,0
        manual_L_str_351 = manual_rw + ($ - manual_initial)
        db 38,110,98,115,112,59,0
        manual_L_str_352 = manual_rw + ($ - manual_initial)
        db 37,115,10,0
        manual_L_str_353 = manual_rw + ($ - manual_initial)
        db 37,115,10,0
        manual_L_str_354 = manual_rw + ($ - manual_initial)
        db 46,100,105,0
        manual_L_str_355 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        manual_L_str_356 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,10,0
        manual_L_str_357 = manual_rw + ($ - manual_initial)
        db 60,67,69,78,84,69,82,62,10,0
        manual_L_str_358 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,0
        manual_L_str_359 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,10,0
        manual_L_str_360 = manual_rw + ($ - manual_initial)
        db 60,47,67,69,78,84,69,82,62,10,0
        manual_L_str_361 = manual_rw + ($ - manual_initial)
        db 60,47,80,82,69,62,10,0
        manual_L_str_362 = manual_rw + ($ - manual_initial)
        db 46,46,10,0
        manual_L_str_363 = manual_rw + ($ - manual_initial)
        db 60,80,82,69,62,10,0
        manual_L_str_364 = manual_rw + ($ - manual_initial)
        db 60,80,62,0
        NEWLINE = manual_rw + ($ - manual_initial)
        db 10,0
        manual_L_str_365 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,10,0
        manual_L_str_366 = manual_rw + ($ - manual_initial)
        db 38,110,98,115,112,59,0
        manual_L_str_367 = manual_rw + ($ - manual_initial)
        db 37,115,10,0
        manual_L_str_368 = manual_rw + ($ - manual_initial)
        db 91,0
        manual_L_str_369 = manual_rw + ($ - manual_initial)
        db 32,0
        manual_L_str_370 = manual_rw + ($ - manual_initial)
        db 32,93,0
        manual_L_str_371 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        manual_L_str_372 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        idxlabel = manual_rw + ($ - manual_initial)
        db 105,120,65,65,65,0
        manual_L_str_373 = manual_rw + ($ - manual_initial)
        db 60,65,32,78,65,77,69,61,34,0
        manual_L_str_374 = manual_rw + ($ - manual_initial)
        db 34,62,60,47,65,62,0
        manual_L_str_375 = manual_rw + ($ - manual_initial)
        db 60,80,62,10,0
        manual_L_str_376 = manual_rw + ($ - manual_initial)
        db 60,47,80,82,69,62,0
        manual_L_str_377 = manual_rw + ($ - manual_initial)
        db 60,65,32,78,65,77,69,61,34,0
        manual_L_str_378 = manual_rw + ($ - manual_initial)
        db 34,62,38,110,98,115,112,59,60,47,65,62,10,60,72,51,62,0
        manual_L_str_379 = manual_rw + ($ - manual_initial)
        db 34,62,38,110,98,115,112,59,60,47,65,62,10,60,72,50,62,0
        manual_L_str_380 = manual_rw + ($ - manual_initial)
        db 83,89,78,79,80,83,73,83,0
        manual_L_str_381 = manual_rw + ($ - manual_initial)
        db 60,47,72,51,62,10,0
        manual_L_str_382 = manual_rw + ($ - manual_initial)
        db 60,47,72,50,62,10,0
        manual_L_str_383 = manual_rw + ($ - manual_initial)
        db 60,72,84,77,76,62,60,72,69,65,68,62,60,84,73,84,76,69,62,77,97,110,112,97,103,101,32,111,102,32,0
        manual_L_str_384 = manual_rw + ($ - manual_initial)
        db 60,47,84,73,84,76,69,62,10,0
        manual_L_str_385 = manual_rw + ($ - manual_initial)
        db 60,77,69,84,65,32,72,84,84,80,45,69,81,85,73,86,61,34,67,111,110,116,101,110,116,45,84,121,112,101,34,32,67,79,78,84,69,78,84,61,34,116,101,120,116,47,104,116,109,108,59,32,99,104,97,114,115,101,116,61,85,84,70,45,56,34,62,10,0
        manual_L_str_386 = manual_rw + ($ - manual_initial)
        db 60,47,72,69,65,68,62,60,66,79,68,89,62,10,60,72,49,62,0
        manual_L_str_387 = manual_rw + ($ - manual_initial)
        db 60,47,72,49,62,10,83,101,99,116,105,111,110,58,32,0
        manual_L_str_388 = manual_rw + ($ - manual_initial)
        db 32,40,0
        manual_L_str_389 = manual_rw + ($ - manual_initial)
        db 41,60,66,82,62,85,112,100,97,116,101,100,58,32,0
        manual_L_str_390 = manual_rw + ($ - manual_initial)
        db 41,0
        manual_L_str_391 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,60,65,32,72,82,69,70,61,34,35,105,110,100,101,120,34,62,73,110,100,101,120,60,47,65,62,10,0
        manual_L_str_392 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,10,0
        manual_L_str_393 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,66,83,68,32,109,97,110,100,111,99,60,66,82,62,0
        manual_L_str_394 = manual_rw + ($ - manual_initial)
        db 46,46,0
        manual_L_str_395 = manual_rw + ($ - manual_initial)
        db 85,78,73,88,0
        manual_L_str_396 = manual_rw + ($ - manual_initial)
        db 65,84,38,97,109,112,59,84,32,83,121,115,116,101,109,0
        manual_L_str_397 = manual_rw + ($ - manual_initial)
        db 45,98,117,108,108,101,116,0
        manual_L_str_398 = manual_rw + ($ - manual_initial)
        db 45,101,110,117,109,0
        manual_L_str_399 = manual_rw + ($ - manual_initial)
        db 60,80,62,10,0
        manual_L_str_400 = manual_rw + ($ - manual_initial)
        db 60,80,62,10,0
        manual_L_str_401 = manual_rw + ($ - manual_initial)
        db 60,68,84,62,0
        manual_L_str_402 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        manual_L_str_403 = manual_rw + ($ - manual_initial)
        db 60,76,73,62,0
        manual_L_str_404 = manual_rw + ($ - manual_initial)
        db 60,68,68,62,0
        manual_L_str_405 = manual_rw + ($ - manual_initial)
        db 32,105,115,32,99,117,114,114,101,110,116,108,121,32,105,110,32,98,101,116,97,32,116,101,115,116,46,0
        manual_L_str_406 = manual_rw + ($ - manual_initial)
        db 66,83,68,32,0
        manual_L_str_407 = manual_rw + ($ - manual_initial)
        db 60,66,76,79,67,75,81,85,79,84,69,62,0
        manual_L_str_408 = manual_rw + ($ - manual_initial)
        db 60,47,66,76,79,67,75,81,85,79,84,69,62,0
        manual_L_str_409 = manual_rw + ($ - manual_initial)
        db 45,111,102,102,115,101,116,32,105,110,100,101,110,116,0
        manual_L_str_410 = manual_rw + ($ - manual_initial)
        db 60,66,76,79,67,75,81,85,79,84,69,62,10,0
        manual_L_str_411 = manual_rw + ($ - manual_initial)
        db 45,108,105,116,101,114,97,108,0
        manual_L_str_412 = manual_rw + ($ - manual_initial)
        db 45,117,110,102,105,108,108,101,100,0
        manual_L_str_413 = manual_rw + ($ - manual_initial)
        db 60,80,82,69,62,10,0
        manual_L_str_414 = manual_rw + ($ - manual_initial)
        db 60,47,80,82,69,62,10,0
        manual_L_str_415 = manual_rw + ($ - manual_initial)
        db 60,47,66,76,79,67,75,81,85,79,84,69,62,10,0
        manual_L_str_416 = manual_rw + ($ - manual_initial)
        db 60,80,62,0
        manual_L_str_417 = manual_rw + ($ - manual_initial)
        db 45,0
        manual_L_str_418 = manual_rw + ($ - manual_initial)
        db 60,80,62,10,0
        manual_L_str_419 = manual_rw + ($ - manual_initial)
        db 96,96,0
        manual_L_str_420 = manual_rw + ($ - manual_initial)
        db 39,39,0
        manual_L_str_421 = manual_rw + ($ - manual_initial)
        db 91,0
        manual_L_str_422 = manual_rw + ($ - manual_initial)
        db 93,0
        manual_L_str_423 = manual_rw + ($ - manual_initial)
        db 91,0
        manual_L_str_424 = manual_rw + ($ - manual_initial)
        db 93,0
        manual_L_str_425 = manual_rw + ($ - manual_initial)
        db 40,0
        manual_L_str_426 = manual_rw + ($ - manual_initial)
        db 41,0
        manual_L_str_427 = manual_rw + ($ - manual_initial)
        db 96,0
        manual_L_str_428 = manual_rw + ($ - manual_initial)
        db 39,0
        manual_L_str_429 = manual_rw + ($ - manual_initial)
        db 96,0
        manual_L_str_430 = manual_rw + ($ - manual_initial)
        db 39,0
        manual_L_str_431 = manual_rw + ($ - manual_initial)
        db 102,105,108,101,32,46,46,46,0
        manual_L_str_432 = manual_rw + ($ - manual_initial)
        db 32,45,32,0
        manual_L_str_433 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,0
        manual_L_str_434 = manual_rw + ($ - manual_initial)
        db 84,111,111,32,109,97,110,121,32,110,101,115,116,101,100,32,105,110,99,108,117,100,101,115,10,0
        manual_L_str_435 = manual_rw + ($ - manual_initial)
        db 77,105,115,115,105,110,103,32,105,110,99,108,117,100,101,32,112,97,116,104,10,0
        manual_L_str_436 = manual_rw + ($ - manual_initial)
        db 109,97,110,0
        manual_L_str_437 = manual_rw + ($ - manual_initial)
        db 109,97,110,0
        manual_L_str_438 = manual_rw + ($ - manual_initial)
        db 73,110,99,108,117,100,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,10,0
        manual_L_str_439 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,99,108,117,100,101,100,32,109,97,110,117,97,108,32,112,97,103,101,10,0
        manual_L_str_441 = manual_rw + ($ - manual_initial)
        db 83,104,111,114,116,32,114,101,97,100,10,0
        manual_L_str_442 = manual_rw + ($ - manual_initial)
        db 69,120,112,101,99,116,101,100,32,112,108,97,105,110,32,116,101,120,116,10,0
        manual_L_str_444 = manual_rw + ($ - manual_initial)
        db 82,101,97,100,32,102,97,105,108,101,100,10,0
        manual_L_str_445 = manual_rw + ($ - manual_initial)
        db 60,68,84,62,0
        manual_L_str_447 = manual_rw + ($ - manual_initial)
        db 60,68,76,32,67,79,77,80,65,67,84,62,10,0
        manual_L_str_448 = manual_rw + ($ - manual_initial)
        db 60,85,76,62,0
        manual_L_str_449 = manual_rw + ($ - manual_initial)
        db 60,79,76,62,0
        manual_L_str_451 = manual_rw + ($ - manual_initial)
        db 60,47,68,76,62,10,0
        manual_L_str_452 = manual_rw + ($ - manual_initial)
        db 60,47,85,76,62,0
        manual_L_str_453 = manual_rw + ($ - manual_initial)
        db 60,47,79,76,62,0
        manual_L_str_454 = manual_rw + ($ - manual_initial)
        db 60,68,76,32,67,79,77,80,65,67,84,62,60,68,84,62,60,68,68,62,0
        manual_L_str_455 = manual_rw + ($ - manual_initial)
        db 60,47,68,76,62,10,0
        manual_L_str_456 = manual_rw + ($ - manual_initial)
        db 60,47,68,76,62,10,0
        manual_L_str_457 = manual_rw + ($ - manual_initial)
        db 60,68,76,62,10,0
        manual_L_str_458 = manual_rw + ($ - manual_initial)
        db 60,68,84,62,60,65,32,72,82,69,70,61,34,35,37,115,34,62,37,115,60,47,65,62,60,68,68,62,10,0
        manual_L_str_459 = manual_rw + ($ - manual_initial)
        db 60,47,80,82,69,62,0
        manual_L_str_460 = manual_rw + ($ - manual_initial)
        db 10,84,125,0
        manual_L_str_461 = manual_rw + ($ - manual_initial)
        db 60,67,69,78,84,69,82,62,0
        manual_L_str_462 = manual_rw + ($ - manual_initial)
        db 60,84,65,66,76,69,32,66,79,82,68,69,82,62,60,84,82,62,60,84,68,62,0
        manual_L_str_463 = manual_rw + ($ - manual_initial)
        db 60,84,65,66,76,69,0
        manual_L_str_464 = manual_rw + ($ - manual_initial)
        db 32,66,79,82,68,69,82,0
        manual_L_str_465 = manual_rw + ($ - manual_initial)
        db 62,60,84,82,62,60,84,68,62,60,84,65,66,76,69,0
        manual_L_str_466 = manual_rw + ($ - manual_initial)
        db 32,87,73,68,84,72,61,49,48,48,37,0
        manual_L_str_467 = manual_rw + ($ - manual_initial)
        db 62,10,0
        manual_L_str_468 = manual_rw + ($ - manual_initial)
        db 60,84,82,32,86,65,76,73,71,78,61,116,111,112,62,0
        manual_L_str_469 = manual_rw + ($ - manual_initial)
        db 60,84,68,0
        manual_L_str_470 = manual_rw + ($ - manual_initial)
        db 32,65,76,73,71,78,61,114,105,103,104,116,0
        manual_L_str_471 = manual_rw + ($ - manual_initial)
        db 32,65,76,73,71,78,61,99,101,110,116,101,114,0
        manual_L_str_472 = manual_rw + ($ - manual_initial)
        db 32,86,65,76,73,71,78,61,99,101,110,116,101,114,0
        manual_L_str_473 = manual_rw + ($ - manual_initial)
        db 32,67,79,76,83,80,65,78,61,0
        manual_L_str_474 = manual_rw + ($ - manual_initial)
        db 37,100,0
        manual_L_str_475 = manual_rw + ($ - manual_initial)
        db 32,82,79,87,83,80,65,78,61,0
        manual_L_str_476 = manual_rw + ($ - manual_initial)
        db 37,100,0
        manual_L_str_477 = manual_rw + ($ - manual_initial)
        db 62,0
        manual_L_str_478 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,60,72,82,62,0
        manual_L_str_479 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,0
        manual_L_str_480 = manual_rw + ($ - manual_initial)
        db 38,110,98,115,112,59,0
        manual_L_str_481 = manual_rw + ($ - manual_initial)
        db 60,66,82,62,0
        manual_L_str_482 = manual_rw + ($ - manual_initial)
        db 60,47,84,68,62,0
        manual_L_str_483 = manual_rw + ($ - manual_initial)
        db 60,47,84,82,62,10,0
        manual_L_str_484 = manual_rw + ($ - manual_initial)
        db 60,47,84,65,66,76,69,62,0
        manual_L_str_485 = manual_rw + ($ - manual_initial)
        db 60,47,84,65,66,76,69,62,0
        manual_L_str_486 = manual_rw + ($ - manual_initial)
        db 60,47,84,65,66,76,69,62,0
        manual_L_str_487 = manual_rw + ($ - manual_initial)
        db 60,47,67,69,78,84,69,82,62,10,0
        manual_L_str_488 = manual_rw + ($ - manual_initial)
        db 10,0
        manual_L_str_489 = manual_rw + ($ - manual_initial)
        db 60,80,82,69,62,0
        manual_L_str_490 = manual_rw + ($ - manual_initial)
        db 99,101,110,116,101,114,0
        manual_L_str_491 = manual_rw + ($ - manual_initial)
        db 101,120,112,97,110,100,0
        manual_L_str_492 = manual_rw + ($ - manual_initial)
        db 98,111,120,0
        manual_L_str_493 = manual_rw + ($ - manual_initial)
        db 97,108,108,98,111,120,0
        manual_L_str_494 = manual_rw + ($ - manual_initial)
        db 100,111,117,98,108,101,98,111,120,0
        manual_L_str_495 = manual_rw + ($ - manual_initial)
        db 116,97,98,0
        manual_L_str_496 = manual_rw + ($ - manual_initial)
        db 108,105,110,101,115,105,122,101,0
        manual_L_str_497 = manual_rw + ($ - manual_initial)
        db 100,101,108,105,109,0
        manual_L_str_499 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,114,101,97,100,32,109,97,110,117,97,108,32,112,97,103,101,10,0
        manual_L_str_500 = manual_rw + ($ - manual_initial)
        db 60,47,80,82,69,62,0
        manual_L_str_501 = manual_rw + ($ - manual_initial)
        db 60,72,82,62,10,60,65,32,78,65,77,69,61,34,105,110,100,101,120,34,62,38,110,98,115,112,59,60,47,65,62,60,72,50,62,73,110,100,101,120,60,47,72,50,62,10,60,68,76,62,10,0
        manual_L_str_502 = manual_rw + ($ - manual_initial)
        db 37,115,0
        manual_L_str_503 = manual_rw + ($ - manual_initial)
        db 60,47,68,76,62,10,0
        manual_L_str_504 = manual_rw + ($ - manual_initial)
        db 60,47,68,76,62,10,0
        manual_L_str_505 = manual_rw + ($ - manual_initial)
        db 60,47,66,79,68,89,62,10,60,47,72,84,77,76,62,10,0
        manual_L_str_506 = manual_rw + ($ - manual_initial)
        db 73,110,118,97,108,105,100,32,109,97,110,117,97,108,32,112,97,103,101,10,0
        manual_L_str_507 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
        manual_L_str_508 = manual_rw + ($ - manual_initial)
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
        manual_L_str_509 = manual_rw + ($ - manual_initial)
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,111,117,116,112,117,116,10,0
manual_initial_end:
align 8
manual_constructors:
manual_constructors_end:
virtual at manual_bss
        align 1
manual_L_str_85:
        rb 1
        align 8
manual_output:
        dq 0
        align 8
chardef:
        dq 0
        align 8
strdef:
        dq 0
        align 8
intdef:
        dq 0
        align 8
defdef:
        dq 0
eqndelimopen:
        db 0
eqndelimclose:
        db 0
fieldsym:
        db 0
padsym:
        db 0
        align 8
buffer:
        dq 0
        align 4
buffpos:
        dd 0
        align 4
buffmax:
        dd 0
        align 4
scaninbuff:
        dd 0
        align 4
still_dd:
        dd 0
        align 4
curpos:
        dd 0
        align 4
current_font:
        dd 0
        align 4
current_size:
        dd 0
        align 1
manual_L_str_94:
        rb 1
        align 1
manual_L_str_99:
        rb 1
        align 1
manual_L_str_104:
        rb 1
        align 1
manual_L_str_109:
        rb 1
        align 4
asint:
        dd 0
        align 4
intresult:
        dd 0
        align 8
diagnostics:
        rb 40
        align 4
manidxlen:
        dd 0
        align 8
manidx:
        dq 0
        align 4
subs:
        dd 0
        align 4
mip:
        dd 0
        align 4
ifelseval:
        dd 0
        align 8
foundpages:
        dq 0
        align 16
args:
        rb 4096
        align 8
output_file:
        rb 40
        align 8
fname:
        dq 0
        align 8
idxfile:
        dq 0
        align 16
pool:
        rb 80
        align 8
used:
        rb 8
        align 8
capacity:
        rb 8
        align 8
heap_base:
        rb 8
        align 16
console:
        rb 512
        align 4
pending:
        rb 4
        align 1
manual_L_str_305:
        rb 1
        align 1
manual_L_str_306:
        rb 1
        align 8
argument:
        rb 8
        align 1
manual_L_str_307:
        rb 1
        align 1
manual_L_str_308:
        rb 1
        align 1
manual_L_str_309:
        rb 1
        align 1
manual_L_str_310:
        rb 1
        align 4
skip_escape:
        rb 1
        align 1
manual_L_str_312:
        rb 1
        align 1
manual_L_str_313:
        rb 1
        align 4
output_possible:
        rb 1
        align 4
no_newline_output:
        rb 1
        align 4
newline_for_fun:
        rb 4
        align 1
manual_L_str_315:
        rb 1
        align 1
manual_L_str_316:
        rb 1
        align 4
single_escape:
        rb 1
        align 1
charb:
        rb 3
        align 1
manual_L_str_322:
        rb 1
        align 16
sizebuf:
        rb 200
        align 16
outbuffer:
        rb 1024
        align 4
obp:
        rb 4
        align 4
out_length:
        rb 4
        align 4
scan_troff.depth:
        rb 4
        align 4
end_requested:
        rb 1
        align 4
mandoc_line:
        rb 1
        align 4
contained_tab:
        rb 1
        align 4
scan_request.mandoc_synopsis:
        rb 4
        align 4
scan_request.mandoc_command:
        rb 1
        align 4
scan_request.mandoc_bd_options:
        rb 4
        align 4
scan_request.inXo:
        rb 1
        align 8
scan_request.mandoc_name:
        rb 8
        align 4
scan_request.count:
        rb 4
        align 4
include_page.nesting:
        rb 4
        align 8
input_file:
        rb 40
        align 4
itemdepth:
        rb 4
        align 16
dl_set:
        rb 120
        align 1
manual_L_str_446:
        rb 1
        align 1
manual_L_str_450:
        rb 1
        align 1
manual_L_str_498:
        rb 1
align 16
manual_rw:
        rb manual_initial_end - manual_initial
assert $ <= 0x1007fc000
end virtual
