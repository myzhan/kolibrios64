; Generated native x86-64 assembly.
vect_buf_clear:
        lea ecx, [rdi - 1]
        push -1
        pop rax
        cmp ecx, 7
        ja vect_LBB0_5
        mov ecx, edi
        imul rsi, rcx, 24
        lea rcx, [buffers]
        mov rdx, qword[rsi + rcx]
        test rdx, rdx
        je vect_LBB0_5
        push rbp
        mov rbp, rsp
        push rbx
        add rcx, rsi
        mov eax, dword[rcx + 16]
        imul eax, dword[rcx + 12]
vect_LBB0_3:
        sub eax, 1
        jb vect_LBB0_4
        mov ebx, dword[rcx + 8]
        mov byte[rdx], bl
        mov byte[rdx + 1], bh
        shr ebx, 16
        mov byte[rdx + 2], bl
        add rdx, 3
        jmp vect_LBB0_3
vect_LBB0_4:
        xor eax, eax
        pop rbx
        pop rbp
vect_LBB0_5:
        ret
vect_buf_create:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        movzx r15d, dil
        lea eax, [r15 - 9]
        cmp eax, -8
        jae vect_LBB1_1
vect_LBB1_5:
        push -1
        pop rax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vect_LBB1_1:
        mov r12d, ecx
        mov r14d, edx
        movzx r13d, r14w
        cmp edi, 256
        jae vect_LBB1_2
        cmp r14d, 65536
        setb al
        test r13d, r13d
        sete cl
        or cl, al
        jne vect_LBB1_5
        jmp vect_LBB1_4
vect_LBB1_2:
        and edi, -256
        cmp edi, 6144
        setne al
        cmp r14d, 65536
        setb cl
        or cl, al
        test r13d, r13d
        sete al
        or al, cl
        jne vect_LBB1_5
vect_LBB1_4:
        shr r14d, 16
        mov eax, r15d
        imul rdx, rax, 24
        lea rbx, [buffers]
        lea eax, [r14 + 2*r14]
        mov ecx, r13d
        imul rcx, rax
        mov qword[rbp - 56], rdx
        mov rdx, qword[rdx + rbx]
        xor eax, eax
        test rdx, rdx
        setne al
        mov dword[rbp - 44], esi
        lea rsi, [rax + rax + 48]
        cmove rdx, rcx
        push 10
        pop rdi
        xor r8d, r8d
        call native_call
        mov edx, dword[rbp - 44]
        test rax, rax
        jle vect_LBB1_5
        add rbx, qword[rbp - 56]
        mov qword[rbx], rax
        mov dword[rbx + 8], edx
        mov dword[rbx + 12], r14d
        mov dword[rbx + 16], r13d
        mov dword[rbx + 20], r12d
        mov dword[active], r15d
        mov edi, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp vect_buf_clear
vect_buf_set_active:
        push rbp
        mov rbp, rsp
        test edi, edi
        je vect_LBB2_3
        push -1
        pop rax
        cmp edi, 8
        ja vect_LBB2_4
        mov ecx, edi
        imul rcx, rcx, 24
        lea rdx, [buffers]
        cmp qword[rcx + rdx], 0
        je vect_LBB2_4
vect_LBB2_3:
        mov dword[active], edi
        xor eax, eax
vect_LBB2_4:
        pop rbp
        ret
vect_buf_draw:
        lea ecx, [rdi - 1]
        push -1
        pop rax
        cmp ecx, 7
        ja vect_LBB3_3
        mov ecx, edi
        imul rdx, rcx, 24
        lea rcx, [buffers]
        mov rdi, qword[rdx + rcx]
        test rdi, rdi
        je vect_LBB3_3
        push rbp
        mov rbp, rsp
        add rcx, rdx
        mov esi, dword[rcx + 12]
        mov edx, dword[rcx + 20]
        shl esi, 16
        or esi, dword[rcx + 16]
        call show_buffer
        pop rbp
vect_LBB3_3:
        ret
vect_buf_delete:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edi
        lea eax, [r14 - 1]
        push -1
        pop rbx
        cmp eax, 7
        ja vect_LBB4_6
        mov eax, r14d
        imul r12, rax, 24
        lea r15, [buffers]
        mov rdx, qword[r12 + r15]
        test rdx, rdx
        je vect_LBB4_6
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vect_LBB4_6
        add r15, r12
        and qword[r15], 0
        cmp dword[active], r14d
        jne vect_LBB4_5
        and dword[active], 0
vect_LBB4_5:
        xor ebx, ebx
vect_LBB4_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vect_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        movsx eax, di
        sar edi, 16
        movsx ecx, si
        sar esi, 16
        mov r8d, ecx
        sub r8d, eax
        mov r9d, eax
        sub r9d, ecx
        cmovl r9d, r8d
        mov dword[rbp - 56], edx
        mov edx, esi
        sub edx, edi
        mov r8d, edi
        sub r8d, esi
        cmovl r8d, edx
        mov dword[rbp - 60], r9d
        mov dword[rbp - 52], r8d
        cmp r9d, r8d
        jbe vect_LBB5_1
        mov r12d, eax
        mov edx, ecx
        jmp vect_LBB5_3
vect_LBB5_1:
        mov r12d, edi
        mov edx, esi
        mov edi, eax
        mov esi, ecx
vect_LBB5_3:
        cmp r12d, edx
        jle vect_LBB5_4
        mov ebx, edx
        mov r13d, esi
        jmp vect_LBB5_6
vect_LBB5_4:
        mov ebx, r12d
        mov r12d, edx
        mov r13d, edi
        mov edi, esi
vect_LBB5_6:
        mov eax, r12d
        sub eax, ebx
        mov ecx, edi
        sub ecx, r13d
        mov edx, r13d
        sub edx, edi
        cmovl edx, ecx
        mov dword[rbp - 44], edx
        push 2
        pop rcx
        mov dword[rbp - 48], eax
        cdq
        idiv ecx
        mov r15d, eax
        xor eax, eax
        cmp edi, r13d
        setg al
        lea r14d, [2*rax - 1]
vect_LBB5_7:
        cmp ebx, r12d
        jg vect_LBB5_8
        mov eax, dword[rbp - 52]
        cmp dword[rbp - 60], eax
        mov edi, ebx
        cmova edi, r13d
        mov esi, r13d
        cmova esi, ebx
        mov edx, dword[rbp - 56]
        call pixel
        sub r15d, dword[rbp - 44]
        mov eax, r15d
        sar eax, 31
        mov ecx, eax
        and ecx, r14d
        add r13d, ecx
        and eax, dword[rbp - 48]
        add r15d, eax
        inc ebx
        jmp vect_LBB5_7
vect_LBB5_8:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pixel:
        push rbp
        mov rbp, rsp
        mov eax, esi
        or eax, edi
        js vect_LBB6_5
        mov eax, dword[active]
        test rax, rax
        je vect_LBB6_6
        imul r8, rax, 24
        lea rcx, [buffers]
        mov eax, dword[r8 + rcx + 12]
        cmp edi, eax
        jae vect_LBB6_5
        add rcx, r8
        cmp esi, dword[rcx + 16]
        jae vect_LBB6_5
        mov rcx, qword[rcx]
        imul eax, esi
        add eax, edi
        lea rax, [rax + 2*rax]
        mov byte[rcx + rax], dl
        mov byte[rcx + rax + 1], dh
        shr edx, 16
        mov byte[rcx + rax + 2], dl
vect_LBB6_5:
        pop rbp
        ret
vect_LBB6_6:
        mov eax, edi
        mov ecx, esi
        mov r8d, edx
        push 13
        pop rdi
        mov esi, 156
        mov rdx, rax
        pop rbp
        jmp native_call
        align 4
vect_LCPI7_0:
        dd 0x3f800000
        align 8
vect_LCPI7_1:
        dq 0x3ff0000000000000
vect_c_bezier:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 128
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        call vect_line_len4i
        movss dword[rbp - 48], xmm0
        mov edi, r15d
        mov esi, r14d
        call vect_line_len4i
        addss xmm0, dword[rbp - 48]
        xorps xmm1, xmm1
        cmpltss xmm1, xmm0
        addss xmm0, xmm0
        movss xmm2, dword[vect_LCPI7_0]
        movaps xmm3, xmm2
        divss xmm3, xmm0
        andps xmm3, xmm1
        andnps xmm1, xmm2
        orps xmm1, xmm3
        movd xmm0, r12d
        sar r12d, 16
        cvtsi2sd xmm2, r12d
        movsd qword[rbp - 88], xmm2
        mov eax, r15d
        sar eax, 16
        cvtsi2sd xmm2, eax
        movsd qword[rbp - 80], xmm2
        movd xmm2, r14d
        sar r14d, 16
        cvtsi2sd xmm3, r14d
        movsd qword[rbp - 72], xmm3
        punpckldq xmm2, xmm0
        movsx eax, r15w
        cvtsi2sd xmm0, eax
        movsd qword[rbp - 64], xmm0
        pslld xmm2, 16
        psrad xmm2, 16
        movdqa dqword[rbp - 112], xmm2
        cvtdq2pd xmm0, xmm2
        movaps dqword[rbp - 128], xmm0
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 56], xmm0
        xorps xmm1, xmm1
        movsd xmm0, qword[vect_LCPI7_1]
vect_LBB7_1:
        ucomisd xmm0, xmm1
        jbe vect_LBB7_3
        movsd xmm0, qword[vect_LCPI7_1]
        subsd xmm0, xmm1
        movapd xmm2, xmm1
        addsd xmm2, xmm1
        mulsd xmm2, xmm0
        movaps dqword[rbp - 48], xmm1
        movapd xmm1, xmm2
        mulsd xmm1, qword[rbp - 80]
        mulsd xmm2, qword[rbp - 64]
        movapd dqword[rbp - 160], xmm2
        movapd xmm2, dqword[rbp - 48]
        unpcklpd xmm2, xmm0
        mulpd xmm2, xmm2
        movapd dqword[rbp - 144], xmm2
        movapd xmm0, xmm2
        unpckhpd xmm0, xmm2
        mulsd xmm0, qword[rbp - 88]
        addsd xmm0, xmm1
        movapd xmm1, xmm2
        mulsd xmm1, qword[rbp - 72]
        addsd xmm1, xmm0
        cvtsd2ss xmm0, xmm1
        call rounded
        mov r15d, eax
        movapd xmm1, dqword[rbp - 144]
        mulpd xmm1, dqword[rbp - 128]
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, qword[rbp - 160]
        addsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        call rounded
        mov edi, r15d
        mov esi, eax
        mov edx, ebx
        call pixel
        movsd xmm0, qword[vect_LCPI7_1]
        movapd xmm1, dqword[rbp - 48]
        addsd xmm1, qword[rbp - 56]
        jmp vect_LBB7_1
vect_LBB7_3:
        movdqa xmm0, dqword[rbp - 112]
        movd esi, xmm0
        mov edi, r14d
        mov edx, ebx
        add rsp, 128
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp pixel
vect_conv_cont:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je vect_LBB8_2
        mov ebx, esi
        mov r14, rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call parse
        test eax, eax
        je vect_LBB8_3
vect_LBB8_2:
        push -1
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
vect_LBB8_3:
        push 1
        pop r8
        mov rdi, r14
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp parse
        align 4
vect_LCPI9_0:
        dd 0xc7000000
vect_LCPI9_1:
        dd 0x46fffe00
parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], r8d
        mov dword[rbp - 44], ecx
        mov qword[rbp - 80], rdx
        mov r13, rdi
        mov dword[rbp - 60], 256
vect_LBB9_1:
        cmp esi, 2
        jb vect_LBB9_2
        movzx ecx, byte[r13]
        movzx eax, byte[r13 + 1]
        mov r15d, eax
        and r15d, 15
        shl r15d, 8
        or r15d, ecx
        je vect_LBB9_4
        lea r12d, [rsi - 2]
        test al, al
        js vect_LBB9_8
        lea rcx, [r13 + 2]
        mov qword[rbp - 56], rcx
        jmp vect_LBB9_10
vect_LBB9_8:
        cmp r12d, 4
        jb vect_LBB9_2
        mov ecx, dword[r13 + 2]
        mov dword[rbp - 44], ecx
        lea rcx, [r13 + 6]
        mov qword[rbp - 56], rcx
        add esi, -6
        mov r12d, esi
vect_LBB9_10:
        test al, 64
        je vect_LBB9_13
        cmp r12d, 4
        jb vect_LBB9_2
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rdx]
        mov dword[rbp - 60], ecx
        add rdx, 4
        mov qword[rbp - 56], rdx
        add r12d, -4
vect_LBB9_13:
        mov ecx, r12d
        shr ecx, 3
        cmp r15d, ecx
        ja vect_LBB9_2
        mov ecx, r15d
        mov qword[rbp - 104], rcx
        test al, 16
        jne vect_LBB9_26
        xor r14d, r14d
        mov rax, qword[rbp - 56]
vect_LBB9_16:
        cmp qword[rbp - 104], r14
        je vect_LBB9_24
        movss xmm2, dword[rax + 8*r14]
        ucomiss xmm2, dword[vect_LCPI9_0]
        jb vect_LBB9_2
        movss xmm0, dword[vect_LCPI9_1]
        ucomiss xmm0, xmm2
        jb vect_LBB9_2
        movss xmm0, dword[rax + 8*r14 + 4]
        ucomiss xmm0, dword[vect_LCPI9_0]
        jb vect_LBB9_2
        movss xmm1, dword[vect_LCPI9_1]
        ucomiss xmm1, xmm0
        jb vect_LBB9_2
        cmp dword[rbp - 64], 0
        je vect_LBB9_23
        movss dword[rbp - 72], xmm2
        call rounded
        mov ebx, eax
        movss xmm0, dword[rbp - 72]
        call rounded
        shl ebx, 16
        movzx edi, ax
        or edi, ebx
        call vect_opred2i
        mov rax, qword[rbp - 56]
        movss xmm0, dword[vect_o_ang]
        movss xmm1, dword[vect_o_len]
        movss dword[rax + 8*r14], xmm0
        movss dword[rax + 8*r14 + 4], xmm1
vect_LBB9_23:
        inc r14
        jmp vect_LBB9_16
vect_LBB9_24:
        cmp dword[rbp - 64], 0
        je vect_LBB9_26
        or byte[r13 + 1], 16
vect_LBB9_26:
        cmp qword[rbp - 80], 0
        je vect_LBB9_39
        movzx ecx, byte[rbp - 60]
        test ecx, ecx
        cmove ecx, r15d
        mov rax, qword[rbp - 56]
        add rax, 16
        mov qword[rbp - 88], rax
        lea rax, [8*rcx]
        mov qword[rbp - 112], rax
        mov edx, r15d
        xor esi, esi
        mov qword[rbp - 128], r15
        mov dword[rbp - 92], r12d
        mov qword[rbp - 120], rcx
vect_LBB9_28:
        mov eax, edx
        cmp rcx, rax
        cmovb rax, rcx
        cmp rsi, qword[rbp - 104]
        jae vect_LBB9_39
        mov dword[rbp - 96], edx
        mov r13d, r15d
        mov qword[rbp - 72], rsi
        sub r13d, esi
        cmp r13d, ecx
        cmovae r13d, ecx
        cmp r13d, 2
        jb vect_LBB9_38
        push 2
        pop r15
        sub r15, rax
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        lea r14, [rax + 8*rcx]
        mov r12, qword[rbp - 80]
        mov rdi, r12
        mov rsi, r14
        call project_point
        mov ebx, eax
        add r14, 8
        mov rdi, r12
        mov rsi, r14
        call project_point
        mov r12d, eax
        bt dword[rbp - 60], 9
        jae vect_LBB9_32
        cmp r13d, 2
        je vect_LBB9_32
        mov edi, ebx
        mov esi, r12d
        call midpoint
        mov r14d, eax
        mov edi, ebx
        mov esi, eax
        mov edx, dword[rbp - 44]
        call vect_line
        mov rbx, qword[rbp - 88]
vect_LBB9_36:
        test r15, r15
        je vect_LBB9_37
        mov rdi, qword[rbp - 80]
        mov rsi, rbx
        call project_point
        mov r13d, eax
        mov edi, r12d
        mov esi, eax
        call midpoint
        mov edi, r14d
        mov r14d, eax
        mov esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 44]
        call vect_c_bezier
        add rbx, 8
        inc r15
        mov r12d, r13d
        jmp vect_LBB9_36
vect_LBB9_32:
        mov edi, ebx
        mov esi, r12d
        mov edx, dword[rbp - 44]
        call vect_line
        mov rbx, qword[rbp - 88]
vect_LBB9_33:
        test r15, r15
        je vect_LBB9_38
        mov rdi, qword[rbp - 80]
        mov rsi, rbx
        call project_point
        mov r14d, eax
        mov edi, r12d
        mov esi, eax
        mov edx, dword[rbp - 44]
        call vect_line
        add rbx, 8
        inc r15
        mov r12d, r14d
        jmp vect_LBB9_33
vect_LBB9_37:
        mov edi, r14d
        mov esi, r12d
        mov edx, dword[rbp - 44]
        call vect_line
vect_LBB9_38:
        mov rcx, qword[rbp - 120]
        mov rsi, qword[rbp - 72]
        add rsi, rcx
        mov rax, qword[rbp - 112]
        add qword[rbp - 88], rax
        mov edx, dword[rbp - 96]
        sub edx, ecx
        mov r15, qword[rbp - 128]
        mov r12d, dword[rbp - 92]
        jmp vect_LBB9_28
vect_LBB9_39:
        shl r15d, 3
        mov r13, qword[rbp - 56]
        add r13, r15
        sub r12d, r15d
        mov esi, r12d
        jmp vect_LBB9_1
vect_LBB9_2:
        push -1
        pop rax
vect_LBB9_5:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vect_LBB9_4:
        xor eax, eax
        jmp vect_LBB9_5
vect_draw_cont:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, ecx
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne vect_LBB10_2
        mov ebx, edx
        mov r12, rsi
        mov r15, rdi
        mov rdi, rsi
        mov esi, r14d
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call parse
        test eax, eax
        je vect_LBB10_3
vect_LBB10_2:
        push -1
        pop rax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vect_LBB10_3:
        push 1
        pop r8
        mov rdi, r12
        mov esi, r14d
        mov rdx, r15
        mov ecx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp parse
vect_draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, ecx
        mov r14, rdx
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        test rdx, rdx
        sete al
        cmp ebx, 1056
        setb dl
        or dl, al
        or dl, cl
        push -1
        pop rax
        jne vect_LBB11_8
        mov r12, rdi
        movss xmm0, dword[rdi + 4]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jbe vect_LBB11_8
        mov r15, rsi
        movsd xmm1, qword[rsi + 4]
        lea r13, [rbp - 72]
        movsd qword[r13], xmm1
        movss xmm1, dword[rsi + 12]
        movss dword[r13 + 8], xmm1
        movzx eax, word[rsi + 16]
        cvtsi2ss xmm1, eax
        divss xmm1, xmm0
        movss dword[r13 + 12], xmm1
        lea rsi, [rbp - 48]
        mov rdi, r13
        call direction
        movss xmm0, dword[r12]
        mulss xmm0, dword[r13 + 12]
        movss dword[rbp - 52], xmm0
        xor r13d, r13d
vect_LBB11_3:
        movzx eax, byte[r14]
        cmp eax, 13
        je vect_LBB11_13
        test eax, eax
        je vect_LBB11_8
        mov eax, dword[r12 + 4*rax + 32]
        test rax, rax
        je vect_LBB11_11
        cmp eax, 1056
        jb vect_LBB11_7
        cmp ebx, eax
        jbe vect_LBB11_7
        mov rsi, rax
        add rsi, r12
        mov edx, dword[r15]
        mov ecx, ebx
        sub ecx, eax
        lea rdi, [rbp - 72]
        call vect_draw_cont
        test eax, eax
        jne vect_LBB11_7
vect_LBB11_11:
        movss xmm0, dword[rbp - 48]
        movss xmm1, dword[rbp - 52]
        mulss xmm0, xmm1
        addss xmm0, dword[rbp - 72]
        movss dword[rbp - 72], xmm0
        movss xmm0, dword[rbp - 44]
        mulss xmm0, xmm1
        addss xmm0, dword[rbp - 68]
        jmp vect_LBB11_12
vect_LBB11_13:
        inc r13d
        cvtsi2ss xmm1, r13
        movzx eax, word[r15 + 16]
        cvtsi2ss xmm0, eax
        mulss xmm0, xmm1
        movss xmm1, dword[r15 + 4]
        movss xmm2, dword[rbp - 44]
        mulss xmm2, xmm0
        subss xmm1, xmm2
        movss dword[rbp - 72], xmm1
        mulss xmm0, dword[rbp - 48]
        addss xmm0, dword[r15 + 8]
vect_LBB11_12:
        movss dword[rbp - 68], xmm0
        inc r14
        jmp vect_LBB11_3
vect_LBB11_7:
        push -1
        pop rax
vect_LBB11_8:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midpoint:
        push rbp
        mov rbp, rsp
        movsx eax, di
        sar edi, 16
        movsx ecx, si
        sar esi, 16
        add esi, edi
        add ecx, eax
        shr ecx, 1
        and esi, -2
        shl esi, 15
        movzx eax, cx
        or eax, esi
        pop rbp
        ret
virtual at image_end
        align 16
buffers:
        rb 216
        align 4
active:
        rb 4
        align 4
vect_o_len:
        dd 0x00000000
        align 4
vect_o_ang:
        dd 0x00000000
assert $ - image_end <= 4096
end virtual
