; Generated native x86-64 assembly.
convert_ex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 8136
        cmp ecx, 3
        ja wword_LBB0_21
        mov r14d, ecx
        mov r15, rdx
        mov r13, rsi
        mov rsi, rdi
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[rbp - 8172], eax
        test eax, eax
        js wword_LBB0_21
        and eax, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r12, rax
        shr eax, 4
        and eax, -32
        add eax, 1024
        cmp r15, -1
        mov rcx, r12
        cmovne rcx, r15
        mov qword[rbp - 104], r13
        and qword[rbp - 96], 0
        test r13, r13
        mov edx, 67108864
        cmovne rdx, rcx
        mov qword[rbp - 88], rdx
        mov ecx, r14d
        and ecx, 1
        mov dword[rbp - 80], ecx
        and dword[rbp - 76], 0
        mov dword[rbp - 8164], eax
        lea rax, [r12 - 512]
        cmp rax, 67108352
        ja wword_LBB0_24
        mov rax, r12
        shr rax, 9
        dec eax
        mov dword[rbp - 8168], eax
        cmp r14d, 2
        jae wword_LBB0_22
        lea rdi, [rbp - 8172]
        xor ebx, ebx
        lea r14, [rbp - 624]
        xor esi, esi
        mov rdx, r14
        mov ecx, 512
        call read_at
        test eax, eax
        je wword_LBB0_24
        cmp r15, -1
        setne cl
        mov eax, dword[rbp - 624]
        cmp eax, -535703600
        sete dl
        or dl, cl
        je wword_LBB0_22
        cmp eax, -535703600
        sete al
        shl r12, 55
        sete cl
        cmp dword[rbp - 620], -518344287
        sete dl
        cmp dword[rbp - 568], 4096
        sete sil
        mov rdi, 1688892809805827
        cmp qword[rbp - 598], rdi
        sete dil
        and dil, dl
        and sil, cl
        and sil, dil
        and sil, al
        cmp sil, 1
        jne wword_LBB0_24
        or dword[rbp - 4060], -1
        mov eax, dword[rbp - 580]
        mov dword[rbp - 8160], eax
        lea ecx, [rax - 1025]
        cmp ecx, -1024
        jb wword_LBB0_24
        mov ecx, eax
        shl ecx, 7
        mov edx, dword[rbp - 8168]
        cmp ecx, edx
        jb wword_LBB0_24
        mov ecx, dword[rbp - 560]
        cmp ecx, edx
        ja wword_LBB0_24
        lea rsi, [rbp - 548]
        mov edx, dword[rsi - 28]
        mov dword[rbp - 44], edx
        mov edx, dword[rsi - 16]
        mov esi, dword[rsi - 8]
        shl ecx, 9
        lea rdi, [rbp - 8172]
        mov dword[rdi + 5160], edx
        mov dword[rdi + 5164], ecx
        mov rcx, -4294966784
        mov qword[rdi + 5168], rcx
        xor r13d, r13d
        push 109
        pop r15
        push 127
        pop rbx
wword_LBB0_11:
        cmp r13d, eax
        jae wword_LBB0_26
        test r13d, r13d
        mov r12d, ebx
        cmove r12d, r15d
        je wword_LBB0_15
        lea rdi, [rbp - 8172]
        mov rdx, r14
        call sector
        test eax, eax
        je wword_LBB0_52
        mov esi, dword[rbp - 116]
        mov eax, dword[rbp - 8160]
        mov rcx, r14
        jmp wword_LBB0_16
wword_LBB0_15:
        lea rcx, [rbp - 548]
wword_LBB0_16:
        mov edi, r12d
        mov edx, r13d
        add r13d, r12d
        mov r8d, eax
        xor r9d, r9d
wword_LBB0_17:
        cmp rdi, r9
        je wword_LBB0_11
        cmp rdx, r8
        jae wword_LBB0_20
        mov r10d, dword[rcx + 4*r9]
        mov dword[rbp + 4*rdx - 8156], r10d
        inc rdx
        inc r9
        jmp wword_LBB0_17
wword_LBB0_20:
        mov r13d, edx
        jmp wword_LBB0_11
wword_LBB0_21:
        push -1
        pop r14
        jmp wword_LBB0_25
wword_LBB0_22:
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 104]
        lea rcx, [rbp - 624]
        mov edx, r12d
        call legacy
wword_LBB0_23:
        mov ebx, eax
wword_LBB0_24:
        movsxd rsi, dword[rbp - 8172]
        xor r14d, r14d
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp ebx, 1
        mov eax, 0
        sbb rax, rax
        mov ecx, dword[rbp - 76]
        neg ecx
        sbb r14, r14
        or r14, qword[rbp - 96]
        or r14, rax
wword_LBB0_25:
        mov rax, r14
        add rsp, 8136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wword_LBB0_26:
        and qword[rbp - 72], 0
        and qword[rbp - 56], 0
        lea rdi, [rbp - 8172]
        mov eax, dword[rdi + 4]
        shl eax, 9
        lea rsi, [rbp - 1416]
        mov ecx, dword[rbp - 44]
        mov dword[rsi], ecx
        mov dword[rsi + 4], eax
        mov r14, -4294966784
        mov qword[rsi + 8], r14
        xor ebx, ebx
        lea rcx, [rbp - 624]
        xor edx, edx
        mov r8d, 128
        call span
        test eax, eax
        je wword_LBB0_24
        cmp byte[rbp - 558], 5
        jne wword_LBB0_24
        mov eax, dword[rbp - 504]
        cmp eax, dword[rbp - 1412]
        ja wword_LBB0_24
        lea rdx, [rbp - 624]
        mov ecx, dword[rdx + 116]
        lea rsi, [rbp - 2480]
        mov dword[rsi - 1064], ecx
        mov dword[rsi - 1060], eax
        mov qword[rsi - 1056], r14
        and dword[rsi + 4], 0
        mov eax, dword[rdx + 76]
        lea rcx, [rbp - 876]
        mov dword[rcx - 4], eax
        xor r15d, r15d
        push 1
        pop r12
wword_LBB0_30:
        mov eax, r12d
        lea r13, [rcx + 4*rax]
wword_LBB0_31:
        sub r12d, 1
        jb wword_LBB0_47
        mov r14d, r12d
        mov edx, dword[rbp + 4*r14 - 880]
        add r13, -4
        cmp edx, -1
        je wword_LBB0_31
        test edx, edx
        je wword_LBB0_52
        mov eax, dword[rbp - 1412]
        shr eax, 7
        cmp edx, eax
        jae wword_LBB0_52
        inc r15d
        cmp r15d, eax
        ja wword_LBB0_52
        mov rbx, rcx
        shl edx, 7
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 1416]
        lea rcx, [rbp - 624]
        mov r8d, 128
        call span
        cmp r12d, 62
        ja wword_LBB0_52
        test eax, eax
        je wword_LBB0_52
        mov eax, dword[rbp - 556]
        mov ecx, dword[rbp - 552]
        mov dword[rbp + 4*r14 - 880], eax
        add r12d, 2
        mov dword[r13], ecx
        cmp byte[rbp - 558], 2
        mov rcx, rbx
        jne wword_LBB0_30
        mov r13d, dword[rbp - 504]
        cmp r13d, dword[rbp - 1412]
        ja wword_LBB0_52
        mov r14d, dword[rbp - 508]
        lea rdi, [rbp - 624]
        lea rsi, [wword_L_str]
        call named
        test eax, eax
        je wword_LBB0_43
        cmp dword[rbp - 2476], 0
        jne wword_LBB0_52
        cmp r13d, 4096
        mov eax, 512
        push 64
        pop rcx
        cmovb eax, ecx
        mov dword[rbp - 2480], r14d
        mov dword[rbp - 2476], r13d
        mov dword[rbp - 2472], eax
        or dword[rbp - 2468], -1
wword_LBB0_43:
        lea rdi, [rbp - 624]
        lea rsi, [wword_L_str_1]
        call named
        test eax, eax
        jne wword_LBB0_45
        lea rdi, [rbp - 624]
        lea rsi, [wword_L_str_2]
        call named
        mov rcx, rbx
        test eax, eax
        je wword_LBB0_30
wword_LBB0_45:
        movzx eax, byte[rbp - 624]
        cmp dword[rbp + 4*rax - 248], 0
        jne wword_LBB0_52
        shl eax, 2
        mov dword[rbp + rax - 264], r14d
        mov dword[rbp + rax - 248], r13d
        mov rcx, rbx
        jmp wword_LBB0_30
wword_LBB0_47:
        cmp dword[rbp - 2476], 0
        je wword_LBB0_52
        lea rdi, [rbp - 8172]
        lea rcx, [rbp - 624]
        lea rsi, [rbp - 2480]
        xor edx, edx
        mov r8d, 512
        call span
        test eax, eax
        je wword_LBB0_52
        cmp word[rbp - 624], -23060
        jne wword_LBB0_52
        cmp word[rbp - 622], 193
        jb wword_LBB0_52
        movzx ecx, word[rbp - 614]
        test cx, -32512
        je wword_LBB0_53
wword_LBB0_52:
        xor ebx, ebx
        jmp wword_LBB0_24
wword_LBB0_53:
        shr ecx, 7
        and ecx, 4
        mov eax, dword[rbp + rcx - 56]
        cmp eax, 4096
        mov edx, 512
        push 64
        pop rsi
        cmovb edx, esi
        mov ecx, dword[rbp + rcx - 72]
        mov dword[rbp - 1948], ecx
        mov dword[rbp - 1944], eax
        mov dword[rbp - 1940], edx
        or dword[rbp - 1936], -1
        mov esi, dword[rbp - 548]
        movzx ecx, word[rbp - 618]
        and ecx, 1023
        mov dword[rbp - 44], 0
        cmp cx, 25
        sete dl
        mov ecx, dword[rbp - 2476]
        xor ebx, ebx
        mov dword[rbp - 48], esi
        cmp esi, ecx
        ja wword_LBB0_24
        mov r12d, dword[rbp - 202]
        mov esi, dword[rbp - 44]
        mov sil, dl
        mov dword[rbp - 44], esi
        test r12d, r12d
        je wword_LBB0_61
        mov r13d, dword[rbp - 206]
        sub eax, r13d
        setb cl
        cmp r12d, eax
        seta al
        or al, cl
        jne wword_LBB0_24
        lea r14, [rbp - 880]
        push 5
        pop r15
wword_LBB0_57:
        xor ebx, ebx
        cmp r12d, 5
        jb wword_LBB0_24
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 1948]
        mov edx, r13d
        mov rcx, r14
        mov r8d, r15d
        call span
        test eax, eax
        je wword_LBB0_24
        movzx eax, byte[rbp - 880]
        cmp eax, 1
        jne wword_LBB0_64
        movzx eax, word[rbp - 879]
        lea ecx, [rax + 3]
        add r13d, eax
        add r13d, 3
        sub r12d, ecx
        jae wword_LBB0_57
        jmp wword_LBB0_24
wword_LBB0_61:
        mov edx, dword[rbp - 600]
        mov esi, dword[rbp - 596]
        mov eax, esi
        sub eax, edx
        setb dil
        cmp esi, ecx
        seta cl
        or cl, dil
        jne wword_LBB0_24
        mov esi, dword[rbp - 48]
        cmp eax, esi
        setne cl
        shl esi, cl
        cmp eax, esi
        jne wword_LBB0_24
        xor r8d, r8d
        mov ecx, dword[rbp - 48]
        cmp eax, ecx
        setne r8b
        inc r8d
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 104]
        mov r9d, dword[rbp - 44]
        call piece
        jmp wword_LBB0_23
wword_LBB0_64:
        cmp eax, 2
        jne wword_LBB0_24
        cmp r12d, 9
        jb wword_LBB0_24
        lea eax, [r12 - 5]
        cmp dword[rbp - 879], eax
        jne wword_LBB0_24
        add r12d, -9
        push 12
        pop rcx
        mov eax, r12d
        xor edx, edx
        div ecx
        mov qword[rbp - 64], rax
        xor ebx, ebx
        test edx, edx
        jne wword_LBB0_24
        lea rcx, [rbp - 8172]
        mov eax, dword[rcx + 6232]
        mov rcx, qword[rcx + 6224]
        lea rdx, [rbp - 1416]
        mov qword[rdx], rcx
        mov dword[rdx + 8], eax
        or dword[rdx + 12], -1
        mov ebx, r13d
        add ebx, 5
        mov rax, qword[rbp - 64]
        lea r13d, [r13 + 4*rax + 9]
        xor r12d, r12d
        xor r14d, r14d
wword_LBB0_69:
        mov r15d, r12d
        cmp r12d, dword[rbp - 48]
        jae wword_LBB0_77
        cmp r14d, dword[rbp - 64]
        jae wword_LBB0_77
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 1416]
        mov edx, ebx
        lea rcx, [rbp - 880]
        push 8
        pop r8
        call span
        test eax, eax
        je wword_LBB0_77
        cmp dword[rbp - 880], r15d
        jne wword_LBB0_77
        mov r12d, dword[rbp - 876]
        cmp r12d, r15d
        jb wword_LBB0_77
        mov eax, dword[rbp - 48]
        cmp r12d, eax
        cmovae r12d, eax
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 1948]
        mov edx, r13d
        lea rcx, [rbp - 880]
        push 8
        pop r8
        call span
        test eax, eax
        je wword_LBB0_77
        mov eax, dword[rbp - 878]
        test eax, eax
        js wword_LBB0_77
        cmp eax, 1073741824
        mov r8d, 0
        adc r8d, 1
        mov edx, eax
        shr edx, 1
        and edx, 536870911
        cmp eax, 1073741824
        cmovb edx, eax
        mov ecx, r12d
        sub ecx, r15d
        lea rdi, [rbp - 8172]
        lea rsi, [rbp - 104]
        mov r9d, dword[rbp - 44]
        call piece
        inc r14d
        add r13d, 8
        add ebx, 4
        test eax, eax
        jne wword_LBB0_69
wword_LBB0_77:
        xor ebx, ebx
        cmp r15d, dword[rbp - 48]
        sete bl
        jmp wword_LBB0_24
legacy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r12d, r12d
        cmp edx, 1538
        jb wword_LBB1_11
        mov r14, rcx
        mov r13d, edx
        mov r15, rsi
        mov esi, 1536
        mov eax, 512
        mov dword[rbp - 44], edx
        mov qword[rbp - 56], rdi
wword_LBB1_2:
        mov ebx, r13d
        sub ebx, esi
        jbe wword_LBB1_10
        cmp ebx, eax
        cmovae ebx, eax
        mov dword[rbp - 48], esi
        mov rdx, r14
        mov ecx, ebx
        call read_at
        xor r12d, r12d
        test eax, eax
        je wword_LBB1_11
        xor r13d, r13d
wword_LBB1_5:
        lea eax, [r13 + 1]
        cmp eax, ebx
        jae wword_LBB1_9
        movzx esi, word[r14 + r13]
        test esi, esi
        je wword_LBB1_7
        mov rdi, r15
        call translate
        add r13, 2
        test eax, eax
        jne wword_LBB1_5
        jmp wword_LBB1_11
wword_LBB1_9:
        mov esi, dword[rbp - 48]
        add esi, ebx
        mov r13d, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
        mov eax, 512
        jmp wword_LBB1_2
wword_LBB1_7:
        push 1
        pop r12
wword_LBB1_11:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wword_LBB1_10:
        not r13d
        and r13d, 1
        mov r12d, r13d
        jmp wword_LBB1_11
read_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[rdi + 8], 0
        je wword_LBB2_1
        mov ebx, ecx
        mov r14, rdx
        mov r15, rdi
        movsxd rax, dword[rdi]
        mov r13d, esi
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, rax
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r13
        jne wword_LBB2_7
        dec dword[r15 + 8]
        push 5
        pop r13
wword_LBB2_4:
        test ebx, ebx
        je wword_LBB2_5
        movsxd rsi, dword[r15]
        mov ecx, ebx
        xor r12d, r12d
        mov rdi, r13
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg wword_LBB2_4
        jmp wword_LBB2_7
wword_LBB2_1:
        xor r12d, r12d
        jmp wword_LBB2_7
wword_LBB2_5:
        push 1
        pop rax
        mov r12d, eax
wword_LBB2_7:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
convert:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        push -1
        pop rdx
        pop rbp
        jmp convert_ex
translate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov eax, dword[rdi + 28]
        test eax, eax
        je wword_LBB4_3
        lea ecx, [r14 - 57344]
        cmp ecx, -1024
        jb wword_LBB4_2
        shl eax, 10
        add r14d, eax
        add r14d, -56613888
        and dword[rbx + 28], 0
        jmp wword_LBB4_7
wword_LBB4_3:
        mov eax, r14d
        and eax, -1024
        cmp eax, 56320
        je wword_LBB4_2
        cmp eax, 55296
        jne wword_LBB4_7
        mov dword[rbx + 28], r14d
        jmp wword_LBB4_16
wword_LBB4_7:
        cmp r14d, 13
        jne wword_LBB4_15
        push 13
        pop rsi
        mov rdi, rbx
        call put
        xor r15d, r15d
        test eax, eax
        je wword_LBB4_14
        push 10
        pop rsi
        mov rdi, rbx
        call put
        test eax, eax
        je wword_LBB4_14
        xor ecx, ecx
        push 32
        pop r14
wword_LBB4_11:
        mov r12d, ecx
        cmp ecx, 4
        je wword_LBB4_13
        mov rdi, rbx
        mov esi, r14d
        call put
        lea ecx, [r12 + 1]
        test eax, eax
        jne wword_LBB4_11
wword_LBB4_13:
        xor r15d, r15d
        cmp r12d, 4
        setae r15b
        jmp wword_LBB4_14
wword_LBB4_15:
        cmp r14d, 32
        jae wword_LBB4_17
wword_LBB4_16:
        push 1
        pop r15
        jmp wword_LBB4_14
wword_LBB4_17:
        cmp r14d, 127
        ja wword_LBB4_19
        mov rdi, rbx
        mov esi, r14d
        jmp wword_LBB4_24
wword_LBB4_19:
        cmp dword[rbx + 24], 0
        je wword_LBB4_20
        mov eax, r14d
        cmp r14d, 2047
        ja wword_LBB4_36
        shr eax, 6
        or al, -64
        jmp wword_LBB4_34
wword_LBB4_20:
        lea eax, [r14 - 1040]
        cmp eax, 47
        ja wword_LBB4_25
        add r14b, 112
        jmp wword_LBB4_22
wword_LBB4_36:
        cmp r14d, 65535
        ja wword_LBB4_38
        shr eax, 12
        or al, -32
        movzx esi, al
        mov rdi, rbx
        call put
        test eax, eax
        jne wword_LBB4_40
        jmp wword_LBB4_2
wword_LBB4_25:
        mov eax, r14d
        and eax, -16
        cmp eax, 1088
        jne wword_LBB4_26
        or r14b, -96
        jmp wword_LBB4_22
wword_LBB4_38:
        shr eax, 18
        or al, -16
        movzx esi, al
        mov rdi, rbx
        call put
        xor r15d, r15d
        test eax, eax
        je wword_LBB4_14
        mov eax, r14d
        shr eax, 12
        and al, 63
        or al, -128
        movzx esi, al
        mov rdi, rbx
        call put
        test eax, eax
        je wword_LBB4_14
wword_LBB4_40:
        mov eax, r14d
        shr eax, 6
        and al, 63
        or al, -128
wword_LBB4_34:
        movzx esi, al
        mov rdi, rbx
        call put
        test eax, eax
        je wword_LBB4_2
        and r14b, 63
        or r14b, -128
wword_LBB4_22:
        movzx esi, r14b
wword_LBB4_23:
        mov rdi, rbx
wword_LBB4_24:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp put
wword_LBB4_2:
        xor r15d, r15d
wword_LBB4_14:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
wword_LBB4_26:
        mov eax, 128
        lea rcx, [cp866]
        mov edx, 128
wword_LBB4_27:
        sub rdx, 1
        jb wword_LBB4_31
        movzx esi, word[rcx]
        cmp r14d, esi
        je wword_LBB4_30
        add rcx, 2
        mov rax, rdx
        jmp wword_LBB4_27
wword_LBB4_31:
        push 63
        pop rsi
        jmp wword_LBB4_23
wword_LBB4_30:
        neg eax
        movzx esi, al
        jmp wword_LBB4_23
put:
        mov rcx, qword[rdi + 8]
        xor eax, eax
        cmp rcx, qword[rdi + 16]
        jae wword_LBB5_4
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        test rax, rax
        je wword_LBB5_3
        mov byte[rax + rcx], sil
        mov rcx, qword[rdi + 8]
wword_LBB5_3:
        inc rcx
        mov qword[rdi + 8], rcx
        push 1
        pop rax
        pop rbp
wword_LBB5_4:
        ret
sector:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 4]
        jae wword_LBB6_1
        shl esi, 9
        add esi, 512
        mov ecx, 512
        pop rbp
        jmp read_at
wword_LBB6_1:
        xor eax, eax
        pop rbp
        ret
span:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rcx
        mov eax, dword[rsi + 4]
        sub eax, edx
        setb cl
        cmp r8d, eax
        seta al
        or al, cl
        je wword_LBB7_3
wword_LBB7_1:
        xor ebx, ebx
        jmp wword_LBB7_2
wword_LBB7_3:
        mov r9d, edx
        mov r12, rsi
        lea rax, [rdi + 5160]
        mov qword[rbp - 88], rax
        lea rax, [rdi + 4116]
        mov qword[rbp - 72], rax
        lea rax, [rdi + 4628]
        mov qword[rbp - 96], rax
        lea r13, [rsi + 20]
        mov qword[rbp - 48], rdi
wword_LBB7_4:
        test r8d, r8d
        je wword_LBB7_5
        mov eax, r9d
        xor edx, edx
        div dword[r12 + 8]
        mov esi, eax
        mov r15d, edx
        mov eax, dword[r12 + 12]
        cmp esi, eax
        je wword_LBB7_28
        mov dword[rbp - 60], r8d
        mov dword[rbp - 56], r9d
        jae wword_LBB7_10
        mov eax, dword[r12]
        mov dword[r12 + 16], eax
        xor eax, eax
wword_LBB7_9:
        mov dword[r12 + 12], eax
wword_LBB7_10:
        cmp eax, esi
        jae wword_LBB7_24
        mov eax, dword[rdi + 8]
        xor ebx, ebx
        test eax, eax
        je wword_LBB7_2
        dec eax
        mov dword[rdi + 8], eax
        cmp dword[r12 + 8], 512
        jne wword_LBB7_20
        mov edx, dword[r12 + 16]
        push -1
        pop rcx
        cmp edx, dword[rdi + 4]
        jae wword_LBB7_19
        mov ebx, edx
        shr ebx, 7
        cmp ebx, dword[rdi + 12]
        jae wword_LBB7_19
        cmp dword[rdi + 4112], ebx
        je wword_LBB7_18
        mov dword[rbp - 52], esi
        mov esi, dword[rdi + 4*rbx + 16]
        mov rdi, qword[rbp - 48]
        mov qword[rbp - 80], rdx
        mov rdx, qword[rbp - 72]
        call sector
        mov rdx, qword[rbp - 80]
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 48]
        mov r9d, dword[rbp - 56]
        push -1
        pop rcx
        test eax, eax
        je wword_LBB7_19
        mov dword[rdi + 4112], ebx
wword_LBB7_18:
        and edx, 127
        mov rax, qword[rbp - 72]
        mov ecx, dword[rax + 4*rdx]
wword_LBB7_19:
        mov dword[r12 + 16], ecx
        jmp wword_LBB7_23
wword_LBB7_24:
        mov edx, dword[r12 + 16]
        cmp dword[r12 + 8], 512
        jne wword_LBB7_26
        mov rdi, qword[rbp - 48]
        mov esi, edx
        mov rdx, r13
        mov ebx, r9d
        call sector
        mov rdi, qword[rbp - 48]
        mov r9d, ebx
        mov r8d, dword[rbp - 60]
        test eax, eax
        je wword_LBB7_1
        jmp wword_LBB7_28
wword_LBB7_26:
        mov eax, dword[rdi + 4632]
        shr eax, 6
        xor ebx, ebx
        cmp edx, eax
        jae wword_LBB7_2
        shl edx, 6
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 96]
        mov rcx, r13
        push 64
        pop r8
        call span
        mov rdi, qword[rbp - 48]
        mov r9d, dword[rbp - 56]
        mov r8d, dword[rbp - 60]
        test eax, eax
        je wword_LBB7_2
wword_LBB7_28:
        mov eax, dword[r12 + 8]
        sub eax, r15d
        cmp eax, r8d
        cmovae eax, r8d
        xor ecx, ecx
wword_LBB7_29:
        cmp rcx, rax
        jae wword_LBB7_31
        lea edx, [r15 + rcx]
        mov dl, byte[r13 + rdx]
        mov byte[r14 + rcx], dl
        inc rcx
        jmp wword_LBB7_29
wword_LBB7_31:
        add r9d, eax
        add r14, rax
        sub r8d, eax
        jmp wword_LBB7_4
wword_LBB7_20:
        mov edx, dword[r12 + 16]
        mov eax, dword[rdi + 4632]
        shr eax, 6
        cmp edx, eax
        jae wword_LBB7_2
        shl edx, 2
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 52], esi
        mov rsi, qword[rbp - 88]
        lea rcx, [rbp - 64]
        push 4
        pop r8
        call span
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 48]
        mov r9d, dword[rbp - 56]
        test eax, eax
        je wword_LBB7_2
        mov eax, dword[rbp - 64]
        mov dword[r12 + 16], eax
wword_LBB7_23:
        mov eax, dword[r12 + 12]
        inc eax
        jmp wword_LBB7_9
wword_LBB7_5:
        push 1
        pop rbx
wword_LBB7_2:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
named:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
wword_LBB8_1:
        mov edx, ecx
        movzx r8d, byte[rsi + rdx]
        mov edx, eax
        test r8w, r8w
        je wword_LBB8_5
        cmp word[rdi + rdx], r8w
        jne wword_LBB8_3
        inc ecx
        add eax, 2
        jmp wword_LBB8_1
wword_LBB8_5:
        movzx ecx, word[rdi + 64]
        sub eax, ecx
        cmp eax, -2
        jne wword_LBB8_3
        xor eax, eax
        cmp word[rdi + rdx], 0
        sete al
        jmp wword_LBB8_7
wword_LBB8_3:
        xor eax, eax
wword_LBB8_7:
        pop rbp
        ret
piece:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov dword[rbp - 56], r9d
        mov r12d, ecx
        mov eax, dword[rdi + 5696]
        xor ecx, ecx
        sub eax, edx
        jb wword_LBB9_6
        mov r15d, r8d
        mov r13d, edx
        xor ecx, ecx
        xor edx, edx
        div r8d
        cmp r12d, eax
        ja wword_LBB9_6
        mov r14, rsi
        lea rsi, [rdi + 5692]
        push 1
        pop rcx
        mov qword[rbp - 72], rdi
        mov qword[rbp - 64], rsi
wword_LBB9_3:
        test r12d, r12d
        je wword_LBB9_6
        mov eax, 512
        xor edx, edx
        div r15d
        mov ebx, eax
        cmp r12d, eax
        cmovb ebx, r12d
        mov r8d, ebx
        imul r8d, r15d
        mov edx, r13d
        lea rcx, [rbp - 592]
        mov dword[rbp - 52], r8d
        call span
        test eax, eax
        je wword_LBB9_5
        mov dword[rbp - 44], r13d
        mov dword[rbp - 48], r12d
        mov r12d, ebx
        xor r13d, r13d
wword_LBB9_8:
        cmp r12, r13
        je wword_LBB9_14
        cmp r15d, 2
        jne wword_LBB9_11
        movzx esi, word[rbp + 2*r13 - 592]
        jmp wword_LBB9_13
wword_LBB9_11:
        cmp r15d, 1
        sete al
        mov cl, byte[rbp + r13 - 592]
        movzx esi, cl
        test sil, sil
        sets cl
        and cl, al
        cmp cl, 1
        jne wword_LBB9_13
        add esi, -128
        cmp dword[rbp - 56], 0
        lea rax, [cp1251]
        lea rcx, [cp1252]
        cmove rax, rcx
        movzx esi, word[rax + 2*rsi]
wword_LBB9_13:
        mov rdi, r14
        call translate
        inc r13
        test eax, eax
        je wword_LBB9_5
        jmp wword_LBB9_8
wword_LBB9_14:
        mov r12d, dword[rbp - 48]
        sub r12d, ebx
        mov r13d, dword[rbp - 44]
        add r13d, dword[rbp - 52]
        push 1
        pop rcx
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 64]
        jmp wword_LBB9_3
wword_LBB9_5:
        xor ecx, ecx
wword_LBB9_6:
        mov eax, ecx
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
cp866:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
wword_L_str:
        db 87,111,114,100,68,111,99,117,109,101,110,116,0
wword_L_str_1:
        db 48,84,97,98,108,101,0
wword_L_str_2:
        db 49,84,97,98,108,101,0
        align 16
cp1251:
        dw 1026
        dw 1027
        dw 8218
        dw 1107
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 8364
        dw 8240
        dw 1033
        dw 8249
        dw 1034
        dw 1036
        dw 1035
        dw 1039
        dw 1106
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 65533
        dw 8482
        dw 1113
        dw 8250
        dw 1114
        dw 1116
        dw 1115
        dw 1119
        dw 160
        dw 1038
        dw 1118
        dw 1032
        dw 164
        dw 1168
        dw 166
        dw 167
        dw 1025
        dw 169
        dw 1028
        dw 171
        dw 172
        dw 173
        dw 174
        dw 1031
        dw 176
        dw 177
        dw 1030
        dw 1110
        dw 1169
        dw 181
        dw 182
        dw 183
        dw 1105
        dw 8470
        dw 1108
        dw 187
        dw 1112
        dw 1029
        dw 1109
        dw 1111
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        align 16
cp1252:
        dw 8364
        dw 65533
        dw 8218
        dw 402
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 710
        dw 8240
        dw 352
        dw 8249
        dw 338
        dw 65533
        dw 381
        dw 65533
        dw 65533
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 732
        dw 8482
        dw 353
        dw 8250
        dw 339
        dw 65533
        dw 382
        dw 376
        dw 160
        dw 161
        dw 162
        dw 163
        dw 164
        dw 165
        dw 166
        dw 167
        dw 168
        dw 169
        dw 170
        dw 171
        dw 172
        dw 173
        dw 174
        dw 175
        dw 176
        dw 177
        dw 178
        dw 179
        dw 180
        dw 181
        dw 182
        dw 183
        dw 184
        dw 185
        dw 186
        dw 187
        dw 188
        dw 189
        dw 190
        dw 191
        dw 192
        dw 193
        dw 194
        dw 195
        dw 196
        dw 197
        dw 198
        dw 199
        dw 200
        dw 201
        dw 202
        dw 203
        dw 204
        dw 205
        dw 206
        dw 207
        dw 208
        dw 209
        dw 210
        dw 211
        dw 212
        dw 213
        dw 214
        dw 215
        dw 216
        dw 217
        dw 218
        dw 219
        dw 220
        dw 221
        dw 222
        dw 223
        dw 224
        dw 225
        dw 226
        dw 227
        dw 228
        dw 229
        dw 230
        dw 231
        dw 232
        dw 233
        dw 234
        dw 235
        dw 236
        dw 237
        dw 238
        dw 239
        dw 240
        dw 241
        dw 242
        dw 243
        dw 244
        dw 245
        dw 246
        dw 247
        dw 248
        dw 249
        dw 250
        dw 251
        dw 252
        dw 253
        dw 254
        dw 255
