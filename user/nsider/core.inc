; Generated native x86-64 assembly.
        align 4
nsider_LCPI0_0:
        dd 0x3f800000
        dd 0xbf800000
        align 16
nsider_LCPI0_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
sin:
        mov eax, edi
        mov ecx, 360
        cdq
        idiv ecx
        xor eax, eax
        cmp edx, 181
        setge cl
        cmp edx, 90
        ja nsider_LBB0_3
        mov eax, edx
        jmp nsider_LBB0_2
nsider_LBB0_3:
        lea esi, [rdx - 91]
        cmp esi, 89
        ja nsider_LBB0_5
        mov eax, 180
        sub eax, edx
nsider_LBB0_2:
        lea rcx, [sctable]
        movss xmm0, dword[rcx + 4*rax]
        ret
nsider_LBB0_5:
        push rbp
        mov rbp, rsp
        lea esi, [rdx - 181]
        cmp esi, 89
        ja nsider_LBB0_7
        add edx, -180
        lea rax, [sctable]
        movss xmm0, dword[rax + 4*rdx]
        jmp nsider_LBB0_10
nsider_LBB0_7:
        cmp edx, 271
        jl nsider_LBB0_8
        mov eax, 360
        sub eax, edx
        lea rcx, [sctable]
        movss xmm0, dword[rcx + 4*rax]
nsider_LBB0_10:
        xorps xmm0, dqword[nsider_LCPI0_1]
        jmp nsider_LBB0_11
nsider_LBB0_8:
        mov al, cl
        lea rcx, [nsider_LCPI0_0]
        movss xmm0, dword[rcx + 4*rax]
nsider_LBB0_11:
        pop rbp
        ret
        align 4
nsider_LCPI1_0:
        dd 0x3f800000
        dd 0xbf800000
        align 16
nsider_LCPI1_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
cos:
        mov eax, edi
        mov ecx, 360
        cdq
        idiv ecx
        lea ecx, [rdx - 91]
        xor eax, eax
        cmp ecx, 179
        setb cl
        mov esi, edx
        sub esi, 91
        jae nsider_LBB1_3
        push 90
        pop rax
        sub eax, edx
        lea rcx, [sctable]
        movss xmm0, dword[rcx + 4*rax]
        ret
nsider_LBB1_3:
        push rbp
        mov rbp, rsp
        cmp esi, 89
        ja nsider_LBB1_5
        add edx, -90
        lea rax, [sctable]
        movss xmm0, dword[rax + 4*rdx]
        xorps xmm0, dqword[nsider_LCPI1_1]
        jmp nsider_LBB1_9
nsider_LBB1_5:
        mov al, cl
        lea rcx, [nsider_LCPI1_0]
        movss xmm0, dword[rcx + 4*rax]
        lea eax, [rdx - 181]
        cmp eax, 89
        ja nsider_LBB1_7
        mov eax, 270
        sub eax, edx
        lea rcx, [sctable]
        mulss xmm0, dword[rcx + 4*rax]
        jmp nsider_LBB1_9
nsider_LBB1_7:
        cmp edx, 271
        jl nsider_LBB1_9
        add edx, -270
        lea rax, [sctable]
        movss xmm0, dword[rax + 4*rdx]
nsider_LBB1_9:
        pop rbp
        ret
        align 16
nsider_LCPI2_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
nsider_LCPI2_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
nsider_LCPI2_1:
        dd 0x3f800000
nsider_LCPI2_3:
        dd 0xbf800000
FloatToInt:
        push rbp
        mov rbp, rsp
        movaps xmm2, dqword[nsider_LCPI2_0]
        andps xmm2, xmm0
        xor eax, eax
        movss xmm1, dword[nsider_LCPI2_1]
        ucomiss xmm1, xmm2
        ja nsider_LBB2_5
        movaps xmm2, dqword[nsider_LCPI2_2]
        xorps xmm2, xmm0
        maxss xmm2, xmm0
        xor ecx, ecx
        movss xmm3, dword[nsider_LCPI2_3]
nsider_LBB2_2:
        ucomiss xmm2, xmm1
        jb nsider_LBB2_4
        addss xmm2, xmm3
        inc ecx
        jmp nsider_LBB2_2
nsider_LBB2_4:
        mov eax, ecx
        neg eax
        xorps xmm1, xmm1
        ucomiss xmm1, xmm0
        cmovbe eax, ecx
nsider_LBB2_5:
        pop rbp
        ret
min:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovl eax, edi
        pop rbp
        ret
max:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovg eax, edi
        pop rbp
        ret
IntToStr:
        push rbp
        mov rbp, rsp
        sub rsp, 112
        xorps xmm0, xmm0
        movaps dqword[rbp - 32], xmm0
        movaps dqword[rbp - 48], xmm0
        movaps dqword[rbp - 64], xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 112], xmm0
        and dword[rbp - 16], 0
        test edi, edi
        je nsider_LBB5_6
        mov eax, edi
        xor ecx, ecx
        push 10
        pop rdi
nsider_LBB5_2:
        test eax, eax
        je nsider_LBB5_3
        cdq
        idiv edi
        add dl, 48
        mov byte[rbp + rcx - 112], dl
        inc rcx
        jmp nsider_LBB5_2
nsider_LBB5_3:
        movsxd rax, ecx
        add rax, rbp
        add rax, -113
        xor edx, edx
nsider_LBB5_4:
        cmp rcx, rdx
        je nsider_LBB5_7
        mov dil, byte[rax]
        mov byte[rsi + rdx], dil
        inc rdx
        dec rax
        jmp nsider_LBB5_4
nsider_LBB5_6:
        mov byte[rsi], 48
        push 1
        pop rcx
nsider_LBB5_7:
        mov byte[rsi + rcx], 0
        add rsp, 112
        pop rbp
        ret
Abs:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
DrawLine:
        test ecx, esi
        js nsider_LBB7_30
        mov r9d, 600
        cmp esi, r9d
        setl al
        cmp ecx, r9d
        setl r9b
        test edx, edi
        js nsider_LBB7_30
        or al, r9b
        je nsider_LBB7_30
        mov eax, 600
        cmp edi, eax
        setge r9b
        cmp edx, eax
        setge al
        test r9b, al
        jne nsider_LBB7_30
        mov r9d, edx
        sub r9d, edi
        jne nsider_LBB7_10
        cmp ecx, esi
        mov edi, esi
        cmovg edi, ecx
        cmovl esi, ecx
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        mov ecx, 599
        cmp edi, ecx
        cmovge edi, ecx
        movsxd r9, edx
        lea ecx, [rdx + 1]
        movsxd r10, ecx
        movsxd rcx, edi
        imul rdi, r9, 2400
        lea rdi, [rdi + 4*rsi]
        lea r11, [BufferDraw]
        add rdi, r11
        imul r9, r10, 2400
        lea r9, [r9 + 4*rsi]
        add r9, r11
nsider_LBB7_6:
        lea r10, [rsi + rax]
        cmp r10, rcx
        jg nsider_LBB7_30
        mov dword[rdi + 4*rax], r8d
        cmp edx, 598
        jg nsider_LBB7_9
        mov dword[r9 + 4*rax], r8d
nsider_LBB7_9:
        inc rax
        jmp nsider_LBB7_6
nsider_LBB7_10:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, edx
        cmovg eax, edi
        mov r10d, ecx
        sub r10d, esi
        jne nsider_LBB7_16
        cmp edx, eax
        mov r9d, edx
        cmove r9d, edi
        cmove edi, edx
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        mov edx, 599
        cmp r9d, edx
        cmovge r9d, edx
        movsxd rdx, ecx
        lea esi, [rcx + 1]
        movsxd rsi, esi
        movsxd rdi, r9d
        imul r10, rax, 2400
        lea r9, [BufferDraw]
        add r9, r10
nsider_LBB7_12:
        cmp rax, rdi
        jge nsider_LBB7_29
        mov dword[r9 + 4*rdx], r8d
        cmp ecx, 598
        jg nsider_LBB7_15
        mov dword[r9 + 4*rsi], r8d
nsider_LBB7_15:
        inc rax
        add r9, 2400
        jmp nsider_LBB7_12
nsider_LBB7_16:
        xor ebx, ebx
        test eax, eax
        cmovle eax, ebx
        mov r11d, 599
        cmp eax, r11d
        mov r14d, 599
        cmovl r14d, eax
        cmp edi, edx
        cmovg edx, edi
        test edx, edx
        cmovle edx, ebx
        cmp edx, r11d
        cmovge edx, r11d
        cmp esi, ecx
        mov r15d, ecx
        cmovl r15d, esi
        cmovg ecx, esi
        test r15d, r15d
        cmovle r15d, ebx
        cmp r15d, r11d
        mov r12d, 599
        cmovl r12d, r15d
        test ecx, ecx
        cmovle ecx, ebx
        cmp ecx, r11d
        cmovge ecx, r11d
        mov ebx, edx
        sub ebx, r14d
        mov r14d, ecx
        sub r14d, r12d
        cmp ebx, r14d
        jge nsider_LBB7_17
        cmp r15d, r11d
        cmovb r11d, r15d
        mov ebx, ecx
        mov ecx, r11d
        sub ecx, esi
        imul ecx, r9d
        lea rax, [BufferDraw]
        lea rsi, [rax + 4*r11]
nsider_LBB7_24:
        cmp r11, rbx
        ja nsider_LBB7_29
        mov eax, ecx
        cdq
        idiv r10d
        add eax, edi
        cmp eax, 599
        ja nsider_LBB7_28
        mov edx, eax
        imul rdx, rdx, 2400
        mov dword[rsi + rdx], r8d
        cmp eax, 599
        je nsider_LBB7_28
        inc eax
        imul rax, rax, 2400
        mov dword[rsi + rax], r8d
nsider_LBB7_28:
        inc r11
        add ecx, r9d
        add rsi, 4
        jmp nsider_LBB7_24
nsider_LBB7_17:
        cmp eax, r11d
        cmovb r11d, eax
        mov ebx, edx
        mov ecx, r11d
        sub ecx, edi
        imul ecx, r10d
        imul rax, r11, 2400
        lea rdi, [BufferDraw]
        add rdi, rax
nsider_LBB7_18:
        cmp r11, rbx
        ja nsider_LBB7_29
        mov eax, ecx
        cdq
        idiv r9d
        add eax, esi
        cmp eax, 599
        ja nsider_LBB7_22
        mov eax, eax
        mov dword[rdi + 4*rax], r8d
        je nsider_LBB7_22
        mov dword[rdi + 4*rax + 4], r8d
nsider_LBB7_22:
        inc r11
        add ecx, r10d
        add rdi, 2400
        jmp nsider_LBB7_18
nsider_LBB7_29:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
nsider_LBB7_30:
        ret
DrawText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        movsxd rax, esi
        movsxd rsi, edi
        imul rdi, rsi, 2400
        lea r8, [rdi + 4*rax]
        lea rdi, [BufferDraw]
        add rdi, r8
        xor r8d, r8d
        lea r9, [Alphabet]
nsider_LBB8_1:
        mov r11b, byte[rdx + r8]
        test r11b, r11b
        je nsider_LBB8_16
        xor ebx, ebx
nsider_LBB8_3:
        mov r14b, byte[rbx + r9]
        test r14b, r14b
        je nsider_LBB8_15
        inc rbx
        cmp r11b, r14b
        jne nsider_LBB8_3
        lea r10, [AlphaGraphic]
        mov r11, qword[r10 + 8*rbx - 8]
        mov rbx, rdi
        xor r14d, r14d
nsider_LBB8_6:
        cmp r14, 15
        je nsider_LBB8_15
        lea r15, [r14 + rsi]
        mov r12, r11
        xor r13d, r13d
nsider_LBB8_8:
        cmp r13, 15
        je nsider_LBB8_14
        cmp byte[r12], 1
        jne nsider_LBB8_13
        cmp r15, 599
        ja nsider_LBB8_13
        lea r10, [rax + r13]
        cmp r10, 599
        ja nsider_LBB8_13
        mov dword[rbx + 4*r13], ecx
nsider_LBB8_13:
        inc r13
        add r12, 15
        jmp nsider_LBB8_8
nsider_LBB8_14:
        inc r14
        inc r11
        add rbx, 2400
        jmp nsider_LBB8_6
nsider_LBB8_15:
        add rsi, 17
        inc r8
        add rdi, 40800
        jmp nsider_LBB8_1
nsider_LBB8_16:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawPit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8d, edx
        mov dword[rbp - 44], edx
        mov r14d, esi
        mov r15d, edi
        lea r12d, [r14 + 43]
        lea r13d, [r15 + 15]
        add r14d, 10
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        call DrawLine
        lea ebx, [r15 + 30]
        mov edi, r13d
        mov esi, r14d
        mov edx, ebx
        mov ecx, r12d
        mov r14d, dword[rbp - 44]
        mov r8d, r14d
        call DrawLine
        mov edi, r15d
        mov esi, r12d
        mov edx, ebx
        mov ecx, r12d
        mov r8d, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawLine
DrawBlock:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        lea r12d, [r15 + 40]
        mov edx, r12d
        mov ecx, esi
        mov r8d, ebx
        call DrawLine
        lea r13d, [r14 + 40]
        mov edi, r12d
        mov esi, r14d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, ebx
        call DrawLine
        mov edi, r12d
        mov esi, r13d
        mov edx, r15d
        mov ecx, r13d
        mov r8d, ebx
        call DrawLine
        mov edi, r15d
        mov esi, r13d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawLine
        align 4
nsider_LCPI11_0:
        dd 0x41c80000
DrawHero:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 60], r8d
        mov r13d, ecx
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        mov edi, ecx
        call sin
        mulss xmm0, dword[nsider_LCPI11_0]
        call FloatToInt
        mov dword[rbp - 48], r15d
        add eax, r15d
        mov dword[rbp - 44], eax
        mov edi, r13d
        call cos
        mulss xmm0, dword[nsider_LCPI11_0]
        call FloatToInt
        mov dword[rbp - 52], r14d
        sub r14d, eax
        xor r12d, r12d
        test ebx, ebx
        mov eax, 0
        mov dword[rbp - 56], ebx
        cmovg eax, ebx
        mov qword[rbp - 72], rax
nsider_LBB11_1:
        cmp qword[rbp - 72], r12
        je nsider_LBB11_3
        mov eax, 360
        xor edx, edx
        idiv dword[rbp - 56]
        add eax, r13d
        cdq
        mov ecx, 360
        idiv ecx
        mov r13d, edx
        mov edi, edx
        call sin
        movss xmm1, dword[nsider_LCPI11_0]
        mulss xmm0, xmm1
        call FloatToInt
        mov ebx, eax
        add ebx, dword[rbp - 48]
        mov edi, r13d
        call cos
        mulss xmm0, dword[nsider_LCPI11_0]
        call FloatToInt
        mov r15d, dword[rbp - 52]
        sub r15d, eax
        mov edi, dword[rbp - 44]
        mov esi, r14d
        mov edx, ebx
        mov ecx, r15d
        mov r8d, dword[rbp - 60]
        call DrawLine
        lea rax, [CollideVerts]
        mov dword[rax + 8*r12], ebx
        mov dword[rax + 8*r12 + 4], r15d
        inc r12
        mov dword[rbp - 44], ebx
        mov r14d, r15d
        jmp nsider_LBB11_1
nsider_LBB11_3:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBatut:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8d, edx
        mov dword[rbp - 48], edx
        mov r14d, esi
        mov r15d, edi
        lea r12d, [r14 + 20]
        lea r13d, [r15 + 43]
        mov esi, r12d
        mov edx, r13d
        mov ecx, r12d
        mov dword[rbp - 44], r12d
        call DrawLine
        lea ebx, [r14 + 43]
        mov edi, r13d
        mov esi, r12d
        mov edx, r13d
        mov ecx, ebx
        mov r12d, dword[rbp - 48]
        mov r8d, r12d
        call DrawLine
        mov edi, r13d
        mov esi, ebx
        mov edx, r15d
        mov ecx, ebx
        mov r8d, r12d
        call DrawLine
        mov edi, r15d
        mov esi, ebx
        mov edx, r15d
        mov ecx, dword[rbp - 44]
        mov r8d, r12d
        mov r13d, r12d
        call DrawLine
        lea ebx, [r15 + 12]
        lea r12d, [r14 + 35]
        lea edx, [r15 + 32]
        mov dword[rbp - 44], edx
        mov edi, ebx
        mov esi, r12d
        mov ecx, r12d
        mov r8d, r13d
        call DrawLine
        add r15d, 22
        add r14d, 27
        mov edi, ebx
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, r13d
        call DrawLine
        mov edi, r15d
        mov esi, r14d
        mov edx, dword[rbp - 44]
        mov ecx, r12d
        mov r8d, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawLine
DrawFlag:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        lea r13d, [r14 + 43]
        mov edx, edi
        mov ecx, r13d
        mov r8d, ebx
        call DrawLine
        lea edx, [r15 + 10]
        mov dword[rbp - 44], edx
        mov edi, r15d
        mov esi, r13d
        mov ecx, r13d
        mov r8d, ebx
        call DrawLine
        lea r13d, [r15 + 30]
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        mov ecx, r14d
        mov r8d, ebx
        call DrawLine
        lea r12d, [r14 + 20]
        mov edi, r13d
        mov esi, r14d
        mov edx, r13d
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        add r14d, 4
        lea rdx, [nsider_L_str]
        mov edi, dword[rbp - 44]
        mov esi, r14d
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawText
DrawTitle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, edx
        mov qword[rbp - 64], rdi
        lea r14d, [rdi + 70]
        lea eax, [rsi + 80]
        mov dword[rbp - 72], eax
        mov qword[rbp - 56], rsi
        lea eax, [rsi + 10]
        mov dword[rbp - 76], eax
        xor r15d, r15d
        mov r13, qword[rbp - 64]
nsider_LBB14_1:
        cmp r15d, 11
        je nsider_LBB14_2
        mov r12, qword[rbp - 56]
        lea ecx, [r12 + r15]
        mov edi, r13d
        mov esi, ecx
        mov edx, r14d
        mov r8d, ebx
        call DrawLine
        lea edi, [r15 + r13]
        mov esi, r12d
        mov edx, edi
        mov r12d, dword[rbp - 72]
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        lea edi, [r14 + r15]
        mov esi, dword[rbp - 76]
        mov edx, edi
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        inc r15d
        jmp nsider_LBB14_1
nsider_LBB14_2:
        mov rcx, qword[rbp - 64]
        lea r14d, [rcx + 100]
        mov rax, qword[rbp - 56]
        add eax, 30
        mov dword[rbp - 44], eax
        lea r15d, [rcx + 130]
        push 30
        pop r12
nsider_LBB14_3:
        cmp r12d, 41
        je nsider_LBB14_4
        mov rax, qword[rbp - 56]
        lea ecx, [rax + r12]
        mov edi, r14d
        mov esi, ecx
        mov edx, r15d
        mov r8d, ebx
        call DrawLine
        inc r12d
        jmp nsider_LBB14_3
nsider_LBB14_4:
        mov rax, qword[rbp - 64]
        lea ecx, [rax + 160]
        mov dword[rbp - 96], ecx
        lea ecx, [rax + 220]
        mov dword[rbp - 80], ecx
        lea r13d, [rax + 150]
        lea r12d, [rax + 210]
        mov rax, qword[rbp - 56]
        lea ecx, [rax + 40]
        mov dword[rbp - 84], ecx
        add eax, 70
        mov dword[rbp - 68], eax
        xor r14d, r14d
        mov dword[rbp - 48], ebx
        mov r15, qword[rbp - 56]
nsider_LBB14_5:
        cmp r14d, 11
        je nsider_LBB14_6
        lea ecx, [r15 + r14]
        mov edi, dword[rbp - 96]
        mov esi, ecx
        mov edx, dword[rbp - 80]
        mov r8d, ebx
        call DrawLine
        mov rbx, qword[rbp - 64]
        lea edi, [rbx + r14]
        add edi, 150
        mov esi, dword[rbp - 76]
        mov edx, edi
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        call DrawLine
        lea ecx, [r15 + r14]
        add ecx, 30
        mov edi, r13d
        mov esi, ecx
        mov edx, r12d
        mov r8d, dword[rbp - 48]
        call DrawLine
        lea edi, [rbx + r14]
        add edi, 210
        mov ebx, dword[rbp - 48]
        mov esi, dword[rbp - 84]
        mov edx, edi
        mov ecx, dword[rbp - 68]
        mov r8d, ebx
        call DrawLine
        lea ecx, [r15 + r14]
        add ecx, 70
        mov edi, r13d
        mov esi, ecx
        mov edx, r12d
        mov r8d, ebx
        call DrawLine
        inc r14d
        jmp nsider_LBB14_5
nsider_LBB14_6:
        mov rax, qword[rbp - 64]
        lea ecx, [rax + 240]
        mov dword[rbp - 44], ecx
        lea r15d, [rax + 255]
        lea r13d, [rax + 242]
        mov rax, qword[rbp - 56]
        lea r12d, [rax + 20]
        xor r14d, r14d
nsider_LBB14_7:
        cmp r14d, 11
        je nsider_LBB14_8
        mov rax, qword[rbp - 56]
        lea ecx, [rax + r14]
        mov edi, dword[rbp - 44]
        mov esi, ecx
        mov edx, r15d
        mov r8d, ebx
        call DrawLine
        lea edi, [r14 + r13]
        mov esi, r12d
        mov edx, edi
        mov ecx, dword[rbp - 72]
        mov r8d, ebx
        call DrawLine
        inc r14d
        jmp nsider_LBB14_7
nsider_LBB14_8:
        mov rax, qword[rbp - 64]
        lea ecx, [rax + 270]
        add eax, 320
        mov dword[rbp - 44], eax
        push 11
        pop r14
        mov dword[rbp - 80], ecx
        mov eax, ecx
        mov qword[rbp - 96], rax
        mov r15, qword[rbp - 56]
        mov ebx, r15d
        mov r12d, dword[rbp - 80]
        mov r13d, dword[rbp - 48]
nsider_LBB14_9:
        sub r14d, 1
        jb nsider_LBB14_10
        mov edi, r12d
        mov esi, ebx
        mov edx, dword[rbp - 44]
        mov ecx, ebx
        mov r8d, r13d
        call DrawLine
        mov r15, qword[rbp - 96]
        mov edi, r15d
        mov rsi, qword[rbp - 56]
        mov edx, r15d
        mov ecx, dword[rbp - 72]
        mov r8d, r13d
        call DrawLine
        lea ecx, [rbx + 70]
        mov edi, r12d
        mov esi, ecx
        mov edx, dword[rbp - 44]
        mov r8d, r13d
        call DrawLine
        lea edi, [r15 + 50]
        mov esi, dword[rbp - 76]
        mov edx, edi
        mov ecx, dword[rbp - 68]
        mov r8d, r13d
        call DrawLine
        inc ebx
        inc r15d
        mov qword[rbp - 96], r15
        jmp nsider_LBB14_9
nsider_LBB14_10:
        mov rax, qword[rbp - 64]
        lea r14d, [rax + 350]
        lea r15d, [rax + 410]
        push 11
        pop r13
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 48]
nsider_LBB14_11:
        sub r13d, 1
        jb nsider_LBB14_12
        mov edi, r14d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        lea ecx, [r12 + 35]
        mov edi, r14d
        mov esi, ecx
        mov edx, r15d
        mov r8d, ebx
        call DrawLine
        lea ecx, [r12 + 70]
        mov edi, r14d
        mov esi, ecx
        mov edx, r15d
        mov r8d, ebx
        call DrawLine
        inc r12d
        jmp nsider_LBB14_11
nsider_LBB14_12:
        mov rax, qword[rbp - 64]
        lea ecx, [rax + 430]
        add eax, 480
        mov qword[rbp - 64], rax
        mov r14, qword[rbp - 56]
        lea eax, [r14 + 52]
        mov dword[rbp - 44], eax
        push 11
        pop r13
        mov dword[rbp - 68], ecx
        mov ebx, ecx
        mov r12d, dword[rbp - 48]
nsider_LBB14_13:
        sub r13d, 1
        jb nsider_LBB14_15
        mov edi, dword[rbp - 68]
        mov esi, r14d
        mov rdx, qword[rbp - 64]
        mov ecx, r14d
        mov r8d, r12d
        call DrawLine
        mov edi, ebx
        mov rsi, qword[rbp - 56]
        mov edx, ebx
        mov ecx, dword[rbp - 72]
        mov r8d, r12d
        call DrawLine
        lea r15d, [rbx + 50]
        mov edi, r15d
        mov esi, dword[rbp - 76]
        mov edx, r15d
        mov ecx, dword[rbp - 84]
        mov r8d, r12d
        call DrawLine
        lea ecx, [r14 + 40]
        mov edi, dword[rbp - 68]
        mov esi, ecx
        mov rdx, qword[rbp - 64]
        mov r8d, r12d
        call DrawLine
        mov edi, r15d
        mov esi, dword[rbp - 44]
        mov edx, r15d
        mov ecx, dword[rbp - 72]
        mov r8d, r12d
        call DrawLine
        inc r14d
        inc ebx
        jmp nsider_LBB14_13
nsider_LBB14_15:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawPew:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov eax, esi
        sub eax, edx
        mov qword[rbp - 64], rax
        lea esi, [rax - 10]
        lea ecx, [rax - 15]
        mov edx, edi
        mov r8d, ebx
        call DrawLine
        lea esi, [r15 + r12]
        add esi, 10
        lea ecx, [r15 + r12 + 15]
        mov edi, r13d
        mov edx, r13d
        mov r8d, ebx
        call DrawLine
        lea edi, [r15 + r13]
        add edi, 10
        lea edx, [r15 + r13 + 15]
        mov esi, r12d
        mov ecx, r12d
        mov r8d, ebx
        mov dword[rbp - 44], ebx
        call DrawLine
        mov r14d, r13d
        sub r14d, r15d
        lea edi, [r14 - 10]
        lea edx, [r14 - 15]
        mov esi, r12d
        mov ecx, r12d
        mov r8d, ebx
        call DrawLine
        mov edi, r13d
        add edi, r15d
        mov dword[rbp - 56], edi
        mov ebx, r15d
        add ebx, r12d
        lea edx, [r15 + r13]
        add edx, 5
        mov dword[rbp - 52], edx
        lea ecx, [r15 + r12 + 5]
        mov dword[rbp - 48], ecx
        mov esi, ebx
        mov r15d, dword[rbp - 44]
        mov r8d, r15d
        call DrawLine
        lea r12d, [r14 - 5]
        mov rsi, qword[rbp - 64]
        lea r13d, [rsi - 5]
        mov edi, r14d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r15d
        call DrawLine
        mov edi, r14d
        mov esi, ebx
        mov edx, r12d
        mov ecx, dword[rbp - 48]
        mov r8d, r15d
        call DrawLine
        mov edi, dword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, r13d
        mov r8d, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawLine
ReadLevel:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rcx, edi
        imul rdx, rcx, 12
        lea rbx, [LevelProps]
        movsxd rax, dword[rdx + rbx]
        cmp rax, 399
        jg nsider_LBB16_2
        lea rsi, [Levels]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx + rax], 5
        jne nsider_LBB16_8
nsider_LBB16_2:
        mov eax, dword[CURRENT_LEVEL]
        cmp eax, 10
        jne nsider_LBB16_4
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_1]
        push 40
        pop rdi
        mov esi, 300
        call DrawText
        and dword[GLOBAL_CHECKPOINT], 0
        movsxd rax, dword[CURRENT_LEVEL]
        and dword[Objects], 0
        imul rax, rax, 12
        and dword[rax + rbx], 0
        mov dword[MAX_LEVEL], 10
        mov dword[HeroY], 100
        call Update
        mov edi, 200
        call _ksys_delay
        mov dword[GAME_TYPE], 4
        jmp nsider_LBB16_16
nsider_LBB16_4:
        cmp eax, 2
        jg nsider_LBB16_6
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_2]
        mov edi, 200
        mov esi, 300
        call DrawText
        and dword[GLOBAL_CHECKPOINT], 0
        movsxd rax, dword[CURRENT_LEVEL]
        and dword[Objects], 0
        imul rax, rax, 12
        and dword[rax + rbx], 0
        mov dword[HeroY], 100
        call Update
        mov edi, 200
        call _ksys_delay
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
        jmp nsider_LBB16_16
nsider_LBB16_8:
        add rbx, rdx
        add rcx, rax
        mov edx, dword[rbx + 4]
        mov dword[GLOBAL_SPEED], edx
        movsxd rsi, dword[Objects]
        imul rdi, rsi, 12
        lea rdx, [DataBase]
        mov r8, 2576980377600
        mov qword[rdi + rdx], r8
        and dword[rdi + rdx + 8], 0
        inc esi
        mov dword[Objects], esi
        push 113
        pop rdi
        xor r8d, r8d
nsider_LBB16_9:
        cmp r8, 3600
        je nsider_LBB16_15
        movzx r9d, byte[rcx + r8]
        test r9d, r9d
        je nsider_LBB16_14
        movsxd r10, esi
        imul r10, r10, 12
        mov dword[r10 + rdx], r9d
        mov dword[r10 + rdx + 4], 600
        mov dword[r10 + rdx + 8], edi
        cmp r9d, 4
        jne nsider_LBB16_13
        mov dword[CurrentCheck], eax
nsider_LBB16_13:
        inc esi
        mov dword[Objects], esi
nsider_LBB16_14:
        add edi, 43
        add r8, 400
        jmp nsider_LBB16_9
nsider_LBB16_15:
        inc eax
        mov dword[rbx], eax
        jmp nsider_LBB16_16
nsider_LBB16_6:
        cmp dword[TO_NEXT_LEVEL], 0
        jne nsider_LBB16_16
        mov dword[TO_NEXT_LEVEL], 1
nsider_LBB16_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ResetLevel:
        push rbp
        mov rbp, rsp
        and dword[Objects], 0
        mov eax, dword[GLOBAL_CHECKPOINT]
        movsxd rcx, edi
        imul rcx, rcx, 12
        lea rdx, [LevelProps]
        mov dword[rcx + rdx], eax
        pop rbp
        ret
_ksys_delay:
        push rbp
        mov rbp, rsp
        movsxd rdx, edi
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp nsider_syscall
CleanDataBase:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, dword[Objects]
        lea rdx, [DataBase]
nsider_LBB19_1:
        cmp eax, ecx
        jge nsider_LBB19_8
        movsxd rsi, eax
        imul r8, rsi, 12
        cmp dword[r8 + rdx + 4], -51
        jg nsider_LBB19_7
        movsxd rdi, ecx
        add r8, rdx
        add r8, 20
nsider_LBB19_4:
        inc rsi
        cmp rsi, rdi
        jge nsider_LBB19_6
        mov r9, qword[r8 - 8]
        mov qword[r8 - 20], r9
        mov r9d, dword[r8]
        mov dword[r8 - 12], r9d
        add r8, 12
        jmp nsider_LBB19_4
nsider_LBB19_6:
        dec ecx
        mov dword[Objects], ecx
        dec eax
nsider_LBB19_7:
        inc eax
        jmp nsider_LBB19_1
nsider_LBB19_8:
        pop rbp
        ret
Update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor eax, eax
        lea rcx, [BufferDraw]
        mov rbx, qword[surface]
        push 1
        pop rdx
        xor esi, esi
nsider_LBB20_1:
        cmp rax, 600
        je nsider_LBB20_2
        lea rdi, [rbx + 4*rax]
        xor r8d, r8d
nsider_LBB20_9:
        cmp r8, 600
        je nsider_LBB20_10
        mov r9d, dword[rcx + 4*r8]
        cmp dword[DRAW_TECH], 0
        je nsider_LBB20_13
        cmp dword[rdi], r9d
        je nsider_LBB20_14
nsider_LBB20_13:
        mov dword[rdi], r9d
        mov esi, edx
nsider_LBB20_14:
        mov r9d, dword[GLOBAL_BACKGROUNDCOLOR]
        mov dword[rcx + 4*r8], r9d
        inc r8
        add rdi, 2400
        jmp nsider_LBB20_9
nsider_LBB20_10:
        inc rax
        add rcx, 2400
        jmp nsider_LBB20_1
nsider_LBB20_2:
        test esi, esi
        je nsider_LBB20_24
        add rbx, 1440000
        xor r14d, r14d
        mov r13d, 600
        mov dword[rbp - 44], 0
nsider_LBB20_4:
        movsxd r15, dword[ScreenY]
        cmp r14, r15
        jge nsider_LBB20_22
        mov eax, r15d
        sub eax, r14d
        push 32
        pop rcx
        cmp eax, ecx
        cmovge eax, ecx
        movsxd rdx, dword[ScreenX]
        cdqe
        mov qword[rbp - 56], rax
        imul rdx, rax
        shl rdx, 2
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        call memset
        add r15d, dword[rbp - 44]
        test r15d, r15d
        cmovle r15d, r12d
        cmp r15d, 32
        push 32
        pop rax
        cmovge r15d, eax
nsider_LBB20_6:
        cmp r12d, r15d
        je nsider_LBB20_7
        lea eax, [r12 + r14]
        sub eax, dword[OffsetY]
        mov edi, dword[side]
        cmp eax, edi
        jae nsider_LBB20_21
        mov ecx, dword[ScreenX]
        imul ecx, r12d
        movsxd r8, ecx
        movsxd rcx, dword[OffsetX]
        imul eax, eax, 600
        cdq
        idiv edi
        imul eax, eax, 600
        movsxd rsi, eax
        shl rsi, 2
        add rsi, qword[surface]
        cmp edi, r13d
        jne nsider_LBB20_17
        lea rax, [rbx + 4*r8]
        lea rdi, [rax + 4*rcx]
        mov edx, 2400
        call memcpy
nsider_LBB20_21:
        inc r12d
        jmp nsider_LBB20_6
nsider_LBB20_17:
        test edi, edi
        mov eax, 0
        cmovg eax, edi
        shl r8, 2
        lea r8, [r8 + 4*rcx]
        add r8, rbx
        imul r9, rax, 600
        xor ecx, ecx
nsider_LBB20_18:
        cmp r9, rcx
        je nsider_LBB20_21
        mov eax, ecx
        cdq
        idiv edi
        cdqe
        mov eax, dword[rsi + 4*rax]
        mov dword[r8], eax
        add r8, 4
        add rcx, 600
        jmp nsider_LBB20_18
nsider_LBB20_7:
        push 13
        pop rdi
        push 28
        pop rsi
        push 1
        pop rdx
        mov rcx, rbx
        mov r8, r14
        mov r9, qword[rbp - 56]
        call nsider_syscall
        add r14, 32
        add dword[rbp - 44], -32
        test rax, rax
        jns nsider_LBB20_4
        jmp nsider_LBB20_23
nsider_LBB20_22:
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        test rax, rax
        jns nsider_LBB20_24
nsider_LBB20_23:
        or dword[GAME_TYPE], -1
nsider_LBB20_24:
        lea rbx, [DataBase+8]
        mov eax, dword[Objects]
        xor r14d, r14d
nsider_LBB20_25:
        cdqe
        cmp r14, rax
        jge nsider_LBB20_38
        mov eax, dword[rbx - 8]
        cmp eax, 1
        jne nsider_LBB20_28
        mov edi, dword[rbx - 4]
        mov esi, dword[rbx]
        mov edx, dword[GLOBAL_BLOCKCOLOR]
        call DrawBlock
        mov eax, dword[rbx - 8]
nsider_LBB20_28:
        cmp eax, 2
        jne nsider_LBB20_30
        mov edi, dword[rbx - 4]
        mov esi, dword[rbx]
        mov edx, dword[GLOBAL_PITCOLOR]
        call DrawPit
        mov eax, dword[rbx - 8]
nsider_LBB20_30:
        cmp eax, 3
        jne nsider_LBB20_32
        mov edi, dword[rbx - 4]
        mov esi, dword[rbx]
        mov edx, dword[GLOBAL_BATUTCOLOR]
        call DrawBatut
        mov eax, dword[rbx - 8]
nsider_LBB20_32:
        cmp eax, 4
        jne nsider_LBB20_34
        mov edi, dword[rbx - 4]
        mov esi, dword[rbx]
        mov edx, dword[GLOBAL_FLAGCOLOR]
        call DrawFlag
nsider_LBB20_34:
        mov eax, dword[GLOBAL_SPEED]
        sub dword[rbx - 4], eax
        mov eax, dword[Objects]
        test eax, eax
        jle nsider_LBB20_37
        cmp dword[DataBase+4], 119
        jg nsider_LBB20_37
        mov dword[isRestart], 1
nsider_LBB20_37:
        inc r14
        add rbx, 12
        jmp nsider_LBB20_25
nsider_LBB20_38:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp CleanDataBase
Jump:
        push rbp
        mov rbp, rsp
        cmp byte[Key], 32
        jne nsider_LBB21_2
        mov dword[HeroFly], -13
nsider_LBB21_2:
        pop rbp
        ret
CheckCollision:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r8d, r8d
        lea r15, [DataBase]
        lea r10, [CollideVerts]
nsider_LBB22_1:
        movsxd rax, dword[Objects]
        cmp r8, rax
        jge nsider_LBB22_34
        imul rbx, r8, 12
        mov eax, dword[rbx + r15 + 4]
        mov ecx, dword[HeroX]
        mov edx, eax
        sub edx, ecx
        sub ecx, eax
        cmovl ecx, edx
        cmp ecx, 60
        jbe nsider_LBB22_4
nsider_LBB22_3:
        inc r8
        jmp nsider_LBB22_1
nsider_LBB22_4:
        add rbx, r15
        mov ecx, dword[HeroSides]
        xor r14d, r14d
        mov qword[rbp - 48], r8
nsider_LBB22_5:
        movsxd rax, ecx
        cmp r14, rax
        jge nsider_LBB22_3
        mov r12d, dword[r10 + 8*r14]
        mov r13d, dword[r10 + 8*r14 + 4]
        mov eax, dword[rbx]
        cmp eax, 4
        je nsider_LBB22_17
        cmp eax, 3
        je nsider_LBB22_13
        cmp eax, 2
        jne nsider_LBB22_22
        mov eax, dword[rbx + 4]
        lea edx, [rax + 6]
        cmp r12d, edx
        jl nsider_LBB22_31
        add eax, 24
        cmp r12d, eax
        jg nsider_LBB22_31
        mov eax, dword[rbx + 8]
        lea edx, [rax + 10]
        cmp r13d, edx
        jl nsider_LBB22_31
        add eax, 48
        cmp r13d, eax
        jle nsider_LBB22_38
        jmp nsider_LBB22_31
nsider_LBB22_13:
        mov eax, dword[rbx + 4]
        cmp r12d, eax
        jl nsider_LBB22_31
        add eax, 43
        cmp r12d, eax
        jg nsider_LBB22_31
        mov eax, dword[rbx + 8]
        lea edx, [rax + 25]
        cmp r13d, edx
        jl nsider_LBB22_31
        add eax, 48
        cmp r13d, eax
        jg nsider_LBB22_31
        jmp nsider_LBB22_32
nsider_LBB22_17:
        mov eax, dword[rbx + 4]
        cmp r12d, eax
        jl nsider_LBB22_31
        add eax, 43
        cmp r12d, eax
        jg nsider_LBB22_31
        mov eax, dword[rbx + 8]
        cmp r13d, eax
        jl nsider_LBB22_31
        add eax, 48
        cmp r13d, eax
        jg nsider_LBB22_31
        mov ecx, dword[GLOBAL_FLAGCOLOR]
        push 10
        pop rdi
        mov esi, 510
        lea rdx, [nsider_L_str_3]
        call DrawText
        lea r10, [CollideVerts]
        mov r8, qword[rbp - 48]
        mov eax, dword[CurrentCheck]
        mov dword[GLOBAL_CHECKPOINT], eax
        mov eax, dword[rbx + 8]
        mov dword[SPAWN_Y], eax
        mov ecx, dword[HeroSides]
        mov eax, dword[rbx]
nsider_LBB22_22:
        cmp eax, 1
        jne nsider_LBB22_31
        mov edx, dword[rbx + 4]
        cmp r12d, edx
        jl nsider_LBB22_31
        lea eax, [rdx + 43]
        cmp r12d, eax
        jg nsider_LBB22_31
        mov esi, dword[rbx + 8]
        mov eax, dword[HeroY]
        cmp r13d, esi
        jl nsider_LBB22_27
        lea edi, [rsi + 43]
        cmp r13d, edi
        jle nsider_LBB22_36
nsider_LBB22_27:
        sub esi, eax
        jle nsider_LBB22_31
        mov eax, dword[HeroFly]
        cmp esi, eax
        jge nsider_LBB22_31
        test eax, eax
        jle nsider_LBB22_31
        mov dword[HeroFly], esi
nsider_LBB22_31:
        inc r14
        jmp nsider_LBB22_5
nsider_LBB22_32:
        push -25
nsider_LBB22_33:
        pop r8
        jmp nsider_LBB22_48
nsider_LBB22_34:
        movsxd rsi, dword[HeroSides]
        lea rax, [DeltaH]
        mov ecx, 500
        sub ecx, dword[rax + 4*rsi - 12]
        cmp dword[HeroY], ecx
        jge nsider_LBB22_39
        mov r8d, dword[HeroFly]
        inc r8d
        jmp nsider_LBB22_48
nsider_LBB22_36:
        cmp esi, eax
        jle nsider_LBB22_43
        cmp dword[HeroFly], 0
        jns nsider_LBB22_45
nsider_LBB22_38:
        mov al, 1
        jmp nsider_LBB22_50
nsider_LBB22_39:
        and dword[HeroFly], 0
        xor eax, eax
        test sil, 1
        jne nsider_LBB22_41
        mov eax, 360
        xor edx, edx
        idiv esi
        cwd
        mov si, 2
        idiv si
        cwde
nsider_LBB22_41:
        mov dword[HeroAngle], eax
        mov dword[HeroY], ecx
        cmp byte[Key], 32
        jne nsider_LBB22_49
        push -13
        jmp nsider_LBB22_33
nsider_LBB22_43:
        add edx, 6
        mov al, 1
        cmp dword[HeroX], edx
        jle nsider_LBB22_50
        cmp dword[HeroFly], 0
        js nsider_LBB22_50
nsider_LBB22_45:
        xor r8d, r8d
        mov eax, 0
        test cl, 1
        jne nsider_LBB22_47
        mov eax, 360
        xor edx, edx
        idiv ecx
        cwd
        mov di, 2
        idiv di
        cwde
nsider_LBB22_47:
        mov dword[HeroAngle], eax
        movsxd rax, ecx
        lea rcx, [DeltaH]
        sub esi, dword[rcx + 4*rax - 12]
        cmp byte[Key], 32
        mov dword[HeroY], esi
        push -13
        pop rax
        cmove r8d, eax
nsider_LBB22_48:
        mov dword[HeroFly], r8d
nsider_LBB22_49:
        xor eax, eax
nsider_LBB22_50:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
MainMenu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov cl, byte[Key]
        cmp cl, 27
        jne nsider_LBB23_2
        or dword[GAME_TYPE], -1
nsider_LBB23_2:
        mov eax, dword[MENU_SELECTED]
        mov dl, byte[Arrow]
        cmp eax, 11
        jne nsider_LBB23_5
        cmp cl, 32
        sete sil
        cmp dl, 28
        sete dil
        or dil, sil
        cmp dil, 1
        jne nsider_LBB23_5
        or dword[GAME_TYPE], -1
nsider_LBB23_5:
        cmp cl, 115
        sete sil
        cmp dl, 80
        sete dil
        or dil, sil
        movzx esi, dil
        add eax, esi
        cmp cl, 119
        sete dil
        cmp dl, 72
        sete r8b
        or r8b, dil
        movzx edi, r8b
        sub eax, edi
        or dil, sil
        cmp dil, 1
        jne nsider_LBB23_7
        mov dword[MENU_SELECTED], eax
nsider_LBB23_7:
        test eax, eax
        js nsider_LBB23_12
        cmp eax, 12
        jb nsider_LBB23_13
        and dword[MENU_SELECTED], 0
nsider_LBB23_10:
        cmp cl, 32
        sete al
        cmp dl, 28
        sete cl
        or cl, al
        xor eax, eax
        cmp cl, 1
        jne nsider_LBB23_79
        mov dword[GAME_TYPE], 1
        and dword[GLOBAL_CHECKPOINT], 0
        jmp nsider_LBB23_111
nsider_LBB23_12:
        mov dword[MENU_SELECTED], 11
        push 11
nsider_LBB23_66:
        pop rax
        jmp nsider_LBB23_80
nsider_LBB23_13:
        cmp eax, 8
        je nsider_LBB23_40
        cmp eax, 1
        je nsider_LBB23_34
        cmp eax, 2
        je nsider_LBB23_19
        cmp eax, 3
        je nsider_LBB23_28
        cmp eax, 7
        je nsider_LBB23_22
        test eax, eax
        je nsider_LBB23_10
        jmp nsider_LBB23_52
nsider_LBB23_19:
        cmp cl, 97
        sete al
        cmp dl, 75
        sete sil
        or sil, al
        mov eax, dword[COLOR_INDEX]
        test eax, eax
        setg dil
        and dil, sil
        movzx esi, dil
        sub eax, esi
        cmp cl, 100
        sete cl
        cmp dl, 77
        sete dl
        or dl, cl
        cmp eax, 6
        setl cl
        and cl, dl
        movzx ecx, cl
        add eax, ecx
        or cl, sil
        cmp cl, 1
        jne nsider_LBB23_21
        mov dword[COLOR_INDEX], eax
nsider_LBB23_21:
        cdqe
        imul rax, rax, 20
        lea rcx, [RAINBOW_TABLE]
        mov edx, dword[rax + rcx]
        mov dword[HeroColor], edx
        mov edx, dword[rax + rcx + 4]
        mov dword[GLOBAL_BLOCKCOLOR], edx
        mov edx, dword[rax + rcx + 8]
        mov dword[GLOBAL_BATUTCOLOR], edx
        mov edx, dword[rax + rcx + 12]
        mov dword[GLOBAL_PITCOLOR], edx
        mov eax, dword[rax + rcx + 16]
        mov dword[GLOBAL_FLAGCOLOR], eax
        push 2
        jmp nsider_LBB23_78
nsider_LBB23_22:
        push 7
        pop rax
        cmp cl, 97
        je nsider_LBB23_26
        cmp cl, 100
        je nsider_LBB23_26
        cmp dl, 75
        je nsider_LBB23_26
        cmp dl, 77
        jne nsider_LBB23_79
nsider_LBB23_26:
        cmp dword[SAVE_FOLDER_TYPE], 0
        je nsider_LBB23_67
        and dword[SAVE_FOLDER_TYPE], 0
        jmp nsider_LBB23_79
nsider_LBB23_28:
        push 3
        pop rax
        cmp cl, 97
        je nsider_LBB23_32
        cmp cl, 100
        je nsider_LBB23_32
        cmp dl, 75
        je nsider_LBB23_32
        cmp dl, 77
        jne nsider_LBB23_79
nsider_LBB23_32:
        cmp dword[GLOBAL_BACKGROUNDCOLOR], 0
        je nsider_LBB23_68
        and dword[GLOBAL_BACKGROUNDCOLOR], 0
        mov dword[GLOBAL_FRONTCOLOR], 16777215
        jmp nsider_LBB23_79
nsider_LBB23_34:
        cmp cl, 97
        sete al
        cmp dl, 75
        sete dil
        or dil, al
        mov esi, dword[CURRENT_LEVEL]
        test esi, esi
        setg al
        and al, dil
        cmp al, 1
        jne nsider_LBB23_36
        dec esi
        mov dword[CURRENT_LEVEL], esi
nsider_LBB23_36:
        cmp cl, 100
        sete al
        cmp dl, 77
        sete cl
        or cl, al
        cmp cl, 1
        jne nsider_LBB23_39
        cmp esi, dword[MAX_LEVEL]
        jge nsider_LBB23_39
        inc esi
        mov dword[CURRENT_LEVEL], esi
nsider_LBB23_39:
        push 1
        pop rax
        movsxd rcx, esi
        imul rcx, rcx, 12
        lea rdx, [LevelProps]
        mov ecx, dword[rcx + rdx + 8]
        mov dword[HeroSides], ecx
        jmp nsider_LBB23_79
nsider_LBB23_40:
        cmp cl, 97
        je nsider_LBB23_45
        cmp cl, 100
        je nsider_LBB23_45
        cmp dl, 75
        je nsider_LBB23_45
        cmp dl, 77
        je nsider_LBB23_45
        push 8
        jmp nsider_LBB23_78
nsider_LBB23_45:
        lea rax, [BufferDraw]
        mov ecx, dword[GLOBAL_BACKGROUNDCOLOR]
        xor edx, edx
nsider_LBB23_46:
        cmp rdx, 600
        je nsider_LBB23_51
        xor esi, esi
nsider_LBB23_48:
        cmp rsi, 600
        je nsider_LBB23_50
        mov dword[rax + 4*rsi], ecx
        inc rsi
        jmp nsider_LBB23_48
nsider_LBB23_50:
        inc rdx
        add rax, 2400
        jmp nsider_LBB23_46
nsider_LBB23_51:
        call Update
        xor eax, eax
        cmp dword[DRAW_TECH], 0
        sete al
        mov dword[DRAW_TECH], eax
        call Update
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_52:
        cmp eax, 4
        je nsider_LBB23_56
        cmp eax, 9
        jne nsider_LBB23_62
        mov al, byte[Key]
        cmp al, 97
        sete cl
        mov dl, byte[Arrow]
        cmp dl, 75
        sete sil
        or sil, cl
        mov ecx, dword[Max_Speed]
        cmp ecx, 2
        setge dil
        and dil, sil
        movzx esi, dil
        sub ecx, esi
        cmp al, 100
        sete al
        cmp dl, 77
        sete dil
        or dil, al
        cmp ecx, 14
        setl dl
        and dl, dil
        or sil, dl
        push 9
        pop rax
        je nsider_LBB23_79
        movzx edx, dl
        add ecx, edx
        mov dword[Max_Speed], ecx
        jmp nsider_LBB23_79
nsider_LBB23_56:
        cmp byte[Key], 32
        je nsider_LBB23_59
        cmp byte[Arrow], 28
        je nsider_LBB23_59
        push 4
        jmp nsider_LBB23_78
nsider_LBB23_59:
        cmp dword[SAVE_FOLDER_TYPE], 0
        lea rax, [nsider_L_str_70]
        lea rdi, [nsider_L_str_69]
        cmove rdi, rax
        lea r14, [profile]
        mov edx, 10830
        mov rsi, r14
        call load_bounded
        lea rbx, [nsider_L_str_67]
        cmp rax, 10830
        jne nsider_LBB23_61
        cmp byte[profile], 78
        setne dl
        mov ecx, dword[profile+1]
        cmp ecx, 7
        setae sil
        mov eax, dword[profile+13]
        cmp eax, 2
        setae dil
        or dil, sil
        or dil, dl
        mov sil, byte[profile+17]
        lea edx, [rsi - 11]
        cmp dl, -8
        setb dl
        or dl, dil
        je nsider_LBB23_113
nsider_LBB23_61:
        mov rdi, rbx
        call profile_message
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_62:
        mov cl, byte[Key]
        cmp eax, 5
        jne nsider_LBB23_73
        cmp cl, 32
        je nsider_LBB23_69
        cmp byte[Arrow], 28
        je nsider_LBB23_69
        push 5
        jmp nsider_LBB23_66
nsider_LBB23_67:
        mov dword[SAVE_FOLDER_TYPE], 1
        jmp nsider_LBB23_79
nsider_LBB23_68:
        mov dword[GLOBAL_BACKGROUNDCOLOR], 16777215
        and dword[GLOBAL_FRONTCOLOR], 0
        jmp nsider_LBB23_79
nsider_LBB23_69:
        mov byte[profile], 78
        mov eax, dword[COLOR_INDEX]
        mov dword[profile+1], eax
        mov eax, dword[GLOBAL_BACKGROUNDCOLOR]
        mov dword[profile+5], eax
        mov eax, dword[GLOBAL_FRONTCOLOR]
        mov dword[profile+9], eax
        mov eax, dword[DRAW_TECH]
        mov dword[profile+13], eax
        mov al, byte[MAX_LEVEL]
        mov byte[profile+17], al
        lea rbx, [profile+22]
        lea r14, [LevelProps+8]
        xor r15d, r15d
        lea r12, [Levels]
nsider_LBB23_70:
        cmp r15, 24
        je nsider_LBB23_72
        mov eax, dword[r14]
        mov dword[rbx - 4], eax
        mov rsi, qword[r15 + r12]
        mov edx, 3600
        mov rdi, rbx
        call memcpy
        add r15, 8
        add rbx, 3604
        add r14, 12
        jmp nsider_LBB23_70
nsider_LBB23_72:
        cmp dword[SAVE_FOLDER_TYPE], 0
        lea rax, [nsider_L_str_70]
        lea rdi, [nsider_L_str_69]
        cmove rdi, rax
        lea rsi, [profile]
        mov edx, 10830
        call replace_file
        test rax, rax
        lea rax, [nsider_L_str_71]
        lea rdi, [nsider_L_str_72]
        cmovs rdi, rax
        call profile_message
        mov eax, dword[MENU_SELECTED]
        mov cl, byte[Key]
nsider_LBB23_73:
        cmp eax, 6
        jne nsider_LBB23_80
        push 6
        pop rax
        cmp cl, 32
        je nsider_LBB23_76
        cmp byte[Arrow], 28
        jne nsider_LBB23_80
nsider_LBB23_76:
        cmp dword[CURRENT_LEVEL], 3
        jl nsider_LBB23_112
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_4]
        mov edi, 300
        mov esi, 300
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_5]
        push 30
        pop rdi
        mov esi, 320
        call DrawText
        call Update
        mov edi, 200
        call _ksys_delay
        mov dword[MENU_SELECTED], 1
        push 1
nsider_LBB23_78:
        pop rax
nsider_LBB23_79:
        mov cl, byte[Key]
nsider_LBB23_80:
        cmp cl, 102
        jne nsider_LBB23_83
        cmp dword[CURRENT_LEVEL], 2
        jg nsider_LBB23_83
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
nsider_LBB23_83:
        cmp eax, 10
        jne nsider_LBB23_87
        cmp cl, 32
        je nsider_LBB23_86
        cmp byte[Arrow], 28
        jne nsider_LBB23_87
nsider_LBB23_86:
        mov dword[GAME_TYPE], 2
nsider_LBB23_87:
        mov edx, dword[GLOBAL_FRONTCOLOR]
        push 60
        pop rdi
        push 100
        pop rbx
        mov esi, ebx
        call DrawTitle
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_6]
        mov edi, ebx
        mov esi, 300
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_7]
        mov edi, ebx
        mov esi, 320
        call DrawText
        mov edi, dword[CURRENT_LEVEL]
        lea r14, [NUMBER]
        mov rsi, r14
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 345
        mov esi, 320
        mov rdx, r14
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_8]
        mov edi, ebx
        mov esi, 340
        call DrawText
        movsxd rax, dword[COLOR_INDEX]
        imul rax, rax, 7
        lea rdx, [RAINBOW_NAME]
        add rdx, rax
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 330
        mov esi, 340
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_9]
        mov edi, ebx
        mov esi, 360
        call DrawText
        cmp dword[GLOBAL_BACKGROUNDCOLOR], 0
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rax, [nsider_L_str_10]
        lea rdx, [nsider_L_str_11]
        cmove rdx, rax
        mov edi, 430
        mov esi, 360
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_12]
        mov edi, ebx
        mov esi, 400
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_13]
        mov edi, ebx
        mov esi, 420
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_14]
        mov edi, ebx
        mov esi, 440
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_15]
        mov edi, ebx
        mov esi, 460
        call DrawText
        cmp dword[SAVE_FOLDER_TYPE], 0
        lea rax, [nsider_L_str_16]
        lea rdx, [nsider_L_str_17]
        cmove rdx, rax
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 400
        mov esi, 460
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_18]
        mov edi, ebx
        mov esi, 480
        call DrawText
        cmp dword[DRAW_TECH], 0
        lea rax, [nsider_L_str_19]
        lea rdx, [nsider_L_str_20]
        cmove rdx, rax
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 450
        mov esi, 480
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_21]
        mov edi, ebx
        mov esi, 500
        call DrawText
        mov edi, dword[Max_Speed]
        mov rsi, r14
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 300
        mov esi, 500
        mov rdx, r14
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_22]
        mov edi, ebx
        mov esi, 520
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_23]
        mov edi, ebx
        mov esi, 540
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_24]
        push 20
        pop rdi
        mov esi, 580
        call DrawText
        mov eax, dword[MENU_SELECTED]
        test eax, eax
        jne nsider_LBB23_89
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_6]
        push 100
        pop rdi
        mov esi, 300
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_89:
        cmp eax, 1
        jne nsider_LBB23_91
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_7]
        push 100
        pop rdi
        mov esi, 320
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_91:
        cmp eax, 2
        jne nsider_LBB23_93
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_8]
        push 100
        pop rdi
        mov esi, 340
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_93:
        cmp eax, 3
        jne nsider_LBB23_95
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_9]
        push 100
        pop rdi
        mov esi, 360
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_95:
        cmp eax, 4
        jne nsider_LBB23_97
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_12]
        push 100
        pop rdi
        mov esi, 400
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_97:
        cmp eax, 5
        jne nsider_LBB23_99
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_13]
        push 100
        pop rdi
        mov esi, 420
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_99:
        cmp eax, 6
        jne nsider_LBB23_101
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_14]
        push 100
        pop rdi
        mov esi, 440
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_101:
        cmp eax, 7
        jne nsider_LBB23_103
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_15]
        push 100
        pop rdi
        mov esi, 460
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_103:
        cmp eax, 8
        jne nsider_LBB23_105
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_18]
        push 100
        pop rdi
        mov esi, 480
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_105:
        cmp eax, 9
        jne nsider_LBB23_107
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_21]
        push 100
        pop rdi
        mov esi, 500
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_107:
        cmp eax, 10
        jne nsider_LBB23_109
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_22]
        push 100
        pop rdi
        mov esi, 520
        call DrawText
        mov eax, dword[MENU_SELECTED]
nsider_LBB23_109:
        cmp eax, 11
        jne nsider_LBB23_111
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_23]
        push 100
        pop rdi
        mov esi, 540
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawText
nsider_LBB23_111:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nsider_LBB23_112:
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
        jmp nsider_LBB23_80
nsider_LBB23_113:
        mov edx, ecx
        movzx esi, sil
        xor edi, edi
        push 22
        pop r8
        mov r9, r14
nsider_LBB23_114:
        cmp rdi, 3
        je nsider_LBB23_120
        imul r10, rdi, 3604
        mov r10d, dword[r10 + r14 + 18]
        add r10d, -11
        cmp r10d, -8
        jb nsider_LBB23_61
        mov r10, r8
nsider_LBB23_117:
        cmp r10, 3622
        je nsider_LBB23_119
        cmp byte[r9 + r10], 5
        lea r10, [r10 + 1]
        jbe nsider_LBB23_117
        jmp nsider_LBB23_61
nsider_LBB23_119:
        inc rdi
        add r9, 3604
        jmp nsider_LBB23_114
nsider_LBB23_120:
        mov dword[COLOR_INDEX], ecx
        mov ecx, dword[profile+5]
        mov dword[GLOBAL_BACKGROUNDCOLOR], ecx
        mov ecx, dword[profile+9]
        mov dword[GLOBAL_FRONTCOLOR], ecx
        mov dword[DRAW_TECH], eax
        mov dword[MAX_LEVEL], esi
        mov dword[CURRENT_LEVEL], esi
        mov eax, esi
        imul rax, rax, 12
        lea rcx, [LevelProps]
        mov eax, dword[rax + rcx + 8]
        mov dword[HeroSides], eax
        imul rax, rdx, 20
        lea rcx, [RAINBOW_TABLE]
        mov edx, dword[rax + rcx]
        mov dword[HeroColor], edx
        mov edx, dword[rax + rcx + 4]
        mov dword[GLOBAL_BLOCKCOLOR], edx
        mov edx, dword[rax + rcx + 8]
        mov dword[GLOBAL_BATUTCOLOR], edx
        mov edx, dword[rax + rcx + 12]
        mov dword[GLOBAL_PITCOLOR], edx
        mov eax, dword[rax + rcx + 16]
        mov dword[GLOBAL_FLAGCOLOR], eax
        lea r15, [LevelProps+8]
        lea r14, [profile+22]
        xor r12d, r12d
        lea rbx, [nsider_L_str_68]
        lea r13, [Levels]
nsider_LBB23_121:
        cmp r12, 24
        je nsider_LBB23_61
        mov eax, dword[r14 - 4]
        mov dword[r15], eax
        mov rdi, qword[r12 + r13]
        mov edx, 3600
        mov rsi, r14
        call memcpy
        add r12, 8
        add r15, 12
        add r14, 3604
        jmp nsider_LBB23_121
GamePlay:
        push rbp
        mov rbp, rsp
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        xor edi, edi
        mov esi, 500
        mov edx, 800
        mov ecx, 500
        call DrawLine
        movsxd rax, dword[Objects]
        test rax, rax
        je nsider_LBB24_2
        lea rcx, [DataBase]
        imul rax, rax, 12
        cmp dword[rax + rcx - 8], 560
        jg nsider_LBB24_3
nsider_LBB24_2:
        mov edi, dword[CURRENT_LEVEL]
        call ReadLevel
nsider_LBB24_3:
        mov al, byte[HeroIsDead]
        test al, al
        je nsider_LBB24_4
        and dword[GLOBAL_SPEED], 0
        and dword[DeltaSpeed], 0
        and dword[TO_NEXT_LEVEL], 0
        inc al
        mov byte[HeroIsDead], al
        mov esi, dword[HeroY]
        movsx edx, al
        mov ecx, dword[HeroColor]
        push 125
        pop rdi
        call DrawPew
        cmp byte[HeroIsDead], 101
        jl nsider_LBB24_26
        movsxd rax, dword[CURRENT_LEVEL]
        and dword[Objects], 0
        mov ecx, dword[GLOBAL_CHECKPOINT]
        imul rax, rax, 12
        lea rdx, [LevelProps]
        mov dword[rax + rdx], ecx
        test ecx, ecx
        je nsider_LBB24_20
        and dword[isRestart], 0
        mov eax, dword[SPAWN_Y]
        movsxd rcx, dword[HeroSides]
        lea rdx, [DeltaH]
        sub eax, dword[rdx + 4*rcx - 12]
        add eax, 41
        mov dword[HeroY], eax
        cmp rcx, 8
        jl nsider_LBB24_23
        add eax, -22
        mov dword[HeroY], eax
        jmp nsider_LBB24_23
nsider_LBB24_4:
        cmp dword[isRestart], 1
        jne nsider_LBB24_6
        mov eax, dword[HeroAngle]
        add eax, 10
        mov ecx, 360
        cdq
        idiv ecx
        mov dword[HeroAngle], edx
        call CheckCollision
        mov byte[HeroIsDead], al
        mov esi, dword[HeroY]
        add esi, dword[HeroFly]
        mov dword[HeroY], esi
        lea rax, [HeroColor]
        jmp nsider_LBB24_7
nsider_LBB24_6:
        lea rax, [GLOBAL_FRONTCOLOR]
        mov esi, dword[HeroY]
nsider_LBB24_7:
        mov edx, dword[HeroSides]
        mov ecx, dword[HeroAngle]
        mov r8d, dword[rax]
        push 125
        pop rdi
        call DrawHero
        mov eax, dword[TO_NEXT_LEVEL]
        test eax, eax
        jle nsider_LBB24_26
        mov edi, 600
        sub edi, eax
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_25]
        mov esi, 300
        call DrawText
        mov eax, dword[TO_NEXT_LEVEL]
        cmp eax, 499
        jg nsider_LBB24_10
        add eax, 2
        mov dword[TO_NEXT_LEVEL], eax
        jmp nsider_LBB24_26
nsider_LBB24_20:
        mov dword[isRestart], 1
        mov dword[HeroY], 100
        mov ecx, dword[HeroSides]
nsider_LBB24_23:
        mov byte[HeroIsDead], 0
        and dword[HeroFly], 0
        test cl, 1
        jne nsider_LBB24_25
        add ecx, ecx
        mov eax, 360
        xor edx, edx
        idiv ecx
        mov dword[HeroAngle], eax
        jmp nsider_LBB24_26
nsider_LBB24_25:
        and dword[HeroAngle], 0
        jmp nsider_LBB24_26
nsider_LBB24_10:
        cmp byte[Key], 32
        sete cl
        cmp byte[Arrow], 28
        sete dl
        cmp eax, 504
        ja nsider_LBB24_15
        or cl, dl
        je nsider_LBB24_15
        mov ecx, dword[CURRENT_LEVEL]
        lea eax, [rcx + 1]
        mov dword[CURRENT_LEVEL], eax
        mov dword[HeroSides], eax
        cmp ecx, dword[MAX_LEVEL]
        jl nsider_LBB24_14
        mov dword[MAX_LEVEL], eax
nsider_LBB24_14:
        and dword[GLOBAL_CHECKPOINT], 0
        mov ecx, 507
        jmp nsider_LBB24_17
nsider_LBB24_15:
        cmp eax, 505
        jb nsider_LBB24_26
        lea edx, [rax + 2]
        xor ecx, ecx
        cmp eax, 999
        cmovb ecx, edx
nsider_LBB24_17:
        mov dword[TO_NEXT_LEVEL], ecx
nsider_LBB24_26:
        mov dl, byte[Key]
        cmp dl, 102
        sete cl
        mov eax, dword[CURRENT_LEVEL]
        cmp eax, 3
        setl sil
        and sil, cl
        push 1
        pop rcx
        cmp sil, 1
        jne nsider_LBB24_31
        and dword[Objects], 0
        xor esi, esi
        lea rdi, [LevelProps]
nsider_LBB24_28:
        cmp rsi, 132
        je nsider_LBB24_30
        and dword[rsi + rdi], 0
        add rsi, 12
        jmp nsider_LBB24_28
nsider_LBB24_30:
        mov dword[isRestart], ecx
        mov byte[HeroIsDead], 0
        and dword[TO_NEXT_LEVEL], 0
        mov dword[HeroY], 100
        mov dword[HeroFly], ecx
        mov dword[GAME_TYPE], 3
        mov dword[Panel], ecx
nsider_LBB24_31:
        cmp dl, 27
        jne nsider_LBB24_38
        and dword[GLOBAL_CHECKPOINT], 0
        and dword[Objects], 0
        xor edx, edx
        lea rsi, [LevelProps]
nsider_LBB24_33:
        cmp rdx, 132
        je nsider_LBB24_35
        and dword[rdx + rsi], 0
        add rdx, 12
        jmp nsider_LBB24_33
nsider_LBB24_35:
        and dword[TO_NEXT_LEVEL], 0
        mov dword[isRestart], ecx
        mov byte[HeroIsDead], 0
        mov dword[HeroY], 100
        mov dword[HeroFly], ecx
        cmp eax, 2
        jg nsider_LBB24_37
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
        mov byte[Key], 32
        jmp nsider_LBB24_38
nsider_LBB24_37:
        and dword[GAME_TYPE], 0
nsider_LBB24_38:
        pop rbp
        ret
ShowHelp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_26]
        push 5
        pop rbx
        push 10
        pop rsi
        mov edi, ebx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_27]
        push 30
        pop rsi
        mov edi, ebx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_28]
        push 50
        pop rsi
        mov edi, ebx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_29]
        push 70
        pop rsi
        mov edi, ebx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_30]
        push 90
        pop rsi
        mov edi, ebx
        call DrawText
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_31]
        mov edi, ebx
        mov esi, 130
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_32]
        mov edi, ebx
        mov esi, 150
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_33]
        mov edi, ebx
        mov esi, 170
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_34]
        mov edi, ebx
        mov esi, 190
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_35]
        mov edi, ebx
        mov esi, 210
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_36]
        mov edi, ebx
        mov esi, 230
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_37]
        mov edi, ebx
        mov esi, 250
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_38]
        mov edi, ebx
        mov esi, 270
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_39]
        mov edi, ebx
        mov esi, 290
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_40]
        mov edi, ebx
        mov esi, 310
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_41]
        mov edi, ebx
        mov esi, 330
        call DrawText
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_42]
        mov edi, ebx
        mov esi, 370
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_43]
        mov edi, ebx
        mov esi, 390
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_44]
        mov edi, ebx
        mov esi, 410
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_45]
        mov edi, ebx
        mov esi, 430
        call DrawText
        mov al, byte[Key]
        cmp al, 102
        jne nsider_LBB25_3
        cmp dword[CURRENT_LEVEL], 2
        jg nsider_LBB25_3
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
        jmp nsider_LBB25_5
nsider_LBB25_3:
        cmp al, 27
        jne nsider_LBB25_5
        and dword[GAME_TYPE], 0
nsider_LBB25_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
LevelEditor:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov eax, dword[Panel]
        test eax, eax
        jne nsider_LBB26_16
        mov cl, byte[Key]
        cmp cl, 100
        sete al
        mov dl, byte[Arrow]
        cmp dl, 77
        sete sil
        or sil, al
        mov eax, dword[Tile_X]
        cmp eax, 399
        setl dil
        and dil, sil
        movzx esi, dil
        add eax, esi
        cmp cl, 97
        sete dil
        cmp dl, 75
        sete r8b
        or r8b, dil
        test eax, eax
        setg dil
        and dil, r8b
        movzx edi, dil
        sub eax, edi
        or dil, sil
        cmp dil, 1
        jne nsider_LBB26_3
        mov dword[Tile_X], eax
nsider_LBB26_3:
        cmp cl, 115
        sete sil
        cmp dl, 80
        sete dil
        or dil, sil
        mov esi, dword[Tile_Y]
        cmp esi, 8
        setl r8b
        and r8b, dil
        movzx edi, r8b
        add esi, edi
        cmp cl, 119
        sete r8b
        cmp dl, 72
        sete r9b
        or r9b, r8b
        test esi, esi
        setg r8b
        and r8b, r9b
        movzx r8d, r8b
        sub esi, r8d
        or r8b, dil
        cmp r8b, 1
        jne nsider_LBB26_5
        mov dword[Tile_Y], esi
nsider_LBB26_5:
        cmp cl, 32
        sete cl
        cmp dl, 28
        sete dl
        or dl, cl
        cmp dl, 1
        jne nsider_LBB26_15
        mov edx, dword[Tile_Type]
        cmp edx, 5
        jne nsider_LBB26_12
        xor eax, eax
        lea rdx, [Levels]
nsider_LBB26_8:
        movsxd rcx, dword[CURRENT_LEVEL]
        mov rcx, qword[rdx + 8*rcx]
        cmp rax, 400
        je nsider_LBB26_13
        cmp byte[rcx + rax], 5
        jne nsider_LBB26_11
        mov byte[rcx + rax], 0
nsider_LBB26_11:
        inc rax
        jmp nsider_LBB26_8
nsider_LBB26_12:
        movsxd rdi, dword[CURRENT_LEVEL]
        lea r8, [Levels]
        imul ecx, esi, 400
        movsxd rcx, ecx
        add rcx, qword[r8 + 8*rdi]
        jmp nsider_LBB26_14
nsider_LBB26_13:
        mov dl, 5
        mov eax, dword[Tile_X]
nsider_LBB26_14:
        cdqe
        mov byte[rcx + rax], dl
nsider_LBB26_15:
        mov eax, dword[Panel]
nsider_LBB26_16:
        mov cl, byte[Key]
        cmp eax, 2
        je nsider_LBB26_20
        cmp eax, 1
        jne nsider_LBB26_71
        cmp cl, 115
        sete al
        mov dl, byte[Arrow]
        cmp dl, 80
        sete sil
        or sil, al
        mov eax, dword[Tile_Type]
        cmp eax, 5
        setl dil
        and dil, sil
        movzx esi, dil
        add eax, esi
        cmp cl, 119
        sete dil
        cmp dl, 72
        sete r8b
        or r8b, dil
        test eax, eax
        setg dl
        and dl, r8b
        or sil, dl
        je nsider_LBB26_71
        movzx edx, dl
        sub eax, edx
        mov dword[Tile_Type], eax
        jmp nsider_LBB26_71
nsider_LBB26_20:
        cmp cl, 115
        sete al
        mov sil, byte[Arrow]
        cmp sil, 80
        sete dl
        or dl, al
        mov edi, dword[Q_SELECTED]
        cmp edi, 5
        setl al
        and al, dl
        movzx eax, al
        add edi, eax
        cmp cl, 119
        sete dl
        cmp sil, 72
        sete r8b
        or r8b, dl
        test edi, edi
        setg dl
        and dl, r8b
        movzx edx, dl
        sub edi, edx
        or dl, al
        cmp dl, 1
        jne nsider_LBB26_22
        mov dword[Q_SELECTED], edi
nsider_LBB26_22:
        cmp cl, 32
        sete al
        cmp sil, 28
        sete r8b
        or r8b, al
        cmp r8b, 1
        jne nsider_LBB26_34
        test edi, edi
        jne nsider_LBB26_34
        mov dword[GAME_TYPE], 1
        movsxd rdx, dword[GLOBAL_CHECKPOINT]
        test rdx, rdx
        jle nsider_LBB26_29
        movsxd r10, dword[CURRENT_LEVEL]
        lea r9, [Levels]
        mov rax, rdx
        add rax, qword[r9 + 8*r10]
        mov r11d, -154
        mov r9d, -132
        xor ebx, ebx
nsider_LBB26_26:
        cmp rbx, 3600
        je nsider_LBB26_30
        cmp byte[rax + rbx], 4
        je nsider_LBB26_31
        add r11d, -43
        add r9d, -43
        add rbx, 400
        jmp nsider_LBB26_26
nsider_LBB26_29:
        xor edi, edi
        jmp nsider_LBB26_45
nsider_LBB26_30:
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_46]
        push 100
        pop rdi
        mov esi, 300
        call DrawText
        call Update
        mov edi, 200
        call _ksys_delay
        mov dword[GAME_TYPE], 3
        mov dword[Panel], 1
        jmp nsider_LBB26_123
nsider_LBB26_31:
        movsxd rbx, dword[HeroSides]
        lea r14, [DeltaH]
        xor eax, eax
        xor r15d, r15d
        sub r15d, dword[r14 + 4*rbx - 12]
        mov r14d, r15d
        sub r14d, r11d
        mov dword[SPAWN_Y], r14d
        and dword[Objects], 0
        imul r10, r10, 12
        and dword[isRestart], 0
        lea r11, [LevelProps]
        and dword[HeroFly], 0
        mov dword[r10 + r11], edx
        sub r15d, r9d
        cmp rbx, 8
        mov byte[HeroIsDead], 0
        cmovl r15d, r14d
        mov dword[HeroY], r15d
        test bl, 1
        jne nsider_LBB26_33
        add ebx, ebx
        mov eax, 360
        xor edx, edx
        idiv ebx
nsider_LBB26_33:
        mov dword[HeroAngle], eax
nsider_LBB26_34:
        cmp edi, 1
        jne nsider_LBB26_37
        cmp cl, 100
        sete al
        cmp sil, 77
        sete dl
        or dl, al
        mov eax, dword[GLOBAL_CHECKPOINT]
        cmp eax, 399
        setl dil
        and dil, dl
        movzx edi, dil
        add eax, edi
        cmp cl, 97
        sete dl
        cmp sil, 75
        sete r8b
        or r8b, dl
        test eax, eax
        setg dl
        and dl, r8b
        or dil, dl
        push 1
        pop rdi
        je nsider_LBB26_45
        movzx edx, dl
        sub eax, edx
        mov dword[GLOBAL_CHECKPOINT], eax
        jmp nsider_LBB26_45
nsider_LBB26_37:
        cmp edi, 2
        setne al
        xor r8b, 1
        or r8b, al
        jne nsider_LBB26_45
        xor eax, eax
        lea rcx, [Levels]
        xor edx, edx
nsider_LBB26_39:
        cmp rdx, 9
        je nsider_LBB26_44
        xor esi, esi
nsider_LBB26_41:
        cmp rsi, 400
        je nsider_LBB26_43
        movsxd rdi, dword[CURRENT_LEVEL]
        mov rdi, qword[rcx + 8*rdi]
        add rdi, rax
        mov byte[rsi + rdi], 0
        inc rsi
        jmp nsider_LBB26_41
nsider_LBB26_43:
        inc rdx
        add rax, 400
        jmp nsider_LBB26_39
nsider_LBB26_44:
        mov cl, byte[Key]
        mov sil, byte[Arrow]
        mov edi, dword[Q_SELECTED]
nsider_LBB26_45:
        cmp cl, 32
        sete al
        cmp sil, 28
        sete dl
        or dl, al
        cmp dl, 1
        jne nsider_LBB26_60
        cmp edi, 3
        jne nsider_LBB26_60
        movups xmm0, dqword[nsider_L__const_SaveArray_intro+28]
        lea rsi, [rbp - 96]
        movups dqword[rsi + 28], xmm0
        movaps xmm0, dqword[nsider_L__const_SaveArray_intro+16]
        movaps dqword[rsi + 16], xmm0
        movaps xmm0, dqword[nsider_L__const_SaveArray_intro]
        movaps dqword[rsi], xmm0
        lea rbx, [SaveArray.output]
        push 43
        pop rdx
        mov rdi, rbx
        call memcpy
        movsxd rax, dword[CURRENT_LEVEL]
        lea rcx, [Levels]
        mov rax, qword[rcx + 8*rax]
        push 43
        pop rdx
        xor ecx, ecx
nsider_LBB26_48:
        mov esi, edx
        cmp rcx, 9
        je nsider_LBB26_57
        mov byte[rsi + rbx], 123
        xor esi, esi
nsider_LBB26_50:
        lea edi, [rdx + 1]
        test rsi, rsi
        je nsider_LBB26_53
        mov edi, edi
        cmp rsi, 400
        je nsider_LBB26_54
        add edx, 2
        mov byte[rdi + rbx], 44
        mov edi, edx
nsider_LBB26_53:
        mov dl, byte[rax + rsi]
        add dl, 48
        mov r8d, edi
        mov byte[r8 + rbx], dl
        inc rsi
        mov edx, edi
        jmp nsider_LBB26_50
nsider_LBB26_54:
        lea esi, [rdx + 2]
        mov byte[rdi + rbx], 125
        cmp rcx, 8
        je nsider_LBB26_56
        add edx, 3
        mov esi, esi
        mov byte[rsi + rbx], 44
        mov esi, edx
nsider_LBB26_56:
        mov edx, esi
        inc esi
        mov byte[rdx + rbx], 10
        inc rcx
        add rax, 400
        mov edx, esi
        jmp nsider_LBB26_48
nsider_LBB26_57:
        lea eax, [rdx + 1]
        mov byte[rsi + rbx], 125
        add edx, 2
        mov byte[rax + rbx], 59
        cmp dword[SAVE_FOLDER_TYPE], 0
        lea rax, [nsider_L_str_74]
        lea rdi, [nsider_L_str_73]
        cmove rdi, rax
        mov rsi, rbx
        call replace_file
        test rax, rax
        jns nsider_LBB26_59
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_71]
        push 100
        pop rdi
        mov esi, 300
        call DrawText
        call Update
        mov edi, 200
        call _ksys_delay
nsider_LBB26_59:
        mov edi, dword[Q_SELECTED]
        mov cl, byte[Key]
        mov sil, byte[Arrow]
nsider_LBB26_60:
        cmp edi, 4
        jne nsider_LBB26_68
        cmp cl, 97
        sete al
        cmp sil, 75
        sete dl
        or dl, al
        movsxd rax, dword[CURRENT_LEVEL]
        cmp dl, 1
        jne nsider_LBB26_64
        imul r8, rax, 12
        lea r9, [LevelProps]
        mov edx, dword[r8 + r9 + 8]
        cmp edx, 4
        jl nsider_LBB26_64
        add r8, r9
        add r8, 8
        dec edx
        mov dword[r8], edx
nsider_LBB26_64:
        cmp cl, 100
        sete dl
        cmp sil, 77
        sete r9b
        or r9b, dl
        imul rdx, rax, 12
        lea r8, [LevelProps]
        mov eax, dword[rdx + r8 + 8]
        cmp r9b, 1
        jne nsider_LBB26_67
        cmp eax, 9
        jg nsider_LBB26_67
        add rdx, r8
        add rdx, 8
        inc eax
        mov dword[rdx], eax
nsider_LBB26_67:
        mov dword[HeroSides], eax
nsider_LBB26_68:
        cmp cl, 32
        sete al
        cmp sil, 28
        sete dl
        cmp edi, 5
        jne nsider_LBB26_71
        or al, dl
        je nsider_LBB26_71
        and dword[GAME_TYPE], 0
nsider_LBB26_71:
        cmp cl, 101
        je nsider_LBB26_74
        movzx eax, cl
        cmp eax, 113
        jne nsider_LBB26_77
        push 2
        jmp nsider_LBB26_75
nsider_LBB26_74:
        push 1
nsider_LBB26_75:
        pop rax
        xor ecx, ecx
        cmp dword[Panel], 0
        cmove ecx, eax
        mov dword[Panel], ecx
nsider_LBB26_77:
        xor ebx, ebx
nsider_LBB26_78:
        cmp ebx, 473
        je nsider_LBB26_80
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        mov edi, ebx
        xor esi, esi
        mov edx, ebx
        mov ecx, 387
        call DrawLine
        add ebx, 43
        jmp nsider_LBB26_78
nsider_LBB26_80:
        xor ebx, ebx
nsider_LBB26_81:
        cmp ebx, 430
        je nsider_LBB26_83
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        xor edi, edi
        mov esi, ebx
        mov edx, 430
        mov ecx, ebx
        call DrawLine
        add ebx, 43
        jmp nsider_LBB26_81
nsider_LBB26_83:
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_47]
        push 10
        pop rsi
        mov edi, 450
        call DrawText
        mov edi, dword[Tile_X]
        lea rbx, [NUMBER]
        mov rsi, rbx
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_48]
        push 30
        pop r14
        mov edi, 450
        mov esi, r14d
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 470
        mov esi, r14d
        mov rdx, rbx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_49]
        mov edi, 530
        mov esi, r14d
        call DrawText
        mov edi, dword[Tile_Y]
        mov rsi, rbx
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 550
        mov esi, r14d
        mov rdx, rbx
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_50]
        mov edi, 570
        mov esi, r14d
        call DrawText
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        push 70
        pop rbx
        mov edi, 480
        mov esi, ebx
        mov edx, 530
        mov ecx, ebx
        call DrawLine
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        mov edi, 480
        mov esi, ebx
        mov edx, 480
        mov ecx, 370
        call DrawLine
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        mov edi, 530
        mov esi, ebx
        mov edx, 530
        mov ecx, 370
        call DrawLine
        push 120
        pop rbx
nsider_LBB26_84:
        cmp ebx, 420
        je nsider_LBB26_86
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        mov edi, 480
        mov esi, ebx
        mov edx, 530
        mov ecx, ebx
        call DrawLine
        add ebx, 50
        jmp nsider_LBB26_84
nsider_LBB26_86:
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        push 74
        pop rbx
        push 112
        pop r14
        mov edi, 484
        mov esi, ebx
        mov edx, 522
        mov ecx, r14d
        call DrawLine
        mov r8d, dword[GLOBAL_FRONTCOLOR]
        mov edi, 484
        mov esi, r14d
        mov edx, 522
        mov ecx, ebx
        call DrawLine
        mov edx, dword[GLOBAL_FRONTCOLOR]
        push 124
        pop rsi
        mov edi, 484
        call DrawBlock
        mov edx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 487
        mov esi, 174
        call DrawPit
        mov edx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 484
        mov esi, 224
        call DrawBatut
        mov edx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 488
        mov esi, 274
        call DrawFlag
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_51]
        mov edi, 494
        mov esi, 334
        call DrawText
        movsxd rax, dword[Tile_Type]
        imul rdx, rax, 11
        lea r14, [TILENAME]
        add rdx, r14
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 450
        mov esi, 400
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_52]
        push 10
        pop rbx
        mov edi, ebx
        mov esi, 410
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_53]
        mov edi, ebx
        mov esi, 450
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_54]
        mov edi, ebx
        mov esi, 470
        call DrawText
        mov edi, dword[GLOBAL_CHECKPOINT]
        lea r15, [NUMBER]
        mov rsi, r15
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 270
        mov esi, 470
        mov rdx, r15
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_55]
        mov edi, ebx
        mov esi, 490
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_56]
        mov edi, ebx
        mov esi, 510
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_57]
        mov edi, ebx
        mov esi, 530
        call DrawText
        movsxd rax, dword[CURRENT_LEVEL]
        imul rax, rax, 12
        lea rcx, [LevelProps]
        mov edi, dword[rax + rcx + 8]
        mov rsi, r15
        call IntToStr
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, 230
        mov esi, 530
        mov rdx, r15
        call DrawText
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_58]
        mov edi, ebx
        mov esi, 550
        call DrawText
        mov eax, dword[Panel]
        test eax, eax
        jne nsider_LBB26_88
        mov eax, dword[Tile_X]
        cdq
        idiv ebx
        imul edi, edx, 43
        mov r8d, dword[HeroColor]
        xor esi, esi
        mov edx, edi
        mov ecx, 400
        call DrawLine
        mov eax, dword[Tile_X]
        cdq
        idiv ebx
        imul edi, edx, 43
        add edi, 43
        mov r8d, dword[HeroColor]
        xor esi, esi
        mov edx, edi
        mov ecx, 400
        call DrawLine
        mov eax, dword[Tile_Y]
        cdq
        idiv ebx
        imul ecx, edx, 43
        mov r8d, dword[HeroColor]
        xor edi, edi
        mov esi, ecx
        mov edx, 440
        call DrawLine
        mov eax, dword[Tile_Y]
        cdq
        idiv ebx
        imul ecx, edx, 43
        add ecx, 43
        mov r8d, dword[HeroColor]
        xor edi, edi
        mov esi, ecx
        mov edx, 440
        call DrawLine
        mov eax, dword[Panel]
nsider_LBB26_88:
        cmp eax, 1
        jne nsider_LBB26_90
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_47]
        push 10
        pop rsi
        mov edi, 450
        call DrawText
        imul ecx, dword[Tile_Type], 50
        add ecx, 70
        mov r8d, dword[HeroColor]
        mov edi, 480
        mov esi, ecx
        mov edx, 530
        call DrawLine
        imul ecx, dword[Tile_Type], 50
        lea esi, [rcx + 70]
        add ecx, 120
        mov r8d, dword[HeroColor]
        mov edi, 480
        mov edx, 480
        call DrawLine
        imul ecx, dword[Tile_Type], 50
        add ecx, 120
        mov r8d, dword[HeroColor]
        mov edi, 480
        mov esi, ecx
        mov edx, 530
        call DrawLine
        imul ecx, dword[Tile_Type], 50
        lea esi, [rcx + 70]
        add ecx, 120
        mov r8d, dword[HeroColor]
        mov edi, 530
        mov edx, 530
        call DrawLine
        movsxd rax, dword[Tile_Type]
        imul rax, rax, 11
        add r14, rax
        mov ecx, dword[HeroColor]
        mov edi, 450
        mov esi, 400
        mov rdx, r14
        call DrawText
        mov eax, dword[Panel]
nsider_LBB26_90:
        cmp eax, 2
        jne nsider_LBB26_103
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_52]
        push 10
        pop rdi
        mov esi, 410
        call DrawText
        mov eax, dword[Q_SELECTED]
        test eax, eax
        jne nsider_LBB26_93
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_53]
        push 10
        pop rdi
        mov esi, 450
        call DrawText
        mov eax, dword[Q_SELECTED]
nsider_LBB26_93:
        cmp eax, 1
        jne nsider_LBB26_95
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_54]
        push 10
        pop rdi
        mov esi, 470
        call DrawText
        mov eax, dword[Q_SELECTED]
nsider_LBB26_95:
        cmp eax, 2
        jne nsider_LBB26_97
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_55]
        push 10
        pop rdi
        mov esi, 490
        call DrawText
        mov eax, dword[Q_SELECTED]
nsider_LBB26_97:
        cmp eax, 3
        jne nsider_LBB26_99
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_56]
        push 10
        pop rdi
        mov esi, 510
        call DrawText
        mov eax, dword[Q_SELECTED]
nsider_LBB26_99:
        cmp eax, 4
        jne nsider_LBB26_101
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_57]
        push 10
        pop rdi
        mov esi, 530
        call DrawText
        mov eax, dword[Q_SELECTED]
nsider_LBB26_101:
        cmp eax, 5
        jne nsider_LBB26_103
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_58]
        push 10
        pop rdi
        mov esi, 550
        call DrawText
nsider_LBB26_103:
        xor r13d, r13d
        lea rbx, [Levels]
        lea r14, [nsider_L_str_51]
nsider_LBB26_104:
        cmp r13, 10
        je nsider_LBB26_121
        imul r15d, r13d, 43
        mov qword[rbp - 48], r13
        xor r12d, r12d
nsider_LBB26_106:
        movsxd rax, dword[CURRENT_LEVEL]
        mov rsi, qword[rbx + 8*rax]
        cmp r12, 387
        je nsider_LBB26_116
        movsxd rcx, dword[Tile_X]
        mov eax, ecx
        cdq
        push 10
        pop rdi
        idiv edi
        movsxd rax, edx
        sub rcx, rax
        add rsi, rcx
        movzx eax, byte[r13 + rsi]
        cmp eax, 4
        je nsider_LBB26_114
        cmp eax, 2
        je nsider_LBB26_112
        cmp eax, 3
        je nsider_LBB26_113
        cmp eax, 1
        jne nsider_LBB26_115
        mov edx, dword[GLOBAL_BLOCKCOLOR]
        mov edi, r15d
        mov esi, r12d
        call DrawBlock
        jmp nsider_LBB26_115
nsider_LBB26_112:
        mov edx, dword[GLOBAL_PITCOLOR]
        mov edi, r15d
        mov esi, r12d
        call DrawPit
        jmp nsider_LBB26_115
nsider_LBB26_113:
        mov edx, dword[GLOBAL_BATUTCOLOR]
        mov edi, r15d
        mov esi, r12d
        call DrawBatut
        jmp nsider_LBB26_115
nsider_LBB26_114:
        mov edx, dword[GLOBAL_FLAGCOLOR]
        mov edi, r15d
        mov esi, r12d
        call DrawFlag
nsider_LBB26_115:
        add r12, 43
        add r13, 400
        jmp nsider_LBB26_106
nsider_LBB26_116:
        movsxd rax, dword[Tile_X]
        add rsi, rax
        cdq
        push 10
        pop rcx
        idiv ecx
        movsxd rax, edx
        sub rsi, rax
        mov r13, qword[rbp - 48]
        cmp byte[rsi + r13], 5
        jne nsider_LBB26_120
        add r15d, 10
        push 10
        pop r12
nsider_LBB26_118:
        cmp r12d, 397
        je nsider_LBB26_120
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        mov edi, r15d
        mov esi, r12d
        mov rdx, r14
        call DrawText
        add r12d, 43
        jmp nsider_LBB26_118
nsider_LBB26_120:
        inc r13
        jmp nsider_LBB26_104
nsider_LBB26_121:
        cmp byte[Key], 27
        jne nsider_LBB26_123
        and dword[GAME_TYPE], 0
nsider_LBB26_123:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
Authors:
        mov esi, dword[THE_END_COUNT]
        test esi, esi
        jle nsider_LBB27_2
        dec esi
        mov dword[THE_END_COUNT], esi
nsider_LBB27_2:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        add esi, 10
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_59]
        mov edi, 240
        call DrawText
        mov esi, dword[THE_END_COUNT]
        add esi, 40
        mov ecx, dword[HeroColor]
        lea rdx, [nsider_L_str_60]
        push 10
        pop rbx
        mov edi, ebx
        call DrawText
        mov esi, dword[THE_END_COUNT]
        add esi, 60
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_61]
        mov edi, ebx
        call DrawText
        mov esi, dword[THE_END_COUNT]
        add esi, 80
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_62]
        mov edi, ebx
        call DrawText
        mov esi, dword[THE_END_COUNT]
        add esi, 100
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_63]
        mov edi, ebx
        call DrawText
        mov esi, dword[THE_END_COUNT]
        add esi, 120
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_64]
        mov edi, ebx
        call DrawText
        mov esi, 170
        add esi, dword[THE_END_COUNT]
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_65]
        mov edi, ebx
        call DrawText
        mov esi, 190
        add esi, dword[THE_END_COUNT]
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        lea rdx, [nsider_L_str_66]
        mov edi, ebx
        call DrawText
        cmp byte[Key], 27
        lea rsp, [rsp + 8]
        pop rbx
        pop rbp
        jne nsider_LBB27_4
        and dword[GAME_TYPE], 0
        mov dword[THE_END_COUNT], 600
nsider_LBB27_4:
        ret
nsider_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call acquire_screen
        test rax, rax
        js nsider_LBB28_18
        mov rsi, rax
        movzx ecx, si
        mov dword[ScreenX], ecx
        shr rsi, 16
        mov dword[ScreenY], esi
        mov edi, 600
        cmp esi, edi
        cmovl edi, esi
        mov dword[side], edi
        mov eax, ecx
        sub eax, edi
        push 2
        pop r8
        cdq
        idiv r8d
        mov dword[OffsetX], eax
        sub esi, edi
        mov eax, esi
        cdq
        idiv r8d
        mov dword[OffsetY], eax
        shl ecx, 7
        add ecx, 1440000
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rcx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        test rax, rax
        jle nsider_LBB28_18
        mov qword[surface], rax
        push 15
        pop r15
        push 1
        pop r12
        xor r13d, r13d
        push 15
        pop rbx
        push 1
        pop r14
nsider_LBB28_3:
        mov eax, dword[GAME_TYPE]
        test eax, eax
        js nsider_LBB28_18
        mov edi, r15d
        sub edi, dword[Max_Speed]
        cmp eax, 1
        cmovne edi, r12d
        call _ksys_delay
        mov byte[Arrow], r13b
        mov byte[Key], r13b
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        test al, 1
        je nsider_LBB28_7
        call keyboard_sample
        test ax, ax
        js nsider_LBB28_7
        mov ecx, eax
        sar ecx, 8
        mov byte[Arrow], cl
        cmp ecx, 1
        push 27
        pop rcx
        cmove eax, ecx
        mov byte[Key], al
nsider_LBB28_7:
        mov eax, dword[GAME_TYPE]
        test eax, eax
        jne nsider_LBB28_9
        call MainMenu
        mov eax, dword[GAME_TYPE]
nsider_LBB28_9:
        cmp eax, 1
        jne nsider_LBB28_11
        call GamePlay
        mov eax, dword[GAME_TYPE]
nsider_LBB28_11:
        cmp eax, 2
        jne nsider_LBB28_13
        call ShowHelp
        mov eax, dword[GAME_TYPE]
nsider_LBB28_13:
        cmp eax, 3
        jne nsider_LBB28_15
        call LevelEditor
        mov eax, dword[GAME_TYPE]
nsider_LBB28_15:
        cmp eax, 4
        jne nsider_LBB28_17
        call Authors
nsider_LBB28_17:
        call Update
        jmp nsider_LBB28_3
nsider_LBB28_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
profile_message:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        mov ecx, dword[GLOBAL_FRONTCOLOR]
        push 100
        pop rdi
        mov esi, 300
        call DrawText
        call Update
        mov edi, 200
        call _ksys_delay
        mov dword[MENU_SELECTED], 1
        pop rbp
        ret
replace_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        mov rdx, rdi
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        test rax, rax
        js nsider_LBB30_1
        mov ecx, r15d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        test rax, rax
        js nsider_LBB30_3
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
        mov rbx, rax
        test rax, rax
        js nsider_LBB30_5
        jmp nsider_LBB30_6
nsider_LBB30_1:
        mov rbx, rax
        jmp nsider_LBB30_6
nsider_LBB30_3:
        mov rbx, rax
nsider_LBB30_5:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call nsider_syscall
nsider_LBB30_6:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
sctable:
        dd 0x00000000
        dd 0x3c8b4396
        dd 0x3d0f5c29
        dd 0x3d54fdf4
        dd 0x3d8d4fdf
        dd 0x3db22d0e
        dd 0x3dd4fdf4
        dd 0x3df7ced9
        dd 0x3e0e5604
        dd 0x3e1fbe77
        dd 0x3e3126e9
        dd 0x3e428f5c
        dd 0x3e53f7cf
        dd 0x3e666666
        dd 0x3e77ced9
        dd 0x3e849ba6
        dd 0x3e8ccccd
        dd 0x3e958106
        dd 0x3e9e353f
        dd 0x3ea66666
        dd 0x3eaf1aa0
        dd 0x3eb74bc7
        dd 0x3ebf7cee
        dd 0x3ec7ae14
        dd 0x3ecfdf3b
        dd 0x3ed81062
        dd 0x3ee04189
        dd 0x3ee872b0
        dd 0x3ef020c5
        dd 0x3ef851ec
        dd 0x3f000000
        dd 0x3f03d70a
        dd 0x3f07ae14
        dd 0x3f0b851f
        dd 0x3f0f5c29
        dd 0x3f12b021
        dd 0x3f16872b
        dd 0x3f1a1cac
        dd 0x3f1db22d
        dd 0x3f210625
        dd 0x3f249ba6
        dd 0x3f27ef9e
        dd 0x3f2b4396
        dd 0x3f2e978d
        dd 0x3f31eb85
        dd 0x3f34fdf4
        dd 0x3f381062
        dd 0x3f3b22d1
        dd 0x3f3e353f
        dd 0x3f410625
        dd 0x3f441893
        dd 0x3f46e979
        dd 0x3f49ba5e
        dd 0x3f4c49ba
        dd 0x3f4f1aa0
        dd 0x3f51a9fc
        dd 0x3f543958
        dd 0x3f56872b
        dd 0x3f591687
        dd 0x3f5b645a
        dd 0x3f5db22d
        dd 0x3f600000
        dd 0x3f620c4a
        dd 0x3f641893
        dd 0x3f6624dd
        dd 0x3f67ef9e
        dd 0x3f69ba5e
        dd 0x3f6b851f
        dd 0x3f6d4fdf
        dd 0x3f6f1aa0
        dd 0x3f70624e
        dd 0x3f71eb85
        dd 0x3f7374bc
        dd 0x3f74bc6a
        dd 0x3f760419
        dd 0x3f770a3d
        dd 0x3f7851ec
        dd 0x3f795810
        dd 0x3f7a5e35
        dd 0x3f7b645a
        dd 0x3f7c28f6
        dd 0x3f7cac08
        dd 0x3f7d70a4
        dd 0x3f7df3b6
        dd 0x3f7e76c9
        dd 0x3f7ef9db
        dd 0x3f7f3b64
        dd 0x3f7f7cee
        dd 0x3f7fbe77
        dd 0x3f7fbe77
        dd 0x3f800000
nsider_L_str:
        db 99,0
nsider_L_str_1:
        db 99,111,110,103,114,97,116,117,108,97,116,105,111,110,115,32,121,111,117,32,97,114,101,32,119,105,110,110,101,114,0
nsider_L_str_2:
        db 108,101,118,101,108,32,99,111,109,112,108,101,116,101,100,0
nsider_L_str_3:
        db 99,104,101,99,107,112,111,105,110,116,0
nsider_L_str_4:
        db 101,114,114,111,114,0
nsider_L_str_5:
        db 40,99,104,111,111,115,101,32,108,101,118,101,108,32,48,47,49,47,50,32,116,111,32,101,100,105,116,32,116,104,101,109,41,0
nsider_L_str_6:
        db 115,116,97,114,116,32,103,97,109,101,0
nsider_L_str_7:
        db 99,104,111,111,115,101,32,108,101,118,101,108,32,60,32,32,32,62,0
nsider_L_str_8:
        db 104,101,114,111,32,99,111,108,111,114,32,60,32,32,32,32,32,32,32,32,62,0
nsider_L_str_9:
        db 98,97,99,107,103,114,111,117,110,100,32,99,111,108,111,114,32,60,32,32,32,32,32,32,32,32,62,0
nsider_L_str_10:
        db 98,108,97,99,107,0
nsider_L_str_11:
        db 119,104,105,116,101,0
nsider_L_str_12:
        db 108,111,97,100,32,103,97,109,101,0
nsider_L_str_13:
        db 115,97,118,101,32,103,97,109,101,0
nsider_L_str_14:
        db 108,101,118,101,108,32,101,100,105,116,111,114,0
nsider_L_str_15:
        db 115,97,118,101,108,111,97,100,32,102,111,108,100,101,114,32,60,32,32,32,32,32,32,32,32,32,32,62,0
nsider_L_str_16:
        db 108,111,99,97,108,0
nsider_L_str_17:
        db 118,111,108,117,109,101,32,49,47,0
nsider_L_str_18:
        db 114,101,100,114,97,119,32,116,101,99,104,110,111,108,111,103,121,32,60,32,32,32,32,32,32,32,32,62,0
nsider_L_str_19:
        db 102,114,97,109,101,0
nsider_L_str_20:
        db 108,105,110,101,115,0
nsider_L_str_21:
        db 109,97,120,32,115,112,101,101,100,32,60,32,32,32,62,0
nsider_L_str_22:
        db 104,101,108,112,0
nsider_L_str_23:
        db 113,117,105,116,0
nsider_L_str_24:
        db 100,101,118,101,108,111,112,101,100,32,98,121,32,101,95,115,104,105,32,103,97,109,101,115,32,50,48,49,52,0
nsider_L_str_25:
        db 106,117,109,112,32,116,111,32,115,116,97,114,116,32,110,101,119,32,108,101,118,101,108,0
nsider_L_str_26:
        db 99,111,110,116,114,111,108,115,0
nsider_L_str_27:
        db 119,47,97,47,115,47,100,32,111,114,32,97,114,114,111,119,32,107,101,121,115,32,116,111,32,99,104,111,111,115,101,0
nsider_L_str_28:
        db 115,112,97,99,101,32,106,117,109,112,0
nsider_L_str_29:
        db 115,112,97,99,101,47,101,110,116,101,114,32,116,111,32,115,101,108,101,99,116,0
nsider_L_str_30:
        db 101,115,99,97,112,101,32,114,101,116,117,114,110,32,116,111,32,109,101,110,117,47,101,120,105,116,0
nsider_L_str_31:
        db 108,101,118,101,108,32,101,100,105,116,111,114,32,110,111,116,101,115,0
nsider_L_str_32:
        db 112,114,101,115,115,32,101,32,116,111,32,115,119,105,116,99,104,32,103,114,105,100,47,116,111,111,108,115,32,112,97,110,101,108,0
nsider_L_str_33:
        db 112,114,101,115,115,32,113,32,116,111,32,115,119,105,116,99,104,32,103,114,105,100,47,112,114,111,112,101,114,116,105,101,115,0
nsider_L_str_34:
        db 115,101,108,101,99,116,32,115,97,118,101,32,103,97,109,101,32,116,111,32,115,97,118,101,32,97,108,108,32,108,101,118,101,108,115,0
nsider_L_str_35:
        db 115,101,108,101,99,116,32,108,111,97,100,32,103,97,109,101,32,116,111,32,108,111,97,100,32,97,108,108,32,108,101,118,101,108,115,0
nsider_L_str_36:
        db 115,101,108,101,99,116,32,108,101,118,101,108,32,48,47,49,47,50,32,116,111,32,112,108,97,121,47,101,100,105,116,0
nsider_L_str_37:
        db 117,115,101,32,102,32,116,111,32,103,111,32,116,111,32,108,101,118,101,108,32,101,100,105,116,111,114,32,113,117,105,99,107,108,121,0
nsider_L_str_38:
        db 117,115,101,32,115,116,97,114,116,32,99,111,108,117,109,110,32,116,111,32,116,101,115,116,32,108,101,118,101,108,32,102,114,111,109,0
nsider_L_str_39:
        db 100,101,115,105,114,101,100,32,112,108,97,99,101,32,40,121,111,117,32,99,97,110,32,116,101,115,116,0
nsider_L_str_40:
        db 108,101,118,101,108,32,102,114,111,109,32,99,111,108,117,109,110,32,119,104,105,99,104,32,99,111,110,116,97,105,110,115,0
nsider_L_str_41:
        db 99,104,101,99,107,112,111,105,110,116,41,0
nsider_L_str_42:
        db 114,101,100,114,97,119,32,116,101,99,104,110,111,108,111,103,121,32,110,111,116,101,115,0
nsider_L_str_43:
        db 108,105,110,101,115,32,116,101,99,104,32,119,111,114,107,115,32,102,97,115,116,101,114,32,98,117,116,0
nsider_L_str_44:
        db 115,111,109,101,116,105,109,101,115,32,105,116,32,99,97,110,32,98,101,32,117,110,115,116,97,98,108,101,0
nsider_L_str_45:
        db 102,114,97,109,101,32,116,101,99,104,32,119,111,114,107,115,32,115,108,111,119,101,114,32,98,117,116,32,115,116,97,98,108,101,0
nsider_L_str_46:
        db 101,114,114,111,114,32,40,99,104,101,99,107,112,111,105,110,116,32,110,111,116,32,102,111,117,110,100,41,0
nsider_L_str_47:
        db 101,95,116,111,111,108,115,0
nsider_L_str_48:
        db 40,0
nsider_L_str_49:
        db 47,0
nsider_L_str_50:
        db 41,0
nsider_L_str_51:
        db 102,0
nsider_L_str_52:
        db 113,95,112,114,111,112,101,114,116,105,101,115,0
nsider_L_str_53:
        db 116,101,115,116,32,108,101,118,101,108,0
nsider_L_str_54:
        db 115,116,97,114,116,32,99,111,108,117,109,110,32,60,32,32,32,32,32,62,0
nsider_L_str_55:
        db 114,101,115,101,116,32,108,101,118,101,108,0
nsider_L_str_56:
        db 115,97,118,101,32,97,115,32,50,100,32,97,114,114,97,121,32,40,102,111,114,32,100,101,118,101,108,111,112,101,114,115,41,0
nsider_L_str_57:
        db 104,101,114,111,32,115,105,100,101,115,32,60,32,32,32,62,0
nsider_L_str_58:
        db 98,97,99,107,32,116,111,32,109,101,110,117,0
nsider_L_str_59:
        db 116,104,101,32,101,110,100,0
nsider_L_str_60:
        db 100,101,118,32,116,101,97,109,0
nsider_L_str_61:
        db 103,97,109,101,32,100,105,114,101,99,116,111,114,32,95,32,115,104,105,109,97,110,115,107,101,121,32,101,117,103,101,110,101,0
nsider_L_str_62:
        db 108,101,118,101,108,32,100,101,115,105,103,110,101,114,32,95,32,99,104,117,100,117,107,32,97,108,101,120,97,110,100,101,114,0
nsider_L_str_63:
        db 112,114,111,103,114,97,109,109,101,114,32,95,32,115,104,105,109,97,110,115,107,101,121,32,101,117,103,101,110,101,0
nsider_L_str_64:
        db 102,111,110,116,32,100,101,115,105,103,110,101,114,32,95,32,99,104,117,100,117,107,32,97,108,101,120,97,110,100,101,114,0
nsider_L_str_65:
        db 116,104,105,115,32,103,97,109,101,32,105,115,32,100,101,100,105,99,97,116,101,100,32,116,111,32,111,117,114,0
nsider_L_str_66:
        db 114,101,108,97,116,105,118,101,115,32,97,110,100,32,102,114,105,101,110,100,115,0
nsider_L_str_67:
        db 101,114,114,111,114,32,40,99,97,110,110,111,116,32,108,111,97,100,32,100,97,116,97,41,0
nsider_L_str_68:
        db 108,111,97,100,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,0
nsider_L_str_69:
        db 49,58,47,80,82,79,70,73,76,69,46,66,73,78,0
nsider_L_str_70:
        db 47,80,82,79,70,73,76,69,46,66,73,78,0
nsider_L_str_71:
        db 101,114,114,111,114,32,40,99,97,110,110,111,116,32,115,97,118,101,32,100,97,116,97,41,0
nsider_L_str_72:
        db 115,97,118,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,0
        align 16
nsider_L__const_SaveArray_intro:
        db 117,110,115,105,103,110,101,100,32,99,104,97,114,32,78,69,87,95,76,69,86,69,76,91,57,93,91,76,69,86,69,76,95,77,65,88,76,69,78,93,61,10,123,0
nsider_L_str_73:
        db 49,58,47,76,69,86,69,76,50,68,46,84,88,84,0
nsider_L_str_74:
        db 47,76,69,86,69,76,50,68,46,84,88,84,0
align 16
nsider_initial:
        align 16
        DeltaH = nsider_rw + ($ - nsider_initial)
        dd 11
        dd 16
        dd 19
        dd 20
        dd 21
        dd 22
        dd 23
        dd 23
        align 4
        Max_Speed = nsider_rw + ($ - nsider_initial)
        dd 5
        align 16
        RAINBOW_NAME = nsider_rw + ($ - nsider_initial)
        db 114,101,100,0,0,0,0
        db 111,114,97,110,103,101,0
        db 121,101,108,108,111,119,0
        db 103,114,101,101,110,0,0
        db 98,108,117,101,0,0,0
        db 105,110,100,105,103,111,0
        db 118,105,111,108,101,116,0
        align 16
        RAINBOW_TABLE = nsider_rw + ($ - nsider_initial)
        dd 16711680
        dd 15207546
        dd 16715263
        dd 15215628
        dd 16732941
        dd 16729856
        dd 15231244
        dd 16750349
        dd 16715032
        dd 15214860
        dd 16776960
        dd 15258124
        dd 16764429
        dd 10217484
        dd 5701389
        dd 65280
        dd 845898
        dd 5892108
        dd 917398
        dd 11992845
        dd 65535
        dd 884735
        dd 831211
        dd 917366
        dd 845994
        dd 255
        dd 804587
        dd 4721896
        dd 9506303
        dd 888063
        dd 6750463
        dd 10489064
        dd 15863295
        dd 863999
        dd 2624744
        align 4
        GLOBAL_BLOCKCOLOR = nsider_rw + ($ - nsider_initial)
        dd 15207546
        align 4
        GLOBAL_BATUTCOLOR = nsider_rw + ($ - nsider_initial)
        dd 16715263
        align 4
        GLOBAL_PITCOLOR = nsider_rw + ($ - nsider_initial)
        dd 15215628
        align 4
        GLOBAL_FLAGCOLOR = nsider_rw + ($ - nsider_initial)
        dd 16732941
        align 4
        GLOBAL_FRONTCOLOR = nsider_rw + ($ - nsider_initial)
        dd 16777215
        align 16
        NUMBER = nsider_rw + ($ - nsider_initial)
        db 48,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 4
        CURRENT_LEVEL = nsider_rw + ($ - nsider_initial)
        dd 3
        align 4
        MAX_LEVEL = nsider_rw + ($ - nsider_initial)
        dd 3
        align 4
        isRestart = nsider_rw + ($ - nsider_initial)
        dd 1
        align 4
        HeroX = nsider_rw + ($ - nsider_initial)
        dd 100
        align 4
        HeroY = nsider_rw + ($ - nsider_initial)
        dd 100
        align 4
        HeroSides = nsider_rw + ($ - nsider_initial)
        dd 3
        align 4
        HeroColor = nsider_rw + ($ - nsider_initial)
        dd 16711680
        align 16
        TILENAME = nsider_rw + ($ - nsider_initial)
        db 101,109,112,116,121,0,0,0,0,0,0
        db 98,108,111,99,107,0,0,0,0,0,0
        db 115,112,105,107,101,0,0,0,0,0,0
        db 106,117,109,112,32,112,97,100,0,0,0
        db 99,104,101,99,107,112,116,0,0,0,0
        db 102,105,110,105,115,104,0,0,0,0,0
        align 4
        THE_END_COUNT = nsider_rw + ($ - nsider_initial)
        dd 600
        Arrow = nsider_rw + ($ - nsider_initial)
        db 48
        align 16
        Alphabet = nsider_rw + ($ - nsider_initial)
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,47,40,41,60,62,95,0
        align 16
        _0 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,1,1
        db 1,1,0,0,0,0,1,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,1,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,1,1,1,0,0,0,0,1,1
        db 1,1,0,0,1,1,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,1,1,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _1 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _2 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 15 dup 1
        db 15 dup 1
        align 16
        _3 = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _4 = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _5 = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _6 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _7 = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _8 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _9 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _a = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 15 dup 1
        db 15 dup 1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _b = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _c = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        align 16
        _d = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _e = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 15 dup 1
        db 15 dup 1
        align 16
        _f = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        align 16
        _g = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1,1,0,0,0,0,0,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _h = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 15 dup 1
        db 15 dup 1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _i = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 15 dup 0
        db 15 dup 0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        align 16
        _j = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _k = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,1,1,1,1,1,1,1,0,0,0,0,0,0
        db 1,1,1,1,1,1,1,1,1,0,0,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _l = nsider_rw + ($ - nsider_initial)
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 15 dup 1
        db 15 dup 1
        align 16
        _m = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,0,0,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,0,0,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        align 16
        _n = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _o = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _p = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        align 16
        _q = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        align 16
        _r = nsider_rw + ($ - nsider_initial)
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _s = nsider_rw + ($ - nsider_initial)
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,1,1
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 1,1,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _t = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        align 16
        _u = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,1,1,1,1,1,1,0,0
        align 16
        _v = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,1,1,0,0,0,1,1,0,0,0,0
        db 0,0,0,0,1,1,0,0,0,1,1,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        align 16
        _w = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,1,1,0,0,0,0,1,1
        db 0,0,1,1,1,1,1,0,0,1,1,1,1,0,0
        db 0,0,1,1,1,1,1,0,0,1,1,1,1,0,0
        align 16
        _x = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,1,1,1,1,1,1,1,0,0,0,0
        db 0,0,0,0,1,1,1,1,1,1,1,0,0,0,0
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _y = nsider_rw + ($ - nsider_initial)
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 1,1,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,1,1,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,1,1,0,0,0,1,1,0,0,0,0
        db 0,0,0,0,1,1,0,0,0,1,1,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,1,0,0,0,0,0,0
        align 16
        _z = nsider_rw + ($ - nsider_initial)
        db 15 dup 1
        db 15 dup 1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,1,1,1,1,1,1,1,0,0,0,0
        db 0,0,0,0,1,1,1,1,1,1,1,0,0,0,0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 13 dup 0
        db 15 dup 1
        db 15 dup 1
        align 16
        _div = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,1,1,0,0,0
        db 0,0,0,0,0,0,0,0,0,1,1,0,0,0,0
        db 0,0,0,0,0,0,0,0,1,1,0,0,0,0,0
        db 0,0,0,0,0,0,0,1,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,1,1,0,0,0,0,0,0,0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 1
        db 1
        db 8 dup 0
        db 0
        db 0
        db 0
        db 0
        db 1
        db 1
        db 9 dup 0
        db 0
        db 0
        db 0
        db 1
        db 1
        db 10 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 1
        db 1
        db 12 dup 0
        db 1
        db 1
        db 13 dup 0
        db 1
        db 14 dup 0
        align 16
        _open = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _close = nsider_rw + ($ - nsider_initial)
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 1
        db 12 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 0
        db 0
        db 1
        db 1
        db 11 dup 0
        db 1
        db 1
        db 1
        db 12 dup 0
        db 1
        db 1
        db 13 dup 0
        align 16
        _left = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,1,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,1,1,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,1,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,1,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,1,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,1,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,1,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,1,1
        align 16
        _right = nsider_rw + ($ - nsider_initial)
        db 1
        db 1
        db 13 dup 0
        db 1
        db 1
        db 1
        db 12 dup 0
        db 1
        db 1
        db 1
        db 1
        db 11 dup 0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 10 dup 0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 9 dup 0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 8 dup 0
        db 1,1,1,1,1,1,1,1,0,0,0,0,0,0,0
        db 1,1,1,1,1,1,1,1,1,0,0,0,0,0,0
        db 1,1,1,1,1,1,1,1,0,0,0,0,0,0,0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 8 dup 0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 1
        db 9 dup 0
        db 1
        db 1
        db 1
        db 1
        db 1
        db 10 dup 0
        db 1
        db 1
        db 1
        db 1
        db 11 dup 0
        db 1
        db 1
        db 1
        db 12 dup 0
        db 1
        db 1
        db 13 dup 0
        align 16
        _downspace = nsider_rw + ($ - nsider_initial)
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 0
        db 15 dup 1
        db 15 dup 1
        align 16
        AlphaGraphic = nsider_rw + ($ - nsider_initial)
        dq _0
        dq _1
        dq _2
        dq _3
        dq _4
        dq _5
        dq _6
        dq _7
        dq _8
        dq _9
        dq _a
        dq _b
        dq _c
        dq _d
        dq _e
        dq _f
        dq _g
        dq _h
        dq _i
        dq _j
        dq _k
        dq _l
        dq _m
        dq _n
        dq _o
        dq _p
        dq _q
        dq _r
        dq _s
        dq _t
        dq _u
        dq _v
        dq _w
        dq _x
        dq _y
        dq _z
        dq _div
        dq _open
        dq _close
        dq _left
        dq _right
        dq _downspace
        db 160 dup 0
        align 16
        Lvl03 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1
        db 51 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1
        db 51 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1
        db 51 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,1,1,1,2,2,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,2,2,1,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,1,1,1,1,1,0,0,0,1,1
        db 51 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,0,0,0,1,1,1,1,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3
        db 22 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,2,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,2
        db 17 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,3,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,1,1,1
        db 33 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,1,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,2,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,4,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,3,3,3,2,2,2,1,1,1,0,0,3
        db 27 dup 0
        db 0,0,0,2,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,2,2,0,0,1,1,1,2,1,1,1,1,2,2,1,0,0,0,0,0,0,0,0,2,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,1,0,0,1,1,1,0,0,0,0,0,0,2,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,1,1,1,2,2,1,1,1,1,2,2,2,2,1,1,1,1,0,0,0,0,0,0,0,0,0,0,3,0,0,1,1,1,1,1,1,0,1,1,1,2,1,1,1,1,2,2,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,2,2,2,2,0,0,0,0,2,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,1,1,1,2,3,3,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,3,3,3,0,0,0,3,3,3,2,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,3,3,3,3,3,3,3,3,3,3,3,3,3,3
        align 16
        Lvl04 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1
        db 21 dup 0
        db 0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1
        db 25 dup 0
        db 0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1
        db 25 dup 0
        db 0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,1,1,0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,1,1,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,1,1,1
        db 15 dup 0
        db 0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,3,0,0,2,0,0,3,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,2,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,2,2,1,0,0,0,0,0,0,0,1,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,0,2,0,2,0,0,0,2,0,2,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,3,2,0,0,0,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,2
        db 0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,2,0,2,0,0,0,2,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,2,0,2,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,2
        db 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,1,2,2,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,2,2,0,0,0,0,0,3,0,1,0,0,0,0,1,0,0,0,0,0,1,1,1,2,2,2,2,2,1,1,0,0,0,0,0,0,2,2,0,0,0,0,0,0,1,1,1,2,2,2,2,2,1,1,0,0,0,4,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,2,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,4,0,0,0,0,0,3,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,2,1,2,2,3,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,3,2,2,2,2,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,2,2,1,2,2,3,2,2,2,0,0,0,0,0,0,4,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,2,2,0,0,0,0,3,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,2
        align 16
        Lvl05 = nsider_rw + ($ - nsider_initial)
        db 0,0,1,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2
        db 106 dup 0
        db 0,1,1,0,0,1,3,0,1,1,1,0,1,0,3,0,0,0,0,1,1,0,1,1,1,0,3,3,3,0,1,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 1,1,0,0,1,1,0,0,0,0,0,0,1,1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,1,0,0,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,2,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,2,2,2,2,2,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,2,2,2,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,2,1,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,3,0,0,0,0,0,1,2,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,4,3,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,3,2,2,2,2,0,0,4,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,4,0,0,1,0,0,2,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,3,1,1,1,1,2,2,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,2,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,2,2,2,2,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,3,2,2,2,2,2,1,0,0,3,3,2,2,2,0,0,0,0,4,0,0,3,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2
        align 16
        Lvl06 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1
        db 25 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,3,0,1,1,1,0,1,0,3,0,0,0,0,1,1,0,1,1,1,0,3,3,3,0,1,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1
        db 25 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,0,0,0,0,0,1,1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,3,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1
        db 25 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,1,1,0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,1,1,1
        db 16 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,3,0,0,2,0,0,3,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,2,2,1,0,0,0,0,0,0,1,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,0,2,0,2,0,0,0,2,0,2,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,2,0,2,0,0,0,2,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,3,2,2,2,2,0,0,4,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,2,0,0,0,0,0,0,4,0,0,1,0,0,2,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,1,1,3,0,0,0,0,0,2,2,0,0,0,0,0,3,0,1,0,0,0,0,1,0,0,0,0,0,1,1,1,2,2,2,2,2,1,1,0,0,0,0,0,0,2,2,0,0,0,0,0,0,1,1,1,2,2,2,2,1,1,1,0,0,0,4,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,1,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,2,2,0,0,3,0,0,0,0,0,1,2,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,4,0,0,1,0,0,0,0,1,0,0,0,0,0,3,0,0,0,0,0,0,2,2,0,0,0,0,0,0,2,0,0,0,0,0,0,2,2,0,0,0,0,0,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,2,0,0,0,1,2,3,2,1,2,2,1,2,3,2,2,2,2,2,2,0,0,0,0,4,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,2
        align 16
        Lvl07 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1,0,0,0,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 134 dup 0
        db 0,0,0,1,1,0,0,1,0,0,0,0,1,1,0,1,1,0,0,1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 134 dup 0
        db 0,0,0,1,0,1,0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,4,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0
        db 0,0,0,1,0,0,1,1,0,0,1,1,1,1,0,1,0,0,1,1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,4,0,0,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,0,0,1,1,3,0,0,1,0,0,1,0,0,0,3,0,0,0,0,0,3,0,0,0,0,0,3,0,0,0,0,1,1,0,1,0,0,1
        db 9 dup 0
        db 0,0,0,1,0,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,2,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,3,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,1,1,1,1,0,0,1,1,1,1,1,0,1,1,1,1,0,0,1,1,1,1,1,0,1,1,1,1,1,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,1,1,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,2,1,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,1,1,0,0,0,0,0,0,0,0,2,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,2,3,2,2,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,2,2,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,3,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,0,0,0,0,0,0,0,2,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,1,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,1,1,1,1,0,0,1,1,1,0,1,0,1,1,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,2,1,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,2,2,2,0,0,2,2,0,0,4,0,0,2,1,0,0,0,0,0,0,1,3,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,1,1,1,0,2,2,0,0,0,3,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,1,0,0,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,4,0,0,3,0,0,0,0,0,0,1,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,1,0,0,0,1,1,0,0,0,0,2,2,2,2,2,0,0,0,2,0,0,0,0,0,0,0,4,0,0,1,2,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,3,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,1,1,1,1,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,1,1,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,3,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,2
        align 16
        Lvl08 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 63 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 62 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1
        db 61 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,4,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,1,1,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,3,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,2,0,0,0,0,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,1,1,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,1,1,1,1,1
        db 20 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,2,0,1,1,1,1,1,2,2,1,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0
        db 0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,0,1,0,1,0,1,0,1,0,1,1,1,0,1,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,1,1,1,1,0,0,0,1,0,1,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,1,1,1
        db 0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,1,1,0,0,1,0,1,0,1,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2
        db 0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,1,0,1,0,0,1,1,1,0,0,1,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,2,0,0,0,0,1,0,2,1,1,1,1,2,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,2,0,0,0,0,0,2,2,0,0,0,3,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,1,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,2,0,0,0,0,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,2,0,0,0,0,0,0,0,2,1,0,0,0,0,0,0,1,0,1,3,0,0,0,0,3,0,0,0,0,0,0,0,0,2,2,0,0,2,2,0,0,0,0,0,3,1,1,0,0,0,0,0,0,1,1,1,1,0,1,1,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,3,0,0,0,0,0,2,0,0,1,0,0,0,0,4,0,3,1,1,1,0,0,0,1,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,1,1,1,0,1,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,2
        align 16
        Lvl09 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1
        db 50 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1
        db 51 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,1,1,1,1,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,1,1,1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,1,1,1,1,0,0,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,1,0,0,0,0,0,0,2,2,0,0,1,1,0,0,0,0,0,0,0,0,0,1,1,1,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,1,1,1,0,1,1,0,0,1,1,2,2,0,1,1,1,1,0,1,1,1,1,0,0,1,0,0,1,1,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,1,1,1,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,3,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,2,0,0,1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,1,0,0,0,1,1,1,0,2,1,1,0,0,0,0,0,0,0,0,0,1,0,2,0,1,1,1,0,1,1,1,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1,1,0,0,1,0,2,2,2,0,1,0,0,1,0,0,0,0,0,2,0,0,0,1,1,0,0,0,0,2,2,0,1,0,0,0,1,1,1,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,1,0,0,0,0,0,0,1,1,1,0,0,1,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,3,0,0,0,0,4,0,0,0,0,0,0,0,1,1,1,1,0,1,1,0,0,0,0,2,2,0,0,2,2,2,2,0,0,0,0,1,0,1,1,0,0,0,0,0,0,1,1,1,1,0,1,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,0,0,0,1,0,1,1,1,0,0,1,0,0,2,2,1,0,1,0,0,0,0,0,0,0,0,0,2,0,1,0,1,2,2,1,0,0,1,1,1,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,1,1,0,0,0,1,0,1,1,0,1,1,0,0,0,0,2,0,0,0,0,0,0,1,0,0,0,0,2,2,0,0,0,0,0,2,0,0,0,1,1,0,0,0,0,0,2,2,1,0,0,0,0,0,1,1,0,0
        db 0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,1,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,0,0,0,0,1,1,1,0,0,0,0,1,1,1,0,1,1,0,0,0,2,2,0,0,0,2,0,0,0,0,0,2,0,0,0,0,1,1,0,0,0,1,1,0,1,0,0,0,0,0,2,2,0,0,0,2,2,2,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,2,1,0,3,3,3,0,0,1,1,0,0,0,0,0,0,1,1,0,1,1,2,0,0,0,0,0,2,2,2,0,0,0,0,0,2,2,0,0,2,0,0,0,1,1,1,0,3,0,0,0,0,1,1,0,1,2,1,2,0,0,0,0,0,1,0,0,0,0,0,2,1,1,1,1,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,1,0,0,2,2,2,0,0,0,0,0,0,0,0,1,0,1,1,1,1,2,0,1,0,0,1,0,0,0,0,2,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,1,1,0,1,0,0,1,2,0,1,0,0,0,0,1,0,1,1,2,1,1,0,0,0,0,2,0,0,0,0,0,0,1,0,0,0,2,2,0,0,0,1,1,1,1,0,2,0,1,1,0,0,0,0,0,0,1,1,0,0,0,2,2,2,1,1,0
        db 0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,1,1,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,4,3,2,2,2,2,1,1,1,0,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,0,1,0,1,1,0,0,0,0,2,2,0,0,2,2,2,0,1,1,1,1,0,0,0,0,0,1,1,0,0,1,0,0,1,0,0,0,3,0,2,2,0,0,0,2,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,1,2,2,2,0,0,0,3,0,0,1,1,1,1,0,0,0,0,1,1,0,0,2,2,2,0,0,0,0,2,0,0,0,0,0,0,2,2,0,0,0,1,1,1,1,1,0,0,1,1,1,1,0,0,1,1,0,2,2,2,2,0,0,0,0,0,1,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,4,0,3,0,0,0,1,1,0,1,1,1,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,1,1,0,1,0,0,0,0,2,0,0,3,0,0,0,0,1,1,0,0,0,3,0,0,0,0,3,0,0,0,1,1,0,1,1,1,1,0,0,1,0,0,2,2,2,1,0,0,2,2,2,2,0,2,2,2,0,0,0,0,0,2,2,0,0,0,0,1,1,1,0,1,1,1,1,0,0,0,0,0,2,2,2,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,2,0,1,0,0
        align 16
        Lvl10 = nsider_rw + ($ - nsider_initial)
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,1,1,1,0,1,0,0,1,0,0,1,1,1,0,0,1,0,1,1,1,0,0,0,1,0,1,1,1,0,1,0,0,1,0,0,0,1,0,1,1,1,1,0,1,0,0,1,0,1,1,1,0,0,0,1,1,1,0,0,0,1,1,0,0,1,1,1,0,1,0,0,1,0,0,1,1,1,0,1,0,0,0,1,0,1,1,1,0,0,0,1,1,0,0,1,0,0,1,0,1,1,1,0,1,1,1,0,0,1,1,1,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,1,0,1,0,0,1,0,0,1,0,1,0,0,1,0,1,0,0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,1,0,0,1,1,1,1,0,0,1,0,0,0,1,1,0,0,1,0,1,0,0,1,0,1,0,0,0,0,1,0,0,1,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,2,2,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,1,0,0,1,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,1,0,1,1,1,0,0,0,1,1,1,0,0,1,1,1,1,0,0,1,0,0,1,0,0,1,0,0,1,1,1,0,1,0,1,0,1,0,1,0,0,1,0,1,1,1,0,0,1,1,1,1,0,1,1,1,0,1,1,1,0,0,1,1,1,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,0,0,0,0,0,0,2,0,0,0,2,0,1,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,1,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,2,0,0,0,2,2,2,2,0,0,0,2,2,2,1,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,0,0,1,1,0,0,0,1,1,1,0,0,1,0,1,1,1,0,0,0,1,0,0,1,0,0,1,0,0,0,0,1,0,0,0,1,1,1,1,0,0,1,1,0,0,1,0,0,1,0,0,1,0,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,1,0,0,1,1,0,1,0,0,1,0,0,0,1,0,0,1,0,0,1,0,1,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,1,0,0,0,1,0,1,1,1,1,1,0,1,1,1,1,1,0,0,1,1,1,1,0,1,1,1,0,0,0,1,1,1,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,0,3,1,0,0,0,0,0,0,0,0,0,0,0,1,1,2,1,2,1,2,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0,1,1,1,1,0,0,1,1,1,3,0,0,1,1,1,0,0,1,0,0,1,1,1,1,0,0,1,0,2,2,0,0,2,2,2,2,0,0,2,2,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,0,0,0,1,0,1,1,1,0,0,1,1,0,0,0,1,0,0,1,0,1,1,1,0,1,0,0,1,0,1,1,1,0,0,1,0,0,1
        db 10 dup 0
        db 0,0,0,1,1,0,0,1,0,1,0,0,0,1,0,1,0,0,1,0,1,0,1,0,0,0,0,1,0,0,1,0,1,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,2,0,1,2,2,2,1,0,0,0,0,0,0,0,1,0,2,0,2,0,2,0,0,1,1,1,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0,3,0,0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,0,0,0,1,0,0,0,1,0,0,1,0,0,1,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,0,0,0,1,0,2,2,3,3,2,2,2,2,3,2,2,2,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,1,0,1,0,1,0,1,0,0,0,1,0,1,0,0,1,0,1,0,1,1,1,1,0,1,1,1,1,0,1,0,0,0,0,0,0,1,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,2,0,0,3,0,0,0,1,0,2,0,2,0,2,0,0,0,0,0,1,1,1,2,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,1,1,0,0,0,1,0,0,1,0,1,0,0,1,1,1,1,0,0,1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 10 dup 0
        db 0,0,0,1,0,0,1,1,0,1,0,0,0,1,0,1,0,0,1,0,1,0,1,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,2,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,2,0,2,0,2,0,0,0,0,0,0,0,0,1,1,1,2,2,0,0,0,1,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,0,0,1,1,0,0,1,0,0,1,0,0,1,0,1,0,0,0,1,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 10 dup 0
        db 3,0,0,1,0,0,0,1,0,1,1,1,1,1,0,1,0,0,1,0,1,0,1,1,1,1,0,1,0,0,1,0,0,1,1,1,0,0,0,1,0,0,0,0,1,1,0,0,0,3,1,2,3,2,2,2,2,1,0,0,0,3,1,1,1,2,2,2,1,1,1,1,2,3,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,3,0,1,0,2,0,2,0,2,0,0,3,0,0,0,0,0,0,0,0,1,1,1,0,0,1,0,0,1,0,0,1,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,1,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0,1,0,0,1,1,1,1,0,0,1,0,0,1,0,0,1,1,1,0,0,1,0,0,1,1,1,1,0,0,1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
        db 10 dup 0
        align 16
        LevelProps = nsider_rw + ($ - nsider_initial)
        dd 0
        dd 5
        dd 3
        dd 0
        dd 5
        dd 3
        dd 0
        dd 5
        dd 3
        dd 0
        dd 5
        dd 3
        dd 0
        dd 5
        dd 4
        dd 0
        dd 5
        dd 5
        dd 0
        dd 5
        dd 6
        dd 0
        dd 5
        dd 7
        dd 0
        dd 5
        dd 8
        dd 0
        dd 5
        dd 9
        dd 0
        dd 5
        dd 10
        align 16
        Levels = nsider_rw + ($ - nsider_initial)
        dq USER_LEVEL0
        dq USER_LEVEL1
        dq USER_LEVEL2
        dq Lvl03
        dq Lvl04
        dq Lvl05
        dq Lvl06
        dq Lvl07
        dq Lvl08
        dq Lvl09
        dq Lvl10
nsider_initial_end:
align 8
nsider_constructors:
nsider_constructors_end:
virtual at nsider_bss
        align 4
ScreenX:
        dd 0
        align 4
ScreenY:
        dd 0
        align 4
OffsetX:
        dd 0
        align 4
OffsetY:
        dd 0
        align 4
DRAW_TECH:
        dd 0
        align 16
CollideVerts:
        rb 80
        align 4
GAME_TYPE:
        dd 0
        align 4
GLOBAL_SPEED:
        dd 0
        align 4
COLOR_INDEX:
        dd 0
        align 4
GLOBAL_BACKGROUNDCOLOR:
        dd 0
        align 4
MENU_SELECTED:
        dd 0
        align 4
TO_NEXT_LEVEL:
        dd 0
        align 4
DeltaSpeed:
        dd 0
        align 4
GLOBAL_CHECKPOINT:
        dd 0
        align 4
SPAWN_Y:
        dd 0
        align 4
CurrentCheck:
        dd 0
        align 4
HeroAngle:
        dd 0
        align 4
HeroFly:
        dd 0
HeroIsDead:
        db 0
Key:
        db 0
        align 4
SAVE_FOLDER_TYPE:
        dd 0
        align 4
Tile_X:
        dd 0
        align 4
Tile_Y:
        dd 0
        align 4
Panel:
        dd 0
        align 4
Tile_Type:
        dd 0
        align 4
Q_SELECTED:
        dd 0
        align 16
_emty:
        rb 225
        align 16
BufferDraw:
        rb 1440000
        align 4
Objects:
        dd 0
        align 16
USER_LEVEL0:
        rb 3600
        align 16
USER_LEVEL1:
        rb 3600
        align 16
USER_LEVEL2:
        rb 3600
        align 16
DataBase:
        rb 2160
        align 4
side:
        rb 4
        align 8
surface:
        rb 8
        align 1
profile:
        rb 10830
        align 16
SaveArray.output:
        rb 10800
align 16
nsider_rw:
        rb nsider_initial_end - nsider_initial
end virtual
