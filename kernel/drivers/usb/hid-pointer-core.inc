; Generated native x86-64 assembly.
hid_pointer_parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 728
        mov r8d, ecx
        mov r14, rdx
        and qword[rbp - 756], 0
        and dword[rbp - 760], 0
        mov r15, rdi
        and qword[rbp - 768], 0
        and qword[rbp - 748], 0
        lea r9, [rbp - 508]
        and qword[r9 + 256], 0
        mov eax, 256
        mov qword[rbp - 192], rax
        push 4
        pop r10
        mov dword[rbp - 140], 0
        xor ecx, ecx
        mov dword[rbp - 172], 0
        mov dword[rbp - 52], 0
        mov dword[rbp - 124], 0
        xor r11d, r11d
        xor edx, edx
        mov dword[rbp - 84], r8d
hid_pointer_LBB0_1:
        test esi, esi
        je hid_pointer_LBB0_188
        movzx r12d, byte[r15]
        inc r15
        lea edi, [rsi - 1]
        cmp r12d, 254
        jne hid_pointer_LBB0_6
        xor r12d, r12d
        cmp esi, 3
        jb hid_pointer_LBB0_201
        movzx eax, byte[r15]
        add esi, -3
        cmp esi, eax
        jb hid_pointer_LBB0_201
        add rax, 2
        mov ebx, eax
        jmp hid_pointer_LBB0_93
hid_pointer_LBB0_6:
        mov eax, r12d
        and eax, 3
        cmp eax, 3
        mov ebx, eax
        cmove ebx, r10d
        cmp ebx, edi
        ja hid_pointer_LBB0_200
        mov dword[rbp - 60], r12d
        mov dword[rbp - 44], edi
        mov dword[rbp - 48], ecx
        mov qword[rbp - 80], rdx
        lea r12, [rdx + rbp]
        add r12, -768
        mov ecx, ebx
        mov qword[rbp - 72], rcx
        lea edx, [8*rbx]
        xor ecx, ecx
        mov rsi, r15
        xor r13d, r13d
hid_pointer_LBB0_8:
        cmp rdx, rcx
        je hid_pointer_LBB0_10
        movzx edi, byte[rsi]
        shl edi, cl
        or r13d, edi
        add rcx, 8
        inc rsi
        jmp hid_pointer_LBB0_8
hid_pointer_LBB0_10:
        cmp ebx, 1
        jne hid_pointer_LBB0_12
        movsx edx, r13b
        jmp hid_pointer_LBB0_13
hid_pointer_LBB0_12:
        cmp ebx, 2
        movsx edx, r13w
        cmovne edx, r13d
hid_pointer_LBB0_13:
        mov esi, dword[rbp - 60]
        mov ecx, esi
        and cl, -4
        cmp cl, -64
        je hid_pointer_LBB0_45
        mov ecx, esi
        and ecx, -4
        cmp ecx, 8
        je hid_pointer_LBB0_30
        cmp ecx, 20
        je hid_pointer_LBB0_53
        cmp ecx, 24
        je hid_pointer_LBB0_39
        cmp ecx, 36
        je hid_pointer_LBB0_32
        cmp ecx, 40
        je hid_pointer_LBB0_59
        cmp ecx, 116
        je hid_pointer_LBB0_41
        cmp ecx, 128
        je hid_pointer_LBB0_62
        cmp ecx, 132
        je hid_pointer_LBB0_49
        cmp ecx, 144
        je hid_pointer_LBB0_54
        cmp ecx, 148
        je hid_pointer_LBB0_51
        cmp ecx, 160
        je hid_pointer_LBB0_33
        cmp ecx, 164
        je hid_pointer_LBB0_47
        cmp ecx, 180
        je hid_pointer_LBB0_43
        cmp ecx, 4
        jne hid_pointer_LBB0_87
        cmp r13d, 65535
        mov ecx, dword[rbp - 48]
        ja hid_pointer_LBB0_200
        mov dword[r12], r13d
        jmp hid_pointer_LBB0_88
hid_pointer_LBB0_30:
        cmp dword[rbp - 248], 0
        jne hid_pointer_LBB0_200
        mov edx, dword[r12]
        shl edx, 16
        xor r12d, r12d
        cmp eax, 3
        cmove edx, r12d
        or edx, r13d
        mov rdi, r9
        mov esi, edx
        mov r13, r9
        mov dword[rbp - 56], r11d
        call append_range
        mov esi, dword[rbp - 60]
        mov r11d, dword[rbp - 56]
        push 4
        pop r10
        mov r9, r13
        mov r8d, dword[rbp - 84]
        test eax, eax
        mov ecx, dword[rbp - 48]
        mov rdx, qword[rbp - 80]
        mov edi, dword[rbp - 44]
        mov rax, qword[rbp - 72]
        je hid_pointer_LBB0_201
        jmp hid_pointer_LBB0_90
hid_pointer_LBB0_32:
        mov dword[r12 + 20], edx
        mov dword[r12 + 24], r13d
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_33:
        mov dword[rbp - 56], r11d
        mov r12, r9
        mov rdi, r9
        xor esi, esi
        call field_usage
        mov cl, 1
        lea edx, [rax - 65537]
        cmp edx, 2
        jb hid_pointer_LBB0_68
        lea edx, [rax - 65542]
        cmp edx, 2
        mov r8d, dword[rbp - 84]
        mov r9, r12
        push 4
        pop r10
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        jb hid_pointer_LBB0_67
        cmp eax, 851972
        je hid_pointer_LBB0_79
        cmp eax, 851970
        je hid_pointer_LBB0_78
        cmp eax, 786433
        jne hid_pointer_LBB0_80
        push 3
        jmp hid_pointer_LBB0_81
hid_pointer_LBB0_39:
        cmp dword[rbp - 248], 0
        jne hid_pointer_LBB0_200
        mov ecx, dword[r12]
        shl ecx, 16
        cmp eax, 3
        mov eax, 0
        cmove ecx, eax
        or ecx, r13d
        mov dword[rbp - 244], ecx
        mov dword[rbp - 248], 1
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_41:
        cmp r13d, 32
        ja hid_pointer_LBB0_200
        mov dword[r12 + 4], r13d
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_43:
        mov rdx, qword[rbp - 80]
        test rdx, rdx
        mov ecx, dword[rbp - 48]
        mov edi, dword[rbp - 44]
        mov rax, qword[rbp - 72]
        je hid_pointer_LBB0_200
        add rdx, -28
        jmp hid_pointer_LBB0_90
hid_pointer_LBB0_45:
        test r11d, r11d
        je hid_pointer_LBB0_200
        mov edx, dword[rbp - 124]
        cmp r11d, edx
        mov eax, 0
        mov ecx, dword[rbp - 48]
        cmove ecx, eax
        cmove edx, eax
        mov dword[rbp - 124], edx
        dec r11d
        jmp hid_pointer_LBB0_88
hid_pointer_LBB0_47:
        mov rdx, qword[rbp - 80]
        cmp rdx, 224
        je hid_pointer_LBB0_200
        mov eax, dword[r12 + 24]
        mov dword[rbp + rdx - 716], eax
        mov rax, qword[r12 + 16]
        mov qword[rbp + rdx - 724], rax
        mov rax, qword[r12]
        mov rcx, qword[r12 + 8]
        mov qword[rbp + rdx - 732], rcx
        mov qword[rbp + rdx - 740], rax
        add rdx, 28
        mov ecx, dword[rbp - 48]
        jmp hid_pointer_LBB0_89
hid_pointer_LBB0_49:
        lea eax, [r13 - 256]
        cmp eax, -255
        jb hid_pointer_LBB0_200
        mov dword[r12 + 12], r13d
        push 1
        pop rax
        mov dword[rbp - 140], eax
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_51:
        cmp r13d, 8192
        ja hid_pointer_LBB0_200
        mov dword[r12 + 8], r13d
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_53:
        mov dword[r12 + 16], edx
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_54:
        mov eax, dword[r12 + 4]
        mov ecx, dword[r12 + 12]
        imul rdx, rcx, 888
        lea rcx, [r14 + rdx]
        mov qword[rbp - 120], rcx
        cmp dword[rbp - 48], 0
        setne cl
        cmp dword[rbp - 52], 4
        sete sil
        test eax, eax
        je hid_pointer_LBB0_57
        mov edi, dword[r12 + 8]
        mov dword[rbp - 96], edi
        test edi, edi
        je hid_pointer_LBB0_57
        movzx edx, byte[r14 + rdx + 840]
        mov edi, dword[rbp - 96]
        imul edi, eax
        add edi, edx
        cmp edi, 120
        jbe hid_pointer_LBB0_69
hid_pointer_LBB0_57:
        mov rax, qword[rbp - 120]
        mov byte[rax + 840], -1
hid_pointer_LBB0_58:
        mov ecx, dword[rbp - 48]
        mov rdx, qword[rbp - 80]
        mov edi, dword[rbp - 44]
        mov rax, qword[rbp - 72]
        mov esi, dword[rbp - 60]
        jmp hid_pointer_LBB0_90
hid_pointer_LBB0_59:
        cmp dword[rbp - 248], 0
        je hid_pointer_LBB0_200
        mov edx, dword[r12]
        shl edx, 16
        xor r12d, r12d
        cmp eax, 3
        mov esi, dword[rbp - 244]
        cmove edx, r12d
        or edx, r13d
        mov rdi, r9
        mov r13, r9
        mov dword[rbp - 56], r11d
        call append_range
        mov esi, dword[rbp - 60]
        mov r11d, dword[rbp - 56]
        push 4
        pop r10
        mov r8d, dword[rbp - 84]
        test eax, eax
        mov ecx, dword[rbp - 48]
        mov rdx, qword[rbp - 80]
        mov edi, dword[rbp - 44]
        mov rax, qword[rbp - 72]
        je hid_pointer_LBB0_201
        mov r9, r13
        and dword[rbp - 248], 0
        jmp hid_pointer_LBB0_90
hid_pointer_LBB0_62:
        mov edx, dword[r12 + 4]
        test edx, edx
        je hid_pointer_LBB0_87
        mov eax, dword[r12 + 8]
        mov dword[rbp - 120], eax
        test eax, eax
        mov ecx, dword[rbp - 48]
        je hid_pointer_LBB0_88
        mov eax, dword[r12 + 12]
        imul rax, rax, 888
        mov qword[rbp - 168], rax
        lea rdi, [r14 + rax]
        mov al, byte[rdi + 6]
        test al, 1
        jne hid_pointer_LBB0_88
        movzx ecx, word[rdi]
        mov qword[rbp - 96], rdi
        mov dword[rbp - 112], ecx
        movzx edi, cx
        mov ecx, dword[rbp - 120]
        mov qword[rbp - 136], rdx
        imul ecx, edx
        mov edx, 8192
        mov dword[rbp - 152], edi
        sub edx, edi
        cmp ecx, edx
        jbe hid_pointer_LBB0_84
        or al, 1
        mov rcx, qword[rbp - 96]
        mov byte[rcx + 6], al
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_67:
        mov edx, r10d
        jmp hid_pointer_LBB0_82
hid_pointer_LBB0_68:
        mov r8d, dword[rbp - 84]
        mov r9, r12
        push 4
        pop r10
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        xor edx, edx
        jmp hid_pointer_LBB0_82
hid_pointer_LBB0_69:
        mov r12, qword[rbp - 120]
        mov byte[r12 + 840], dil
        test r13b, 1
        jne hid_pointer_LBB0_58
        and cl, sil
        and r13d, 6
        cmp r13d, 2
        setne sil
        xor cl, 1
        or cl, sil
        jne hid_pointer_LBB0_57
        cmp eax, 1
        jne hid_pointer_LBB0_57
        mov dword[rbp - 56], r11d
        inc dl
        movzx eax, dl
        mov qword[rbp - 112], rax
        xor esi, esi
hid_pointer_LBB0_73:
        cmp dword[rbp - 96], esi
        je hid_pointer_LBB0_108
        mov rdi, r9
        mov r13, rsi
        mov r12d, r10d
        call field_usage
        mov r10d, r12d
        lea r9, [rbp - 508]
        add eax, -524289
        cmp eax, 4
        mov r8d, dword[rbp - 84]
        mov r11d, dword[rbp - 56]
        ja hid_pointer_LBB0_57
        cmp eax, 2
        mov rsi, r13
        ja hid_pointer_LBB0_77
        mov rcx, qword[rbp - 112]
        add ecx, esi
        mov eax, eax
        mov rdx, qword[rbp - 120]
        mov byte[rdx + rax + 841], cl
hid_pointer_LBB0_77:
        inc esi
        jmp hid_pointer_LBB0_73
hid_pointer_LBB0_78:
        push 1
        jmp hid_pointer_LBB0_81
hid_pointer_LBB0_79:
        push 2
        jmp hid_pointer_LBB0_81
hid_pointer_LBB0_80:
        xor ecx, ecx
        push -1
hid_pointer_LBB0_81:
        pop rdx
hid_pointer_LBB0_82:
        inc r11d
        xor r13d, 1
        or r13d, dword[rbp - 124]
        sete al
        and al, cl
        cmp al, 1
        jne hid_pointer_LBB0_87
        mov eax, dword[rbp - 172]
        inc eax
        mov dword[rbp - 172], eax
        mov ecx, eax
        mov dword[rbp - 52], edx
        mov dword[rbp - 124], r11d
        jmp hid_pointer_LBB0_88
hid_pointer_LBB0_84:
        add ecx, dword[rbp - 112]
        mov rdi, qword[rbp - 96]
        mov word[rdi], cx
        mov edx, dword[rbp - 48]
        test edx, edx
        sete al
        cmp dword[rbp - 52], 4
        setne cl
        or cl, al
        jne hid_pointer_LBB0_94
        test r13b, 5
        je hid_pointer_LBB0_106
        mov dword[rbp - 52], r10d
hid_pointer_LBB0_87:
        mov ecx, dword[rbp - 48]
hid_pointer_LBB0_88:
        mov rdx, qword[rbp - 80]
hid_pointer_LBB0_89:
        mov edi, dword[rbp - 44]
        mov rax, qword[rbp - 72]
hid_pointer_LBB0_90:
        test sil, 12
        jne hid_pointer_LBB0_93
        cmp dword[rbp - 248], 0
        jne hid_pointer_LBB0_200
        and dword[rbp - 252], 0
hid_pointer_LBB0_93:
        add r15, rax
        sub edi, ebx
        mov esi, edi
        jmp hid_pointer_LBB0_1
hid_pointer_LBB0_94:
        test edx, edx
        mov ecx, edx
        je hid_pointer_LBB0_88
        mov eax, r13d
        and eax, 1
        jne hid_pointer_LBB0_88
        cmp dword[rbp - 52], 3
        jne hid_pointer_LBB0_99
        mov dword[rbp - 56], r11d
        mov r8d, r13d
        and r8d, 2
        mov rsi, r12
        mov rdx, r9
        mov ecx, dword[rbp - 152]
        call record_media
        mov eax, r13d
        not eax
        test al, 6
        jne hid_pointer_LBB0_135
        lea rdi, [rbp - 508]
        mov esi, 787000
        call usage_index
        test eax, eax
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
        push 4
        pop r10
        mov r11d, dword[rbp - 56]
        mov ecx, dword[rbp - 48]
        mov esi, dword[rbp - 60]
        mov rdi, qword[rbp - 96]
        js hid_pointer_LBB0_140
hid_pointer_LBB0_99:
        mov rdx, qword[rbp - 136]
hid_pointer_LBB0_100:
        movzx eax, word[rdi + 4]
        test eax, eax
        je hid_pointer_LBB0_111
        cmp ecx, eax
        je hid_pointer_LBB0_111
        movzx eax, word[rdi + 2]
        test ax, ax
        jne hid_pointer_LBB0_105
        mov rcx, qword[rbp - 192]
        cmp ecx, 288
        je hid_pointer_LBB0_137
        mov eax, ecx
        inc ecx
        mov word[rdi + 2], ax
        mov qword[rbp - 192], rcx
        mov ecx, dword[rbp - 48]
hid_pointer_LBB0_105:
        movzx eax, ax
        imul rdi, rax, 888
        add rdi, r14
        jmp hid_pointer_LBB0_100
hid_pointer_LBB0_106:
        mov dword[rbp - 56], r11d
        and r13d, 2
        mov eax, dword[rdi + 820]
        mov dword[rbp - 52], eax
        cmp eax, 12
        mov rdx, qword[rbp - 136]
        jbe hid_pointer_LBB0_120
hid_pointer_LBB0_107:
        mov rdi, qword[rbp - 96]
        mov rsi, r12
        lea r12, [rbp - 508]
        mov rdx, r12
        mov ecx, dword[rbp - 152]
        mov r8d, r13d
        call record_media
        mov r9, r12
        push 4
        pop r10
hid_pointer_LBB0_108:
        mov dword[rbp - 52], r10d
hid_pointer_LBB0_109:
        mov r8d, dword[rbp - 84]
hid_pointer_LBB0_110:
        mov r11d, dword[rbp - 56]
        jmp hid_pointer_LBB0_58
hid_pointer_LBB0_111:
        mov al, byte[rdi + 6]
        test al, 1
        jne hid_pointer_LBB0_88
        test r13b, 2
        mov qword[rbp - 96], rdi
        jne hid_pointer_LBB0_138
        and r13d, 4
        or r13d, dword[rbp - 52]
        jne hid_pointer_LBB0_88
        mov dword[rbp - 56], r11d
        mov ecx, 589825
        push 58
        pop r13
hid_pointer_LBB0_115:
        cmp r13, 442
        je hid_pointer_LBB0_186
        and dword[rbp - 216], 0
        and qword[rbp - 224], 0
        lea rdi, [rbp - 224]
        mov rsi, r12
        mov rdx, r9
        mov dword[rbp - 120], ecx
        mov r8d, dword[rbp - 152]
        xor r9d, r9d
        call record_control
        mov rdx, qword[rbp - 96]
        test eax, eax
        mov r8d, dword[rbp - 84]
        push 4
        pop r10
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        je hid_pointer_LBB0_119
        cmp byte[rdx + r13], 0
        jne hid_pointer_LBB0_187
        lea rax, [rdx + r13]
        add rax, -2
        mov ecx, dword[rbp - 216]
        mov dword[rax + 8], ecx
        mov rcx, qword[rbp - 224]
        mov qword[rax], rcx
        mov eax, dword[rbp - 48]
        mov word[rdx + 4], ax
        mov byte[rdx + 7], 0
hid_pointer_LBB0_119:
        add r13, 12
        mov ecx, dword[rbp - 120]
        inc ecx
        lea r9, [rbp - 508]
        jmp hid_pointer_LBB0_115
hid_pointer_LBB0_120:
        test r13d, r13d
        jne hid_pointer_LBB0_122
        cmp dword[r12 + 16], 65535
        ja hid_pointer_LBB0_107
hid_pointer_LBB0_122:
        mov eax, dword[rbp - 252]
        mov rcx, qword[rbp - 96]
        add rcx, 700
        mov qword[rbp - 160], rcx
        mov ecx, r13d
        shr ecx, 1
        mov dword[rbp - 200], ecx
        xor edi, edi
        xor r8d, r8d
        mov qword[rbp - 184], rax
hid_pointer_LBB0_123:
        cmp rax, rdi
        je hid_pointer_LBB0_107
        mov r10d, dword[rbp + 8*rdi - 508]
        mov r9d, dword[rbp + 8*rdi - 504]
        test r13d, r13d
        je hid_pointer_LBB0_126
        cmp dword[rbp - 120], r8d
        jbe hid_pointer_LBB0_107
hid_pointer_LBB0_126:
        sub r9d, r10d
        lea ecx, [r10 - 458984]
        cmp ecx, -232
        jb hid_pointer_LBB0_134
        lea ecx, [r9 + 1]
        mov r11d, 458984
        sub r11d, r10d
        cmp ecx, r11d
        cmovb r11d, ecx
        mov esi, dword[rbp - 52]
        test r13d, r13d
        mov qword[rbp - 168], r8
        jne hid_pointer_LBB0_131
        cmp dword[rbp - 52], 12
        je hid_pointer_LBB0_141
        mov ecx, dword[r12 + 16]
        add ecx, r8d
        cmp ecx, 65536
        jae hid_pointer_LBB0_141
        mov r8d, dword[rbp - 52]
        inc r8d
        mov dword[rbp - 52], r8d
        mov rdx, qword[rbp - 96]
        mov dword[rdx + 820], r8d
        imul rdx, rsi, 10
        mov rax, qword[rbp - 160]
        lea rsi, [rax + rdx]
        mov r8d, dword[rbp - 112]
        mov word[rax + rdx], r8w
        mov r8d, dword[rbp - 120]
        mov word[rax + rdx + 2], r8w
        jmp hid_pointer_LBB0_133
hid_pointer_LBB0_131:
        cmp dword[rbp - 52], 12
        je hid_pointer_LBB0_141
        mov ecx, dword[rbp - 120]
        sub ecx, r8d
        cmp r11d, ecx
        cmovae r11d, ecx
        mov eax, dword[rbp - 52]
        inc eax
        mov rcx, qword[rbp - 96]
        mov dword[rbp - 52], eax
        mov dword[rcx + 820], eax
        imul rcx, rsi, 10
        mov rax, rdx
        mov rdx, r8
        mov r8, qword[rbp - 160]
        lea rsi, [r8 + rcx]
        imul edx, eax
        add edx, dword[rbp - 112]
        mov word[r8 + rcx], dx
        mov word[r8 + rcx + 2], r11w
        xor ecx, ecx
hid_pointer_LBB0_133:
        mov word[rsi + 4], cx
        mov byte[rsi + 6], r10b
        add r11d, r10d
        dec r11b
        mov byte[rsi + 7], r11b
        mov rdx, qword[rbp - 136]
        mov byte[rsi + 8], dl
        mov eax, dword[rbp - 200]
        mov byte[rsi + 9], al
        mov rax, qword[rbp - 184]
        mov r8, qword[rbp - 168]
hid_pointer_LBB0_134:
        add r8d, r9d
        inc r8d
        inc rdi
        jmp hid_pointer_LBB0_123
hid_pointer_LBB0_135:
        push 3
        pop rax
        mov dword[rbp - 52], eax
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
hid_pointer_LBB0_136:
        push 4
        pop r10
        jmp hid_pointer_LBB0_110
hid_pointer_LBB0_137:
        mov rax, qword[rbp - 168]
        or byte[r14 + rax + 6], 1
        mov eax, 288
        mov qword[rbp - 192], rax
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_138:
        mov byte[rbp - 97], al
        movsxd rsi, dword[r12 + 16]
        lea ecx, [rdx - 1]
        mov rax, rsi
        sar rax, 63
        shr rax, cl
        shl rax, cl
        mov ecx, esi
        sar ecx, 31
        add ecx, edx
        push -1
        pop rdx
        shl rdx, cl
        shr r13d, 2
        and r13d, 1
        not rdx
        mov qword[rbp - 184], rsi
        test rsi, rsi
        js hid_pointer_LBB0_142
        mov r8d, dword[r12 + 24]
        jmp hid_pointer_LBB0_143
hid_pointer_LBB0_140:
        push 3
        pop rax
        mov dword[rbp - 52], eax
        jmp hid_pointer_LBB0_88
hid_pointer_LBB0_141:
        mov rax, qword[rbp - 96]
        mov dword[rax + 820], 13
        jmp hid_pointer_LBB0_107
hid_pointer_LBB0_142:
        movsxd r8, dword[r12 + 20]
hid_pointer_LBB0_143:
        mov r12d, dword[rbp - 52]
        mov dword[rbp - 56], r11d
        lea rcx, [rdi + 8]
        mov qword[rbp - 152], rcx
        mov r11, rdi
        mov rdi, qword[rbp - 184]
        cmp rax, rdi
        setg al
        cmp r8, rdx
        setg cl
        mov qword[rbp - 200], r8
        cmp r8, rdi
        setle dl
        or dl, cl
        or dl, al
        mov byte[rbp - 160], dl
        xor esi, esi
        cmp r12d, 3
        cmove r12d, esi
        mov dword[rbp - 208], r12d
        mov eax, r13d
        shld eax, edi, 1
        mov dword[rbp - 204], eax
        lea rax, [r11 + 464]
        mov qword[rbp - 240], rax
        lea rax, [r11 + 466]
        mov qword[rbp - 232], rax
        mov r12d, dword[rbp - 112]
hid_pointer_LBB0_144:
        cmp dword[rbp - 120], esi
        je hid_pointer_LBB0_109
        mov dword[rbp - 112], r12d
        mov r12d, r10d
        mov rdi, r9
        mov dword[rbp - 168], esi
        call field_usage
        mov ecx, dword[rbp - 52]
        test ecx, ecx
        je hid_pointer_LBB0_148
        cmp ecx, 3
        mov r10d, r12d
        mov rdi, qword[rbp - 96]
        mov rdx, qword[rbp - 136]
        jne hid_pointer_LBB0_150
        cmp eax, 787000
        sete cl
        push 3
        pop rax
        test r13b, cl
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        mov r12d, dword[rbp - 112]
        jne hid_pointer_LBB0_173
        jmp hid_pointer_LBB0_177
hid_pointer_LBB0_148:
        lea ecx, [rax - 589825]
        cmp ecx, 32
        setae cl
        or cl, r13b
        mov r10d, r12d
        mov rdi, qword[rbp - 96]
        mov rdx, qword[rbp - 136]
        jne hid_pointer_LBB0_160
        add eax, -589821
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        mov r12d, dword[rbp - 112]
        jmp hid_pointer_LBB0_173
hid_pointer_LBB0_150:
        test r13d, r13d
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        mov r12d, dword[rbp - 112]
        jne hid_pointer_LBB0_177
        cmp eax, 65584
        je hid_pointer_LBB0_165
        cmp eax, 852058
        je hid_pointer_LBB0_182
        cmp eax, 852016
        je hid_pointer_LBB0_181
        cmp eax, 852018
        je hid_pointer_LBB0_170
        cmp eax, 852019
        je hid_pointer_LBB0_178
        cmp eax, 852034
        je hid_pointer_LBB0_180
        cmp eax, 852036
        je hid_pointer_LBB0_179
        cmp eax, 852039
        jne hid_pointer_LBB0_163
        push 37
        jmp hid_pointer_LBB0_171
hid_pointer_LBB0_160:
        cmp eax, 65584
        mov r8d, dword[rbp - 84]
        lea r9, [rbp - 508]
        mov r11d, dword[rbp - 56]
        mov esi, dword[rbp - 60]
        mov r12d, dword[rbp - 112]
        je hid_pointer_LBB0_165
        cmp eax, 787000
        je hid_pointer_LBB0_166
        cmp eax, 65592
        je hid_pointer_LBB0_167
hid_pointer_LBB0_163:
        cmp eax, 65585
        jne hid_pointer_LBB0_177
        push 1
        jmp hid_pointer_LBB0_171
hid_pointer_LBB0_165:
        xor eax, eax
        jmp hid_pointer_LBB0_173
hid_pointer_LBB0_166:
        push 3
        jmp hid_pointer_LBB0_168
hid_pointer_LBB0_167:
        push 2
hid_pointer_LBB0_168:
        pop rax
        test r13d, r13d
        jne hid_pointer_LBB0_173
        jmp hid_pointer_LBB0_177
hid_pointer_LBB0_170:
        push 36
hid_pointer_LBB0_171:
        pop rax
hid_pointer_LBB0_173:
        mov ecx, eax
        imul rcx, rcx, 12
        mov rdx, qword[rbp - 152]
        cmp byte[rdx + rcx + 2], 0
        jne hid_pointer_LBB0_185
        test r13d, r13d
        sete dl
        cmp eax, 2
        setb al
        and al, dl
        test byte[rbp - 160], al
        jne hid_pointer_LBB0_185
        mov rdx, qword[rbp - 152]
        lea rax, [rdx + rcx]
        add rcx, rdx
        add rcx, 2
hid_pointer_LBB0_176:
        mov edx, dword[rbp - 48]
        mov word[rdi + 4], dx
        mov rdx, qword[rbp - 136]
        mov esi, dword[rbp - 208]
        mov byte[rdi + 7], sil
        mov word[rax], r12w
        mov byte[rcx], dl
        mov ecx, dword[rbp - 204]
        mov byte[rax + 3], cl
        mov rcx, qword[rbp - 184]
        mov dword[rax + 4], ecx
        mov rcx, qword[rbp - 200]
        mov dword[rax + 8], ecx
hid_pointer_LBB0_177:
        mov esi, dword[rbp - 168]
        inc esi
        add r12d, edx
        jmp hid_pointer_LBB0_144
hid_pointer_LBB0_178:
        mov eax, r10d
        cmp dword[rbp - 52], 2
        je hid_pointer_LBB0_173
        jmp hid_pointer_LBB0_177
hid_pointer_LBB0_179:
        push 5
        jmp hid_pointer_LBB0_183
hid_pointer_LBB0_180:
        mov eax, r10d
        jmp hid_pointer_LBB0_173
hid_pointer_LBB0_181:
        mov rcx, qword[rbp - 232]
        cmp byte[rcx], 0
        setne dl
        or dl, byte[rbp - 160]
        mov rax, qword[rbp - 240]
        test dl, 1
        mov rdx, qword[rbp - 136]
        je hid_pointer_LBB0_176
        jmp hid_pointer_LBB0_177
hid_pointer_LBB0_182:
        push 6
hid_pointer_LBB0_183:
        pop rax
        cmp dword[rbp - 52], 1
        je hid_pointer_LBB0_173
        jmp hid_pointer_LBB0_177
hid_pointer_LBB0_185:
        mov al, byte[rbp - 97]
        or al, 1
        mov byte[rdi + 6], al
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_186:
        mov r8d, dword[rbp - 84]
        jmp hid_pointer_LBB0_136
hid_pointer_LBB0_187:
        or byte[rdx + 6], 1
        lea r9, [rbp - 508]
        jmp hid_pointer_LBB0_87
hid_pointer_LBB0_188:
        or r11d, dword[rbp - 248]
        setne al
        test rdx, rdx
        setne cl
        xor r12d, r12d
        or cl, al
        jne hid_pointer_LBB0_201
        mov eax, dword[rbp - 140]
        test eax, eax
        je hid_pointer_LBB0_193
        cmp word[r14], 0
        jne hid_pointer_LBB0_201
        cmp byte[r14 + 6], 0
        jne hid_pointer_LBB0_201
        mov byte[r14 + 840], 0
        mov eax, dword[rbp - 140]
hid_pointer_LBB0_193:
        mov eax, eax
        mov rcx, rax
        mov rsi, qword[rbp - 192]
hid_pointer_LBB0_194:
        cmp rcx, 256
        je hid_pointer_LBB0_202
        imul rdx, rcx, 888
        test byte[r14 + rdx + 6], 1
        jne hid_pointer_LBB0_197
        add rdx, r14
        movzx edx, word[rdx]
        add edx, 7
        shr edx, 3
        cmp rcx, 1
        sbb edx, -1
        cmp edx, r8d
        jbe hid_pointer_LBB0_199
hid_pointer_LBB0_197:
        mov rdx, rcx
hid_pointer_LBB0_198:
        mov edx, edx
        imul rdx, rdx, 888
        or byte[r14 + rdx + 6], 1
        movzx edx, word[r14 + rdx + 2]
        test rdx, rdx
        jne hid_pointer_LBB0_198
hid_pointer_LBB0_199:
        inc rcx
        jmp hid_pointer_LBB0_194
hid_pointer_LBB0_200:
        xor r12d, r12d
hid_pointer_LBB0_201:
        mov eax, r12d
        add rsp, 728
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hid_pointer_LBB0_202:
        mov ecx, esi
        imul rdx, rax, 888
        lea rsi, [r14 + rdx]
        add rsi, 6
        mov rdi, rax
hid_pointer_LBB0_203:
        cmp rdi, rcx
        jae hid_pointer_LBB0_208
        mov r8b, byte[rsi]
        test r8b, 1
        jne hid_pointer_LBB0_207
        cmp word[rsi - 2], 0
        je hid_pointer_LBB0_207
        or r8b, 2
        mov byte[rsi], r8b
hid_pointer_LBB0_207:
        inc rdi
        add rsi, 888
        jmp hid_pointer_LBB0_203
hid_pointer_LBB0_208:
        lea rsi, [r14 + rdx]
        add rsi, 4
        xor r12d, r12d
        mov r8, rax
hid_pointer_LBB0_209:
        cmp r8, rcx
        jae hid_pointer_LBB0_228
        imul r9, r8, 888
        mov r10b, byte[r14 + r9 + 6]
        and r10b, 6
        cmp r10b, 2
        jne hid_pointer_LBB0_227
        add r9, r14
        cmp byte[r9 + 10], 0
        je hid_pointer_LBB0_227
        xor r11d, r11d
        cmp byte[r9 + 7], 0
        sete r11b
        xor ebx, ebx
        mov r15, rsi
        mov r13, rax
        xor r10d, r10d
hid_pointer_LBB0_213:
        cmp r13, rcx
        jae hid_pointer_LBB0_218
        test byte[r15 + 2], 2
        je hid_pointer_LBB0_217
        movzx edi, word[r15]
        cmp di, word[r9 + 4]
        jne hid_pointer_LBB0_217
        xor edi, edi
        cmp byte[r15 + 18], 0
        setne dil
        or ebx, edi
        xor edi, edi
        cmp byte[r15 + 54], 0
        setne dil
        or r11d, edi
        movzx edi, r10b
        or r10b, 8
        cmp byte[r15 + 438], 0
        movzx r10d, r10b
        cmove r10d, edi
        mov edi, r10d
        or dil, 16
        cmp byte[r15 + 450], 0
        movzx edi, dil
        cmove edi, r10d
        mov r10d, edi
        or r10b, 32
        cmp byte[r15 + 462], 0
        movzx r10d, r10b
        cmove r10d, edi
hid_pointer_LBB0_217:
        inc r13
        add r15, 888
        jmp hid_pointer_LBB0_213
hid_pointer_LBB0_218:
        test ebx, ebx
        je hid_pointer_LBB0_227
        test r11d, r11d
        je hid_pointer_LBB0_227
        or r10b, 4
        mov r11, rsi
        mov rbx, rax
hid_pointer_LBB0_221:
        cmp rbx, rcx
        jae hid_pointer_LBB0_226
        mov r15b, byte[r11 + 2]
        test r15b, 2
        je hid_pointer_LBB0_225
        movzx edi, word[r11]
        cmp di, word[r9 + 4]
        jne hid_pointer_LBB0_225
        or r15b, r10b
        mov byte[r11 + 2], r15b
        mov word[r11 + 840], r8w
hid_pointer_LBB0_225:
        inc rbx
        add r11, 888
        jmp hid_pointer_LBB0_221
hid_pointer_LBB0_226:
        push 1
        pop r12
hid_pointer_LBB0_227:
        inc r8
        jmp hid_pointer_LBB0_209
hid_pointer_LBB0_228:
        add rdx, r14
        add rdx, 6
        push 9
        pop rsi
hid_pointer_LBB0_229:
        cmp rax, rcx
        jae hid_pointer_LBB0_240
        mov r8b, byte[rdx]
        mov dil, byte[rdx + 1]
        mov r9d, r8d
        and r9b, 6
        xor r9b, 2
        or r9b, dil
        jne hid_pointer_LBB0_234
        cmp byte[rdx + 4], 0
        jne hid_pointer_LBB0_234
        cmp byte[rdx + 16], 0
        jne hid_pointer_LBB0_234
        or r8b, 4
        mov byte[rdx], r8b
        mov word[rdx + 838], ax
        test r12d, r12d
        cmove r12d, esi
hid_pointer_LBB0_234:
        test rax, rax
        je hid_pointer_LBB0_239
        and r8b, 4
        je hid_pointer_LBB0_239
        test dil, dil
        je hid_pointer_LBB0_238
        movzx edi, word[rdx + 838]
        cmp rax, rdi
        jne hid_pointer_LBB0_239
hid_pointer_LBB0_238:
        movzx edi, word[r14 + 846]
        mov word[rdx + 840], di
        mov word[r14 + 846], ax
hid_pointer_LBB0_239:
        inc rax
        add rdx, 888
        jmp hid_pointer_LBB0_229
hid_pointer_LBB0_240:
        xor eax, eax
        mov esi, dword[rbp - 84]
hid_pointer_LBB0_241:
        cmp rax, 227328
        je hid_pointer_LBB0_201
        test byte[r14 + rax + 6], 1
        jne hid_pointer_LBB0_244
        movzx ecx, word[r14 + rax]
        add ecx, 7
        shr ecx, 3
        cmp rax, 1
        sbb ecx, -1
        cmp ecx, esi
        jbe hid_pointer_LBB0_247
hid_pointer_LBB0_244:
        and dword[r14 + rax + 820], 0
        mov ecx, 476
hid_pointer_LBB0_245:
        add rcx, r14
        and dword[rax + rcx], 0
hid_pointer_LBB0_246:
        mov ecx, r12d
        or ecx, 2
        cmp dword[r14 + rax + 476], 0
        cmovne r12d, ecx
        add rax, 888
        jmp hid_pointer_LBB0_241
hid_pointer_LBB0_247:
        mov edx, dword[r14 + rax + 820]
        mov ecx, 820
        cmp edx, 12
        ja hid_pointer_LBB0_245
        test edx, edx
        je hid_pointer_LBB0_246
        or r12d, 4
        jmp hid_pointer_LBB0_246
append_range:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp edx, esi
        jb hid_pointer_LBB1_8
        mov r8d, esi
        shr r8d, 16
        mov ecx, edx
        shr ecx, 16
        cmp r8d, ecx
        jne hid_pointer_LBB1_8
        mov ecx, dword[rdi + 256]
        test rcx, rcx
        je hid_pointer_LBB1_6
        lea r9d, [rcx - 1]
        mov r10d, dword[rdi + 8*r9 + 4]
        mov r11d, r10d
        shr r11d, 16
        xor r8d, r11d
        inc r10d
        xor r10d, esi
        or r10d, r8d
        jne hid_pointer_LBB1_5
        mov dword[rdi + 8*r9 + 4], edx
        jmp hid_pointer_LBB1_7
hid_pointer_LBB1_5:
        cmp ecx, 32
        je hid_pointer_LBB1_8
hid_pointer_LBB1_6:
        lea eax, [rcx + 1]
        mov dword[rdi + 256], eax
        mov dword[rdi + 8*rcx], esi
        mov dword[rdi + 8*rcx + 4], edx
hid_pointer_LBB1_7:
        push 1
        pop rax
hid_pointer_LBB1_8:
        pop rbp
        ret
field_usage:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 256]
        xor eax, eax
        xor edx, edx
hid_pointer_LBB2_1:
        cmp rcx, rdx
        je hid_pointer_LBB2_5
        mov r8d, dword[rdi + 8*rdx]
        mov r9d, dword[rdi + 8*rdx + 4]
        sub r9d, r8d
        cmp esi, r9d
        jbe hid_pointer_LBB2_4
        not r9d
        add esi, r9d
        inc rdx
        jmp hid_pointer_LBB2_1
hid_pointer_LBB2_4:
        add r8d, esi
        mov eax, r8d
hid_pointer_LBB2_5:
        pop rbp
        ret
hid_keyboard_extended:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 56], rdi
        push 1
        pop r9
        xor eax, eax
        xor r8d, r8d
        xor edx, edx
        xor r14d, r14d
        mov dword[rbp - 44], 0
hid_pointer_LBB3_1:
        cmp rax, 256
        je hid_pointer_LBB3_17
        mov qword[rbp - 64], rax
        imul rax, rax, 888
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 700
        mov qword[rbp - 72], rax
        mov eax, dword[rax + 120]
        mov qword[rbp - 80], rax
        xor eax, eax
hid_pointer_LBB3_3:
        cmp rax, qword[rbp - 80]
        je hid_pointer_LBB3_4
        mov qword[rbp - 88], rax
        imul rax, rax, 10
        mov rcx, qword[rbp - 72]
        lea r15, [rcx + rax]
        movzx r12d, byte[rcx + rax + 6]
        movzx r13d, byte[rcx + rax + 7]
        lea r10, [r12 - 4]
        lea rax, [r12 - 224]
        mov qword[rbp - 96], rax
        xor ebx, ebx
hid_pointer_LBB3_6:
        lea rax, [r12 + rbx]
        cmp rax, r13
        ja hid_pointer_LBB3_7
        mov sil, byte[r15 + 9]
        test sil, sil
        jne hid_pointer_LBB3_11
        movzx r11d, word[r15 + 4]
        add r11, rbx
        mov cl, byte[r15 + 8]
        shr r11, cl
        test r11, r11
        je hid_pointer_LBB3_11
        mov r11d, r14d
        jmp hid_pointer_LBB3_16
hid_pointer_LBB3_11:
        lea rdi, [r12 + rbx]
        add rdi, -40
        mov rcx, qword[rbp - 96]
        add ecx, ebx
        mov r11d, r9d
        shl r11d, cl
        lea rcx, [r12 + rbx]
        add rcx, -44
        cmp rax, 224
        mov eax, 0
        cmovb r11d, eax
        or r11d, r14d
        test rdi, rdi
        cmove r8d, r9d
        test rcx, rcx
        cmove edx, r9d
        test sil, sil
        je hid_pointer_LBB3_12
        lea eax, [r10 + rbx]
        cmp eax, 25
        jbe hid_pointer_LBB3_15
        jmp hid_pointer_LBB3_16
hid_pointer_LBB3_12:
        cmp word[r15 + 2], 7
        jb hid_pointer_LBB3_16
        lea eax, [r10 + rbx]
        cmp eax, 26
        jae hid_pointer_LBB3_16
hid_pointer_LBB3_15:
        lea eax, [r10 + rbx]
        mov ecx, dword[rbp - 44]
        bts ecx, eax
        mov dword[rbp - 44], ecx
hid_pointer_LBB3_16:
        inc rbx
        mov r14d, r11d
        jmp hid_pointer_LBB3_6
hid_pointer_LBB3_7:
        mov rax, qword[rbp - 88]
        inc rax
        jmp hid_pointer_LBB3_3
hid_pointer_LBB3_4:
        mov rax, qword[rbp - 64]
        inc rax
        jmp hid_pointer_LBB3_1
hid_pointer_LBB3_17:
        cmp r14d, 255
        sete al
        test r8d, r8d
        setne cl
        test edx, edx
        setne dl
        and dl, cl
        cmp dword[rbp - 44], 67108863
        sete cl
        and cl, al
        and cl, dl
        movzx eax, cl
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hid_keyboard_leds:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, ecx
        imul rax, r8, 888
        lea r9, [rax + rdi]
        add r9, 841
        xor eax, eax
        push 1
        pop r10
hid_pointer_LBB4_1:
        cmp r8, 255
        ja hid_pointer_LBB4_18
        imul rcx, r8, 888
        movzx r11d, byte[rdi + rcx + 840]
        lea ebx, [r11 - 121]
        cmp bl, -120
        jb hid_pointer_LBB4_12
        add rcx, rdi
        mov bl, byte[rcx + 842]
        or bl, byte[rcx + 841]
        or bl, byte[rcx + 843]
        je hid_pointer_LBB4_12
        test eax, eax
        jne hid_pointer_LBB4_17
        add r11d, 7
        shr r11d, 3
        cmp r8, 1
        sbb r11d, -1
        xor eax, eax
hid_pointer_LBB4_6:
        cmp r11, rax
        je hid_pointer_LBB4_7
        mov byte[rdx + rax], 0
        inc rax
        jmp hid_pointer_LBB4_6
hid_pointer_LBB4_7:
        test r8, r8
        je hid_pointer_LBB4_9
        mov byte[rdx], r8b
        inc rdx
hid_pointer_LBB4_9:
        xor eax, eax
hid_pointer_LBB4_10:
        cmp rax, 3
        je hid_pointer_LBB4_11
        movzx ebx, byte[r9 + rax]
        test ebx, ebx
        je hid_pointer_LBB4_16
        bt esi, eax
        jae hid_pointer_LBB4_16
        dec ebx
        mov ecx, ebx
        and cl, 7
        mov r14d, r10d
        shl r14d, cl
        shr ebx, 3
        or byte[rdx + rbx], r14b
hid_pointer_LBB4_16:
        inc rax
        jmp hid_pointer_LBB4_10
hid_pointer_LBB4_11:
        mov eax, r8d
        shl eax, 8
        or eax, r11d
hid_pointer_LBB4_12:
        inc r8
        add r9, 888
        jmp hid_pointer_LBB4_1
hid_pointer_LBB4_17:
        shl r8d, 16
        or eax, r8d
hid_pointer_LBB4_18:
        pop rbx
        pop r14
        pop rbp
        ret
hid_keyboard_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 48], rdi
        mov r8d, dword[rdx + 820]
        test r8d, r8d
        je hid_pointer_LBB5_2
        mov r9, rdx
hid_pointer_LBB5_6:
        movzx edi, word[r9]
        add edi, 7
        shr edi, 3
        xor eax, eax
        cmp esi, edi
        jb hid_pointer_LBB5_26
        and qword[rbp - 72], 0
        and qword[rbp - 80], 0
        lea rax, [r9 + 700]
        mov qword[rbp - 120], rax
        mov esi, r8d
        xor edi, edi
        push 1
        pop rax
        mov qword[rbp - 112], rcx
        mov qword[rbp - 104], rdx
        mov qword[rbp - 96], r9
        mov qword[rbp - 88], rsi
hid_pointer_LBB5_8:
        cmp rdi, rsi
        jae hid_pointer_LBB5_9
        mov qword[rbp - 128], rdi
        imul rax, rdi, 10
        mov rdx, qword[rbp - 120]
        lea r14, [rdx + rax]
        movzx r15d, word[rdx + rax]
        mov word[rbp - 60], r15w
        movzx ecx, byte[rdx + rax + 8]
        mov byte[rbp - 58], cl
        mov byte[rbp - 57], 0
        and qword[rbp - 56], 0
        movzx ebx, word[rdx + rax + 2]
        add r15d, ecx
        xor r13d, r13d
        movzx r12d, cx
hid_pointer_LBB5_19:
        cmp ebx, r13d
        je hid_pointer_LBB5_20
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 60]
        call read_field
        movzx ecx, byte[r14 + 6]
        cmp byte[r14 + 9], 0
        je hid_pointer_LBB5_23
        test eax, eax
        mov eax, r13d
        jne hid_pointer_LBB5_24
        jmp hid_pointer_LBB5_31
hid_pointer_LBB5_23:
        movzx edx, word[r14 + 4]
        sub eax, edx
        movzx edx, byte[r14 + 7]
        sub edx, ecx
        cmp eax, edx
        ja hid_pointer_LBB5_31
hid_pointer_LBB5_24:
        lea edx, [rax + rcx]
        dec edx
        cmp edx, 2
        jbe hid_pointer_LBB5_25
        add eax, ecx
        cmp eax, 224
        jb hid_pointer_LBB5_29
        add eax, -104
        jmp hid_pointer_LBB5_30
hid_pointer_LBB5_29:
        lea ecx, [rax - 103]
        cmp ecx, -99
        jb hid_pointer_LBB5_31
hid_pointer_LBB5_30:
        push 1
        pop rdx
        mov ecx, eax
        shl edx, cl
        shr eax, 5
        or dword[rbp + 4*rax - 80], edx
hid_pointer_LBB5_31:
        inc r13d
        mov word[rbp - 60], r15w
        add r15d, r12d
        jmp hid_pointer_LBB5_19
hid_pointer_LBB5_20:
        mov rdi, qword[rbp - 128]
        inc rdi
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        push 1
        pop rax
        mov r9, qword[rbp - 96]
        mov rsi, qword[rbp - 88]
        jmp hid_pointer_LBB5_8
hid_pointer_LBB5_2:
        xor eax, eax
        test esi, esi
        je hid_pointer_LBB5_26
        mov rdi, qword[rbp - 48]
        movzx edi, byte[rdi]
        test rdi, rdi
        je hid_pointer_LBB5_26
        imul r9, rdi, 888
        mov r8d, dword[rdx + r9 + 820]
        test r8d, r8d
        je hid_pointer_LBB5_26
        inc qword[rbp - 48]
        add r9, rdx
        dec esi
        jmp hid_pointer_LBB5_6
hid_pointer_LBB5_25:
        xor eax, eax
hid_pointer_LBB5_26:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hid_pointer_LBB5_9:
        xor edi, edi
hid_pointer_LBB5_10:
        cmp rdi, 4
        je hid_pointer_LBB5_11
        mov esi, dword[rbp + 4*rdi - 80]
        mov dword[r9 + 4*rdi + 824], esi
        mov dword[rcx + 4*rdi], esi
        inc rdi
        jmp hid_pointer_LBB5_10
hid_pointer_LBB5_11:
        cmp r9, rdx
        je hid_pointer_LBB5_26
        lea r9, [rdx + 1712]
        push 1
        pop rdi
hid_pointer_LBB5_13:
        cmp rdi, 256
        je hid_pointer_LBB5_26
        imul rsi, rdi, 888
        cmp dword[rdx + rsi + 820], 0
        je hid_pointer_LBB5_33
        xor r8d, r8d
hid_pointer_LBB5_16:
        cmp r8, 4
        je hid_pointer_LBB5_33
        mov esi, dword[r9 + 4*r8]
        or dword[rcx + 4*r8], esi
        inc r8
        jmp hid_pointer_LBB5_16
hid_pointer_LBB5_33:
        inc rdi
        add r9, 888
        jmp hid_pointer_LBB5_13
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
hid_pointer_LBB6_1:
        cmp r10, rcx
        je hid_pointer_LBB6_2
        movzx edi, byte[r9]
        shl rdi, cl
        or rax, rdi
        add rcx, 8
        inc r9
        jmp hid_pointer_LBB6_1
hid_pointer_LBB6_2:
        push 1
        pop rdi
        mov ecx, edx
        shl rdi, cl
        mov ecx, r8d
        shr rax, cl
        lea rcx, [rdi - 1]
        and rax, rcx
        test byte[rsi + 3], 1
        je hid_pointer_LBB6_4
        lea ecx, [rdx - 1]
        mov rdx, rax
        shr rdx, cl
        test rdx, rdx
        cmove rdi, rdx
        sub rax, rdi
hid_pointer_LBB6_4:
        pop rbp
        ret
hid_release_reports:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 824]
        xor ecx, ecx
hid_pointer_LBB7_1:
        cmp rcx, 288
        je hid_pointer_LBB7_6
        imul rdx, rcx, 888
        and dword[rdi + rdx + 480], 0
        and dword[rdi + rdx + 848], 0
        and qword[rdi + rdx + 852], 0
        and qword[rdi + rdx + 860], 0
        and qword[rdi + rdx + 868], 0
        and qword[rdi + rdx + 876], 0
        and dword[rdi + rdx + 884], 0
        xor edx, edx
hid_pointer_LBB7_3:
        cmp rdx, 4
        je hid_pointer_LBB7_4
        and dword[rax + 4*rdx], 0
        inc rdx
        jmp hid_pointer_LBB7_3
hid_pointer_LBB7_4:
        inc rcx
        add rax, 888
        jmp hid_pointer_LBB7_1
hid_pointer_LBB7_6:
        pop rbp
        ret
hid_consumer_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rdi
        mov r15d, dword[rdx + 476]
        push -1
        pop rbx
        test r15d, r15d
        je hid_pointer_LBB8_2
        mov rcx, rdx
hid_pointer_LBB8_6:
        movzx eax, word[rcx]
        add eax, 7
        shr eax, 3
        cmp esi, eax
        jb hid_pointer_LBB8_15
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rcx
        lea r12, [rcx + 484]
        xor r13d, r13d
        xor ebx, ebx
hid_pointer_LBB8_8:
        cmp r13, 18
        je hid_pointer_LBB8_9
        push 1
        pop r14
        mov ecx, r13d
        shl r14d, cl
        bt r15d, r13d
        jae hid_pointer_LBB8_14
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call control_down
        test eax, eax
        cmove r14d, eax
        or ebx, r14d
hid_pointer_LBB8_14:
        inc r13
        add r12, 12
        jmp hid_pointer_LBB8_8
hid_pointer_LBB8_2:
        test esi, esi
        je hid_pointer_LBB8_15
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax]
        test rax, rax
        je hid_pointer_LBB8_15
        imul rcx, rax, 888
        mov r15d, dword[rdx + rcx + 476]
        test r15d, r15d
        je hid_pointer_LBB8_15
        inc qword[rbp - 48]
        add rcx, rdx
        dec esi
        jmp hid_pointer_LBB8_6
hid_pointer_LBB8_9:
        mov rax, qword[rbp - 56]
        mov dword[rax + 480], ebx
        mov eax, 480
        mov rcx, qword[rbp - 64]
hid_pointer_LBB8_10:
        cmp rax, 227808
        je hid_pointer_LBB8_15
        or ebx, dword[rcx + rax]
        add rax, 888
        jmp hid_pointer_LBB8_10
hid_pointer_LBB8_15:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
control_down:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13, rdi
        test byte[rsi + 3], 4
        jne hid_pointer_LBB9_2
        mov rdi, r13
        call read_field
        test rax, rax
        setne al
        jmp hid_pointer_LBB9_7
hid_pointer_LBB9_2:
        mov r15, qword[rsi]
        lea rax, [rbp - 64]
        mov qword[rax], r15
        mov r12d, dword[rsi + 8]
        mov dword[rax + 8], r12d
        mov ecx, dword[rax + 4]
        mov qword[rbp - 48], rcx
        movzx eax, byte[rax + 2]
        add r15d, eax
        xor r14d, r14d
        movzx ebx, ax
hid_pointer_LBB9_3:
        cmp r12d, r14d
        je hid_pointer_LBB9_6
        mov rdi, r13
        lea rsi, [rbp - 64]
        call read_field
        cmp rax, qword[rbp - 48]
        je hid_pointer_LBB9_6
        inc r14d
        mov word[rbp - 64], r15w
        add r15d, ebx
        jmp hid_pointer_LBB9_3
hid_pointer_LBB9_6:
        cmp r14d, r12d
        setb al
hid_pointer_LBB9_7:
        movzx eax, al
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        sub rsp, 168
        mov qword[rbp - 200], r8
        mov rbx, rcx
        mov qword[rbp - 56], rdi
        movzx eax, word[rdx]
        test ax, ax
        je hid_pointer_LBB10_2
        mov r15, rdx
hid_pointer_LBB10_5:
        movzx ecx, ax
        add ecx, 7
        shr ecx, 3
        xor eax, eax
        cmp esi, ecx
        jb hid_pointer_LBB10_87
        movzx eax, word[r15 + 2]
        mov word[rbp - 62], ax
        xor edi, edi
        xor eax, eax
        mov dword[rbp - 60], 0
        mov qword[rbp - 136], 0
        mov qword[rbp - 144], 0
        mov qword[rbp - 184], 0
        mov qword[rbp - 176], 0
        mov qword[rbp - 152], rbx
        mov qword[rbp - 192], rdx
hid_pointer_LBB10_7:
        test byte[r15 + 6], 4
        je hid_pointer_LBB10_74
        mov dword[rbp - 164], edi
        mov dword[rbp - 84], eax
        cmp byte[r15 + 7], 0
        mov rax, r15
        je hid_pointer_LBB10_10
        movzx eax, word[r15 + 844]
        imul rax, rax, 888
        add rax, rdx
hid_pointer_LBB10_10:
        mov qword[rbp - 80], rax
        lea rsi, [r15 + 8]
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        lea rdx, [rbp - 112]
        call decode_axis
        mov qword[rbp - 128], rax
        lea rsi, [r15 + 20]
        mov rdi, rbx
        lea rdx, [rbp - 108]
        call decode_axis
        mov qword[rbp - 72], rax
        mov qword[rbp - 120], rax
        mov qword[rbp - 208], r15
        lea rbx, [r15 + 56]
        xor r13d, r13d
        xor r14d, r14d
        xor r12d, r12d
        xor r15d, r15d
hid_pointer_LBB10_11:
        cmp r15, 32
        je hid_pointer_LBB10_12
        cmp byte[rbx + 2], 0
        je hid_pointer_LBB10_16
        bts r14d, r15d
        mov rdi, qword[rbp - 56]
        mov rsi, rbx
        call control_down
        mov ecx, r12d
        bts ecx, r15d
        test eax, eax
        cmovne r13d, ecx
        cmovne r12d, ecx
hid_pointer_LBB10_16:
        inc r15
        add rbx, 12
        jmp hid_pointer_LBB10_11
hid_pointer_LBB10_12:
        mov dword[rbp - 96], r14d
        mov dword[rbp - 104], r13d
        mov r15, qword[rbp - 208]
        mov r8b, byte[r15 + 7]
        test r8b, r8b
        mov rdi, qword[rbp - 80]
        je hid_pointer_LBB10_13
        cmp byte[r15 + 442], 0
        mov byte[rbp - 41], r8b
        je hid_pointer_LBB10_20
        lea rsi, [r15 + 440]
        mov ebx, dword[rdi + 872]
        mov eax, ebx
        and eax, -2
        mov dword[rdi + 872], eax
        mov rdi, qword[rbp - 56]
        call read_field
        mov r8b, byte[rbp - 41]
        mov rdi, qword[rbp - 80]
        test rax, rax
        je hid_pointer_LBB10_20
        or ebx, 1
        mov dword[rdi + 872], ebx
hid_pointer_LBB10_20:
        cmp byte[r15 + 454], 0
        je hid_pointer_LBB10_23
        lea rsi, [r15 + 452]
        mov ebx, dword[rdi + 872]
        mov eax, ebx
        and eax, -3
        mov dword[rdi + 872], eax
        mov rdi, qword[rbp - 56]
        call read_field
        mov r8b, byte[rbp - 41]
        mov rdi, qword[rbp - 80]
        test rax, rax
        je hid_pointer_LBB10_23
        or ebx, 2
        mov dword[rdi + 872], ebx
hid_pointer_LBB10_23:
        mov r13d, r14d
        not r13d
        and r13d, dword[rdi + 868]
        or r13d, r12d
        mov dword[rdi + 868], r13d
        movzx ebx, byte[r15 + 6]
        test bl, 8
        je hid_pointer_LBB10_25
        mov al, 1
        test byte[rdi + 872], 1
        je hid_pointer_LBB10_28
hid_pointer_LBB10_25:
        test bl, 16
        jne hid_pointer_LBB10_27
        xor eax, eax
        jmp hid_pointer_LBB10_28
hid_pointer_LBB10_13:
        mov rbx, qword[rbp - 152]
        jmp hid_pointer_LBB10_55
hid_pointer_LBB10_27:
        test byte[rdi + 872], 2
        sete al
hid_pointer_LBB10_28:
        xor ecx, ecx
        cmp r8b, 2
        jne hid_pointer_LBB10_31
        mov edx, r14d
        and edx, 1
        je hid_pointer_LBB10_31
        test r12b, 1
        sete cl
hid_pointer_LBB10_31:
        or cl, al
        test cl, 1
        je hid_pointer_LBB10_33
        and dword[rdi + 876], 0
        and qword[rdi + 860], 0
        and dword[rdi + 868], 0
        xor r13d, r13d
        jmp hid_pointer_LBB10_37
hid_pointer_LBB10_33:
        mov ecx, dword[rbp - 112]
        test ecx, ecx
        je hid_pointer_LBB10_35
        mov edx, dword[rbp - 128]
        mov dword[rdi + 852], edx
        mov dword[rdi + 860], ecx
hid_pointer_LBB10_35:
        mov ecx, dword[rbp - 108]
        test ecx, ecx
        je hid_pointer_LBB10_37
        mov rdx, qword[rbp - 72]
        mov dword[rdi + 856], edx
        mov dword[rdi + 864], ecx
hid_pointer_LBB10_37:
        mov r10d, dword[rdi + 860]
        test r10d, r10d
        je hid_pointer_LBB10_38
        mov ecx, dword[rdi + 864]
        test ecx, ecx
        setne r9b
        mov r11d, eax
        xor r11b, 1
        xor r12d, r12d
        test al, al
        jne hid_pointer_LBB10_42
        test ecx, ecx
        je hid_pointer_LBB10_42
        cmp r8b, 2
        setne al
        mov r12d, r13d
        or r12b, al
        mov r11b, 1
        mov r9b, 1
        jmp hid_pointer_LBB10_42
hid_pointer_LBB10_38:
        xor al, 1
        xor r9d, r9d
        mov r11d, eax
        xor r12d, r12d
hid_pointer_LBB10_42:
        test r14b, 1
        sete al
        test r11b, r11b
        je hid_pointer_LBB10_44
        or al, r13b
        test al, 1
        je hid_pointer_LBB10_44
        cmp byte[r15 + 466], 0
        je hid_pointer_LBB10_47
        lea r14, [r15 + 464]
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov dword[rbp - 160], r9d
        mov dword[rbp - 156], r10d
        mov byte[rbp - 42], r11b
        call read_field
        mov rdi, rax
        mov rsi, r14
        lea rdx, [rbp - 168]
        call absolute_axis
        mov r11b, byte[rbp - 42]
        mov r10d, dword[rbp - 156]
        mov r9d, dword[rbp - 160]
        mov r8b, byte[rbp - 41]
        mov rdi, qword[rbp - 80]
        mov eax, eax
        imul rcx, rax, 65535
        mov esi, dword[rbp - 168]
        mov eax, esi
        shr eax, 1
        add rax, rcx
        xor edx, edx
        div rsi
        mov dword[rdi + 880], eax
        jmp hid_pointer_LBB10_47
hid_pointer_LBB10_44:
        and dword[rdi + 880], 0
hid_pointer_LBB10_47:
        xor ecx, ecx
        cmp r8b, 2
        sete dl
        mov esi, r12d
        and sil, r13b
        xor eax, eax
        test sil, 1
        je hid_pointer_LBB10_49
        mov eax, dword[rdi + 880]
        mov esi, 131072
        or eax, esi
hid_pointer_LBB10_49:
        mov cl, dl
        shl ecx, 19
        and ebx, 32
        shl ebx, 11
        or ebx, ecx
        movzx ecx, r12b
        and ecx, 1
        shl ecx, 18
        add ecx, ebx
        add ecx, 1048576
        cmp r8b, 2
        setne dl
        or ecx, eax
        mov dword[rdi + 884], ecx
        mov eax, r13d
        and al, r9b
        or al, dl
        test r11b, al
        je hid_pointer_LBB10_50
        test r13d, r13d
        setne al
        and al, r9b
        cmp al, 1
        mov rbx, qword[rbp - 152]
        jne hid_pointer_LBB10_54
        cmp dword[rdi + 876], 0
        jne hid_pointer_LBB10_54
        mov eax, dword[rdi + 852]
        mov qword[rbp - 128], rax
        mov eax, dword[rdi + 856]
        mov qword[rbp - 72], rax
        mov qword[rbp - 120], rax
        mov dword[rbp - 112], r10d
        mov eax, dword[rdi + 864]
        mov dword[rbp - 108], eax
        jmp hid_pointer_LBB10_54
hid_pointer_LBB10_50:
        and qword[rbp - 120], 0
        and qword[rbp - 128], 0
        and qword[rbp - 112], 0
        mov qword[rbp - 72], 0
        mov rbx, qword[rbp - 152]
hid_pointer_LBB10_54:
        test r13d, r13d
        setne al
        and al, r9b
        movzx eax, al
        test r9b, r9b
        mov ecx, 0
        cmove r13d, ecx
        mov dword[rdi + 876], eax
        mov dword[rbp - 104], r13d
        mov dword[rbp - 96], 7
        push 7
        pop r14
        mov r12d, r13d
hid_pointer_LBB10_55:
        mov eax, r14d
        not eax
        and eax, dword[rdi + 848]
        or eax, r12d
        mov dword[rdi + 848], eax
        cmp dword[rbp - 164], 0
        je hid_pointer_LBB10_56
        mov eax, dword[rbx + 32]
        jmp hid_pointer_LBB10_58
hid_pointer_LBB10_56:
        xor eax, eax
hid_pointer_LBB10_58:
        or eax, r14d
        mov dword[rbx + 32], eax
        cmp byte[r15 + 34], 0
        je hid_pointer_LBB10_60
        lea rsi, [r15 + 32]
        mov rdi, qword[rbp - 56]
        call read_field
        sub qword[rbp - 184], rax
hid_pointer_LBB10_60:
        cmp byte[r15 + 46], 0
        je hid_pointer_LBB10_62
        lea rsi, [r15 + 44]
        mov rdi, qword[rbp - 56]
        call read_field
        add qword[rbp - 176], rax
hid_pointer_LBB10_62:
        mov rdx, qword[rbp - 192]
        mov r8, qword[rbp - 80]
        xor eax, eax
        test r13d, r13d
        setne cl
        cmp byte[r15 + 7], 0
        je hid_pointer_LBB10_63
        mov ecx, dword[r8 + 884]
        bt ecx, 18
        mov eax, 0
        adc eax, 1
        and ecx, 131072
        push 3
        pop rsi
        cmovne eax, esi
        cmp word[rbp - 62], 0
        je hid_pointer_LBB10_67
        test ecx, ecx
        je hid_pointer_LBB10_67
        mov ecx, dword[r8 + 852]
        mov qword[rbp - 128], rcx
        mov ecx, dword[r8 + 856]
        mov qword[rbp - 72], rcx
        mov qword[rbp - 120], rcx
        mov ecx, dword[r8 + 860]
        mov dword[rbp - 112], ecx
        mov ecx, dword[r8 + 864]
        mov dword[rbp - 108], ecx
hid_pointer_LBB10_67:
        cmp eax, dword[rbp - 60]
        jbe hid_pointer_LBB10_69
        add r8, 852
        push 36
        pop rcx
        mov rdi, qword[rbp - 200]
        mov rsi, r8
        rep movsb
        mov dword[rbp - 60], eax
        jmp hid_pointer_LBB10_69
hid_pointer_LBB10_63:
        mov al, cl
        lea eax, [2*rax + 1]
hid_pointer_LBB10_69:
        mov ecx, dword[rbp - 112]
        mov edi, dword[rbp - 108]
        mov esi, ecx
        or esi, edi
        je hid_pointer_LBB10_73
        mov esi, dword[rbp - 84]
        cmp eax, esi
        jbe hid_pointer_LBB10_71
        mov rsi, qword[rbp - 128]
        mov qword[rbx], rsi
        mov rsi, qword[rbp - 72]
        mov qword[rbx + 8], rsi
        mov dword[rbx + 16], ecx
        mov dword[rbx + 20], edi
        push 1
        pop rdi
        jmp hid_pointer_LBB10_74
hid_pointer_LBB10_73:
        mov rax, qword[rbp - 136]
        add rax, qword[rbp - 128]
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 72]
        add qword[rbp - 144], rax
        push 1
        pop rdi
        mov eax, dword[rbp - 84]
        jmp hid_pointer_LBB10_74
hid_pointer_LBB10_71:
        push 1
        pop rdi
        mov eax, esi
hid_pointer_LBB10_74:
        movzx ecx, word[r15 + 2]
        test rcx, rcx
        je hid_pointer_LBB10_76
        imul r15, rcx, 888
        add r15, rdx
        jmp hid_pointer_LBB10_7
hid_pointer_LBB10_76:
        test edi, edi
        je hid_pointer_LBB10_77
        test eax, eax
        je hid_pointer_LBB10_81
        cmp eax, 2
        ja hid_pointer_LBB10_82
        mov rax, qword[rbp - 136]
        or rax, qword[rbp - 144]
        je hid_pointer_LBB10_82
hid_pointer_LBB10_81:
        mov rax, qword[rbp - 136]
        mov qword[rbx], rax
        mov rax, qword[rbp - 144]
        mov qword[rbx + 8], rax
        and qword[rbx + 16], 0
hid_pointer_LBB10_82:
        mov rsi, qword[rbp - 184]
        cmp rsi, -126
        push -127
        pop rax
        cmovl rsi, rax
        push 127
        pop rcx
        cmp rsi, rcx
        cmovge rsi, rcx
        mov rdi, qword[rbp - 176]
        cmp rdi, -126
        cmovge rax, rdi
        mov dword[rbx + 28], esi
        cmp rax, rcx
        cmovge rax, rcx
        mov dword[rbx + 36], eax
        and dword[rbx + 24], 0
        mov eax, dword[rbx + 32]
        test eax, eax
        je hid_pointer_LBB10_86
        mov ecx, dword[rdx + 848]
        mov rdi, rdx
hid_pointer_LBB10_84:
        movzx esi, word[rdi + 846]
        test rsi, rsi
        je hid_pointer_LBB10_85
        imul rsi, rsi, 888
        lea rdi, [rdx + rsi]
        or ecx, dword[rdx + rsi + 848]
        jmp hid_pointer_LBB10_84
hid_pointer_LBB10_2:
        xor eax, eax
        test esi, esi
        je hid_pointer_LBB10_87
        mov rcx, qword[rbp - 56]
        movzx ecx, byte[rcx]
        test rcx, rcx
        je hid_pointer_LBB10_87
        inc qword[rbp - 56]
        imul rax, rcx, 888
        lea r15, [rdx + rax]
        dec esi
        movzx eax, word[rdx + rax]
        jmp hid_pointer_LBB10_5
hid_pointer_LBB10_85:
        and ecx, eax
        mov dword[rbx + 24], ecx
hid_pointer_LBB10_86:
        xor eax, eax
        cmp dword[rbp - 60], 1
        adc eax, 1
        jmp hid_pointer_LBB10_87
hid_pointer_LBB10_77:
        xor eax, eax
hid_pointer_LBB10_87:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
record_media:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], ecx
        mov r15, rdx
        mov r12, rsi
        mov qword[rbp - 56], rdi
        lea r13, [rdi + 484]
        lea r14, [media_usages]
        xor ebx, ebx
hid_pointer_LBB11_1:
        cmp rbx, 18
        je hid_pointer_LBB11_6
        cmp byte[r13 + 2], 0
        jne hid_pointer_LBB11_5
        movzx ecx, word[r14]
        or ecx, 786432
        mov rdi, r13
        mov rsi, r12
        mov rdx, r15
        mov r8d, dword[rbp - 44]
        mov r9d, dword[rbp - 48]
        call record_control
        test eax, eax
        je hid_pointer_LBB11_5
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov rcx, qword[rbp - 56]
        or dword[rcx + 476], eax
hid_pointer_LBB11_5:
        inc rbx
        add r13, 12
        add r14, 2
        jmp hid_pointer_LBB11_1
hid_pointer_LBB11_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
usage_index:
        push rbp
        mov rbp, rsp
        push rbx
        mov ecx, dword[rdi + 256]
        xor r8d, r8d
        push -1
        pop rax
        xor edx, edx
hid_pointer_LBB12_1:
        cmp rcx, r8
        je hid_pointer_LBB12_4
        mov r9d, dword[rdi + 8*r8]
        mov r10d, dword[rdi + 8*r8 + 4]
        cmp esi, r9d
        setb r11b
        cmp esi, r10d
        seta bl
        or bl, r11b
        je hid_pointer_LBB12_3
        sub edx, r9d
        add edx, r10d
        inc edx
        inc r8
        jmp hid_pointer_LBB12_1
hid_pointer_LBB12_3:
        add edx, esi
        sub edx, r9d
        mov eax, edx
hid_pointer_LBB12_4:
        pop rbx
        pop rbp
        ret
record_control:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, r9d
        mov ebx, r8d
        mov r15, rsi
        mov r14, rdi
        mov rdi, rdx
        mov esi, ecx
        call usage_index
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        js hid_pointer_LBB13_13
        test r12d, r12d
        je hid_pointer_LBB13_4
        cmp ecx, dword[r15 + 8]
        jae hid_pointer_LBB13_13
        mov eax, dword[r15 + 4]
        mov byte[r14 + 2], al
        imul ecx, eax
hid_pointer_LBB13_12:
        add ecx, ebx
        mov word[r14], cx
        push 1
        pop rax
        jmp hid_pointer_LBB13_13
hid_pointer_LBB13_4:
        movsxd rdi, dword[r15 + 16]
        mov edx, ecx
        add rdx, rdi
        test rdi, rdi
        js hid_pointer_LBB13_5
        mov ecx, dword[r15 + 24]
        jmp hid_pointer_LBB13_7
hid_pointer_LBB13_5:
        movsxd rcx, dword[r15 + 20]
hid_pointer_LBB13_7:
        cmp rdx, rcx
        jg hid_pointer_LBB13_13
        mov ecx, edi
        sar ecx, 31
        mov esi, dword[r15 + 4]
        add ecx, esi
        push 1
        pop r8
        shl r8, cl
        cmp rdx, r8
        jge hid_pointer_LBB13_13
        test edi, edi
        jns hid_pointer_LBB13_11
        lea ecx, [rsi - 1]
        push -1
        pop rdi
        shl rdi, cl
        cmp rdx, rdi
        jge hid_pointer_LBB13_11
hid_pointer_LBB13_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
hid_pointer_LBB13_11:
        mov byte[r14 + 3], 4
        mov ecx, esi
        neg cl
        shl edx, cl
        shr edx, cl
        mov dword[r14 + 4], edx
        mov eax, dword[r15 + 8]
        mov dword[r14 + 8], eax
        mov byte[r14 + 2], sil
        xor ecx, ecx
        jmp hid_pointer_LBB13_12
decode_axis:
        and dword[rdx], 0
        cmp byte[rsi + 2], 0
        je hid_pointer_LBB14_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rsi
        call read_field
        test byte[r14 + 3], 2
        jne hid_pointer_LBB14_5
        mov rdi, rax
        mov rsi, r14
        mov rdx, rbx
        call absolute_axis
        mov eax, eax
hid_pointer_LBB14_5:
        pop rbx
        pop r14
        pop rbp
        ret
hid_pointer_LBB14_1:
        xor eax, eax
        ret
absolute_axis:
        push rbp
        mov rbp, rsp
        test byte[rsi + 3], 1
        mov eax, dword[rsi + 4]
        mov ecx, dword[rsi + 8]
        movsxd rsi, eax
        movsxd r8, ecx
        cmove rsi, rax
        cmove r8, rcx
        mov rax, rdi
        cmp rdi, rsi
        cmovle rax, rsi
        cmp rax, r8
        cmovge rax, r8
        sub r8d, esi
        mov dword[rdx], r8d
        sub eax, esi
        pop rbp
        ret
        align 16
media_usages:
        dw 181
        dw 182
        dw 183
        dw 205
        dw 226
        dw 233
        dw 234
        dw 387
        dw 394
        dw 402
        dw 404
        dw 545
        dw 547
        dw 548
        dw 549
        dw 550
        dw 551
        dw 554
