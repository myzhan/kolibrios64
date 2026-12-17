; Generated native x86-64 assembly.
globe_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor eax, eax
        lea rsi, [frame]
globe_LBB0_1:
        cmp rax, 54000
        je globe_LBB0_3
        mov dword[rax + rsi], 16777215
        add rax, 4
        jmp globe_LBB0_1
globe_LBB0_3:
        mov edi, 2255
        lea r8, [toolbar]
        xor r9d, r9d
        push 21
        pop r10
globe_LBB0_4:
        cmp r9, 4
        je globe_LBB0_9
        xor ecx, ecx
globe_LBB0_6:
        mov rax, rcx
        xor edx, edx
        div r10
        cmp rcx, 441
        je globe_LBB0_8
        imul rax, rax, 429
        add rax, rdi
        mov edx, dword[r8 + 4*rcx]
        add eax, ecx
        mov dword[rsi + 4*rax], edx
        inc rcx
        jmp globe_LBB0_6
globe_LBB0_8:
        inc r9
        add rdi, 30
        add r8, 1764
        jmp globe_LBB0_4
globe_LBB0_9:
        push 90
        pop rdi
        mov qword[rbp - 56], 0
        push 19
        pop rdx
        push 1
        pop rcx
        mov dword[rbp - 44], edi
        xor esi, esi
        mov dword[rbp - 60], edx
        mov r13d, ecx
        call render
        push -1
        pop r14
        push -1
        pop r12
globe_LBB0_10:
        push 15
        pop rdi
        push 3
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js globe_LBB0_37
        mov r15, rax
        mov ebx, r12d
        test r15b, 2
        je globe_LBB0_16
        call click_event
        mov ecx, eax
        movzx edx, cx
        add edx, -5
        movzx eax, dl
        mov sil, 30
        div sil
        add ecx, -327680
        movzx esi, ah
        mov ebx, r12d
        cmp ecx, 1376255
        ja globe_LBB0_16
        mov ebx, r12d
        cmp edx, 110
        ja globe_LBB0_16
        mov ebx, r12d
        cmp sil, 20
        ja globe_LBB0_16
        movzx ebx, al
globe_LBB0_16:
        test r15b, 1
        jne globe_LBB0_18
        test ebx, ebx
        js globe_LBB0_10
        jmp globe_LBB0_35
globe_LBB0_18:
        call key_event
        shr eax, 8
        cmp al, 1
        je globe_LBB0_37
        movzx eax, al
        cmp eax, 12
        mov ecx, r13d
        je globe_LBB0_31
        cmp eax, 13
        je globe_LBB0_29
        cmp eax, 72
        je globe_LBB0_34
        cmp eax, 74
        je globe_LBB0_31
        cmp eax, 80
        je globe_LBB0_33
        cmp eax, 77
        je globe_LBB0_32
        cmp eax, 78
        je globe_LBB0_29
        cmp eax, 75
        jne globe_LBB0_10
        mov rax, qword[rbp - 56]
        add eax, 3
        jmp globe_LBB0_28
globe_LBB0_29:
        push 2
        jmp globe_LBB0_30
globe_LBB0_31:
        push 3
globe_LBB0_30:
        pop rbx
        jmp globe_LBB0_36
globe_LBB0_32:
        mov rax, qword[rbp - 56]
        add eax, -3
globe_LBB0_28:
        mov qword[rbp - 56], rax
        jmp globe_LBB0_35
globe_LBB0_33:
        add dword[rbp - 44], -3
        jmp globe_LBB0_35
globe_LBB0_34:
        add dword[rbp - 44], 3
globe_LBB0_35:
        mov eax, ebx
        xor eax, 1
        cmp ebx, 2
        mov ecx, r13d
        cmovb ecx, eax
globe_LBB0_36:
        cmp ebx, 2
        sete al
        mov esi, dword[rbp - 60]
        cmp esi, 100
        setl dl
        and dl, al
        movzx r15d, dl
        add r15d, esi
        cmp ebx, 3
        sete al
        cmp r15d, 3
        setge dl
        and dl, al
        movzx eax, dl
        sub r15d, eax
        mov edi, dword[rbp - 44]
        mov rsi, qword[rbp - 56]
        mov edx, r15d
        mov r13d, ecx
        call render
        mov dword[rbp - 60], r15d
        jmp globe_LBB0_10
globe_LBB0_37:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
globe_LCPI1_0:
        dd 0x43b40000
globe_LCPI1_1:
        dd 0x41a00000
globe_LCPI1_2:
        dd 0x3f800000
globe_LCPI1_3:
        dd 0x3f7eb852
render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov ebx, edi
        mov r13d, 360
        mov eax, edi
        cdq
        idiv r13d
        cvtsi2ss xmm0, edx
        mov r12d, ecx
        mov r14d, esi
        divss xmm0, dword[globe_LCPI1_0]
        lea rdi, [sx]
        lea rsi, [cos_x]
        call sincos_turn
        mov eax, r14d
        cdq
        idiv r13d
        cvtsi2ss xmm0, edx
        divss xmm0, dword[globe_LCPI1_0]
        lea rdi, [sy]
        lea rsi, [cy]
        call sincos_turn
        cvtsi2ss xmm0, r15d
        divss xmm0, dword[globe_LCPI1_1]
        movss dword[scale], xmm0
        xor eax, eax
        lea rcx, [depth]
        lea rdx, [frame]
globe_LBB1_1:
        cmp rax, 720000
        je globe_LBB1_2
        mov dword[rax + rcx], -1073741824
        and dword[rax + rdx + 54000], 0
        add rax, 4
        jmp globe_LBB1_1
globe_LBB1_2:
        test r12d, r12d
        je globe_LBB1_4
        push 24
        pop r12
        push 18
        pop r13
        movss xmm0, dword[globe_LCPI1_2]
        push 1
        pop rdx
        mov edi, r12d
        mov esi, r13d
        call sphere
        movss xmm0, dword[globe_LCPI1_3]
        mov edi, r13d
        mov esi, r12d
        jmp globe_LBB1_5
globe_LBB1_4:
        push 64
        pop rdi
        movss xmm0, dword[globe_LCPI1_2]
        mov esi, edi
globe_LBB1_5:
        xor edx, edx
        call sphere
        push 20
        pop rcx
        mov eax, r15d
        cdq
        idiv ecx
        imul ecx, edx, 50
        lea rsi, [globe_L_str]
        push 5
        pop rdi
        mov edx, eax
        call readout
        lea rsi, [globe_L_str_1]
        push 15
        pop rdi
        push -1
        pop r15
        mov edx, r14d
        mov ecx, r15d
        call readout
        lea rsi, [globe_L_str_2]
        push 25
        pop rdi
        mov edx, ebx
        mov ecx, r15d
        call readout
        mov edi, 450
        mov esi, 430
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
        align 4
globe_LCPI2_0:
        dd 0x3f000000
globe_LCPI2_2:
        dd 0x43610000
globe_LCPI2_3:
        dd 0x43480000
globe_LCPI2_4:
        dd 0x44800000
        align 16
globe_LCPI2_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
sphere:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r13d, edx
        movss dword[rbp - 76], xmm0
        cvtsi2ss xmm0, esi
        movss dword[rbp - 52], xmm0
        cvtsi2ss xmm0, edi
        movss dword[rbp - 56], xmm0
        mov eax, edi
        mov qword[rbp - 112], rsi
        lea ecx, [rsi + 1]
        mov dword[rbp - 68], ecx
        imul rax, rax, 20
        mov qword[rbp - 120], rax
        add rax, 20
        mov qword[rbp - 128], rax
        xor r14d, r14d
        mov al, 1
        mov dword[rbp - 72], edx
globe_LBB2_1:
        cmp r14d, dword[rbp - 68]
        je globe_LBB2_15
        mov byte[rbp - 41], al
        movzx eax, al
        and eax, 1
        imul rdx, rax, 1300
        lea rcx, [rows]
        add rdx, rcx
        mov qword[rbp - 104], rdx
        mov eax, r14d
        and eax, 1
        cvtsi2ss xmm0, r14d
        imul rbx, rax, 1300
        add rbx, rcx
        mulss xmm0, dword[globe_LCPI2_0]
        divss xmm0, dword[rbp - 52]
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 92]
        call sincos_turn
        mov rax, qword[rbp - 112]
        mov dword[rbp - 48], r14d
        sub eax, r14d
        shl eax, 9
        cvtsi2ss xmm0, eax
        divss xmm0, dword[rbp - 52]
        movss dword[rbp - 80], xmm0
        xor r15d, r15d
        xor r14d, r14d
globe_LBB2_3:
        cmp qword[rbp - 128], r14
        je globe_LBB2_4
        cvtsi2ss xmm1, r15d
        xorps xmm0, xmm0
        cmp qword[rbp - 120], r14
        je globe_LBB2_7
        movaps xmm0, xmm1
        divss xmm0, dword[rbp - 56]
globe_LBB2_7:
        lea rdi, [rbp - 88]
        lea rsi, [rbp - 84]
        movss dword[rbp - 64], xmm1
        call sincos_turn
        movss xmm1, dword[rbp - 88]
        xorps xmm1, dqword[globe_LCPI2_1]
        movss xmm0, dword[rbp - 96]
        mulss xmm1, xmm0
        mulss xmm0, dword[rbp - 84]
        movss xmm3, dword[cos_x]
        movaps xmm2, xmm0
        mulss xmm2, xmm3
        movss xmm4, dword[rbp - 92]
        movss xmm5, dword[sx]
        mulss xmm3, xmm4
        mulss xmm4, xmm5
        subss xmm2, xmm4
        mulss xmm0, xmm5
        addss xmm0, xmm3
        movss xmm3, dword[scale]
        movss xmm8, dword[rbp - 76]
        mulss xmm3, xmm8
        movss xmm4, dword[cy]
        movaps xmm5, xmm1
        mulss xmm5, xmm4
        movss xmm6, dword[sy]
        movaps xmm7, xmm0
        mulss xmm7, xmm6
        addss xmm7, xmm5
        movaps xmm5, xmm3
        movss xmm9, dword[globe_LCPI2_2]
        mulss xmm5, xmm9
        mulss xmm7, xmm5
        movss xmm5, dword[globe_LCPI2_3]
        mulss xmm3, xmm5
        mulss xmm3, xmm2
        movaps xmm2, xmm5
        subss xmm2, xmm3
        mulss xmm0, xmm4
        mulss xmm1, xmm6
        subss xmm0, xmm1
        addss xmm7, xmm9
        movss dword[rbx + r14], xmm7
        movss dword[rbx + r14 + 4], xmm2
        mulss xmm0, xmm8
        movss dword[rbx + r14 + 8], xmm0
        movss xmm0, dword[rbp - 64]
        mulss xmm0, dword[globe_LCPI2_4]
        divss xmm0, dword[rbp - 56]
        movss dword[rbx + r14 + 12], xmm0
        lea r12, [rbx + r14]
        movss xmm0, dword[rbp - 80]
        movss dword[rbx + r14 + 16], xmm0
        test r13d, r13d
        je globe_LBB2_12
        cmp dword[rbp - 48], 0
        je globe_LBB2_10
        mov rax, qword[rbp - 104]
        lea rdi, [rax + r14]
        mov rsi, r12
        call line
globe_LBB2_10:
        test r14, r14
        je globe_LBB2_14
        lea rdi, [rbx + r14]
        add rdi, -20
        mov rsi, r12
        call line
        jmp globe_LBB2_14
globe_LBB2_12:
        cmp dword[rbp - 48], 0
        sete al
        test r14, r14
        sete cl
        or cl, al
        jne globe_LBB2_14
        mov rax, qword[rbp - 104]
        lea rdx, [rax + r14]
        mov qword[rbp - 64], rdx
        lea rdi, [rax + r14]
        add rdi, -20
        lea r13, [rbx + r14]
        add r13, -20
        mov rsi, r13
        call fill
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        mov r13d, dword[rbp - 72]
        mov rdx, r12
        call fill
globe_LBB2_14:
        add r14, 20
        inc r15d
        jmp globe_LBB2_3
globe_LBB2_4:
        mov r14d, dword[rbp - 48]
        inc r14d
        mov al, byte[rbp - 41]
        xor al, 1
        jmp globe_LBB2_1
globe_LBB2_15:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
readout:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r8d, edx
        xor r9d, r9d
globe_LBB3_1:
        mov al, byte[rsi + r9]
        test al, al
        je globe_LBB3_3
        mov byte[rbp + r9 - 48], al
        inc r9
        jmp globe_LBB3_1
globe_LBB3_3:
        test r8d, r8d
        jns globe_LBB3_5
        mov eax, r9d
        inc r9d
        mov byte[rbp + rax - 48], 45
        neg r8d
globe_LBB3_5:
        push 10
        pop r10
        mov eax, r8d
        xor edx, edx
        div r10d
        push 1
        pop rsi
globe_LBB3_6:
        cmp esi, eax
        ja globe_LBB3_7
        imul esi, esi, 10
        jmp globe_LBB3_6
globe_LBB3_7:
        mov r14, 4294967296
        movsxd rbx, r9d
        lea r15, [rbx + rbp]
        add r15, -48
        shl rbx, 32
        push -1
        pop r11
globe_LBB3_8:
        mov eax, r8d
        xor edx, edx
        div esi
        add al, 48
        mov byte[r15], al
        mov r8d, edx
        mov eax, esi
        xor edx, edx
        div r10d
        inc r11d
        add rbx, r14
        inc r15
        cmp esi, 9
        mov esi, eax
        ja globe_LBB3_8
        mov rax, rbx
        sar rax, 32
        mov byte[rbp + rax - 48], 46
        test ecx, ecx
        js globe_LBB3_13
        lea eax, [r9 + r11]
        add eax, 2
        cdqe
        lea rbx, [rax + rbp]
        add rbx, -48
        lea r8d, [r9 + r11]
        add r8d, 5
        push 100
        pop rsi
globe_LBB3_11:
        test esi, esi
        je globe_LBB3_14
        mov eax, ecx
        cdq
        idiv esi
        cdq
        idiv r10d
        add dl, 48
        mov byte[rbx], dl
        mov eax, esi
        cdq
        idiv r10d
        inc rbx
        mov esi, eax
        jmp globe_LBB3_11
globe_LBB3_13:
        add r14, rbx
        sar r14, 32
        mov al, 48
        mov byte[rbp + r14 - 48], al
        lea r8d, [r9 + r11]
        add r8d, 4
        mov rcx, 8589934592
        add rcx, rbx
        sar rcx, 32
        mov byte[rbp + rcx - 48], al
globe_LBB3_14:
        xor eax, eax
        test r8d, r8d
        cmovle r8d, eax
        mov ecx, edi
        imul rcx, rcx, 1800
        lea rdx, [frame]
        add rdx, rcx
        add rdx, 54020
        lea rsi, [font]
globe_LBB3_15:
        cmp rax, r8
        je globe_LBB3_26
        mov edi, eax
        and edi, 536870911
        shl rdi, 5
        add rdi, rdx
        movsx r9d, byte[rbp + rax - 48]
        mov ecx, r9d
        shr ecx, 4
        lea r10d, [rcx + 8*rcx]
        and r9d, 15
        xor r11d, r11d
globe_LBB3_17:
        cmp r11, 9
        je globe_LBB3_18
        lea ecx, [r10 + r11]
        shl ecx, 4
        or ecx, r9d
        movzx ebx, byte[rcx + rsi]
        xor ecx, ecx
globe_LBB3_20:
        cmp rcx, 8
        je globe_LBB3_21
        mov r14d, ebx
        shl r14d, cl
        test r14b, r14b
        js globe_LBB3_24
        mov dword[rdi + 4*rcx], 16776960
globe_LBB3_24:
        inc rcx
        jmp globe_LBB3_20
globe_LBB3_21:
        inc r11
        add rdi, 1800
        jmp globe_LBB3_17
globe_LBB3_18:
        inc rax
        jmp globe_LBB3_15
globe_LBB3_26:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
globe_LCPI4_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, rsi
        mov r14, rdi
        movss xmm1, dword[rsi]
        subss xmm1, dword[rdi]
        movss xmm2, dword[rsi + 4]
        subss xmm2, dword[rdi + 4]
        movaps xmm0, dqword[globe_LCPI4_0]
        movaps dqword[rbp - 80], xmm1
        andps xmm1, xmm0
        cvttss2si eax, xmm1
        movaps dqword[rbp - 64], xmm2
        andps xmm0, xmm2
        cvttss2si r15d, xmm0
        cmp eax, r15d
        cmovg r15d, eax
        inc r15d
        cvtsi2ss xmm0, r15d
        movss dword[rbp - 36], xmm0
        xor r12d, r12d
globe_LBB4_1:
        cmp r12d, r15d
        jg globe_LBB4_2
        cvtsi2ss xmm1, r12d
        divss xmm1, dword[rbp - 36]
        movaps xmm0, dqword[rbp - 80]
        mulss xmm0, xmm1
        addss xmm0, dword[r14]
        cvttss2si edi, xmm0
        movaps xmm0, dqword[rbp - 64]
        mulss xmm0, xmm1
        addss xmm0, dword[r14 + 4]
        cvttss2si esi, xmm0
        movss xmm2, dword[r14 + 8]
        movss xmm0, dword[rbx + 8]
        subss xmm0, xmm2
        mulss xmm0, xmm1
        addss xmm0, xmm2
        mov edx, 255
        call plot
        inc r12d
        jmp globe_LBB4_1
globe_LBB4_2:
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
globe_LCPI5_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        align 4
globe_LCPI5_1:
        dd 0x38d1b717
globe_LCPI5_2:
        dd 0x3f000000
globe_LCPI5_3:
        dd 0x3f800000
fill:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        movsd xmm1, qword[rsi]
        movsd xmm0, qword[rdi]
        mov qword[rbp - 56], rdx
        movsd xmm2, qword[rdx]
        movaps xmm5, xmm1
        shufps xmm5, xmm2, 1
        shufps xmm5, xmm2, 226
        subps xmm5, xmm0
        movaps xmm6, xmm1
        shufps xmm6, xmm2, 16
        shufps xmm6, xmm2, 226
        movaps xmm3, xmm0
        shufps xmm3, xmm0, 225
        subps xmm6, xmm3
        movaps xmm7, xmm6
        shufps xmm7, xmm6, 85
        mulps xmm7, xmm6
        movaps xmm3, xmm5
        shufps xmm3, xmm5, 85
        mulps xmm3, xmm5
        subps xmm7, xmm3
        movaps xmm3, dqword[globe_LCPI5_0]
        andps xmm3, xmm7
        movss xmm4, dword[globe_LCPI5_1]
        ucomiss xmm4, xmm3
        jbe globe_LBB5_1
globe_LBB5_11:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
globe_LBB5_1:
        mov r14, rsi
        mov r15, rdi
        cvttss2si eax, xmm0
        cvttss2si ecx, xmm1
        cvttss2si ebx, xmm2
        cmp ecx, ebx
        mov edx, ebx
        cmovl edx, ecx
        cmovg ebx, ecx
        cmp eax, edx
        cmovl edx, eax
        xor ecx, ecx
        test edx, edx
        cmovle edx, ecx
        mov dword[rbp - 44], edx
        cmp eax, ebx
        cmovg ebx, eax
        mov eax, 449
        cmp ebx, eax
        cmovge ebx, eax
        cvttss2si eax, dword[rsi + 4]
        shufps xmm0, xmm0, 85
        mov rdx, qword[rbp - 56]
        cvttss2si edi, dword[rdx + 4]
        cvttss2si edx, xmm0
        cmp eax, edi
        mov r12d, edi
        cmovl r12d, eax
        cmovg edi, eax
        cmp edx, r12d
        cmovl r12d, edx
        test r12d, r12d
        cmovle r12d, ecx
        cmp edx, edi
        cmovg edi, edx
        mov eax, 399
        cmp edi, eax
        cmovge edi, eax
        mov dword[rbp - 48], edi
        shufps xmm7, xmm7, 0
        movss xmm3, dword[globe_LCPI5_2]
        xorps xmm4, xmm4
        movaps dqword[rbp - 112], xmm5
        movaps dqword[rbp - 96], xmm6
        movaps dqword[rbp - 80], xmm7
globe_LBB5_2:
        cmp r12d, dword[rbp - 48]
        jg globe_LBB5_11
        cvtsi2ss xmm8, r12d
        addss xmm8, xmm3
        mov r13d, dword[rbp - 44]
        movaps dqword[rbp - 128], xmm8
globe_LBB5_4:
        cmp r13d, ebx
        jg globe_LBB5_5
        cvtsi2ss xmm0, r13d
        addss xmm0, xmm3
        unpcklps xmm0, xmm8
        movsd xmm1, qword[r15]
        subps xmm0, xmm1
        movaps xmm1, xmm6
        mulps xmm1, xmm0
        shufps xmm0, xmm0, 225
        mulps xmm0, xmm5
        subps xmm1, xmm0
        divps xmm1, xmm7
        movaps xmm0, xmm1
        shufps xmm0, xmm1, 85
        ucomiss xmm4, xmm0
        ja globe_LBB5_10
        ucomiss xmm4, xmm1
        ja globe_LBB5_10
        movss xmm2, dword[globe_LCPI5_3]
        subss xmm2, xmm1
        subss xmm2, xmm0
        ucomiss xmm4, xmm2
        ja globe_LBB5_10
        movss xmm3, dword[r15 + 12]
        mulss xmm3, xmm2
        movss xmm4, dword[r14 + 12]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        mov rdx, qword[rbp - 56]
        movss xmm3, dword[rdx + 12]
        mulss xmm3, xmm0
        addss xmm3, xmm4
        cvttss2si eax, xmm3
        and eax, 1023
        movss xmm3, dword[r15 + 16]
        mulss xmm3, xmm2
        movss xmm4, dword[r14 + 16]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        mulss xmm0, dword[rdx + 16]
        addss xmm0, xmm4
        cvttss2si ecx, xmm0
        mulss xmm2, dword[r15 + 8]
        movss xmm3, dword[rdx + 8]
        movss xmm0, dword[r14 + 8]
        unpcklps xmm0, xmm3
        mulps xmm0, xmm1
        addss xmm2, xmm0
        shufps xmm0, xmm0, 85
        addss xmm0, xmm2
        shl ecx, 10
        and ecx, 523264
        or ecx, eax
        lea rax, [earth]
        movzx eax, byte[rcx + rax]
        lea rcx, [palette]
        mov edx, dword[rcx + 4*rax]
        mov edi, r13d
        mov esi, r12d
        call plot
        movaps xmm8, dqword[rbp - 128]
        xorps xmm4, xmm4
        movss xmm3, dword[globe_LCPI5_2]
        movaps xmm7, dqword[rbp - 80]
        movaps xmm6, dqword[rbp - 96]
        movaps xmm5, dqword[rbp - 112]
globe_LBB5_10:
        inc r13d
        jmp globe_LBB5_4
globe_LBB5_5:
        inc r12d
        jmp globe_LBB5_2
plot:
        push rbp
        mov rbp, rsp
        cmp edi, 450
        setae al
        cmp esi, 400
        setae cl
        or cl, al
        jne globe_LBB6_3
        imul eax, esi, 450
        add eax, edi
        lea rcx, [depth]
        ucomiss xmm0, dword[rcx + 4*rax]
        jb globe_LBB6_3
        movss dword[rcx + 4*rax], xmm0
        lea rcx, [frame]
        mov dword[rcx + 4*rax + 54000], edx
globe_LBB6_3:
        pop rbp
        ret
globe_L_str:
        db 83,99,97,108,101,58,32,0
globe_L_str_1:
        db 82,111,116,97,116,101,32,121,58,32,0
globe_L_str_2:
        db 82,111,116,97,116,101,32,120,58,32,0
virtual at globe_bss
        align 4
sx:
        rb 4
        align 4
cos_x:
        rb 4
        align 4
sy:
        rb 4
        align 4
cy:
        rb 4
        align 4
scale:
        rb 4
        align 16
depth:
        rb 720000
        align 16
rows:
        rb 2600
assert $ <= 0x1007fc000
end virtual
