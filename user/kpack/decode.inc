; Generated native x86-64 assembly.
LzmaDec_InitDicAndState:
        push rbp
        mov rbp, rsp
        mov rax, 4294967296
        mov qword[rdi + 92], rax
        and dword[rdi + 108], 0
        test esi, esi
        je kp_decode_LBB0_2
        and qword[rdi + 64], 0
        mov dword[rdi + 100], 1
kp_decode_LBB0_2:
        test edx, edx
        je kp_decode_LBB0_4
        mov dword[rdi + 100], 1
kp_decode_LBB0_4:
        pop rbp
        ret
LzmaDec_Init:
        push rbp
        mov rbp, rsp
        and qword[rdi + 48], 0
        mov rax, 4294967296
        mov qword[rdi + 92], rax
        and dword[rdi + 108], 0
        and qword[rdi + 64], 0
        mov dword[rdi + 100], 1
        pop rbp
        ret
        align 16
kp_decode_LCPI2_0:
        dd 0
        dd 1
        dd 1
        dd 1
LzmaDec_DecodeToDic:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, r9
        mov dword[rbp - 52], r8d
        mov r12, rcx
        mov r13, rdx
        mov r15, rdi
        mov r14, qword[rcx]
        and qword[rcx], 0
        mov qword[rbp - 80], rsi
        call LzmaDec_WriteRem
        mov qword[rbp - 48], rbx
        and dword[rbx], 0
        lea rdx, [r15 + 112]
        lea eax, [r15 + 112]
        mov qword[rbp - 96], rax
        mov qword[rbp - 72], rdx
        mov qword[rbp - 64], r12
kp_decode_LBB2_1:
        mov eax, dword[r15 + 92]
        cmp eax, 274
        je kp_decode_LBB2_42
        cmp dword[r15 + 96], 0
        je kp_decode_LBB2_7
        mov r9d, dword[r15 + 108]
        lea rsi, [rdx + r9]
        xor ecx, ecx
kp_decode_LBB2_4:
        lea edi, [r9 + rcx]
        mov rbx, r14
        sub rbx, rcx
        je kp_decode_LBB2_8
        cmp edi, 4
        ja kp_decode_LBB2_9
        mov dil, byte[r13 + rcx]
        lea r8d, [r9 + rcx]
        inc r8d
        mov dword[r15 + 108], r8d
        mov byte[rsi + rcx], dil
        inc qword[r12]
        inc rcx
        jmp kp_decode_LBB2_4
kp_decode_LBB2_7:
        mov rbx, r14
        jmp kp_decode_LBB2_11
kp_decode_LBB2_8:
        cmp edi, 4
        jbe kp_decode_LBB2_52
kp_decode_LBB2_9:
        cmp byte[rdx], 0
        jne kp_decode_LBB2_46
        mov esi, dword[r15 + 113]
        bswap esi
        mov dword[r15 + 44], esi
        or dword[r15 + 40], -1
        and dword[r15 + 96], 0
        add r13, rcx
        and dword[r15 + 108], 0
kp_decode_LBB2_11:
        mov r8, qword[r15 + 48]
        mov rsi, qword[rbp - 80]
        cmp r8, rsi
        jb kp_decode_LBB2_15
        test eax, eax
        jne kp_decode_LBB2_44
        cmp dword[r15 + 44], 0
        je kp_decode_LBB2_49
        cmp dword[rbp - 52], 0
        je kp_decode_LBB2_48
kp_decode_LBB2_15:
        cmp dword[r15 + 100], 0
        je kp_decode_LBB2_20
        mov ecx, dword[r15 + 4]
        add ecx, dword[r15]
        mov eax, 768
        shl eax, cl
        add eax, 1846
        mov rcx, qword[r15 + 16]
        xor edi, edi
kp_decode_LBB2_17:
        cmp rax, rdi
        je kp_decode_LBB2_19
        mov word[rcx + 2*rdi], 1024
        inc rdi
        jmp kp_decode_LBB2_17
kp_decode_LBB2_19:
        mov dword[r15 + 88], 1
        movaps xmm0, dqword[kp_decode_LCPI2_0]
        movups dqword[r15 + 72], xmm0
        and dword[r15 + 100], 0
kp_decode_LBB2_20:
        mov r12d, dword[r15 + 108]
        test r12, r12
        je kp_decode_LBB2_33
        xor r14d, r14d
kp_decode_LBB2_22:
        cmp r12, 19
        ja kp_decode_LBB2_25
        cmp rbx, r14
        jbe kp_decode_LBB2_25
        mov al, byte[r13 + r14]
        mov byte[rdx + r12], al
        inc r12
        inc r14
        jmp kp_decode_LBB2_22
kp_decode_LBB2_25:
        cmp r12, 20
        setae al
        cmp r8, rsi
        setb cl
        mov dword[r15 + 108], r12d
        test cl, al
        jne kp_decode_LBB2_29
        mov qword[rbp - 88], r8
        mov rdi, r15
        mov rsi, rdx
        mov rdx, r12
        call LzmaDec_TryDummy
        test eax, eax
        je kp_decode_LBB2_50
        mov rsi, qword[rbp - 80]
        cmp qword[rbp - 88], rsi
        mov rdx, qword[rbp - 72]
        jb kp_decode_LBB2_29
        cmp eax, 2
        jne kp_decode_LBB2_45
kp_decode_LBB2_29:
        mov qword[r15 + 32], rdx
        mov rdi, r15
        call LzmaDec_DecodeReal2
        test eax, eax
        jne kp_decode_LBB2_46
        mov rax, qword[r15 + 32]
        mov ecx, eax
        mov rdx, qword[rbp - 72]
        sub ecx, edx
        cmp r12d, ecx
        jb kp_decode_LBB2_41
        neg eax
        add r12, qword[rbp - 96]
        add r12, rax
        cmp r14d, r12d
        jb kp_decode_LBB2_41
        sub r14d, r12d
        mov r12, qword[rbp - 64]
        add qword[r12], r14
        and dword[r15 + 108], 0
        jmp kp_decode_LBB2_40
kp_decode_LBB2_33:
        cmp r8, rsi
        setb al
        cmp rbx, 20
        setae cl
        test cl, al
        jne kp_decode_LBB2_37
        mov r14, r8
        mov rdi, r15
        mov rsi, r13
        mov rdx, rbx
        call LzmaDec_TryDummy
        test eax, eax
        mov r12, qword[rbp - 64]
        je kp_decode_LBB2_51
        mov rdx, r13
        mov rsi, qword[rbp - 80]
        cmp r14, rsi
        jb kp_decode_LBB2_38
        mov rdx, r13
        cmp eax, 2
        jne kp_decode_LBB2_45
        jmp kp_decode_LBB2_38
kp_decode_LBB2_37:
        lea rdx, [rbx + r13]
        add rdx, -20
        mov r12, qword[rbp - 64]
kp_decode_LBB2_38:
        mov qword[r15 + 32], r13
        mov rdi, r15
        call LzmaDec_DecodeReal2
        test eax, eax
        jne kp_decode_LBB2_46
        mov r14, qword[r15 + 32]
        sub r14, r13
        add qword[r12], r14
        mov rdx, qword[rbp - 72]
kp_decode_LBB2_40:
        add r13, r14
        sub rbx, r14
        mov r14, rbx
        jmp kp_decode_LBB2_1
kp_decode_LBB2_41:
        push 11
        jmp kp_decode_LBB2_47
kp_decode_LBB2_42:
        cmp dword[r15 + 44], 0
        push 1
        pop rax
        jne kp_decode_LBB2_54
        mov rax, qword[rbp - 48]
        mov dword[rax], 1
        xor eax, eax
        cmp dword[r15 + 44], 0
        setne al
        jmp kp_decode_LBB2_54
kp_decode_LBB2_44:
        cmp dword[rbp - 52], 0
        je kp_decode_LBB2_48
kp_decode_LBB2_45:
        mov rax, qword[rbp - 48]
        mov dword[rax], 2
kp_decode_LBB2_46:
        push 1
kp_decode_LBB2_47:
        pop rax
        jmp kp_decode_LBB2_54
kp_decode_LBB2_48:
        mov rax, qword[rbp - 48]
        mov dword[rax], 2
        jmp kp_decode_LBB2_53
kp_decode_LBB2_49:
        mov rax, qword[rbp - 48]
        mov dword[rax], 4
        jmp kp_decode_LBB2_53
kp_decode_LBB2_50:
        mov rax, qword[rbp - 64]
        add qword[rax], r14
        jmp kp_decode_LBB2_52
kp_decode_LBB2_51:
        mov rdi, qword[rbp - 72]
        mov rsi, r13
        mov rdx, rbx
        call memcpy
        mov dword[r15 + 108], ebx
        add qword[r12], rbx
kp_decode_LBB2_52:
        mov rax, qword[rbp - 48]
        mov dword[rax], 3
kp_decode_LBB2_53:
        xor eax, eax
kp_decode_LBB2_54:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
LzmaDec_WriteRem:
        mov r8d, dword[rdi + 92]
        lea eax, [r8 - 1]
        cmp eax, 272
        ja kp_decode_LBB3_9
        mov rcx, qword[rdi + 24]
        mov rax, qword[rdi + 48]
        mov edx, dword[rdi + 76]
        sub rsi, rax
        cmp rsi, r8
        cmovae rsi, r8
        cmp dword[rdi + 68], 0
        je kp_decode_LBB3_3
        mov r10d, dword[rdi + 64]
        jmp kp_decode_LBB3_5
kp_decode_LBB3_3:
        mov r9d, dword[rdi + 12]
        mov r10d, dword[rdi + 64]
        mov r11d, r9d
        sub r11d, r10d
        cmp r11d, esi
        ja kp_decode_LBB3_5
        mov dword[rdi + 68], r9d
kp_decode_LBB3_5:
        push rbp
        mov rbp, rsp
        mov r9, qword[rdi + 56]
        add r10d, esi
        mov dword[rdi + 64], r10d
        sub r8d, esi
        mov dword[rdi + 92], r8d
        mov r8, rcx
        sub r8, rdx
kp_decode_LBB3_6:
        sub esi, 1
        jb kp_decode_LBB3_8
        cmp rax, rdx
        mov r10d, 0
        cmovb r10, r9
        add r10, r8
        mov r10b, byte[rax + r10]
        mov byte[rcx + rax], r10b
        inc rax
        jmp kp_decode_LBB3_6
kp_decode_LBB3_8:
        mov qword[rdi + 48], rax
        pop rbp
kp_decode_LBB3_9:
        ret
LzmaDec_TryDummy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r9d, dword[rdi + 40]
        mov r11d, dword[rdi + 44]
        lea r8, [rsi + rdx]
        mov r10, qword[rdi + 16]
        mov r15d, dword[rdi + 72]
        mov cl, byte[rdi + 8]
        push -1
        pop rax
        mov ebx, eax
        shl ebx, cl
        mov r12d, dword[rdi + 64]
        not ebx
        and ebx, r12d
        mov ecx, r15d
        shl ecx, 4
        lea r14, [r10 + 2*rcx]
        movzx ecx, word[r14 + 2*rbx]
        cmp r9d, 16777215
        ja kp_decode_LBB4_3
        test rdx, rdx
        je kp_decode_LBB4_29
        shl r9d, 8
        shl r11d, 8
        movzx edx, byte[rsi]
        inc rsi
        or r11d, edx
kp_decode_LBB4_3:
        mov r13d, r9d
        shr r9d, 11
        imul r9d, ecx
        mov ecx, r11d
        sub ecx, r9d
        jae kp_decode_LBB4_17
        add r10, 3692
        mov ecx, dword[rdi + 68]
        or ecx, r12d
        je kp_decode_LBB4_8
        mov cl, byte[rdi + 4]
        shl eax, cl
        not eax
        and r12d, eax
        mov ecx, dword[rdi]
        shl r12d, cl
        mov rax, qword[rdi + 24]
        mov rdx, qword[rdi + 48]
        test rdx, rdx
        jne kp_decode_LBB4_7
        mov rdx, qword[rdi + 56]
kp_decode_LBB4_7:
        movzx edx, byte[rax + rdx - 1]
        mov al, 8
        sub al, cl
        mov ecx, eax
        shr edx, cl
        add edx, r12d
        imul eax, edx, 768
        lea r10, [r10 + 2*rax]
kp_decode_LBB4_8:
        cmp r15d, 6
        ja kp_decode_LBB4_27
        push 1
        pop rdx
        mov eax, edx
kp_decode_LBB4_10:
        mov ecx, eax
        movzx ecx, word[r10 + 2*rcx]
        cmp r9d, 16777215
        ja kp_decode_LBB4_13
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl r11d, 8
        movzx edi, byte[rsi]
        inc rsi
        or r11d, edi
kp_decode_LBB4_13:
        mov edi, r9d
        shr r9d, 11
        imul r9d, ecx
        mov ecx, r11d
        sub ecx, r9d
        jae kp_decode_LBB4_15
        add eax, eax
        jmp kp_decode_LBB4_16
kp_decode_LBB4_15:
        sub edi, r9d
        lea eax, [2*rax + 1]
        mov r11d, ecx
        mov r9d, edi
kp_decode_LBB4_16:
        cmp eax, 256
        jb kp_decode_LBB4_10
        jmp kp_decode_LBB4_51
kp_decode_LBB4_17:
        sub r13d, r9d
        movzx eax, word[r10 + 2*r15 + 384]
        cmp r13d, 16777215
        ja kp_decode_LBB4_20
        cmp rsi, r8
        jae kp_decode_LBB4_52
        shl r13d, 8
        shl ecx, 8
        movzx edx, byte[rsi]
        inc rsi
        or ecx, edx
kp_decode_LBB4_20:
        mov r9d, r13d
        mov r11d, r13d
        shr r11d, 11
        imul r11d, eax
        mov edi, ecx
        sub edi, r11d
        jae kp_decode_LBB4_30
        push 2
        pop rdx
        mov r14d, 1636
        mov eax, ecx
        mov r12d, r11d
kp_decode_LBB4_22:
        movzx r15d, word[r10 + r14]
        cmp r12d, 16777215
        ja kp_decode_LBB4_25
        xor edi, edi
        cmp rsi, r8
        jae kp_decode_LBB4_92
        shl r12d, 8
        shl eax, 8
        movzx edi, byte[rsi]
        inc rsi
        or eax, edi
kp_decode_LBB4_25:
        add r14, r10
        mov r9d, r12d
        shr r9d, 11
        imul r9d, r15d
        mov r13d, eax
        push 8
        pop r15
        sub r13d, r9d
        jae kp_decode_LBB4_53
        shl ebx, 3
        lea r14, [r14 + 2*rbx]
        add r14, 4
        xor r13d, r13d
        jmp kp_decode_LBB4_70
kp_decode_LBB4_27:
        mov rax, qword[rdi + 24]
        mov rcx, qword[rdi + 48]
        mov edx, dword[rdi + 76]
        sub rcx, rdx
        jae kp_decode_LBB4_42
        mov rdx, qword[rdi + 56]
        jmp kp_decode_LBB4_43
kp_decode_LBB4_29:
        xor edi, edi
        jmp kp_decode_LBB4_111
kp_decode_LBB4_30:
        sub r9d, r11d
        movzx eax, word[r10 + 2*r15 + 408]
        cmp r9d, 16777215
        ja kp_decode_LBB4_33
        cmp rsi, r8
        jae kp_decode_LBB4_68
        shl r9d, 8
        shl edi, 8
        movzx edx, byte[rsi]
        inc rsi
        or edi, edx
kp_decode_LBB4_33:
        mov r12d, r9d
        push 3
        pop rdx
        shr r9d, 11
        imul r9d, eax
        mov eax, edi
        sub eax, r9d
        jae kp_decode_LBB4_56
        movzx eax, word[r14 + 2*rbx + 480]
        cmp r9d, 16777215
        ja kp_decode_LBB4_37
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl edi, 8
        movzx r14d, byte[rsi]
        inc rsi
        or edi, r14d
kp_decode_LBB4_37:
        mov r12d, r9d
        shr r9d, 11
        imul r9d, eax
        mov eax, edi
        sub eax, r9d
        jae kp_decode_LBB4_90
        xor ebx, ebx
        cmp r9d, 16777215
        ja kp_decode_LBB4_41
        cmp rsi, r8
        jae kp_decode_LBB4_113
        shl r9d, 8
        inc rsi
kp_decode_LBB4_41:
        xor edi, edi
        mov ebx, edx
        jmp kp_decode_LBB4_112
kp_decode_LBB4_42:
        xor edx, edx
kp_decode_LBB4_43:
        add rax, rcx
        movzx eax, byte[rdx + rax]
        push 1
        pop rdx
        mov ebx, 256
        mov ecx, edx
kp_decode_LBB4_44:
        add eax, eax
        mov edi, eax
        and edi, ebx
        mov r14d, ebx
        lea r14, [r10 + 2*r14]
        lea r14, [r14 + 2*rdi]
        mov r15d, ecx
        movzx r14d, word[r14 + 2*r15]
        cmp r9d, 16777215
        ja kp_decode_LBB4_47
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl r11d, 8
        movzx r15d, byte[rsi]
        inc rsi
        or r11d, r15d
kp_decode_LBB4_47:
        mov r15d, r9d
        shr r9d, 11
        imul r9d, r14d
        mov r14d, r11d
        sub r14d, r9d
        jae kp_decode_LBB4_49
        add ecx, ecx
        xor edi, ebx
        jmp kp_decode_LBB4_50
kp_decode_LBB4_49:
        sub r15d, r9d
        lea ecx, [2*rcx + 1]
        mov r11d, r14d
        mov r9d, r15d
kp_decode_LBB4_50:
        mov ebx, edi
        cmp ecx, 256
        jb kp_decode_LBB4_44
kp_decode_LBB4_51:
        xor ebx, ebx
        mov dil, 1
        jmp kp_decode_LBB4_112
kp_decode_LBB4_52:
        xor edi, edi
        mov r9d, r13d
        jmp kp_decode_LBB4_111
kp_decode_LBB4_53:
        sub r12d, r9d
        movzx edi, word[r14 + 2]
        cmp r12d, 16777215
        ja kp_decode_LBB4_65
        mov r9d, edi
        xor edi, edi
        cmp rsi, r8
        jae kp_decode_LBB4_92
        shl r12d, 8
        shl r13d, 8
        movzx eax, byte[rsi]
        inc rsi
        or eax, r13d
        mov edi, r9d
        jmp kp_decode_LBB4_66
kp_decode_LBB4_56:
        sub r12d, r9d
        movzx edi, word[r10 + 2*r15 + 432]
        cmp r12d, 16777215
        ja kp_decode_LBB4_59
        cmp rsi, r8
        jae kp_decode_LBB4_91
        shl r12d, 8
        shl eax, 8
        movzx r9d, byte[rsi]
        inc rsi
        or eax, r9d
kp_decode_LBB4_59:
        mov r9d, r12d
        shr r12d, 11
        imul r12d, edi
        mov r14d, 2664
        mov edi, eax
        sub edi, r12d
        jb kp_decode_LBB4_22
        sub r9d, r12d
        movzx eax, word[r10 + 2*r15 + 456]
        cmp r9d, 16777215
        ja kp_decode_LBB4_63
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl edi, 8
        movzx r15d, byte[rsi]
        inc rsi
        or edi, r15d
kp_decode_LBB4_63:
        mov r12d, r9d
        shr r12d, 11
        imul r12d, eax
        mov eax, edi
        sub eax, r12d
        jae kp_decode_LBB4_93
        mov eax, edi
        jmp kp_decode_LBB4_22
kp_decode_LBB4_65:
        mov eax, r13d
kp_decode_LBB4_66:
        mov r9d, r12d
        shr r9d, 11
        imul r9d, edi
        mov edi, eax
        sub edi, r9d
        jae kp_decode_LBB4_69
        shl ebx, 3
        lea r14, [r14 + 2*rbx]
        add r14, 260
        mov r13d, r15d
        jmp kp_decode_LBB4_70
kp_decode_LBB4_68:
        xor edi, edi
        push 3
        pop rdx
        jmp kp_decode_LBB4_111
kp_decode_LBB4_69:
        sub r12d, r9d
        add r14, 516
        push 16
        pop r13
        mov r15d, 256
        mov eax, edi
        mov r9d, r12d
kp_decode_LBB4_70:
        push 1
        pop r12
kp_decode_LBB4_71:
        mov edi, r12d
        movzx edi, word[r14 + 2*rdi]
        cmp r9d, 16777215
        ja kp_decode_LBB4_74
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl eax, 8
        movzx ebx, byte[rsi]
        inc rsi
        or eax, ebx
kp_decode_LBB4_74:
        mov ebx, r9d
        shr r9d, 11
        imul r9d, edi
        mov edi, eax
        sub edi, r9d
        jae kp_decode_LBB4_76
        add r12d, r12d
        jmp kp_decode_LBB4_77
kp_decode_LBB4_76:
        sub ebx, r9d
        lea r12d, [2*r12 + 1]
        mov eax, edi
        mov r9d, ebx
kp_decode_LBB4_77:
        cmp r12d, r15d
        jb kp_decode_LBB4_71
        xor ebx, ebx
        mov dil, 1
        cmp ecx, r11d
        jae kp_decode_LBB4_112
        sub r13d, r15d
        add r13d, r12d
        cmp r13d, 3
        push 3
        pop rcx
        cmovb ecx, r13d
        shl ecx, 7
        add rcx, r10
        add rcx, 864
        push 1
        pop r11
kp_decode_LBB4_80:
        mov r14d, r11d
        movzx r14d, word[rcx + 2*r14]
        cmp r9d, 16777215
        ja kp_decode_LBB4_83
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl eax, 8
        movzx r15d, byte[rsi]
        inc rsi
        or eax, r15d
kp_decode_LBB4_83:
        mov r15d, r9d
        shr r9d, 11
        imul r9d, r14d
        mov r14d, eax
        sub r14d, r9d
        jae kp_decode_LBB4_85
        add r11d, r11d
        jmp kp_decode_LBB4_86
kp_decode_LBB4_85:
        sub r15d, r9d
        lea r11d, [2*r11 + 1]
        mov eax, r14d
        mov r9d, r15d
kp_decode_LBB4_86:
        cmp r11d, 64
        jb kp_decode_LBB4_80
        lea r14d, [r11 - 64]
        cmp r14d, 4
        jb kp_decode_LBB4_112
        mov ecx, r14d
        shr ecx, 1
        cmp r14d, 13
        ja kp_decode_LBB4_94
        dec ecx
        and r11d, 1
        or r11d, 2
        shl r11d, cl
        lea r10, [r10 + 2*r11]
        mov r11d, r14d
        add r11, r11
        sub r10, r11
        add r10, 1374
        jmp kp_decode_LBB4_102
kp_decode_LBB4_90:
        sub r12d, r9d
        mov r14d, 2664
        jmp kp_decode_LBB4_22
kp_decode_LBB4_91:
        xor edi, edi
kp_decode_LBB4_92:
        mov r9d, r12d
        jmp kp_decode_LBB4_111
kp_decode_LBB4_93:
        sub r9d, r12d
        mov r12d, r9d
        jmp kp_decode_LBB4_22
kp_decode_LBB4_94:
        add ecx, -5
kp_decode_LBB4_95:
        cmp r9d, 16777215
        ja kp_decode_LBB4_98
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl eax, 8
        movzx r11d, byte[rsi]
        inc rsi
        or eax, r11d
kp_decode_LBB4_98:
        shr r9d, 1
        xor r11d, r11d
        cmp eax, r9d
        js kp_decode_LBB4_100
        mov r11d, r9d
kp_decode_LBB4_100:
        sub eax, r11d
        dec ecx
        jne kp_decode_LBB4_95
        add r10, 1604
        push 4
        pop rcx
kp_decode_LBB4_102:
        push 1
        pop r11
kp_decode_LBB4_103:
        mov r14d, r11d
        movzx r14d, word[r10 + 2*r14]
        cmp r9d, 16777215
        ja kp_decode_LBB4_106
        cmp rsi, r8
        jae kp_decode_LBB4_110
        shl r9d, 8
        shl eax, 8
        movzx r15d, byte[rsi]
        inc rsi
        or eax, r15d
kp_decode_LBB4_106:
        mov r15d, r9d
        shr r9d, 11
        imul r9d, r14d
        mov r14d, eax
        sub r14d, r9d
        jae kp_decode_LBB4_108
        add r11d, r11d
        jmp kp_decode_LBB4_109
kp_decode_LBB4_108:
        sub r15d, r9d
        lea r11d, [2*r11 + 1]
        mov eax, r14d
        mov r9d, r15d
kp_decode_LBB4_109:
        dec ecx
        jne kp_decode_LBB4_103
        jmp kp_decode_LBB4_112
kp_decode_LBB4_110:
        xor edi, edi
kp_decode_LBB4_111:
        xor ebx, ebx
kp_decode_LBB4_112:
        xor eax, eax
        cmp rsi, r8
        cmovb eax, edx
        cmp r9d, 16777216
        cmovae eax, edx
        test dil, dil
        cmove eax, ebx
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_decode_LBB4_113:
        xor edi, edi
        jmp kp_decode_LBB4_112
LzmaDec_DecodeReal2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov qword[rbp - 192], rdx
        mov r14, rsi
        mov rbx, rdi
        mov r13, qword[rdi + 48]
        push 1
        pop rax
        mov dword[rbp - 140], eax
        mov qword[rbp - 176], rdi
        mov qword[rbp - 200], rsi
kp_decode_LBB5_1:
        mov edx, dword[rbx + 64]
        mov eax, dword[rbx + 68]
        mov qword[rbp - 152], r14
        mov dword[rbp - 116], eax
        test eax, eax
        jne kp_decode_LBB5_3
        mov eax, dword[rbx + 12]
        sub eax, edx
        mov rcx, r14
        sub rcx, r13
        lea rsi, [rax + r13]
        cmp rcx, rax
        cmovbe rsi, r14
        mov qword[rbp - 152], rsi
kp_decode_LBB5_3:
        mov rsi, qword[rbx + 16]
        mov r11d, dword[rbx + 72]
        mov eax, dword[rbx + 76]
        mov dword[rbp - 52], eax
        mov eax, dword[rbx + 80]
        mov dword[rbp - 56], eax
        mov eax, dword[rbx + 84]
        mov dword[rbp - 68], eax
        mov cl, byte[rbx + 8]
        push -1
        pop rax
        mov edi, eax
        shl edi, cl
        mov ecx, dword[rbx + 88]
        mov dword[rbp - 100], ecx
        not edi
        mov dword[rbp - 168], edi
        mov cl, byte[rbx + 4]
        shl eax, cl
        not eax
        mov dword[rbp - 164], eax
        mov edi, dword[rbx]
        mov rax, qword[rbx + 24]
        mov qword[rbp - 64], rax
        mov rax, qword[rbx + 56]
        mov qword[rbp - 96], rax
        mov rcx, qword[rbx + 32]
        push 8
        pop rax
        mov dword[rbp - 160], edi
        sub eax, edi
        mov rdi, rsi
        mov dword[rbp - 156], eax
        mov r8d, dword[rbx + 40]
        mov r12d, dword[rbx + 44]
        mov rbx, rcx
        lea rax, [rsi + 480]
        mov qword[rbp - 216], rax
        lea rax, [rsi + 2664]
        mov qword[rbp - 224], rax
        lea rax, [rsi + 1636]
        mov qword[rbp - 232], rax
        lea rax, [rsi + 864]
        mov qword[rbp - 184], rax
        lea rax, [rsi + 1376]
        mov qword[rbp - 208], rax
        lea rax, [rsi + 3692]
        mov qword[rbp - 240], rax
        mov qword[rbp - 112], 0
        mov r14d, edx
        mov qword[rbp - 80], rsi
kp_decode_LBB5_4:
        cmp r8d, 16777215
        ja kp_decode_LBB5_6
        shl r8d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_6:
        mov ecx, r14d
        and ecx, dword[rbp - 168]
        mov rsi, r11
        mov r10d, r11d
        shl r10d, 4
        lea rdi, [rdi + 2*r10]
        movzx r11d, word[rdi + 2*rcx]
        mov r9d, r8d
        shr r9d, 11
        imul r9d, r11d
        mov eax, r12d
        mov edx, dword[rbp - 52]
        sub eax, r9d
        jae kp_decode_LBB5_14
        mov eax, 2048
        sub eax, r11d
        shr eax, 5
        add eax, r11d
        mov word[rdi + 2*rcx], ax
        mov eax, r14d
        or eax, dword[rbp - 116]
        mov r11, qword[rbp - 240]
        mov r15, r11
        mov r8, qword[rbp - 64]
        mov r10, qword[rbp - 96]
        je kp_decode_LBB5_9
        mov eax, r14d
        and eax, dword[rbp - 164]
        mov ecx, dword[rbp - 160]
        shl eax, cl
        test r13, r13
        mov rcx, r13
        cmove rcx, r10
        movzx edi, byte[r8 + rcx - 1]
        mov ecx, dword[rbp - 156]
        shr edi, cl
        add edi, eax
        imul eax, edi, 768
        lea r15, [r11 + 2*rax]
kp_decode_LBB5_9:
        mov r11, rsi
        cmp r11d, 6
        ja kp_decode_LBB5_18
        sub r11d, 3
        mov eax, 0
        cmovb r11d, eax
        cmp r9d, 16777215
        ja kp_decode_LBB5_12
        shl r9d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_12:
        movzx eax, word[r15 + 2]
        mov edx, r9d
        shr edx, 11
        imul edx, eax
        mov edi, r12d
        sub edi, edx
        jae kp_decode_LBB5_30
        mov ecx, 2048
        sub ecx, eax
        shr ecx, 5
        add ecx, eax
        push 2
        jmp kp_decode_LBB5_31
kp_decode_LBB5_14:
        sub r8d, r9d
        mov r9d, r11d
        shr r9d, 5
        sub r11d, r9d
        mov word[rdi + 2*rcx], r11w
        cmp r8d, 16777215
        mov dword[rbp - 44], r14d
        ja kp_decode_LBB5_16
        shl r8d, 8
        shl eax, 8
        movzx edi, byte[rbx]
        inc rbx
        or eax, edi
kp_decode_LBB5_16:
        mov r11, qword[rbp - 80]
        mov r15, rsi
        mov r14d, r15d
        movzx edi, word[r11 + 2*r14 + 384]
        mov r9d, r8d
        shr r9d, 11
        imul r9d, edi
        mov r12d, eax
        sub r12d, r9d
        jae kp_decode_LBB5_22
        mov edx, 2048
        sub edx, edi
        shr edx, 5
        add edx, edi
        mov word[r11 + 2*r14 + 384], dx
        add r15d, 12
        mov qword[rbp - 88], r15
        mov r14, qword[rbp - 232]
        mov r10, qword[rbp - 64]
        jmp kp_decode_LBB5_118
kp_decode_LBB5_18:
        mov rax, r13
        sub rax, rdx
        mov edx, 0
        cmovb rdx, r10
        cmp r11d, 10
        setb byte[rbp - 45]
        cmp r9d, 16777215
        mov dword[rbp - 44], r14d
        ja kp_decode_LBB5_20
        shl r9d, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_20:
        add rax, r8
        movzx r14d, byte[rdx + rax]
        lea edx, [r14 + r14]
        and edx, 256
        movzx edi, word[r15 + 2*rdx + 514]
        mov eax, r9d
        shr eax, 11
        imul eax, edi
        mov r10d, r12d
        sub r10d, eax
        jae kp_decode_LBB5_36
        mov ecx, 2048
        sub ecx, edi
        shr ecx, 5
        add ecx, edi
        mov r8d, edx
        xor r8d, 256
        push 2
        pop r9
        mov edi, r8d
        jmp kp_decode_LBB5_37
kp_decode_LBB5_22:
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov word[r11 + 2*r14 + 384], di
        mov eax, dword[rbp - 44]
        or eax, dword[rbp - 116]
        je kp_decode_LBB5_262
        sub r8d, r9d
        cmp r8d, 16777215
        ja kp_decode_LBB5_25
        shl r8d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_25:
        movzx edi, word[r11 + 2*r14 + 408]
        mov r9d, r8d
        shr r9d, 11
        imul r9d, edi
        mov eax, r12d
        sub eax, r9d
        jae kp_decode_LBB5_106
        mov eax, 2048
        sub eax, edi
        shr eax, 5
        add eax, edi
        mov word[r11 + 2*r14 + 408], ax
        cmp r9d, 16777215
        ja kp_decode_LBB5_28
        shl r9d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_28:
        mov r14d, dword[rbp - 44]
        mov rax, qword[rbp - 216]
        lea rdi, [rax + 2*r10]
        movzx r10d, word[rdi + 2*rcx]
        mov r8d, r9d
        shr r8d, 11
        imul r8d, r10d
        mov eax, r12d
        sub eax, r8d
        jae kp_decode_LBB5_110
        mov eax, 2048
        sub eax, r10d
        shr eax, 5
        add eax, r10d
        mov word[rdi + 2*rcx], ax
        mov rax, r13
        sub rax, rdx
        mov ecx, 0
        cmovb rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 64]
        add rax, rdx
        mov al, byte[rcx + rax]
        mov byte[rdx + r13], al
        inc r13
        xor eax, eax
        cmp esi, 7
        setae al
        lea r11d, [rax + rax + 9]
        push 1
        pop rax
        mov rdi, qword[rbp - 80]
        jmp kp_decode_LBB5_210
kp_decode_LBB5_30:
        sub r9d, edx
        mov ecx, eax
        shr ecx, 5
        sub eax, ecx
        mov ecx, eax
        mov edx, r9d
        mov r12d, edi
        push 3
kp_decode_LBB5_31:
        pop rax
        mov word[r15 + 2], cx
        cmp edx, 16777215
        ja kp_decode_LBB5_34
        shl edx, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_34:
        mov edi, eax
        movzx ecx, word[r15 + 2*rdi]
        mov eax, edx
        shr eax, 11
        imul eax, ecx
        lea r8d, [rdi + rdi]
        mov r10d, r12d
        sub r10d, eax
        jae kp_decode_LBB5_41
        mov r9d, 2048
        sub r9d, ecx
        shr r9d, 5
        add r9d, ecx
        jmp kp_decode_LBB5_42
kp_decode_LBB5_36:
        sub r9d, eax
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov r8, rdx
        mov ecx, edi
        mov eax, r9d
        mov r12d, r10d
        push 3
        pop r9
        mov edi, edx
kp_decode_LBB5_37:
        mov word[r15 + 2*rdx + 514], cx
        cmp eax, 16777215
        mov qword[rbp - 88], r11
        mov qword[rbp - 136], r13
        ja kp_decode_LBB5_39
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_39:
        mov r13, rbx
        lea edx, [4*r14]
        and edx, edi
        mov qword[rbp - 128], r15
        lea rcx, [r15 + 2*r8]
        lea r8, [rcx + 2*rdx]
        mov r9d, r9d
        movzx ecx, word[r8 + 2*r9]
        mov r10d, eax
        shr r10d, 11
        imul r10d, ecx
        lea r11d, [r9 + r9]
        mov r15d, r12d
        sub r15d, r10d
        jae kp_decode_LBB5_46
        mov ebx, 2048
        sub ebx, ecx
        shr ebx, 5
        add ebx, ecx
        xor edx, edi
        jmp kp_decode_LBB5_47
kp_decode_LBB5_41:
        sub edx, eax
        mov eax, ecx
        shr eax, 5
        sub ecx, eax
        or r8d, 1
        mov r9d, ecx
        mov eax, edx
        mov r12d, r10d
kp_decode_LBB5_42:
        mov word[r15 + 2*rdi], r9w
        mov edi, r8d
        movzx r8d, word[r15 + 2*rdi]
        cmp eax, 16777215
        ja kp_decode_LBB5_44
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_44:
        mov edx, eax
        shr edx, 11
        imul edx, r8d
        lea r9d, [rdi + rdi]
        mov r10d, r12d
        sub r10d, edx
        jae kp_decode_LBB5_51
        mov ecx, 2048
        sub ecx, r8d
        shr ecx, 5
        add ecx, r8d
        jmp kp_decode_LBB5_52
kp_decode_LBB5_46:
        sub eax, r10d
        mov edi, ecx
        shr edi, 5
        sub ecx, edi
        or r11d, 1
        mov ebx, ecx
        mov r10d, eax
        mov r12d, r15d
kp_decode_LBB5_47:
        mov word[r8 + 2*r9], bx
        lea r9d, [8*r14]
        and r9d, edx
        mov rax, qword[rbp - 128]
        lea rax, [rax + 2*rdx]
        lea rdi, [rax + 2*r9]
        mov r8d, r11d
        movzx ebx, word[rdi + 2*r8]
        cmp r10d, 16777215
        ja kp_decode_LBB5_49
        shl r10d, 8
        shl r12d, 8
        movzx eax, byte[r13]
        inc r13
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_49:
        mov eax, r10d
        shr eax, 11
        imul eax, ebx
        lea r11d, [r8 + r8]
        mov r15d, r12d
        sub r15d, eax
        jae kp_decode_LBB5_56
        mov ecx, 2048
        sub ecx, ebx
        shr ecx, 5
        add ecx, ebx
        xor r9d, edx
        jmp kp_decode_LBB5_57
kp_decode_LBB5_51:
        sub eax, edx
        mov ecx, r8d
        shr ecx, 5
        sub r8d, ecx
        or r9d, 1
        mov ecx, r8d
        mov edx, eax
        mov r12d, r10d
kp_decode_LBB5_52:
        mov word[r15 + 2*rdi], cx
        mov edi, r9d
        movzx r8d, word[r15 + 2*rdi]
        cmp edx, 16777215
        ja kp_decode_LBB5_54
        shl edx, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_54:
        mov eax, edx
        shr eax, 11
        imul eax, r8d
        lea r9d, [rdi + rdi]
        mov r10d, r12d
        sub r10d, eax
        jae kp_decode_LBB5_61
        mov ecx, 2048
        sub ecx, r8d
        shr ecx, 5
        add ecx, r8d
        jmp kp_decode_LBB5_62
kp_decode_LBB5_56:
        sub r10d, eax
        mov eax, ebx
        shr eax, 5
        sub ebx, eax
        or r11d, 1
        mov ecx, ebx
        mov eax, r10d
        mov r12d, r15d
kp_decode_LBB5_57:
        mov word[rdi + 2*r8], cx
        mov edx, r14d
        shl edx, 4
        and edx, r9d
        mov rcx, qword[rbp - 128]
        lea rcx, [rcx + 2*r9]
        lea rdi, [rcx + 2*rdx]
        mov r8d, r11d
        movzx ebx, word[rdi + 2*r8]
        cmp eax, 16777215
        ja kp_decode_LBB5_59
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[r13]
        inc r13
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_59:
        mov r10d, eax
        shr r10d, 11
        imul r10d, ebx
        lea r11d, [r8 + r8]
        mov r15d, r12d
        sub r15d, r10d
        jae kp_decode_LBB5_66
        mov ecx, 2048
        sub ecx, ebx
        shr ecx, 5
        add ecx, ebx
        xor edx, r9d
        jmp kp_decode_LBB5_67
kp_decode_LBB5_61:
        sub edx, eax
        mov eax, r8d
        shr eax, 5
        sub r8d, eax
        or r9d, 1
        mov ecx, r8d
        mov eax, edx
        mov r12d, r10d
kp_decode_LBB5_62:
        mov word[r15 + 2*rdi], cx
        mov edi, r9d
        movzx r8d, word[r15 + 2*rdi]
        cmp eax, 16777215
        ja kp_decode_LBB5_64
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_64:
        mov edx, eax
        shr edx, 11
        imul edx, r8d
        lea r9d, [rdi + rdi]
        mov r10d, r12d
        sub r10d, edx
        jae kp_decode_LBB5_71
        mov ecx, 2048
        sub ecx, r8d
        shr ecx, 5
        add ecx, r8d
        jmp kp_decode_LBB5_72
kp_decode_LBB5_66:
        sub eax, r10d
        mov ecx, ebx
        shr ecx, 5
        sub ebx, ecx
        or r11d, 1
        mov ecx, ebx
        mov r10d, eax
        mov r12d, r15d
kp_decode_LBB5_67:
        mov word[rdi + 2*r8], cx
        mov r9d, r14d
        shl r9d, 5
        and r9d, edx
        mov rax, qword[rbp - 128]
        lea rax, [rax + 2*rdx]
        lea rdi, [rax + 2*r9]
        mov r8d, r11d
        movzx ebx, word[rdi + 2*r8]
        cmp r10d, 16777215
        ja kp_decode_LBB5_69
        shl r10d, 8
        shl r12d, 8
        movzx eax, byte[r13]
        inc r13
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_69:
        mov eax, r10d
        shr eax, 11
        imul eax, ebx
        lea r11d, [r8 + r8]
        mov r15d, r12d
        sub r15d, eax
        jae kp_decode_LBB5_76
        mov ecx, 2048
        sub ecx, ebx
        shr ecx, 5
        add ecx, ebx
        xor r9d, edx
        jmp kp_decode_LBB5_77
kp_decode_LBB5_71:
        sub eax, edx
        mov ecx, r8d
        shr ecx, 5
        sub r8d, ecx
        or r9d, 1
        mov ecx, r8d
        mov edx, eax
        mov r12d, r10d
kp_decode_LBB5_72:
        mov word[r15 + 2*rdi], cx
        mov eax, r9d
        movzx edi, word[r15 + 2*rax]
        cmp edx, 16777215
        ja kp_decode_LBB5_74
        shl edx, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_74:
        mov r8d, edx
        shr r8d, 11
        imul r8d, edi
        lea r9d, [rax + rax]
        mov r10d, r12d
        sub r10d, r8d
        jae kp_decode_LBB5_81
        mov ecx, 2048
        sub ecx, edi
        shr ecx, 5
        add ecx, edi
        jmp kp_decode_LBB5_82
kp_decode_LBB5_76:
        sub r10d, eax
        mov eax, ebx
        shr eax, 5
        sub ebx, eax
        or r11d, 1
        mov ecx, ebx
        mov eax, r10d
        mov r12d, r15d
kp_decode_LBB5_77:
        mov word[rdi + 2*r8], cx
        mov edx, r14d
        shl edx, 6
        and edx, r9d
        mov rcx, qword[rbp - 128]
        lea rcx, [rcx + 2*r9]
        lea rdi, [rcx + 2*rdx]
        mov r8d, r11d
        movzx ebx, word[rdi + 2*r8]
        cmp eax, 16777215
        ja kp_decode_LBB5_79
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[r13]
        inc r13
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_79:
        mov r10d, eax
        shr r10d, 11
        imul r10d, ebx
        lea r11d, [r8 + r8]
        mov r15d, r12d
        sub r15d, r10d
        jae kp_decode_LBB5_86
        mov ecx, 2048
        sub ecx, ebx
        shr ecx, 5
        add ecx, ebx
        xor edx, r9d
        jmp kp_decode_LBB5_87
kp_decode_LBB5_81:
        sub edx, r8d
        mov ecx, edi
        shr ecx, 5
        sub edi, ecx
        or r9d, 1
        mov ecx, edi
        mov r8d, edx
        mov r12d, r10d
kp_decode_LBB5_82:
        mov word[r15 + 2*rax], cx
        mov edx, r9d
        movzx edi, word[r15 + 2*rdx]
        cmp r8d, 16777215
        ja kp_decode_LBB5_84
        shl r8d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_84:
        mov eax, r8d
        shr eax, 11
        imul eax, edi
        lea r9d, [rdx + rdx]
        mov r10d, r12d
        sub r10d, eax
        jae kp_decode_LBB5_91
        mov ecx, 2048
        sub ecx, edi
        shr ecx, 5
        add ecx, edi
        jmp kp_decode_LBB5_92
kp_decode_LBB5_86:
        sub eax, r10d
        mov ecx, ebx
        shr ecx, 5
        sub ebx, ecx
        or r11d, 1
        mov ecx, ebx
        mov r10d, eax
        mov r12d, r15d
kp_decode_LBB5_87:
        mov word[rdi + 2*r8], cx
        mov r9d, r14d
        shl r9d, 7
        and r9d, edx
        mov rax, qword[rbp - 128]
        lea rax, [rax + 2*rdx]
        lea r8, [rax + 2*r9]
        mov edi, r11d
        movzx ecx, word[r8 + 2*rdi]
        cmp r10d, 16777215
        ja kp_decode_LBB5_89
        shl r10d, 8
        shl r12d, 8
        movzx eax, byte[r13]
        inc r13
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_89:
        xor esi, esi
        mov al, byte[rbp - 45]
        mov sil, al
        mov eax, r10d
        shr eax, 11
        imul eax, ecx
        lea r11d, [rdi + rdi]
        mov r15d, r12d
        sub r15d, eax
        jae kp_decode_LBB5_96
        mov ebx, 2048
        sub ebx, ecx
        shr ebx, 5
        add ebx, ecx
        xor r9d, edx
        jmp kp_decode_LBB5_97
kp_decode_LBB5_91:
        sub r8d, eax
        mov eax, edi
        shr eax, 5
        sub edi, eax
        or r9d, 1
        mov ecx, edi
        mov eax, r8d
        mov r12d, r10d
kp_decode_LBB5_92:
        mov r10, qword[rbp - 64]
        mov word[r15 + 2*rdx], cx
        mov edi, r9d
        movzx r9d, word[r15 + 2*rdi]
        cmp eax, 16777215
        ja kp_decode_LBB5_94
        shl eax, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_94:
        mov r8d, eax
        shr r8d, 11
        imul r8d, r9d
        lea edx, [rdi + rdi]
        mov ecx, r12d
        sub ecx, r8d
        jae kp_decode_LBB5_99
        mov eax, 2048
        sub eax, r9d
        shr eax, 5
        add eax, r9d
        mov word[r15 + 2*rdi], ax
        jmp kp_decode_LBB5_105
kp_decode_LBB5_96:
        sub r10d, eax
        mov eax, ecx
        shr eax, 5
        sub ecx, eax
        or r11d, 1
        mov ebx, ecx
        mov eax, r10d
        mov r12d, r15d
kp_decode_LBB5_97:
        mov r15, qword[rbp - 88]
        mov r10, qword[rbp - 64]
        lea edx, [rsi + 2*rsi]
        mov word[r8 + 2*rdi], bx
        mov rcx, qword[rbp - 128]
        lea rcx, [rcx + 2*r9]
        add r9d, r9d
        shl r14d, 9
        and r14d, r9d
        add r14, rcx
        mov ecx, r11d
        movzx edi, word[r14 + 2*rcx]
        cmp eax, 16777215
        ja kp_decode_LBB5_100
        shl eax, 8
        shl r12d, 8
        mov rbx, r13
        movzx r8d, byte[r13]
        inc rbx
        or r8d, r12d
        mov r12d, r8d
        jmp kp_decode_LBB5_101
kp_decode_LBB5_99:
        sub eax, r8d
        mov r8d, r9d
        shr r8d, 5
        sub r9d, r8d
        mov word[r15 + 2*rdi], r9w
        or edx, 1
        mov r8d, eax
        mov r12d, ecx
        jmp kp_decode_LBB5_105
kp_decode_LBB5_100:
        mov rbx, r13
kp_decode_LBB5_101:
        lea r11d, [r15 + rdx]
        add r11d, -6
        mov r8d, eax
        shr r8d, 11
        imul r8d, edi
        lea edx, [rcx + rcx]
        mov r9d, r12d
        sub r9d, r8d
        mov r13, qword[rbp - 136]
        jae kp_decode_LBB5_103
        mov eax, 2048
        sub eax, edi
        shr eax, 5
        add eax, edi
        mov word[r14 + 2*rcx], ax
        jmp kp_decode_LBB5_104
kp_decode_LBB5_103:
        sub eax, r8d
        mov r8d, edi
        shr r8d, 5
        sub edi, r8d
        mov word[r14 + 2*rcx], di
        or edx, 1
        mov r8d, eax
        mov r12d, r9d
kp_decode_LBB5_104:
        mov r14d, dword[rbp - 44]
kp_decode_LBB5_105:
        mov rdi, qword[rbp - 80]
        mov byte[r10 + r13], dl
        inc r13
        push 1
        pop rax
        jmp kp_decode_LBB5_210
kp_decode_LBB5_106:
        sub r8d, r9d
        mov edx, edi
        shr edx, 5
        sub edi, edx
        mov word[r11 + 2*r14 + 408], di
        cmp r8d, 16777215
        ja kp_decode_LBB5_108
        shl r8d, 8
        shl eax, 8
        movzx edx, byte[rbx]
        inc rbx
        or eax, edx
kp_decode_LBB5_108:
        mov r10, qword[rbp - 64]
        movzx edi, word[r11 + 2*r14 + 432]
        mov r9d, r8d
        shr r9d, 11
        imul r9d, edi
        mov edx, eax
        sub edx, r9d
        jae kp_decode_LBB5_111
        mov edx, 2048
        sub edx, edi
        shr edx, 5
        add edx, edi
        mov word[r11 + 2*r14 + 432], dx
        mov edi, dword[rbp - 52]
        mov edx, dword[rbp - 56]
        mov dword[rbp - 52], edx
        jmp kp_decode_LBB5_117
kp_decode_LBB5_110:
        sub r9d, r8d
        mov edx, r10d
        shr edx, 5
        sub r10d, edx
        mov word[rdi + 2*rcx], r10w
        mov edi, dword[rbp - 56]
        mov r10, qword[rbp - 64]
        jmp kp_decode_LBB5_117
kp_decode_LBB5_111:
        sub r8d, r9d
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov word[r11 + 2*r14 + 432], di
        cmp r8d, 16777215
        ja kp_decode_LBB5_113
        shl r8d, 8
        shl edx, 8
        movzx eax, byte[rbx]
        inc rbx
        or edx, eax
kp_decode_LBB5_113:
        movzx edi, word[r11 + 2*r14 + 456]
        mov r9d, r8d
        shr r9d, 11
        imul r9d, edi
        mov r10d, edx
        sub r10d, r9d
        jae kp_decode_LBB5_115
        mov eax, 2048
        sub eax, edi
        shr eax, 5
        add eax, edi
        mov r8d, dword[rbp - 68]
        jmp kp_decode_LBB5_116
kp_decode_LBB5_115:
        sub r8d, r9d
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov eax, edi
        mov r9d, r8d
        mov edx, r10d
        mov edi, dword[rbp - 68]
        mov r8d, dword[rbp - 100]
        mov dword[rbp - 100], edi
kp_decode_LBB5_116:
        mov r10, qword[rbp - 64]
        mov edi, dword[rbp - 52]
        mov r11, qword[rbp - 80]
        mov word[r11 + 2*r14 + 456], ax
        mov eax, edx
        mov dword[rbp - 52], r8d
        mov edx, dword[rbp - 56]
        mov dword[rbp - 68], edx
kp_decode_LBB5_117:
        xor edx, edx
        cmp esi, 7
        setae dl
        lea edx, [rdx + 2*rdx]
        add edx, 8
        mov qword[rbp - 88], rdx
        mov r14, qword[rbp - 224]
        mov dword[rbp - 56], edi
kp_decode_LBB5_118:
        movzx edi, word[r14]
        cmp r9d, 16777215
        ja kp_decode_LBB5_120
        shl r9d, 8
        shl eax, 8
        movzx edx, byte[rbx]
        inc rbx
        or eax, edx
kp_decode_LBB5_120:
        mov r8d, r9d
        shr r8d, 11
        imul r8d, edi
        mov edx, eax
        sub edx, r8d
        jae kp_decode_LBB5_125
        mov edx, 2048
        sub edx, edi
        shr edx, 5
        add edx, edi
        mov word[r14], dx
        cmp r8d, 16777215
        ja kp_decode_LBB5_123
        shl r8d, 8
        shl eax, 8
        movzx edx, byte[rbx]
        inc rbx
        or eax, edx
kp_decode_LBB5_123:
        shl ecx, 3
        movzx edx, word[r14 + 2*rcx + 6]
        mov edi, r8d
        shr edi, 11
        imul edi, edx
        mov r10d, eax
        sub r10d, edi
        jae kp_decode_LBB5_132
        mov r9d, 2048
        sub r9d, edx
        shr r9d, 5
        add r9d, edx
        push 2
        pop rdx
        jmp kp_decode_LBB5_133
kp_decode_LBB5_125:
        sub r9d, r8d
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov word[r14], di
        cmp r9d, 16777215
        ja kp_decode_LBB5_127
        shl r9d, 8
        shl edx, 8
        movzx eax, byte[rbx]
        inc rbx
        or edx, eax
kp_decode_LBB5_127:
        movzx edi, word[r14 + 2]
        mov eax, r9d
        shr eax, 11
        imul eax, edi
        mov r12d, edx
        sub r12d, eax
        jae kp_decode_LBB5_135
        mov r8d, 2048
        sub r8d, edi
        shr r8d, 5
        add r8d, edi
        mov word[r14 + 2], r8w
        cmp eax, 16777215
        ja kp_decode_LBB5_130
        shl eax, 8
        shl edx, 8
        movzx edi, byte[rbx]
        inc rbx
        or edx, edi
kp_decode_LBB5_130:
        shl ecx, 3
        movzx r8d, word[r14 + 2*rcx + 262]
        mov edi, eax
        shr edi, 11
        imul edi, r8d
        mov r10d, edx
        sub r10d, edi
        jae kp_decode_LBB5_212
        mov r9d, 2048
        sub r9d, r8d
        shr r9d, 5
        add r9d, r8d
        push 2
        pop r8
        jmp kp_decode_LBB5_213
kp_decode_LBB5_132:
        sub r8d, edi
        mov eax, edx
        shr eax, 5
        sub edx, eax
        mov r9d, edx
        push 3
        pop rdx
        mov edi, r8d
        mov eax, r10d
kp_decode_LBB5_133:
        lea rcx, [r14 + 2*rcx]
        add rcx, 4
        mov word[rcx + 2], r9w
        cmp edi, 16777215
        ja kp_decode_LBB5_143
        shl edi, 8
        shl eax, 8
        movzx r8d, byte[rbx]
        inc rbx
        mov rsi, rbx
        or eax, r8d
        jmp kp_decode_LBB5_144
kp_decode_LBB5_135:
        sub r9d, eax
        mov eax, edi
        shr eax, 5
        sub edi, eax
        mov word[r14 + 2], di
        push 1
        pop rax
        mov r15d, eax
        mov r8d, r9d
kp_decode_LBB5_136:
        cmp r8d, 16777215
        ja kp_decode_LBB5_138
        shl r8d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or r12d, eax
kp_decode_LBB5_138:
        mov ecx, r8d
        mov eax, r15d
        movzx edx, word[r14 + 2*rax + 516]
        shr r8d, 11
        imul r8d, edx
        lea r15d, [rax + rax]
        mov r9d, r12d
        sub r9d, r8d
        jae kp_decode_LBB5_140
        mov edi, 2048
        sub edi, edx
        shr edi, 5
        add edi, edx
        jmp kp_decode_LBB5_141
kp_decode_LBB5_140:
        sub ecx, r8d
        mov edi, edx
        shr edi, 5
        sub edx, edi
        or r15d, 1
        mov edi, edx
        mov r8d, ecx
        mov r12d, r9d
kp_decode_LBB5_141:
        mov word[r14 + 2*rax + 516], di
        cmp r15d, 256
        jb kp_decode_LBB5_136
        add r15d, -240
        mov r14d, dword[rbp - 44]
        mov r11, qword[rbp - 96]
        mov rdi, qword[rbp - 80]
        jmp kp_decode_LBB5_154
kp_decode_LBB5_143:
        mov rsi, rbx
kp_decode_LBB5_144:
        mov r14d, dword[rbp - 44]
        mov r8d, edx
        movzx r10d, word[rcx + 2*r8]
        mov edx, edi
        shr edx, 11
        imul edx, r10d
        lea r9d, [r8 + r8]
        mov ebx, eax
        sub ebx, edx
        jae kp_decode_LBB5_146
        mov r11d, 2048
        sub r11d, r10d
        shr r11d, 5
        add r11d, r10d
        jmp kp_decode_LBB5_147
kp_decode_LBB5_146:
        sub edi, edx
        mov eax, r10d
        shr eax, 5
        sub r10d, eax
        or r9d, 1
        mov r11d, r10d
        mov edx, edi
        mov eax, ebx
kp_decode_LBB5_147:
        mov word[rcx + 2*r8], r11w
        mov edi, r9d
        movzx r9d, word[rcx + 2*rdi]
        cmp edx, 16777215
        mov rbx, rsi
        ja kp_decode_LBB5_149
        shl edx, 8
        shl eax, 8
        movzx r8d, byte[rbx]
        inc rbx
        or eax, r8d
kp_decode_LBB5_149:
        mov rsi, qword[rbp - 80]
        mov r8d, edx
        shr r8d, 11
        imul r8d, r9d
        lea r15d, [rdi + rdi]
        mov r11d, eax
        sub r11d, r8d
        jae kp_decode_LBB5_151
        mov r10d, 2048
        sub r10d, r9d
        shr r10d, 5
        add r10d, r9d
        jmp kp_decode_LBB5_152
kp_decode_LBB5_151:
        sub edx, r8d
        mov eax, r9d
        shr eax, 5
        sub r9d, eax
        or r15d, 1
        mov r10d, r9d
        mov r8d, edx
        mov eax, r11d
kp_decode_LBB5_152:
        mov r11, qword[rbp - 96]
        mov word[rcx + 2*rdi], r10w
        add r15d, -8
        mov r12d, eax
        mov r10, qword[rbp - 64]
kp_decode_LBB5_153:
        mov rdi, rsi
kp_decode_LBB5_154:
        cmp dword[rbp - 88], 12
        jb kp_decode_LBB5_201
        cmp r15d, 3
        push 3
        pop rax
        cmovb eax, r15d
        cmp r8d, 16777215
        mov qword[rbp - 112], r15
        ja kp_decode_LBB5_157
        shl r8d, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_157:
        mov rsi, rdi
        shl eax, 7
        mov rcx, qword[rbp - 184]
        movzx edx, word[rcx + rax + 2]
        mov ecx, r8d
        shr ecx, 11
        imul ecx, edx
        mov r9d, r12d
        sub r9d, ecx
        jae kp_decode_LBB5_159
        mov edi, 2048
        sub edi, edx
        shr edi, 5
        add edi, edx
        push 2
        jmp kp_decode_LBB5_160
kp_decode_LBB5_159:
        sub r8d, ecx
        mov ecx, edx
        shr ecx, 5
        sub edx, ecx
        mov edi, edx
        mov ecx, r8d
        mov r12d, r9d
        push 3
kp_decode_LBB5_160:
        pop rdx
        add rax, qword[rbp - 184]
        mov word[rax + 2], di
        cmp ecx, 16777215
        ja kp_decode_LBB5_163
        shl ecx, 8
        shl r12d, 8
        movzx edi, byte[rbx]
        inc rbx
        or edi, r12d
        mov r12d, edi
kp_decode_LBB5_163:
        mov edi, edx
        movzx r9d, word[rax + 2*rdi]
        mov edx, ecx
        shr edx, 11
        imul edx, r9d
        lea r8d, [rdi + rdi]
        mov r11d, r12d
        sub r11d, edx
        jae kp_decode_LBB5_165
        mov r10d, 2048
        sub r10d, r9d
        shr r10d, 5
        add r10d, r9d
        jmp kp_decode_LBB5_166
kp_decode_LBB5_165:
        sub ecx, edx
        mov edx, r9d
        shr edx, 5
        sub r9d, edx
        or r8d, 1
        mov r10d, r9d
        mov edx, ecx
        mov r12d, r11d
kp_decode_LBB5_166:
        mov word[rax + 2*rdi], r10w
        mov edi, r8d
        movzx r8d, word[rax + 2*rdi]
        cmp edx, 16777215
        ja kp_decode_LBB5_168
        shl edx, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_168:
        mov ecx, edx
        shr ecx, 11
        imul ecx, r8d
        lea r9d, [rdi + rdi]
        mov r11d, r12d
        sub r11d, ecx
        jae kp_decode_LBB5_170
        mov r10d, 2048
        sub r10d, r8d
        shr r10d, 5
        add r10d, r8d
        jmp kp_decode_LBB5_171
kp_decode_LBB5_170:
        sub edx, ecx
        mov ecx, r8d
        shr ecx, 5
        sub r8d, ecx
        or r9d, 1
        mov r10d, r8d
        mov ecx, edx
        mov r12d, r11d
kp_decode_LBB5_171:
        mov word[rax + 2*rdi], r10w
        mov edi, r9d
        movzx r8d, word[rax + 2*rdi]
        cmp ecx, 16777215
        ja kp_decode_LBB5_173
        shl ecx, 8
        shl r12d, 8
        movzx edx, byte[rbx]
        inc rbx
        or edx, r12d
        mov r12d, edx
kp_decode_LBB5_173:
        mov edx, ecx
        shr edx, 11
        imul edx, r8d
        lea r9d, [rdi + rdi]
        mov r11d, r12d
        sub r11d, edx
        jae kp_decode_LBB5_175
        mov r10d, 2048
        sub r10d, r8d
        shr r10d, 5
        add r10d, r8d
        jmp kp_decode_LBB5_176
kp_decode_LBB5_175:
        sub ecx, edx
        mov edx, r8d
        shr edx, 5
        sub r8d, edx
        or r9d, 1
        mov r10d, r8d
        mov edx, ecx
        mov r12d, r11d
kp_decode_LBB5_176:
        mov word[rax + 2*rdi], r10w
        mov edi, r9d
        movzx r8d, word[rax + 2*rdi]
        cmp edx, 16777215
        ja kp_decode_LBB5_178
        shl edx, 8
        shl r12d, 8
        movzx ecx, byte[rbx]
        inc rbx
        or ecx, r12d
        mov r12d, ecx
kp_decode_LBB5_178:
        mov ecx, edx
        shr ecx, 11
        imul ecx, r8d
        lea r9d, [rdi + rdi]
        mov r11d, r12d
        sub r11d, ecx
        jae kp_decode_LBB5_180
        mov r10d, 2048
        sub r10d, r8d
        shr r10d, 5
        add r10d, r8d
        jmp kp_decode_LBB5_181
kp_decode_LBB5_180:
        sub edx, ecx
        mov ecx, r8d
        shr ecx, 5
        sub r8d, ecx
        or r9d, 1
        mov r10d, r8d
        mov ecx, edx
        mov r12d, r11d
kp_decode_LBB5_181:
        mov r11, qword[rbp - 96]
        mov word[rax + 2*rdi], r10w
        mov edx, r9d
        movzx edi, word[rax + 2*rdx]
        cmp ecx, 16777215
        ja kp_decode_LBB5_183
        shl ecx, 8
        shl r12d, 8
        movzx r8d, byte[rbx]
        inc rbx
        or r8d, r12d
        mov r12d, r8d
kp_decode_LBB5_183:
        mov r9d, ecx
        shr r9d, 11
        imul r9d, edi
        lea r14d, [rdx + rdx]
        mov r10d, r12d
        sub r10d, r9d
        mov qword[rbp - 136], r13
        jae kp_decode_LBB5_185
        mov r8d, 2048
        sub r8d, edi
        shr r8d, 5
        add r8d, edi
        jmp kp_decode_LBB5_186
kp_decode_LBB5_185:
        sub ecx, r9d
        mov r8d, edi
        shr r8d, 5
        sub edi, r8d
        or r14d, 1
        mov r8d, edi
        mov r9d, ecx
        mov r12d, r10d
kp_decode_LBB5_186:
        mov word[rax + 2*rdx], r8w
        lea edx, [r14 - 64]
        cmp edx, 4
        mov rdi, rsi
        jb kp_decode_LBB5_195
        mov ecx, edx
        shr ecx, 1
        and r14d, 1
        or r14d, 2
        cmp edx, 13
        ja kp_decode_LBB5_215
        dec ecx
        shl r14d, cl
        mov rax, qword[rbp - 208]
        lea rax, [rax + 2*r14]
        mov edx, edx
        add rdx, rdx
        sub rax, rdx
        add rax, -2
        push 1
        pop r10
        mov edx, r10d
kp_decode_LBB5_189:
        cmp r9d, 16777215
        ja kp_decode_LBB5_191
        shl r9d, 8
        shl r12d, 8
        movzx edi, byte[rbx]
        inc rbx
        or r12d, edi
kp_decode_LBB5_191:
        mov rsi, rbx
        mov edi, r10d
        movzx r11d, word[rax + 2*rdi]
        mov r8d, r9d
        shr r8d, 11
        imul r8d, r11d
        lea r10d, [rdi + rdi]
        mov r15d, r12d
        sub r15d, r8d
        jae kp_decode_LBB5_193
        mov ebx, 2048
        sub ebx, r11d
        shr ebx, 5
        add ebx, r11d
        mov r9d, r8d
        jmp kp_decode_LBB5_194
kp_decode_LBB5_193:
        sub r9d, r8d
        mov r8d, r11d
        shr r8d, 5
        sub r11d, r8d
        or r10d, 1
        or r14d, edx
        mov ebx, r11d
        mov r8d, r9d
        mov r12d, r15d
kp_decode_LBB5_194:
        mov word[rax + 2*rdi], bx
        add edx, edx
        dec ecx
        mov rbx, rsi
        mov rdi, qword[rbp - 80]
        mov r11, qword[rbp - 96]
        jne kp_decode_LBB5_189
        jmp kp_decode_LBB5_196
kp_decode_LBB5_195:
        mov r8d, r9d
        mov r14d, edx
kp_decode_LBB5_196:
        mov eax, dword[rbp - 116]
        test eax, eax
        je kp_decode_LBB5_198
        cmp r14d, eax
        jmp kp_decode_LBB5_199
kp_decode_LBB5_198:
        cmp r14d, dword[rbp - 44]
kp_decode_LBB5_199:
        mov ecx, dword[rbp - 56]
        mov r13, qword[rbp - 136]
        mov r10, qword[rbp - 64]
        mov r15, qword[rbp - 112]
        jae kp_decode_LBB5_262
        inc r14d
        xor eax, eax
        cmp dword[rbp - 88], 19
        setae al
        lea eax, [rax + 2*rax + 7]
        mov qword[rbp - 88], rax
        mov eax, dword[rbp - 68]
        mov dword[rbp - 100], eax
        mov dword[rbp - 68], ecx
        mov eax, dword[rbp - 52]
        mov dword[rbp - 56], eax
        mov dword[rbp - 52], r14d
        mov r14d, dword[rbp - 44]
kp_decode_LBB5_201:
        mov rax, qword[rbp - 152]
        sub rax, r13
        je kp_decode_LBB5_261
        mov rsi, rdi
        add r15d, 2
        cmp rax, r15
        cmovae rax, r15
        mov ecx, dword[rbp - 52]
        mov rdx, r13
        sub rdx, rcx
        mov ecx, 0
        cmovb rcx, r11
        add rcx, rdx
        sub r15d, eax
        mov qword[rbp - 112], r15
        mov rdx, r11
        sub rdx, rcx
        cmp rax, rdx
        jbe kp_decode_LBB5_206
        mov edx, eax
kp_decode_LBB5_204:
        mov dil, byte[r10 + rcx]
        mov byte[r10 + r13], dil
        inc r13
        inc rcx
        cmp rcx, r11
        mov edi, 0
        cmove rcx, rdi
        dec edx
        jne kp_decode_LBB5_204
        mov r11, qword[rbp - 88]
        jmp kp_decode_LBB5_209
kp_decode_LBB5_206:
        lea rdx, [r10 + r13]
        sub rcx, r13
        mov rdi, rax
        mov r11, qword[rbp - 88]
kp_decode_LBB5_207:
        mov r9b, byte[rdx + rcx]
        mov byte[rdx], r9b
        inc rdx
        dec rdi
        jne kp_decode_LBB5_207
        add r13, rax
kp_decode_LBB5_209:
        mov rdi, rsi
kp_decode_LBB5_210:
        add r14d, eax
        cmp r13, qword[rbp - 152]
        jae kp_decode_LBB5_253
        cmp rbx, qword[rbp - 192]
        jb kp_decode_LBB5_4
        jmp kp_decode_LBB5_253
kp_decode_LBB5_212:
        sub eax, edi
        mov edx, r8d
        shr edx, 5
        sub r8d, edx
        mov r9d, r8d
        push 3
        pop r8
        mov edi, eax
        mov edx, r10d
kp_decode_LBB5_213:
        lea rax, [r14 + 2*rcx]
        add rax, 260
        mov word[rax + 2], r9w
        cmp edi, 16777215
        ja kp_decode_LBB5_224
        shl edi, 8
        shl edx, 8
        movzx ecx, byte[rbx]
        inc rbx
        mov rsi, rbx
        or edx, ecx
        jmp kp_decode_LBB5_225
kp_decode_LBB5_215:
        add ecx, -5
        mov r13, qword[rbp - 136]
kp_decode_LBB5_216:
        cmp r9d, 16777215
        ja kp_decode_LBB5_218
        shl r9d, 8
        shl r12d, 8
        movzx edx, byte[rbx]
        inc rbx
        or edx, r12d
        mov eax, r9d
        mov r12d, edx
        jmp kp_decode_LBB5_219
kp_decode_LBB5_218:
        mov eax, r9d
kp_decode_LBB5_219:
        shr r9d, 1
        mov edx, r12d
        sub edx, r9d
        mov r12d, edx
        sar r12d, 31
        lea r14d, [r12 + 2*r14]
        inc r14d
        and r12d, r9d
        add r12d, edx
        dec ecx
        jne kp_decode_LBB5_216
        cmp eax, 33554431
        ja kp_decode_LBB5_222
        shl r9d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_222:
        shl r14d, 4
        movzx ecx, word[rdi + 1606]
        mov eax, r9d
        shr eax, 11
        imul eax, ecx
        mov edi, r12d
        sub edi, eax
        jae kp_decode_LBB5_234
        mov edx, 2048
        sub edx, ecx
        shr edx, 5
        add edx, ecx
        push 2
        jmp kp_decode_LBB5_235
kp_decode_LBB5_224:
        mov rsi, rbx
kp_decode_LBB5_225:
        mov r14d, dword[rbp - 44]
        mov r8d, r8d
        movzx r10d, word[rax + 2*r8]
        mov ecx, edi
        shr ecx, 11
        imul ecx, r10d
        lea r9d, [r8 + r8]
        mov ebx, edx
        sub ebx, ecx
        jae kp_decode_LBB5_227
        mov r11d, 2048
        sub r11d, r10d
        shr r11d, 5
        add r11d, r10d
        jmp kp_decode_LBB5_228
kp_decode_LBB5_227:
        sub edi, ecx
        mov ecx, r10d
        shr ecx, 5
        sub r10d, ecx
        or r9d, 1
        mov r11d, r10d
        mov ecx, edi
        mov edx, ebx
kp_decode_LBB5_228:
        mov word[rax + 2*r8], r11w
        mov edi, r9d
        movzx r9d, word[rax + 2*rdi]
        cmp ecx, 16777215
        mov rbx, rsi
        mov r10, qword[rbp - 64]
        ja kp_decode_LBB5_230
        shl ecx, 8
        shl edx, 8
        movzx r12d, byte[rbx]
        inc rbx
        or r12d, edx
        jmp kp_decode_LBB5_231
kp_decode_LBB5_230:
        mov r12d, edx
kp_decode_LBB5_231:
        mov rsi, qword[rbp - 80]
        mov r11, qword[rbp - 96]
        mov r8d, ecx
        shr r8d, 11
        imul r8d, r9d
        lea r15d, [rdi + rdi]
        mov edx, r12d
        sub edx, r8d
        jae kp_decode_LBB5_233
        mov ecx, 2048
        sub ecx, r9d
        shr ecx, 5
        add ecx, r9d
        mov word[rax + 2*rdi], cx
        jmp kp_decode_LBB5_153
kp_decode_LBB5_233:
        sub ecx, r8d
        mov r8d, r9d
        shr r8d, 5
        sub r9d, r8d
        mov word[rax + 2*rdi], r9w
        or r15d, 1
        mov r8d, ecx
        mov r12d, edx
        jmp kp_decode_LBB5_153
kp_decode_LBB5_234:
        sub r9d, eax
        mov eax, ecx
        shr eax, 5
        sub ecx, eax
        or r14d, 1
        mov edx, ecx
        mov eax, r9d
        mov r12d, edi
        push 3
kp_decode_LBB5_235:
        pop rcx
        mov rdi, rsi
        mov word[rsi + 1606], dx
        cmp eax, 16777215
        ja kp_decode_LBB5_238
        shl eax, 8
        shl r12d, 8
        movzx edx, byte[rbx]
        inc rbx
        or edx, r12d
        mov r12d, edx
kp_decode_LBB5_238:
        mov edx, ecx
        movzx r8d, word[rdi + 2*rdx + 1604]
        mov ecx, eax
        shr ecx, 11
        imul ecx, r8d
        lea edi, [rdx + rdx]
        mov r10d, r12d
        sub r10d, ecx
        jae kp_decode_LBB5_240
        mov r9d, 2048
        sub r9d, r8d
        shr r9d, 5
        add r9d, r8d
        jmp kp_decode_LBB5_241
kp_decode_LBB5_240:
        sub eax, ecx
        mov ecx, r8d
        shr ecx, 5
        sub r8d, ecx
        or edi, 1
        or r14d, 2
        mov r9d, r8d
        mov ecx, eax
        mov r12d, r10d
kp_decode_LBB5_241:
        mov word[rsi + 2*rdx + 1604], r9w
        mov edx, edi
        movzx edi, word[rsi + 2*rdx + 1604]
        cmp ecx, 16777215
        ja kp_decode_LBB5_243
        shl ecx, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_243:
        mov eax, ecx
        shr eax, 11
        imul eax, edi
        lea r8d, [rdx + rdx]
        mov r10d, r12d
        sub r10d, eax
        jae kp_decode_LBB5_245
        mov r9d, 2048
        sub r9d, edi
        shr r9d, 5
        add r9d, edi
        jmp kp_decode_LBB5_246
kp_decode_LBB5_245:
        sub ecx, eax
        mov eax, edi
        shr eax, 5
        sub edi, eax
        or r8d, 1
        or r14d, 4
        mov r9d, edi
        mov eax, ecx
        mov r12d, r10d
kp_decode_LBB5_246:
        mov word[rsi + 2*rdx + 1604], r9w
        mov ecx, r8d
        movzx edx, word[rsi + 2*rcx + 1604]
        cmp eax, 16777215
        ja kp_decode_LBB5_248
        shl eax, 8
        shl r12d, 8
        movzx edi, byte[rbx]
        inc rbx
        or edi, r12d
        mov r12d, edi
kp_decode_LBB5_248:
        mov r8d, eax
        shr r8d, 11
        imul r8d, edx
        mov edi, r12d
        sub edi, r8d
        jae kp_decode_LBB5_250
        mov eax, 2048
        sub eax, edx
        shr eax, 5
        add eax, edx
        mov rdi, rsi
        mov word[rsi + 2*rcx + 1604], ax
        jmp kp_decode_LBB5_196
kp_decode_LBB5_250:
        sub eax, r8d
        mov r8d, edx
        shr r8d, 5
        sub edx, r8d
        mov word[rsi + 2*rcx + 1604], dx
        or r14d, 8
        cmp r14d, -1
        je kp_decode_LBB5_252
        mov r8d, eax
        mov r12d, edi
        mov rdi, rsi
        jmp kp_decode_LBB5_196
kp_decode_LBB5_252:
        mov rcx, qword[rbp - 112]
        add ecx, 274
        mov qword[rbp - 112], rcx
        mov r11, qword[rbp - 88]
        add r11d, -12
        mov r12d, edi
        mov r8d, eax
        mov r14d, dword[rbp - 44]
kp_decode_LBB5_253:
        cmp r8d, 16777215
        ja kp_decode_LBB5_255
        shl r8d, 8
        shl r12d, 8
        movzx eax, byte[rbx]
        inc rbx
        or eax, r12d
        mov r12d, eax
kp_decode_LBB5_255:
        mov eax, dword[rbp - 68]
        mov rcx, rbx
        mov rdx, qword[rbp - 112]
        mov rbx, qword[rbp - 176]
        mov qword[rbx + 32], rcx
        mov dword[rbx + 40], r8d
        mov dword[rbx + 44], r12d
        mov dword[rbx + 92], edx
        mov qword[rbx + 48], r13
        mov dword[rbx + 64], r14d
        mov ecx, dword[rbp - 52]
        mov dword[rbx + 76], ecx
        mov ecx, dword[rbp - 56]
        mov dword[rbx + 80], ecx
        mov dword[rbx + 84], eax
        mov eax, dword[rbp - 100]
        mov dword[rbx + 88], eax
        mov dword[rbx + 72], r11d
        cmp dword[rbx + 68], 0
        jne kp_decode_LBB5_258
        mov eax, dword[rbx + 12]
        cmp r14d, eax
        jb kp_decode_LBB5_258
        mov dword[rbx + 68], eax
kp_decode_LBB5_258:
        mov rdi, rbx
        mov r14, qword[rbp - 200]
        mov rsi, r14
        call LzmaDec_WriteRem
        mov r13, qword[rbx + 48]
        cmp r13, r14
        jae kp_decode_LBB5_263
        mov eax, dword[rbx + 92]
        mov rcx, qword[rbp - 192]
        cmp qword[rbx + 32], rcx
        jae kp_decode_LBB5_264
        cmp eax, 274
        jb kp_decode_LBB5_1
        jmp kp_decode_LBB5_264
kp_decode_LBB5_261:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 152]
        mov qword[rax + 48], rcx
kp_decode_LBB5_262:
        mov eax, dword[rbp - 140]
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_decode_LBB5_263:
        mov eax, dword[rbx + 92]
kp_decode_LBB5_264:
        mov dword[rbp - 140], 0
        cmp eax, 275
        jb kp_decode_LBB5_262
        mov dword[rbx + 92], 274
        jmp kp_decode_LBB5_262
LzmaDec_DecodeToBuf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 44], r9d
        mov r9, rcx
        mov r10, qword[rdx]
        mov rax, qword[r8]
        mov qword[rbp - 80], rdx
        and qword[rdx], 0
        mov qword[rbp - 56], rsi
        mov qword[rbp - 88], r8
        and qword[r8], 0
        mov rbx, rdi
        mov qword[rbp - 72], rdi
kp_decode_LBB6_1:
        mov qword[rbp - 104], rax
        mov qword[rbp - 64], rax
        mov r14, qword[rbx + 48]
        mov rax, qword[rbx + 56]
        cmp r14, rax
        jne kp_decode_LBB6_3
        and qword[rbx + 48], 0
        xor r14d, r14d
kp_decode_LBB6_3:
        mov rcx, rax
        sub rcx, r14
        lea rsi, [r14 + r10]
        mov qword[rbp - 96], r10
        cmp r10, rcx
        cmova rsi, rax
        mov r8d, dword[rbp - 44]
        mov eax, 0
        cmova r8d, eax
        mov rdi, rbx
        mov qword[rbp - 112], r9
        mov rdx, r9
        lea rcx, [rbp - 64]
        mov r9, qword[rbp + 16]
        call LzmaDec_DecodeToDic
        mov dword[rbp - 48], eax
        mov r15, qword[rbp - 64]
        mov rax, qword[rbp - 88]
        add qword[rax], r15
        mov r13, qword[rbx + 48]
        mov r12, r13
        sub r12, r14
        mov rsi, qword[rbx + 24]
        add rsi, r14
        mov rdi, qword[rbp - 56]
        mov rdx, r12
        call memcpy
        mov ecx, dword[rbp - 48]
        mov rax, qword[rbp - 80]
        add qword[rax], r12
        test ecx, ecx
        jne kp_decode_LBB6_6
        cmp r13, r14
        mov r9, qword[rbp - 112]
        mov rax, qword[rbp - 104]
        mov rbx, qword[rbp - 72]
        mov r10, qword[rbp - 96]
        je kp_decode_LBB6_6
        sub r10, r12
        add qword[rbp - 56], r12
        sub rax, r15
        add r9, r15
        test r10, r10
        jne kp_decode_LBB6_1
kp_decode_LBB6_6:
        mov eax, ecx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
LzmaDec_FreeProbs:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rsi
        mov rbx, rdi
        mov rsi, qword[rdi + 16]
        mov rdi, rax
        call qword[rax + 8]
        and qword[rbx + 16], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
LzmaDec_Free:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rsi, qword[rdi + 16]
        mov rdi, rbx
        call qword[rbx + 8]
        and qword[r14 + 16], 0
        mov rsi, qword[r14 + 24]
        mov rdi, rbx
        call qword[rbx + 8]
        and qword[r14 + 24], 0
        pop rbx
        pop r14
        pop rbp
        ret
LzmaProps_Decode:
        push rbp
        mov rbp, rsp
        push 4
        pop rax
        cmp edx, 5
        jb kp_decode_LBB9_3
        mov ecx, dword[rsi + 1]
        cmp ecx, 4097
        mov edx, 4096
        cmovae edx, ecx
        mov dword[rdi + 12], edx
        mov cl, byte[rsi]
        cmp cl, -32
        ja kp_decode_LBB9_3
        movzx ecx, cl
        mov dl, 9
        mov eax, ecx
        div dl
        mov edx, eax
        movzx eax, ah
        mov dword[rdi], eax
        mov sil, 45
        mov eax, ecx
        div sil
        movzx eax, al
        mov dword[rdi + 8], eax
        movzx eax, dl
        mov cl, 5
        div cl
        movzx eax, ah
        mov dword[rdi + 4], eax
        xor eax, eax
kp_decode_LBB9_3:
        pop rbp
        ret
LzmaDec_AllocateProbs:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov r14, rcx
        mov rbx, rdi
        lea rdi, [rbp - 32]
        call LzmaProps_Decode
        test eax, eax
        jne kp_decode_LBB10_3
        lea rsi, [rbp - 32]
        mov rdi, rbx
        mov rdx, r14
        call LzmaDec_AllocateProbs2
        test eax, eax
        jne kp_decode_LBB10_3
        movups xmm0, dqword[rbp - 32]
        movups dqword[rbx], xmm0
        xor eax, eax
kp_decode_LBB10_3:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
LzmaDec_AllocateProbs2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov ecx, dword[rsi + 4]
        add ecx, dword[rsi]
        mov r15d, 768
        shl r15d, cl
        mov r14, rdi
        add r15d, 1846
        mov rsi, qword[rdi + 16]
        test rsi, rsi
        je kp_decode_LBB11_2
        cmp r15d, dword[r14 + 104]
        je kp_decode_LBB11_4
kp_decode_LBB11_2:
        mov rdi, rbx
        call qword[rbx + 8]
        and qword[r14 + 16], 0
        mov esi, r15d
        add rsi, rsi
        mov rdi, rbx
        call qword[rbx]
        mov qword[r14 + 16], rax
        mov dword[r14 + 104], r15d
        test rax, rax
        je kp_decode_LBB11_3
kp_decode_LBB11_4:
        xor eax, eax
        jmp kp_decode_LBB11_5
kp_decode_LBB11_3:
        push 2
        pop rax
kp_decode_LBB11_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
LzmaDec_Allocate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r14, rcx
        mov rbx, rdi
        lea rdi, [rbp - 40]
        call LzmaProps_Decode
        test eax, eax
        jne kp_decode_LBB12_7
        lea rsi, [rbp - 40]
        mov rdi, rbx
        mov rdx, r14
        call LzmaDec_AllocateProbs2
        test eax, eax
        jne kp_decode_LBB12_7
        mov eax, dword[rbp - 28]
        cmp rax, 4194304
        mov ecx, 1048575
        mov edx, 4095
        cmovae rdx, rcx
        cmp rax, 1073741824
        mov r15d, 4194303
        cmovb r15, rdx
        lea rcx, [r15 + rax]
        not r15
        and r15, rcx
        cmp r15, rax
        cmovbe r15, rax
        mov rsi, qword[rbx + 24]
        test rsi, rsi
        je kp_decode_LBB12_4
        cmp r15, qword[rbx + 56]
        je kp_decode_LBB12_6
kp_decode_LBB12_4:
        mov rdi, r14
        call qword[r14 + 8]
        and qword[rbx + 24], 0
        mov rdi, r14
        mov rsi, r15
        call qword[r14]
        mov qword[rbx + 24], rax
        test rax, rax
        je kp_decode_LBB12_5
kp_decode_LBB12_6:
        mov qword[rbx + 56], r15
        movups xmm0, dqword[rbp - 40]
        movups dqword[rbx], xmm0
        xor eax, eax
        jmp kp_decode_LBB12_7
kp_decode_LBB12_5:
        mov rsi, qword[rbx + 16]
        mov rdi, r14
        call qword[r14 + 8]
        and qword[rbx + 16], 0
        push 2
        pop rax
kp_decode_LBB12_7:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
LzmaDecode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r12, rcx
        mov rcx, qword[rsi]
        mov rbx, qword[r12]
        and qword[r12], 0
        mov rax, qword[rbp + 24]
        and qword[rsi], 0
        and dword[rax], 0
        cmp rbx, 5
        jae kp_decode_LBB13_2
        push 6
        pop r14
        jmp kp_decode_LBB13_6
kp_decode_LBB13_2:
        mov r15, rsi
        mov r13, rdi
        mov qword[rbp - 48], rcx
        mov qword[rbp - 56], rdx
        mov rcx, qword[rbp + 32]
        xorps xmm0, xmm0
        lea rdi, [rbp - 192]
        movups dqword[rdi + 16], xmm0
        mov rsi, r8
        mov edx, r9d
        call LzmaDec_AllocateProbs
        mov r14d, eax
        test eax, eax
        jne kp_decode_LBB13_6
        lea rdi, [rbp - 192]
        mov qword[rdi + 24], r13
        mov rsi, qword[rbp - 48]
        mov qword[rdi + 56], rsi
        and qword[rdi + 48], 0
        mov rax, 4294967296
        mov qword[rdi + 92], rax
        and dword[rdi + 108], 0
        and qword[rdi + 64], 0
        mov r8d, dword[rbp + 16]
        mov dword[rdi + 100], 1
        mov qword[r12], rbx
        mov r13, rdi
        mov rdx, qword[rbp - 56]
        mov rcx, r12
        mov rbx, qword[rbp + 24]
        mov r9, rbx
        call LzmaDec_DecodeToDic
        mov r14d, eax
        mov rax, qword[r13 + 48]
        mov qword[r15], rax
        test r14d, r14d
        jne kp_decode_LBB13_5
        xor eax, eax
        cmp dword[rbx], 3
        push 6
        pop r14
        cmovne r14d, eax
kp_decode_LBB13_5:
        mov rsi, qword[rbp - 176]
        mov rdi, qword[rbp + 32]
        call qword[rdi + 8]
kp_decode_LBB13_6:
        mov eax, r14d
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
decode_kp:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 56
        mov eax, esi
        movups xmm0, dqword[kp_decode_L__const_decode_kp_alloc]
        lea r10, [rbp - 64]
        movaps dqword[r10], xmm0
        mov esi, ecx
        lea rcx, [rbp - 40]
        mov qword[rcx], rsi
        mov ebx, eax
        lea rsi, [rbp - 32]
        mov qword[rsi], rbx
        lea r8, [rbp - 17]
        mov byte[r8], 93
        mov byte[r8 + 1], al
        mov byte[rbp - 15], ah
        mov r9d, eax
        shr r9d, 16
        mov byte[r8 + 3], r9b
        shr eax, 24
        mov byte[r8 + 4], al
        sub rsp, 8
        lea rax, [rbp - 12]
        push 5
        pop r9
        push r10
        push rax
        push 1
        call LzmaDecode
        add rsp, 32
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne kp_decode_LBB14_3
        cmp qword[rbp - 32], rbx
        jne kp_decode_LBB14_3
        mov eax, dword[rbp - 12]
        cmp eax, 1
        sete cl
        cmp eax, 4
        sete al
        or al, cl
        movzx eax, al
kp_decode_LBB14_3:
        add rsp, 56
        pop rbx
        pop rbp
        ret
prob_alloc:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp rsi, 32769
        lea rcx, [probabilities]
        cmovb rax, rcx
        pop rbp
        ret
prob_free:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 8
kp_decode_L__const_decode_kp_alloc:
        dq prob_alloc
        dq prob_free
align 16
kp_decode_initial:
kp_decode_initial_end:
align 8
kp_decode_constructors:
kp_decode_constructors_end:
virtual at kp_decode_bss
        align 16
probabilities:
        rb 32768
align 16
kp_decode_rw:
        rb kp_decode_initial_end - kp_decode_initial
kp_decode_end = $
end virtual
