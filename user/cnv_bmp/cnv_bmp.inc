; Generated native x86-64 assembly.
Check_Header:
        test rdi, rdi
        je bmp_LBB0_1
        push rbp
        mov rbp, rsp
        and qword[rdi + 8], 0
        mov rcx, qword[rdi]
        push 1
        pop rax
        test rcx, rcx
        je bmp_LBB0_6
        cmp dword[rdi + 20], 2
        jb bmp_LBB0_6
        xor eax, eax
        cmp word[rcx], 19778
        setne al
bmp_LBB0_6:
        mov dword[rdi + 16], eax
        pop rbp
        ret
bmp_LBB0_1:
        push 1
        pop rax
        ret
START:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        call Check_Header
        push 1
        pop r14
        test eax, eax
        jne bmp_LBB1_32
        mov dword[rbx + 16], 1
        mov r15d, dword[rbx + 20]
        cmp r15d, 54
        jb bmp_LBB1_32
        mov r13, qword[rbx]
        mov eax, dword[r13 + 14]
        cmp eax, 40
        setb cl
        lea edx, [r15 - 14]
        cmp eax, edx
        seta dl
        or dl, cl
        jne bmp_LBB1_32
        mov r12d, dword[r13 + 10]
        lea r11d, [rax + 14]
        cmp r12d, r11d
        setb cl
        cmp r15d, r12d
        setb dl
        or dl, cl
        jne bmp_LBB1_32
        cmp word[r13 + 26], 1
        jne bmp_LBB1_32
        movsxd rdx, dword[r13 + 18]
        mov r10d, dword[r13 + 22]
        mov r8d, r10d
        neg r8d
        cmovs r8d, r10d
        mov qword[rbp - 104], rdx
        test rdx, rdx
        jle bmp_LBB1_32
        test r10d, r10d
        je bmp_LBB1_32
        test r8d, r8d
        js bmp_LBB1_32
        movzx ecx, word[r13 + 28]
        movzx ecx, cx
        mov edx, dword[r13 + 30]
        mov esi, ecx
        and esi, -9
        mov r9d, ecx
        cmp esi, 16
        je bmp_LBB1_11
        cmp ecx, 32
        ja bmp_LBB1_32
        mov rsi, 4294967570
        bt rsi, r9
        jae bmp_LBB1_32
bmp_LBB1_11:
        mov esi, r14d
        shl esi, cl
        xor edi, edi
        cmp cx, 15
        ja bmp_LBB1_15
        mov edi, dword[r13 + 46]
        test edi, edi
        je bmp_LBB1_14
        cmp edi, esi
        jbe bmp_LBB1_15
        jmp bmp_LBB1_32
bmp_LBB1_14:
        mov edi, esi
bmp_LBB1_15:
        shl edi, 2
        mov esi, r12d
        sub esi, eax
        add esi, -14
        cmp edi, esi
        ja bmp_LBB1_32
        mov dword[rbp - 68], edi
        cmp ecx, 16
        push 15
        pop rsi
        mov edi, ecx
        mov dword[rbp - 48], esi
        cmove edi, esi
        mov sil, 1
        mov dword[rbp - 72], esi
        test edx, edx
        mov dword[rbp - 52], r8d
        je bmp_LBB1_23
        cmp edx, 3
        jne bmp_LBB1_24
        cmp r12d, 66
        jb bmp_LBB1_32
        cmp eax, 40
        setne dl
        cmp eax, 52
        setb al
        test dl, al
        jne bmp_LBB1_32
        mov esi, dword[r13 + 54]
        mov eax, dword[r13 + 58]
        mov edx, dword[r13 + 62]
        cmp ecx, 16
        mov dword[rbp - 64], ecx
        jne bmp_LBB1_94
        mov ecx, esi
        xor esi, 63488
        mov edi, eax
        xor edi, 2016
        or edi, esi
        mov esi, edx
        xor esi, 31
        or edi, esi
        jne bmp_LBB1_99
        push 16
        pop rax
        mov dword[rbp - 48], eax
        mov sil, 1
        mov al, 1
        mov dword[rbp - 44], eax
        jmp bmp_LBB1_97
bmp_LBB1_23:
        mov sil, 1
        jmp bmp_LBB1_30
bmp_LBB1_24:
        test r10d, r10d
        js bmp_LBB1_32
        cmp edx, 1
        jne bmp_LBB1_27
        cmp cx, 8
        je bmp_LBB1_29
bmp_LBB1_27:
        cmp edx, 2
        jne bmp_LBB1_32
        cmp cx, 4
        jne bmp_LBB1_32
bmp_LBB1_29:
        xor esi, esi
bmp_LBB1_30:
        mov al, 1
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], edi
bmp_LBB1_31:
        imul r9, qword[rbp - 104]
        add r9, 7
        shr r9, 3
        push 4
        pop rdi
        shl edi, cl
        xor eax, eax
        cmp cx, 16
        cmovae edi, eax
        push -45
        pop rax
        sub eax, edi
        xor edx, edx
        div r8d
        cmp r9, rax
        jbe bmp_LBB1_33
bmp_LBB1_32:
        mov eax, r14d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bmp_LBB1_33:
        mov qword[rbp - 112], r9
        lea rax, [r9 + 3]
        mov rdx, 70368744177660
        and rdx, rax
        test sil, sil
        je bmp_LBB1_36
        mov eax, r8d
        imul rax, rdx
        sub r15d, r12d
        cmp rax, r15
        ja bmp_LBB1_32
        mov eax, dword[r13 + 34]
        jmp bmp_LBB1_37
bmp_LBB1_36:
        sub r15d, r12d
        mov eax, dword[r13 + 34]
        cmp eax, r15d
        ja bmp_LBB1_32
bmp_LBB1_37:
        mov dword[rbp - 116], eax
        mov dword[rbp - 120], esi
        mov qword[rbp - 80], rdx
        mov dword[rbp - 64], ecx
        mov qword[rbp - 88], r11
        mov dword[rbp - 92], r10d
        lea ecx, [rdi + 44]
        mov eax, r8d
        imul eax, dword[rbp - 112]
        mov qword[rbp - 144], rax
        mov qword[rbp - 136], rcx
        lea esi, [rax + rcx]
        mov qword[rbp - 128], rdi
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle bmp_LBB1_62
        xor edx, edx
        mov esi, dword[rbp - 64]
        cmp esi, 16
        setne dl
        xor r9d, r9d
        xor ecx, ecx
        cmp si, 16
        lea edx, [rdx + 2*rdx + 5]
        cmovb edx, esi
        mov qword[rbp - 64], rax
        setae cl
        mov dword[rax], 542589266
        mov rsi, qword[rbp - 104]
        mov dword[rax + 4], esi
        mov r8d, dword[rbp - 52]
        mov dword[rax + 8], r8d
        mov esi, dword[rbp - 48]
        mov dword[rax + 12], esi
        mov word[rax + 16], dx
        push 44
        pop rdx
        cmovae edx, r9d
        lea ecx, [rcx + rcx + 1]
        mov word[rax + 18], cx
        mov dword[rax + 20], edx
        mov rsi, qword[rbp - 128]
        mov dword[rax + 24], esi
        mov rcx, qword[rbp - 136]
        mov dword[rax + 28], ecx
        mov r11, qword[rbp - 144]
        mov dword[rax + 32], r11d
        and qword[rax + 36], 0
        mov ecx, ecx
        mov edx, dword[rbp - 68]
        mov esi, esi
        mov r10, qword[rbp - 88]
bmp_LBB1_39:
        cmp rsi, r9
        je bmp_LBB1_44
        cmp r9, rdx
        jae bmp_LBB1_42
        lea edi, [r10 + r9]
        mov dil, byte[r13 + rdi]
        jmp bmp_LBB1_43
bmp_LBB1_42:
        xor edi, edi
bmp_LBB1_43:
        mov byte[rax + r9 + 44], dil
        inc r9
        jmp bmp_LBB1_39
bmp_LBB1_44:
        mov qword[rbp - 88], rax
        add qword[rbp - 64], rcx
        add r13, r12
        cmp byte[rbp - 120], 0
        je bmp_LBB1_63
        xor r11d, r11d
        mov r14, qword[rbp - 104]
        mov r15, qword[rbp - 112]
        mov r12, qword[rbp - 64]
bmp_LBB1_46:
        cmp r11d, r8d
        je bmp_LBB1_93
        mov edx, r11d
        not edx
        add edx, r8d
        cmp dword[rbp - 92], 0
        cmovs edx, r11d
        imul rdx, r15
        add rdx, r12
        cmp byte[rbp - 72], 0
        je bmp_LBB1_52
        cmp byte[rbp - 44], 0
        je bmp_LBB1_55
        xor eax, eax
bmp_LBB1_50:
        mov eax, eax
        cmp r15, rax
        jbe bmp_LBB1_61
        mov cl, byte[r13 + rax]
        mov byte[rdx + rax], cl
        inc eax
        jmp bmp_LBB1_50
bmp_LBB1_52:
        inc rdx
        xor eax, eax
bmp_LBB1_53:
        cmp r14, rax
        je bmp_LBB1_61
        movzx esi, word[r13 + 2*rax]
        mov edi, esi
        and edi, 3840
        lea r8d, [4*rsi]
        and r8d, 960
        lea ecx, [r8 + 8*rdi]
        and esi, 15
        lea esi, [r8 + 2*rsi]
        mov byte[rdx + 2*rax - 1], sil
        mov byte[rdx + 2*rax], ch
        inc rax
        jmp bmp_LBB1_53
bmp_LBB1_55:
        xor eax, eax
        xor esi, esi
bmp_LBB1_56:
        cmp rsi, r14
        je bmp_LBB1_61
        mov edi, eax
        lea r8, [rdx + rdi]
        inc rdi
        lea r9d, [4*rsi]
        xor r10d, r10d
bmp_LBB1_58:
        cmp r10, 3
        je bmp_LBB1_60
        lea ecx, [rdi + r10]
        mov cl, byte[r13 + rcx]
        mov byte[r8 + r10], cl
        inc r10
        jmp bmp_LBB1_58
bmp_LBB1_60:
        mov ecx, r9d
        mov byte[rdx + rcx + 3], 0
        inc rsi
        add eax, 4
        jmp bmp_LBB1_56
bmp_LBB1_61:
        inc r11d
        add r13, qword[rbp - 80]
        mov r8d, dword[rbp - 52]
        jmp bmp_LBB1_46
bmp_LBB1_62:
        mov dword[rbx + 16], 2
        push 2
        pop r14
        jmp bmp_LBB1_32
bmp_LBB1_63:
        mov eax, r11d
        xor ecx, ecx
        mov r10, qword[rbp - 112]
        mov r11, qword[rbp - 64]
bmp_LBB1_64:
        cmp rcx, rax
        jae bmp_LBB1_66
        mov byte[r11 + rcx], 0
        inc rcx
        jmp bmp_LBB1_64
bmp_LBB1_66:
        mov eax, dword[rbp - 116]
        test eax, eax
        cmovne r15d, eax
        xor edx, edx
bmp_LBB1_67:
        mov qword[rbp - 80], 0
bmp_LBB1_68:
        mov dword[rbp - 68], edx
        mov r8d, edx
        not r8d
        add r8d, dword[rbp - 52]
        imul r8d, r10d
        add r8, r11
        mov eax, r15d
        mov rcx, r13
bmp_LBB1_69:
        cmp eax, 2
        jb bmp_LBB1_98
        movzx r9d, byte[rcx]
        mov dil, byte[rcx + 1]
        mov edx, edi
        xor dl, 1
        or dl, r9b
        mov edx, dword[rbp - 52]
        je bmp_LBB1_93
        sub edx, dword[rbp - 68]
        jbe bmp_LBB1_98
        lea r13, [rcx + 2]
        lea r15d, [rax - 2]
        mov esi, r9d
        or sil, dil
        je bmp_LBB1_92
        mov esi, edi
        xor sil, 2
        or sil, r9b
        je bmp_LBB1_88
        movzx ecx, dil
        xor edx, edx
        test r9b, r9b
        mov eax, r9d
        mov dword[rbp - 72], ecx
        cmove eax, ecx
        jne bmp_LBB1_76
        mov edx, dword[rbp - 48]
        imul edx, dword[rbp - 72]
        add edx, 7
        shr edx, 3
        inc edx
        and edx, -2
        cmp edx, r15d
        ja bmp_LBB1_98
bmp_LBB1_76:
        mov rcx, qword[rbp - 104]
        sub ecx, dword[rbp - 80]
        cmp eax, ecx
        ja bmp_LBB1_98
        mov dword[rbp - 44], edx
        mov byte[rbp - 92], dil
        mov edi, eax
        mov rax, qword[rbp - 80]
        mov r11d, eax
        lea eax, [4*rax]
        xor esi, esi
        xor edx, edx
bmp_LBB1_78:
        cmp rdi, rdx
        je bmp_LBB1_87
        lea r12, [r11 + rdx]
        cmp dword[rbp - 48], 8
        jne bmp_LBB1_83
        mov cl, byte[rbp - 92]
        test r9b, r9b
        jne bmp_LBB1_82
        mov cl, byte[r13 + rdx]
bmp_LBB1_82:
        mov r10d, r12d
        mov byte[r8 + r10], cl
        jmp bmp_LBB1_86
bmp_LBB1_83:
        mov r10d, dword[rbp - 72]
        test r9b, r9b
        jne bmp_LBB1_85
        mov ecx, edx
        shr ecx, 1
        movzx r10d, byte[r13 + rcx]
bmp_LBB1_85:
        mov ecx, esi
        not cl
        and cl, 4
        shr r10d, cl
        and r10d, 15
        lea ecx, [rax + rsi]
        not cl
        and cl, 4
        shl r10d, cl
        shr r12d, 1
        or byte[r8 + r12], r10b
bmp_LBB1_86:
        inc rdx
        add esi, 4
        jmp bmp_LBB1_78
bmp_LBB1_87:
        mov eax, dword[rbp - 44]
        sub r15d, eax
        mov eax, eax
        add r13, rax
        mov rax, qword[rbp - 80]
        add eax, edx
        mov qword[rbp - 80], rax
        mov eax, r15d
        mov rcx, r13
        mov r10, qword[rbp - 112]
        mov r11, qword[rbp - 64]
        jmp bmp_LBB1_69
bmp_LBB1_88:
        cmp r15d, 2
        jb bmp_LBB1_98
        movzx esi, byte[r13]
        mov rdi, qword[rbp - 104]
        sub edi, dword[rbp - 80]
        cmp edi, esi
        jb bmp_LBB1_98
        movzx edi, byte[rcx + 3]
        cmp edx, edi
        jbe bmp_LBB1_98
        mov rdx, qword[rbp - 80]
        add edx, esi
        mov qword[rbp - 80], rdx
        mov edx, dword[rbp - 68]
        add edx, edi
        add rcx, 4
        add eax, -4
        mov r15d, eax
        mov r13, rcx
        jmp bmp_LBB1_68
bmp_LBB1_92:
        mov edx, dword[rbp - 68]
        inc edx
        jmp bmp_LBB1_67
bmp_LBB1_93:
        mov rax, qword[rbp - 88]
        mov qword[rbx + 8], rax
        and dword[rbx + 16], 0
        xor r14d, r14d
        jmp bmp_LBB1_32
bmp_LBB1_94:
        mov qword[rbp - 88], r11
        cmp ecx, 32
        jne bmp_LBB1_32
        mov ecx, esi
        xor esi, -16777216
        mov edi, eax
        xor edi, 16711680
        or edi, esi
        mov esi, edx
        xor esi, 65280
        push 32
        pop r11
        mov dword[rbp - 48], r11d
        or esi, edi
        jne bmp_LBB1_101
        mov dword[rbp - 44], 0
        mov sil, 1
        mov r11, qword[rbp - 88]
        jmp bmp_LBB1_97
bmp_LBB1_98:
        push 49
        pop rdi
        mov rsi, qword[rbp - 88]
        call process_call
        jmp bmp_LBB1_32
bmp_LBB1_99:
        mov edi, ecx
        xor edi, 3840
        mov r8d, eax
        xor r8d, 240
        or r8d, edi
        xor edx, 15
        or edx, r8d
        jne bmp_LBB1_102
        mov dword[rbp - 72], 0
        mov sil, 1
        mov al, 1
        mov dword[rbp - 44], eax
        mov r8d, dword[rbp - 52]
bmp_LBB1_97:
        mov ecx, dword[rbp - 64]
        jmp bmp_LBB1_31
bmp_LBB1_101:
        xor ecx, 16711680
        xor eax, 65280
        or eax, ecx
        xor edx, 255
        or edx, eax
        mov sil, 1
        mov al, 1
        mov dword[rbp - 44], eax
        mov r11, qword[rbp - 88]
        jmp bmp_LBB1_103
bmp_LBB1_102:
        xor ecx, 31744
        xor eax, 992
        or eax, ecx
        or eax, esi
        mov sil, 1
        mov al, 1
        mov dword[rbp - 44], eax
        mov r8d, dword[rbp - 52]
bmp_LBB1_103:
        mov ecx, dword[rbp - 64]
        je bmp_LBB1_31
        jmp bmp_LBB1_32
