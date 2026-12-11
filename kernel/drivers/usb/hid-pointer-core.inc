; Generated native x86-64 assembly.
hid_pointer_parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 520
        and qword[rbp - 548], 0
        and dword[rbp - 552], 0
        and qword[rbp - 560], 0
        mov dword[rbp - 88], ecx
        and qword[rbp - 540], 0
        lea r9, [rbp - 308]
        and dword[r9 + 144], 0
        mov qword[rbp - 104], rdx
        and qword[r9 + 136], 0
        mov r12, rdi
        xor r11d, r11d
        xor ecx, ecx
        mov dword[rbp - 76], 0
        xor r10d, r10d
        mov dword[rbp - 72], 0
        mov dword[rbp - 92], 0
        mov dword[rbp - 68], 0
        xor edi, edi
hid_pointer_LBB0_1:
        test esi, esi
        je hid_pointer_LBB0_112
        movzx r13d, byte[r12]
        inc r12
        lea ebx, [rsi - 1]
        cmp r13d, 254
        jne hid_pointer_LBB0_6
        xor eax, eax
        cmp esi, 3
        jb hid_pointer_LBB0_152
        movzx r15d, byte[r12]
        add esi, -3
        cmp esi, r15d
        jb hid_pointer_LBB0_152
        add r12, r15
        add r12, 2
        add r15, 2
        jmp hid_pointer_LBB0_60
hid_pointer_LBB0_6:
        mov edx, r13d
        and edx, 3
        cmp edx, 3
        mov r15d, edx
        push 4
        pop rax
        cmove r15d, eax
        cmp r15d, ebx
        ja hid_pointer_LBB0_151
        mov dword[rbp - 48], ecx
        mov qword[rbp - 56], rdi
        lea rax, [rdi + rbp]
        add rax, -560
        mov ecx, r15d
        mov qword[rbp - 160], rcx
        lea esi, [8*r15]
        xor ecx, ecx
        mov rdi, r12
        xor r14d, r14d
hid_pointer_LBB0_8:
        cmp rsi, rcx
        je hid_pointer_LBB0_10
        movzx r8d, byte[rdi]
        shl r8d, cl
        or r14d, r8d
        add rcx, 8
        inc rdi
        jmp hid_pointer_LBB0_8
hid_pointer_LBB0_10:
        cmp r15d, 1
        jne hid_pointer_LBB0_12
        movsx esi, r14b
        jmp hid_pointer_LBB0_13
hid_pointer_LBB0_12:
        cmp r15d, 2
        movsx esi, r14w
        cmovne esi, r14d
hid_pointer_LBB0_13:
        mov ecx, r13d
        and cl, -4
        cmp cl, -64
        je hid_pointer_LBB0_46
        mov ecx, r13d
        and ecx, -4
        cmp ecx, 8
        je hid_pointer_LBB0_31
        cmp ecx, 20
        je hid_pointer_LBB0_55
        cmp ecx, 24
        je hid_pointer_LBB0_54
        cmp ecx, 36
        je hid_pointer_LBB0_45
        cmp ecx, 40
        je hid_pointer_LBB0_38
        cmp ecx, 116
        je hid_pointer_LBB0_29
        cmp ecx, 128
        je hid_pointer_LBB0_33
        cmp ecx, 132
        je hid_pointer_LBB0_52
        cmp ecx, 148
        je hid_pointer_LBB0_48
        cmp ecx, 160
        je hid_pointer_LBB0_41
        cmp ecx, 164
        je hid_pointer_LBB0_39
        cmp ecx, 180
        je hid_pointer_LBB0_50
        cmp ecx, 4
        jne hid_pointer_LBB0_56
        cmp r14d, 65535
        ja hid_pointer_LBB0_151
        mov dword[rax], r14d
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_29:
        cmp r14d, 32
        ja hid_pointer_LBB0_151
        mov dword[rax + 4], r14d
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_31:
        mov ecx, dword[rbp - 172]
        cmp rcx, 31
        ja hid_pointer_LBB0_56
        mov eax, dword[rax]
        shl eax, 16
        cmp edx, 3
        cmove eax, r11d
        or eax, r14d
        lea edx, [rcx + 1]
        mov dword[rbp - 172], edx
        mov dword[rbp + 4*rcx - 308], eax
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_33:
        mov edi, dword[rax + 4]
        test edi, edi
        je hid_pointer_LBB0_56
        mov r8d, dword[rax + 8]
        test r8d, r8d
        je hid_pointer_LBB0_56
        mov ecx, dword[rax + 12]
        imul rsi, rcx, 464
        add rsi, qword[rbp - 104]
        mov cl, byte[rsi + 6]
        test cl, 1
        jne hid_pointer_LBB0_56
        mov byte[rbp - 57], cl
        mov r11d, r10d
        mov r10d, dword[rsi]
        mov ecx, r8d
        imul ecx, edi
        mov edx, 8192
        mov dword[rbp - 80], r10d
        sub edx, r10d
        mov r10d, r11d
        xor r11d, r11d
        cmp ecx, edx
        jbe hid_pointer_LBB0_68
hid_pointer_LBB0_37:
        mov al, byte[rbp - 57]
        or al, 1
        mov byte[rsi + 6], al
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_38:
        mov eax, dword[rax]
        shl eax, 16
        cmp edx, 3
        cmove eax, r11d
        or eax, r14d
        mov dword[rbp - 176], eax
        mov dword[rbp - 164], 1
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_39:
        mov rdx, qword[rbp - 56]
        cmp rdx, 224
        je hid_pointer_LBB0_151
        mov ecx, dword[rax + 24]
        mov dword[rbp + rdx - 508], ecx
        mov rcx, qword[rax + 16]
        mov qword[rbp + rdx - 516], rcx
        mov rcx, qword[rax]
        mov rax, qword[rax + 8]
        mov qword[rbp + rdx - 524], rax
        mov qword[rbp + rdx - 532], rcx
        lea rdi, [rdx + 28]
        mov ecx, dword[rbp - 48]
        jmp hid_pointer_LBB0_58
hid_pointer_LBB0_41:
        mov dword[rbp - 64], r10d
        mov rdi, r9
        xor esi, esi
        call field_usage
        mov cl, 1
        lea edx, [rax - 65537]
        cmp edx, 2
        jb hid_pointer_LBB0_61
        cmp eax, 851972
        mov r10d, dword[rbp - 64]
        mov r11d, 0
        je hid_pointer_LBB0_62
        cmp eax, 851970
        lea r9, [rbp - 308]
        jne hid_pointer_LBB0_63
        push 1
        jmp hid_pointer_LBB0_64
hid_pointer_LBB0_45:
        mov dword[rax + 20], esi
        mov dword[rax + 24], r14d
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_46:
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        je hid_pointer_LBB0_151
        mov eax, dword[rbp - 76]
        cmp ecx, eax
        cmove eax, r11d
        mov dword[rbp - 76], eax
        mov eax, dword[rbp - 72]
        cmove eax, r11d
        mov dword[rbp - 72], eax
        dec ecx
        jmp hid_pointer_LBB0_57
hid_pointer_LBB0_48:
        cmp r14d, 8192
        ja hid_pointer_LBB0_151
        mov dword[rax + 8], r14d
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_50:
        mov rdi, qword[rbp - 56]
        test rdi, rdi
        mov ecx, dword[rbp - 48]
        je hid_pointer_LBB0_151
        add rdi, -28
        jmp hid_pointer_LBB0_58
hid_pointer_LBB0_52:
        lea ecx, [r14 - 256]
        cmp ecx, -255
        jb hid_pointer_LBB0_151
        mov dword[rax + 12], r14d
        push 1
        pop r10
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_54:
        mov eax, dword[rax]
        shl eax, 16
        cmp edx, 3
        cmove eax, r11d
        or eax, r14d
        mov dword[rbp - 180], eax
        mov dword[rbp - 168], 1
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_55:
        mov dword[rax + 16], esi
hid_pointer_LBB0_56:
        mov ecx, dword[rbp - 48]
hid_pointer_LBB0_57:
        mov rdi, qword[rbp - 56]
hid_pointer_LBB0_58:
        add r12, qword[rbp - 160]
        test r13b, 12
        jne hid_pointer_LBB0_60
        and dword[rbp - 164], 0
        and qword[rbp - 172], 0
hid_pointer_LBB0_60:
        sub ebx, r15d
        mov esi, ebx
        jmp hid_pointer_LBB0_1
hid_pointer_LBB0_61:
        lea r9, [rbp - 308]
        mov r10d, dword[rbp - 64]
        xor r11d, r11d
        xor esi, esi
        jmp hid_pointer_LBB0_65
hid_pointer_LBB0_62:
        push 2
        pop rsi
        lea r9, [rbp - 308]
        jmp hid_pointer_LBB0_65
hid_pointer_LBB0_63:
        xor ecx, ecx
        push -1
hid_pointer_LBB0_64:
        pop rsi
hid_pointer_LBB0_65:
        mov edx, dword[rbp - 48]
        inc edx
        xor r14d, 1
        or r14d, dword[rbp - 76]
        sete al
        and al, cl
        cmp al, 1
        jne hid_pointer_LBB0_67
        mov eax, dword[rbp - 92]
        inc eax
        mov dword[rbp - 76], edx
        mov dword[rbp - 92], eax
        mov dword[rbp - 72], eax
        mov dword[rbp - 68], esi
hid_pointer_LBB0_67:
        mov ecx, edx
        jmp hid_pointer_LBB0_57
hid_pointer_LBB0_68:
        add ecx, dword[rbp - 80]
        mov dword[rsi], ecx
        cmp dword[rbp - 72], 0
        je hid_pointer_LBB0_56
        mov ecx, r14d
        and ecx, 3
        cmp ecx, 2
        jne hid_pointer_LBB0_56
        mov qword[rbp - 112], rsi
        movsxd r11, dword[rax + 16]
        lea ecx, [rdi - 1]
        mov rdx, r11
        sar rdx, 63
        shr rdx, cl
        shl rdx, cl
        mov ecx, r11d
        sar ecx, 31
        add ecx, edi
        push -1
        pop rsi
        shl rsi, cl
        shr r14d, 2
        and r14d, 1
        not rsi
        mov qword[rbp - 128], r11
        test r11, r11
        js hid_pointer_LBB0_72
        mov r11d, dword[rax + 24]
        jmp hid_pointer_LBB0_73
hid_pointer_LBB0_72:
        movsxd r11, dword[rax + 20]
hid_pointer_LBB0_73:
        mov dword[rbp - 64], r10d
        mov rax, qword[rbp - 112]
        add rax, 8
        mov qword[rbp - 152], rax
        mov r10, qword[rbp - 128]
        cmp rdx, r10
        setle al
        cmp r11, rsi
        setle cl
        cmp r11, r10
        setg dl
        and dl, cl
        and dl, al
        mov byte[rbp - 58], dl
        mov eax, r14d
        shld eax, r10d, 1
        mov dword[rbp - 116], eax
        xor esi, esi
        mov qword[rbp - 136], rdi
        mov dword[rbp - 84], r8d
        mov qword[rbp - 144], r11
hid_pointer_LBB0_74:
        cmp r8d, esi
        je hid_pointer_LBB0_111
        mov rdi, r9
        mov dword[rbp - 120], esi
        call field_usage
        cmp dword[rbp - 68], 0
        je hid_pointer_LBB0_85
        test r14d, r14d
        lea r9, [rbp - 308]
        mov r10d, dword[rbp - 64]
        mov r11d, 0
        mov rdi, qword[rbp - 136]
        mov r8d, dword[rbp - 84]
        mov rsi, qword[rbp - 112]
        jne hid_pointer_LBB0_110
        cmp eax, 65584
        je hid_pointer_LBB0_92
        cmp eax, 852058
        je hid_pointer_LBB0_99
        cmp eax, 852018
        je hid_pointer_LBB0_103
        cmp eax, 852019
        je hid_pointer_LBB0_102
        cmp eax, 852034
        je hid_pointer_LBB0_97
        cmp eax, 852036
        je hid_pointer_LBB0_98
        cmp eax, 852039
        jne hid_pointer_LBB0_90
        push 37
        jmp hid_pointer_LBB0_104
hid_pointer_LBB0_85:
        lea ecx, [rax - 589825]
        cmp ecx, 32
        setae cl
        or cl, r14b
        lea r9, [rbp - 308]
        mov r10d, dword[rbp - 64]
        mov r11d, 0
        mov rdi, qword[rbp - 136]
        mov r8d, dword[rbp - 84]
        mov rsi, qword[rbp - 112]
        jne hid_pointer_LBB0_87
        add eax, -589821
        jmp hid_pointer_LBB0_105
hid_pointer_LBB0_87:
        cmp eax, 65584
        je hid_pointer_LBB0_92
        cmp eax, 787000
        je hid_pointer_LBB0_93
        cmp eax, 65592
        je hid_pointer_LBB0_94
hid_pointer_LBB0_90:
        cmp eax, 65585
        jne hid_pointer_LBB0_110
        push 1
        jmp hid_pointer_LBB0_104
hid_pointer_LBB0_92:
        xor eax, eax
        jmp hid_pointer_LBB0_105
hid_pointer_LBB0_93:
        push 3
        jmp hid_pointer_LBB0_95
hid_pointer_LBB0_94:
        push 2
hid_pointer_LBB0_95:
        pop rax
        test r14d, r14d
        jne hid_pointer_LBB0_105
        jmp hid_pointer_LBB0_110
hid_pointer_LBB0_97:
        push 4
        jmp hid_pointer_LBB0_104
hid_pointer_LBB0_98:
        push 5
        jmp hid_pointer_LBB0_100
hid_pointer_LBB0_99:
        push 6
hid_pointer_LBB0_100:
        pop rax
        cmp dword[rbp - 68], 1
        je hid_pointer_LBB0_105
        jmp hid_pointer_LBB0_110
hid_pointer_LBB0_102:
        push 4
        pop rax
        cmp dword[rbp - 68], 2
        je hid_pointer_LBB0_105
        jmp hid_pointer_LBB0_110
hid_pointer_LBB0_103:
        push 36
hid_pointer_LBB0_104:
        pop rax
hid_pointer_LBB0_105:
        movzx ecx, word[rsi + 4]
        test ecx, ecx
        je hid_pointer_LBB0_107
        cmp dword[rbp - 72], ecx
        jne hid_pointer_LBB0_37
hid_pointer_LBB0_107:
        mov ecx, eax
        imul rcx, rcx, 12
        add rcx, qword[rbp - 152]
        cmp byte[rcx + 2], 0
        jne hid_pointer_LBB0_37
        cmp eax, 2
        setae al
        mov edx, r14d
        or dl, byte[rbp - 58]
        or dl, al
        test dl, 1
        je hid_pointer_LBB0_37
        mov eax, dword[rbp - 72]
        mov word[rsi + 4], ax
        mov eax, dword[rbp - 68]
        mov byte[rsi + 7], al
        mov eax, dword[rbp - 80]
        mov word[rcx], ax
        mov byte[rcx + 2], dil
        mov eax, dword[rbp - 116]
        mov byte[rcx + 3], al
        mov rax, qword[rbp - 128]
        mov dword[rcx + 4], eax
        mov rax, qword[rbp - 144]
        mov dword[rcx + 8], eax
hid_pointer_LBB0_110:
        mov esi, dword[rbp - 120]
        inc esi
        add dword[rbp - 80], edi
        jmp hid_pointer_LBB0_74
hid_pointer_LBB0_111:
        mov r10d, dword[rbp - 64]
        xor r11d, r11d
        jmp hid_pointer_LBB0_56
hid_pointer_LBB0_112:
        test ecx, ecx
        setne cl
        test rdi, rdi
        setne dl
        xor eax, eax
        or dl, cl
        jne hid_pointer_LBB0_152
        test r10d, r10d
        je hid_pointer_LBB0_117
        mov rsi, qword[rbp - 104]
        cmp dword[rsi], 0
        mov r11d, dword[rbp - 88]
        jne hid_pointer_LBB0_152
        cmp byte[rsi + 6], 0
        jne hid_pointer_LBB0_152
        mov ecx, 256
        jmp hid_pointer_LBB0_118
hid_pointer_LBB0_117:
        push 1
        pop rcx
        mov rsi, qword[rbp - 104]
        mov r11d, dword[rbp - 88]
hid_pointer_LBB0_118:
        xor edx, edx
        test r10d, r10d
        setne dl
        imul rdi, rdx, 464
        mov qword[rbp - 48], rdi
        add rdi, rsi
        mov r8, rdx
hid_pointer_LBB0_119:
        cmp rcx, r8
        je hid_pointer_LBB0_128
        mov r9b, byte[rdi + 6]
        test r9b, 1
        jne hid_pointer_LBB0_127
        cmp word[rdi + 4], 0
        je hid_pointer_LBB0_127
        mov r10d, dword[rdi]
        add r10d, 7
        shr r10d, 3
        cmp r8, 1
        sbb r10d, -1
        cmp r10d, r11d
        ja hid_pointer_LBB0_127
        cmp byte[rdi + 10], 0
        je hid_pointer_LBB0_126
        cmp byte[rdi + 22], 0
        je hid_pointer_LBB0_126
        mov r10b, byte[rdi + 23]
        xor r10b, byte[rdi + 11]
        test r10b, 2
        jne hid_pointer_LBB0_127
hid_pointer_LBB0_126:
        or r9b, 2
        mov byte[rdi + 6], r9b
hid_pointer_LBB0_127:
        inc r8
        add rdi, 464
        jmp hid_pointer_LBB0_119
hid_pointer_LBB0_128:
        mov rdi, qword[rbp - 48]
        add rdi, rsi
        add rdi, 4
        mov r8, rcx
        sub r8, rdx
        mov r9, rdx
hid_pointer_LBB0_129:
        cmp r9, rcx
        je hid_pointer_LBB0_152
        imul r11, r9, 464
        test byte[rsi + r11 + 6], 2
        je hid_pointer_LBB0_143
        add r11, rsi
        cmp byte[r11 + 10], 0
        je hid_pointer_LBB0_143
        xor ebx, ebx
        cmp byte[r11 + 7], 0
        sete bl
        xor r14d, r14d
        mov r15, r8
        mov r12, rdi
        xor r10d, r10d
hid_pointer_LBB0_133:
        sub r15, 1
        jb hid_pointer_LBB0_141
        test byte[r12 + 2], 2
        je hid_pointer_LBB0_140
        movzx r13d, word[r12]
        cmp r13w, word[r11 + 4]
        jne hid_pointer_LBB0_140
        cmp byte[r12 + 18], 0
        je hid_pointer_LBB0_138
        mov sil, byte[r12 + 19]
        xor sil, byte[r11 + 11]
        xor r13d, r13d
        test sil, 2
        sete r13b
        jmp hid_pointer_LBB0_139
hid_pointer_LBB0_138:
        xor r13d, r13d
hid_pointer_LBB0_139:
        or r14d, r13d
        xor esi, esi
        cmp byte[r12 + 54], 0
        setne sil
        or ebx, esi
        movzx esi, r10b
        or r10b, 8
        cmp byte[r12 + 438], 0
        movzx r13d, r10b
        cmove r13d, esi
        mov esi, r13d
        or sil, 16
        cmp byte[r12 + 450], 0
        movzx r10d, sil
        cmove r10d, r13d
hid_pointer_LBB0_140:
        add r12, 464
        jmp hid_pointer_LBB0_133
hid_pointer_LBB0_141:
        test r14d, r14d
        mov rsi, qword[rbp - 104]
        je hid_pointer_LBB0_143
        test ebx, ebx
        jne hid_pointer_LBB0_144
hid_pointer_LBB0_143:
        inc r9
        jmp hid_pointer_LBB0_129
hid_pointer_LBB0_144:
        movzx edi, word[r11 + 4]
        test di, di
        je hid_pointer_LBB0_151
        or r10b, 4
        mov rax, qword[rbp - 48]
        add rsi, rax
        add rsi, 6
        sub rcx, rdx
        push 1
        pop rax
hid_pointer_LBB0_146:
        sub rcx, 1
        jb hid_pointer_LBB0_152
        mov dl, byte[rsi]
        test dl, 2
        je hid_pointer_LBB0_150
        cmp di, word[rsi - 2]
        jne hid_pointer_LBB0_150
        or dl, r10b
        mov byte[rsi], dl
hid_pointer_LBB0_150:
        add rsi, 464
        jmp hid_pointer_LBB0_146
hid_pointer_LBB0_151:
        xor eax, eax
hid_pointer_LBB0_152:
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
field_usage:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        sub ecx, dword[rdi + 136]
        jae hid_pointer_LBB1_2
        mov eax, esi
        mov eax, dword[rdi + 4*rax]
        jmp hid_pointer_LBB1_6
hid_pointer_LBB1_2:
        xor eax, eax
        cmp dword[rdi + 140], 0
        je hid_pointer_LBB1_6
        cmp dword[rdi + 144], 0
        je hid_pointer_LBB1_6
        mov edx, dword[rdi + 128]
        mov edi, dword[rdi + 132]
        mov esi, edi
        sub esi, edx
        setb r8b
        xor edi, edx
        cmp edi, 65536
        setae dil
        or dil, r8b
        jne hid_pointer_LBB1_6
        add edx, ecx
        xor eax, eax
        cmp ecx, esi
        cmovbe eax, edx
hid_pointer_LBB1_6:
        pop rbp
        ret
hid_pointer_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdx
        mov qword[rbp - 56], rdi
        test byte[rdx + 6], 4
        jne hid_pointer_LBB2_5
        mov dword[rbp - 60], 0
        test esi, esi
        je hid_pointer_LBB2_43
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax]
        test rax, rax
        je hid_pointer_LBB2_43
        imul rax, rax, 464
        test byte[rbx + rax + 6], 4
        je hid_pointer_LBB2_43
        inc qword[rbp - 56]
        add rbx, rax
        dec esi
hid_pointer_LBB2_5:
        mov eax, dword[rbx]
        add eax, 7
        shr eax, 3
        mov dword[rbp - 60], 0
        cmp esi, eax
        jb hid_pointer_LBB2_43
        mov qword[rbp - 104], r8
        lea rsi, [rbx + 8]
        lea rdx, [rcx + 16]
        mov r14, qword[rbp - 56]
        mov rdi, r14
        mov qword[rbp - 96], rdx
        mov qword[rbp - 48], rcx
        call decode_axis
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rax
        lea rsi, [rbx + 20]
        mov rax, qword[rbp - 48]
        lea rdx, [rax + 20]
        mov rdi, r14
        mov qword[rbp - 88], rdx
        call decode_axis
        mov r15, qword[rbp - 48]
        mov qword[rbp - 80], rax
        mov qword[r15 + 8], rax
        and dword[r15 + 32], 0
        and dword[r15 + 24], 0
        mov qword[rbp - 112], rbx
        lea r14, [rbx + 56]
        mov qword[rbp - 72], 0
        push 1
        pop rax
        mov dword[rbp - 60], eax
        xor ebx, ebx
        xor r13d, r13d
hid_pointer_LBB2_7:
        cmp r13, 32
        je hid_pointer_LBB2_12
        cmp byte[r14 + 2], 0
        je hid_pointer_LBB2_11
        push 1
        pop r12
        mov ecx, r13d
        shl r12d, cl
        bts ebx, r13d
        mov dword[r15 + 32], ebx
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        call read_field
        test rax, rax
        je hid_pointer_LBB2_11
        mov rax, qword[rbp - 72]
        or eax, r12d
        mov qword[rbp - 72], rax
        mov dword[r15 + 24], eax
hid_pointer_LBB2_11:
        inc r13
        add r14, 12
        jmp hid_pointer_LBB2_7
hid_pointer_LBB2_12:
        mov r13, qword[rbp - 112]
        lea rsi, [r13 + 32]
        push -1
        pop rdx
        mov r14, qword[rbp - 56]
        mov rdi, r14
        call decode_wheel
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 28], eax
        lea rsi, [r13 + 44]
        mov rdi, r14
        push 1
        pop rdx
        call decode_wheel
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 36], eax
        mov r14b, byte[r13 + 7]
        test r14b, r14b
        je hid_pointer_LBB2_43
        cmp byte[r13 + 442], 0
        mov r15, qword[rbp - 104]
        je hid_pointer_LBB2_16
        lea rsi, [r13 + 440]
        mov r12d, dword[r15 + 20]
        mov eax, r12d
        and eax, -2
        mov dword[r15 + 20], eax
        mov rdi, qword[rbp - 56]
        call read_field
        mov rdi, qword[rbp - 48]
        test rax, rax
        je hid_pointer_LBB2_16
        or r12d, 1
        mov dword[r15 + 20], r12d
hid_pointer_LBB2_16:
        cmp byte[r13 + 454], 0
        je hid_pointer_LBB2_19
        lea rsi, [r13 + 452]
        mov r12d, dword[r15 + 20]
        mov eax, r12d
        and eax, -3
        mov dword[r15 + 20], eax
        mov rdi, qword[rbp - 56]
        call read_field
        mov rdi, qword[rbp - 48]
        test rax, rax
        je hid_pointer_LBB2_19
        or r12d, 2
        mov dword[r15 + 20], r12d
hid_pointer_LBB2_19:
        mov eax, ebx
        not eax
        and eax, dword[r15 + 16]
        or eax, dword[rbp - 72]
        mov dword[r15 + 16], eax
        mov dl, byte[r13 + 6]
        test dl, 8
        je hid_pointer_LBB2_21
        mov cl, 1
        test byte[r15 + 20], 1
        je hid_pointer_LBB2_24
hid_pointer_LBB2_21:
        test dl, 16
        jne hid_pointer_LBB2_23
        xor ecx, ecx
        jmp hid_pointer_LBB2_24
hid_pointer_LBB2_23:
        test byte[r15 + 20], 2
        sete cl
hid_pointer_LBB2_24:
        xor edx, edx
        cmp r14b, 2
        jne hid_pointer_LBB2_27
        and ebx, 1
        je hid_pointer_LBB2_27
        test byte[rbp - 72], 1
        sete dl
hid_pointer_LBB2_27:
        or dl, cl
        test dl, 1
        je hid_pointer_LBB2_29
        and dword[r15 + 24], 0
        and qword[r15 + 8], 0
        and dword[r15 + 16], 0
        xor eax, eax
        jmp hid_pointer_LBB2_33
hid_pointer_LBB2_29:
        mov rdx, qword[rbp - 96]
        mov edx, dword[rdx]
        test edx, edx
        je hid_pointer_LBB2_31
        mov esi, dword[rdi]
        mov dword[r15], esi
        mov dword[r15 + 8], edx
hid_pointer_LBB2_31:
        mov rdx, qword[rbp - 88]
        mov edx, dword[rdx]
        test edx, edx
        je hid_pointer_LBB2_33
        mov rsi, qword[rbp - 80]
        mov dword[r15 + 4], esi
        mov dword[r15 + 12], edx
hid_pointer_LBB2_33:
        mov esi, dword[r15 + 8]
        test esi, esi
        je hid_pointer_LBB2_35
        cmp dword[r15 + 12], 0
        setne dl
        jmp hid_pointer_LBB2_36
hid_pointer_LBB2_35:
        xor edx, edx
hid_pointer_LBB2_36:
        test cl, cl
        jne hid_pointer_LBB2_39
        cmp r14b, 2
        jne hid_pointer_LBB2_44
        mov ecx, eax
        and cl, dl
        test cl, 1
        jne hid_pointer_LBB2_44
hid_pointer_LBB2_39:
        and qword[rdi + 8], 0
        and qword[rdi], 0
        and qword[rdi + 16], 0
        and dword[rdi + 36], 0
        xor ecx, ecx
        push 28
hid_pointer_LBB2_40:
        pop rsi
        mov dword[rdi + rsi], ecx
hid_pointer_LBB2_42:
        test eax, eax
        setne cl
        and cl, dl
        xor esi, esi
        test dl, dl
        cmovne esi, eax
        movzx eax, cl
        mov dword[r15 + 24], eax
        mov dword[rdi + 24], esi
        mov dword[rdi + 32], 7
hid_pointer_LBB2_43:
        mov eax, dword[rbp - 60]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hid_pointer_LBB2_44:
        test eax, eax
        setne cl
        and cl, dl
        cmp cl, 1
        jne hid_pointer_LBB2_42
        cmp dword[r15 + 24], 0
        jne hid_pointer_LBB2_42
        mov ecx, dword[r15]
        mov qword[rdi], rcx
        mov ecx, dword[r15 + 4]
        mov qword[rdi + 8], rcx
        mov dword[rdi + 16], esi
        mov ecx, dword[r15 + 12]
        push 20
        jmp hid_pointer_LBB2_40
decode_axis:
        and dword[rdx], 0
        cmp byte[rsi + 2], 0
        je hid_pointer_LBB3_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rsi
        call read_field
        mov cl, byte[r14 + 3]
        test cl, 2
        jne hid_pointer_LBB3_5
        test cl, 1
        mov ecx, dword[r14 + 4]
        mov edx, dword[r14 + 8]
        movsxd rsi, ecx
        movsxd rdi, edx
        cmove rsi, rcx
        cmove rdi, rdx
        cmp rax, rsi
        cmovle rax, rsi
        cmp rax, rdi
        cmovge rax, rdi
        sub edi, esi
        mov dword[rbx], edi
        sub eax, esi
hid_pointer_LBB3_5:
        pop rbx
        pop r14
        pop rbp
        ret
hid_pointer_LBB3_1:
        xor eax, eax
        ret
read_field:
        push rbp
        mov rbp, rsp
        movzx r9d, word[rsi]
        mov r8d, r9d
        and r8d, 7
        movzx edx, byte[rsi + 2]
        lea r10d, [rdx + r8]
        add r10d, 7
        shr r9d, 3
        add r9, rdi
        and r10d, -8
        xor ecx, ecx
        xor eax, eax
hid_pointer_LBB4_1:
        cmp r10, rcx
        je hid_pointer_LBB4_2
        movzx edi, byte[r9]
        shl rdi, cl
        or rax, rdi
        add rcx, 8
        inc r9
        jmp hid_pointer_LBB4_1
hid_pointer_LBB4_2:
        push 1
        pop rdi
        mov ecx, edx
        shl rdi, cl
        mov ecx, r8d
        shr rax, cl
        lea rcx, [rdi - 1]
        and rax, rcx
        test byte[rsi + 3], 1
        je hid_pointer_LBB4_4
        lea ecx, [rdx - 1]
        mov rdx, rax
        shr rdx, cl
        test rdx, rdx
        cmove rdi, rdx
        sub rax, rdi
hid_pointer_LBB4_4:
        pop rbp
        ret
decode_wheel:
        cmp byte[rsi + 2], 0
        je hid_pointer_LBB5_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rbx, edx
        call read_field
        imul rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp hid_pointer_LBB5_3
hid_pointer_LBB5_1:
        xor eax, eax
hid_pointer_LBB5_3:
        cmp rax, -126
        push -127
        pop rcx
        cmovge rcx, rax
        cmp rcx, 127
        push 127
        pop rax
        cmovl rax, rcx
        ret
