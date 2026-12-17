; Generated native x86-64 assembly.
bird_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[enabled], 131071
        call scan_disks
        xor ebx, ebx
        push 13
        pop r14
        push 118
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test rax, rax
        cmovle r15, rbx
        mov qword[hz], r15
        lea rbx, [footer]
        lea rsi, [bbench_L_str]
        mov rdi, rbx
        call append
        mov rdi, rax
        mov ecx, 1000000
        mov rax, r15
        xor edx, edx
        div rcx
        mov rsi, rax
        call num
        lea rsi, [bbench_L_str_1]
        mov rdi, rax
        call append
        mov r15, rax
        push 85
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 1048576
        cqo
        idiv rcx
        mov rdi, r15
        mov rsi, rax
        call num
        mov r15, rax
        push 9
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea rsi, [bbench_L_str_2]
        mov rdi, r15
        call append
        movzx esi, r14w
        mov rdi, rax
        call num
        lea rsi, [bbench_L_str_3]
        mov rdi, rax
        call append
        shr r14d, 16
        mov rdi, rax
        mov rsi, r14
        call num
        mov qword[status], rbx
        lea r13, [pixels]
bbench_LBB0_1:
        cmp byte[closing], 0
        jne bbench_LBB0_47
        xor edi, edi
        xor esi, esi
        mov edx, 455
        mov ecx, 282
        mov r8d, 15790320
        call box
        mov r15b, 82
        lea r14, [names]
        lea r8, [icons]
        xor r9d, r9d
        mov qword[rbp - 56], 0
bbench_LBB0_3:
        cmp r9, 3
        je bbench_LBB0_4
        lea rax, [left]
        mov ebx, dword[rax + 4*r9]
        cmp r9, 1
        mov eax, 3092
        mov ecx, 2955
        cmove eax, ecx
        test r9, r9
        mov ecx, 2797
        cmove eax, ecx
        xor ecx, ecx
bbench_LBB0_11:
        cmp rcx, 1024
        je bbench_LBB0_12
        mov edx, dword[r8 + 4*rcx]
        mov esi, ecx
        shr esi, 5
        imul esi, esi, 455
        mov edi, ecx
        and edi, 31
        add edi, eax
        add edi, esi
        mov dword[r13 + 4*rdi], edx
        inc rcx
        jmp bbench_LBB0_11
bbench_LBB0_12:
        mov qword[rbp - 72], r8
        xor edx, edx
        cmp r9, 2
        setne dl
        mov r12d, 140
        push 116
        pop rax
        cmove r12d, eax
        shl edx, 5
        or edx, 31
        imul r13d, r9d, 6
        lea rax, [sections]
        mov qword[rbp - 64], r9
        mov rax, qword[rax + 8*r9]
        mov ecx, r13d
        shl edx, cl
        mov edi, ebx
        push 52
        pop rsi
        mov rcx, rax
        call check_box
        lea edi, [rbx - 1]
        push 74
        pop rsi
        mov edx, r12d
        push 2
        pop rcx
        mov r8d, 12895428
        call box
        cmp r13d, 11
        push 11
        pop rax
        cmovae r13d, eax
        add r13d, 6
        mov byte[rbp - 41], r15b
        mov qword[rbp - 80], r14
        mov r12, qword[rbp - 56]
bbench_LBB0_13:
        movzx eax, r12b
        mov cl, 6
        div cl
        cmp r12, r13
        jae bbench_LBB0_14
        movzx eax, al
        imul eax, eax, 124
        add al, r15b
        movzx esi, al
        push 1
        pop rdx
        mov ecx, r12d
        shl edx, cl
        mov rcx, qword[r14]
        mov edi, ebx
        call check_box
        inc r12
        add r14, 8
        add r15b, 22
        jmp bbench_LBB0_13
bbench_LBB0_14:
        mov r9, qword[rbp - 64]
        inc r9
        add qword[rbp - 56], 6
        mov r8, qword[rbp - 72]
        add r8, 4096
        mov r14, qword[rbp - 80]
        add r14, 48
        mov r15b, byte[rbp - 41]
        add r15b, -124
        lea r13, [pixels]
        jmp bbench_LBB0_3
bbench_LBB0_4:
        mov edi, 328
        mov esi, 192
        push 112
        pop rdx
        push 22
        pop rcx
        mov r8d, 16777215
        call box
        mov edi, 332
        mov esi, 195
        mov edx, 1184274
        lea rcx, [root]
        call draw_text
        mov edi, 424
        mov esi, 195
        mov edx, 1184274
        lea rcx, [bbench_L_str_7]
        call draw_text
        push 16
        pop rbx
        mov edi, ebx
        lea rsi, [bbench_L_str_8]
        xor edx, edx
        call flat
        push 95
        pop rdi
        lea rsi, [bbench_L_str_9]
        xor edx, edx
        call flat
        mov edi, 369
        lea rsi, [bbench_L_str_10]
        push 1
        pop rdx
        call flat
        xor edi, edi
        mov esi, 257
        mov edx, 455
        push 2
        pop rcx
        mov r8d, 12895428
        call box
        mov rcx, qword[status]
        mov edi, ebx
        mov esi, 263
        mov edx, 1184274
        call draw_text
        cmp byte[menu], 1
        jne bbench_LBB0_16
        xor r14d, r14d
        xor ebx, ebx
bbench_LBB0_6:
        cmp ebx, 14
        je bbench_LBB0_16
        mov eax, dword[available]
        bt eax, ebx
        jae bbench_LBB0_9
        lea r15, [rbp - 90]
        mov rdi, r15
        mov esi, ebx
        call volume_name
        imul r12d, r14d, 19
        cmp ebx, dword[target]
        mov r8d, 16777215
        mov eax, 4886754
        cmove r8d, eax
        mov edi, 326
        mov esi, r12d
        push 116
        pop rdx
        push 19
        pop rcx
        call box
        inc r12d
        mov edi, 334
        mov esi, r12d
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        inc r14d
bbench_LBB0_9:
        inc ebx
        jmp bbench_LBB0_6
bbench_LBB0_16:
        mov edi, 455
        mov esi, 282
        call present
        mov esi, 2067
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne bbench_LBB0_47
        test bl, 1
        je bbench_LBB0_24
        call key_event
        shr eax, 8
        cmp eax, 1
        jne bbench_LBB0_21
        cmp byte[menu], 1
        jne bbench_LBB0_47
        mov byte[menu], 0
        jmp bbench_LBB0_24
bbench_LBB0_21:
        cmp eax, 28
        jne bbench_LBB0_24
        test byte[menu], 1
        jne bbench_LBB0_24
        call run_selected
bbench_LBB0_24:
        test bl, 2
        je bbench_LBB0_1
        call click_event
        cmp eax, -1
        je bbench_LBB0_1
        movzx ecx, ax
        shr eax, 16
        cmp byte[menu], 1
        jne bbench_LBB0_34
        mov byte[menu], 0
        add ecx, -326
        cmp ecx, 115
        ja bbench_LBB0_1
        mov ecx, dword[available]
        xor esi, esi
        xor edx, edx
        mov di, 19
        div di
        movzx eax, ax
        xor edx, edx
bbench_LBB0_29:
        cmp esi, 14
        je bbench_LBB0_1
        bt ecx, esi
        jae bbench_LBB0_33
        cmp edx, eax
        je bbench_LBB0_49
        inc edx
bbench_LBB0_33:
        inc esi
        jmp bbench_LBB0_29
bbench_LBB0_34:
        lea edx, [rax - 220]
        cmp edx, 23
        ja bbench_LBB0_39
        lea eax, [rcx - 16]
        cmp eax, 70
        setae dl
        lea eax, [rcx - 95]
        cmp eax, 70
        setae sil
        test dl, sil
        jne bbench_LBB0_37
        cmp eax, 70
        mov eax, 131071
        mov ecx, 0
        cmovb eax, ecx
        mov dword[enabled], eax
        jmp bbench_LBB0_1
bbench_LBB0_39:
        lea edx, [rcx - 440]
        cmp edx, -424
        jb bbench_LBB0_1
        cmp ecx, 328
        push 2
        pop rdx
        sbb edx, 0
        cmp ecx, 170
        mov ecx, 0
        cmovb edx, ecx
        lea ecx, [rax - 50]
        cmp ecx, 23
        ja bbench_LBB0_42
        xor eax, eax
        cmp edx, 2
        setne al
        shl eax, 5
        or eax, 31
        imul ecx, edx, 6
        shl eax, cl
        mov ecx, dword[enabled]
        mov edx, ecx
        mov esi, eax
        not esi
        and esi, ecx
        not ecx
        or edx, eax
        test eax, ecx
        cmovne esi, edx
        mov dword[enabled], esi
        jmp bbench_LBB0_1
bbench_LBB0_37:
        add ecx, -369
        cmp ecx, 69
        ja bbench_LBB0_1
        call run_selected
        jmp bbench_LBB0_1
bbench_LBB0_49:
        mov dword[target], esi
        lea rdi, [root]
        call volume_name
        jmp bbench_LBB0_1
bbench_LBB0_42:
        cmp edx, 2
        sete cl
        lea esi, [rax - 192]
        cmp esi, 22
        setb sil
        and sil, cl
        cmp sil, 1
        jne bbench_LBB0_44
        call scan_disks
        mov byte[menu], 1
        jmp bbench_LBB0_1
bbench_LBB0_44:
        add eax, -80
        cmp eax, 131
        ja bbench_LBB0_1
        imul edx, edx, 6
        movzx eax, al
        mov cl, 22
        div cl
        movzx ecx, al
        add ecx, edx
        cmp ecx, 16
        ja bbench_LBB0_1
        push 1
        pop rax
        shl eax, cl
        xor dword[enabled], eax
        jmp bbench_LBB0_1
bbench_LBB0_47:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scan_disks:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call media_generation
        mov qword[media], rax
        call volume_mask
        mov ebx, eax
        and ebx, 15
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shl eax, 4
        and eax, 16368
        or eax, ebx
        mov dword[available], eax
        mov esi, dword[target]
        bt eax, esi
        jb bbench_LBB1_2
        and dword[target], 0
        xor esi, esi
bbench_LBB1_2:
        lea rdi, [root]
        add rsp, 8
        pop rbx
        pop rbp
        jmp volume_name
num:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        pop rbp
        jmp decimal_digits
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
bbench_LBB3_1:
        mov cl, byte[rsi]
        test cl, cl
        je bbench_LBB3_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp bbench_LBB3_1
bbench_LBB3_3:
        mov byte[rax], 0
        pop rbp
        ret
        align 16
bbench_LCPI4_0:
        dd 0x3f800000
        dd 0x3f8ccccd
        dd 0x3f99999a
        dd 0x3fa66666
bbench_LCPI4_1:
        dd 0x3f80007f
        dd 0x3f80007f
        dd 0x3f80007f
        dd 0x3f80007f
bbench_LCPI4_2:
        dd 0x3f7ffeff
        dd 0x3f7ffeff
        dd 0x3f7ffeff
        dd 0x3f7ffeff
bbench_LCPI4_3:
        dd 0xbf7ffeff
        dd 0xbf7ffeff
        dd 0xbf7ffeff
        dd 0xbf7ffeff
bbench_LCPI4_4:
        dd 19088743
        dd 2882400001
        dd 2654435769
        dd 305419896
bbench_LCPI4_5:
        dd 252645135
        dd 1515870810
        dd 869020620
        dd 1437226410
run_selected:
        cmp dword[enabled], 0
        je bbench_LBB4_180
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        call media_generation
        cmp rax, qword[media]
        jne bbench_LBB4_2
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 4194304
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bbench_LBB4_4
        mov qword[a], rax
        mov rcx, rax
        add rcx, 2097152
        mov qword[b], rcx
        xor ecx, ecx
bbench_LBB4_6:
        cmp rcx, 2097152
        je bbench_LBB4_7
        mov dword[rax + rcx], ecx
        add rcx, 4
        jmp bbench_LBB4_6
bbench_LBB4_2:
        call scan_disks
        lea rax, [bbench_L_str_31]
        jmp bbench_LBB4_178
bbench_LBB4_7:
        mov byte[stop], 0
        xor eax, eax
        lea rcx, [rates]
        mov edx, dword[enabled]
        xor esi, esi
bbench_LBB4_8:
        cmp rax, 17
        je bbench_LBB4_9
        and qword[rcx], 0
        bt edx, eax
        adc esi, 0
        inc rax
        add rcx, 8
        jmp bbench_LBB4_8
bbench_LBB4_9:
        push 13
        pop rdi
        mov dword[rbp - 116], esi
        push 99
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        mov r8, rdx
        call native_call
        mov edx, dword[rbp - 116]
        mov eax, edx
        mov qword[rbp - 160], rax
        mov al, byte[stop]
        lea rcx, [names]
        mov qword[rbp - 112], rcx
        lea rcx, [rates]
        mov qword[rbp - 128], rcx
        xor r12d, r12d
        mov dword[rbp - 76], 0
        mov dword[rbp - 120], 0
bbench_LBB4_10:
        cmp r12, 16
        ja bbench_LBB4_12
        test al, 1
        jne bbench_LBB4_12
        mov eax, dword[enabled]
        bt eax, r12d
        jae bbench_LBB4_15
        mov ecx, r12d
        mov qword[rbp - 104], rcx
        lea r15, [rbp - 224]
        mov rdi, r15
        mov r14d, edx
        lea rsi, [bbench_L_str_33]
        call append
        lea rcx, [names]
        mov rsi, qword[rcx + 8*r12]
        mov rdi, rax
        call append
        mov rdi, rax
        lea rsi, [bbench_L_str_34]
        call append
        mov ecx, dword[rbp - 120]
        inc ecx
        mov dword[rbp - 120], ecx
        movsxd rbx, ecx
        mov rdi, rax
        mov rsi, rbx
        call num
        mov rdi, rax
        lea rsi, [bbench_L_str_6]
        call append
        mov rdi, rax
        mov rsi, qword[rbp - 160]
        call num
        mov rdi, rax
        lea rsi, [bbench_L_str_35]
        call append
        xor edi, edi
        xor esi, esi
        mov edx, 455
        mov ecx, 282
        mov r8d, 15790320
        call box
        mov qword[rbp - 88], r12
        push 16
        pop r12
        mov edi, r12d
        push 12
        pop r13
        mov esi, r13d
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        mov edi, r12d
        mov esi, 134
        mov edx, 423
        mov ecx, r13d
        mov r8d, 14079702
        call box
        imul eax, ebx, 423
        cdq
        idiv r14d
        mov edi, r12d
        mov r12, qword[rbp - 88]
        mov esi, 134
        mov edx, eax
        mov ecx, r13d
        mov r8d, 4886754
        call box
        mov edi, 156
        mov esi, 166
        mov edx, 1184274
        lea rcx, [bbench_L_str_36]
        call draw_text
        mov edi, 455
        mov esi, 282
        call present
        cmp r12, 11
        ja bbench_LBB4_91
        cmp r12, 3
        mov rbx, qword[rbp - 104]
        jne bbench_LBB4_23
        mov rcx, qword[b]
        xor eax, eax
bbench_LBB4_19:
        cmp rax, 524288
        je bbench_LBB4_20
        mov dword[rcx + 4*rax], eax
        inc rax
        jmp bbench_LBB4_19
bbench_LBB4_15:
        xor eax, eax
        jmp bbench_LBB4_134
bbench_LBB4_91:
        cmp dword[rbp - 76], 0
        je bbench_LBB4_92
        jg bbench_LBB4_101
        jmp bbench_LBB4_133
bbench_LBB4_20:
        mov esi, 439041101
        mov edi, 524287
        mov r8d, 524287
bbench_LBB4_21:
        sub r8, 1
        jb bbench_LBB4_23
        imul esi, esi, 1103515245
        add esi, 12345
        mov eax, esi
        shr eax, 8
        xor edx, edx
        div edi
        mov eax, dword[rcx + 4*rdi]
        mov r9d, dword[rcx + 4*rdx]
        mov dword[rcx + 4*rdi], r9d
        mov dword[rcx + 4*rdx], eax
        mov rdi, r8
        jmp bbench_LBB4_21
bbench_LBB4_23:
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        cmp r12, 2
        sete cl
        inc rcx
        cmp r12, 9
        mov esi, 1000000
        mov edx, 1048576
        cmove rsi, rdx
        mov edi, 109200
        mov edx, 436800
        cmove rdi, rdx
        lea edx, [rbx - 6]
        cmp edx, 4
        push 1
        pop rdx
        cmovae rsi, rdx
        mov qword[rbp - 152], rsi
        mov qword[rbp - 136], rax
        cmovae rdi, rcx
        mov qword[rbp - 144], rdi
        cmp r12, 7
        jne bbench_LBB4_27
        mov eax, 19110
        xor ecx, ecx
bbench_LBB4_25:
        cmp rax, 128310
        je bbench_LBB4_27
        mov edx, ecx
        and edx, 16777215
        lea rsi, [pixels]
        mov dword[rsi + 4*rax], edx
        inc rax
        add ecx, 197121
        jmp bbench_LBB4_25
bbench_LBB4_27:
        call clock_ns
        mov r15, rax
        mov rax, qword[rbp - 136]
        add eax, 2752512
        mov qword[rbp - 136], rax
        mov qword[rbp - 72], r15
        xor r14d, r14d
bbench_LBB4_28:
        cmp r12, 5
        mov qword[rbp - 56], r15
        ja bbench_LBB4_61
        test ebx, ebx
        je bbench_LBB4_37
        cmp ebx, 4
        je bbench_LBB4_49
        cmp ebx, 2
        je bbench_LBB4_42
        cmp ebx, 3
        mov qword[rbp - 48], r14
        je bbench_LBB4_43
        cmp ebx, 1
        jne bbench_LBB4_57
        mov eax, 62500
        movaps xmm0, dqword[bbench_LCPI4_0]
bbench_LBB4_35:
        sub eax, 1
        jb bbench_LBB4_36
        mulps xmm0, dqword[bbench_LCPI4_1]
        movaps xmm1, dqword[bbench_LCPI4_2]
        addps xmm0, xmm1
        mulps xmm0, xmm1
        addps xmm0, dqword[bbench_LCPI4_3]
        jmp bbench_LBB4_35
bbench_LBB4_61:
        imul ecx, r14d, 1193047
        mov qword[rbp - 96], rcx
        mov r13d, ecx
        and r13d, 16777215
        cmp ebx, 6
        jb bbench_LBB4_77
        je bbench_LBB4_70
        cmp ebx, 8
        je bbench_LBB4_72
        cmp ebx, 9
        je bbench_LBB4_76
        cmp ebx, 10
        je bbench_LBB4_82
        cmp ebx, 11
        jne bbench_LBB4_71
        mov qword[rbp - 48], r14
        mov r14w, 42
        xor ebx, ebx
        xor r12d, r12d
        xor r15d, r15d
bbench_LBB4_68:
        mov eax, r12d
        xor edx, edx
        mov cx, 225
        div cx
        cmp r15d, 50
        je bbench_LBB4_46
        imul eax, eax, 225
        mov ecx, r14d
        sub ecx, eax
        lea edi, [rbx - 295]
        cmp r15d, 27
        cmovb edi, ebx
        movzx esi, cx
        mov edx, r13d
        lea rcx, [bbench_L_str_38]
        call draw_text
        inc r15d
        add r14d, 17
        add r12d, 17
        add ebx, 11
        jmp bbench_LBB4_68
bbench_LBB4_49:
        mov qword[rbp - 48], r14
        mov rdx, qword[b]
        mov ecx, 262144
        xor eax, eax
        mov rdi, rdx
        rep stosd
        push 5
        pop rax
        push 2
        pop rcx
        push 4
        pop rsi
bbench_LBB4_50:
        cmp rcx, 1000
        je bbench_LBB4_51
        cmp byte[rdx + rcx], 0
        je bbench_LBB4_53
bbench_LBB4_56:
        inc rcx
        add esi, eax
        add rax, 2
        jmp bbench_LBB4_50
bbench_LBB4_53:
        mov edi, esi
bbench_LBB4_54:
        cmp rdi, 999999
        ja bbench_LBB4_56
        mov byte[rdx + rdi], 1
        add rdi, rcx
        jmp bbench_LBB4_54
bbench_LBB4_51:
        movzx eax, byte[rdx + 999999]
bbench_LBB4_59:
        mov dword[sink], eax
        jmp bbench_LBB4_46
bbench_LBB4_43:
        xor edx, edx
        mov eax, 250000
        mov rcx, qword[b]
bbench_LBB4_44:
        sub eax, 1
        jb bbench_LBB4_45
        mov edx, edx
        mov edx, dword[rcx + 4*rdx]
        mov edx, dword[rcx + 4*rdx]
        mov edx, dword[rcx + 4*rdx]
        mov edx, dword[rcx + 4*rdx]
        jmp bbench_LBB4_44
bbench_LBB4_45:
        mov dword[sink], edx
        jmp bbench_LBB4_46
bbench_LBB4_42:
        mov rdi, qword[b]
        mov rsi, qword[a]
        call copy_forward
        jmp bbench_LBB4_77
bbench_LBB4_57:
        mov eax, -2128831035
        mov rcx, qword[a]
        xor edx, edx
bbench_LBB4_58:
        cmp rdx, 1048576
        je bbench_LBB4_59
        movzx esi, byte[rcx + rdx]
        xor eax, esi
        imul eax, eax, 16777619
        inc rdx
        jmp bbench_LBB4_58
bbench_LBB4_36:
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 85
        addss xmm1, xmm0
        movaps xmm2, xmm0
        unpckhpd xmm2, xmm0
        addss xmm2, xmm1
        shufps xmm0, xmm0, 255
        addss xmm0, xmm2
        movss dword[fsink], xmm0
        jmp bbench_LBB4_46
bbench_LBB4_37:
        mov eax, ebx
        movdqa xmm0, dqword[bbench_LCPI4_4]
bbench_LBB4_38:
        cmp eax, 50000
        je bbench_LBB4_39
        movd xmm1, eax
        pshufd xmm1, xmm1, 0
        paddd xmm0, xmm1
        pxor xmm0, dqword[bbench_LCPI4_5]
        movdqa xmm2, xmm0
        paddd xmm2, xmm0
        paddd xmm2, xmm0
        psubd xmm2, xmm1
        paddd xmm2, xmm2
        inc eax
        movdqa xmm0, xmm2
        jmp bbench_LBB4_38
bbench_LBB4_39:
        mov qword[rbp - 48], r14
        pshufd xmm1, xmm0, 238
        pxor xmm1, xmm0
        pshufd xmm0, xmm1, 85
        pxor xmm0, xmm1
        movd dword[sink], xmm0
bbench_LBB4_46:
        mov rbx, qword[rbp - 104]
        cmp ebx, 9
        mov r12, qword[rbp - 88]
        mov r14, qword[rbp - 48]
        ja bbench_LBB4_71
        mov eax, 831
        bt eax, ebx
        jae bbench_LBB4_71
        jmp bbench_LBB4_77
bbench_LBB4_70:
        xor edi, edi
        push 42
        pop rsi
        mov edx, 455
        mov ecx, 240
        mov r8d, r13d
        call box
bbench_LBB4_71:
        mov edi, 455
        mov esi, 282
        call present
        jmp bbench_LBB4_77
bbench_LBB4_72:
        mov qword[rbp - 48], r14
        push -8
        pop rbx
        xor edx, edx
        mov rax, qword[rbp - 136]
        mov r14d, eax
bbench_LBB4_73:
        add rbx, 8
        cmp rbx, 239
        ja bbench_LBB4_46
        lea r15, [rdx + 14560]
        add rdx, qword[b]
        movsxd rcx, r14d
        add r14d, 524288
        mov r8d, 524743
        push 13
        pop rdi
        push 112
        pop rsi
        call native_call
        mov rdx, r15
        cmp rax, 14560
        je bbench_LBB4_73
        jmp bbench_LBB4_75
bbench_LBB4_76:
        lea rdi, [pixels+76440]
        mov esi, r13d
        call surface_store
bbench_LBB4_77:
        inc r14
        call clock_ns
        mov rsi, rax
        sub rsi, qword[rbp - 72]
        cmp rsi, 999999999
        ja bbench_LBB4_89
        mov r15, rax
        xor edx, edx
        mov esi, 10000000
        div rsi
        mov rcx, rax
        mov rax, qword[rbp - 56]
        xor edx, edx
        div rsi
        cmp rcx, rax
        je bbench_LBB4_80
        call poll_stop
bbench_LBB4_80:
        cmp byte[stop], 0
        je bbench_LBB4_28
        jmp bbench_LBB4_81
bbench_LBB4_82:
        mov qword[rbp - 48], r14
        xor r10d, r10d
bbench_LBB4_83:
        cmp r10d, 1000
        je bbench_LBB4_46
        imul eax, r10d, 7
        xor edx, edx
        mov cx, 455
        div cx
        movzx r8d, dx
        imul eax, r10d, 13
        xor edx, edx
        mov si, 240
        div si
        movzx edi, dx
        imul eax, r10d, 29
        xor edx, edx
        div cx
        movzx r9d, dx
        imul eax, r10d, 23
        xor edx, edx
        div si
        movzx eax, dx
        mov rcx, qword[rbp - 96]
        mov qword[rbp - 64], r10
        lea edx, [r10 + rcx]
        and edx, 16777215
        cmp r8w, r9w
        mov r13d, 0
        adc r13d, -1
        or r13d, 1
        cmp di, ax
        mov r11d, 0
        adc r11d, -1
        or r11d, 1
        mov ebx, r9d
        sub ebx, r8d
        imul ebx, r13d
        mov r14d, edi
        sub r14d, eax
        imul r14d, r11d
        lea r15d, [r14 + rbx]
bbench_LBB4_85:
        imul r12d, edi, 455
        add r12d, r8d
        add r12d, 19110
        movsxd r12, r12d
        lea rcx, [pixels]
        mov dword[rcx + 4*r12], edx
        cmp edi, eax
        jne bbench_LBB4_87
        cmp r8d, r9d
        je bbench_LBB4_88
bbench_LBB4_87:
        lea r12d, [r15 + r15]
        cmp r12d, r14d
        mov ecx, r14d
        mov esi, 0
        cmovl ecx, esi
        mov r10d, r13d
        cmovl r10d, esi
        add ecx, r15d
        add r10d, r8d
        cmp r12d, ebx
        mov r8d, r11d
        cmovg r8d, esi
        mov r15d, ebx
        cmovg r15d, esi
        add edi, r8d
        add r15d, ecx
        mov r8d, r10d
        jmp bbench_LBB4_85
bbench_LBB4_88:
        mov r10, qword[rbp - 64]
        inc r10d
        jmp bbench_LBB4_83
bbench_LBB4_89:
        cmp byte[stop], 0
        jne bbench_LBB4_81
        imul r14, qword[rbp - 144]
        mov rdi, r14
        mov rdx, qword[rbp - 152]
        call rate_per_second
        mov r14, rax
        jmp bbench_LBB4_132
bbench_LBB4_92:
        lea rdi, [scratch]
        lea rsi, [root]
        call append
        mov rdi, rax
        lea rsi, [bbench_L_str_39]
        call append
        mov rbx, rax
        xor r14d, r14d
bbench_LBB4_93:
        cmp r14, 8
        je bbench_LBB4_94
        call clock_ticks
        mov rsi, rax
        add rax, r14
        xor edx, edx
        mov ecx, 1000000
        div rcx
        imul rax, rax, 1000000
        sub rsi, rax
        add rsi, r14
        mov rdi, rbx
        call num
        push 1
        pop rdi
        lea rsi, [scratch]
        call change
        inc r14
        test rax, rax
        jne bbench_LBB4_93
        lea rdi, [test_file]
        lea rsi, [scratch]
        call append
        mov rdi, rax
        lea rsi, [bbench_L_str_40]
        call append
        lea rbx, [paths]
        xor r14d, r14d
bbench_LBB4_97:
        cmp r14, 20
        je bbench_LBB4_98
        mov rdi, rbx
        lea rsi, [scratch]
        call append
        cmp r14, 10
        lea rsi, [bbench_L_str_42]
        lea rcx, [bbench_L_str_41]
        cmovb rsi, rcx
        mov rdi, rax
        call append
        mov rdi, rax
        mov rsi, r14
        call num
        inc r14
        add rbx, 52
        jmp bbench_LBB4_97
bbench_LBB4_75:
        xor r14d, r14d
        mov r12, qword[rbp - 88]
        jmp bbench_LBB4_132
bbench_LBB4_94:
        push -1
        pop rax
        mov dword[rbp - 76], eax
        jmp bbench_LBB4_133
bbench_LBB4_98:
        push 1
        pop rax
        mov dword[rbp - 76], eax
bbench_LBB4_101:
        mov rbx, qword[rbp - 104]
        mov eax, ebx
        and eax, 30
        and ebx, 29
        mov dword[rbp - 56], eax
        cmp eax, 14
        mov ecx, 2097152
        mov eax, 4096
        cmove rcx, rax
        mov qword[rbp - 72], rcx
        push -1
        pop rax
        cmp r12, 16
        jne bbench_LBB4_102
bbench_LBB4_109:
        mov qword[rbp - 48], rax
        mov qword[rbp - 104], rbx
        mov r14d, 305419896
        call clock_ns
        mov qword[rbp - 96], rax
        xor r15d, r15d
bbench_LBB4_110:
        imul r14d, r14d, 1103515245
        add r14d, 12345
        mov ebx, r14d
        shl ebx, 4
        and ebx, 8384512
        cmp dword[rbp - 56], 14
        mov eax, 0
        cmovne ebx, eax
        cmp r12, 16
        mov dword[rbp - 64], r14d
        jne bbench_LBB4_120
        lea r14, [paths-52]
        lea rbx, [paths]
        xor r12d, r12d
bbench_LBB4_112:
        cmp r12, 20
        je bbench_LBB4_113
        xor eax, eax
        cmp r12, 10
        setb al
        lea edi, [4*rax + 1]
        mov rsi, rbx
        call change
        test rax, rax
        jne bbench_LBB4_115
        inc r12
        add rbx, 52
        add r14, 52
        jmp bbench_LBB4_112
bbench_LBB4_120:
        cmp dword[rbp - 104], 13
        jne bbench_LBB4_123
        push 7
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14d, 0
        cmp rax, rbx
        jne bbench_LBB4_128
        mov rdx, qword[b]
        push 5
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rbx, qword[rbp - 72]
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        mov r14d, 0
        cmp rax, rbx
        jne bbench_LBB4_128
        jmp bbench_LBB4_124
bbench_LBB4_113:
        push 1
        pop rbx
        jmp bbench_LBB4_116
bbench_LBB4_123:
        mov rdx, qword[a]
        mov r8, qword[media]
        push 18
        pop rdi
        lea rsi, [test_file]
        mov rcx, qword[rbp - 72]
        mov r9, rbx
        call guarded
        test rax, rax
        jne bbench_LBB4_119
        jmp bbench_LBB4_124
bbench_LBB4_115:
        xor ebx, ebx
        jmp bbench_LBB4_116
bbench_LBB4_117:
        lea r13, [r12 - 1]
        cmp r12, 11
        push 15
        pop rdi
        push 2
        pop rax
        cmovb edi, eax
        mov rsi, r14
        call change
        test rax, rax
        mov eax, 0
        cmovne ebx, eax
        add r14, -52
        mov r12, r13
bbench_LBB4_116:
        test r12, r12
        jg bbench_LBB4_117
        test ebx, ebx
        mov r12, qword[rbp - 88]
        je bbench_LBB4_119
bbench_LBB4_124:
        inc r15
        call clock_ns
        mov rbx, rax
        call poll_stop
        mov al, byte[stop]
        sub rbx, qword[rbp - 96]
        test al, al
        mov r14d, dword[rbp - 64]
        jne bbench_LBB4_126
        cmp rbx, 1000000000
        jb bbench_LBB4_110
bbench_LBB4_126:
        test al, al
        je bbench_LBB4_127
bbench_LBB4_119:
        xor r14d, r14d
        jmp bbench_LBB4_128
bbench_LBB4_102:
        push 5
        pop rdi
        lea rsi, [test_file]
        call change
        test rax, rax
        jne bbench_LBB4_81
        mov r15, rbx
        xor eax, eax
        cmp dword[rbp - 56], 14
        sete al
        imul ebx, eax, 6291456
        add rbx, 4194304
        xor r9d, r9d
bbench_LBB4_104:
        lea r14, [r9 + 2097152]
        cmp rbx, r14
        je bbench_LBB4_107
        mov rdx, qword[a]
        mov r8, qword[media]
        mov ecx, 2097152
        push 18
        pop rdi
        lea rsi, [test_file]
        call guarded
        mov r9, r14
        test rax, rax
        je bbench_LBB4_104
        xor r14d, r14d
        jmp bbench_LBB4_130
bbench_LBB4_127:
        cmp r12, 16
        push 40
        pop rax
        mov rcx, qword[rbp - 72]
        cmove rcx, rax
        mov edx, 1048576
        push 1
        pop rax
        cmove rdx, rax
        imul r15, rcx
        mov rdi, r15
        mov rsi, rbx
        call rate_per_second
        mov r14, rax
bbench_LBB4_128:
        mov rsi, qword[rbp - 48]
        test rsi, rsi
        js bbench_LBB4_130
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
bbench_LBB4_130:
        cmp r12, 16
        je bbench_LBB4_132
        push 2
        pop rdi
        lea rsi, [test_file]
        call change
        test rax, rax
        je bbench_LBB4_132
bbench_LBB4_81:
        xor r14d, r14d
bbench_LBB4_132:
        lea rax, [rates]
        mov qword[rax + 8*r12], r14
bbench_LBB4_133:
        call poll_stop
        mov al, byte[stop]
        mov edx, dword[rbp - 116]
bbench_LBB4_134:
        inc r12
        jmp bbench_LBB4_10
bbench_LBB4_107:
        push -1
        pop rax
        mov rbx, r15
        cmp ebx, 13
        jne bbench_LBB4_109
        push 4
        pop rdi
        lea rsi, [test_file]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14d, 0
        test rax, rax
        jns bbench_LBB4_109
        jmp bbench_LBB4_130
bbench_LBB4_12:
        cmp dword[rbp - 76], 1
        jne bbench_LBB4_13
        lea rsi, [scratch]
        push 15
        pop rdi
        call change
        test rax, rax
        setne al
        mov dword[rbp - 88], eax
        jmp bbench_LBB4_136
bbench_LBB4_4:
        lea rax, [bbench_L_str_32]
        jmp bbench_LBB4_178
bbench_LBB4_13:
        mov dword[rbp - 88], 0
bbench_LBB4_136:
        push 13
        pop rbx
        push 99
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 57
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[b], 0
        and qword[a], 0
        lea rax, [footer]
        mov qword[status], rax
        cmp byte[stop], 0
        jne bbench_LBB4_176
        lea rdi, [html]
        lea rsi, [bbench_L_str_43]
        call append
        lea rsi, [footer]
        mov rdi, rax
        call append
        lea rsi, [bbench_L_str_44]
        mov rdi, rax
        call append
        mov r12, rax
        mov qword[rbp - 56], 0
        mov r14d, dword[enabled]
        xor ebx, ebx
        xor r15d, r15d
        mov dword[rbp - 96], r14d
bbench_LBB4_138:
        cmp rbx, 3
        je bbench_LBB4_139
        xor eax, eax
        cmp rbx, 2
        setne al
        shl eax, 5
        or eax, 31
        imul ecx, ebx, 6
        mov r13, rcx
        shl eax, cl
        test eax, r14d
        je bbench_LBB4_154
        mov rdi, r12
        lea rsi, [bbench_L_str_45]
        call append
        lea rcx, [sections]
        mov rsi, qword[rcx + 8*rbx]
        mov rdi, rax
        call append
        cmp rbx, 2
        mov qword[rbp - 48], r15
        jne bbench_LBB4_151
        mov rdi, rax
        lea rsi, [bbench_L_str_46]
        call append
        mov rdi, rax
        lea rsi, [root]
        call append
bbench_LBB4_151:
        mov rdi, rax
        lea rsi, [bbench_L_str_47]
        call append
        mov r15, rax
        mov qword[rbp - 72], rbx
        mov edi, ebx
        call geometric
        mov rdi, r15
        mov rsi, rax
        call num
        mov rdi, rax
        lea rsi, [bbench_L_str_48]
        call append
        cmp r13d, 11
        push 11
        pop rcx
        cmovae r13d, ecx
        mov r12, rax
        add r13d, 6
        mov qword[rbp - 64], r13
        xor ebx, ebx
        mov r15, qword[rbp - 48]
bbench_LBB4_152:
        cmp r15, qword[rbp - 64]
        jae bbench_LBB4_153
        bt r14d, r15d
        jae bbench_LBB4_160
        mov rax, qword[rbp - 128]
        mov r13, qword[rax + 2*rbx]
        test r13, r13
        je bbench_LBB4_157
        mov rax, r13
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov r14, r12
        mov r12, rdx
        lea rdi, [rbp - 224]
        mov rsi, rax
        call num
        mov rdi, rax
        lea rsi, [bbench_L_str_50]
        call append
        mov rdi, rax
        mov rsi, r12
        push 2
        pop rdx
        call decimal_digits
        mov rdi, rax
        lea rsi, [bbench_L_str_46]
        call append
        mov rcx, qword[rbp - 56]
        lea r12, [rcx + rbx]
        lea rcx, [units.rel]
        movsxd rsi, dword[rcx + r12]
        add rsi, rcx
        mov rdi, rax
        call append
        mov rax, qword[rbp - 112]
        mov rsi, qword[rax + 2*rbx]
        imul rax, r13, 1000
        lea rcx, [refs]
        mov ecx, dword[rcx + r12]
        xor edx, edx
        div rcx
        mov r9d, r15d
        and r9d, 1
        mov r8d, 3000
        mov rdi, r14
        mov r14d, dword[rbp - 96]
        mov rdx, rax
        lea rcx, [rbp - 224]
        call chart_row
        jmp bbench_LBB4_159
bbench_LBB4_157:
        mov rax, qword[rbp - 112]
        mov rsi, qword[rax + 2*rbx]
        mov rdi, r12
        push 20
        pop rdx
        call field
        mov rdi, rax
        lea rsi, [bbench_L_str_49]
        call append
bbench_LBB4_159:
        mov r12, rax
bbench_LBB4_160:
        inc r15
        add rbx, 4
        jmp bbench_LBB4_152
bbench_LBB4_153:
        mov rbx, qword[rbp - 72]
        mov r15, qword[rbp - 48]
bbench_LBB4_154:
        inc rbx
        add r15, 6
        add qword[rbp - 56], 24
        add qword[rbp - 112], 48
        add qword[rbp - 128], 48
        jmp bbench_LBB4_138
bbench_LBB4_139:
        not r14d
        test r14b, 63
        jne bbench_LBB4_161
        xor edi, edi
        call geometric
        test rax, rax
        je bbench_LBB4_161
        mov rbx, rax
        lea rsi, [bbench_L_str_81]
        mov rdi, r12
        call append
        mov r12, rax
        mov rax, qword[hz]
        xor r15d, r15d
        mov ecx, 1000000
        xor edx, edx
        div rcx
        mov qword[rbp - 56], rax
        cmp rbx, 1601
        mov r13d, 1600
        mov qword[rbp - 64], rbx
        cmovae r13, rbx
        lea rbx, [comparison.models.rel]
        xor r14d, r14d
bbench_LBB4_142:
        cmp r14, 7
        je bbench_LBB4_161
        mov rsi, qword[rbp - 56]
        test r15, r15
        je bbench_LBB4_145
        lea rax, [comparison.mhz]
        mov esi, dword[r15 + rax]
bbench_LBB4_145:
        lea rdi, [rbp - 224]
        call num
        mov rdi, rax
        lea rsi, [bbench_L_str_82]
        call append
        mov rdx, qword[rbp - 64]
        test r15, r15
        je bbench_LBB4_147
        lea rax, [comparison.scores]
        mov edx, dword[r15 + rax]
bbench_LBB4_147:
        movsxd rsi, dword[r15 + rbx]
        add rsi, rbx
        mov r9d, r14d
        and r9d, 1
        mov rdi, r12
        lea rcx, [rbp - 224]
        mov r8, r13
        call chart_row
        mov r12, rax
        inc r14
        add r15, 4
        jmp bbench_LBB4_142
bbench_LBB4_161:
        lea rsi, [bbench_L_str_51]
        mov rdi, r12
        call append
        mov rbx, rax
        xor r12d, r12d
        push 13
        pop r14
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, rax
        mov eax, r15d
        shr eax, 16
        mov cx, 100
        xor edx, edx
        div cx
        movzx eax, dx
        mov qword[rbp - 112], rax
        mov ecx, r15d
        shr ecx, 8
        mov eax, 255
        and ecx, eax
        mov qword[rbp - 128], rcx
        mov ecx, 255
        and r15, rcx
        mov qword[rbp - 56], r15
        mov edx, esi
        shr edx, 16
        and edx, eax
        mov qword[rbp - 48], rdx
        mov edx, esi
        shr edx, 8
        and edx, eax
        mov qword[rbp - 72], rdx
        and rsi, rcx
        mov qword[rbp - 96], rsi
        lea rax, [html]
        sub rbx, rax
        lea r14, [report]
        push 5
        pop r15
bbench_LBB4_162:
        cmp r12d, 3
        je bbench_LBB4_163
        mov qword[rbp - 64], r12
        test r12d, r12d
        jne bbench_LBB4_166
        test byte[available], 16
        jne bbench_LBB4_166
bbench_LBB4_185:
        mov r12, qword[rbp - 64]
        inc r12d
        jmp bbench_LBB4_162
bbench_LBB4_166:
        mov rcx, qword[rbp - 64]
        cmp ecx, 2
        jne bbench_LBB4_168
        cmp dword[target], 0
        je bbench_LBB4_163
bbench_LBB4_168:
        cmp ecx, 1
        lea rsi, [root]
        lea rax, [bbench_L_str_6]
        cmove rsi, rax
        test ecx, ecx
        lea rax, [bbench_L_str_52]
        cmove rsi, rax
        mov rdi, r14
        call append
        mov rdi, rax
        lea rsi, [bbench_L_str_53]
        call append
        mov rdi, rax
        mov rsi, qword[rbp - 112]
        push 2
        pop r12
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 128]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        mov edx, r12d
        call decimal_digits
        mov byte[rax], 95
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 48]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 72]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 96]
        mov edx, r12d
        call decimal_digits
        mov r12, rax
        xor r13d, r13d
bbench_LBB4_169:
        mov rdi, r12
        test r13, r13
        je bbench_LBB4_172
        cmp r13, 10
        je bbench_LBB4_185
        mov rdi, r12
        lea rsi, [bbench_L_str_54]
        call append
        mov rdi, rax
        mov rsi, r13
        call num
        mov rdi, rax
bbench_LBB4_172:
        lea rsi, [bbench_L_str_55]
        call append
        mov r8, qword[media]
        mov rdi, r15
        mov rsi, r14
        lea rdx, [html]
        mov rcx, rbx
        xor r9d, r9d
        call guarded
        inc r13
        test rax, rax
        jne bbench_LBB4_169
        mov qword[status], r14
        lea rdx, [bbench_L_str_56]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jns bbench_LBB4_176
        lea rax, [bbench_L_str_57]
        jmp bbench_LBB4_175
bbench_LBB4_163:
        lea rax, [bbench_L_str_58]
bbench_LBB4_175:
        mov qword[status], rax
bbench_LBB4_176:
        cmp byte[rbp - 88], 0
        je bbench_LBB4_179
        lea rax, [bbench_L_str_37]
bbench_LBB4_178:
        mov qword[status], rax
bbench_LBB4_179:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
bbench_LBB4_180:
        ret
volume_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        cmp esi, 3
        jg bbench_LBB5_3
        movsxd rsi, ebx
        call num
        lea rsi, [bbench_L_str_4]
        jmp bbench_LBB5_2
bbench_LBB5_3:
        lea rsi, [bbench_L_str_5]
        call append
        add ebx, -4
        mov rdi, rax
        mov rsi, rbx
        call num
        lea rsi, [bbench_L_str_6]
bbench_LBB5_2:
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp append
decimal_digits:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov rbx, rsi
        cmp rsi, 10
        setb al
        cmp edx, 2
        setl dl
        push 10
        pop r14
        test al, dl
        jne bbench_LBB6_2
        mov rax, rbx
        xor edx, edx
        div r14
        dec ecx
        mov rsi, rax
        mov edx, ecx
        call decimal_digits
        mov rdi, rax
bbench_LBB6_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movsxd rsi, esi
        movsxd rdi, edi
        mov ecx, ecx
        imul rsi, rsi, 1820
        lea rdi, [rsi + 4*rdi]
        lea rsi, [pixels]
        add rsi, rdi
bbench_LBB7_1:
        cmp rax, rcx
        je bbench_LBB7_6
        xor edi, edi
bbench_LBB7_3:
        cmp rdx, rdi
        je bbench_LBB7_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp bbench_LBB7_3
bbench_LBB7_4:
        inc rax
        add rsi, 1820
        jmp bbench_LBB7_1
bbench_LBB7_6:
        pop rbp
        ret
check_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rcx
        mov r12d, edx
        mov r14d, esi
        mov ebx, edi
        lea esi, [r14 + 1]
        push 14
        pop rcx
        mov edx, ecx
        mov r8d, 8421504
        call box
        lea edi, [rbx + 1]
        lea esi, [r14 + 2]
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call box
        mov eax, dword[enabled]
        and eax, r12d
        cmp eax, r12d
        mov qword[rbp - 48], rbx
        jne bbench_LBB8_6
        mov qword[rbp - 56], r15
        lea r13d, [rbx + 2]
        lea ebx, [r14 + 7]
        xor r15d, r15d
        push 2
        pop r12
bbench_LBB8_2:
        cmp r15d, 4
        je bbench_LBB8_3
        lea edi, [r15 + r13]
        lea esi, [rbx + r15]
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 2317722
        call box
        inc r15d
        jmp bbench_LBB8_2
bbench_LBB8_6:
        test eax, eax
        je bbench_LBB8_8
        mov rax, qword[rbp - 48]
        lea edi, [rax + 3]
        lea esi, [r14 + 7]
        push 8
        pop rdx
        push 3
        pop rcx
        mov r8d, 4886754
        call box
bbench_LBB8_8:
        mov rdi, qword[rbp - 48]
        add edi, 20
        mov esi, r14d
        mov edx, 1184274
        mov rcx, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
bbench_LBB8_3:
        mov rax, qword[rbp - 48]
        lea r12d, [rax + 5]
        push 10
        pop rbx
        push 2
        pop r13
        mov r15, qword[rbp - 56]
bbench_LBB8_4:
        cmp ebx, 3
        je bbench_LBB8_8
        lea esi, [r14 + rbx]
        mov edi, r12d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 2317722
        call box
        dec ebx
        inc r12d
        jmp bbench_LBB8_4
flat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        test edx, edx
        mov eax, 14277081
        mov r8d, 4886754
        cmove r8d, eax
        mov eax, 1184274
        mov r15d, 16777215
        cmove r15d, eax
        push 70
        pop rdx
        push 24
        pop rcx
        mov esi, 220
        call box
        add r14d, 20
        mov edi, r14d
        mov esi, 224
        mov edx, r15d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
poll_stop:
        push rbp
        mov rbp, rsp
        push 15
        pop rdi
        push 17
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 16
        je bbench_LBB10_2
        mov cl, 1
        mov byte[stop], cl
        mov byte[closing], cl
bbench_LBB10_2:
        test al, 1
        je bbench_LBB10_5
        call key_event
        and eax, -256
        cmp eax, 256
        jne bbench_LBB10_5
        mov byte[stop], 1
bbench_LBB10_5:
        pop rbp
        ret
change:
        push rbp
        mov rbp, rsp
        mov edi, edi
        mov rdx, qword[a]
        mov r8, qword[media]
        xor ecx, ecx
        xor r9d, r9d
        pop rbp
        jmp guarded
        align 8
bbench_LCPI12_0:
        dq 0x3ff0000000000000
        align 16
bbench_LCPI12_1:
        dd 1127219200
        dd 1160773632
        dd 0
        dd 0
bbench_LCPI12_2:
        dq 0x4330000000000000
        dq 0x4530000000000000
geometric:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        imul eax, edi, 6
        cmp eax, 11
        push 11
        pop rcx
        cmovl ecx, eax
        add ecx, 6
        movsxd rdi, eax
        movsxd r8, ecx
        lea r9, [8*rdi]
        lea r10, [4*rdi]
        movsd xmm0, qword[bbench_LCPI12_0]
        xor r11d, r11d
        lea rbx, [rates]
        lea r14, [refs]
        movq xmm1, qword[bbench_LCPI12_1]
        movapd xmm2, dqword[bbench_LCPI12_2]
        xor ecx, ecx
        xor esi, esi
bbench_LBB12_1:
        lea rax, [rdi + r11]
        cmp rax, r8
        jge bbench_LBB12_2
        lea rax, [r9 + 8*r11]
        mov rax, qword[rbx + rax]
        test rax, rax
        je bbench_LBB12_9
        imul rax, rax, 1000
        lea rdx, [r10 + 4*r11]
        mov r15d, dword[r14 + rdx]
        xor edx, edx
        div r15
        cmp rax, 1
        adc rax, 0
        movq xmm3, rax
        punpckldq xmm3, xmm1
        subpd xmm3, xmm2
        movapd xmm4, xmm3
        unpckhpd xmm4, xmm3
        addsd xmm4, xmm3
        mulsd xmm0, xmm4
        cmp rax, rsi
        cmova rsi, rax
        inc ecx
bbench_LBB12_9:
        inc r11
        jmp bbench_LBB12_1
bbench_LBB12_2:
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        movsd xmm1, qword[bbench_LCPI12_0]
bbench_LBB12_3:
        cmp rax, rsi
        jae bbench_LBB12_11
        lea rdx, [rsi + rax]
        inc rdx
        shr rdx, 1
        cvtsi2sd xmm3, rdx
        mov edi, ecx
        movapd xmm2, xmm1
bbench_LBB12_5:
        sub edi, 1
        jb bbench_LBB12_6
        mulsd xmm2, xmm3
        jmp bbench_LBB12_5
bbench_LBB12_6:
        lea rdi, [rdx - 1]
        ucomisd xmm0, xmm2
        cmovb rsi, rdi
        cmovae rax, rdx
        jmp bbench_LBB12_3
bbench_LBB12_11:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rbx, edx
        add rbx, rdi
        call append
bbench_LBB13_1:
        cmp rax, rbx
        jae bbench_LBB13_3
        mov byte[rax], 32
        inc rax
        jmp bbench_LBB13_1
bbench_LBB13_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
chart_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], r8
        mov r14, rcx
        mov r12, rdx
        mov r13, rsi
        mov rbx, rdi
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rsi, rdx
        call num
        push 20
        pop rdx
        mov rdi, rbx
        mov rsi, r13
        call field
        push 8
        pop rdx
        mov rdi, rax
        mov rsi, r15
        call field
        push 16
        pop rdx
        mov rdi, rax
        mov rsi, r14
        call field
        mov rcx, qword[rbp - 56]
        mov rdi, rax
        push 26
        pop r14
        mov r13d, r14d
        cmp r12, rcx
        jae bbench_LBB14_2
        imul rax, r12, 26
        xor edx, edx
        div rcx
        mov r13, rax
bbench_LBB14_2:
        cmp dword[rbp - 44], 0
        lea rax, [bbench_L_str_69]
        lea rsi, [bbench_L_str_68]
        cmove rsi, rax
        lea rbx, [bbench_L_str_70]
        lea rax, [bbench_L_str_72]
        lea r15, [bbench_L_str_71]
        cmove r15, rax
        call append
        mov rdi, rax
        mov rsi, rbx
        mov edx, r13d
        call field
        mov rdi, rax
        mov rsi, r15
        call append
        sub r14d, r13d
        mov rdi, rax
        mov rsi, rbx
        mov edx, r14d
        call field
        lea rsi, [bbench_L_str_73]
        mov rdi, rax
        call append
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bbench_L_str:
        db 84,83,67,32,0
bbench_L_str_1:
        db 32,77,72,122,32,32,32,82,65,77,32,0
bbench_L_str_2:
        db 32,77,105,66,32,32,32,83,99,114,101,101,110,32,0
bbench_L_str_3:
        db 120,0
bbench_L_str_4:
        db 58,47,0
bbench_L_str_5:
        db 47,116,109,112,0
bbench_L_str_6:
        db 47,0
        align 4
left:
        dd 16
        dd 170
        dd 328
        align 16
sections:
        dq bbench_L_str_11
        dq bbench_L_str_12
        dq bbench_L_str_13
        align 16
names:
        dq bbench_L_str_14
        dq bbench_L_str_15
        dq bbench_L_str_16
        dq bbench_L_str_17
        dq bbench_L_str_18
        dq bbench_L_str_19
        dq bbench_L_str_20
        dq bbench_L_str_21
        dq bbench_L_str_22
        dq bbench_L_str_23
        dq bbench_L_str_24
        dq bbench_L_str_25
        dq bbench_L_str_26
        dq bbench_L_str_27
        dq bbench_L_str_28
        dq bbench_L_str_29
        dq bbench_L_str_30
bbench_L_str_7:
        db 118,0
bbench_L_str_8:
        db 65,108,108,0
bbench_L_str_9:
        db 78,111,110,101,0
bbench_L_str_10:
        db 82,117,110,0
bbench_L_str_11:
        db 67,80,85,0
bbench_L_str_12:
        db 71,114,97,112,104,105,99,115,0
bbench_L_str_13:
        db 68,105,115,107,0
bbench_L_str_14:
        db 73,110,116,101,103,101,114,0
bbench_L_str_15:
        db 70,108,111,97,116,105,110,103,32,80,111,105,110,116,0
bbench_L_str_16:
        db 77,101,109,111,114,121,32,67,111,112,121,0
bbench_L_str_17:
        db 77,101,109,111,114,121,32,76,97,116,101,110,99,121,0
bbench_L_str_18:
        db 80,114,105,109,101,32,83,105,101,118,101,0
bbench_L_str_19:
        db 72,97,115,104,32,70,78,86,45,49,97,0
bbench_L_str_20:
        db 70,105,108,108,32,82,97,116,101,0
bbench_L_str_21:
        db 66,108,105,116,0
bbench_L_str_22:
        db 83,99,114,101,101,110,32,82,101,97,100,0
bbench_L_str_23:
        db 83,117,114,102,97,99,101,32,87,114,105,116,101,0
bbench_L_str_24:
        db 76,105,110,101,115,0
bbench_L_str_25:
        db 84,101,120,116,0
bbench_L_str_26:
        db 83,101,113,32,87,114,105,116,101,0
bbench_L_str_27:
        db 83,101,113,32,82,101,97,100,0
bbench_L_str_28:
        db 82,97,110,100,32,87,114,105,116,101,0
bbench_L_str_29:
        db 82,97,110,100,32,82,101,97,100,0
bbench_L_str_30:
        db 70,105,108,101,32,83,121,115,116,101,109,0
bbench_L_str_31:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,83,101,108,101,99,116,32,97,32,100,105,115,107,32,97,110,100,32,114,117,110,32,97,103,97,105,110,46,0
bbench_L_str_32:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,52,32,77,105,66,32,119,111,114,107,32,98,117,102,102,101,114,115,46,0
bbench_L_str_33:
        db 82,117,110,110,105,110,103,32,0
bbench_L_str_34:
        db 32,40,0
bbench_L_str_35:
        db 41,0
bbench_L_str_36:
        db 69,115,99,32,116,111,32,99,97,110,99,101,108,0
bbench_L_str_37:
        db 67,111,117,108,100,32,110,111,116,32,114,101,109,111,118,101,32,98,101,110,99,104,109,97,114,107,32,100,105,114,101,99,116,111,114,121,46,0
bbench_L_str_38:
        db 75,111,108,105,98,114,105,79,83,32,66,105,114,100,66,101,110,99,104,33,0
bbench_L_str_39:
        db 66,66,0
bbench_L_str_40:
        db 47,84,69,83,84,46,68,65,84,0
bbench_L_str_41:
        db 47,70,0
bbench_L_str_42:
        db 47,68,0
bbench_L_str_43:
        db 60,104,116,109,108,62,60,104,101,97,100,62,60,116,105,116,108,101,62,66,105,114,100,66,101,110,99,104,60,47,116,105,116,108,101,62,60,47,104,101,97,100,62,60,98,111,100,121,62,60,104,49,62,66,105,114,100,66,101,110,99,104,32,120,56,54,45,54,52,60,47,104,49,62,0
bbench_L_str_44:
        db 60,98,114,62,83,105,110,103,108,101,32,116,104,114,101,97,100,46,32,82,101,102,101,114,101,110,99,101,32,115,99,111,114,101,32,61,32,49,48,48,48,46,60,112,114,101,62,0
bbench_L_str_45:
        db 60,104,50,62,0
bbench_L_str_46:
        db 32,0
bbench_L_str_47:
        db 32,45,32,0
bbench_L_str_48:
        db 60,47,104,50,62,0
bbench_L_str_49:
        db 85,110,97,118,97,105,108,97,98,108,101,10,0
bbench_L_str_50:
        db 46,0
        align 4
units.rel:
        dd bbench_L_str_59-units.rel
        dd bbench_L_str_60-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_62-units.rel
        dd bbench_L_str_63-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_64-units.rel
        dd bbench_L_str_64-units.rel
        dd bbench_L_str_64-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_65-units.rel
        dd bbench_L_str_66-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_61-units.rel
        dd bbench_L_str_67-units.rel
bbench_L_str_51:
        db 60,47,112,114,101,62,60,112,62,83,99,114,101,101,110,32,82,101,97,100,32,117,115,101,115,32,116,104,101,32,99,111,109,112,111,115,105,116,111,114,46,32,83,117,114,102,97,99,101,32,87,114,105,116,101,32,109,101,97,115,117,114,101,115,32,99,108,105,101,110,116,32,109,101,109,111,114,121,46,60,47,112,62,60,47,98,111,100,121,62,60,47,104,116,109,108,62,0
bbench_L_str_52:
        db 47,116,109,112,48,47,0
bbench_L_str_53:
        db 98,98,95,0
bbench_L_str_54:
        db 95,0
bbench_L_str_55:
        db 46,104,116,109,0
bbench_L_str_56:
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
bbench_L_str_57:
        db 82,101,112,111,114,116,32,115,97,118,101,100,46,32,87,101,98,86,105,101,119,32,117,110,97,118,97,105,108,97,98,108,101,46,0
bbench_L_str_58:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,114,101,112,111,114,116,32,111,110,32,97,32,119,114,105,116,97,98,108,101,32,100,105,115,107,46,0
bbench_L_str_59:
        db 77,79,112,115,47,115,0
bbench_L_str_60:
        db 77,70,76,79,80,47,115,0
bbench_L_str_61:
        db 77,105,66,47,115,0
bbench_L_str_62:
        db 77,97,99,99,47,115,0
bbench_L_str_63:
        db 77,99,101,108,108,47,115,0
bbench_L_str_64:
        db 77,80,105,120,47,115,0
bbench_L_str_65:
        db 75,108,105,110,101,47,115,0
bbench_L_str_66:
        db 75,99,104,97,114,47,115,0
bbench_L_str_67:
        db 111,112,47,115,0
bbench_L_str_68:
        db 60,102,111,110,116,32,98,103,61,35,52,97,57,48,101,50,62,0
bbench_L_str_69:
        db 60,102,111,110,116,32,98,103,61,35,50,99,55,98,101,53,62,0
bbench_L_str_70:
        db 1 dup 0
bbench_L_str_71:
        db 60,47,102,111,110,116,62,60,102,111,110,116,32,98,103,61,35,101,52,101,55,101,99,62,0
bbench_L_str_72:
        db 60,47,102,111,110,116,62,60,102,111,110,116,32,98,103,61,35,99,100,100,50,100,97,62,0
bbench_L_str_73:
        db 60,47,102,111,110,116,62,10,0
        align 16
refs:
        dd 5000
        dd 2000
        dd 80000
        dd 1000
        dd 3000
        dd 10000
        dd 20000
        dd 10000
        dd 5000
        dd 100000
        dd 50000
        dd 30000
        dd 5000
        dd 5000
        dd 1000
        dd 1000
        dd 50000
        align 4
comparison.models.rel:
        dd bbench_L_str_74-comparison.models.rel
        dd bbench_L_str_75-comparison.models.rel
        dd bbench_L_str_76-comparison.models.rel
        dd bbench_L_str_77-comparison.models.rel
        dd bbench_L_str_78-comparison.models.rel
        dd bbench_L_str_79-comparison.models.rel
        dd bbench_L_str_80-comparison.models.rel
bbench_L_str_74:
        db 84,104,105,115,32,80,67,32,40,84,83,67,41,0
bbench_L_str_75:
        db 73,110,116,101,108,32,67,111,114,101,32,105,53,45,50,52,48,48,0
bbench_L_str_76:
        db 65,77,68,32,65,116,104,108,111,110,32,88,80,32,50,53,48,48,43,0
bbench_L_str_77:
        db 73,110,116,101,108,32,80,101,110,116,105,117,109,32,52,0
bbench_L_str_78:
        db 73,110,116,101,108,32,80,101,110,116,105,117,109,32,73,73,73,0
bbench_L_str_79:
        db 73,110,116,101,108,32,65,116,111,109,32,78,50,55,48,0
bbench_L_str_80:
        db 86,73,65,32,67,55,0
        align 16
comparison.mhz:
        dd 0
        dd 3100
        dd 1833
        dd 2400
        dd 1000
        dd 1600
        dd 1200
        align 16
comparison.scores:
        dd 0
        dd 1600
        dd 360
        dd 300
        dd 180
        dd 420
        dd 150
bbench_L_str_81:
        db 60,104,51,62,67,80,85,32,99,111,109,112,97,114,101,60,47,104,51,62,79,116,104,101,114,32,67,80,85,115,32,97,114,101,32,101,120,97,109,112,108,101,115,32,102,114,111,109,32,116,104,101,32,117,112,115,116,114,101,97,109,32,100,97,116,97,98,97,115,101,46,10,0
bbench_L_str_82:
        db 32,77,72,122,0
virtual at bbench_bss
        align 4
enabled:
        rb 4
        align 8
hz:
        rb 8
        align 16
footer:
        rb 64
        align 8
status:
        rb 8
        align 4
closing:
        rb 1
        align 4
menu:
        rb 1
        align 8
media:
        rb 8
        align 4
available:
        rb 4
        align 4
target:
        rb 4
        align 1
root:
        rb 10
        align 8
a:
        rb 8
        align 8
b:
        rb 8
        align 4
stop:
        rb 1
        align 16
rates:
        rb 136
        align 16
scratch:
        rb 40
        align 4
sink:
        rb 4
        align 4
fsink:
        rb 4
        align 16
test_file:
        rb 52
        align 16
paths:
        rb 1040
        align 16
html:
        rb 8192
        align 16
report:
        rb 64
end virtual
