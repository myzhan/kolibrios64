; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
tgl_LCPI0_0:
        dd 0x3f800000
tgl_LCPI0_3:
        dd 0x47780000
tgl_LCPI0_4:
        dd 0x44800000
        align 16
tgl_LCPI0_1:
        dd 0x47780000
        dd 0x477c0000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI0_2:
        dd 0x44800000
        dd 0x44000000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI0_5:
        dd 0x4a7f0000
        dd 0x4e7f0000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI0_6:
        dd 0x46000000
        dd 0x4a000000
        db 4 dup 0
        db 4 dup 0
gl_transform_to_viewport:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[tgl_LCPI0_0]
        divss xmm0, dword[rsi + 92]
        movss xmm1, dword[rsi + 80]
        mulss xmm1, xmm0
        mulss xmm1, dword[rdi + 2792]
        addss xmm1, dword[rdi + 2804]
        cvttss2si eax, xmm1
        mov dword[rsi + 100], eax
        movss xmm1, dword[rsi + 84]
        mulss xmm1, xmm0
        mulss xmm1, dword[rdi + 2796]
        addss xmm1, dword[rdi + 2808]
        cvttss2si eax, xmm1
        mov dword[rsi + 104], eax
        mulss xmm0, dword[rsi + 88]
        mulss xmm0, dword[rdi + 2800]
        addss xmm0, dword[rdi + 2812]
        cvttss2si eax, xmm0
        mov dword[rsi + 108], eax
        cmp dword[rdi + 2340], 0
        je tgl_LBB0_2
        movsd xmm0, qword[rsi + 48]
        mulps xmm0, dqword[tgl_LCPI0_1]
        addps xmm0, dqword[tgl_LCPI0_2]
        cvttps2dq xmm0, xmm0
        movlps qword[rsi + 120], xmm0
        movss xmm0, dword[rsi + 56]
        mulss xmm0, dword[tgl_LCPI0_3]
        addss xmm0, dword[tgl_LCPI0_4]
        cvttss2si eax, xmm0
        jmp tgl_LBB0_3
tgl_LBB0_2:
        mov eax, dword[rdi + 3208]
        mov dword[rsi + 120], eax
        mov eax, dword[rdi + 3212]
        mov dword[rsi + 124], eax
        mov eax, dword[rdi + 3216]
tgl_LBB0_3:
        mov dword[rsi + 128], eax
        cmp dword[rdi + 2520], 0
        je tgl_LBB0_5
        movsd xmm0, qword[rsi + 32]
        mulps xmm0, dqword[tgl_LCPI0_5]
        addps xmm0, dqword[tgl_LCPI0_6]
        cvttps2dq xmm0, xmm0
        movlps qword[rsi + 112], xmm0
tgl_LBB0_5:
        pop rbp
        ret
gl_draw_point:
        push rbp
        mov rbp, rsp
        cmp dword[rsi + 96], 0
        je tgl_LBB1_1
        pop rbp
        ret
tgl_LBB1_1:
        cmp dword[rdi + 2864], 7170
        jne tgl_LBB1_2
        mov edx, dword[rsi + 108]
        mov esi, edx
        pop rbp
        jmp gl_add_select
tgl_LBB1_2:
        mov rdi, qword[rdi]
        add rsi, 100
        pop rbp
        jmp ZB_plot
gl_add_select:
        cmp dword[rdi + 2904], 0
        je tgl_LBB2_1
tgl_LBB2_12:
        ret
tgl_LBB2_1:
        mov rax, qword[rdi + 2896]
        test rax, rax
        je tgl_LBB2_2
        cmp esi, dword[rax + 4]
        jae tgl_LBB2_10
        mov dword[rax + 4], esi
        mov rax, qword[rdi + 2896]
tgl_LBB2_10:
        cmp edx, dword[rax + 8]
        jbe tgl_LBB2_12
        mov dword[rax + 8], edx
        ret
tgl_LBB2_2:
        movsxd rcx, dword[rdi + 3168]
        mov rax, qword[rdi + 2888]
        mov r8, rax
        sub r8, qword[rdi + 2872]
        sar r8, 2
        add r8, rcx
        add r8, 3
        movsxd r9, dword[rdi + 2880]
        cmp r8, r9
        jle tgl_LBB2_4
        mov dword[rdi + 2904], 1
        ret
tgl_LBB2_4:
        push rbp
        mov rbp, rsp
        mov qword[rdi + 2896], rax
        mov dword[rax], ecx
        mov dword[rax + 4], esi
        mov dword[rax + 8], edx
        add rax, 12
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        shl rcx, 2
tgl_LBB2_5:
        cmp rcx, rdx
        je tgl_LBB2_7
        mov esi, dword[rdi + rdx + 2912]
        mov dword[rax + rdx], esi
        add rdx, 4
        jmp tgl_LBB2_5
tgl_LBB2_7:
        add rax, rdx
        mov qword[rdi + 2888], rax
        inc dword[rdi + 2908]
        pop rbp
        ret
ZB_plot:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        mov r8d, dword[rsi]
        mov r9d, dword[rsi + 4]
        mov ecx, dword[rdi]
        imul ecx, r9d
        add ecx, r8d
        movsxd rcx, ecx
        mov edx, dword[rsi + 8]
        sar edx, 14
        movzx r10d, word[rax + 2*rcx]
        cmp edx, r10d
        jl tgl_LBB3_2
        imul r9d, dword[rdi + 8]
        movsxd r9, r9d
        add r9, qword[rdi + 24]
        shl r8d, 2
        movsxd rdi, r8d
        mov r8d, dword[rsi + 20]
        mov r10d, dword[rsi + 28]
        shl r8d, 8
        and r8d, 16711680
        movzx esi, byte[rsi + 25]
        shl esi, 8
        or esi, r8d
        sar r10d, 8
        or r10d, esi
        mov dword[rdi + r9], r10d
        mov word[rax + 2*rcx], dx
tgl_LBB3_2:
        pop rbp
        ret
        align 16
tgl_LCPI4_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
tgl_LCPI4_1:
        dd 0x47780000
        dd 0x477c0000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI4_2:
        dd 0x44800000
        dd 0x44000000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI4_3:
        dd 0x4f000000
        dd 0x4f000000
        dd 0x4f000000
        dd 0x4f000000
tgl_LCPI4_6:
        dd 0x47780000
        dd 0x477c0000
        dd 0x00000000
        dd 0x00000000
tgl_LCPI4_7:
        dd 0x44800000
        dd 0x44000000
        dd 0x00000000
        dd 0x00000000
        align 4
tgl_LCPI4_4:
        dd 0x47780000
tgl_LCPI4_5:
        dd 0x44800000
gl_draw_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        mov eax, dword[rsi + 96]
        mov ecx, dword[rdx + 96]
        mov edx, ecx
        or edx, eax
        je tgl_LBB4_1
        test ecx, eax
        je tgl_LBB4_5
tgl_LBB4_14:
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB4_1:
        cmp dword[rbx + 2864], 7170
        jne tgl_LBB4_2
        mov esi, dword[r15 + 108]
        mov ecx, dword[r14 + 108]
        mov rdi, rbx
        mov edx, ecx
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gl_add_select1
tgl_LBB4_5:
        movss xmm3, dword[r15 + 80]
        movss xmm0, dword[r15 + 84]
        movaps dqword[rbp - 112], xmm0
        movss xmm4, dword[r14 + 80]
        movss xmm0, dword[r14 + 84]
        movss dword[rbp - 64], xmm0
        subss xmm4, xmm3
        movss xmm0, dword[r14 + 88]
        movss dword[rbp - 60], xmm0
        movss xmm0, dword[r15 + 88]
        movaps dqword[rbp - 96], xmm0
        movss xmm1, dword[r14 + 92]
        movss xmm2, dword[r15 + 92]
        lea rdi, [rbp - 48]
        and dword[rdi], 0
        subss xmm1, xmm2
        lea rsi, [rbp - 44]
        mov dword[rsi], 1065353216
        movss dword[rbp - 68], xmm4
        movaps xmm0, xmm4
        movss dword[rbp - 56], xmm1
        addss xmm0, xmm1
        movaps xmm1, dqword[tgl_LCPI4_0]
        movaps dqword[rbp - 128], xmm3
        xorps xmm1, xmm3
        movss dword[rbp - 52], xmm2
        subss xmm1, xmm2
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movss xmm0, dword[rbp - 56]
        subss xmm0, dword[rbp - 68]
        movaps xmm1, dqword[rbp - 128]
        subss xmm1, dword[rbp - 52]
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movaps xmm2, dqword[rbp - 112]
        movss xmm0, dword[rbp - 64]
        subss xmm0, xmm2
        movss dword[rbp - 64], xmm0
        addss xmm0, dword[rbp - 56]
        movaps xmm1, dqword[tgl_LCPI4_0]
        xorps xmm1, xmm2
        subss xmm1, dword[rbp - 52]
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movss xmm0, dword[rbp - 56]
        subss xmm0, dword[rbp - 64]
        movaps xmm1, dqword[rbp - 112]
        subss xmm1, dword[rbp - 52]
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movaps xmm2, dqword[rbp - 96]
        movss xmm0, dword[rbp - 60]
        subss xmm0, xmm2
        movss dword[rbp - 60], xmm0
        addss xmm0, dword[rbp - 56]
        movaps xmm1, dqword[tgl_LCPI4_0]
        xorps xmm1, xmm2
        subss xmm1, dword[rbp - 52]
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movss xmm0, dword[rbp - 56]
        subss xmm0, dword[rbp - 60]
        movaps xmm1, dqword[rbp - 96]
        subss xmm1, dword[rbp - 52]
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call ClipLine1
        test eax, eax
        je tgl_LBB4_14
        movss xmm0, dword[rbp - 48]
        lea r12, [rbp - 408]
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        call interpolate
        movss xmm0, dword[rbp - 44]
        lea r13, [rbp - 268]
        mov rdi, r13
        mov rsi, r15
        mov rdx, r14
        call interpolate
        mov rdi, rbx
        mov rsi, r12
        call gl_transform_to_viewport
        mov rdi, rbx
        mov rsi, r13
        call gl_transform_to_viewport
        lea rsi, [rbp - 308]
        movsd xmm0, qword[rsi - 52]
        movsd xmm1, qword[tgl_LCPI4_6]
        mulps xmm0, xmm1
        movsd xmm2, qword[tgl_LCPI4_7]
        addps xmm0, xmm2
        cvttps2dq xmm3, xmm0
        movdqa xmm4, xmm3
        psrad xmm4, 31
        movaps xmm5, dqword[tgl_LCPI4_3]
        subps xmm0, xmm5
        cvttps2dq xmm0, xmm0
        pand xmm0, xmm4
        por xmm0, xmm3
        movq qword[rsi + 20], xmm0
        movss xmm0, dword[tgl_LCPI4_4]
        movss xmm3, dword[rsi - 44]
        mulss xmm3, xmm0
        movss xmm4, dword[tgl_LCPI4_5]
        addss xmm3, xmm4
        cvttss2si rax, xmm3
        lea rdx, [rbp - 168]
        movsd xmm3, qword[rdx - 52]
        mulps xmm3, xmm1
        addps xmm3, xmm2
        cvttps2dq xmm1, xmm3
        movdqa xmm2, xmm1
        psrad xmm2, 31
        subps xmm3, xmm5
        cvttps2dq xmm3, xmm3
        pand xmm3, xmm2
        por xmm3, xmm1
        movq qword[rdx + 20], xmm3
        mulss xmm0, dword[rdx - 44]
        mov dword[rsi + 28], eax
        addss xmm0, xmm4
        cvttss2si rax, xmm0
        mov dword[rdx + 28], eax
        cmp dword[rbx + 3400], 0
        mov rdi, qword[rbx]
        je tgl_LBB4_13
        call ZB_line_z
        jmp tgl_LBB4_14
tgl_LBB4_2:
        add r15, 100
        add r14, 100
        cmp dword[rbx + 3400], 0
        mov rdi, qword[rbx]
        mov rsi, r15
        mov rdx, r14
        je tgl_LBB4_3
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ZB_line_z
tgl_LBB4_3:
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ZB_line
tgl_LBB4_13:
        call ZB_line
        jmp tgl_LBB4_14
gl_add_select1:
        push rbp
        mov rbp, rsp
        cmp edx, esi
        mov eax, esi
        cmovb eax, edx
        cmovbe edx, esi
        cmp ecx, eax
        cmovb eax, ecx
        cmp ecx, edx
        cmova edx, ecx
        not eax
        not edx
        mov esi, eax
        pop rbp
        jmp gl_add_select
ZB_line_z:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, rdi
        mov eax, dword[rsi + 20]
        mov r8d, eax
        shl r8d, 8
        mov edi, 16711680
        mov ecx, r8d
        and ecx, edi
        mov r10d, dword[rsi + 24]
        mov r11d, 65280
        mov r9d, r10d
        and r9d, r11d
        or r9d, ecx
        mov ebx, dword[rsi + 28]
        mov ecx, ebx
        sar ecx, 8
        or ecx, r9d
        mov r9d, dword[rdx + 20]
        mov dword[rbp - 44], r9d
        shl r9d, 8
        and edi, r9d
        mov r13d, dword[rdx + 24]
        and r11d, r13d
        or r11d, edi
        mov r14d, dword[rdx + 28]
        mov edi, r14d
        sar edi, 8
        or edi, r11d
        mov r11d, dword[rsi + 4]
        mov r15d, dword[rdx + 4]
        cmp ecx, edi
        jne tgl_LBB6_30
        cmp r11d, r15d
        jle tgl_LBB6_2
tgl_LBB6_7:
        mov r8d, r11d
        mov rax, rsi
        jmp tgl_LBB6_8
tgl_LBB6_30:
        cmp r11d, r15d
        jle tgl_LBB6_31
tgl_LBB6_36:
        mov r10d, r13d
        mov r8d, r14d
        mov r13d, r11d
        mov r11, rsi
        jmp tgl_LBB6_37
tgl_LBB6_2:
        jne tgl_LBB6_3
        mov eax, dword[rsi]
        cmp eax, dword[rdx]
        jg tgl_LBB6_7
        mov r8d, r11d
        jmp tgl_LBB6_4
tgl_LBB6_31:
        jne tgl_LBB6_32
        mov ecx, dword[rsi]
        cmp ecx, dword[rdx]
        jg tgl_LBB6_36
        mov r9d, r8d
        mov r8d, ebx
        mov dword[rbp - 44], eax
        mov r13d, r11d
        jmp tgl_LBB6_33
tgl_LBB6_3:
        mov r8d, r15d
tgl_LBB6_4:
        mov r15d, r11d
        mov rax, rdx
        mov rdx, rsi
tgl_LBB6_8:
        mov r11d, dword[r12]
        mov esi, dword[r12 + 8]
        imul esi, r15d
        movsxd rdi, esi
        add rdi, qword[r12 + 24]
        mov ebx, dword[rdx]
        mov esi, dword[rdx + 8]
        lea edx, [4*rbx]
        movsxd r9, edx
        add r9, rdi
        mov edx, r11d
        imul edx, r15d
        add edx, ebx
        movsxd r10, edx
        add r10, r10
        add r10, qword[r12 + 16]
        mov edi, dword[rax]
        sub edi, ebx
        sub r8d, r15d
        mov edx, edi
        or edx, r8d
        je tgl_LBB6_9
        test edi, edi
        jle tgl_LBB6_21
        mov eax, dword[rax + 8]
        sub eax, esi
        mov ebx, edi
        cdq
        sub ebx, r8d
        jge tgl_LBB6_13
        idiv r8d
        add edi, edi
        mov edx, edi
        sub edx, r8d
        add ebx, ebx
        inc r8d
tgl_LBB6_18:
        mov r14d, esi
        sar r14d, 14
        movzx r15d, word[r10]
        cmp r14d, r15d
        jl tgl_LBB6_20
        mov dword[r9], ecx
        mov word[r10], r14w
tgl_LBB6_20:
        add esi, eax
        xor r14d, r14d
        test edx, edx
        setg r14b
        mov r15d, edi
        cmovg r15d, ebx
        add edx, r15d
        add r14d, r11d
        movsxd r14, r14d
        lea r10, [r10 + 2*r14]
        shl r14d, 2
        movsxd r14, r14d
        add r9, r14
        dec r8d
        test r8d, r8d
        jg tgl_LBB6_18
        jmp tgl_LBB6_59
tgl_LBB6_9:
        sar esi, 14
        movzx eax, word[r10]
        cmp esi, eax
        jl tgl_LBB6_59
        mov dword[r9], ecx
        mov word[r10], si
        jmp tgl_LBB6_59
tgl_LBB6_32:
        mov r9d, r8d
        mov r8d, ebx
        mov dword[rbp - 44], eax
        mov r13d, r15d
tgl_LBB6_33:
        mov r15d, r11d
        mov r11, rdx
        mov rdx, rsi
tgl_LBB6_37:
        mov esi, dword[r12]
        mov eax, dword[r12 + 8]
        imul eax, r15d
        cdqe
        add rax, qword[r12 + 24]
        mov ecx, dword[rdx]
        mov edi, dword[rdx + 8]
        lea edx, [4*rcx]
        movsxd rdx, edx
        add rdx, rax
        mov qword[rbp - 72], rdx
        mov qword[rbp - 56], rsi
        mov eax, esi
        imul eax, r15d
        add eax, ecx
        movsxd r14, eax
        add r14, r14
        add r14, qword[r12 + 16]
        mov esi, dword[r11]
        sub esi, ecx
        sub r13d, r15d
        mov eax, esi
        or eax, r13d
        je tgl_LBB6_38
        mov edx, r10d
        mov ebx, r10d
        shl ebx, 8
        mov r15d, r8d
        mov r12d, r8d
        shl r12d, 8
        test esi, esi
        jle tgl_LBB6_50
        mov eax, dword[r11 + 8]
        mov ecx, dword[r11 + 20]
        sub eax, edi
        sub ecx, dword[rbp - 44]
        shl ecx, 8
        mov r10d, dword[r11 + 24]
        sub r10d, edx
        shl r10d, 8
        mov r11d, dword[r11 + 28]
        sub r11d, r15d
        shl r11d, 8
        mov r8d, esi
        cdq
        sub r8d, r13d
        jge tgl_LBB6_42
        idiv r13d
        mov dword[rbp - 44], eax
        mov eax, ecx
        cdq
        idiv r13d
        mov dword[rbp - 64], eax
        mov eax, r10d
        cdq
        idiv r13d
        mov r10d, eax
        mov eax, r11d
        cdq
        idiv r13d
        add esi, esi
        mov edx, esi
        sub edx, r13d
        add r8d, r8d
        inc r13d
        mov r11, qword[rbp - 72]
        mov dword[rbp - 48], eax
tgl_LBB6_47:
        mov ecx, edi
        sar ecx, 14
        movzx r15d, word[r14]
        cmp ecx, r15d
        jl tgl_LBB6_49
        mov r15d, r9d
        and r15d, 16711680
        mov rax, rsi
        mov esi, r8d
        mov r8d, r10d
        mov r10, r11
        mov r11, r13
        mov r13d, ebx
        shr r13d, 8
        and r13d, 65280
        or r13d, r15d
        mov r15d, r12d
        shr r15d, 16
        or r15d, r13d
        mov r13, r11
        mov r11, r10
        mov r10d, r8d
        mov r8d, esi
        mov rsi, rax
        mov eax, dword[rbp - 48]
        mov dword[r11], r15d
        mov word[r14], cx
tgl_LBB6_49:
        add edi, dword[rbp - 44]
        add r9d, dword[rbp - 64]
        add ebx, r10d
        add r12d, eax
        xor ecx, ecx
        test edx, edx
        setg cl
        mov r15d, esi
        cmovg r15d, r8d
        add edx, r15d
        add ecx, dword[rbp - 56]
        movsxd rcx, ecx
        lea r14, [r14 + 2*rcx]
        shl ecx, 2
        movsxd rcx, ecx
        add r11, rcx
        dec r13d
        test r13d, r13d
        jg tgl_LBB6_47
        jmp tgl_LBB6_59
tgl_LBB6_38:
        sar edi, 14
        movzx eax, word[r14]
        cmp edi, eax
        mov rcx, qword[rbp - 72]
        jl tgl_LBB6_59
        and r9d, 16711680
        and r10d, 65280
        or r10d, r9d
        shr r8d, 8
        movzx eax, r8w
        or eax, r10d
        mov dword[rcx], eax
        mov word[r14], di
        jmp tgl_LBB6_59
tgl_LBB6_21:
        mov ebx, edi
        neg ebx
        mov eax, dword[rax + 8]
        sub eax, esi
        lea r14d, [rdi + r8]
        cdq
        cmp r8d, ebx
        jle tgl_LBB6_22
        idiv r8d
        add ebx, ebx
        mov edx, ebx
        sub edx, r8d
        add r14d, r14d
        neg r14d
        inc r8d
tgl_LBB6_27:
        mov edi, esi
        sar edi, 14
        movzx r15d, word[r10]
        cmp edi, r15d
        jl tgl_LBB6_29
        mov dword[r9], ecx
        mov word[r10], di
tgl_LBB6_29:
        add esi, eax
        xor edi, edi
        test edx, edx
        setg dil
        mov r15d, ebx
        cmovg r15d, r14d
        add edx, r15d
        mov r15d, r11d
        sub r15d, edi
        movsxd rdi, r15d
        lea r10, [r10 + 2*rdi]
        shl edi, 2
        movsxd rdi, edi
        add r9, rdi
        dec r8d
        test r8d, r8d
        jg tgl_LBB6_27
        jmp tgl_LBB6_59
tgl_LBB6_50:
        mov r8d, esi
        neg r8d
        mov eax, dword[r11 + 8]
        mov ecx, dword[r11 + 20]
        sub eax, edi
        sub ecx, dword[rbp - 44]
        shl ecx, 8
        mov r10d, dword[r11 + 24]
        sub r10d, edx
        shl r10d, 8
        mov edx, dword[r11 + 28]
        sub edx, r15d
        shl edx, 8
        mov dword[rbp - 44], edx
        lea r11d, [rsi + r13]
        cdq
        cmp r13d, r8d
        jle tgl_LBB6_51
        idiv r13d
        mov r15d, eax
        mov eax, ecx
        cdq
        idiv r13d
        mov esi, eax
        mov eax, r10d
        cdq
        idiv r13d
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 44]
        cdq
        idiv r13d
        mov ecx, eax
        add r8d, r8d
        mov edx, r8d
        sub edx, r13d
        add r11d, r11d
        neg r11d
        mov dword[rbp - 44], r11d
        inc r13d
        mov r11, qword[rbp - 72]
tgl_LBB6_56:
        mov qword[rbp - 64], r13
        mov r10d, edi
        sar r10d, 14
        movzx r13d, word[r14]
        cmp r10d, r13d
        jl tgl_LBB6_58
        mov r13d, r9d
        and r13d, 16711680
        mov eax, esi
        mov esi, r15d
        mov r15d, r9d
        mov r9d, ebx
        shr r9d, 8
        and r9d, 65280
        or r9d, r13d
        mov r13d, r12d
        shr r13d, 16
        or r13d, r9d
        mov r9d, r15d
        mov r15d, esi
        mov esi, eax
        mov dword[r11], r13d
        mov word[r14], r10w
tgl_LBB6_58:
        add edi, r15d
        add r9d, esi
        add ebx, dword[rbp - 48]
        add r12d, ecx
        mov r13d, r9d
        xor r9d, r9d
        test edx, edx
        setg r9b
        mov r10d, r8d
        cmovg r10d, dword[rbp - 44]
        add edx, r10d
        mov r10, qword[rbp - 56]
        sub r10d, r9d
        movsxd r9, r10d
        lea r14, [r14 + 2*r9]
        shl r9d, 2
        movsxd r9, r9d
        add r11, r9
        mov r9d, r13d
        mov r13, qword[rbp - 64]
        dec r13d
        test r13d, r13d
        jg tgl_LBB6_56
        jmp tgl_LBB6_59
tgl_LBB6_13:
        idiv edi
        lea edx, [r8 + r8]
        mov ebx, edx
        sub ebx, edi
        sub r8d, edi
        add r8d, r8d
        mov r14d, r11d
        inc r14d
        lea r11d, [4*r11 + 4]
        movsxd r14, r14d
        inc edi
        push 4
        pop r15
tgl_LBB6_14:
        mov r12d, esi
        sar r12d, 14
        movzx r13d, word[r10]
        cmp r12d, r13d
        jl tgl_LBB6_16
        mov dword[r9], ecx
        mov word[r10], r12w
tgl_LBB6_16:
        add esi, eax
        lea r12, [r10 + 2]
        test ebx, ebx
        lea r10, [r10 + 2*r14]
        mov r13d, edx
        cmovg r13d, r8d
        cmovle r10, r12
        mov r12d, r15d
        cmovg r12d, r11d
        add ebx, r13d
        movsxd r12, r12d
        add r9, r12
        dec edi
        test edi, edi
        jg tgl_LBB6_14
        jmp tgl_LBB6_59
tgl_LBB6_42:
        idiv esi
        mov r15d, eax
        mov eax, ecx
        cdq
        idiv esi
        mov dword[rbp - 44], eax
        mov eax, r10d
        cdq
        idiv esi
        mov dword[rbp - 64], eax
        mov eax, r11d
        cdq
        idiv esi
        mov edx, eax
        lea r8d, [2*r13]
        mov dword[rbp - 48], r8d
        sub r8d, esi
        sub r13d, esi
        add r13d, r13d
        mov rax, qword[rbp - 56]
        mov ecx, eax
        inc ecx
        lea eax, [4*rax + 4]
        mov dword[rbp - 56], eax
        movsxd rcx, ecx
        inc esi
        mov rax, qword[rbp - 72]
        mov qword[rbp - 80], rcx
tgl_LBB6_43:
        mov r11d, edi
        sar r11d, 14
        movzx r10d, word[r14]
        cmp r11d, r10d
        jl tgl_LBB6_45
        mov r10d, r9d
        and r10d, 16711680
        mov ecx, edx
        mov edx, r15d
        mov r15d, ebx
        shr r15d, 8
        and r15d, 65280
        or r15d, r10d
        mov r10d, r12d
        shr r10d, 16
        or r10d, r15d
        mov r15d, edx
        mov edx, ecx
        mov rcx, qword[rbp - 80]
        mov dword[rax], r10d
        mov word[r14], r11w
tgl_LBB6_45:
        add edi, r15d
        add r9d, dword[rbp - 44]
        add ebx, dword[rbp - 64]
        add r12d, edx
        lea r10, [r14 + 2]
        test r8d, r8d
        lea r14, [r14 + 2*rcx]
        mov r11d, dword[rbp - 48]
        cmovg r11d, r13d
        cmovle r14, r10
        push 4
        pop r10
        cmovg r10d, dword[rbp - 56]
        add r8d, r11d
        movsxd r10, r10d
        add rax, r10
        dec esi
        test esi, esi
        jg tgl_LBB6_43
        jmp tgl_LBB6_59
tgl_LBB6_22:
        idiv ebx
        mov edx, r8d
        add r8d, r8d
        lea edx, [rdi + 2*rdx]
        add r14d, r14d
        mov r15d, r11d
        dec r15d
        lea edi, [4*r11 - 4]
        movsxd r11, r15d
        push -4
        pop r15
tgl_LBB6_23:
        mov r12d, esi
        sar r12d, 14
        movzx r13d, word[r10]
        cmp r12d, r13d
        jl tgl_LBB6_25
        mov dword[r9], ecx
        mov word[r10], r12w
tgl_LBB6_25:
        add esi, eax
        lea r12, [r10 - 2]
        test edx, edx
        lea r10, [r10 + 2*r11]
        mov r13d, r8d
        cmovg r13d, r14d
        cmovle r10, r12
        mov r12d, r15d
        cmovg r12d, edi
        add edx, r13d
        movsxd r12, r12d
        add r9, r12
        dec ebx
        jns tgl_LBB6_23
        jmp tgl_LBB6_59
tgl_LBB6_51:
        idiv r8d
        mov dword[rbp - 64], eax
        mov eax, ecx
        cdq
        idiv r8d
        mov dword[rbp - 48], eax
        mov eax, r10d
        cdq
        idiv r8d
        mov r10d, eax
        mov eax, dword[rbp - 44]
        cdq
        idiv r8d
        mov dword[rbp - 80], eax
        mov ecx, r13d
        add r13d, r13d
        lea edx, [rsi + 2*rcx]
        add r11d, r11d
        mov dword[rbp - 44], r11d
        mov rax, qword[rbp - 56]
        mov ecx, eax
        dec ecx
        lea eax, [4*rax - 4]
        movsxd rcx, ecx
        mov r11, qword[rbp - 72]
tgl_LBB6_52:
        mov esi, edi
        sar esi, 14
        movzx r15d, word[r14]
        cmp esi, r15d
        jl tgl_LBB6_54
        mov r15d, r9d
        and r15d, 16711680
        mov dword[rbp - 56], r8d
        mov r8, rcx
        mov ecx, eax
        mov eax, r10d
        mov r10, r11
        mov r11, r13
        mov r13d, ebx
        shr r13d, 8
        and r13d, 65280
        or r13d, r15d
        mov r15d, r12d
        shr r15d, 16
        or r15d, r13d
        mov r13, r11
        mov r11, r10
        mov r10d, eax
        mov eax, ecx
        mov rcx, r8
        mov r8d, dword[rbp - 56]
        mov dword[r11], r15d
        mov word[r14], si
tgl_LBB6_54:
        add edi, dword[rbp - 64]
        add r9d, dword[rbp - 48]
        add ebx, r10d
        add r12d, dword[rbp - 80]
        lea rsi, [r14 - 2]
        test edx, edx
        lea r14, [r14 + 2*rcx]
        mov r15d, r13d
        cmovg r15d, dword[rbp - 44]
        cmovle r14, rsi
        push -4
        pop rsi
        cmovg esi, eax
        add edx, r15d
        movsxd rsi, esi
        add r11, rsi
        dec r8d
        jns tgl_LBB6_52
tgl_LBB6_59:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ZB_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        mov r12d, dword[rsi + 20]
        mov r9d, r12d
        shl r9d, 8
        mov ecx, 16711680
        mov eax, r9d
        and eax, ecx
        mov r11d, dword[rsi + 24]
        mov ebx, 65280
        mov r8d, r11d
        and r8d, ebx
        or r8d, eax
        mov r14d, dword[rsi + 28]
        mov eax, r14d
        sar eax, 8
        or eax, r8d
        mov r8d, dword[rdx + 20]
        mov dword[rbp - 48], r8d
        shl r8d, 8
        and ecx, r8d
        mov r10d, dword[rdx + 24]
        and ebx, r10d
        or ebx, ecx
        mov ecx, dword[rdx + 28]
        mov r15d, ecx
        sar r15d, 8
        or r15d, ebx
        mov ebx, dword[rsi + 4]
        mov r13d, dword[rdx + 4]
        cmp eax, r15d
        jne tgl_LBB7_25
        cmp ebx, r13d
        jle tgl_LBB7_2
tgl_LBB7_7:
        mov r14d, ebx
        mov r8, rsi
        jmp tgl_LBB7_8
tgl_LBB7_25:
        cmp ebx, r13d
        jle tgl_LBB7_26
tgl_LBB7_31:
        mov dword[rbp - 44], ecx
        mov r15d, ebx
        mov r14, rsi
        jmp tgl_LBB7_32
tgl_LBB7_2:
        jne tgl_LBB7_3
        mov ecx, dword[rsi]
        cmp ecx, dword[rdx]
        jg tgl_LBB7_7
        mov r14d, ebx
        jmp tgl_LBB7_4
tgl_LBB7_26:
        jne tgl_LBB7_27
        mov eax, dword[rsi]
        cmp eax, dword[rdx]
        jg tgl_LBB7_31
        mov r8d, r9d
        mov dword[rbp - 44], r14d
        mov r10d, r11d
        mov dword[rbp - 48], r12d
        mov r15d, ebx
        jmp tgl_LBB7_28
tgl_LBB7_3:
        mov r14d, r13d
tgl_LBB7_4:
        mov r13d, ebx
        mov r8, rdx
        mov rdx, rsi
tgl_LBB7_8:
        mov ecx, dword[rdi + 8]
        imul ecx, r13d
        movsxd rsi, ecx
        add rsi, qword[rdi + 24]
        mov ebx, dword[rdx]
        lea ecx, [4*rbx]
        movsxd rcx, ecx
        add rcx, rsi
        mov r11d, dword[r8]
        mov r8d, r11d
        sub r8d, ebx
        mov edx, r14d
        sub edx, r13d
        mov esi, r8d
        or esi, edx
        je tgl_LBB7_9
        mov esi, dword[rdi]
        test r8d, r8d
        jle tgl_LBB7_18
        mov r10d, r8d
        lea r9d, [4*rsi + 4]
        sub r10d, edx
        jge tgl_LBB7_12
        shl esi, 2
        add r8d, r8d
        mov r11d, r8d
        sub r11d, edx
        add r10d, r10d
        not r14d
        add r14d, r13d
tgl_LBB7_15:
        mov dword[rcx], eax
        mov edx, r10d
        mov ebx, r9d
        test r11d, r11d
        jg tgl_LBB7_17
        mov edx, r8d
        mov ebx, esi
tgl_LBB7_17:
        add r11d, edx
        movsxd rdx, ebx
        add rcx, rdx
        inc r14d
        jne tgl_LBB7_15
        jmp tgl_LBB7_45
tgl_LBB7_9:
        mov dword[rcx], eax
        jmp tgl_LBB7_45
tgl_LBB7_27:
        mov r8d, r9d
        mov dword[rbp - 44], r14d
        mov r10d, r11d
        mov dword[rbp - 48], r12d
        mov r15d, r13d
tgl_LBB7_28:
        mov r13d, ebx
        mov r14, rdx
        mov rdx, rsi
tgl_LBB7_32:
        mov eax, dword[rdi + 8]
        imul eax, r13d
        cdqe
        add rax, qword[rdi + 24]
        mov esi, dword[rdx]
        lea edx, [4*rsi]
        movsxd r9, edx
        add r9, rax
        mov ecx, dword[r14]
        mov r12d, ecx
        sub r12d, esi
        mov ebx, r15d
        sub ebx, r13d
        mov eax, r12d
        or eax, ebx
        je tgl_LBB7_33
        mov eax, dword[rdi]
        mov qword[rbp - 56], rax
        mov edi, r10d
        shl edi, 8
        mov edx, dword[rbp - 44]
        mov r11d, edx
        shl r11d, 8
        test r12d, r12d
        jle tgl_LBB7_40
        mov qword[rbp - 72], rsi
        mov dword[rbp - 60], r13d
        mov eax, dword[r14 + 20]
        mov esi, dword[r14 + 24]
        sub eax, dword[rbp - 48]
        shl eax, 8
        sub esi, r10d
        shl esi, 8
        mov r10d, dword[r14 + 28]
        sub r10d, edx
        shl r10d, 8
        mov r14d, r12d
        mov rdx, qword[rbp - 56]
        lea r13d, [4*rdx + 4]
        sub r14d, ebx
        jge tgl_LBB7_36
        mov rcx, qword[rbp - 56]
        shl ecx, 2
        mov qword[rbp - 56], rcx
        cdq
        idiv ebx
        mov ecx, eax
        mov eax, esi
        cdq
        idiv ebx
        mov esi, eax
        mov eax, r10d
        cdq
        idiv ebx
        add r12d, r12d
        mov edx, r12d
        sub edx, ebx
        add r14d, r14d
        not r15d
        add r15d, dword[rbp - 60]
tgl_LBB7_39:
        mov r10d, r8d
        and r10d, 16711680
        mov ebx, edi
        shr ebx, 8
        and ebx, 65280
        or ebx, r10d
        mov r10d, r11d
        shr r10d, 16
        or r10d, ebx
        add r8d, ecx
        add edi, esi
        add r11d, eax
        test edx, edx
        mov ebx, r12d
        cmovg ebx, r14d
        mov dword[r9], r10d
        mov r10, qword[rbp - 56]
        cmovg r10d, r13d
        add edx, ebx
        movsxd r10, r10d
        add r9, r10
        inc r15d
        jne tgl_LBB7_39
        jmp tgl_LBB7_45
tgl_LBB7_33:
        and r8d, 16711680
        and r10d, 65280
        or r10d, r8d
        mov eax, dword[rbp - 44]
        shr eax, 8
        movzx eax, ax
        or eax, r10d
        mov dword[r9], eax
        jmp tgl_LBB7_45
tgl_LBB7_18:
        mov edi, r8d
        neg edi
        lea r9d, [r8 + rdx]
        lea r10d, [4*rsi - 4]
        cmp edx, edi
        jle tgl_LBB7_19
        shl esi, 2
        add edi, edi
        mov r8d, edi
        sub r8d, edx
        add r9d, r9d
        neg r9d
        inc edx
tgl_LBB7_22:
        mov dword[rcx], eax
        mov r11d, r9d
        mov ebx, r10d
        test r8d, r8d
        jg tgl_LBB7_24
        mov r11d, edi
        mov ebx, esi
tgl_LBB7_24:
        add r8d, r11d
        movsxd r11, ebx
        add rcx, r11
        dec edx
        test edx, edx
        jg tgl_LBB7_22
        jmp tgl_LBB7_45
tgl_LBB7_40:
        mov r15d, r12d
        neg r15d
        mov eax, dword[r14 + 20]
        mov esi, dword[r14 + 24]
        sub eax, dword[rbp - 48]
        shl eax, 8
        sub esi, r10d
        shl esi, 8
        mov r13d, dword[r14 + 28]
        sub r13d, edx
        shl r13d, 8
        lea r10d, [r12 + rbx]
        mov rcx, qword[rbp - 56]
        lea r14d, [4*rcx - 4]
        cmp ebx, r15d
        jle tgl_LBB7_41
        mov rcx, qword[rbp - 56]
        shl ecx, 2
        mov qword[rbp - 56], rcx
        cdq
        idiv ebx
        mov ecx, eax
        mov eax, esi
        cdq
        idiv ebx
        mov esi, eax
        mov eax, r13d
        cdq
        idiv ebx
        add r15d, r15d
        mov edx, r15d
        sub edx, ebx
        add r10d, r10d
        neg r10d
        inc ebx
tgl_LBB7_44:
        mov r12d, r8d
        and r12d, 16711680
        mov r13d, edi
        shr r13d, 8
        and r13d, 65280
        or r13d, r12d
        mov r12d, r11d
        shr r12d, 16
        or r12d, r13d
        mov dword[r9], r12d
        add r8d, ecx
        add edi, esi
        add r11d, eax
        test edx, edx
        mov r12d, r15d
        cmovg r12d, r10d
        mov r13, qword[rbp - 56]
        cmovg r13d, r14d
        add edx, r12d
        movsxd r12, r13d
        add r9, r12
        dec ebx
        test ebx, ebx
        jg tgl_LBB7_44
        jmp tgl_LBB7_45
tgl_LBB7_12:
        lea esi, [rdx + rdx]
        mov edi, esi
        sub edi, r8d
        sub edx, r8d
        add edx, edx
        not r11d
        add r11d, ebx
        push 4
        pop r8
tgl_LBB7_13:
        test edi, edi
        mov r10d, esi
        cmovg r10d, edx
        mov dword[rcx], eax
        mov ebx, r8d
        cmovg ebx, r9d
        add edi, r10d
        movsxd r10, ebx
        add rcx, r10
        inc r11d
        jne tgl_LBB7_13
        jmp tgl_LBB7_45
tgl_LBB7_36:
        cdq
        idiv r12d
        mov r15d, eax
        mov eax, esi
        cdq
        idiv r12d
        mov esi, eax
        mov eax, r10d
        cdq
        idiv r12d
        lea edx, [rbx + rbx]
        mov r14d, edx
        sub r14d, r12d
        sub ebx, r12d
        add ebx, ebx
        not ecx
        add ecx, dword[rbp - 72]
tgl_LBB7_37:
        mov r12d, r8d
        and r12d, 16711680
        mov r10d, edi
        shr r10d, 8
        and r10d, 65280
        or r10d, r12d
        mov r12d, r11d
        shr r12d, 16
        or r12d, r10d
        add r8d, r15d
        add edi, esi
        add r11d, eax
        test r14d, r14d
        mov r10d, edx
        cmovg r10d, ebx
        mov dword[r9], r12d
        push 4
        pop r12
        cmovg r12d, r13d
        add r14d, r10d
        movsxd r10, r12d
        add r9, r10
        inc ecx
        jne tgl_LBB7_37
        jmp tgl_LBB7_45
tgl_LBB7_19:
        mov esi, edx
        add edx, edx
        lea esi, [r8 + 2*rsi]
        add r9d, r9d
        push -4
        pop r8
tgl_LBB7_20:
        test esi, esi
        mov r11d, edx
        cmovg r11d, r9d
        mov dword[rcx], eax
        mov ebx, r8d
        cmovg ebx, r10d
        add esi, r11d
        movsxd r11, ebx
        add rcx, r11
        dec edi
        jns tgl_LBB7_20
        jmp tgl_LBB7_45
tgl_LBB7_41:
        cdq
        idiv r15d
        mov ecx, eax
        mov eax, esi
        cdq
        idiv r15d
        mov esi, eax
        mov eax, r13d
        cdq
        idiv r15d
        mov edx, ebx
        add ebx, ebx
        lea edx, [r12 + 2*rdx]
        add r10d, r10d
tgl_LBB7_42:
        mov r12d, r8d
        and r12d, 16711680
        mov r13d, edi
        shr r13d, 8
        and r13d, 65280
        or r13d, r12d
        mov r12d, r11d
        shr r12d, 16
        or r12d, r13d
        add r8d, ecx
        add edi, esi
        add r11d, eax
        test edx, edx
        mov r13d, ebx
        cmovg r13d, r10d
        mov dword[r9], r12d
        push -4
        pop r12
        cmovg r12d, r14d
        add edx, r13d
        movsxd r12, r12d
        add r9, r12
        dec r15d
        jns tgl_LBB7_42
tgl_LBB7_45:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ClipLine1:
        push rbp
        mov rbp, rsp
        xorps xmm2, xmm2
        ucomiss xmm0, xmm2
        jbe tgl_LBB8_5
        divss xmm1, xmm0
        ucomiss xmm1, dword[rsi]
        ja tgl_LBB8_2
        ucomiss xmm1, dword[rdi]
        jbe tgl_LBB8_10
        movss dword[rdi], xmm1
        jmp tgl_LBB8_10
tgl_LBB8_5:
        ucomiss xmm2, xmm0
        jbe tgl_LBB8_9
        divss xmm1, xmm0
        movss xmm0, dword[rdi]
        ucomiss xmm0, xmm1
        ja tgl_LBB8_2
        movss xmm0, dword[rsi]
        ucomiss xmm0, xmm1
        jbe tgl_LBB8_10
        movss dword[rsi], xmm1
        jmp tgl_LBB8_10
tgl_LBB8_9:
        xorps xmm0, xmm0
        ucomiss xmm1, xmm0
        jbe tgl_LBB8_10
tgl_LBB8_2:
        xor eax, eax
        jmp tgl_LBB8_11
tgl_LBB8_10:
        push 1
        pop rax
tgl_LBB8_11:
        pop rbp
        ret
interpolate:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rsi + 80]
        movss xmm2, dword[rdx + 80]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 80], xmm2
        movss xmm1, dword[rsi + 84]
        movss xmm2, dword[rdx + 84]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 84], xmm2
        movss xmm1, dword[rsi + 88]
        movss xmm2, dword[rdx + 88]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 88], xmm2
        movss xmm1, dword[rsi + 92]
        movss xmm2, dword[rdx + 92]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 92], xmm2
        movss xmm1, dword[rsi + 48]
        movss xmm2, dword[rdx + 48]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 48], xmm2
        movss xmm1, dword[rsi + 52]
        movss xmm2, dword[rdx + 52]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 52], xmm2
        movss xmm1, dword[rsi + 56]
        movss xmm2, dword[rdx + 56]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 56], xmm2
        pop rbp
        ret
        align 16
tgl_LCPI10_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
clip_xmin:
        push rbp
        mov rbp, rsp
        movss xmm5, dword[rdx]
        movss xmm3, dword[rdx + 4]
        movss xmm6, dword[rsi]
        movss xmm7, dword[rsi + 4]
        subss xmm5, xmm6
        movss xmm4, dword[rdx + 8]
        movss xmm1, dword[rdx + 12]
        movss xmm0, dword[rsi + 12]
        subss xmm1, xmm0
        addss xmm5, xmm1
        movaps xmm2, dqword[tgl_LCPI10_0]
        xorps xmm6, xmm2
        subss xmm6, xmm0
        divss xmm6, xmm5
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm5
        andnps xmm0, xmm6
        subss xmm4, dword[rsi + 8]
        subss xmm3, xmm7
        mulss xmm3, xmm0
        addss xmm3, xmm7
        movss dword[rdi + 4], xmm3
        mulss xmm4, xmm0
        addss xmm4, dword[rsi + 8]
        movss dword[rdi + 8], xmm4
        movaps xmm3, xmm0
        mulss xmm3, xmm1
        addss xmm3, dword[rsi + 12]
        movss dword[rdi + 12], xmm3
        xorps xmm3, xmm2
        movss dword[rdi], xmm3
        pop rbp
        ret
clip_xmax:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rdx]
        movss xmm1, dword[rdx + 4]
        movss xmm2, dword[rsi]
        movss xmm3, dword[rsi + 4]
        subss xmm0, xmm2
        movss xmm4, dword[rdx + 8]
        movss xmm5, dword[rdx + 12]
        movss xmm6, dword[rsi + 12]
        subss xmm5, xmm6
        movaps xmm7, xmm5
        subss xmm7, xmm0
        subss xmm2, xmm6
        divss xmm2, xmm7
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm7
        andnps xmm0, xmm2
        subss xmm4, dword[rsi + 8]
        subss xmm1, xmm3
        mulss xmm1, xmm0
        addss xmm1, xmm3
        movss dword[rdi + 4], xmm1
        mulss xmm4, xmm0
        addss xmm4, dword[rsi + 8]
        movss dword[rdi + 8], xmm4
        movaps xmm1, xmm0
        mulss xmm1, xmm5
        addss xmm1, dword[rsi + 12]
        movss dword[rdi + 12], xmm1
        movss dword[rdi], xmm1
        pop rbp
        ret
        align 16
tgl_LCPI12_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
clip_ymin:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[rdx]
        movss xmm5, dword[rdx + 4]
        movss xmm6, dword[rsi]
        movss xmm7, dword[rsi + 4]
        subss xmm5, xmm7
        movss xmm4, dword[rdx + 8]
        movss xmm1, dword[rdx + 12]
        movss xmm0, dword[rsi + 12]
        subss xmm1, xmm0
        addss xmm5, xmm1
        movaps xmm3, dqword[tgl_LCPI12_0]
        xorps xmm7, xmm3
        subss xmm7, xmm0
        divss xmm7, xmm5
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm5
        andnps xmm0, xmm7
        subss xmm4, dword[rsi + 8]
        subss xmm2, xmm6
        mulss xmm2, xmm0
        addss xmm2, xmm6
        movss dword[rdi], xmm2
        mulss xmm4, xmm0
        addss xmm4, dword[rsi + 8]
        movss dword[rdi + 8], xmm4
        movaps xmm2, xmm0
        mulss xmm2, xmm1
        addss xmm2, dword[rsi + 12]
        movss dword[rdi + 12], xmm2
        xorps xmm2, xmm3
        movss dword[rdi + 4], xmm2
        pop rbp
        ret
clip_ymax:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdx]
        movss xmm0, dword[rdx + 4]
        movss xmm2, dword[rsi]
        movss xmm3, dword[rsi + 4]
        subss xmm0, xmm3
        movss xmm4, dword[rdx + 8]
        movss xmm5, dword[rdx + 12]
        movss xmm6, dword[rsi + 12]
        subss xmm5, xmm6
        movaps xmm7, xmm5
        subss xmm7, xmm0
        subss xmm3, xmm6
        divss xmm3, xmm7
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm7
        andnps xmm0, xmm3
        subss xmm4, dword[rsi + 8]
        subss xmm1, xmm2
        mulss xmm1, xmm0
        addss xmm1, xmm2
        movss dword[rdi], xmm1
        mulss xmm4, xmm0
        addss xmm4, dword[rsi + 8]
        movss dword[rdi + 8], xmm4
        movaps xmm1, xmm0
        mulss xmm1, xmm5
        addss xmm1, dword[rsi + 12]
        movss dword[rdi + 12], xmm1
        movss dword[rdi + 4], xmm1
        pop rbp
        ret
        align 16
tgl_LCPI14_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
clip_zmin:
        push rbp
        mov rbp, rsp
        movss xmm4, dword[rsi]
        movss xmm5, dword[rdx]
        movss xmm1, dword[rdx + 4]
        movsd xmm6, qword[rdx + 8]
        movsd xmm0, qword[rsi + 8]
        subps xmm6, xmm0
        movaps xmm3, xmm6
        shufps xmm3, xmm6, 85
        addss xmm6, xmm3
        movaps xmm2, dqword[tgl_LCPI14_0]
        movaps xmm7, xmm0
        xorps xmm7, xmm2
        shufps xmm0, xmm0, 85
        subss xmm7, xmm0
        divss xmm7, xmm6
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm6
        andnps xmm0, xmm7
        subss xmm1, dword[rsi + 4]
        subss xmm5, xmm4
        mulss xmm5, xmm0
        addss xmm5, xmm4
        movss dword[rdi], xmm5
        mulss xmm1, xmm0
        addss xmm1, dword[rsi + 4]
        movss dword[rdi + 4], xmm1
        movaps xmm1, xmm0
        mulss xmm1, xmm3
        addss xmm1, dword[rsi + 12]
        movss dword[rdi + 12], xmm1
        xorps xmm1, xmm2
        movss dword[rdi + 8], xmm1
        pop rbp
        ret
clip_zmax:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[rsi]
        movss xmm3, dword[rdx]
        movss xmm1, dword[rdx + 4]
        movsd xmm0, qword[rdx + 8]
        movsd xmm4, qword[rsi + 8]
        subps xmm0, xmm4
        movaps xmm5, xmm0
        shufps xmm5, xmm0, 85
        movaps xmm6, xmm5
        subss xmm6, xmm0
        movaps xmm0, xmm4
        shufps xmm0, xmm4, 85
        subss xmm4, xmm0
        divss xmm4, xmm6
        xorps xmm0, xmm0
        cmpeqss xmm0, xmm6
        andnps xmm0, xmm4
        subss xmm1, dword[rsi + 4]
        subss xmm3, xmm2
        mulss xmm3, xmm0
        addss xmm3, xmm2
        movss dword[rdi], xmm3
        mulss xmm1, xmm0
        addss xmm1, dword[rsi + 4]
        movss dword[rdi + 4], xmm1
        movaps xmm1, xmm0
        mulss xmm1, xmm5
        addss xmm1, dword[rsi + 12]
        movss dword[rdi + 12], xmm1
        movss dword[rdi + 8], xmm1
        pop rbp
        ret
gl_draw_triangle:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 96]
        mov r8d, dword[rdx + 96]
        mov r9d, dword[rcx + 96]
        mov r10d, r8d
        or r10d, eax
        or r10d, r9d
        je tgl_LBB16_3
        and r8d, eax
        test r8d, r9d
        jne tgl_LBB16_4
        xor r8d, r8d
        pop rbp
        jmp gl_draw_triangle_clip
tgl_LBB16_3:
        movq xmm0, qword[rcx + 100]
        movq xmm1, qword[rdx + 100]
        movdqa xmm2, xmm1
        punpckldq xmm2, xmm0
        movd xmm3, dword[rsi + 100]
        pshufd xmm3, xmm3, 80
        psubd xmm2, xmm3
        cvtdq2ps xmm2, xmm2
        punpckldq xmm0, xmm1
        pshufd xmm0, xmm0, 238
        movd xmm1, dword[rsi + 104]
        pshufd xmm1, xmm1, 80
        psubd xmm0, xmm1
        cvtdq2ps xmm0, xmm0
        mulps xmm0, xmm2
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 85
        subss xmm0, xmm1
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne tgl_LBB16_5
        jp tgl_LBB16_5
tgl_LBB16_4:
        pop rbp
        ret
tgl_LBB16_5:
        xor eax, eax
        ucomiss xmm1, xmm0
        seta al
        mov r8d, dword[rdi + 2828]
        cmp dword[rdi + 2840], 0
        je tgl_LBB16_9
        mov r9d, dword[rdi + 2836]
        cmp r9d, 1028
        je tgl_LBB16_12
        cmp r9d, 1029
        jne tgl_LBB16_4
        cmp r8d, eax
        jne tgl_LBB16_10
        jmp tgl_LBB16_4
tgl_LBB16_9:
        cmp r8d, eax
        je tgl_LBB16_13
tgl_LBB16_10:
        mov rax, qword[rdi + 2848]
        jmp tgl_LBB16_11
tgl_LBB16_12:
        cmp r8d, eax
        jne tgl_LBB16_4
tgl_LBB16_13:
        mov rax, qword[rdi + 2856]
tgl_LBB16_11:
        pop rbp
        jmp rax
gl_draw_triangle_clip:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        mov r14, rcx
        mov r12, rdx
        mov r15, rsi
        mov rbx, rdi
        mov edx, dword[rsi + 96]
        mov eax, dword[r12 + 96]
        mov esi, dword[rcx + 96]
        mov edi, eax
        or edi, edx
        or edi, esi
        je tgl_LBB17_18
        mov ecx, eax
        and ecx, edx
        test ecx, esi
        jne tgl_LBB17_17
        cmp r8d, 7
        push 6
        pop r13
        cmovge r13d, r8d
        push 1
        pop r9
        mov ecx, r8d
tgl_LBB17_3:
        cmp ecx, 5
        jg tgl_LBB17_7
        mov r10d, r9d
        shl r10d, cl
        bt edi, ecx
        jb tgl_LBB17_5
        inc ecx
        jmp tgl_LBB17_3
tgl_LBB17_18:
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        mov rcx, r14
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gl_draw_triangle
tgl_LBB17_7:
        cmp r8d, 7
        jl tgl_LBB17_17
        mov ecx, r13d
        shl r9d, cl
        mov r10d, r9d
        jmp tgl_LBB17_9
tgl_LBB17_5:
        mov r13d, ecx
tgl_LBB17_9:
        mov ecx, eax
        xor ecx, edx
        xor ecx, esi
        test r10d, ecx
        je tgl_LBB17_13
        test r10d, edx
        jne tgl_LBB17_12
        test r10d, eax
        mov rax, r12
        cmove rax, r14
        cmove r14, r15
        cmove r15, r12
        mov r12, r14
        mov r14, r15
        mov r15, rax
tgl_LBB17_12:
        movsxd r13, r13d
        lea rdi, [rbp - 116]
        lea rsi, [r15 + 80]
        mov qword[rbp - 48], rsi
        lea rdx, [r12 + 80]
        lea rax, [clip_proc]
        call qword[rax + 8*r13]
        lea rsi, [rbp - 196]
        mov rdi, rbx
        mov rdx, r15
        mov rcx, r12
        call updateTmp
        lea rdi, [rbp - 256]
        lea rdx, [r14 + 80]
        mov rsi, qword[rbp - 48]
        lea rax, [clip_proc]
        call qword[rax + 8*r13]
        lea rsi, [rbp - 336]
        mov rdi, rbx
        mov rdx, r15
        mov rcx, r14
        call updateTmp
        mov eax, dword[r15]
        lea rsi, [rbp - 196]
        mov dword[rsi], eax
        mov r15d, dword[r14]
        and dword[r14], 0
        inc r13d
        mov rdi, rbx
        mov rdx, r12
        mov rcx, r14
        mov r8d, r13d
        call gl_draw_triangle_clip
        lea rsi, [rbp - 336]
        and dword[rsi], 0
        lea rdx, [rbp - 196]
        and dword[rdx], 0
        mov dword[r14], r15d
        mov rdi, rbx
        mov rcx, r14
        mov r8d, r13d
        jmp tgl_LBB17_16
tgl_LBB17_13:
        test r10d, edx
        je tgl_LBB17_15
        test r10d, eax
        mov rax, r14
        cmove rax, r12
        cmove r12, r15
        cmove r15, r14
        mov r14, r12
        mov r12, r15
        mov r15, rax
tgl_LBB17_15:
        movsxd rax, r13d
        mov qword[rbp - 48], rax
        lea rdi, [rbp - 116]
        lea rsi, [r15 + 80]
        mov qword[rbp - 56], rsi
        lea rdx, [r12 + 80]
        mov rax, qword[rbp - 48]
        lea rcx, [clip_proc]
        call qword[rcx + 8*rax]
        lea rsi, [rbp - 196]
        mov rdi, rbx
        mov rdx, r15
        mov rcx, r12
        call updateTmp
        lea rdi, [rbp - 256]
        lea rdx, [r14 + 80]
        mov rsi, qword[rbp - 56]
        mov rax, qword[rbp - 48]
        lea rcx, [clip_proc]
        call qword[rcx + 8*rax]
        lea r12, [rbp - 336]
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        mov rcx, r14
        call updateTmp
        lea rdx, [rbp - 196]
        mov dword[rdx], 1
        mov eax, dword[r14]
        mov dword[r12], eax
        inc r13d
        mov rdi, rbx
        mov rsi, r15
        mov rcx, r12
        mov r8d, r13d
tgl_LBB17_16:
        call gl_draw_triangle_clip
tgl_LBB17_17:
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gl_draw_triangle_select:
        push rbp
        mov rbp, rsp
        mov esi, dword[rsi + 108]
        mov edx, dword[rdx + 108]
        mov ecx, dword[rcx + 108]
        pop rbp
        jmp gl_add_select1
gl_draw_triangle_fill:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 2520], 0
        je tgl_LBB19_1
        mov rax, qword[rdi]
        mov r8, qword[rdi + 2512]
        mov r8, qword[r8]
        mov qword[rax + 56], r8
        mov rdi, qword[rdi]
        add rsi, 100
        add rdx, 100
        add rcx, 100
        pop rbp
        jmp ZB_fillTriangleMappingPerspective
tgl_LBB19_1:
        add rsi, 100
        add rdx, 100
        add rcx, 100
        cmp dword[rdi + 2832], 7425
        mov rdi, qword[rdi]
        jne tgl_LBB19_2
        pop rbp
        jmp ZB_fillTriangleSmooth
tgl_LBB19_2:
        pop rbp
        jmp ZB_fillTriangleFlat
ZB_setTexture:
        push rbp
        mov rbp, rsp
        mov qword[rdi + 56], rsi
        pop rbp
        ret
        align 4
tgl_LCPI21_0:
        dd 0x3f800000
tgl_LCPI21_1:
        dd 0x41000000
        align 16
tgl_LCPI21_2:
        dd 4177920
        dd 1069547520
        db 4 dup 0
        db 4 dup 0
tgl_LCPI21_3:
        dd 4177920
        dd 1069547520
        dd 0
        dd 0
ZB_fillTriangleMappingPerspective:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 208
        mov eax, dword[rdx + 4]
        cmp eax, dword[rsi + 4]
        mov r8, rdx
        cmovl r8, rsi
        cmovl rsi, rdx
        mov qword[rbp - 176], rdi
        mov eax, dword[rcx + 4]
        mov edx, dword[rsi + 4]
        cmp eax, edx
        jge tgl_LBB21_2
        mov r9, rsi
        mov rsi, rcx
        jmp tgl_LBB21_3
tgl_LBB21_2:
        cmp eax, dword[r8 + 4]
        mov rdi, rcx
        cmovl rdi, r8
        mov r9, r8
        cmovl r9, rcx
        mov eax, edx
        mov edx, dword[r9 + 4]
        mov r8, rdi
tgl_LBB21_3:
        mov qword[rbp - 96], r9
        movd xmm0, dword[r9]
        movd xmm1, edx
        punpckldq xmm1, xmm0
        mov qword[rbp - 128], rsi
        movd xmm2, dword[rsi]
        movd xmm3, eax
        movdqa xmm0, xmm3
        punpckldq xmm0, xmm2
        psubd xmm1, xmm0
        cvtdq2ps xmm0, xmm1
        mov qword[rbp - 136], r8
        movq xmm1, qword[r8]
        punpckldq xmm2, xmm3
        psubd xmm1, xmm2
        cvtdq2ps xmm11, xmm1
        movaps xmm2, xmm0
        mulps xmm2, xmm11
        movaps xmm5, xmm2
        shufps xmm5, xmm2, 85
        subss xmm5, xmm2
        xorps xmm1, xmm1
        ucomiss xmm5, xmm1
        jne tgl_LBB21_4
        jp tgl_LBB21_4
tgl_LBB21_48:
        add rsp, 208
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB21_4:
        movss xmm3, dword[tgl_LCPI21_0]
        movaps xmm2, xmm3
        divss xmm2, xmm5
        movaps xmm7, xmm2
        mulss xmm7, xmm0
        shufps xmm0, xmm0, 85
        mulss xmm0, xmm2
        movaps xmm6, xmm2
        mulss xmm6, xmm11
        shufps xmm11, xmm11, 85
        mulss xmm11, xmm2
        mov rdi, qword[rbp - 96]
        mov eax, dword[rdi + 8]
        mov rdx, qword[rbp - 128]
        mov ecx, dword[rdx + 8]
        sub eax, ecx
        cvtsi2ss xmm8, eax
        mov rsi, qword[rbp - 136]
        mov eax, dword[rsi + 8]
        sub eax, ecx
        cvtsi2ss xmm9, eax
        movaps xmm5, xmm11
        mulss xmm5, xmm8
        movaps xmm10, xmm7
        mulss xmm10, xmm9
        subss xmm5, xmm10
        cvttss2si r10d, xmm5
        mulss xmm9, xmm0
        mulss xmm8, xmm6
        subss xmm9, xmm8
        cvttss2si eax, xmm9
        mov dword[rbp - 104], eax
        cvtsi2ss xmm8, ecx
        movsd xmm9, qword[rdx + 12]
        cvtdq2ps xmm9, xmm9
        unpcklps xmm8, xmm8
        mulps xmm8, xmm9
        movlps qword[rdx + 32], xmm8
        cvtsi2ss xmm8, dword[rdi + 8]
        movsd xmm9, qword[rdi + 12]
        cvtdq2ps xmm9, xmm9
        unpcklps xmm8, xmm8
        mulps xmm8, xmm9
        movlps qword[rdi + 32], xmm8
        cvtsi2ss xmm9, dword[rsi + 8]
        movsd xmm8, qword[rsi + 12]
        cvtdq2ps xmm8, xmm8
        shufps xmm9, xmm9, 0
        mulps xmm9, xmm8
        movlps qword[rsi + 32], xmm9
        movsd xmm8, qword[rdx + 32]
        subps xmm9, xmm8
        movsd xmm10, qword[rdi + 32]
        subps xmm10, xmm8
        shufps xmm11, xmm11, 0
        mulps xmm11, xmm10
        shufps xmm7, xmm7, 0
        mulps xmm7, xmm9
        subps xmm11, xmm7
        movaps xmm8, xmm11
        shufps xmm8, xmm11, 85
        shufps xmm0, xmm0, 0
        mulps xmm0, xmm9
        shufps xmm6, xmm6, 0
        mulps xmm6, xmm10
        subps xmm0, xmm6
        mov eax, dword[rdx + 4]
        mov rdx, qword[rbp - 176]
        mov ecx, dword[rdx + 8]
        imul ecx, eax
        movsxd rcx, ecx
        add rcx, qword[rdx + 24]
        mov qword[rbp - 64], rcx
        imul eax, dword[rdx]
        cdqe
        add rax, rax
        add rax, qword[rdx + 16]
        mov qword[rbp - 56], rax
        mov r15, qword[rdx + 56]
        cvttps2dq xmm5, xmm5
        cvtdq2ps xmm5, xmm5
        movss xmm9, dword[tgl_LCPI21_1]
        movaps xmm6, xmm5
        mulss xmm6, xmm9
        movaps xmm7, xmm11
        mulss xmm7, xmm9
        mulss xmm8, xmm9
        unpcklps xmm7, xmm8
        lea eax, [r10 + r10]
        mov qword[rbp - 248], rax
        lea eax, [r10 + 2*r10]
        mov qword[rbp - 240], rax
        lea eax, [4*r10]
        mov qword[rbp - 232], rax
        lea eax, [r10 + 4*r10]
        mov qword[rbp - 224], rax
        imul eax, r10d, 6
        mov qword[rbp - 216], rax
        imul eax, r10d, 7
        mov qword[rbp - 208], rax
        movss dword[rbp - 100], xmm2
        ucomiss xmm2, xmm1
        mov rax, rdi
        cmova rax, rsi
        mov qword[rbp - 200], rax
        cmova rsi, rdi
        mov qword[rbp - 192], rsi
        shufps xmm5, xmm5, 0
        movq xmm8, qword[tgl_LCPI21_3]
        lea ecx, [8*r10]
        xor eax, eax
        mov qword[rbp - 168], rdx
        mov qword[rbp - 160], rdx
tgl_LBB21_5:
        cmp eax, 2
        je tgl_LBB21_48
        mov qword[rbp - 88], rax
        test eax, eax
        je tgl_LBB21_7
        mov r11, rsi
        mov rax, qword[rbp - 136]
        mov edi, dword[rax + 4]
        mov rsi, qword[rbp - 96]
        sub edi, dword[rsi + 4]
        lea r13d, [rdi + 1]
        xorps xmm1, xmm1
        movss xmm10, dword[rbp - 100]
        ucomiss xmm10, xmm1
        mov rbx, rsi
        mov rdx, rax
        jbe tgl_LBB21_9
        jmp tgl_LBB21_14
tgl_LBB21_7:
        mov rax, qword[rbp - 96]
        mov r13d, dword[rax + 4]
        mov rbx, qword[rbp - 128]
        mov eax, dword[rbx + 4]
        sub r13d, eax
        mov rdx, qword[rbp - 200]
        mov edi, dword[rdx + 4]
        sub edi, eax
        mov r9, rbx
        mov r8, qword[rbp - 192]
tgl_LBB21_9:
        mov dword[rbp - 44], 0
        mov r11d, dword[rbx]
        mov eax, 0
        test edi, edi
        jle tgl_LBB21_11
        mov eax, dword[rdx]
        sub eax, r11d
        shl eax, 16
        cdq
        idiv edi
tgl_LBB21_11:
        mov edx, eax
        sar edx, 16
        lea esi, [rdx + 1]
        mov dword[rbp - 112], esi
        mov esi, edx
        imul esi, r10d
        add esi, dword[rbp - 104]
        mov qword[rbp - 160], rsi
        add esi, r10d
        mov dword[rbp - 108], esi
        movzx eax, ax
        mov dword[rbp - 116], eax
        mov qword[rbp - 168], rdx
        cvtsi2ss xmm9, edx
        mov r14d, dword[rbx + 8]
        movsd xmm2, qword[rbx + 32]
        shufps xmm9, xmm9, 0
        mulps xmm9, xmm11
        addps xmm9, xmm0
        movaps xmm4, xmm11
        addps xmm4, xmm9
        mov rax, qword[rbp - 88]
        test eax, eax
        je tgl_LBB21_13
        mov qword[rbp - 152], r8
        mov qword[rbp - 144], r9
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        mov rsi, r11
        jmp tgl_LBB21_18
tgl_LBB21_13:
        mov edi, dword[r8 + 4]
        sub edi, dword[r9 + 4]
        mov dword[rbp - 44], 0
        mov rax, r8
        mov rsi, r9
tgl_LBB21_14:
        mov qword[rbp - 144], rsi
        mov r12d, dword[rsi]
        test edi, edi
        mov qword[rbp - 152], rax
        jle tgl_LBB21_15
        mov eax, dword[rax]
        sub eax, r12d
        shl eax, 16
        cdq
        idiv edi
        mov dword[rbp - 68], eax
        jmp tgl_LBB21_17
tgl_LBB21_15:
        mov dword[rbp - 68], 0
tgl_LBB21_17:
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        mov rax, qword[rbp - 88]
        mov rsi, r11
        shl r12d, 16
        jmp tgl_LBB21_18
tgl_LBB21_19:
        mov dword[rbp - 76], r13d
        mov dword[rbp - 80], r12d
        mov eax, r12d
        sar eax, 16
        cvtsi2ss xmm12, r14d
        sub eax, esi
        lea edx, [4*rsi]
        movsxd rdx, edx
        add rdx, r8
        mov qword[rbp - 184], rsi
        movsxd rdi, esi
        lea rdi, [r9 + 2*rdi]
        mov dword[rbp - 72], r14d
        movaps xmm10, xmm2
tgl_LBB21_20:
        movaps xmm14, xmm3
        divss xmm14, xmm12
        shufps xmm14, xmm14, 0
        movaps xmm13, xmm10
        mulps xmm13, xmm14
        cvttps2dq xmm15, xmm13
        mulps xmm13, xmm5
        movaps xmm1, xmm11
        subps xmm1, xmm13
        mulps xmm1, xmm14
        cvttps2dq xmm14, xmm1
        cmp eax, 6
        jle tgl_LBB21_21
        mov r8d, r14d
        shr r8d, 14
        movzx r11d, word[rdi]
        cmp r8d, r11d
        jb tgl_LBB21_28
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm13, xmm1, 85
        por xmm13, xmm1
        movd r11d, xmm13
        shr r11d, 12
        mov r11d, dword[r15 + r11]
        mov dword[rdx], r11d
        mov word[rdi], r8w
tgl_LBB21_28:
        lea r8d, [r10 + r14]
        paddd xmm15, xmm14
        shr r8d, 14
        movzx r11d, word[rdi + 2]
        cmp r8d, r11d
        jb tgl_LBB21_30
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm13, xmm1, 85
        por xmm13, xmm1
        movd r11d, xmm13
        shr r11d, 12
        mov r11d, dword[r15 + r11]
        mov dword[rdx + 4], r11d
        mov word[rdi + 2], r8w
tgl_LBB21_30:
        mov rsi, qword[rbp - 248]
        lea r8d, [rsi + r14]
        paddd xmm15, xmm14
        shr r8d, 14
        movzx r11d, word[rdi + 4]
        cmp r8d, r11d
        jb tgl_LBB21_32
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm13, xmm1, 85
        por xmm13, xmm1
        movd r11d, xmm13
        shr r11d, 12
        mov r11d, dword[r15 + r11]
        mov dword[rdx + 8], r11d
        mov word[rdi + 4], r8w
tgl_LBB21_32:
        mov rsi, qword[rbp - 240]
        lea r8d, [rsi + r14]
        paddd xmm15, xmm14
        shr r8d, 14
        movzx r11d, word[rdi + 6]
        cmp r8d, r11d
        jb tgl_LBB21_34
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm13, xmm1, 85
        por xmm13, xmm1
        movd r11d, xmm13
        shr r11d, 12
        mov r11d, dword[r15 + r11]
        mov dword[rdx + 12], r11d
        mov word[rdi + 6], r8w
tgl_LBB21_34:
        mov rsi, qword[rbp - 232]
        lea r8d, [rsi + r14]
        paddd xmm15, xmm14
        shr r8d, 14
        movzx r11d, word[rdi + 8]
        cmp r8d, r11d
        jb tgl_LBB21_36
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm13, xmm1, 85
        por xmm13, xmm1
        movd r11d, xmm13
        shr r11d, 12
        mov r11d, dword[r15 + r11]
        mov dword[rdx + 16], r11d
        mov word[rdi + 8], r8w
tgl_LBB21_36:
        mov rsi, qword[rbp - 224]
        lea r11d, [rsi + r14]
        paddd xmm15, xmm14
        movd r9d, xmm15
        pshufd xmm1, xmm15, 85
        movd r12d, xmm1
        shr r11d, 14
        movzx r8d, word[rdi + 10]
        cmp r11d, r8d
        jb tgl_LBB21_38
        mov r8d, r12d
        and r8d, 1069547520
        mov r13d, r9d
        and r13d, 4177920
        or r13d, r8d
        shr r13d, 12
        mov r8d, dword[r15 + r13]
        mov dword[rdx + 20], r8d
        mov word[rdi + 10], r11w
tgl_LBB21_38:
        movd r13d, xmm14
        pshufd xmm1, xmm14, 85
        movd r11d, xmm1
        mov rsi, qword[rbp - 216]
        lea r8d, [rsi + r14]
        add r9d, r13d
        add r12d, r11d
        shr r8d, 14
        movzx esi, word[rdi + 12]
        cmp r8d, esi
        jb tgl_LBB21_40
        mov esi, r12d
        and esi, 1069547520
        mov ebx, r9d
        and ebx, 4177920
        or ebx, esi
        shr ebx, 12
        mov esi, dword[r15 + rbx]
        mov dword[rdx + 24], esi
        mov word[rdi + 12], r8w
tgl_LBB21_40:
        mov rsi, qword[rbp - 208]
        lea r8d, [rsi + r14]
        shr r8d, 14
        movzx esi, word[rdi + 14]
        cmp r8d, esi
        jb tgl_LBB21_42
        add r12d, r11d
        add r9d, r13d
        and r12d, 1069547520
        and r9d, 4177920
        or r9d, r12d
        shr r9d, 12
        mov esi, dword[r15 + r9]
        mov dword[rdx + 28], esi
        mov word[rdi + 14], r8w
tgl_LBB21_42:
        addss xmm12, xmm6
        add r14d, ecx
        add rdi, 16
        add rdx, 32
        add eax, -8
        addps xmm10, xmm7
        jmp tgl_LBB21_20
tgl_LBB21_21:
        xor ebx, ebx
tgl_LBB21_22:
        test eax, eax
        js tgl_LBB21_43
        mov r8d, r14d
        shr r8d, 14
        movzx esi, word[rdi + rbx]
        cmp r8d, esi
        jb tgl_LBB21_25
        movdqa xmm1, xmm15
        pand xmm1, xmm8
        pshufd xmm10, xmm1, 85
        por xmm10, xmm1
        movd esi, xmm10
        shr esi, 12
        mov esi, dword[r15 + rsi]
        mov dword[rdx + 2*rbx], esi
        mov word[rdi + rbx], r8w
tgl_LBB21_25:
        add r14d, r10d
        paddd xmm15, xmm14
        dec eax
        add rbx, 2
        jmp tgl_LBB21_22
tgl_LBB21_43:
        mov eax, dword[rbp - 44]
        add eax, dword[rbp - 116]
        test eax, eax
        jle tgl_LBB21_44
        add eax, -65536
        mov dword[rbp - 44], eax
        mov eax, dword[rbp - 112]
        mov edx, dword[rbp - 108]
        movaps xmm12, xmm4
        jmp tgl_LBB21_46
tgl_LBB21_44:
        mov dword[rbp - 44], eax
        mov rax, qword[rbp - 168]
        mov rdx, qword[rbp - 160]
        movaps xmm12, xmm9
tgl_LBB21_46:
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        mov rsi, qword[rbp - 184]
        mov r12d, dword[rbp - 80]
        mov r13d, dword[rbp - 76]
        mov r14d, dword[rbp - 72]
        dec r13d
        addps xmm2, xmm12
        add r14d, edx
        add esi, eax
        add r12d, dword[rbp - 68]
        mov rdx, qword[rbp - 176]
        movsxd rax, dword[rdx + 8]
        add r8, rax
        movsxd rax, dword[rdx]
        lea r9, [r9 + 2*rax]
        mov rax, qword[rbp - 88]
tgl_LBB21_18:
        test r13d, r13d
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], r9
        jg tgl_LBB21_19
        inc eax
        mov r8, qword[rbp - 152]
        mov r9, qword[rbp - 144]
        jmp tgl_LBB21_5
        align 4
tgl_LCPI22_0:
        dd 0x3f800000
ZB_fillTriangleSmooth:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov eax, dword[rdx + 4]
        cmp eax, dword[rsi + 4]
        mov r8, rdx
        cmovl r8, rsi
        cmovl rsi, rdx
        mov qword[rbp - 128], rdi
        mov eax, dword[rcx + 4]
        mov edx, dword[rsi + 4]
        cmp eax, edx
        jge tgl_LBB22_2
        mov r9, rsi
        mov rsi, rcx
        jmp tgl_LBB22_3
tgl_LBB22_2:
        cmp eax, dword[r8 + 4]
        mov rdi, rcx
        cmovl rdi, r8
        mov r9, r8
        cmovl r9, rcx
        mov eax, edx
        mov edx, dword[r9 + 4]
        mov r8, rdi
tgl_LBB22_3:
        mov qword[rbp - 80], r9
        movd xmm0, dword[r9]
        movd xmm1, edx
        punpckldq xmm1, xmm0
        mov qword[rbp - 104], rsi
        movd xmm0, dword[rsi]
        movd xmm2, eax
        movdqa xmm3, xmm2
        punpckldq xmm3, xmm0
        psubd xmm1, xmm3
        cvtdq2ps xmm5, xmm1
        mov qword[rbp - 112], r8
        movq xmm1, qword[r8]
        punpckldq xmm0, xmm2
        psubd xmm1, xmm0
        cvtdq2ps xmm4, xmm1
        movaps xmm0, xmm5
        mulps xmm0, xmm4
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        subss xmm2, xmm0
        xorps xmm0, xmm0
        ucomiss xmm2, xmm0
        jne tgl_LBB22_4
        jp tgl_LBB22_4
tgl_LBB22_41:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB22_4:
        movss xmm1, dword[tgl_LCPI22_0]
        divss xmm1, xmm2
        movaps xmm6, xmm1
        mulss xmm6, xmm5
        shufps xmm5, xmm5, 85
        mulss xmm5, xmm1
        movaps xmm7, xmm1
        mulss xmm7, xmm4
        shufps xmm4, xmm4, 85
        mulss xmm4, xmm1
        mov r15, qword[rbp - 80]
        mov ecx, dword[r15 + 8]
        mov edx, dword[r15 + 20]
        mov rbx, qword[rbp - 104]
        mov esi, dword[rbx + 8]
        mov edi, dword[rbx + 20]
        sub ecx, esi
        mov r14, qword[rbp - 112]
        mov r8d, dword[r14 + 8]
        mov r9d, dword[r14 + 20]
        sub r8d, esi
        sub edx, edi
        sub r9d, edi
        movd xmm2, ecx
        movd xmm3, edx
        punpckldq xmm3, xmm2
        cvtdq2ps xmm2, xmm3
        movd xmm3, r8d
        movd xmm8, r9d
        punpckldq xmm8, xmm3
        cvtdq2ps xmm3, xmm8
        shufps xmm5, xmm5, 0
        movaps xmm8, xmm5
        mulps xmm8, xmm3
        shufps xmm7, xmm7, 0
        movaps xmm9, xmm7
        mulps xmm9, xmm2
        subps xmm8, xmm9
        shufps xmm4, xmm4, 0
        mulps xmm2, xmm4
        shufps xmm6, xmm6, 0
        mulps xmm3, xmm6
        subps xmm2, xmm3
        cvttps2dq xmm2, xmm2
        movd r10d, xmm2
        pshufd xmm3, xmm2, 85
        movd r11d, xmm3
        cvttps2dq xmm0, xmm8
        movaps dqword[rbp - 224], xmm0
        movq xmm8, qword[r15 + 24]
        movq xmm9, qword[rbx + 24]
        psubd xmm8, xmm9
        cvtdq2ps xmm8, xmm8
        movq xmm10, qword[r14 + 24]
        psubd xmm10, xmm9
        cvtdq2ps xmm9, xmm10
        mulps xmm5, xmm9
        mulps xmm7, xmm8
        subps xmm5, xmm7
        mulps xmm4, xmm8
        mulps xmm6, xmm9
        subps xmm4, xmm6
        cvttps2dq xmm4, xmm4
        pshufd xmm6, xmm4, 85
        movd esi, xmm6
        movd edi, xmm4
        mov rdx, qword[rbp - 128]
        mov ecx, dword[rdx + 8]
        imul ecx, eax
        movsxd r8, ecx
        add r8, qword[rdx + 24]
        imul eax, dword[rdx]
        movsxd r12, eax
        add r12, r12
        add r12, qword[rdx + 16]
        cvttps2dq xmm5, xmm5
        lea eax, [r11 + r11]
        mov qword[rbp - 208], rax
        add edi, edi
        mov dword[rbp - 92], edi
        add esi, esi
        mov dword[rbp - 96], esi
        lea eax, [r11 + 2*r11]
        mov qword[rbp - 200], rax
        movdqa xmm6, xmm4
        paddd xmm6, xmm4
        paddd xmm6, xmm4
        movdqa xmm7, xmm4
        pslld xmm7, 2
        xorps xmm0, xmm0
        ucomiss xmm1, xmm0
        mov rax, r15
        cmova rax, r14
        mov qword[rbp - 168], rax
        cmova r14, r15
        mov qword[rbp - 160], r14
        mov eax, r10d
        shl eax, 9
        mov qword[rbp - 192], rax
        mov r9d, r10d
        shl r9d, 10
        imul eax, r10d, 768
        mov qword[rbp - 184], rax
        shl r10d, 8
        lea r15d, [4*r11]
        xor ecx, ecx
        mov qword[rbp - 120], rax
tgl_LBB22_5:
        cmp ecx, 2
        je tgl_LBB22_41
        mov qword[rbp - 56], r12
        test ecx, ecx
        mov qword[rbp - 136], rcx
        je tgl_LBB22_7
        mov r13, rax
        mov r14, rdi
        mov rax, qword[rbp - 112]
        mov r12d, dword[rax + 4]
        mov rcx, qword[rbp - 80]
        sub r12d, dword[rcx + 4]
        lea esi, [r12 + 1]
        pxor xmm3, xmm3
        ucomiss xmm1, xmm3
        mov rdi, rcx
        mov rdx, rax
        mov qword[rbp - 72], rax
        mov rax, rcx
        mov rcx, qword[rbp - 136]
        jbe tgl_LBB22_9
        jmp tgl_LBB22_14
tgl_LBB22_7:
        mov rax, qword[rbp - 80]
        mov esi, dword[rax + 4]
        mov rdi, qword[rbp - 104]
        mov eax, dword[rdi + 4]
        sub esi, eax
        mov rdx, qword[rbp - 168]
        mov r12d, dword[rdx + 4]
        sub r12d, eax
        mov r13, rdi
        mov rbx, qword[rbp - 160]
tgl_LBB22_9:
        mov dword[rbp - 44], 0
        mov r14d, dword[rdi]
        mov eax, 0
        test r12d, r12d
        jle tgl_LBB22_11
        mov eax, dword[rdx]
        sub eax, r14d
        shl eax, 16
        cdq
        idiv r12d
tgl_LBB22_11:
        mov edx, eax
        sar edx, 16
        lea r12d, [rdx + 1]
        mov dword[rbp - 84], r12d
        movzx eax, ax
        mov dword[rbp - 88], eax
        mov qword[rbp - 120], rdx
        movd xmm10, edx
        pshufd xmm8, xmm2, 245
        pmuludq xmm8, xmm10
        pshufd xmm9, xmm8, 232
        movdqa xmm8, xmm10
        pmuludq xmm8, xmm2
        pshufd xmm8, xmm8, 232
        punpckldq xmm8, xmm9
        paddd xmm8, dqword[rbp - 224]
        movdqa xmm9, xmm8
        paddd xmm9, xmm2
        pshufd xmm11, xmm4, 245
        pmuludq xmm11, xmm10
        pshufd xmm11, xmm11, 232
        pmuludq xmm10, xmm4
        pshufd xmm10, xmm10, 232
        punpckldq xmm10, xmm11
        paddd xmm10, xmm5
        movq xmm0, qword[rdi + 24]
        movdqa xmm12, xmm10
        paddd xmm12, xmm4
        movd xmm14, dword[rdi + 8]
        movd xmm13, dword[rdi + 20]
        punpckldq xmm13, xmm14
        test ecx, ecx
        je tgl_LBB22_13
        mov qword[rbp - 72], rbx
        mov rax, r13
        mov r12, qword[rbp - 56]
        mov rdi, r14
        mov r13d, dword[rbp - 48]
        jmp tgl_LBB22_18
tgl_LBB22_13:
        mov r12d, dword[rbx + 4]
        sub r12d, dword[r13 + 4]
        mov dword[rbp - 44], 0
        mov qword[rbp - 72], rbx
        mov rax, r13
tgl_LBB22_14:
        mov r13d, dword[rax]
        test r12d, r12d
        mov rdi, r14
        jle tgl_LBB22_15
        mov rbx, rax
        mov rax, qword[rbp - 72]
        mov eax, dword[rax]
        sub eax, r13d
        shl eax, 16
        cdq
        idiv r12d
        mov dword[rbp - 60], eax
        mov rax, rbx
        jmp tgl_LBB22_17
tgl_LBB22_15:
        mov dword[rbp - 60], 0
tgl_LBB22_17:
        mov r12, qword[rbp - 56]
        shl r13d, 16
tgl_LBB22_18:
        mov qword[rbp - 176], rax
tgl_LBB22_19:
        test esi, esi
        mov dword[rbp - 48], r13d
        jle tgl_LBB22_40
        mov dword[rbp - 64], esi
        mov eax, r13d
        sar eax, 16
        sub eax, edi
        lea ecx, [4*rdi]
        movsxd rdx, ecx
        mov qword[rbp - 152], r8
        add rdx, r8
        mov qword[rbp - 144], rdi
        movsxd rcx, edi
        mov qword[rbp - 56], r12
        lea r12, [r12 + 2*rcx]
        movd edi, xmm13
        pshufd xmm14, xmm13, 85
        movd ebx, xmm14
        shl edi, 8
        movdqa xmm11, xmm0
tgl_LBB22_21:
        cmp eax, 2
        jle tgl_LBB22_22
        mov ecx, ebx
        shr ecx, 14
        movzx esi, word[r12]
        pshufd xmm15, xmm11, 85
        movd r13d, xmm11
        cmp ecx, esi
        jb tgl_LBB22_29
        mov esi, edi
        and esi, 16711680
        mov r14d, r13d
        and r14d, 65280
        or r14d, esi
        movd esi, xmm15
        shr esi, 8
        or esi, r14d
        mov dword[rdx], esi
        mov word[r12], cx
tgl_LBB22_29:
        lea ecx, [r11 + rbx]
        shr ecx, 14
        movzx esi, word[r12 + 2]
        cmp ecx, esi
        jb tgl_LBB22_31
        movdqa xmm14, xmm11
        paddd xmm14, xmm4
        pshufd xmm3, xmm14, 85
        movd esi, xmm3
        movd r14d, xmm14
        lea r8d, [r10 + rdi]
        and r8d, 16711680
        and r14d, 65280
        or r14d, r8d
        shr esi, 8
        or esi, r14d
        mov dword[rdx + 4], esi
        mov word[r12 + 2], cx
tgl_LBB22_31:
        mov rcx, qword[rbp - 208]
        add ecx, ebx
        shr ecx, 14
        movzx esi, word[r12 + 4]
        cmp ecx, esi
        jb tgl_LBB22_33
        movd esi, xmm15
        add esi, dword[rbp - 96]
        add r13d, dword[rbp - 92]
        mov r8, qword[rbp - 192]
        add r8d, edi
        and r8d, 16711680
        and r13d, 65280
        or r13d, r8d
        shr esi, 8
        or esi, r13d
        mov dword[rdx + 8], esi
        mov word[r12 + 4], cx
tgl_LBB22_33:
        mov rcx, qword[rbp - 200]
        add ecx, ebx
        shr ecx, 14
        movzx esi, word[r12 + 6]
        cmp ecx, esi
        jb tgl_LBB22_35
        movdqa xmm3, xmm11
        paddd xmm3, xmm6
        mov rsi, qword[rbp - 184]
        add esi, edi
        and esi, 16711680
        movd r8d, xmm3
        and r8d, 65280
        or r8d, esi
        pshufd xmm3, xmm3, 85
        movd esi, xmm3
        shr esi, 8
        or esi, r8d
        mov dword[rdx + 12], esi
        mov word[r12 + 6], cx
tgl_LBB22_35:
        add ebx, r15d
        paddd xmm11, xmm7
        add r12, 8
        add rdx, 16
        add eax, -4
        add edi, r9d
        jmp tgl_LBB22_21
tgl_LBB22_22:
        xor r14d, r14d
tgl_LBB22_23:
        test eax, eax
        js tgl_LBB22_36
        mov ecx, ebx
        shr ecx, 14
        movzx esi, word[r12 + r14]
        cmp ecx, esi
        jb tgl_LBB22_26
        mov esi, edi
        and esi, 16711680
        movd r8d, xmm11
        and r8d, 65280
        or r8d, esi
        pshufd xmm3, xmm11, 85
        movd esi, xmm3
        shr esi, 8
        or esi, r8d
        mov dword[rdx + 2*r14], esi
        mov word[r12 + r14], cx
tgl_LBB22_26:
        add ebx, r11d
        paddd xmm11, xmm4
        dec eax
        add r14, 2
        add edi, r10d
        jmp tgl_LBB22_23
tgl_LBB22_36:
        mov eax, dword[rbp - 44]
        add eax, dword[rbp - 88]
        test eax, eax
        jle tgl_LBB22_37
        add eax, -65536
        mov dword[rbp - 44], eax
        mov eax, dword[rbp - 84]
        movdqa xmm14, xmm12
        movdqa xmm15, xmm9
        jmp tgl_LBB22_39
tgl_LBB22_37:
        mov dword[rbp - 44], eax
        mov rax, qword[rbp - 120]
        movdqa xmm14, xmm10
        movdqa xmm15, xmm8
tgl_LBB22_39:
        mov r8, qword[rbp - 152]
        mov r12, qword[rbp - 56]
        mov rdi, qword[rbp - 144]
        mov r13d, dword[rbp - 48]
        mov esi, dword[rbp - 64]
        dec esi
        paddd xmm0, xmm14
        paddd xmm13, xmm15
        add edi, eax
        add r13d, dword[rbp - 60]
        mov rcx, qword[rbp - 128]
        movsxd rax, dword[rcx + 8]
        add r8, rax
        movsxd rax, dword[rcx]
        lea r12, [r12 + 2*rax]
        mov rcx, qword[rbp - 136]
        mov rax, qword[rbp - 176]
        jmp tgl_LBB22_19
tgl_LBB22_40:
        inc ecx
        mov rbx, qword[rbp - 72]
        jmp tgl_LBB22_5
        align 4
tgl_LCPI23_0:
        dd 0x3f800000
ZB_fillTriangleFlat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 160
        mov eax, dword[rdx + 4]
        cmp eax, dword[rsi + 4]
        mov r8, rdx
        cmovl r8, rsi
        cmovl rsi, rdx
        mov qword[rbp - 160], rdi
        mov eax, dword[rcx + 4]
        mov edx, dword[rsi + 4]
        cmp eax, edx
        jge tgl_LBB23_2
        mov r9, rsi
        mov rsi, rcx
        jmp tgl_LBB23_3
tgl_LBB23_2:
        cmp eax, dword[r8 + 4]
        mov rdi, rcx
        cmovl rdi, r8
        mov r9, r8
        cmovl r9, rcx
        mov eax, edx
        mov edx, dword[r9 + 4]
        mov r8, rdi
tgl_LBB23_3:
        mov qword[rbp - 104], r9
        movd xmm0, dword[r9]
        movd xmm1, edx
        punpckldq xmm1, xmm0
        mov qword[rbp - 128], rsi
        movd xmm0, dword[rsi]
        movd xmm3, eax
        movdqa xmm2, xmm3
        punpckldq xmm2, xmm0
        psubd xmm1, xmm2
        cvtdq2ps xmm2, xmm1
        mov qword[rbp - 136], r8
        movq xmm1, qword[r8]
        punpckldq xmm0, xmm3
        psubd xmm1, xmm0
        cvtdq2ps xmm3, xmm1
        movaps xmm0, xmm2
        mulps xmm0, xmm3
        movaps xmm4, xmm0
        shufps xmm4, xmm0, 85
        subss xmm4, xmm0
        xorps xmm0, xmm0
        ucomiss xmm4, xmm0
        jne tgl_LBB23_4
        jp tgl_LBB23_4
tgl_LBB23_37:
        add rsp, 160
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB23_4:
        movss xmm1, dword[tgl_LCPI23_0]
        divss xmm1, xmm4
        movaps xmm4, xmm1
        mulss xmm4, xmm2
        shufps xmm2, xmm2, 85
        mulss xmm2, xmm1
        movaps xmm5, xmm1
        mulss xmm5, xmm3
        shufps xmm3, xmm3, 85
        mulss xmm3, xmm1
        mov r8, qword[rbp - 104]
        mov ecx, dword[r8 + 8]
        mov rdx, qword[rbp - 128]
        mov edx, dword[rdx + 8]
        sub ecx, edx
        cvtsi2ss xmm6, ecx
        mov rdi, qword[rbp - 136]
        mov ecx, dword[rdi + 8]
        sub ecx, edx
        cvtsi2ss xmm7, ecx
        mov ecx, dword[rdi + 20]
        mulss xmm3, xmm6
        mulss xmm4, xmm7
        subss xmm3, xmm4
        cvttss2si r10d, xmm3
        mulss xmm2, xmm7
        mulss xmm5, xmm6
        subss xmm2, xmm5
        cvttss2si edx, xmm2
        mov dword[rbp - 108], edx
        mov rsi, qword[rbp - 160]
        mov edx, dword[rsi + 8]
        imul edx, eax
        movsxd r9, edx
        add r9, qword[rsi + 24]
        imul eax, dword[rsi]
        movsxd rbx, eax
        add rbx, rbx
        add rbx, qword[rsi + 16]
        shl ecx, 8
        and ecx, 16711680
        movzx eax, byte[rdi + 25]
        shl eax, 8
        or eax, ecx
        mov r15d, dword[rdi + 28]
        sar r15d, 8
        or r15d, eax
        lea r12d, [r10 + r10]
        lea r13d, [r10 + 2*r10]
        lea r11d, [4*r10]
        ucomiss xmm1, xmm0
        mov rax, r8
        cmova rax, rdi
        mov qword[rbp - 200], rax
        cmova rdi, r8
        mov qword[rbp - 192], rdi
        xor eax, eax
        mov qword[rbp - 96], rcx
        mov qword[rbp - 168], rcx
        mov qword[rbp - 184], rcx
        mov qword[rbp - 176], rdx
tgl_LBB23_5:
        cmp eax, 2
        je tgl_LBB23_37
        mov dword[rbp - 44], ecx
        mov qword[rbp - 64], rbx
        mov qword[rbp - 80], rax
        test eax, eax
        je tgl_LBB23_7
        mov dword[rbp - 88], r14d
        mov rax, qword[rbp - 136]
        mov ebx, dword[rax + 4]
        mov rcx, qword[rbp - 104]
        sub ebx, dword[rcx + 4]
        lea edx, [rbx + 1]
        mov dword[rbp - 56], edx
        ucomiss xmm1, xmm0
        mov r14, rcx
        mov rdx, rax
        jbe tgl_LBB23_9
        jmp tgl_LBB23_14
tgl_LBB23_7:
        mov rax, qword[rbp - 104]
        mov ecx, dword[rax + 4]
        mov r14, qword[rbp - 128]
        mov eax, dword[r14 + 4]
        sub ecx, eax
        mov dword[rbp - 56], ecx
        mov rdx, qword[rbp - 200]
        mov ebx, dword[rdx + 4]
        sub ebx, eax
        mov rdi, r14
        mov rsi, qword[rbp - 192]
tgl_LBB23_9:
        mov qword[rbp - 96], 0
        mov r8d, dword[r14]
        mov eax, 0
        test ebx, ebx
        jle tgl_LBB23_11
        mov eax, dword[rdx]
        sub eax, r8d
        shl eax, 16
        cdq
        idiv ebx
tgl_LBB23_11:
        mov ecx, eax
        sar ecx, 16
        lea edx, [rcx + 1]
        mov dword[rbp - 116], edx
        mov qword[rbp - 184], rcx
        imul ecx, r10d
        add ecx, dword[rbp - 108]
        mov qword[rbp - 176], rcx
        add ecx, r10d
        mov dword[rbp - 112], ecx
        movzx eax, ax
        mov qword[rbp - 168], rax
        mov r14d, dword[r14 + 8]
        mov rax, qword[rbp - 80]
        test eax, eax
        je tgl_LBB23_13
        mov qword[rbp - 152], rsi
        mov qword[rbp - 144], rdi
        mov rbx, qword[rbp - 64]
        mov ecx, dword[rbp - 44]
        mov esi, dword[rbp - 56]
        jmp tgl_LBB23_18
tgl_LBB23_13:
        mov dword[rbp - 88], r14d
        mov ebx, dword[rsi + 4]
        sub ebx, dword[rdi + 4]
        mov qword[rbp - 96], 0
        mov rax, rsi
        mov rcx, rdi
tgl_LBB23_14:
        mov qword[rbp - 144], rcx
        mov ecx, dword[rcx]
        test ebx, ebx
        mov qword[rbp - 152], rax
        jle tgl_LBB23_15
        mov eax, dword[rax]
        sub eax, ecx
        shl eax, 16
        cdq
        idiv ebx
        mov dword[rbp - 68], eax
        jmp tgl_LBB23_17
tgl_LBB23_15:
        mov dword[rbp - 68], 0
tgl_LBB23_17:
        mov rbx, qword[rbp - 64]
        mov rax, qword[rbp - 80]
        mov esi, dword[rbp - 56]
        shl ecx, 16
        mov r14d, dword[rbp - 88]
        jmp tgl_LBB23_18
tgl_LBB23_19:
        mov dword[rbp - 44], ecx
        mov eax, ecx
        sar eax, 16
        sub eax, r8d
        lea edx, [4*r8]
        movsxd rdx, edx
        mov qword[rbp - 56], r9
        add rdx, r9
        mov qword[rbp - 88], r8
        movsxd rdi, r8d
        mov qword[rbp - 64], rbx
        lea rbx, [rbx + 2*rdi]
        mov r8d, r14d
tgl_LBB23_20:
        cmp eax, 2
        jle tgl_LBB23_21
        mov r9d, r14d
        shr r9d, 14
        movzx edi, word[rbx]
        cmp r9d, edi
        jb tgl_LBB23_28
        mov dword[rdx], r15d
        mov word[rbx], r9w
tgl_LBB23_28:
        lea r9d, [r10 + r14]
        shr r9d, 14
        movzx edi, word[rbx + 2]
        cmp r9d, edi
        jb tgl_LBB23_30
        mov dword[rdx + 4], r15d
        mov word[rbx + 2], r9w
tgl_LBB23_30:
        lea r9d, [r12 + r14]
        shr r9d, 14
        movzx edi, word[rbx + 4]
        cmp r9d, edi
        jb tgl_LBB23_32
        mov dword[rdx + 8], r15d
        mov word[rbx + 4], r9w
tgl_LBB23_32:
        lea r9d, [r14 + r13]
        shr r9d, 14
        movzx edi, word[rbx + 6]
        cmp r9d, edi
        jb tgl_LBB23_34
        mov dword[rdx + 12], r15d
        mov word[rbx + 6], r9w
tgl_LBB23_34:
        add r14d, r11d
        add rbx, 8
        add rdx, 16
        add eax, -4
        jmp tgl_LBB23_20
tgl_LBB23_21:
        xor r9d, r9d
tgl_LBB23_22:
        test eax, eax
        js tgl_LBB23_35
        mov edi, r14d
        shr edi, 14
        movzx ecx, word[rbx + r9]
        cmp edi, ecx
        jb tgl_LBB23_25
        mov dword[rdx + 2*r9], r15d
        mov word[rbx + r9], di
tgl_LBB23_25:
        add r14d, r10d
        dec eax
        add r9, 2
        jmp tgl_LBB23_22
tgl_LBB23_35:
        dec esi
        mov rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 168]
        lea eax, [rcx + rdx]
        test eax, eax
        lea ecx, [rcx + rdx - 65536]
        cmovle ecx, eax
        mov qword[rbp - 96], rcx
        mov rax, qword[rbp - 184]
        cmovg eax, dword[rbp - 116]
        mov rcx, qword[rbp - 176]
        cmovg ecx, dword[rbp - 112]
        mov r14d, r8d
        add r14d, ecx
        add eax, dword[rbp - 88]
        mov rdx, qword[rbp - 160]
        movsxd rcx, dword[rdx + 8]
        mov r9, qword[rbp - 56]
        add r9, rcx
        movsxd rcx, dword[rdx]
        mov rbx, qword[rbp - 64]
        lea rbx, [rbx + 2*rcx]
        mov ecx, dword[rbp - 44]
        add ecx, dword[rbp - 68]
        mov r8d, eax
        mov rax, qword[rbp - 80]
tgl_LBB23_18:
        test esi, esi
        jg tgl_LBB23_19
        inc eax
        mov rsi, qword[rbp - 152]
        mov rdi, qword[rbp - 144]
        jmp tgl_LBB23_5
gl_draw_triangle_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r12, rdx
        mov r14, rsi
        mov r15, rdi
        cmp dword[rdi + 3400], 0
        mov eax, dword[rsi]
        je tgl_LBB24_7
        test eax, eax
        je tgl_LBB24_3
        mov rdi, qword[r15]
        lea rsi, [r14 + 100]
        lea rdx, [r12 + 100]
        call ZB_line_z
tgl_LBB24_3:
        cmp dword[r12], 0
        je tgl_LBB24_5
        mov rdi, qword[r15]
        add r12, 100
        lea rdx, [rbx + 100]
        mov rsi, r12
        call ZB_line_z
tgl_LBB24_5:
        cmp dword[rbx], 0
        je tgl_LBB24_12
        mov rdi, qword[r15]
        add rbx, 100
        add r14, 100
        mov rsi, rbx
        mov rdx, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp ZB_line_z
tgl_LBB24_7:
        test eax, eax
        je tgl_LBB24_9
        mov rdi, qword[r15]
        lea rsi, [r14 + 100]
        lea rdx, [r12 + 100]
        call ZB_line
tgl_LBB24_9:
        cmp dword[r12], 0
        je tgl_LBB24_11
        mov rdi, qword[r15]
        add r12, 100
        lea rdx, [rbx + 100]
        mov rsi, r12
        call ZB_line
tgl_LBB24_11:
        cmp dword[rbx], 0
        je tgl_LBB24_12
        mov rdi, qword[r15]
        add rbx, 100
        add r14, 100
        mov rsi, rbx
        mov rdx, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp ZB_line
tgl_LBB24_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
gl_draw_triangle_point:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r15, rdx
        mov r14, rdi
        cmp dword[rsi], 0
        je tgl_LBB25_2
        mov rdi, qword[r14]
        add rsi, 100
        call ZB_plot
tgl_LBB25_2:
        cmp dword[r15], 0
        je tgl_LBB25_4
        mov rdi, qword[r14]
        add r15, 100
        mov rsi, r15
        call ZB_plot
tgl_LBB25_4:
        cmp dword[rbx], 0
        je tgl_LBB25_5
        mov rdi, qword[r14]
        add rbx, 100
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp ZB_plot
tgl_LBB25_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
glopNormal:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 8]
        movss xmm1, dword[rsi + 16]
        movss xmm2, dword[rsi + 24]
        movss dword[rdi + 3220], xmm0
        movss dword[rdi + 3224], xmm1
        movlps qword[rdi + 3228], xmm2
        pop rbp
        ret
glopTexCoord:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 3236], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rdi + 3240], xmm0
        movss xmm0, dword[rsi + 24]
        movss dword[rdi + 3244], xmm0
        movss xmm0, dword[rsi + 32]
        movss dword[rdi + 3248], xmm0
        pop rbp
        ret
glopEdgeFlag:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3252], eax
        pop rbp
        ret
glopColor:
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 3192], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rdi + 3196], xmm0
        movss xmm0, dword[rsi + 24]
        movss dword[rdi + 3200], xmm0
        movss xmm0, dword[rsi + 32]
        movss dword[rdi + 3204], xmm0
        mov eax, dword[rsi + 40]
        mov dword[rdi + 3208], eax
        mov eax, dword[rsi + 48]
        mov dword[rdi + 3212], eax
        mov eax, dword[rsi + 56]
        mov dword[rdi + 3216], eax
        cmp dword[rdi + 2500], 0
        je tgl_LBB29_2
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rax, [rbp - 64]
        mov dword[rax], 19
        mov ecx, dword[rdi + 2504]
        mov dword[rax + 8], ecx
        mov ecx, dword[rdi + 2508]
        mov dword[rax + 16], ecx
        movss xmm0, dword[rsi + 8]
        movss dword[rax + 24], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rax + 32], xmm0
        movss xmm0, dword[rsi + 24]
        movss dword[rax + 40], xmm0
        movss xmm0, dword[rsi + 32]
        movss dword[rax + 48], xmm0
        mov rsi, rax
        call glopMaterial
        add rsp, 64
        pop rbp
tgl_LBB29_2:
        ret
        align 4
tgl_LCPI30_0:
        dd 0x3c000000
tgl_LCPI30_1:
        dd 0x44800000
glopMaterial:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        mov eax, dword[rsi + 8]
        mov r14d, dword[rsi + 16]
        movss xmm1, dword[rsi + 24]
        movss dword[rbp - 32], xmm1
        movss xmm0, dword[rsi + 32]
        movss dword[rbp - 28], xmm0
        movss xmm0, dword[rsi + 40]
        movss dword[rbp - 24], xmm0
        movss xmm0, dword[rsi + 48]
        movss dword[rbp - 20], xmm0
        cmp eax, 1032
        jne tgl_LBB30_2
        mov dword[rsi + 8], 1028
        mov rdi, rbx
        movss dword[rbp - 36], xmm1
        call glopMaterial
        movss xmm1, dword[rbp - 36]
        mov eax, 2424
        jmp tgl_LBB30_3
tgl_LBB30_2:
        cmp eax, 1028
        mov ecx, 2348
        mov eax, 2424
        cmove rax, rcx
tgl_LBB30_3:
        add rbx, rax
        cmp r14d, 4608
        je tgl_LBB30_12
        cmp r14d, 4609
        je tgl_LBB30_15
        cmp r14d, 4610
        je tgl_LBB30_18
        cmp r14d, 5634
        je tgl_LBB30_21
        cmp r14d, 5633
        je tgl_LBB30_26
        cmp r14d, 5632
        jne tgl_LBB30_27
        xor eax, eax
tgl_LBB30_10:
        cmp rax, 4
        je tgl_LBB30_27
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax], xmm0
        inc rax
        jmp tgl_LBB30_10
tgl_LBB30_18:
        xor eax, eax
tgl_LBB30_19:
        cmp rax, 4
        je tgl_LBB30_27
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax + 48], xmm0
        inc rax
        jmp tgl_LBB30_19
tgl_LBB30_26:
        movss dword[rbx + 64], xmm1
        mulss xmm1, dword[tgl_LCPI30_0]
        mulss xmm1, dword[tgl_LCPI30_1]
        cvttss2si eax, xmm1
        mov dword[rbx + 68], eax
tgl_LBB30_27:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
tgl_LBB30_21:
        xor eax, eax
tgl_LBB30_22:
        cmp rax, 4
        je tgl_LBB30_23
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax + 32], xmm0
        inc rax
        jmp tgl_LBB30_22
tgl_LBB30_23:
        xor eax, eax
tgl_LBB30_24:
        cmp rax, 4
        je tgl_LBB30_27
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax + 16], xmm0
        inc rax
        jmp tgl_LBB30_24
tgl_LBB30_15:
        xor eax, eax
tgl_LBB30_16:
        cmp rax, 4
        je tgl_LBB30_27
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax + 32], xmm0
        inc rax
        jmp tgl_LBB30_16
tgl_LBB30_12:
        xor eax, eax
tgl_LBB30_13:
        cmp rax, 4
        je tgl_LBB30_27
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax + 16], xmm0
        inc rax
        jmp tgl_LBB30_13
        align 16
tgl_LCPI31_0:
        dq 0xbfe0000000000000
        dq 0xbfe0000000000000
tgl_LCPI31_1:
        dq 0x3fe0000000000000
        dq 0xbfe0000000000000
        align 8
tgl_LCPI31_2:
        dq 0x3fe0000000000000
gl_eval_viewport:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 2812], 1308622976
        cvtdq2pd xmm0, qword[rdi + 2784]
        addpd xmm0, dqword[tgl_LCPI31_0]
        movapd xmm1, dqword[tgl_LCPI31_1]
        mulpd xmm1, xmm0
        unpckhpd xmm0, xmm0
        cvtdq2pd xmm2, qword[rdi + 2776]
        mulsd xmm0, qword[tgl_LCPI31_2]
        cvtpd2ps xmm3, xmm1
        unpcklpd xmm1, xmm0
        addpd xmm1, xmm2
        cvtpd2ps xmm0, xmm1
        movlpd qword[rdi + 2804], xmm0
        movlpd qword[rdi + 2792], xmm3
        mov dword[rdi + 2800], -838860800
        pop rbp
        ret
glopBegin:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3260], eax
        mov dword[rdi + 3256], 1
        and qword[rdi + 3264], 0
        cmp dword[rdi + 2764], 0
        je tgl_LBB32_8
        cmp dword[rbx + 2340], 0
        je tgl_LBB32_3
        mov rsi, qword[rbx + 2600]
        lea r14, [rbp - 80]
        mov rdi, r14
        call gl_M4_Inv
        lea rdi, [rbx + 2636]
        mov rsi, r14
        call gl_M4_Transpose
tgl_LBB32_7:
        mov rdi, qword[rbx + 2616]
        call gl_M4_IsId
        xor eax, 1
        mov dword[rbx + 2772], eax
        and dword[rbx + 2764], 0
tgl_LBB32_8:
        cmp dword[rbx + 2816], 0
        je tgl_LBB32_10
        mov rdi, rbx
        call gl_eval_viewport
        and dword[rbx + 2816], 0
tgl_LBB32_10:
        cmp dword[rbx + 2864], 7170
        jne tgl_LBB32_12
        lea rax, [gl_draw_triangle_select]
        mov qword[rbx + 2848], rax
        jmp tgl_LBB32_13
tgl_LBB32_12:
        mov ecx, dword[rbx + 2824]
        mov edx, 6913
        cmp ecx, edx
        lea rsi, [gl_draw_triangle_line]
        lea rax, [gl_draw_triangle_fill]
        mov rdi, rax
        cmove rdi, rsi
        mov r8d, 6912
        cmp ecx, r8d
        lea rcx, [gl_draw_triangle_point]
        cmove rdi, rcx
        mov r9d, dword[rbx + 2820]
        cmp r9d, edx
        cmove rax, rsi
        mov qword[rbx + 2848], rdi
        cmp r9d, r8d
        cmove rax, rcx
tgl_LBB32_13:
        mov qword[rbx + 2856], rax
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
tgl_LBB32_3:
        lea rdi, [rbx + 2700]
        mov rdx, qword[rbx + 2600]
        mov rsi, qword[rbx + 2608]
        call gl_M4_Mul
        and dword[rbx + 2768], 0
        movss xmm1, dword[rbx + 2748]
        xorps xmm0, xmm0
        ucomiss xmm1, xmm0
        jne tgl_LBB32_7
        jp tgl_LBB32_7
        movss xmm1, dword[rbx + 2752]
        ucomiss xmm1, xmm0
        jne tgl_LBB32_7
        jp tgl_LBB32_7
        movss xmm0, dword[rbx + 2756]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne tgl_LBB32_7
        jp tgl_LBB32_7
        mov dword[rbx + 2768], 1
        jmp tgl_LBB32_7
gl_M4_Inv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        lea r14, [rbp - 80]
        push 64
        pop rdx
        mov rdi, r14
        call memcpy
        push 4
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        call Matrix_Inv
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
gl_M4_Transpose:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi]
        movss dword[rdi], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rdi + 4], xmm0
        movss xmm0, dword[rsi + 32]
        movss dword[rdi + 8], xmm0
        movss xmm0, dword[rsi + 48]
        movss dword[rdi + 12], xmm0
        movss xmm0, dword[rsi + 4]
        movss dword[rdi + 16], xmm0
        movss xmm0, dword[rsi + 20]
        movss dword[rdi + 20], xmm0
        movss xmm0, dword[rsi + 36]
        movss dword[rdi + 24], xmm0
        movss xmm0, dword[rsi + 52]
        movss dword[rdi + 28], xmm0
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 32], xmm0
        movss xmm0, dword[rsi + 24]
        movss dword[rdi + 36], xmm0
        movss xmm0, dword[rsi + 40]
        movss dword[rdi + 40], xmm0
        movss xmm0, dword[rsi + 56]
        movss dword[rdi + 44], xmm0
        movss xmm0, dword[rsi + 12]
        movss dword[rdi + 48], xmm0
        movss xmm0, dword[rsi + 28]
        movss dword[rdi + 52], xmm0
        movss xmm0, dword[rsi + 44]
        movss dword[rdi + 56], xmm0
        movss xmm0, dword[rsi + 60]
        movss dword[rdi + 60], xmm0
        pop rbp
        ret
gl_M4_Mul:
        push rbp
        mov rbp, rsp
        xor eax, eax
tgl_LBB35_1:
        cmp rax, 4
        je tgl_LBB35_9
        mov rcx, rax
        shl rcx, 4
        add rcx, rdi
        mov r8, rdx
        xor r9d, r9d
tgl_LBB35_3:
        cmp r9, 4
        je tgl_LBB35_8
        xorps xmm0, xmm0
        xor r10d, r10d
tgl_LBB35_5:
        cmp r10, 16
        je tgl_LBB35_7
        movss xmm1, dword[rsi + r10]
        mulss xmm1, dword[r8 + 4*r10]
        addss xmm0, xmm1
        add r10, 4
        jmp tgl_LBB35_5
tgl_LBB35_7:
        movss dword[rcx + 4*r9], xmm0
        inc r9
        add r8, 4
        jmp tgl_LBB35_3
tgl_LBB35_8:
        inc rax
        add rsi, 16
        jmp tgl_LBB35_1
tgl_LBB35_9:
        pop rbp
        ret
        align 4
tgl_LCPI36_0:
        dd 0x3f800000
gl_M4_IsId:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
        movss xmm0, dword[tgl_LCPI36_0]
        xorps xmm1, xmm1
        mov rdx, rdi
tgl_LBB36_1:
        cmp rcx, 4
        je tgl_LBB36_11
        mov rsi, rcx
        shl rsi, 4
        add rsi, rdi
        lea rsi, [rsi + 4*rcx]
        xor r8d, r8d
tgl_LBB36_3:
        cmp r8, 4
        je tgl_LBB36_9
        cmp rcx, r8
        jne tgl_LBB36_6
        movss xmm2, dword[rsi]
        ucomiss xmm2, xmm0
        jmp tgl_LBB36_7
tgl_LBB36_6:
        movss xmm2, dword[rdx + 4*r8]
        ucomiss xmm2, xmm1
tgl_LBB36_7:
        jne tgl_LBB36_10
        jp tgl_LBB36_10
        inc r8
        jmp tgl_LBB36_3
tgl_LBB36_9:
        inc rcx
        add rdx, 16
        jmp tgl_LBB36_1
tgl_LBB36_10:
        xor eax, eax
tgl_LBB36_11:
        pop rbp
        ret
glopVertex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rsi
        mov rbx, rdi
        movsxd r13, dword[rdi + 3264]
        mov ecx, dword[rdi + 3268]
        mov eax, dword[rdi + 3272]
        lea edx, [rcx + 1]
        mov dword[rdi + 3268], edx
        cmp r13d, eax
        mov qword[rbp - 56], rcx
        mov dword[rbp - 44], edx
        jge tgl_LBB37_2
        mov r12, qword[rbx + 3280]
        jmp tgl_LBB37_3
tgl_LBB37_2:
        lea ecx, [rax + rax]
        mov dword[rbx + 3272], ecx
        imul edi, eax, 280
        call gl_malloc
        mov r12, rax
        mov rsi, qword[rbx + 3280]
        imul rdx, r13, 140
        mov rdi, rax
        call memcpy
        mov rdi, qword[rbx + 3280]
        call free
        mov qword[rbx + 3280], r12
tgl_LBB37_3:
        imul rax, r13, 140
        lea r14, [r12 + rax]
        movss xmm0, dword[r15 + 8]
        movss dword[r12 + rax + 16], xmm0
        movss xmm3, dword[r15 + 16]
        movss dword[r12 + rax + 20], xmm3
        movss xmm5, dword[r15 + 24]
        movss dword[r12 + rax + 24], xmm5
        movss xmm1, dword[r15 + 32]
        movss dword[r12 + rax + 28], xmm1
        cmp dword[rbx + 2340], 0
        je tgl_LBB37_6
        mov rax, qword[rbx + 2600]
        movss xmm1, dword[rax]
        mulss xmm1, xmm0
        movsd xmm4, qword[rax + 4]
        unpcklps xmm3, xmm5
        mulps xmm4, xmm3
        addss xmm1, xmm4
        shufps xmm4, xmm4, 85
        addss xmm4, xmm1
        addss xmm4, dword[rax + 12]
        movss dword[r14 + 64], xmm4
        movss xmm2, dword[rax + 16]
        mulss xmm2, xmm0
        movsd xmm1, qword[rax + 20]
        mulps xmm1, xmm3
        addss xmm2, xmm1
        shufps xmm1, xmm1, 85
        addss xmm1, xmm2
        addss xmm1, dword[rax + 28]
        movss dword[r14 + 68], xmm1
        movss xmm2, dword[rax + 32]
        mulss xmm2, xmm0
        movsd xmm5, qword[rax + 36]
        mulps xmm5, xmm3
        addss xmm2, xmm5
        shufps xmm5, xmm5, 85
        addss xmm5, xmm2
        addss xmm5, dword[rax + 44]
        movss dword[r14 + 72], xmm5
        mulss xmm0, dword[rax + 48]
        movsd xmm2, qword[rax + 52]
        mulps xmm2, xmm3
        addss xmm0, xmm2
        shufps xmm2, xmm2, 85
        addss xmm2, xmm0
        addss xmm2, dword[rax + 60]
        movss dword[r14 + 76], xmm2
        mov rax, qword[rbx + 2608]
        movss xmm0, dword[rax]
        mulss xmm0, xmm4
        unpcklps xmm4, xmm1
        mulss xmm1, dword[rax + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rax + 8]
        mulss xmm0, xmm5
        addss xmm0, xmm1
        unpcklps xmm5, xmm2
        mulss xmm2, dword[rax + 12]
        addss xmm2, xmm0
        movss dword[r14 + 80], xmm2
        movsd xmm0, qword[rax + 16]
        movsd xmm1, qword[rax + 24]
        mulps xmm0, xmm4
        mulps xmm1, xmm5
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 85
        addss xmm2, xmm0
        addss xmm2, xmm1
        shufps xmm1, xmm1, 85
        addss xmm1, xmm2
        movss dword[r14 + 84], xmm1
        movsd xmm0, qword[rax + 32]
        movsd xmm2, qword[rax + 40]
        mulps xmm0, xmm4
        mulps xmm2, xmm5
        movaps xmm3, xmm0
        shufps xmm3, xmm0, 85
        addss xmm3, xmm0
        addss xmm3, xmm2
        shufps xmm2, xmm2, 85
        addss xmm2, xmm3
        movss dword[r14 + 88], xmm2
        movsd xmm0, qword[rax + 48]
        movsd xmm3, qword[rax + 56]
        mulps xmm0, xmm4
        mulps xmm3, xmm5
        movaps xmm4, xmm0
        shufps xmm4, xmm0, 85
        addss xmm4, xmm0
        addss xmm4, xmm3
        shufps xmm3, xmm3, 85
        addss xmm3, xmm4
        movss dword[r14 + 92], xmm3
        movss xmm0, dword[rbx + 3220]
        movss xmm4, dword[rbx + 3224]
        mulss xmm0, dword[rbx + 2636]
        mulss xmm4, dword[rbx + 2640]
        addss xmm4, xmm0
        movss xmm0, dword[rbx + 3228]
        mulss xmm0, dword[rbx + 2644]
        addss xmm0, xmm4
        movss dword[r14 + 4], xmm0
        movss xmm0, dword[rbx + 3220]
        movss xmm4, dword[rbx + 3224]
        mulss xmm0, dword[rbx + 2652]
        mulss xmm4, dword[rbx + 2656]
        addss xmm4, xmm0
        movss xmm0, dword[rbx + 3228]
        mulss xmm0, dword[rbx + 2660]
        addss xmm0, xmm4
        movss dword[r14 + 8], xmm0
        movss xmm0, dword[rbx + 3220]
        movss xmm4, dword[rbx + 3224]
        mulss xmm0, dword[rbx + 2668]
        mulss xmm4, dword[rbx + 2672]
        addss xmm4, xmm0
        movss xmm0, dword[rbx + 3228]
        mulss xmm0, dword[rbx + 2676]
        addss xmm0, xmm4
        movss dword[r14 + 12], xmm0
        cmp dword[rbx + 2844], 0
        je tgl_LBB37_10
        lea rdi, [r14 + 4]
        call gl_V3_Norm
        movss xmm1, dword[r14 + 84]
        movss xmm2, dword[r14 + 88]
        movss xmm3, dword[r14 + 92]
        jmp tgl_LBB37_10
tgl_LBB37_6:
        movss xmm1, dword[rbx + 2700]
        mulss xmm1, xmm0
        movss xmm2, dword[rbx + 2704]
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss xmm1, dword[rbx + 2708]
        mulss xmm1, xmm5
        addss xmm1, xmm2
        addss xmm1, dword[rbx + 2712]
        movss dword[r14 + 80], xmm1
        movss xmm1, dword[rbx + 2716]
        mulss xmm1, xmm0
        movss xmm2, dword[rbx + 2720]
        mulss xmm2, xmm3
        addss xmm2, xmm1
        movss xmm1, dword[rbx + 2724]
        mulss xmm1, xmm5
        addss xmm1, xmm2
        addss xmm1, dword[rbx + 2728]
        movss dword[r14 + 84], xmm1
        movss xmm2, dword[rbx + 2732]
        mulss xmm2, xmm0
        movss xmm4, dword[rbx + 2736]
        mulss xmm4, xmm3
        addss xmm4, xmm2
        movss xmm2, dword[rbx + 2740]
        mulss xmm2, xmm5
        addss xmm2, xmm4
        addss xmm2, dword[rbx + 2744]
        movss dword[r14 + 88], xmm2
        cmp dword[rbx + 2768], 0
        je tgl_LBB37_8
        movss xmm3, dword[rbx + 2760]
        jmp tgl_LBB37_9
tgl_LBB37_8:
        mulss xmm0, dword[rbx + 2748]
        movsd xmm4, qword[rbx + 2752]
        unpcklps xmm3, xmm5
        mulps xmm3, xmm4
        addss xmm0, xmm3
        shufps xmm3, xmm3, 85
        addss xmm3, xmm0
        addss xmm3, dword[rbx + 2760]
tgl_LBB37_9:
        movss dword[r14 + 92], xmm3
tgl_LBB37_10:
        movss xmm0, dword[r14 + 80]
        call gl_clipcode
        mov dword[r14 + 96], eax
        cmp dword[rbx + 2340], 0
        je tgl_LBB37_12
        mov rdi, rbx
        mov rsi, r14
        call gl_shade_vertex
        jmp tgl_LBB37_13
tgl_LBB37_12:
        movups xmm0, dqword[rbx + 3192]
        movups dqword[r14 + 48], xmm0
tgl_LBB37_13:
        cmp dword[rbx + 2520], 0
        je tgl_LBB37_17
        lea rdi, [r14 + 32]
        cmp dword[rbx + 2772], 0
        je tgl_LBB37_16
        mov rsi, qword[rbx + 2616]
        lea rdx, [rbx + 3236]
        call gl_M4_MulV4
        jmp tgl_LBB37_17
tgl_LBB37_16:
        movups xmm0, dqword[rbx + 3236]
        movups dqword[rdi], xmm0
tgl_LBB37_17:
        cmp dword[r14 + 96], 0
        jne tgl_LBB37_19
        mov rdi, rbx
        mov rsi, r14
        call gl_transform_to_viewport
tgl_LBB37_19:
        lea r15d, [r13 + 1]
        mov eax, dword[rbx + 3252]
        mov dword[r14], eax
        mov esi, dword[rbx + 3260]
        lea eax, [rsi - 2]
        cmp eax, 2
        jb tgl_LBB37_29
        cmp esi, 9
        je tgl_LBB37_54
        cmp esi, 1
        je tgl_LBB37_47
        cmp esi, 4
        je tgl_LBB37_43
        cmp esi, 5
        je tgl_LBB37_32
        cmp esi, 6
        je tgl_LBB37_39
        cmp esi, 7
        je tgl_LBB37_41
        cmp esi, 8
        je tgl_LBB37_35
        test esi, esi
        jne tgl_LBB37_55
        mov rsi, qword[rbx + 3280]
        mov rdi, rbx
        call gl_draw_point
        jmp tgl_LBB37_46
tgl_LBB37_29:
        test r13d, r13d
        je tgl_LBB37_49
        cmp r15d, 2
        jne tgl_LBB37_54
        mov rsi, qword[rbx + 3280]
        mov r14d, 140
        lea rdx, [rsi + r14]
        mov rdi, rbx
        call gl_draw_line
        mov rdi, qword[rbx + 3280]
        lea rsi, [rdi + r14]
        jmp tgl_LBB37_50
tgl_LBB37_32:
        cmp dword[rbp - 44], 3
        jl tgl_LBB37_54
        xor eax, eax
        cmp r15d, 3
        cmove r15d, eax
        mov rcx, qword[rbx + 3280]
        test byte[rbp - 56], 1
        jne tgl_LBB37_52
        lea rdx, [rcx + 140]
        lea rax, [rcx + 280]
        mov rdi, rbx
        mov rsi, rcx
        mov rcx, rax
        jmp tgl_LBB37_53
tgl_LBB37_35:
        cmp r15d, 4
        jne tgl_LBB37_54
        mov rsi, qword[rbx + 3280]
        mov r14d, 140
        lea rdx, [rsi + r14]
        mov r15d, 280
        lea rcx, [rsi + r15]
        mov rdi, rbx
        call gl_draw_triangle
        mov rcx, qword[rbx + 3280]
        lea rsi, [rcx + r14]
        lea rdx, [rcx + 420]
        add rcx, r15
        mov rdi, rbx
        call gl_draw_triangle
        mov rax, -280
        push 2
        pop r15
tgl_LBB37_37:
        test rax, rax
        je tgl_LBB37_54
        mov rcx, qword[rbx + 3280]
        lea rdi, [rcx + rax]
        add rdi, 280
        lea rsi, [rcx + rax]
        add rsi, 560
        mov ecx, 140
        rep movsb
        add rax, 140
        jmp tgl_LBB37_37
tgl_LBB37_39:
        cmp r15d, 3
        jne tgl_LBB37_54
        mov rsi, qword[rbx + 3280]
        mov r14d, 140
        lea rdx, [rsi + r14]
        mov r15d, 280
        lea rcx, [rsi + r15]
        mov rdi, rbx
        call gl_draw_triangle
        mov rsi, qword[rbx + 3280]
        lea rdi, [rsi + r14]
        add rsi, r15
        mov ecx, 140
        rep movsb
        push 2
        jmp tgl_LBB37_51
tgl_LBB37_41:
        cmp r15d, 4
        jne tgl_LBB37_54
        mov rax, qword[rbx + 3280]
        and dword[rax + 280], 0
        mov rsi, qword[rbx + 3280]
        lea rdx, [rsi + 140]
        mov r14d, 280
        lea rcx, [rsi + r14]
        mov rdi, rbx
        call gl_draw_triangle
        mov rax, qword[rbx + 3280]
        mov dword[rax + 280], 1
        mov rax, qword[rbx + 3280]
        and dword[rax], 0
        mov rsi, qword[rbx + 3280]
        add r14, rsi
        lea rcx, [rsi + 420]
        mov rdi, rbx
        mov rdx, r14
        jmp tgl_LBB37_45
tgl_LBB37_43:
        cmp r15d, 3
        jne tgl_LBB37_54
        mov rsi, qword[rbx + 3280]
        lea rdx, [rsi + 140]
        lea rcx, [rsi + 280]
        mov rdi, rbx
tgl_LBB37_45:
        call gl_draw_triangle
        jmp tgl_LBB37_46
tgl_LBB37_47:
        cmp r15d, 2
        jne tgl_LBB37_54
        mov rsi, qword[rbx + 3280]
        lea rdx, [rsi + 140]
        mov rdi, rbx
        call gl_draw_line
tgl_LBB37_46:
        xor r15d, r15d
        jmp tgl_LBB37_54
tgl_LBB37_49:
        mov rsi, qword[rbx + 3280]
        lea rdi, [rsi + 280]
tgl_LBB37_50:
        mov ecx, 140
        rep movsb
        push 1
tgl_LBB37_51:
        pop r15
        jmp tgl_LBB37_54
tgl_LBB37_52:
        lea rsi, [rcx + 280]
        lea rdx, [rcx + 140]
        mov rdi, rbx
tgl_LBB37_53:
        call gl_draw_triangle
tgl_LBB37_54:
        mov dword[rbx + 3264], r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB37_55:
        xor eax, eax
        call gl_fatal_error
gl_malloc:
        push rbp
        mov rbp, rsp
        movsxd rdi, edi
        pop rbp
        jmp malloc
gl_fatal_error:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea rdi, [rbp - 208]
        mov qword[rdi + 8], rsi
        mov qword[rdi + 16], rdx
        mov qword[rdi + 24], rcx
        mov qword[rdi + 32], r8
        mov qword[rdi + 40], r9
        test al, al
        je tgl_LBB39_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
tgl_LBB39_2:
        mov qword[rbp - 16], rdi
        lea rax, [rbp + 16]
        mov qword[rbp - 24], rax
        mov rax, 206158430216
        mov qword[rbp - 32], rax
        push 1
        pop rdi
        call exit
        align 8
tgl_LCPI40_0:
        dq 0x3f50624dd2f1a9fc
        align 4
tgl_LCPI40_1:
        dd 0x3f800000
tgl_LCPI40_3:
        dd 0x43340000
tgl_LCPI40_4:
        dd 0x44800000
        align 16
tgl_LCPI40_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
tgl_LCPI40_5:
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
gl_shade_vertex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov rbx, rsi
        mov r14, rdi
        mov r12d, dword[rdi + 2344]
        movss xmm0, dword[rsi + 4]
        movss dword[rbp - 56], xmm0
        movss xmm0, dword[rsi + 8]
        movss dword[rbp - 52], xmm0
        movss xmm0, dword[rsi + 12]
        movss dword[rbp - 60], xmm0
        movsd xmm0, qword[rdi + 2348]
        movsd xmm1, qword[rdi + 2364]
        movsd xmm2, qword[rdi + 2320]
        mulps xmm2, xmm1
        addps xmm2, xmm0
        movss xmm3, dword[rdi + 2372]
        mulss xmm3, dword[rdi + 2328]
        addss xmm3, dword[rdi + 2356]
        movss xmm0, dword[rdi + 2392]
        movaps dqword[rbp - 256], xmm0
        lea r13, [rdi + 2312]
        xorps xmm4, xmm4
        mov r15d, 1024
tgl_LBB40_1:
        mov r13, qword[r13]
        test r13, r13
        je tgl_LBB40_29
        movsd xmm6, qword[r13]
        movsd xmm1, qword[r14 + 2364]
        movss xmm5, dword[r13 + 8]
        mulss xmm5, dword[r14 + 2372]
        movss xmm0, dword[r13 + 60]
        ucomiss xmm0, xmm4
        movss xmm8, dword[r13 + 48]
        jne tgl_LBB40_4
        jp tgl_LBB40_4
        movsd xmm9, qword[r13 + 52]
        movss xmm7, dword[tgl_LCPI40_1]
        jmp tgl_LBB40_8
tgl_LBB40_4:
        movaps dqword[rbp - 96], xmm1
        movaps dqword[rbp - 112], xmm6
        movss dword[rbp - 44], xmm5
        movaps dqword[rbp - 144], xmm3
        movaps dqword[rbp - 160], xmm2
        subss xmm8, dword[rbx + 64]
        movss dword[rbp - 80], xmm8
        movaps xmm0, xmm8
        mulss xmm0, xmm8
        movsd xmm2, qword[r13 + 52]
        movsd xmm1, qword[rbx + 68]
        subps xmm2, xmm1
        movaps dqword[rbp - 176], xmm2
        movaps xmm1, xmm2
        mulps xmm1, xmm2
        addss xmm0, xmm1
        shufps xmm1, xmm1, 85
        addss xmm1, xmm0
        cvtss2sd xmm0, xmm1
        call tgl_sqrt
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm1, xmm0
        xor eax, eax
        ucomisd xmm1, qword[tgl_LCPI40_0]
        seta cl
        movss xmm1, dword[tgl_LCPI40_1]
        divss xmm1, xmm0
        ja tgl_LBB40_5
        movss xmm8, dword[rbp - 80]
        jmp tgl_LBB40_7
tgl_LBB40_5:
        movss xmm2, dword[rbp - 80]
        mulss xmm2, xmm1
        movaps xmm8, xmm2
tgl_LBB40_7:
        shufps xmm1, xmm1, 0
        movaps xmm3, dqword[rbp - 176]
        mulps xmm1, xmm3
        mov al, cl
        movd xmm2, eax
        pshufd xmm9, xmm2, 80
        pslld xmm9, 31
        psrad xmm9, 31
        andps xmm1, xmm9
        andnps xmm9, xmm3
        orps xmm9, xmm1
        movss xmm1, dword[r13 + 92]
        mulss xmm1, xmm0
        addss xmm1, dword[r13 + 88]
        mulss xmm1, xmm0
        addss xmm1, dword[r13 + 84]
        movss xmm7, dword[tgl_LCPI40_1]
        divss xmm7, xmm1
        movaps xmm2, dqword[rbp - 160]
        movaps xmm3, dqword[rbp - 144]
        xorps xmm4, xmm4
        movss xmm5, dword[rbp - 44]
        movaps xmm6, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
tgl_LBB40_8:
        movss xmm0, dword[rbp - 56]
        mulss xmm0, xmm8
        movss xmm14, dword[rbp - 52]
        mulss xmm14, xmm9
        addss xmm14, xmm0
        movaps xmm15, xmm9
        shufps xmm15, xmm9, 85
        movss xmm10, dword[rbp - 60]
        mulss xmm10, xmm15
        addss xmm10, xmm14
        test r12d, r12d
        je tgl_LBB40_10
        movaps xmm0, xmm10
        xorps xmm0, dqword[tgl_LCPI40_2]
        maxss xmm0, xmm10
        movaps xmm10, xmm0
tgl_LBB40_10:
        mulps xmm6, xmm1
        ucomiss xmm10, xmm4
        jbe tgl_LBB40_27
        movsd xmm12, qword[r13 + 16]
        movss xmm11, dword[r13 + 24]
        mulss xmm11, xmm10
        mulss xmm11, dword[r14 + 2388]
        movsd xmm13, qword[r14 + 2380]
        movss xmm0, dword[r13 + 80]
        ucomiss xmm0, dword[tgl_LCPI40_3]
        jne tgl_LBB40_12
        jnp tgl_LBB40_18
tgl_LBB40_12:
        movss xmm1, dword[r13 + 100]
        mulss xmm1, xmm8
        movsd xmm0, qword[r13 + 104]
        mulps xmm0, xmm9
        addss xmm1, xmm0
        shufps xmm0, xmm0, 85
        addss xmm0, xmm1
        movaps xmm1, xmm0
        xorps xmm1, dqword[tgl_LCPI40_2]
        test r12d, r12d
        jne tgl_LBB40_13
        movaps xmm0, xmm1
        jmp tgl_LBB40_15
tgl_LBB40_13:
        maxss xmm0, xmm1
tgl_LBB40_15:
        movss xmm1, dword[r13 + 96]
        ucomiss xmm1, xmm0
        ja tgl_LBB40_28
        movss xmm1, dword[r13 + 76]
        ucomiss xmm1, xmm4
        jbe tgl_LBB40_18
        movaps dqword[rbp - 160], xmm2
        movaps dqword[rbp - 144], xmm3
        movss dword[rbp - 44], xmm5
        movaps dqword[rbp - 112], xmm6
        movaps dqword[rbp - 96], xmm7
        movss dword[rbp - 80], xmm8
        movaps dqword[rbp - 176], xmm9
        movaps dqword[rbp - 240], xmm10
        movss dword[rbp - 48], xmm11
        movaps dqword[rbp - 224], xmm12
        movaps dqword[rbp - 208], xmm13
        movss dword[rbp - 116], xmm14
        movaps dqword[rbp - 272], xmm15
        call tgl_powf
        movaps xmm15, dqword[rbp - 272]
        movss xmm14, dword[rbp - 116]
        movaps xmm13, dqword[rbp - 208]
        movaps xmm12, dqword[rbp - 224]
        movss xmm11, dword[rbp - 48]
        movaps xmm10, dqword[rbp - 240]
        movaps xmm9, dqword[rbp - 176]
        movss xmm8, dword[rbp - 80]
        movaps xmm7, dqword[rbp - 96]
        movaps xmm6, dqword[rbp - 112]
        movss xmm5, dword[rbp - 44]
        xorps xmm4, xmm4
        movaps xmm3, dqword[rbp - 144]
        movaps xmm2, dqword[rbp - 160]
        mulss xmm7, xmm0
tgl_LBB40_18:
        movaps dqword[rbp - 96], xmm7
        cmp dword[r14 + 2336], 0
        movaps dqword[rbp - 160], xmm2
        movaps dqword[rbp - 144], xmm3
        je tgl_LBB40_20
        movsd xmm0, qword[rbx + 64]
        movsd qword[rbp - 192], xmm0
        movss xmm0, dword[rbx + 72]
        movss dword[rbp - 184], xmm0
        lea rdi, [rbp - 192]
        movss dword[rbp - 44], xmm5
        movaps dqword[rbp - 112], xmm6
        movss dword[rbp - 80], xmm8
        movaps dqword[rbp - 176], xmm9
        movaps dqword[rbp - 240], xmm10
        movss dword[rbp - 48], xmm11
        movaps dqword[rbp - 224], xmm12
        movaps dqword[rbp - 208], xmm13
        call gl_V3_Norm
        movaps xmm13, dqword[rbp - 208]
        movaps xmm12, dqword[rbp - 224]
        movss xmm11, dword[rbp - 48]
        movaps xmm10, dqword[rbp - 240]
        movaps xmm1, dqword[rbp - 176]
        movss xmm8, dword[rbp - 80]
        movaps xmm6, dqword[rbp - 112]
        movss xmm5, dword[rbp - 44]
        xorps xmm4, xmm4
        movaps xmm3, dqword[rbp - 144]
        movaps xmm2, dqword[rbp - 160]
        movss xmm0, dword[rbp - 192]
        subss xmm8, xmm0
        shufps xmm0, xmm0, 0
        subps xmm1, xmm0
        movss xmm0, dword[rbp - 56]
        mulss xmm0, xmm8
        movss xmm14, dword[rbp - 52]
        mulss xmm14, xmm1
        addss xmm14, xmm0
        jmp tgl_LBB40_21
tgl_LBB40_20:
        addss xmm15, dword[tgl_LCPI40_1]
        movlhps xmm15, xmm9
        shufps xmm15, xmm9, 226
        movaps xmm1, xmm15
tgl_LBB40_21:
        movaps xmm0, xmm1
        shufps xmm0, xmm1, 85
        mulss xmm0, dword[rbp - 60]
        addss xmm0, xmm14
        test r12d, r12d
        je tgl_LBB40_23
        movaps xmm7, xmm0
        xorps xmm0, dqword[tgl_LCPI40_2]
        maxss xmm0, xmm7
tgl_LBB40_23:
        movaps xmm7, dqword[rbp - 96]
        shufps xmm10, xmm10, 0
        mulps xmm10, xmm12
        mulps xmm10, xmm13
        addps xmm6, xmm10
        addss xmm5, xmm11
        ucomiss xmm0, xmm4
        jbe tgl_LBB40_27
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 112], xmm6
        movss dword[rbp - 44], xmm5
        mulss xmm8, xmm8
        mulps xmm1, xmm1
        addss xmm8, xmm1
        shufps xmm1, xmm1, 85
        addss xmm1, xmm8
        cvtss2sd xmm0, xmm1
        call tgl_sqrt
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm1, xmm0
        ucomisd xmm1, qword[tgl_LCPI40_0]
        ja tgl_LBB40_26
        movss xmm0, dword[tgl_LCPI40_1]
tgl_LBB40_26:
        movaps xmm1, dqword[rbp - 80]
        divss xmm1, xmm0
        movaps dqword[rbp - 80], xmm1
        mov esi, dword[r14 + 2416]
        movss xmm0, dword[r14 + 2412]
        mov rdi, r14
        call specbuf_get_buffer
        movaps xmm0, dqword[rbp - 80]
        mulss xmm0, dword[tgl_LCPI40_4]
        cvttss2si ecx, xmm0
        cmp ecx, r15d
        cmovge ecx, r15d
        movsxd rcx, ecx
        movss xmm0, dword[rax + 4*rcx + 8]
        movsd xmm1, qword[r13 + 32]
        movaps xmm2, xmm0
        shufps xmm2, xmm0, 0
        mulps xmm2, xmm1
        movsd xmm1, qword[r14 + 2396]
        mulps xmm1, xmm2
        mulss xmm0, dword[r13 + 40]
        movaps xmm6, dqword[rbp - 112]
        addps xmm6, xmm1
        mulss xmm0, dword[r14 + 2404]
        movss xmm5, dword[rbp - 44]
        addss xmm5, xmm0
        movaps xmm2, dqword[rbp - 160]
        movaps xmm3, dqword[rbp - 144]
        xorps xmm4, xmm4
        movaps xmm7, dqword[rbp - 96]
tgl_LBB40_27:
        movaps xmm0, xmm7
        shufps xmm0, xmm7, 0
        mulps xmm0, xmm6
        addps xmm2, xmm0
        mulss xmm5, xmm7
        addss xmm3, xmm5
tgl_LBB40_28:
        sub r13, -128
        jmp tgl_LBB40_1
tgl_LBB40_29:
        movaps xmm0, dqword[rbp - 256]
        movlhps xmm0, xmm3
        shufps xmm2, xmm0, 36
        xorps xmm0, xmm0
        movaps xmm1, dqword[tgl_LCPI40_5]
        minps xmm1, xmm2
        cmpnltps xmm2, xmm0
        andps xmm2, xmm1
        movups dqword[rbx + 48], xmm2
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gl_M4_MulV4:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi]
        movss xmm1, dword[rsi + 4]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 8]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss xmm1, dword[rsi + 12]
        mulss xmm1, dword[rdx + 12]
        addss xmm1, xmm0
        movss dword[rdi], xmm1
        movss xmm0, dword[rsi + 16]
        movss xmm1, dword[rsi + 20]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 24]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss xmm1, dword[rsi + 28]
        mulss xmm1, dword[rdx + 12]
        addss xmm1, xmm0
        movss dword[rdi + 4], xmm1
        movss xmm0, dword[rsi + 32]
        movss xmm1, dword[rsi + 36]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 40]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss xmm1, dword[rsi + 44]
        mulss xmm1, dword[rdx + 12]
        addss xmm1, xmm0
        movss dword[rdi + 8], xmm1
        movss xmm0, dword[rsi + 48]
        movss xmm1, dword[rsi + 52]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 56]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss xmm1, dword[rsi + 60]
        mulss xmm1, dword[rdx + 12]
        addss xmm1, xmm0
        movss dword[rdi + 12], xmm1
        pop rbp
        ret
glopEnd:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 3260]
        cmp eax, 9
        je tgl_LBB42_5
        cmp eax, 2
        jne tgl_LBB42_4
        cmp dword[rbx + 3268], 3
        jl tgl_LBB42_4
        mov rsi, qword[rbx + 3280]
        lea rdx, [rsi + 280]
        mov rdi, rbx
        call gl_draw_line
tgl_LBB42_4:
        and dword[rbx + 3256], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB42_5:
        mov r14d, dword[rbx + 3268]
        imul r15, r14, 140
        add r15, -280
tgl_LBB42_6:
        cmp r14d, 3
        jl tgl_LBB42_4
        mov rdx, qword[rbx + 3280]
        lea rcx, [rdx + r15]
        lea rsi, [rdx + r15]
        add rsi, 140
        mov rdi, rbx
        call gl_draw_triangle
        add r15, -140
        dec r14d
        jmp tgl_LBB42_6
glVertex4f:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rdi, [rbp - 48]
        mov dword[rdi], 5
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        movss dword[rdi + 32], xmm3
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
gl_add_op:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, qword[gl_ctx]
        cmp dword[r14 + 2556], 0
        je tgl_LBB44_2
        movsxd rax, dword[rbx]
        lea rcx, [op_table_func]
        mov rdi, r14
        mov rsi, rbx
        call qword[rcx + 8*rax]
tgl_LBB44_2:
        cmp dword[r14 + 2560], 0
        je tgl_LBB44_3
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp gl_compile_op
tgl_LBB44_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
tgl_LCPI45_0:
        dd 0x3f800000
glVertex2f:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[tgl_LCPI45_0]
        xorps xmm2, xmm2
        pop rbp
        jmp glVertex4f
        align 4
tgl_LCPI46_0:
        dd 0x3f800000
glVertex3f:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[tgl_LCPI46_0]
        pop rbp
        jmp glVertex4f
        align 4
tgl_LCPI47_0:
        dd 0x3f800000
glVertex3fv:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rdi]
        movss xmm1, dword[rdi + 4]
        movss xmm2, dword[rdi + 8]
        movss xmm3, dword[tgl_LCPI47_0]
        pop rbp
        jmp glVertex4f
glNormal3f:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdi, [rbp - 32]
        mov dword[rdi], 3
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glNormal3fv:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rdi]
        movss xmm1, dword[rdi + 4]
        movss xmm2, dword[rdi + 8]
        pop rbp
        jmp glNormal3f
        align 4
tgl_LCPI50_0:
        dd 0x47780000
tgl_LCPI50_1:
        dd 0x44800000
tgl_LCPI50_2:
        dd 0x477c0000
tgl_LCPI50_3:
        dd 0x44000000
glColor4f:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rdi, [rbp - 64]
        and dword[rdi], 0
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        movss dword[rdi + 32], xmm3
        movss xmm3, dword[tgl_LCPI50_0]
        mulss xmm0, xmm3
        movss xmm4, dword[tgl_LCPI50_1]
        addss xmm0, xmm4
        cvttss2si rax, xmm0
        mov dword[rdi + 40], eax
        mulss xmm1, dword[tgl_LCPI50_2]
        addss xmm1, dword[tgl_LCPI50_3]
        cvttss2si rax, xmm1
        mov dword[rdi + 48], eax
        mulss xmm2, xmm3
        addss xmm2, xmm4
        cvttss2si rax, xmm2
        mov dword[rdi + 56], eax
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
        align 4
tgl_LCPI51_0:
        dd 0x47780000
tgl_LCPI51_1:
        dd 0x44800000
tgl_LCPI51_2:
        dd 0x477c0000
tgl_LCPI51_3:
        dd 0x44000000
glColor4fv:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rax, [rbp - 64]
        and dword[rax], 0
        movss xmm0, dword[rdi]
        movss dword[rax + 8], xmm0
        movss xmm1, dword[rdi + 4]
        movss dword[rax + 16], xmm1
        movss xmm2, dword[rdi + 8]
        movss dword[rax + 24], xmm2
        movss xmm3, dword[rdi + 12]
        movss dword[rax + 32], xmm3
        movss xmm3, dword[tgl_LCPI51_0]
        mulss xmm0, xmm3
        movss xmm4, dword[tgl_LCPI51_1]
        addss xmm0, xmm4
        cvttss2si rcx, xmm0
        mov dword[rax + 40], ecx
        mulss xmm1, dword[tgl_LCPI51_2]
        addss xmm1, dword[tgl_LCPI51_3]
        cvttss2si rcx, xmm1
        mov dword[rax + 48], ecx
        mulss xmm2, xmm3
        addss xmm2, xmm4
        cvttss2si rcx, xmm2
        mov dword[rax + 56], ecx
        mov rdi, rax
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
        align 4
tgl_LCPI52_0:
        dd 0x3f800000
glColor3f:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[tgl_LCPI52_0]
        pop rbp
        jmp glColor4f
        align 4
tgl_LCPI53_0:
        dd 0x3f800000
glColor3fv:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rdi]
        movss xmm1, dword[rdi + 4]
        movss xmm2, dword[rdi + 8]
        movss xmm3, dword[tgl_LCPI53_0]
        pop rbp
        jmp glColor4f
glTexCoord4f:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rdi, [rbp - 48]
        mov dword[rdi], 1
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        movss dword[rdi + 32], xmm3
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
        align 4
tgl_LCPI55_0:
        dd 0x3f800000
glTexCoord2f:
        push rbp
        mov rbp, rsp
        movss xmm3, dword[tgl_LCPI55_0]
        xorps xmm2, xmm2
        pop rbp
        jmp glTexCoord4f
        align 4
tgl_LCPI56_0:
        dd 0x3f800000
glTexCoord2fv:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rdi]
        movss xmm1, dword[rdi + 4]
        movss xmm3, dword[tgl_LCPI56_0]
        xorps xmm2, xmm2
        pop rbp
        jmp glTexCoord4f
glEdgeFlag:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 2
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glShadeModel:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 35
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glCullFace:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 36
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glFrontFace:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xor eax, eax
        cmp edi, 2305
        setne al
        lea rdi, [rbp - 16]
        mov dword[rdi], 37
        mov dword[rdi + 8], eax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glPolygonMode:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 38
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glEnable:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 7
        mov dword[rax + 8], edi
        mov dword[rax + 16], 1
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glDisable:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 7
        mov dword[rax + 8], edi
        and dword[rax + 16], 0
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glBegin:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 4
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glEnd:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 6
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glMatrixMode:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 8
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glLoadMatrixf:
        push rbp
        mov rbp, rsp
        sub rsp, 144
        mov dword[rbp - 144], 9
        push 1
        pop rax
tgl_LBB67_1:
        cmp rax, 17
        je tgl_LBB67_3
        movss xmm0, dword[rdi + 4*rax - 4]
        movss dword[rbp + 8*rax - 144], xmm0
        inc rax
        jmp tgl_LBB67_1
tgl_LBB67_3:
        lea rdi, [rbp - 144]
        call gl_add_op
        add rsp, 144
        pop rbp
        ret
glLoadIdentity:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 10
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glMultMatrixf:
        push rbp
        mov rbp, rsp
        sub rsp, 144
        mov dword[rbp - 144], 11
        push 1
        pop rax
tgl_LBB69_1:
        cmp rax, 17
        je tgl_LBB69_3
        movss xmm0, dword[rdi + 4*rax - 4]
        movss dword[rbp + 8*rax - 144], xmm0
        inc rax
        jmp tgl_LBB69_1
tgl_LBB69_3:
        lea rdi, [rbp - 144]
        call gl_add_op
        add rsp, 144
        pop rbp
        ret
glPushMatrix:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 12
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glPopMatrix:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 13
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glRotatef:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rdi, [rbp - 48]
        mov dword[rdi], 14
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        movss dword[rdi + 32], xmm3
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
glTranslatef:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdi, [rbp - 32]
        mov dword[rdi], 15
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glScalef:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdi, [rbp - 32]
        mov dword[rdi], 16
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glViewport:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rax, [rbp - 48]
        mov dword[rax], 17
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov dword[rax + 24], edx
        mov dword[rax + 32], ecx
        mov rdi, rax
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
glFrustum:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rdi, [rbp - 64]
        mov dword[rdi], 18
        cvtsd2ss xmm0, xmm0
        movss dword[rdi + 8], xmm0
        cvtsd2ss xmm0, xmm1
        movss dword[rdi + 16], xmm0
        cvtsd2ss xmm0, xmm2
        cvtsd2ss xmm1, xmm3
        movss dword[rdi + 24], xmm0
        movss dword[rdi + 32], xmm1
        cvtsd2ss xmm0, xmm4
        movss dword[rdi + 40], xmm0
        cvtsd2ss xmm0, xmm5
        movss dword[rdi + 48], xmm0
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glMaterialfv:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov dword[rbp - 64], 19
        mov dword[rbp - 56], edi
        mov dword[rbp - 48], esi
        xor eax, eax
        cmp esi, 5633
        setne al
        lea rax, [rax + 2*rax]
        inc rax
        xor ecx, ecx
tgl_LBB77_1:
        cmp rax, rcx
        je tgl_LBB77_3
        movss xmm0, dword[rdx + 4*rcx]
        movss dword[rbp + 8*rcx - 40], xmm0
        inc rcx
        jmp tgl_LBB77_1
tgl_LBB77_4:
        and dword[rbp + 8*rax - 40], 0
        inc rax
tgl_LBB77_3:
        cmp rax, 3
        jbe tgl_LBB77_4
        lea rdi, [rbp - 64]
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glMaterialf:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov dword[rbp - 64], 19
        mov dword[rbp - 56], edi
        mov dword[rbp - 48], esi
        movss dword[rbp - 40], xmm0
        push 4
        pop rax
tgl_LBB78_1:
        cmp rax, 7
        je tgl_LBB78_3
        and dword[rbp + 8*rax - 64], 0
        inc rax
        jmp tgl_LBB78_1
tgl_LBB78_3:
        lea rdi, [rbp - 64]
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glColorMaterial:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 20
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glLightfv:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov dword[rbp - 64], 21
        mov dword[rbp - 56], edi
        mov dword[rbp - 48], esi
        lea eax, [rsi - 4608]
        cmp eax, 3
        jae tgl_LBB80_2
        push 4
        jmp tgl_LBB80_4
tgl_LBB80_2:
        cmp esi, 4612
        jne tgl_LBB80_5
        push 3
tgl_LBB80_4:
        pop rax
tgl_LBB80_6:
        xor ecx, ecx
tgl_LBB80_7:
        cmp rcx, 4
        je tgl_LBB80_11
        xorps xmm0, xmm0
        cmp rcx, rax
        jae tgl_LBB80_10
        movss xmm0, dword[rdx + 4*rcx]
tgl_LBB80_10:
        movss dword[rbp + 8*rcx - 40], xmm0
        inc rcx
        jmp tgl_LBB80_7
tgl_LBB80_11:
        lea rdi, [rbp - 64]
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
tgl_LBB80_5:
        xor eax, eax
        cmp esi, 4611
        sete al
        lea rax, [rax + 2*rax]
        inc rax
        jmp tgl_LBB80_6
glLightf:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        mov dword[rbp - 64], 21
        mov dword[rbp - 56], edi
        mov dword[rbp - 48], esi
        movss dword[rbp - 40], xmm0
        push 4
        pop rax
tgl_LBB81_1:
        cmp rax, 7
        je tgl_LBB81_3
        and dword[rbp + 8*rax - 64], 0
        inc rax
        jmp tgl_LBB81_1
tgl_LBB81_3:
        lea rdi, [rbp - 64]
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glLightModeli:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        cvtsi2ss xmm0, esi
        mov dword[rbp - 48], 22
        mov dword[rbp - 40], edi
        movss dword[rbp - 32], xmm0
        push 3
        pop rax
tgl_LBB82_1:
        cmp rax, 6
        je tgl_LBB82_3
        and dword[rbp + 8*rax - 48], 0
        inc rax
        jmp tgl_LBB82_1
tgl_LBB82_3:
        lea rdi, [rbp - 48]
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
glLightModelfv:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov eax, edi
        lea rdi, [rbp - 48]
        mov dword[rdi], 22
        mov dword[rdi + 8], eax
        xor ecx, ecx
tgl_LBB83_1:
        cmp rcx, 16
        je tgl_LBB83_5
        cmp eax, 2899
        setne dl
        test rcx, rcx
        setne r8b
        xorps xmm0, xmm0
        test dl, r8b
        jne tgl_LBB83_4
        movss xmm0, dword[rsi + rcx]
tgl_LBB83_4:
        movss dword[rbp + 2*rcx - 32], xmm0
        add rcx, 4
        jmp tgl_LBB83_1
tgl_LBB83_5:
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
glClear:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 23
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glClearColor:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rdi, [rbp - 48]
        mov dword[rdi], 24
        movss dword[rdi + 8], xmm0
        movss dword[rdi + 16], xmm1
        movss dword[rdi + 24], xmm2
        movss dword[rdi + 32], xmm3
        call gl_add_op
        add rsp, 48
        pop rbp
        ret
glClearDepth:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 16]
        mov dword[rdi], 25
        cvtsd2ss xmm0, xmm0
        movss dword[rdi + 8], xmm0
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glTexImage2D:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 88
        mov r10, qword[rbp + 32]
        mov r11d, dword[rbp + 24]
        mov ebx, dword[rbp + 16]
        lea rax, [rbp - 96]
        mov dword[rax], 30
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov dword[rax + 24], edx
        mov dword[rax + 32], ecx
        mov dword[rax + 40], r8d
        mov dword[rax + 48], r9d
        mov dword[rax + 56], ebx
        mov dword[rax + 64], r11d
        mov qword[rax + 72], r10
        mov rdi, rax
        call gl_add_op
        add rsp, 88
        pop rbx
        pop rbp
        ret
glBindTexture:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 31
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glTexEnvi:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rax, [rbp - 64]
        mov dword[rax], 32
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov dword[rax + 24], edx
        and dword[rax + 32], 0
        and dword[rax + 40], 0
        and dword[rax + 48], 0
        and dword[rax + 56], 0
        mov rdi, rax
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glTexParameteri:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        lea rax, [rbp - 64]
        mov dword[rax], 33
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov dword[rax + 24], edx
        and dword[rax + 32], 0
        and dword[rax + 40], 0
        and dword[rax + 48], 0
        and dword[rax + 56], 0
        mov rdi, rax
        call gl_add_op
        add rsp, 64
        pop rbp
        ret
glPixelStorei:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 34
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glInitNames:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 26
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glPushName:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 27
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glPopName:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 8]
        mov dword[rdi], 28
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glLoadName:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 29
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glPolygonOffset:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glCallList:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 39
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glFlush:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glHint:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 40
        mov dword[rax + 8], edi
        mov dword[rax + 16], esi
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glDebug:
        push rbp
        mov rbp, rsp
        mov rax, qword[gl_ctx]
        mov dword[rax + 2564], edi
        pop rbp
        ret
gl_print_op:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
gl_compile_op:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        movsxd rax, dword[rsi]
        lea rcx, [op_table_size]
        mov r15d, dword[rcx + 4*rax]
        mov ecx, dword[rdi + 2552]
        mov r12, qword[rdi + 2544]
        lea eax, [rcx + r15]
        cmp eax, 511
        jl tgl_LBB102_2
        movsxd r13, ecx
        mov edi, 4104
        call gl_zalloc
        and qword[rax + 4096], 0
        mov qword[r12 + 4096], rax
        mov dword[r12 + 8*r13], 42
        inc r13d
        movsxd rcx, r13d
        mov qword[r12 + 8*rcx], rax
        mov qword[rbx + 2544], rax
        xor ecx, ecx
        mov r12, rax
tgl_LBB102_2:
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
        mov ecx, ecx
tgl_LBB102_3:
        cmp r15, rax
        je tgl_LBB102_5
        lea rdx, [rcx + rax]
        movsxd rdx, edx
        mov rsi, qword[r14 + 8*rax]
        mov qword[r12 + 8*rdx], rsi
        inc rax
        jmp tgl_LBB102_3
tgl_LBB102_5:
        add ecx, eax
        mov dword[rbx + 2552], ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gl_zalloc:
        push rbp
        mov rbp, rsp
        movsxd rsi, edi
        push 1
        pop rdi
        pop rbp
        jmp calloc
glopEndList:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glopNextBuffer:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glopCallList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov esi, dword[rsi + 8]
        mov rax, qword[rdi + 2528]
        mov rax, qword[rax + 8*rsi]
        test rax, rax
        je tgl_LBB106_6
        mov rbx, rdi
        mov r14, qword[rax]
        lea r15, [op_table_func]
        lea r12, [op_table_size]
tgl_LBB106_2:
        movsxd r13, dword[r14]
        cmp r13, 42
        je tgl_LBB106_7
        cmp r13d, 41
        je tgl_LBB106_5
        mov rdi, rbx
        mov rsi, r14
        call qword[r15 + 8*r13]
        movsxd rax, dword[r12 + 4*r13]
        lea r14, [r14 + 8*rax]
        jmp tgl_LBB106_2
tgl_LBB106_7:
        mov r14, qword[r14 + 8]
        jmp tgl_LBB106_2
tgl_LBB106_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB106_6:
        xor eax, eax
        call gl_fatal_error
glNewList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov r15d, edi
        mov rbx, qword[gl_ctx]
        mov rax, qword[rbx + 2528]
        mov ecx, edi
        mov r12, qword[rax + 8*rcx]
        test r12, r12
        je tgl_LBB107_5
        mov rdi, qword[r12]
tgl_LBB107_2:
        test rdi, rdi
        je tgl_LBB107_4
        mov r13, qword[rdi + 4096]
        call free
        mov rdi, r13
        jmp tgl_LBB107_2
tgl_LBB107_4:
        mov rdi, r12
        call free
        mov rax, qword[rbx + 2528]
        movsxd rcx, r15d
        and qword[rax + 8*rcx], 0
tgl_LBB107_5:
        mov rdi, rbx
        mov esi, r15d
        call alloc_list
        mov rax, qword[rax]
        mov qword[rbx + 2544], rax
        and dword[rbx + 2552], 0
        mov dword[rbx + 2560], 1
        xor eax, eax
        cmp r14d, 4865
        sete al
        mov dword[rbx + 2556], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
alloc_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        push 8
        pop rdi
        call gl_zalloc
        mov r15, rax
        mov edi, 4104
        call gl_zalloc
        and qword[rax + 4096], 0
        mov qword[r15], rax
        mov dword[rax], 41
        mov rax, qword[r14 + 2528]
        movsxd rcx, ebx
        mov qword[rax + 8*rcx], r15
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
glEndList:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[gl_ctx]
        lea rsi, [rbp - 16]
        mov dword[rsi], 41
        mov rdi, rbx
        call gl_compile_op
        mov qword[rbx + 2556], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
glIsList:
        push rbp
        mov rbp, rsp
        mov rax, qword[gl_ctx]
        mov rcx, qword[rax + 2528]
        mov edx, edi
        xor eax, eax
        cmp qword[rcx + 8*rdx], 0
        setne al
        pop rbp
        ret
glGenLists:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, qword[gl_ctx]
        mov rcx, qword[r14 + 2528]
        push 2
        pop rax
        sub eax, edi
        xor ebx, ebx
        xor edx, edx
        xor esi, esi
tgl_LBB111_1:
        cmp rdx, 1023
        je tgl_LBB111_8
        xor r8d, r8d
        cmp qword[rcx + 8*rdx + 8], 0
        jne tgl_LBB111_7
        inc esi
        mov r8d, esi
        cmp esi, edi
        je tgl_LBB111_4
tgl_LBB111_7:
        inc rdx
        mov esi, r8d
        jmp tgl_LBB111_1
tgl_LBB111_4:
        mov ebx, eax
        add rbx, rdx
        xor r12d, r12d
        test edi, edi
        cmovg r12d, edi
        mov r15d, ebx
tgl_LBB111_5:
        sub r12d, 1
        jb tgl_LBB111_8
        mov rdi, r14
        mov esi, r15d
        call alloc_list
        inc r15d
        jmp tgl_LBB111_5
tgl_LBB111_8:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
initSharedState:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov edi, 8192
        call gl_zalloc
        mov qword[rbx + 2528], rax
        mov edi, 2048
        call gl_zalloc
        mov qword[rbx + 2536], rax
        mov rdi, rbx
        xor esi, esi
        add rsp, 8
        pop rbx
        pop rbp
        jmp alloc_texture
alloc_texture:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov edi, 200
        call gl_zalloc
        mov rcx, rax
        mov rsi, qword[r14 + 2536]
        mov edi, 256
        mov eax, ebx
        cdq
        idiv edi
        movsxd rax, edx
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx + 184], rdx
        and qword[rcx + 192], 0
        test rdx, rdx
        je tgl_LBB113_2
        mov qword[rdx + 192], rcx
tgl_LBB113_2:
        mov qword[rsi + 8*rax], rcx
        mov dword[rcx + 176], ebx
        mov rax, rcx
        pop rbx
        pop r14
        pop rbp
        ret
endSharedState:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 2528]
        call free
        mov rdi, qword[rbx + 2536]
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
        align 8
tgl_LCPI115_0:
        dq 0x3f80000000000000
        align 16
tgl_LCPI115_1:
        dd 0x3f800000
        dd 0x3f800000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI115_3:
        dd 0xbf800000
        dd 0x00000000
        dd 0x43340000
        dd 0x3f800000
tgl_LCPI115_4:
        dq 0x3e4ccccd3e4ccccd
        dq 0x3f8000003e4ccccd
tgl_LCPI115_5:
        dq 0x3f4ccccd3f4ccccd
        dq 0x3f8000003f4ccccd
tgl_LCPI115_6:
        dd 1065353216
        dd 65535
        dd 65535
        dd 65535
tgl_LCPI115_7:
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x3f800000
tgl_LCPI115_8:
        dd 6914
        dd 6914
        dd 0
        dd 7425
tgl_LCPI115_9:
        dd 0x00000000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        align 4
tgl_LCPI115_2:
        dd 0x3f800000
glInit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        mov edi, 3408
        call gl_zalloc
        mov rbx, rax
        mov qword[gl_ctx], rax
        mov qword[rax], r14
        mov dword[rax + 3272], 16
        mov edi, 2240
        call malloc
        mov qword[rbx + 3280], rax
        and qword[rbx + 2776], 0
        mov eax, dword[r14]
        mov dword[rbx + 2784], eax
        mov eax, dword[r14 + 4]
        mov dword[rbx + 2788], eax
        mov dword[rbx + 2816], 1
        mov rdi, rbx
        call initSharedState
        mov qword[rbx + 2556], 1
        and dword[rbx + 2564], 0
        and dword[rbx + 3256], 0
        mov eax, 132
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movhps xmm1, qword[tgl_LCPI115_0]
        movaps xmm2, dqword[tgl_LCPI115_1]
        shufps xmm2, xmm2, 68
        movss xmm3, dword[tgl_LCPI115_2]
        movlhps xmm0, xmm3
        movaps xmm3, dqword[tgl_LCPI115_3]
tgl_LBB115_1:
        cmp rax, 2436
        je tgl_LBB115_3
        movups dqword[rbx + rax - 124], xmm1
        movups dqword[rbx + rax - 108], xmm2
        movups dqword[rbx + rax - 92], xmm2
        movups dqword[rbx + rax - 76], xmm0
        and qword[rbx + rax - 12], 0
        mov qword[rbx + rax - 4], 1065353216
        and qword[rbx + rax - 60], 0
        and qword[rbx + rax - 24], 0
        mov dword[rbx + rax - 16], -1082130432
        movups dqword[rbx + rax - 52], xmm3
        and qword[rbx + rax - 36], 0
        add rax, 144
        jmp tgl_LBB115_1
tgl_LBB115_3:
        and qword[rbx + 2312], 0
        movaps xmm0, dqword[tgl_LCPI115_4]
        movups dqword[rbx + 2320], xmm0
        and qword[rbx + 2336], 0
        and dword[rbx + 2344], 0
        mov eax, 2412
        xorps xmm1, xmm1
        movhps xmm1, qword[tgl_LCPI115_0]
        movaps xmm2, dqword[tgl_LCPI115_5]
tgl_LBB115_4:
        cmp rax, 2564
        je tgl_LBB115_6
        movups dqword[rbx + rax - 64], xmm1
        movups dqword[rbx + rax - 48], xmm0
        movups dqword[rbx + rax - 32], xmm2
        movups dqword[rbx + rax - 16], xmm1
        and dword[rbx + rax], 0
        add rax, 76
        jmp tgl_LBB115_4
tgl_LBB115_6:
        mov dword[rbx + 2508], 5634
        mov rax, 4432406249472
        mov qword[rbx + 2500], rax
        mov rdi, rbx
        call glInitTextures
        movaps xmm0, dqword[tgl_LCPI115_6]
        movups dqword[rbx + 3204], xmm0
        movss xmm0, dword[tgl_LCPI115_2]
        movups dqword[rbx + 3220], xmm0
        mov dword[rbx + 3252], 1
        movaps xmm0, dqword[tgl_LCPI115_7]
        movups dqword[rbx + 3236], xmm0
        mov qword[rbx + 2836], 1029
        movaps xmm0, dqword[tgl_LCPI115_8]
        movups dqword[rbx + 2820], xmm0
        movaps xmm0, dqword[tgl_LCPI115_9]
        movups dqword[rbx + 3188], xmm0
        xorps xmm0, xmm0
        movups dqword[rbx + 3172], xmm0
        mov dword[rbx + 2864], 7168
        and qword[rbx + 2872], 0
        and dword[rbx + 3168], 0
        and dword[rbx + 2568], 0
        mov rax, 34359738400
        mov qword[rbx + 2624], rax
        mov dword[rbx + 2632], 8
        push -12
        pop r14
tgl_LBB115_7:
        test r14, r14
        je tgl_LBB115_9
        mov edi, dword[rbx + r14 + 2636]
        shl edi, 6
        call gl_zalloc
        mov qword[rbx + 2*r14 + 2600], rax
        mov qword[rbx + 2*r14 + 2624], rax
        add r14, 4
        jmp tgl_LBB115_7
tgl_LBB115_9:
        mov edi, 5889
        call glMatrixMode
        call glLoadIdentity
        mov edi, 5890
        call glMatrixMode
        call glLoadIdentity
        mov edi, 5888
        call glMatrixMode
        call glLoadIdentity
        mov dword[rbx + 2764], 1
        and dword[rbx + 3352], 0
        and dword[rbx + 3364], 0
        and qword[rbx + 3392], 0
        xorps xmm0, xmm0
        movups dqword[rbx + 3368], xmm0
        and dword[rbx + 3400], 0
        pop rbx
        pop r14
        pop rbp
        ret
gl_V4_New:
        push rbp
        mov rbp, rsp
        unpcklps xmm0, xmm1
        unpcklps xmm2, xmm3
        movaps xmm1, xmm2
        pop rbp
        ret
gl_V3_New:
        push rbp
        mov rbp, rsp
        unpcklps xmm0, xmm1
        movaps xmm1, xmm2
        pop rbp
        ret
glInitTextures:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        and dword[rdi + 2520], 0
        xor esi, esi
        call find_texture
        mov qword[rbx + 2512], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
glClose:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[gl_ctx]
        mov rdi, rbx
        call endSharedState
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
gl_print_matrix:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glopMatrixMode:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        cmp eax, 5888
        je tgl_LBB121_6
        cmp eax, 5890
        je tgl_LBB121_5
        cmp eax, 5889
        jne tgl_LBB121_8
        push 1
        jmp tgl_LBB121_4
tgl_LBB121_5:
        push 2
tgl_LBB121_4:
        pop rax
        jmp tgl_LBB121_7
tgl_LBB121_6:
        xor eax, eax
tgl_LBB121_7:
        mov dword[rdi + 2568], eax
tgl_LBB121_8:
        pop rbp
        ret
glopLoadMatrix:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[rdi + 2568]
        mov rax, qword[rdi + 8*rax + 2600]
        xor ecx, ecx
tgl_LBB122_1:
        cmp rcx, 16
        je tgl_LBB122_3
        movss xmm0, dword[rsi + 8*rcx + 8]
        movss dword[rax + rcx], xmm0
        movss xmm0, dword[rsi + 8*rcx + 16]
        movss dword[rax + rcx + 16], xmm0
        movss xmm0, dword[rsi + 8*rcx + 24]
        movss dword[rax + rcx + 32], xmm0
        movss xmm0, dword[rsi + 8*rcx + 32]
        movss dword[rax + rcx + 48], xmm0
        add rcx, 4
        jmp tgl_LBB122_1
tgl_LBB122_3:
        xor eax, eax
        cmp dword[rdi + 2568], 2
        setl al
        mov dword[rdi + 2764], eax
        pop rbp
        ret
glopLoadIdentity:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movsxd rax, dword[rdi + 2568]
        mov rdi, qword[rdi + 8*rax + 2600]
        call gl_M4_Id
        xor eax, eax
        cmp dword[rbx + 2568], 2
        setl al
        mov dword[rbx + 2764], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 4
tgl_LCPI124_0:
        dd 0x3f800000
gl_M4_Id:
        push rbp
        mov rbp, rsp
        xor eax, eax
        movss xmm0, dword[tgl_LCPI124_0]
tgl_LBB124_1:
        cmp rax, 4
        je tgl_LBB124_8
        xor ecx, ecx
tgl_LBB124_3:
        cmp rcx, 4
        je tgl_LBB124_7
        movaps xmm1, xmm0
        cmp rax, rcx
        je tgl_LBB124_6
        xorps xmm1, xmm1
tgl_LBB124_6:
        movss dword[rdi + 4*rcx], xmm1
        inc rcx
        jmp tgl_LBB124_3
tgl_LBB124_7:
        inc rax
        add rdi, 16
        jmp tgl_LBB124_1
tgl_LBB124_8:
        pop rbp
        ret
glopMultMatrix:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rbx, rdi
        xor eax, eax
tgl_LBB125_1:
        cmp rax, 16
        je tgl_LBB125_3
        movss xmm0, dword[rsi + 8*rax + 8]
        movss dword[rbp + rax - 72], xmm0
        movss xmm0, dword[rsi + 8*rax + 16]
        movss dword[rbp + rax - 56], xmm0
        movss xmm0, dword[rsi + 8*rax + 24]
        movss dword[rbp + rax - 40], xmm0
        movss xmm0, dword[rsi + 8*rax + 32]
        movss dword[rbp + rax - 24], xmm0
        add rax, 4
        jmp tgl_LBB125_1
tgl_LBB125_3:
        movsxd rax, dword[rbx + 2568]
        mov rdi, qword[rbx + 8*rax + 2600]
        lea rsi, [rbp - 72]
        call gl_M4_MulLeft
        xor eax, eax
        cmp dword[rbx + 2568], 2
        setl al
        mov dword[rbx + 2764], eax
        add rsp, 72
        pop rbx
        pop rbp
        ret
gl_M4_MulLeft:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        movups xmm2, dqword[rdi + 32]
        movups xmm3, dqword[rdi + 48]
        lea rax, [rbp - 64]
        movaps dqword[rax + 48], xmm3
        movaps dqword[rax + 32], xmm2
        movaps dqword[rax + 16], xmm1
        movaps dqword[rax], xmm0
        xor ecx, ecx
tgl_LBB126_1:
        cmp rcx, 4
        je tgl_LBB126_9
        mov rdx, rcx
        shl rdx, 4
        add rdx, rdi
        mov r8, rsi
        xor r9d, r9d
tgl_LBB126_3:
        cmp r9, 4
        je tgl_LBB126_8
        xorps xmm0, xmm0
        xor r10d, r10d
tgl_LBB126_5:
        cmp r10, 16
        je tgl_LBB126_7
        movss xmm1, dword[rax + r10]
        mulss xmm1, dword[r8 + 4*r10]
        addss xmm0, xmm1
        add r10, 4
        jmp tgl_LBB126_5
tgl_LBB126_7:
        movss dword[rdx + 4*r9], xmm0
        inc r9
        add r8, 4
        jmp tgl_LBB126_3
tgl_LBB126_8:
        inc rcx
        add rax, 16
        jmp tgl_LBB126_1
tgl_LBB126_9:
        add rsp, 64
        pop rbp
        ret
glopPushMatrix:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movsxd rax, dword[rdi + 2568]
        mov rsi, qword[rdi + 8*rax + 2600]
        lea rdi, [rsi + 64]
        mov qword[rbx + 8*rax + 2600], rdi
        call gl_M4_Move
        xor eax, eax
        cmp dword[rbx + 2568], 2
        setl al
        mov dword[rbx + 2764], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
gl_M4_Move:
        push rbp
        mov rbp, rsp
        push 64
        pop rdx
        pop rbp
        jmp memcpy
glopPopMatrix:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[rdi + 2568]
        add qword[rdi + 8*rax + 2600], -64
        xor eax, eax
        cmp dword[rdi + 2568], 2
        setl al
        mov dword[rdi + 2764], eax
        pop rbp
        ret
        align 8
tgl_LCPI130_0:
        dq 0x400921fb54442d18
tgl_LCPI130_1:
        dq 0x4066800000000000
tgl_LCPI130_3:
        dq 0x3ff0000000000000
        align 16
tgl_LCPI130_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
tgl_LCPI130_4:
        dd 0x3f800000
glopRotate:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 152
        cvtss2sd xmm0, dword[rsi + 8]
        mulsd xmm0, qword[tgl_LCPI130_0]
        divsd xmm0, qword[tgl_LCPI130_1]
        cvtsd2ss xmm5, xmm0
        mov rbx, rdi
        movss xmm3, dword[rsi + 16]
        movss xmm4, dword[rsi + 24]
        movss xmm2, dword[rsi + 32]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        cmpneqss xmm1, xmm3
        movd eax, xmm1
        and eax, 1
        shl eax, 2
        xorps xmm1, xmm1
        cmpneqss xmm1, xmm4
        movd ecx, xmm1
        and ecx, 1
        lea eax, [rax + 2*rcx]
        xorps xmm1, xmm1
        cmpneqss xmm1, xmm2
        movd ecx, xmm1
        sub eax, ecx
        cmp eax, 4
        je tgl_LBB130_7
        cmp eax, 1
        je tgl_LBB130_5
        cmp eax, 2
        je tgl_LBB130_6
        test eax, eax
        jne tgl_LBB130_9
        lea rdi, [rbp - 72]
        call gl_M4_Id
        jmp tgl_LBB130_11
tgl_LBB130_5:
        movaps xmm0, dqword[tgl_LCPI130_2]
        xorps xmm0, xmm5
        xorps xmm1, xmm1
        cmpltss xmm2, xmm1
        andps xmm0, xmm2
        andnps xmm2, xmm5
        orps xmm2, xmm0
        lea rdi, [rbp - 72]
        push 2
        pop rsi
        movaps xmm0, xmm2
        jmp tgl_LBB130_8
tgl_LBB130_6:
        movaps xmm0, dqword[tgl_LCPI130_2]
        xorps xmm0, xmm5
        xorps xmm1, xmm1
        cmpltss xmm4, xmm1
        andps xmm0, xmm4
        andnps xmm4, xmm5
        orps xmm4, xmm0
        lea rdi, [rbp - 72]
        push 1
        pop rsi
        movaps xmm0, xmm4
        jmp tgl_LBB130_8
tgl_LBB130_7:
        movaps xmm1, dqword[tgl_LCPI130_2]
        xorps xmm1, xmm5
        cmpltss xmm3, xmm0
        andps xmm1, xmm3
        andnps xmm3, xmm5
        orps xmm3, xmm1
        lea rdi, [rbp - 72]
        movaps xmm0, xmm3
        xor esi, esi
tgl_LBB130_8:
        call gl_M4_Rotate
tgl_LBB130_11:
        movsxd rax, dword[rbx + 2568]
        mov rdi, qword[rbx + 8*rax + 2600]
        lea rsi, [rbp - 72]
        call gl_M4_MulLeft
        xor eax, eax
        cmp dword[rbx + 2568], 2
        setl al
        mov dword[rbx + 2764], eax
tgl_LBB130_12:
        add rsp, 152
        pop rbx
        pop rbp
        ret
tgl_LBB130_9:
        movaps xmm0, xmm3
        mulss xmm0, xmm3
        movaps xmm1, xmm4
        mulss xmm1, xmm4
        addss xmm1, xmm0
        movaps xmm0, xmm2
        mulss xmm0, xmm2
        addss xmm0, xmm1
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne tgl_LBB130_10
        jnp tgl_LBB130_12
tgl_LBB130_10:
        cvtss2sd xmm0, xmm0
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 128], xmm4
        movaps dqword[rbp - 96], xmm5
        call tgl_sqrt
        movsd xmm1, qword[tgl_LCPI130_3]
        divsd xmm1, xmm0
        cvtsd2ss xmm0, xmm1
        movaps xmm1, dqword[rbp - 112]
        mulss xmm1, xmm0
        movaps dqword[rbp - 112], xmm1
        movaps xmm1, dqword[rbp - 128]
        mulss xmm1, xmm0
        movaps dqword[rbp - 128], xmm1
        movaps xmm1, dqword[rbp - 144]
        mulss xmm1, xmm0
        movaps dqword[rbp - 144], xmm1
        cvtss2sd xmm0, dword[rbp - 96]
        movsd qword[rbp - 152], xmm0
        call tgl_cos
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 96], xmm0
        movsd xmm0, qword[rbp - 152]
        call tgl_sin
        cvtsd2ss xmm1, xmm0
        and dword[rbp - 44], 0
        and dword[rbp - 60], 0
        xorps xmm0, xmm0
        movups dqword[rbp - 28], xmm0
        mov dword[rbp - 12], 1065353216
        movaps xmm9, dqword[rbp - 112]
        movaps xmm2, xmm9
        mulss xmm2, xmm9
        movss xmm0, dword[tgl_LCPI130_4]
        movaps xmm3, xmm0
        subss xmm3, xmm2
        movss xmm10, dword[rbp - 96]
        mulss xmm3, xmm10
        addss xmm3, xmm2
        movss dword[rbp - 72], xmm3
        movaps xmm3, xmm9
        movaps xmm11, dqword[rbp - 128]
        mulss xmm3, xmm11
        movaps xmm2, xmm0
        subss xmm2, xmm10
        mulss xmm3, xmm2
        movaps xmm8, dqword[rbp - 144]
        movaps xmm4, xmm8
        mulss xmm4, xmm1
        movaps xmm5, xmm3
        subss xmm5, xmm4
        movss dword[rbp - 56], xmm5
        movaps xmm5, xmm8
        mulss xmm5, xmm9
        mulss xmm5, xmm2
        movaps xmm6, xmm11
        mulss xmm6, xmm1
        movaps xmm7, xmm6
        addss xmm7, xmm5
        movss dword[rbp - 40], xmm7
        addss xmm4, xmm3
        movss dword[rbp - 68], xmm4
        movaps xmm3, xmm11
        mulss xmm3, xmm11
        movaps xmm4, xmm0
        subss xmm4, xmm3
        mulss xmm4, xmm10
        addss xmm4, xmm3
        movss dword[rbp - 52], xmm4
        movaps xmm3, xmm11
        mulss xmm3, xmm8
        mulss xmm3, xmm2
        movaps xmm2, xmm9
        mulss xmm2, xmm1
        movaps xmm1, xmm3
        subss xmm1, xmm2
        movss dword[rbp - 36], xmm1
        subss xmm5, xmm6
        movss dword[rbp - 64], xmm5
        addss xmm2, xmm3
        movss dword[rbp - 48], xmm2
        movaps xmm1, xmm8
        mulss xmm1, xmm8
        subss xmm0, xmm1
        mulss xmm0, xmm10
        addss xmm0, xmm1
        movss dword[rbp - 32], xmm0
        jmp tgl_LBB130_11
        align 16
tgl_LCPI131_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gl_M4_Rotate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r14d, esi
        mov rbx, rdi
        inc r14d
        xor eax, eax
        cmp r14d, 3
        cmovge r14d, eax
        lea r15d, [r14 + 1]
        cmp r14d, 2
        cmovge r15d, eax
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 32], xmm0
        call tgl_sin
        cvtsd2ss xmm0, xmm0
        movaps dqword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 32]
        call tgl_cos
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 32], xmm0
        mov rdi, rbx
        call gl_M4_Id
        movsxd rax, r14d
        mov rcx, rax
        shl rcx, 4
        add rcx, rbx
        movss xmm2, dword[rbp - 32]
        movss dword[rcx + 4*rax], xmm2
        movaps xmm0, dqword[tgl_LCPI131_0]
        movaps xmm1, dqword[rbp - 48]
        xorps xmm0, xmm1
        movsxd rdx, r15d
        movss dword[rcx + 4*rdx], xmm0
        mov rcx, rdx
        shl rcx, 4
        add rcx, rbx
        movss dword[rcx + 4*rax], xmm1
        movss dword[rcx + 4*rdx], xmm2
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
glopScale:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 24]
        movsxd rax, dword[rdi + 2568]
        mov rax, qword[rdi + 8*rax + 2600]
        movss xmm1, dword[rsi + 8]
        movss xmm2, dword[rsi + 16]
        unpcklps xmm1, xmm2
        movsd xmm2, qword[rax]
        movsd xmm3, qword[rax + 16]
        movsd xmm4, qword[rax + 32]
        movsd xmm5, qword[rax + 48]
        mulps xmm2, xmm1
        movlps qword[rax], xmm2
        movss xmm2, dword[rax + 8]
        mulss xmm2, xmm0
        movss dword[rax + 8], xmm2
        mulps xmm3, xmm1
        movlps qword[rax + 16], xmm3
        movss xmm2, dword[rax + 24]
        mulss xmm2, xmm0
        movss dword[rax + 24], xmm2
        mulps xmm4, xmm1
        movlps qword[rax + 32], xmm4
        movss xmm2, dword[rax + 40]
        mulss xmm2, xmm0
        movss dword[rax + 40], xmm2
        mulps xmm5, xmm1
        movlps qword[rax + 48], xmm5
        mulss xmm0, dword[rax + 56]
        movss dword[rax + 56], xmm0
        xor eax, eax
        cmp dword[rdi + 2568], 2
        setl al
        mov dword[rdi + 2764], eax
        pop rbp
        ret
glopTranslate:
        push rbp
        mov rbp, rsp
        movss xmm2, dword[rsi + 8]
        movss xmm1, dword[rsi + 16]
        movss xmm0, dword[rsi + 24]
        movsxd rax, dword[rdi + 2568]
        mov rax, qword[rdi + 8*rax + 2600]
        movss xmm3, dword[rax]
        mulss xmm3, xmm2
        movss xmm4, dword[rax + 4]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        movss xmm3, dword[rax + 8]
        mulss xmm3, xmm0
        addss xmm3, xmm4
        addss xmm3, dword[rax + 12]
        movss dword[rax + 12], xmm3
        movss xmm3, dword[rax + 16]
        mulss xmm3, xmm2
        movss xmm4, dword[rax + 20]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        movss xmm3, dword[rax + 24]
        mulss xmm3, xmm0
        addss xmm3, xmm4
        addss xmm3, dword[rax + 28]
        movss dword[rax + 28], xmm3
        movss xmm3, dword[rax + 32]
        mulss xmm3, xmm2
        movss xmm4, dword[rax + 36]
        mulss xmm4, xmm1
        addss xmm4, xmm3
        movss xmm3, dword[rax + 40]
        mulss xmm3, xmm0
        addss xmm3, xmm4
        addss xmm3, dword[rax + 44]
        movss dword[rax + 44], xmm3
        mulss xmm2, dword[rax + 48]
        mulss xmm1, dword[rax + 52]
        addss xmm1, xmm2
        mulss xmm0, dword[rax + 56]
        addss xmm0, xmm1
        addss xmm0, dword[rax + 60]
        movss dword[rax + 60], xmm0
        xor eax, eax
        cmp dword[rdi + 2568], 2
        setl al
        mov dword[rdi + 2764], eax
        pop rbp
        ret
        align 16
tgl_LCPI134_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
tgl_LCPI134_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
tgl_LCPI134_2:
        dd 0x00000000
        dd 0x00000000
        dd 0xbf800000
        dd 0x00000000
glopFrustum:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rbx, rdi
        movss xmm3, dword[rsi + 8]
        movss xmm6, dword[rsi + 16]
        movss xmm1, dword[rsi + 24]
        movss xmm7, dword[rsi + 32]
        movss xmm0, dword[rsi + 40]
        cvtss2sd xmm2, xmm0
        movaps xmm5, xmm2
        addsd xmm5, xmm2
        movaps xmm8, xmm6
        subss xmm8, xmm3
        cvtss2sd xmm4, xmm8
        movapd xmm9, xmm5
        divsd xmm9, xmm4
        cvtsd2ss xmm4, xmm9
        movaps xmm9, xmm7
        subss xmm9, xmm1
        cvtss2sd xmm10, xmm9
        movss xmm11, dword[rsi + 48]
        divsd xmm5, xmm10
        cvtsd2ss xmm5, xmm5
        addss xmm3, xmm6
        divss xmm3, xmm8
        addss xmm1, xmm7
        movaps xmm6, xmm11
        subss xmm6, xmm0
        addss xmm0, xmm11
        xorps xmm0, dqword[tgl_LCPI134_0]
        divss xmm1, xmm9
        divss xmm0, xmm6
        cvtss2sd xmm7, xmm11
        addsd xmm7, xmm7
        xorpd xmm2, dqword[tgl_LCPI134_1]
        mulsd xmm2, xmm7
        cvtss2sd xmm6, xmm6
        lea rsi, [rbp - 72]
        movss dword[rsi], xmm4
        and dword[rsi + 4], 0
        movss dword[rsi + 8], xmm3
        and qword[rsi + 12], 0
        movss dword[rsi + 20], xmm5
        movss dword[rsi + 24], xmm1
        and qword[rsi + 28], 0
        divsd xmm2, xmm6
        and dword[rsi + 36], 0
        cvtsd2ss xmm1, xmm2
        movss dword[rsi + 40], xmm0
        movss dword[rsi + 44], xmm1
        movaps xmm0, dqword[tgl_LCPI134_2]
        movups dqword[rsi + 48], xmm0
        movsxd rax, dword[rdi + 2568]
        mov rdi, qword[rdi + 8*rax + 2600]
        call gl_M4_MulLeft
        xor eax, eax
        cmp dword[rbx + 2568], 2
        setl al
        mov dword[rbx + 2764], eax
        add rsp, 72
        pop rbx
        pop rbp
        ret
find_texture:
        push rbp
        mov rbp, rsp
        mov ecx, 256
        mov eax, esi
        cdq
        idiv ecx
        movsxd rax, edx
        shl rax, 3
        add rax, qword[rdi + 2536]
tgl_LBB135_1:
        mov rax, qword[rax]
        test rax, rax
        je tgl_LBB135_4
        cmp dword[rax + 176], esi
        je tgl_LBB135_4
        add rax, 184
        jmp tgl_LBB135_1
tgl_LBB135_4:
        pop rbp
        ret
glGenTextures:
        push rbp
        mov rbp, rsp
        mov rax, qword[gl_ctx]
        mov rcx, qword[rax + 2536]
        xor edx, edx
        xor eax, eax
tgl_LBB136_1:
        cmp rdx, 256
        je tgl_LBB136_2
        lea r8, [rcx + 8*rdx]
tgl_LBB136_6:
        mov r8, qword[r8]
        test r8, r8
        je tgl_LBB136_8
        mov r9d, dword[r8 + 176]
        cmp r9d, eax
        cmovg eax, r9d
        add r8, 184
        jmp tgl_LBB136_6
tgl_LBB136_8:
        inc rdx
        jmp tgl_LBB136_1
tgl_LBB136_2:
        xor ecx, ecx
        test edi, edi
        cmovle edi, ecx
        inc eax
tgl_LBB136_3:
        cmp rdi, rcx
        je tgl_LBB136_9
        lea edx, [rax + rcx]
        mov dword[rsi + 4*rcx], edx
        inc rcx
        jmp tgl_LBB136_3
tgl_LBB136_9:
        pop rbp
        ret
glDeleteTextures:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r15, qword[gl_ctx]
        xor r13d, r13d
        test edi, edi
        cmovle edi, r13d
        mov qword[rbp - 48], rdi
tgl_LBB137_1:
        cmp r13, qword[rbp - 48]
        je tgl_LBB137_17
        mov r12d, dword[rbx + 4*r13]
        mov rdi, r15
        mov esi, r12d
        call find_texture
        test rax, rax
        je tgl_LBB137_16
        cmp rax, qword[r15 + 2512]
        jne tgl_LBB137_5
        mov edi, 3553
        xor esi, esi
        call glBindTexture
        mov r12d, dword[rbx + 4*r13]
tgl_LBB137_5:
        mov rdi, r15
        mov esi, r12d
        call find_texture
        mov r12, rax
        mov rcx, qword[rax + 192]
        test rcx, rcx
        je tgl_LBB137_6
        mov rax, qword[r12 + 184]
        mov qword[rcx + 184], rax
        jmp tgl_LBB137_8
tgl_LBB137_6:
        mov rcx, qword[r15 + 2536]
        mov eax, dword[r12 + 176]
        cdq
        mov esi, 256
        idiv esi
        movsxd rdx, edx
        mov rax, qword[r12 + 184]
        mov qword[rcx + 8*rdx], rax
tgl_LBB137_8:
        test rax, rax
        je tgl_LBB137_10
        mov rcx, qword[r12 + 192]
        mov qword[rax + 192], rcx
tgl_LBB137_10:
        xor r14d, r14d
tgl_LBB137_11:
        cmp r14, 176
        je tgl_LBB137_15
        mov rdi, qword[r12 + r14]
        test rdi, rdi
        je tgl_LBB137_14
        call free
tgl_LBB137_14:
        add r14, 16
        jmp tgl_LBB137_11
tgl_LBB137_15:
        mov rdi, r12
        call free
tgl_LBB137_16:
        inc r13
        jmp tgl_LBB137_1
tgl_LBB137_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
glopBindTexture:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14d, dword[rsi + 16]
        mov esi, r14d
        call find_texture
        test rax, rax
        jne tgl_LBB138_2
        mov rdi, rbx
        mov esi, r14d
        call alloc_texture
tgl_LBB138_2:
        mov qword[rbx + 2512], rax
        pop rbx
        pop r14
        pop rbp
        ret
glopTexImage2D:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[rsi + 8], 3553
        jne tgl_LBB139_12
        cmp dword[rsi + 16], 0
        jne tgl_LBB139_12
        cmp dword[rsi + 24], 3
        jne tgl_LBB139_12
        cmp dword[rsi + 48], 0
        jne tgl_LBB139_12
        cmp dword[rsi + 56], 6407
        jne tgl_LBB139_12
        cmp dword[rsi + 64], 5121
        jne tgl_LBB139_12
        mov r15d, dword[rsi + 32]
        mov r12d, dword[rsi + 40]
        mov r14, qword[rsi + 72]
        mov eax, 256
        mov ecx, r15d
        xor ecx, eax
        xor eax, r12d
        or eax, ecx
        sete bl
        je tgl_LBB139_8
        mov qword[rbp - 48], rdi
        mov edi, 196608
        call malloc
        mov r13, rax
        mov rdi, rax
        mov esi, 256
        mov edx, 256
        mov rcx, r14
        mov r8d, r15d
        mov r9d, r12d
        call gl_resizeImageNoInterpolate
        mov rdi, qword[rbp - 48]
        mov r14, r13
tgl_LBB139_8:
        mov r15, qword[rdi + 2512]
        mov rax, 1099511628032
        mov qword[r15 + 8], rax
        mov rdi, qword[r15]
        test rdi, rdi
        je tgl_LBB139_10
        call free
tgl_LBB139_10:
        mov edi, 262144
        call malloc
        mov qword[r15], rax
        mov rdi, rax
        mov rsi, r14
        mov edx, 256
        mov ecx, 256
        call gl_convertRGB_to_8A8R8G8B
        test bl, bl
        je tgl_LBB139_13
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB139_13:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp free
tgl_LBB139_12:
        xor eax, eax
        call gl_fatal_error
gl_resizeImageNoInterpolate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov eax, r8d
        shl eax, 16
        cvtsi2ss xmm0, eax
        cvtsi2ss xmm1, esi
        divss xmm0, xmm1
        cvttss2si eax, xmm0
        shl r9d, 16
        cvtsi2ss xmm0, r9d
        cvtsi2ss xmm1, edx
        divss xmm0, xmm1
        cvttss2si r9d, xmm0
        xor r10d, r10d
        test esi, esi
        cmovle esi, r10d
        test edx, edx
        cmovle edx, r10d
        xor r11d, r11d
tgl_LBB140_1:
        cmp r11d, edx
        je tgl_LBB140_6
        mov ebx, r10d
        sar ebx, 16
        imul ebx, r8d
        xor r14d, r14d
        mov r15d, esi
tgl_LBB140_3:
        sub r15d, 1
        jb tgl_LBB140_5
        mov r12d, r14d
        sar r12d, 16
        add r12d, ebx
        lea r12d, [r12 + 2*r12]
        movsxd r12, r12d
        mov r13b, byte[rcx + r12]
        mov byte[rdi], r13b
        mov r13b, byte[rcx + r12 + 1]
        mov byte[rdi + 1], r13b
        mov r12b, byte[rcx + r12 + 2]
        mov byte[rdi + 2], r12b
        add rdi, 3
        add r14d, eax
        jmp tgl_LBB140_3
tgl_LBB140_5:
        add r10d, r9d
        inc r11d
        jmp tgl_LBB140_1
tgl_LBB140_6:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gl_convertRGB_to_8A8R8G8B:
        push rbp
        mov rbp, rsp
        imul edx, ecx
        xor eax, eax
        test edx, edx
        cmovle edx, eax
tgl_LBB141_1:
        cmp rdx, rax
        je tgl_LBB141_3
        movzx ecx, byte[rsi]
        shl ecx, 16
        movzx r8d, byte[rsi + 1]
        shl r8d, 8
        or r8d, ecx
        movzx ecx, byte[rsi + 2]
        or ecx, r8d
        mov dword[rdi + 4*rax], ecx
        add rsi, 3
        inc rax
        jmp tgl_LBB141_1
tgl_LBB141_3:
        pop rbp
        ret
glopTexEnv:
        cmp dword[rsi + 8], 8960
        jne tgl_LBB142_4
        cmp dword[rsi + 16], 8704
        jne tgl_LBB142_4
        cmp dword[rsi + 24], 8449
        jne tgl_LBB142_4
        ret
tgl_LBB142_4:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call gl_fatal_error
glopTexParameter:
        cmp dword[rsi + 8], 3553
        jne tgl_LBB143_4
        mov eax, dword[rsi + 16]
        and eax, -2
        cmp eax, 10242
        jne tgl_LBB143_3
        cmp dword[rsi + 24], 10497
        jne tgl_LBB143_4
tgl_LBB143_3:
        ret
tgl_LBB143_4:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call gl_fatal_error
glopPixelStore:
        cmp dword[rsi + 8], 3317
        jne tgl_LBB144_3
        cmp dword[rsi + 16], 1
        jne tgl_LBB144_3
        ret
tgl_LBB144_3:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call gl_fatal_error
glopViewport:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14d, dword[rsi + 8]
        mov r15d, dword[rsi + 16]
        mov eax, dword[rsi + 24]
        mov ecx, dword[rsi + 32]
        cmp dword[rdi + 2776], r14d
        jne tgl_LBB145_4
        cmp dword[rbx + 2780], r15d
        jne tgl_LBB145_4
        cmp dword[rbx + 2784], eax
        jne tgl_LBB145_4
        cmp dword[rbx + 2788], ecx
        je tgl_LBB145_10
tgl_LBB145_4:
        add eax, r14d
        mov dword[rbp - 32], eax
        add ecx, r15d
        mov dword[rbp - 28], ecx
        mov r8, qword[rbx + 3392]
        test r8, r8
        je tgl_LBB145_7
        lea rsi, [rbp - 32]
        lea rdx, [rbp - 28]
        mov rdi, rbx
        call r8
        test eax, eax
        jne tgl_LBB145_11
        mov eax, dword[rbp - 32]
        mov ecx, dword[rbp - 28]
tgl_LBB145_7:
        sub eax, r14d
        test eax, eax
        jle tgl_LBB145_11
        sub ecx, r15d
        test ecx, ecx
        jle tgl_LBB145_11
        mov dword[rbx + 2776], r14d
        mov dword[rbx + 2780], r15d
        mov dword[rbx + 2784], eax
        mov dword[rbx + 2788], ecx
        mov dword[rbx + 2816], 1
tgl_LBB145_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB145_11:
        xor eax, eax
        call gl_fatal_error
tgl_trace:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glopEnableDisable:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        mov esi, dword[rsi + 8]
        mov edx, dword[rax + 16]
        cmp esi, 32823
        je tgl_LBB147_14
        cmp esi, 2896
        je tgl_LBB147_20
        cmp esi, 2903
        je tgl_LBB147_19
        cmp esi, 2929
        je tgl_LBB147_10
        cmp esi, 2977
        je tgl_LBB147_13
        cmp esi, 3553
        je tgl_LBB147_18
        cmp esi, 10753
        je tgl_LBB147_16
        cmp esi, 10754
        je tgl_LBB147_11
        cmp esi, 2884
        jne tgl_LBB147_21
        mov dword[rdi + 2840], edx
        jmp tgl_LBB147_27
tgl_LBB147_10:
        mov dword[rdi + 3400], edx
        jmp tgl_LBB147_27
tgl_LBB147_11:
        mov eax, dword[rdi + 3364]
        test edx, edx
        je tgl_LBB147_23
        or eax, 2
        jmp tgl_LBB147_26
tgl_LBB147_13:
        mov dword[rdi + 2844], edx
        jmp tgl_LBB147_27
tgl_LBB147_14:
        mov eax, dword[rdi + 3364]
        test edx, edx
        je tgl_LBB147_24
        or eax, 1
        jmp tgl_LBB147_26
tgl_LBB147_16:
        mov eax, dword[rdi + 3364]
        test edx, edx
        je tgl_LBB147_25
        or eax, 4
        jmp tgl_LBB147_26
tgl_LBB147_18:
        mov dword[rdi + 2520], edx
        jmp tgl_LBB147_27
tgl_LBB147_19:
        mov dword[rdi + 2500], edx
        jmp tgl_LBB147_27
tgl_LBB147_20:
        mov dword[rdi + 2340], edx
        jmp tgl_LBB147_27
tgl_LBB147_21:
        mov eax, esi
        and eax, -16
        cmp eax, 16384
        jne tgl_LBB147_27
        add esi, -16384
        pop rbp
        jmp gl_enable_disable_light
tgl_LBB147_23:
        and eax, -3
        jmp tgl_LBB147_26
tgl_LBB147_24:
        and eax, -2
        jmp tgl_LBB147_26
tgl_LBB147_25:
        and eax, -5
tgl_LBB147_26:
        mov dword[rdi + 3364], eax
tgl_LBB147_27:
        pop rbp
        ret
gl_enable_disable_light:
        push rbp
        mov rbp, rsp
        movsxd rax, esi
        imul rax, rax, 144
        add rax, rdi
        add rax, 8
        mov ecx, dword[rax + 124]
        test edx, edx
        je tgl_LBB148_3
        test ecx, ecx
        jne tgl_LBB148_10
        mov dword[rax + 124], 1
        mov rcx, qword[rdi + 2312]
        mov qword[rax + 128], rcx
        mov qword[rdi + 2312], rax
        xor edx, edx
        jmp tgl_LBB148_9
tgl_LBB148_3:
        test ecx, ecx
        je tgl_LBB148_10
        and dword[rax + 124], 0
        mov rcx, qword[rax + 128]
        mov rdx, qword[rax + 136]
        test rdx, rdx
        je tgl_LBB148_5
        mov qword[rdx + 128], rcx
        jmp tgl_LBB148_7
tgl_LBB148_5:
        mov qword[rdi + 2312], rcx
tgl_LBB148_7:
        test rcx, rcx
        je tgl_LBB148_10
        mov rdx, qword[rax + 136]
        mov rax, rcx
tgl_LBB148_9:
        mov qword[rax + 136], rdx
tgl_LBB148_10:
        pop rbp
        ret
glopShadeModel:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 2832], eax
        pop rbp
        ret
glopCullFace:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 2836], eax
        pop rbp
        ret
glopFrontFace:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 2828], eax
        pop rbp
        ret
glopPolygonMode:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rsi + 8]
        mov eax, dword[rsi + 16]
        cmp ecx, 1028
        je tgl_LBB152_3
        cmp ecx, 1032
        je tgl_LBB152_4
        cmp ecx, 1029
        je tgl_LBB152_5
        jmp tgl_LBB152_6
tgl_LBB152_4:
        mov dword[rdi + 2824], eax
tgl_LBB152_5:
        mov dword[rdi + 2820], eax
        jmp tgl_LBB152_6
tgl_LBB152_3:
        mov dword[rdi + 2824], eax
tgl_LBB152_6:
        pop rbp
        ret
glopHint:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
glopPolygonOffset:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 3356], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rdi + 3360], xmm0
        pop rbp
        ret
glopClearColor:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 3176], xmm0
        movss xmm0, dword[rsi + 16]
        movss dword[rdi + 3180], xmm0
        movss xmm0, dword[rsi + 24]
        movss dword[rdi + 3184], xmm0
        movss xmm0, dword[rsi + 32]
        movss dword[rdi + 3188], xmm0
        pop rbp
        ret
glopClearDepth:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi + 8]
        movss dword[rdi + 3172], xmm0
        pop rbp
        ret
        align 4
tgl_LCPI157_0:
        dd 0x477fff00
glopClear:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, dword[rsi + 8]
        movss xmm0, dword[tgl_LCPI157_0]
        movss xmm1, dword[rdi + 3176]
        mulss xmm1, xmm0
        cvttss2si r8d, xmm1
        movss xmm1, dword[rdi + 3180]
        mulss xmm1, xmm0
        cvttss2si r9d, xmm1
        mulss xmm0, dword[rdi + 3184]
        cvttss2si eax, xmm0
        mov rdi, qword[rdi]
        mov esi, ecx
        and esi, 256
        and ecx, 16384
        mov dword[rsp], eax
        xor edx, edx
        call ZB_clear
        add rsp, 16
        pop rbp
        ret
ZB_clear:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r9d
        mov r13d, r8d
        mov r14d, ecx
        mov rbx, rdi
        test esi, esi
        je tgl_LBB158_2
        mov rdi, qword[rbx + 16]
        mov eax, dword[rbx + 4]
        imul eax, dword[rbx]
        mov esi, edx
        mov edx, eax
        call memset_s
tgl_LBB158_2:
        test r14d, r14d
        je tgl_LBB158_6
        mov r14d, dword[rbp + 16]
        mov r12, qword[rbx + 24]
        shl r13d, 8
        and r13d, 16711680
        and r15d, 65280
        or r15d, r13d
        sar r14d, 8
        or r14d, r15d
        xor r15d, r15d
tgl_LBB158_4:
        cmp r15d, dword[rbx + 4]
        jge tgl_LBB158_6
        mov edx, dword[rbx]
        mov rdi, r12
        mov esi, r14d
        call memset_l
        movsxd rax, dword[rbx + 8]
        add r12, rax
        inc r15d
        jmp tgl_LBB158_4
tgl_LBB158_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
glopColorMaterial:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov ecx, dword[rsi + 16]
        mov dword[rdi + 2504], eax
        mov dword[rdi + 2508], ecx
        pop rbp
        ret
        align 4
tgl_LCPI160_0:
        dd 0x43340000
        align 8
tgl_LCPI160_1:
        dq 0x400921fb54442d18
tgl_LCPI160_2:
        dq 0x4066800000000000
glopLight:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov ecx, dword[rsi + 8]
        mov eax, dword[rsi + 16]
        xor edx, edx
tgl_LBB160_1:
        cmp rdx, 4
        je tgl_LBB160_3
        movss xmm0, dword[rsi + 8*rdx + 24]
        movss dword[rbp + 4*rdx - 32], xmm0
        inc rdx
        jmp tgl_LBB160_1
tgl_LBB160_3:
        add ecx, -16384
        movsxd rcx, ecx
        imul rcx, rcx, 144
        lea rbx, [rdi + rcx]
        add rbx, 8
        cmp eax, 4608
        je tgl_LBB160_16
        cmp eax, 4609
        je tgl_LBB160_17
        cmp eax, 4610
        je tgl_LBB160_18
        cmp eax, 4611
        je tgl_LBB160_19
        cmp eax, 4617
        je tgl_LBB160_27
        cmp eax, 4613
        je tgl_LBB160_22
        cmp eax, 4614
        je tgl_LBB160_23
        cmp eax, 4615
        je tgl_LBB160_25
        cmp eax, 4616
        je tgl_LBB160_26
        cmp eax, 4612
        jne tgl_LBB160_28
        add rbx, 100
        xor eax, eax
tgl_LBB160_14:
        cmp rax, 3
        je tgl_LBB160_21
        movss xmm0, dword[rbp + 4*rax - 32]
        movss dword[rbx + 4*rax - 36], xmm0
        movss dword[rbx + 4*rax], xmm0
        inc rax
        jmp tgl_LBB160_14
tgl_LBB160_23:
        movss xmm0, dword[rbp - 32]
        movss dword[rbx + 80], xmm0
        ucomiss xmm0, dword[tgl_LCPI160_0]
        jne tgl_LBB160_24
        jnp tgl_LBB160_28
tgl_LBB160_24:
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[tgl_LCPI160_1]
        divsd xmm0, qword[tgl_LCPI160_2]
        call tgl_cos
        cvtsd2ss xmm0, xmm0
        movss dword[rbx + 96], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_17:
        movups xmm0, dqword[rbp - 32]
        movups dqword[rbx + 16], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_26:
        movss xmm0, dword[rbp - 32]
        movss dword[rbx + 88], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_25:
        movss xmm0, dword[rbp - 32]
        movss dword[rbx + 84], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_19:
        mov rsi, qword[rdi + 2600]
        lea r14, [rbp - 48]
        lea rdx, [rbp - 32]
        mov rdi, r14
        call gl_M4_MulV4
        movups xmm0, dqword[r14]
        movups dqword[rbx + 48], xmm0
        movss xmm0, dword[rbx + 60]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne tgl_LBB160_28
        jp tgl_LBB160_28
        lea rdi, [rbx + 112]
        movsd xmm0, qword[rbp - 48]
        movsd qword[rbx + 112], xmm0
        movss xmm0, dword[rbp - 40]
        movss dword[rbx + 120], xmm0
        call gl_V3_Norm
        jmp tgl_LBB160_28
tgl_LBB160_21:
        mov rdi, rbx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp gl_V3_Norm
tgl_LBB160_22:
        movss xmm0, dword[rbp - 32]
        movss dword[rbx + 76], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_27:
        movss xmm0, dword[rbp - 32]
        movss dword[rbx + 92], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_16:
        movups xmm0, dqword[rbp - 32]
        movups dqword[rbx], xmm0
        jmp tgl_LBB160_28
tgl_LBB160_18:
        movups xmm0, dqword[rbp - 32]
        movups dqword[rbx + 32], xmm0
tgl_LBB160_28:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
gl_V3_Norm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movss xmm0, dword[rdi]
        mulss xmm0, xmm0
        movsd xmm1, qword[rdi + 4]
        mulps xmm1, xmm1
        addss xmm0, xmm1
        shufps xmm1, xmm1, 85
        addss xmm1, xmm0
        cvtss2sd xmm0, xmm1
        call tgl_sqrt
        cvtsd2ss xmm0, xmm0
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne tgl_LBB161_2
        jp tgl_LBB161_2
        push 1
        pop rax
        jmp tgl_LBB161_3
tgl_LBB161_2:
        movsd xmm1, qword[rbx]
        movaps xmm2, xmm0
        unpcklps xmm2, xmm0
        divps xmm1, xmm2
        movlps qword[rbx], xmm1
        movss xmm1, dword[rbx + 8]
        divss xmm1, xmm0
        movss dword[rbx + 8], xmm1
        xor eax, eax
tgl_LBB161_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
glopLightModel:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, dword[rsi + 8]
        movss xmm0, dword[rsi + 16]
        movss dword[rbp - 16], xmm0
        movss xmm1, dword[rsi + 24]
        movss dword[rbp - 12], xmm1
        movss xmm1, dword[rsi + 32]
        movss dword[rbp - 8], xmm1
        movss xmm1, dword[rsi + 40]
        movss dword[rbp - 4], xmm1
        cmp eax, 2897
        je tgl_LBB162_1
        cmp eax, 2898
        je tgl_LBB162_7
        cmp eax, 2899
        jne tgl_LBB162_9
        xor eax, eax
tgl_LBB162_5:
        cmp rax, 4
        je tgl_LBB162_9
        movss xmm0, dword[rbp + 4*rax - 16]
        movss dword[rdi + 4*rax + 2320], xmm0
        inc rax
        jmp tgl_LBB162_5
tgl_LBB162_7:
        mov eax, 2344
        jmp tgl_LBB162_8
tgl_LBB162_1:
        mov eax, 2336
tgl_LBB162_8:
        cvttss2si ecx, xmm0
        mov dword[rdi + rax], ecx
tgl_LBB162_9:
        add rsp, 16
        pop rbp
        ret
tgl_warning:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
specbuf_get_buffer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15d, esi
        mov rbx, rdi
        mov r14, qword[rdi + 3368]
        mov r12, r14
tgl_LBB164_1:
        test r14, r14
        je tgl_LBB164_5
        cmp dword[r14], r15d
        je tgl_LBB164_4
        mov eax, dword[r14 + 4]
        cmp eax, dword[r12 + 4]
        cmovl r12, r14
        mov r14, qword[r14 + 4112]
        jmp tgl_LBB164_1
tgl_LBB164_5:
        test r12, r12
        je tgl_LBB164_7
        cmp dword[rbx + 3380], 7
        jg tgl_LBB164_8
tgl_LBB164_7:
        mov edi, 4120
        movss dword[rbp - 36], xmm0
        call malloc
        mov r14, rax
        inc dword[rbx + 3380]
        mov rax, qword[rbx + 3368]
        mov qword[r14 + 4112], rax
        mov qword[rbx + 3368], r14
        mov eax, dword[rbx + 3376]
        lea ecx, [rax + 1]
        mov dword[rbx + 3376], ecx
        mov dword[r14 + 4], eax
        mov dword[r14], r15d
        mov rdi, r14
        movss xmm0, dword[rbp - 36]
        call calc_buf
        jmp tgl_LBB164_9
tgl_LBB164_4:
        mov eax, dword[rbx + 3376]
        lea ecx, [rax + 1]
        mov dword[rbx + 3376], ecx
        mov dword[r14 + 4], eax
        jmp tgl_LBB164_9
tgl_LBB164_8:
        mov dword[r12], r15d
        mov eax, dword[rbx + 3376]
        lea ecx, [rax + 1]
        mov dword[rbx + 3376], ecx
        mov dword[r12 + 4], eax
        mov rdi, r12
        call calc_buf
        mov r14, r12
tgl_LBB164_9:
        mov rax, r14
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
glRenderMode:
        push rbp
        mov rbp, rsp
        mov rcx, qword[gl_ctx]
        xor eax, eax
        cmp dword[rcx + 2864], 7170
        jne tgl_LBB165_2
        mov edx, dword[rcx + 2908]
        mov eax, edx
        neg eax
        cmp dword[rcx + 2904], 0
        cmove eax, edx
        and dword[rcx + 2904], 0
        mov rdx, qword[rcx + 2872]
        mov qword[rcx + 2888], rdx
        and dword[rcx + 3168], 0
tgl_LBB165_2:
        cmp edi, 7170
        je tgl_LBB165_5
        cmp edi, 7168
        jne tgl_LBB165_6
        mov dword[rcx + 2864], 7168
        jmp tgl_LBB165_6
tgl_LBB165_5:
        mov dword[rcx + 2864], 7170
        mov rdx, qword[rcx + 2872]
        mov qword[rcx + 2888], rdx
        xorps xmm0, xmm0
        movups dqword[rcx + 2896], xmm0
tgl_LBB165_6:
        pop rbp
        ret
glSelectBuffer:
        push rbp
        mov rbp, rsp
        mov rax, qword[gl_ctx]
        mov qword[rax + 2872], rsi
        mov dword[rax + 2880], edi
        pop rbp
        ret
glopInitNames:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 2864], 7170
        jne tgl_LBB167_2
        and dword[rdi + 3168], 0
        and qword[rdi + 2896], 0
tgl_LBB167_2:
        pop rbp
        ret
glopPushName:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 2864], 7170
        jne tgl_LBB168_2
        mov eax, dword[rsi + 8]
        movsxd rcx, dword[rdi + 3168]
        lea edx, [rcx + 1]
        mov dword[rdi + 3168], edx
        mov dword[rdi + 4*rcx + 2912], eax
        and qword[rdi + 2896], 0
tgl_LBB168_2:
        pop rbp
        ret
glopPopName:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 2864], 7170
        jne tgl_LBB169_2
        dec dword[rdi + 3168]
        and qword[rdi + 2896], 0
tgl_LBB169_2:
        pop rbp
        ret
glopLoadName:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 2864], 7170
        jne tgl_LBB170_2
        mov eax, dword[rsi + 8]
        mov ecx, dword[rdi + 3168]
        dec ecx
        movsxd rcx, ecx
        mov dword[rdi + 4*rcx + 2912], eax
        and qword[rdi + 2896], 0
tgl_LBB170_2:
        pop rbp
        ret
glGetIntegerv:
        cmp edi, 3385
        je tgl_LBB171_9
        cmp edi, 3377
        je tgl_LBB171_7
        cmp edi, 3379
        je tgl_LBB171_8
        cmp edi, 3382
        je tgl_LBB171_11
        cmp edi, 3384
        je tgl_LBB171_9
        cmp edi, 2978
        jne tgl_LBB171_10
        mov rax, qword[gl_ctx]
        mov ecx, dword[rax + 2776]
        mov dword[rsi], ecx
        mov ecx, dword[rax + 2780]
        mov dword[rsi + 4], ecx
        mov ecx, dword[rax + 2784]
        mov dword[rsi + 8], ecx
        mov eax, dword[rax + 2788]
        mov dword[rsi + 12], eax
        ret
tgl_LBB171_9:
        mov dword[rsi], 8
        ret
tgl_LBB171_7:
        mov dword[rsi], 16
        ret
tgl_LBB171_8:
        mov dword[rsi], 256
        ret
tgl_LBB171_11:
        mov dword[rsi], 32
        ret
tgl_LBB171_10:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call gl_fatal_error
glGetFloatv:
        cmp edi, 2833
        je tgl_LBB172_9
        cmp edi, 2834
        je tgl_LBB172_8
        cmp edi, 2849
        je tgl_LBB172_9
        cmp edi, 2850
        je tgl_LBB172_8
        mov rax, qword[gl_ctx]
        cmp edi, 2982
        je tgl_LBB172_13
        cmp edi, 2983
        je tgl_LBB172_11
        cmp edi, 2984
        jne tgl_LBB172_10
        push 2
        jmp tgl_LBB172_12
tgl_LBB172_8:
        mov dword[rsi + 4], 1065353216
tgl_LBB172_9:
        mov dword[rsi], 1065353216
tgl_LBB172_10:
        ret
tgl_LBB172_11:
        push 1
tgl_LBB172_12:
        pop rcx
        jmp tgl_LBB172_14
tgl_LBB172_13:
        xor ecx, ecx
tgl_LBB172_14:
        push rbp
        mov rbp, rsp
        mov rax, qword[rax + 8*rcx + 2600]
        xor ecx, ecx
tgl_LBB172_15:
        cmp ecx, 16
        je tgl_LBB172_17
        movss xmm0, dword[rax + rcx]
        movss dword[rsi + 4*rcx], xmm0
        movss xmm0, dword[rax + rcx + 16]
        movss dword[rsi + 4*rcx + 4], xmm0
        movss xmm0, dword[rax + rcx + 32]
        movss dword[rsi + 4*rcx + 8], xmm0
        movss xmm0, dword[rax + rcx + 48]
        movss dword[rsi + 4*rcx + 12], xmm0
        add rcx, 4
        jmp tgl_LBB172_15
tgl_LBB172_17:
        pop rbp
        ret
ZB_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov r15d, esi
        mov r14d, edi
        push 64
        pop rdi
        call malloc
        mov rbx, rax
        mov dword[rax], r14d
        mov dword[rax + 4], r15d
        mov dword[rax + 12], r12d
        lea eax, [4*r14]
        mov dword[rbx + 8], eax
        or r12d, 2
        cmp r12d, 3
        jne tgl_LBB173_2
        and dword[rbx + 36], 0
        imul r14d, r15d
        add r14d, r14d
        mov edi, r14d
        call gl_malloc
        mov qword[rbx + 16], rax
        and dword[rbx + 32], 0
        and qword[rbx + 24], 0
        and qword[rbx + 56], 0
        jmp tgl_LBB173_3
tgl_LBB173_2:
        mov rdi, rbx
        call free
        xor ebx, ebx
tgl_LBB173_3:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ZB_close:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 32], 0
        je tgl_LBB174_2
        mov rdi, qword[rbx + 24]
        call free
tgl_LBB174_2:
        mov rdi, qword[rbx + 16]
        call free
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
ZB_resize:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        and edx, -4
        mov dword[rdi], edx
        mov dword[rdi + 4], ecx
        lea eax, [4*rdx]
        mov dword[rdi + 8], eax
        imul edx, ecx
        lea r15d, [rdx + rdx]
        mov rdi, qword[rdi + 16]
        call free
        mov edi, r15d
        call gl_malloc
        mov qword[rbx + 16], rax
        cmp dword[rbx + 32], 0
        je tgl_LBB175_2
        mov rdi, qword[rbx + 24]
        call free
tgl_LBB175_2:
        xor eax, eax
        test r14, r14
        jne tgl_LBB175_4
        mov edi, dword[rbx + 4]
        inc edi
        imul edi, dword[rbx + 8]
        call gl_malloc
        mov r14, rax
        push 1
        pop rax
tgl_LBB175_4:
        mov qword[rbx + 24], r14
        mov dword[rbx + 32], eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ZB_copyFrameBuffer:
        cmp dword[rdi + 12], 3
        jne tgl_LBB176_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15, qword[rdi + 24]
        mov eax, dword[rdi]
        shl eax, 2
        cdqe
        mov qword[rbp - 48], rax
        movsxd r13, edx
        xor r12d, r12d
tgl_LBB176_2:
        cmp r12d, dword[r14 + 4]
        jge tgl_LBB176_4
        mov rdi, rbx
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        call memcpy
        add rbx, r13
        movsxd rax, dword[r14 + 8]
        add r15, rax
        inc r12d
        jmp tgl_LBB176_2
tgl_LBB176_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
tgl_LBB176_5:
        ret
memset_s:
        push rbp
        mov rbp, rsp
        mov r8d, esi
        shl r8d, 16
        or r8d, esi
        mov eax, edx
        sar eax, 3
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        movd xmm0, r8d
        pshufd xmm0, xmm0, 0
tgl_LBB177_1:
        cmp ecx, eax
        je tgl_LBB177_3
        movdqu dqword[rdi], xmm0
        add rdi, 16
        inc ecx
        jmp tgl_LBB177_1
tgl_LBB177_3:
        and edx, 7
        xor eax, eax
tgl_LBB177_4:
        cmp edx, eax
        je tgl_LBB177_6
        mov word[rdi + 2*rax], si
        inc rax
        jmp tgl_LBB177_4
tgl_LBB177_6:
        pop rbp
        ret
memset_l:
        push rbp
        mov rbp, rsp
        mov eax, edx
        sar eax, 2
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        movd xmm0, esi
        pshufd xmm0, xmm0, 0
tgl_LBB178_1:
        cmp ecx, eax
        je tgl_LBB178_3
        movdqu dqword[rdi], xmm0
        add rdi, 16
        inc ecx
        jmp tgl_LBB178_1
tgl_LBB178_3:
        and edx, 3
        xor eax, eax
tgl_LBB178_4:
        cmp edx, eax
        je tgl_LBB178_6
        mov dword[rdi + 4*rax], esi
        inc rax
        jmp tgl_LBB178_4
tgl_LBB178_6:
        pop rbp
        ret
memset_RGB24:
        push rbp
        mov rbp, rsp
        mov byte[rdi], sil
        mov byte[rdi + 1], dl
        mov byte[rdi + 2], cl
        mov byte[rdi + 3], sil
        mov byte[rdi + 4], dl
        mov byte[rdi + 5], cl
        mov byte[rdi + 6], sil
        mov byte[rdi + 7], dl
        mov byte[rdi + 8], cl
        mov byte[rdi + 9], sil
        mov byte[rdi + 10], dl
        mov byte[rdi + 11], cl
        movups xmm0, dqword[rdi]
        mov rax, qword[rdi + 16]
        sar r8, 2
        add rdi, 40
        push 1
        pop rcx
tgl_LBB179_1:
        cmp rcx, r8
        jge tgl_LBB179_3
        movups dqword[rdi - 16], xmm0
        mov qword[rdi], rax
        inc rcx
        add rdi, 24
        jmp tgl_LBB179_1
tgl_LBB179_3:
        pop rbp
        ret
        align 4
tgl_LCPI180_0:
        dd 0x3f800000
ZB_fillTriangleMapping:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 144
        mov eax, dword[rdx + 4]
        cmp eax, dword[rsi + 4]
        mov r8, rdx
        cmovl r8, rsi
        cmovl rsi, rdx
        mov qword[rbp - 152], rdi
        mov eax, dword[rcx + 4]
        mov edx, dword[rsi + 4]
        cmp eax, edx
        jge tgl_LBB180_2
        mov r9, rsi
        mov rsi, rcx
        jmp tgl_LBB180_3
tgl_LBB180_2:
        cmp eax, dword[r8 + 4]
        mov rdi, rcx
        cmovl rdi, r8
        mov r9, r8
        cmovl r9, rcx
        mov eax, edx
        mov edx, dword[r9 + 4]
        mov r8, rdi
tgl_LBB180_3:
        mov qword[rbp - 88], r9
        movd xmm0, dword[r9]
        movd xmm1, edx
        punpckldq xmm1, xmm0
        mov qword[rbp - 120], rsi
        movd xmm0, dword[rsi]
        movd xmm2, eax
        movdqa xmm3, xmm2
        punpckldq xmm3, xmm0
        psubd xmm1, xmm3
        cvtdq2ps xmm3, xmm1
        mov qword[rbp - 128], r8
        movq xmm1, qword[r8]
        punpckldq xmm0, xmm2
        psubd xmm1, xmm0
        cvtdq2ps xmm2, xmm1
        movaps xmm0, xmm3
        mulps xmm0, xmm2
        movaps xmm4, xmm0
        shufps xmm4, xmm0, 85
        subss xmm4, xmm0
        xorps xmm0, xmm0
        ucomiss xmm4, xmm0
        jne tgl_LBB180_4
        jp tgl_LBB180_4
tgl_LBB180_41:
        add rsp, 144
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB180_4:
        movss xmm1, dword[tgl_LCPI180_0]
        divss xmm1, xmm4
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        shufps xmm3, xmm3, 85
        mulss xmm3, xmm1
        movaps xmm5, xmm1
        mulss xmm5, xmm2
        shufps xmm2, xmm2, 85
        mulss xmm2, xmm1
        mov r8, qword[rbp - 88]
        mov ecx, dword[r8 + 8]
        mov rsi, qword[rbp - 120]
        mov edx, dword[rsi + 8]
        sub ecx, edx
        cvtsi2ss xmm6, ecx
        mov rdi, qword[rbp - 128]
        mov ecx, dword[rdi + 8]
        sub ecx, edx
        cvtsi2ss xmm7, ecx
        movaps xmm8, xmm2
        mulss xmm8, xmm6
        movaps xmm9, xmm4
        mulss xmm9, xmm7
        subss xmm8, xmm9
        cvttss2si r10d, xmm8
        mulss xmm7, xmm3
        mulss xmm6, xmm5
        subss xmm7, xmm6
        cvttss2si ecx, xmm7
        mov dword[rbp - 100], ecx
        movq xmm6, qword[r8 + 12]
        movq xmm7, qword[rsi + 12]
        psubd xmm6, xmm7
        cvtdq2ps xmm6, xmm6
        movq xmm8, qword[rdi + 12]
        psubd xmm8, xmm7
        cvtdq2ps xmm7, xmm8
        shufps xmm3, xmm3, 0
        mulps xmm3, xmm7
        shufps xmm5, xmm5, 0
        mulps xmm5, xmm6
        subps xmm3, xmm5
        shufps xmm2, xmm2, 0
        mulps xmm2, xmm6
        shufps xmm4, xmm4, 0
        mulps xmm4, xmm7
        subps xmm2, xmm4
        cvttps2dq xmm2, xmm2
        mov rdx, qword[rbp - 152]
        mov ecx, dword[rdx + 8]
        imul ecx, eax
        movsxd rsi, ecx
        add rsi, qword[rdx + 24]
        cvttps2dq xmm3, xmm3
        imul eax, dword[rdx]
        cdqe
        add rax, rax
        add rax, qword[rdx + 16]
        mov r15, qword[rdx + 56]
        lea r12d, [r10 + r10]
        movdqa xmm4, xmm2
        paddd xmm4, xmm2
        lea r13d, [r10 + 2*r10]
        movdqa xmm5, xmm4
        paddd xmm5, xmm2
        lea r11d, [4*r10]
        movdqa xmm6, xmm2
        pslld xmm6, 2
        ucomiss xmm1, xmm0
        mov rcx, r8
        cmova rcx, rdi
        mov qword[rbp - 184], rcx
        cmova rdi, r8
        mov qword[rbp - 176], rdi
        mov r8, rax
        xor ecx, ecx
        mov qword[rbp - 144], rax
        mov qword[rbp - 136], rax
tgl_LBB180_5:
        cmp ecx, 2
        je tgl_LBB180_41
        mov dword[rbp - 56], ebx
        test ecx, ecx
        mov qword[rbp - 160], rcx
        je tgl_LBB180_7
        mov rbx, rdi
        mov qword[rbp - 64], rdx
        mov dword[rbp - 48], r14d
        mov rax, qword[rbp - 128]
        mov edi, dword[rax + 4]
        mov rcx, qword[rbp - 88]
        sub edi, dword[rcx + 4]
        lea edx, [rdi + 1]
        mov dword[rbp - 44], edx
        ucomiss xmm1, xmm0
        mov r14, rcx
        mov rdx, rax
        mov qword[rbp - 80], rax
        mov rax, rcx
        mov rcx, qword[rbp - 160]
        jbe tgl_LBB180_9
        jmp tgl_LBB180_14
tgl_LBB180_7:
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + 4]
        mov r14, qword[rbp - 120]
        mov eax, dword[r14 + 4]
        sub edx, eax
        mov dword[rbp - 44], edx
        mov rdx, qword[rbp - 184]
        mov edi, dword[rdx + 4]
        sub edi, eax
        mov qword[rbp - 64], r14
        mov rbx, qword[rbp - 176]
tgl_LBB180_9:
        mov dword[rbp - 52], 0
        mov r9d, dword[r14]
        mov eax, 0
        test edi, edi
        jle tgl_LBB180_11
        mov eax, dword[rdx]
        sub eax, r9d
        shl eax, 16
        cdq
        idiv edi
tgl_LBB180_11:
        mov edx, eax
        sar edx, 16
        lea edi, [rdx + 1]
        mov dword[rbp - 108], edi
        mov edi, edx
        imul edi, r10d
        add edi, dword[rbp - 100]
        mov qword[rbp - 136], rdi
        add edi, r10d
        mov dword[rbp - 104], edi
        movzx eax, ax
        mov dword[rbp - 112], eax
        mov eax, dword[r14 + 8]
        mov dword[rbp - 48], eax
        mov qword[rbp - 144], rdx
        movd xmm7, edx
        pshufd xmm8, xmm2, 245
        pmuludq xmm8, xmm7
        pshufd xmm8, xmm8, 232
        pmuludq xmm7, xmm2
        pshufd xmm7, xmm7, 232
        punpckldq xmm7, xmm8
        paddd xmm7, xmm3
        movq xmm8, qword[r14 + 12]
        movdqa xmm9, xmm7
        paddd xmm9, xmm2
        test ecx, ecx
        je tgl_LBB180_13
        mov qword[rbp - 80], rbx
        mov rax, qword[rbp - 64]
        mov ebx, dword[rbp - 56]
        mov r14d, dword[rbp - 48]
        mov edx, dword[rbp - 44]
        jmp tgl_LBB180_18
tgl_LBB180_13:
        mov edi, dword[rbx + 4]
        mov rax, qword[rbp - 64]
        sub edi, dword[rax + 4]
        mov dword[rbp - 52], 0
        mov qword[rbp - 80], rbx
tgl_LBB180_14:
        mov ebx, dword[rax]
        test edi, edi
        mov r14d, dword[rbp - 48]
        jle tgl_LBB180_15
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 80]
        mov eax, dword[rax]
        sub eax, ebx
        shl eax, 16
        cdq
        idiv edi
        mov dword[rbp - 68], eax
        mov rax, qword[rbp - 96]
        jmp tgl_LBB180_17
tgl_LBB180_15:
        mov dword[rbp - 68], 0
tgl_LBB180_17:
        mov edx, dword[rbp - 44]
        shl ebx, 16
tgl_LBB180_18:
        mov qword[rbp - 96], rax
tgl_LBB180_19:
        test edx, edx
        jle tgl_LBB180_40
        mov dword[rbp - 44], edx
        mov dword[rbp - 56], ebx
        mov eax, ebx
        sar eax, 16
        sub eax, r9d
        lea ecx, [4*r9]
        movsxd rdx, ecx
        mov qword[rbp - 64], rsi
        add rdx, rsi
        movsxd rcx, r9d
        mov qword[rbp - 168], r8
        lea rdi, [r8 + 2*rcx]
        mov dword[rbp - 48], r14d
        movdqa xmm10, xmm8
tgl_LBB180_21:
        cmp eax, 2
        jle tgl_LBB180_22
        mov r8d, r14d
        shr r8d, 14
        movzx ecx, word[rdi]
        cmp r8d, ecx
        jb tgl_LBB180_29
        pshufd xmm11, xmm10, 85
        movd ecx, xmm11
        and ecx, 1069547520
        movd ebx, xmm10
        or ebx, ecx
        shr ebx, 14
        mov ecx, dword[r15 + 4*rbx]
        mov dword[rdx], ecx
        mov word[rdi], r8w
tgl_LBB180_29:
        lea r8d, [r10 + r14]
        shr r8d, 14
        movzx ecx, word[rdi + 2]
        cmp r8d, ecx
        jb tgl_LBB180_31
        movdqa xmm11, xmm10
        paddd xmm11, xmm2
        pshufd xmm12, xmm11, 85
        movd ecx, xmm12
        and ecx, 1069547520
        movd ebx, xmm11
        or ebx, ecx
        shr ebx, 14
        mov ecx, dword[r15 + 4*rbx]
        mov dword[rdx + 4], ecx
        mov word[rdi + 2], r8w
tgl_LBB180_31:
        lea r8d, [r12 + r14]
        shr r8d, 14
        movzx ecx, word[rdi + 4]
        cmp r8d, ecx
        jb tgl_LBB180_33
        movdqa xmm11, xmm10
        paddd xmm11, xmm4
        pshufd xmm12, xmm11, 85
        movd ecx, xmm12
        and ecx, 1069547520
        movd ebx, xmm11
        or ebx, ecx
        shr ebx, 14
        mov ecx, dword[r15 + 4*rbx]
        mov dword[rdx + 8], ecx
        mov word[rdi + 4], r8w
tgl_LBB180_33:
        lea r8d, [r14 + r13]
        shr r8d, 14
        movzx ecx, word[rdi + 6]
        cmp r8d, ecx
        jb tgl_LBB180_35
        movdqa xmm11, xmm10
        paddd xmm11, xmm5
        pshufd xmm12, xmm11, 85
        movd ecx, xmm12
        and ecx, 1069547520
        movd ebx, xmm11
        or ebx, ecx
        shr ebx, 14
        mov ecx, dword[r15 + 4*rbx]
        mov dword[rdx + 12], ecx
        mov word[rdi + 6], r8w
tgl_LBB180_35:
        add r14d, r11d
        paddd xmm10, xmm6
        add rdi, 8
        add rdx, 16
        add eax, -4
        jmp tgl_LBB180_21
tgl_LBB180_22:
        xor r8d, r8d
tgl_LBB180_23:
        test eax, eax
        js tgl_LBB180_36
        mov ecx, r14d
        shr ecx, 14
        movzx ebx, word[rdi + r8]
        cmp ecx, ebx
        jb tgl_LBB180_26
        pshufd xmm11, xmm10, 85
        movd ebx, xmm11
        and ebx, 1069547520
        movd esi, xmm10
        or esi, ebx
        shr esi, 14
        mov esi, dword[r15 + 4*rsi]
        mov dword[rdx + 2*r8], esi
        mov word[rdi + r8], cx
tgl_LBB180_26:
        add r14d, r10d
        paddd xmm10, xmm2
        dec eax
        add r8, 2
        jmp tgl_LBB180_23
tgl_LBB180_36:
        mov eax, dword[rbp - 52]
        add eax, dword[rbp - 112]
        test eax, eax
        jle tgl_LBB180_37
        add eax, -65536
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 108]
        mov ecx, dword[rbp - 104]
        movdqa xmm10, xmm9
        jmp tgl_LBB180_39
tgl_LBB180_37:
        mov dword[rbp - 52], eax
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 136]
        movdqa xmm10, xmm7
tgl_LBB180_39:
        mov rsi, qword[rbp - 64]
        mov r8, qword[rbp - 168]
        mov ebx, dword[rbp - 56]
        mov r14d, dword[rbp - 48]
        mov edx, dword[rbp - 44]
        dec edx
        paddd xmm8, xmm10
        add r14d, ecx
        add r9d, eax
        add ebx, dword[rbp - 68]
        mov rcx, qword[rbp - 152]
        movsxd rax, dword[rcx + 8]
        add rsi, rax
        movsxd rax, dword[rcx]
        lea r8, [r8 + 2*rax]
        mov rcx, qword[rbp - 160]
        mov rax, qword[rbp - 96]
        jmp tgl_LBB180_19
tgl_LBB180_40:
        inc ecx
        mov rdi, qword[rbp - 80]
        mov rdx, rax
        jmp tgl_LBB180_5
gl_MoveV3:
        push rbp
        mov rbp, rsp
        push 12
        pop rdx
        pop rbp
        jmp memcpy
gl_MulM4V3:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi]
        movss xmm1, dword[rsi + 4]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        movss xmm2, dword[rsi + 8]
        mulss xmm2, dword[rdx + 8]
        addss xmm1, xmm0
        addss xmm2, xmm1
        addss xmm2, dword[rsi + 12]
        movss dword[rdi], xmm2
        movss xmm0, dword[rsi + 16]
        movss xmm1, dword[rsi + 20]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        movss xmm2, dword[rsi + 24]
        mulss xmm2, dword[rdx + 8]
        addss xmm1, xmm0
        addss xmm2, xmm1
        addss xmm2, dword[rsi + 28]
        movss dword[rdi + 4], xmm2
        movss xmm0, dword[rsi + 32]
        movss xmm1, dword[rsi + 36]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 40]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        addss xmm0, dword[rsi + 44]
        movss dword[rdi + 8], xmm0
        pop rbp
        ret
gl_MulM3V3:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[rsi]
        movss xmm1, dword[rsi + 4]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 8]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss dword[rdi], xmm0
        movss xmm0, dword[rsi + 16]
        movss xmm1, dword[rsi + 20]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 24]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss dword[rdi + 4], xmm0
        movss xmm0, dword[rsi + 32]
        movss xmm1, dword[rsi + 36]
        mulss xmm0, dword[rdx]
        mulss xmm1, dword[rdx + 4]
        addss xmm1, xmm0
        movss xmm0, dword[rsi + 40]
        mulss xmm0, dword[rdx + 8]
        addss xmm0, xmm1
        movss dword[rdi + 8], xmm0
        pop rbp
        ret
        align 16
tgl_LCPI184_0:
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x3f800000
gl_M4_InvOrtho:
        push rbp
        mov rbp, rsp
        lea rax, [rbp + 16]
        xor ecx, ecx
        mov rdx, rdi
        mov rsi, rax
tgl_LBB184_1:
        cmp rcx, 3
        je tgl_LBB184_6
        xor r8d, r8d
tgl_LBB184_3:
        cmp r8, 12
        je tgl_LBB184_5
        movss xmm0, dword[rsi + 4*r8]
        movss dword[rdx + r8], xmm0
        add r8, 4
        jmp tgl_LBB184_3
tgl_LBB184_5:
        inc rcx
        add rsi, 4
        add rdx, 16
        jmp tgl_LBB184_1
tgl_LBB184_6:
        movaps xmm0, dqword[tgl_LCPI184_0]
        movups dqword[rdi + 48], xmm0
        xor ecx, ecx
        mov rdx, rax
tgl_LBB184_7:
        cmp rcx, 3
        je tgl_LBB184_12
        xorps xmm0, xmm0
        xor esi, esi
tgl_LBB184_9:
        cmp rsi, 48
        je tgl_LBB184_11
        movss xmm1, dword[rdx + rsi]
        mulss xmm1, dword[rax + rsi + 12]
        subss xmm0, xmm1
        add rsi, 16
        jmp tgl_LBB184_9
tgl_LBB184_11:
        mov rsi, rcx
        shl rsi, 4
        movss dword[rdi + rsi + 12], xmm0
        inc rcx
        add rdx, 4
        jmp tgl_LBB184_7
tgl_LBB184_12:
        pop rbp
        ret
        align 4
tgl_LCPI185_0:
        dd 0x3f800000
Matrix_Inv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rsi
        mov r15, rdi
        mov eax, edx
        imul eax, eax
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
tgl_LBB185_1:
        cmp rax, rcx
        je tgl_LBB185_2
        and dword[r15 + 4*rcx], 0
        inc rcx
        jmp tgl_LBB185_1
tgl_LBB185_2:
        lea r10d, [rdx + 1]
        xor eax, eax
        test edx, edx
        mov r11d, 0
        cmovg r11d, edx
        mov rcx, r11
tgl_LBB185_3:
        sub rcx, 1
        jb tgl_LBB185_4
        cdqe
        mov dword[r15 + 4*rax], 1065353216
        add eax, r10d
        jmp tgl_LBB185_3
tgl_LBB185_4:
        movsxd rax, edx
        mov qword[rbp - 104], rax
        mov ebx, edx
        push 1
        pop rax
        xor r12d, r12d
        mov dword[rbp - 64], edx
        xor r13d, r13d
        mov dword[rbp - 60], eax
        mov qword[rbp - 112], rdx
        mov dword[rbp - 68], r10d
        mov qword[rbp - 96], r11
        mov qword[rbp - 88], rbx
tgl_LBB185_7:
        cmp r13, r11
        je tgl_LBB185_8
        mov dword[rbp - 72], r12d
        mov ebx, dword[rbp - 60]
        movsxd rax, ebx
        mov r12, qword[rbp - 104]
        sub r12, rax
        mov eax, edx
        imul eax, r13d
        add eax, r13d
        cdqe
        movss xmm0, dword[r14 + 4*rax]
        movss dword[rbp - 44], xmm0
        mov esi, dword[rbp - 64]
        mov eax, r13d
        mov qword[rbp - 56], rax
        mov qword[rbp - 120], r13
tgl_LBB185_11:
        sub r12, 1
        jb tgl_LBB185_15
        mov dword[rbp - 76], esi
        movsxd r13, esi
        cvtss2sd xmm0, dword[r14 + 4*r13]
        call tgl_fabs
        movsd qword[rbp - 128], xmm0
        cvtss2sd xmm0, dword[rbp - 44]
        call tgl_fabs
        movsd xmm1, qword[rbp - 128]
        ucomisd xmm1, xmm0
        jbe tgl_LBB185_14
        movss xmm0, dword[r14 + 4*r13]
        movss dword[rbp - 44], xmm0
        mov eax, ebx
        mov qword[rbp - 56], rax
tgl_LBB185_14:
        inc ebx
        mov rdx, qword[rbp - 112]
        mov esi, dword[rbp - 76]
        add esi, edx
        mov r13, qword[rbp - 120]
        jmp tgl_LBB185_11
tgl_LBB185_15:
        xorps xmm0, xmm0
        movss xmm1, dword[rbp - 44]
        ucomiss xmm1, xmm0
        jne tgl_LBB185_17
        jnp tgl_LBB185_16
tgl_LBB185_17:
        mov eax, dword[rbp - 56]
        cmp r13, rax
        mov r10d, dword[rbp - 68]
        mov r11, qword[rbp - 96]
        mov rbx, qword[rbp - 88]
        mov r12d, dword[rbp - 72]
        jne tgl_LBB185_18
tgl_LBB185_21:
        lea rax, [r13 + 1]
        movss xmm0, dword[tgl_LCPI185_0]
        divss xmm0, dword[rbp - 44]
        mov ecx, r12d
        mov rsi, r11
tgl_LBB185_22:
        sub rsi, 1
        jb tgl_LBB185_23
        movsxd rcx, ecx
        movss xmm1, dword[r14 + 4*rcx]
        mulss xmm1, xmm0
        movss dword[r14 + 4*rcx], xmm1
        movss xmm1, dword[r15 + 4*rcx]
        mulss xmm1, xmm0
        movss dword[r15 + 4*rcx], xmm1
        inc ecx
        jmp tgl_LBB185_22
tgl_LBB185_23:
        xor ecx, ecx
        xor r9d, r9d
tgl_LBB185_24:
        cmp r9, r11
        je tgl_LBB185_6
        cmp r9, r13
        jne tgl_LBB185_26
tgl_LBB185_29:
        inc r9
        add ecx, edx
        jmp tgl_LBB185_24
tgl_LBB185_26:
        mov esi, edx
        imul esi, r9d
        add esi, r13d
        movsxd rsi, esi
        movss xmm0, dword[r14 + 4*rsi]
        mov esi, r12d
        mov edi, ecx
        mov r8, rbx
tgl_LBB185_27:
        sub r8, 1
        jb tgl_LBB185_29
        movsxd rsi, esi
        movss xmm1, dword[r14 + 4*rsi]
        mulss xmm1, xmm0
        movsxd rdi, edi
        movss xmm2, dword[r14 + 4*rdi]
        subss xmm2, xmm1
        movss dword[r14 + 4*rdi], xmm2
        movss xmm1, dword[r15 + 4*rsi]
        mulss xmm1, xmm0
        movss xmm2, dword[r15 + 4*rdi]
        subss xmm2, xmm1
        movss dword[r15 + 4*rdi], xmm2
        inc edi
        inc esi
        jmp tgl_LBB185_27
tgl_LBB185_6:
        inc dword[rbp - 60]
        add dword[rbp - 64], r10d
        add r12d, edx
        mov r13, rax
        jmp tgl_LBB185_7
tgl_LBB185_18:
        mov rax, qword[rbp - 56]
        imul eax, edx
        mov qword[rbp - 56], rax
        mov eax, r12d
        mov rcx, rbx
tgl_LBB185_19:
        sub rcx, 1
        jb tgl_LBB185_21
        cdqe
        movss xmm0, dword[r14 + 4*rax]
        mov rsi, qword[rbp - 56]
        movsxd rsi, esi
        movss xmm1, dword[r14 + 4*rsi]
        movss dword[r14 + 4*rax], xmm1
        movss dword[r14 + 4*rsi], xmm0
        movss xmm0, dword[r15 + 4*rax]
        movss xmm1, dword[r15 + 4*rsi]
        movss dword[r15 + 4*rax], xmm1
        movss dword[r15 + 4*rsi], xmm0
        inc esi
        mov qword[rbp - 56], rsi
        inc eax
        jmp tgl_LBB185_19
tgl_LBB185_8:
        xor eax, eax
        jmp tgl_LBB185_9
tgl_LBB185_16:
        push 1
        pop rax
tgl_LBB185_9:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
tgl_LCPI186_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gl_M3_Inv:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rsi + 16]
        movss xmm5, dword[rsi]
        movss xmm0, dword[rsi + 4]
        movaps xmm6, xmm5
        mulss xmm6, xmm1
        movss xmm3, dword[rsi + 32]
        mulss xmm6, xmm3
        movss xmm2, dword[rsi + 20]
        mulss xmm5, xmm2
        movss xmm4, dword[rsi + 28]
        mulss xmm5, xmm4
        subss xmm6, xmm5
        movss xmm5, dword[rsi + 12]
        movaps xmm7, xmm5
        mulss xmm7, xmm0
        mulss xmm7, xmm3
        subss xmm6, xmm7
        movss xmm7, dword[rsi + 8]
        mulss xmm5, xmm7
        mulss xmm5, xmm4
        addss xmm5, xmm6
        movss xmm6, dword[rsi + 24]
        mulss xmm0, xmm6
        mulss xmm0, xmm2
        addss xmm0, xmm5
        mulss xmm7, xmm6
        mulss xmm7, xmm1
        subss xmm0, xmm7
        mulss xmm1, xmm3
        mulss xmm2, xmm4
        subss xmm1, xmm2
        divss xmm1, xmm0
        movss dword[rdi], xmm1
        movss xmm2, dword[rsi + 4]
        movss xmm1, dword[rsi + 8]
        mulss xmm2, dword[rsi + 32]
        mulss xmm1, dword[rsi + 28]
        subss xmm2, xmm1
        movaps xmm1, dqword[tgl_LCPI186_0]
        xorps xmm2, xmm1
        divss xmm2, xmm0
        movss dword[rdi + 4], xmm2
        movss xmm2, dword[rsi + 4]
        movss xmm3, dword[rsi + 8]
        mulss xmm3, dword[rsi + 16]
        mulss xmm2, dword[rsi + 20]
        subss xmm3, xmm2
        xorps xmm3, xmm1
        divss xmm3, xmm0
        movss dword[rdi + 8], xmm3
        movss xmm2, dword[rsi + 12]
        movss xmm3, dword[rsi + 20]
        mulss xmm2, dword[rsi + 32]
        mulss xmm3, dword[rsi + 24]
        subss xmm2, xmm3
        xorps xmm2, xmm1
        divss xmm2, xmm0
        movss dword[rdi + 12], xmm2
        movss xmm2, dword[rsi]
        movss xmm3, dword[rsi + 8]
        mulss xmm2, dword[rsi + 32]
        mulss xmm3, dword[rsi + 24]
        subss xmm2, xmm3
        divss xmm2, xmm0
        movss dword[rdi + 16], xmm2
        movss xmm2, dword[rsi]
        movss xmm3, dword[rsi + 8]
        mulss xmm2, dword[rsi + 20]
        mulss xmm3, dword[rsi + 12]
        subss xmm2, xmm3
        xorps xmm2, xmm1
        divss xmm2, xmm0
        movss dword[rdi + 20], xmm2
        movss xmm2, dword[rsi + 12]
        movss xmm3, dword[rsi + 16]
        mulss xmm2, dword[rsi + 28]
        mulss xmm3, dword[rsi + 24]
        subss xmm2, xmm3
        divss xmm2, xmm0
        movss dword[rdi + 24], xmm2
        movss xmm2, dword[rsi]
        movss xmm3, dword[rsi + 4]
        mulss xmm2, dword[rsi + 28]
        mulss xmm3, dword[rsi + 24]
        subss xmm2, xmm3
        xorps xmm2, xmm1
        divss xmm2, xmm0
        movss dword[rdi + 28], xmm2
        movss xmm1, dword[rsi]
        movss xmm2, dword[rsi + 4]
        mulss xmm1, dword[rsi + 16]
        mulss xmm2, dword[rsi + 12]
        subss xmm1, xmm2
        divss xmm1, xmm0
        movss dword[rdi + 32], xmm1
        pop rbp
        ret
        align 16
tgl_LCPI187_0:
        db 248
        db 252
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
        db 1 dup 0
tgl_LCPI187_1:
        dw 256
        dw 8
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
        db 2 dup 0
tgl_LCPI187_2:
        db 248
        db 252
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
        db 0
tgl_LCPI187_3:
        dw 256
        dw 8
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
gl_convertRGB_to_5R6G5B:
        push rbp
        mov rbp, rsp
        imul edx, ecx
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movd xmm0, dword[tgl_LCPI187_2]
        pxor xmm1, xmm1
        movd xmm2, dword[tgl_LCPI187_3]
tgl_LBB187_1:
        cmp rdx, rax
        je tgl_LBB187_3
        movzx ecx, word[rsi]
        movd xmm3, ecx
        pand xmm3, xmm0
        punpcklbw xmm3, xmm1
        pmullw xmm3, xmm2
        movdqa xmm4, xmm3
        psrld xmm4, 16
        por xmm4, xmm3
        movd ecx, xmm4
        movzx r8d, byte[rsi + 2]
        shr r8d, 3
        or r8d, ecx
        mov word[rdi + 2*rax], r8w
        add rsi, 3
        inc rax
        jmp tgl_LBB187_1
tgl_LBB187_3:
        pop rbp
        ret
        align 16
tgl_LCPI188_0:
        dq 0x40f0000000000000
        dq 0x40f0000000000000
gl_resizeImage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r14, rcx
        mov r13, rdi
        lea eax, [r8 - 1]
        cvtsi2ss xmm1, eax
        lea eax, [rsi - 1]
        cvtsi2ss xmm0, eax
        divss xmm1, xmm0
        movss dword[rbp - 60], xmm1
        dec r9d
        cvtsi2ss xmm1, r9d
        lea eax, [rdx - 1]
        cvtsi2ss xmm0, eax
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        mov qword[rbp - 112], rsi
        divss xmm1, xmm0
        movss dword[rbp - 56], xmm1
        test edx, edx
        cmovle edx, eax
        mov qword[rbp - 88], rdx
        mov qword[rbp - 80], r8
        lea ecx, [r8 + 2*r8]
        mov dword[rbp - 52], ecx
        xorps xmm0, xmm0
        movss dword[rbp - 44], xmm0
tgl_LBB188_1:
        cmp eax, dword[rbp - 88]
        je tgl_LBB188_13
        mov qword[rbp - 96], rax
        movss xmm0, dword[rbp - 44]
        cvttss2si eax, xmm0
        cvtss2sd xmm0, xmm0
        movaps dqword[rbp - 128], xmm0
        lea ecx, [rax + 1]
        mov r15, qword[rbp - 80]
        imul ecx, r15d
        mov qword[rbp - 72], rcx
        imul r15d, eax
        imul eax, dword[rbp - 52]
        mov qword[rbp - 104], rax
        xor r12d, r12d
        xorps xmm0, xmm0
tgl_LBB188_3:
        cmp r12d, dword[rbp - 112]
        je tgl_LBB188_12
        cvttss2si ebx, xmm0
        movss dword[rbp - 48], xmm0
        cvtss2sd xmm0, xmm0
        movaps dqword[rbp - 160], xmm0
        call tgl_floor
        movaps dqword[rbp - 144], xmm0
        movapd xmm0, dqword[rbp - 128]
        call tgl_floor
        movapd xmm1, dqword[rbp - 128]
        unpcklpd xmm1, dqword[rbp - 160]
        unpcklpd xmm0, dqword[rbp - 144]
        subpd xmm1, xmm0
        mulpd xmm1, dqword[tgl_LCPI188_0]
        cvttpd2dq xmm0, xmm1
        movd eax, xmm0
        pshufd xmm0, xmm0, 85
        movd ecx, xmm0
        lea edx, [rax + rcx]
        cmp edx, 65536
        jg tgl_LBB188_8
        lea edx, [r15 + rbx]
        lea edx, [rdx + 2*rdx]
        add edx, 3
        mov rsi, qword[rbp - 72]
        add esi, ebx
        lea esi, [rsi + 2*rsi]
        lea edi, [rbx + 2*rbx]
        add edi, dword[rbp - 104]
        xor r8d, r8d
        movss xmm0, dword[rbp - 48]
tgl_LBB188_6:
        cmp r8, 3
        je tgl_LBB188_11
        lea r9d, [rdi + r8]
        movsxd r9, r9d
        movzx r9d, byte[r14 + r9]
        lea r10d, [rdx + r8]
        movsxd r10, r10d
        movzx r10d, byte[r14 + r10]
        lea r11d, [rsi + r8]
        movsxd r11, r11d
        movzx r11d, byte[r14 + r11]
        sub r10d, r9d
        imul r10d, ecx
        sub r11d, r9d
        imul r11d, eax
        add r11d, r10d
        shr r11d, 16
        add r11b, r9b
        mov byte[r13 + r8], r11b
        inc r8
        jmp tgl_LBB188_6
tgl_LBB188_8:
        mov edx, 65536
        sub edx, ecx
        mov ecx, 65536
        sub ecx, eax
        mov rax, qword[rbp - 72]
        add eax, ebx
        lea eax, [rax + 2*rax]
        add ebx, r15d
        lea esi, [rbx + 2*rbx]
        push 3
        pop rdi
        movss xmm0, dword[rbp - 48]
tgl_LBB188_9:
        cmp rdi, 6
        je tgl_LBB188_11
        lea r8d, [rax + 3]
        movsxd r8, r8d
        movzx r8d, byte[r14 + r8]
        cdqe
        movzx r9d, byte[r14 + rax]
        lea r10d, [rsi + rdi]
        movsxd r10, r10d
        movzx r10d, byte[r14 + r10]
        sub r9d, r8d
        imul r9d, edx
        sub r10d, r8d
        imul r10d, ecx
        add r10d, r9d
        shr r10d, 16
        add r10b, r8b
        mov byte[r13 + rdi - 3], r10b
        inc rdi
        inc eax
        jmp tgl_LBB188_9
tgl_LBB188_11:
        add r13, 3
        addss xmm0, dword[rbp - 60]
        inc r12d
        jmp tgl_LBB188_3
tgl_LBB188_12:
        movss xmm0, dword[rbp - 44]
        addss xmm0, dword[rbp - 56]
        movss dword[rbp - 44], xmm0
        mov rax, qword[rbp - 96]
        inc eax
        jmp tgl_LBB188_1
tgl_LBB188_13:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_fixme:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 4
tgl_LCPI190_0:
        dd 0x3f800000
tgl_LCPI190_1:
        dd 0x47780000
tgl_LCPI190_2:
        dd 0x44800000
tgl_LCPI190_3:
        dd 0x477c0000
tgl_LCPI190_4:
        dd 0x44000000
glopArrayElement:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov rbx, rdi
        mov r15d, dword[rdi + 3352]
        mov r14d, dword[rsi + 8]
        test r15b, 2
        je tgl_LBB190_5
        mov edx, dword[rbx + 3328]
        mov ecx, dword[rbx + 3332]
        mov eax, ecx
        sar eax, 2
        test ecx, ecx
        cmove eax, edx
        imul eax, r14d
        mov rcx, qword[rbx + 3320]
        movsxd rsi, eax
        movss xmm2, dword[rcx + 4*rsi]
        movss dword[rbp - 88], xmm2
        lea edi, [rsi + 1]
        movsxd rdi, edi
        movss xmm1, dword[rcx + 4*rdi]
        movss dword[rbp - 80], xmm1
        add esi, 2
        movsxd rsi, esi
        movss xmm0, dword[rcx + 4*rsi]
        movss dword[rbp - 72], xmm0
        cmp edx, 4
        jl tgl_LBB190_2
        add eax, 3
        cdqe
        movss xmm3, dword[rcx + 4*rax]
        jmp tgl_LBB190_4
tgl_LBB190_2:
        movss xmm3, dword[tgl_LCPI190_0]
tgl_LBB190_4:
        lea rsi, [rbp - 96]
        movss dword[rsi + 32], xmm3
        movss xmm3, dword[tgl_LCPI190_1]
        mulss xmm2, xmm3
        movss xmm4, dword[tgl_LCPI190_2]
        addss xmm2, xmm4
        cvttss2si rax, xmm2
        mov dword[rsi + 40], eax
        mulss xmm1, dword[tgl_LCPI190_3]
        addss xmm1, dword[tgl_LCPI190_4]
        cvttss2si rax, xmm1
        mov dword[rsi + 48], eax
        mulss xmm0, xmm3
        addss xmm0, xmm4
        cvttss2si rax, xmm0
        mov dword[rsi + 56], eax
        mov rdi, rbx
        call glopColor
tgl_LBB190_5:
        test r15b, 4
        je tgl_LBB190_7
        mov eax, dword[rbx + 3312]
        mov ecx, eax
        sar ecx, 2
        test eax, eax
        push 3
        pop rax
        cmovne eax, ecx
        imul eax, r14d
        mov rcx, qword[rbx + 3304]
        cdqe
        movss xmm0, dword[rcx + 4*rax]
        movss dword[rbx + 3220], xmm0
        lea edx, [rax + 1]
        movsxd rdx, edx
        movss xmm0, dword[rcx + 4*rdx]
        movss dword[rbx + 3224], xmm0
        add eax, 2
        cdqe
        movss xmm0, dword[rcx + 4*rax]
        movlps qword[rbx + 3228], xmm0
tgl_LBB190_7:
        test r15b, 8
        je tgl_LBB190_14
        mov ecx, dword[rbx + 3344]
        mov edx, dword[rbx + 3348]
        mov eax, edx
        sar eax, 2
        test edx, edx
        cmove eax, ecx
        imul eax, r14d
        mov rdx, qword[rbx + 3336]
        movsxd rsi, eax
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbx + 3236], xmm0
        inc esi
        movsxd rsi, esi
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbx + 3240], xmm0
        cmp ecx, 2
        jle tgl_LBB190_9
        lea esi, [rax + 2]
        movsxd rsi, esi
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbx + 3244], xmm0
        cmp ecx, 3
        je tgl_LBB190_11
        add eax, 3
        cdqe
        movss xmm0, dword[rdx + 4*rax]
        jmp tgl_LBB190_13
tgl_LBB190_9:
        and dword[rbx + 3244], 0
tgl_LBB190_11:
        movss xmm0, dword[tgl_LCPI190_0]
tgl_LBB190_13:
        movss dword[rbx + 3248], xmm0
tgl_LBB190_14:
        test r15b, 1
        je tgl_LBB190_21
        mov ecx, dword[rbx + 3296]
        mov edx, dword[rbx + 3300]
        mov eax, edx
        sar eax, 2
        test edx, edx
        cmove eax, ecx
        imul eax, r14d
        mov rdx, qword[rbx + 3288]
        movsxd rsi, eax
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbp - 88], xmm0
        inc esi
        movsxd rsi, esi
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbp - 80], xmm0
        cmp ecx, 2
        jle tgl_LBB190_16
        lea esi, [rax + 2]
        movsxd rsi, esi
        movss xmm0, dword[rdx + 4*rsi]
        movss dword[rbp - 72], xmm0
        cmp ecx, 3
        je tgl_LBB190_18
        add eax, 3
        cdqe
        movss xmm0, dword[rdx + 4*rax]
        jmp tgl_LBB190_20
tgl_LBB190_16:
        and dword[rbp - 72], 0
tgl_LBB190_18:
        movss xmm0, dword[tgl_LCPI190_0]
tgl_LBB190_20:
        lea rsi, [rbp - 96]
        movss dword[rsi + 32], xmm0
        mov rdi, rbx
        call glopVertex
tgl_LBB190_21:
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
glArrayElement:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 16]
        mov dword[rax], 43
        mov dword[rax + 8], edi
        mov rdi, rax
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glopEnableClientState:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        or dword[rdi + 3352], eax
        pop rbp
        ret
glEnableClientState:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov dword[rbp - 16], 44
        cmp edi, 32884
        je tgl_LBB193_7
        cmp edi, 32888
        je tgl_LBB193_5
        cmp edi, 32886
        je tgl_LBB193_6
        cmp edi, 32885
        jne tgl_LBB193_10
        push 4
        jmp tgl_LBB193_8
tgl_LBB193_5:
        push 8
        jmp tgl_LBB193_8
tgl_LBB193_6:
        push 2
        jmp tgl_LBB193_8
tgl_LBB193_7:
        push 1
tgl_LBB193_8:
        pop rax
        mov dword[rbp - 8], eax
tgl_LBB193_10:
        lea rdi, [rbp - 16]
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glopDisableClientState:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        and dword[rdi + 3352], eax
        pop rbp
        ret
glDisableClientState:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov dword[rbp - 16], 45
        cmp edi, 32884
        je tgl_LBB195_7
        cmp edi, 32888
        je tgl_LBB195_5
        cmp edi, 32886
        je tgl_LBB195_6
        cmp edi, 32885
        jne tgl_LBB195_10
        push -5
        jmp tgl_LBB195_8
tgl_LBB195_5:
        push -9
        jmp tgl_LBB195_8
tgl_LBB195_6:
        push -3
        jmp tgl_LBB195_8
tgl_LBB195_7:
        push -2
tgl_LBB195_8:
        pop rax
        mov dword[rbp - 8], eax
tgl_LBB195_10:
        lea rdi, [rbp - 16]
        call gl_add_op
        add rsp, 16
        pop rbp
        ret
glopVertexPointer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3296], eax
        mov eax, dword[rsi + 16]
        mov dword[rdi + 3300], eax
        mov rax, qword[rsi + 24]
        mov qword[rdi + 3288], rax
        pop rbp
        ret
glVertexPointer:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 46
        mov dword[rax + 8], edi
        mov dword[rax + 16], edx
        mov qword[rax + 24], rcx
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glopColorPointer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3328], eax
        mov eax, dword[rsi + 16]
        mov dword[rdi + 3332], eax
        mov rax, qword[rsi + 24]
        mov qword[rdi + 3320], rax
        pop rbp
        ret
glColorPointer:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 47
        mov dword[rax + 8], edi
        mov dword[rax + 16], edx
        mov qword[rax + 24], rcx
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glopNormalPointer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3312], eax
        mov rax, qword[rsi + 16]
        mov qword[rdi + 3304], rax
        pop rbp
        ret
glNormalPointer:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rdi, [rbp - 32]
        mov dword[rdi], 48
        mov dword[rdi + 8], esi
        mov qword[rdi + 16], rdx
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
glopTexCoordPointer:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi + 8]
        mov dword[rdi + 3344], eax
        mov eax, dword[rsi + 16]
        mov dword[rdi + 3348], eax
        mov rax, qword[rsi + 24]
        mov qword[rdi + 3336], rax
        pop rbp
        ret
glTexCoordPointer:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rax, [rbp - 32]
        mov dword[rax], 49
        mov dword[rax + 8], edi
        mov dword[rax + 16], edx
        mov qword[rax + 24], rcx
        mov rdi, rax
        call gl_add_op
        add rsp, 32
        pop rbp
        ret
        align 4
tgl_LCPI204_0:
        dd 0x3a800000
calc_buf:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        movss dword[rbp - 24], xmm0
        mov rbx, rdi
        xorps xmm0, xmm0
        push 2
        pop r14
tgl_LBB204_1:
        cmp r14, 1027
        je tgl_LBB204_3
        movss dword[rbp - 20], xmm0
        movss xmm0, dword[rbp - 20]
        movss xmm1, dword[rbp - 24]
        call tgl_powf
        movss dword[rbx + 4*r14], xmm0
        movss xmm0, dword[rbp - 20]
        addss xmm0, dword[tgl_LCPI204_0]
        inc r14
        jmp tgl_LBB204_1
tgl_LBB204_3:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
tgl_LCPI205_0:
        dq 0x401921fb54442d18
tgl_LCPI205_1:
        dq 0x3fe0000000000000
drawTorus:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, esi
        mov r14d, edi
        cvtsi2sd xmm2, esi
        movsd qword[rbp - 104], xmm2
        cvtsi2sd xmm2, edi
        movsd qword[rbp - 112], xmm2
        cvtss2sd xmm1, xmm1
        movsd qword[rbp - 96], xmm1
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 80], xmm0
        xor r13d, r13d
        test edi, edi
        mov eax, 0
        cmovg eax, edi
        mov dword[rbp - 84], eax
tgl_LBB205_1:
        cmp r13d, dword[rbp - 84]
        je tgl_LBB205_9
        push 8
        pop rdi
        call glBegin
        xor r12d, r12d
tgl_LBB205_3:
        cmp r12d, ebx
        jg tgl_LBB205_8
        mov eax, r12d
        cdq
        idiv ebx
        cvtsi2sd xmm0, edx
        mulsd xmm0, qword[tgl_LCPI205_0]
        divsd xmm0, qword[rbp - 104]
        movsd qword[rbp - 72], xmm0
        push 1
        pop rax
        mov r15d, eax
tgl_LBB205_5:
        test r15d, r15d
        js tgl_LBB205_7
        lea eax, [r15 + r13]
        cdq
        idiv r14d
        cvtsi2sd xmm0, edx
        addsd xmm0, qword[tgl_LCPI205_1]
        movsd qword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 72]
        call tgl_cos
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 64]
        mulsd xmm0, qword[tgl_LCPI205_0]
        divsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 64], xmm0
        call tgl_cos
        mulsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 72]
        call tgl_sin
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 64]
        call tgl_cos
        mulsd xmm0, qword[rbp - 48]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 64]
        call tgl_sin
        cvtsd2ss xmm3, qword[rbp - 56]
        cvtsd2ss xmm1, qword[rbp - 48]
        cvtsd2ss xmm2, xmm0
        movaps xmm0, xmm3
        call glNormal3f
        movsd xmm0, qword[rbp - 64]
        call tgl_cos
        mulsd xmm0, qword[rbp - 80]
        addsd xmm0, qword[rbp - 96]
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 72]
        call tgl_cos
        mulsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 64]
        call tgl_cos
        mulsd xmm0, qword[rbp - 80]
        addsd xmm0, qword[rbp - 96]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 72]
        call tgl_sin
        mulsd xmm0, qword[rbp - 48]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 64]
        call tgl_sin
        mulsd xmm0, qword[rbp - 80]
        cvtsd2ss xmm3, qword[rbp - 56]
        cvtsd2ss xmm1, qword[rbp - 48]
        cvtsd2ss xmm2, xmm0
        movaps xmm0, xmm3
        call glVertex3f
        dec r15d
        jmp tgl_LBB205_5
tgl_LBB205_7:
        inc r12d
        jmp tgl_LBB205_3
tgl_LBB205_8:
        call glEnd
        inc r13d
        jmp tgl_LBB205_1
tgl_LBB205_9:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
tgl_LCPI206_0:
        dq 0x400921fb54442d18
tgl_LCPI206_1:
        dq 0x4076800000000000
        align 16
tgl_LCPI206_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
gluPerspective:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movsd qword[rbp - 24], xmm3
        movsd qword[rbp - 8], xmm2
        movsd qword[rbp - 16], xmm1
        mulsd xmm0, qword[tgl_LCPI206_0]
        divsd xmm0, qword[tgl_LCPI206_1]
        call tgl_tan
        movapd xmm3, xmm0
        movsd xmm4, qword[rbp - 8]
        mulsd xmm3, xmm4
        movapd xmm2, dqword[tgl_LCPI206_2]
        xorpd xmm2, xmm3
        movapd xmm0, xmm2
        movsd xmm1, qword[rbp - 16]
        mulsd xmm0, xmm1
        mulsd xmm1, xmm3
        movsd xmm5, qword[rbp - 24]
        add rsp, 32
        pop rbp
        jmp glFrustum
        align 16
tgl_LCPI207_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gluLookAt:
        push rbp
        mov rbp, rsp
        sub rsp, 256
        movaps dqword[rbp - 64], xmm7
        movaps dqword[rbp - 80], xmm6
        movsd xmm6, qword[rbp + 16]
        movaps dqword[rbp - 32], xmm6
        movsd qword[rbp - 96], xmm0
        subsd xmm0, xmm3
        movsd qword[rbp - 48], xmm0
        movapd dqword[rbp - 192], xmm2
        movapd dqword[rbp - 176], xmm1
        unpcklpd xmm2, xmm1
        unpcklpd xmm5, xmm4
        subpd xmm2, xmm5
        movapd xmm1, xmm0
        mulsd xmm1, xmm0
        movapd dqword[rbp - 16], xmm2
        mulpd xmm2, xmm2
        movapd xmm0, xmm2
        unpckhpd xmm0, xmm2
        addsd xmm0, xmm1
        addsd xmm0, xmm2
        call tgl_sqrt
        xorpd xmm1, xmm1
        movapd xmm2, xmm0
        cmpneqsd xmm2, xmm1
        movq rax, xmm2
        movsd xmm2, qword[rbp - 48]
        and eax, 1
        ucomisd xmm0, xmm1
        movapd xmm1, xmm2
        divsd xmm1, xmm0
        jne tgl_LBB207_3
        jp tgl_LBB207_3
        movapd xmm1, xmm2
tgl_LBB207_3:
        movapd xmm9, dqword[rbp - 32]
        movapd xmm5, xmm9
        mulsd xmm5, xmm1
        movapd xmm6, dqword[rbp - 64]
        movapd xmm2, xmm1
        movapd xmm1, xmm6
        mulsd xmm1, xmm2
        movapd xmm3, xmm2
        movsd qword[rbp - 88], xmm2
        unpcklpd xmm0, xmm0
        movapd xmm7, dqword[rbp - 16]
        movapd xmm2, xmm7
        divpd xmm2, xmm0
        movd xmm0, eax
        pshufd xmm4, xmm0, 0
        pslld xmm4, 31
        psrad xmm4, 31
        andpd xmm2, xmm4
        andnpd xmm4, xmm7
        orpd xmm4, xmm2
        movapd xmm10, dqword[rbp - 80]
        movapd xmm0, xmm10
        mulsd xmm0, xmm4
        pshufd xmm8, xmm4, 238
        movdqa xmm7, xmm4
        mulsd xmm10, xmm8
        movaps dqword[rbp - 160], xmm8
        movapd xmm4, xmm5
        subsd xmm4, xmm0
        movapd dqword[rbp - 144], xmm4
        unpcklpd xmm9, xmm4
        pshufd xmm2, xmm7, 78
        mulpd xmm2, xmm9
        movapd xmm0, xmm3
        mulsd xmm0, xmm4
        movapd xmm5, xmm0
        movapd xmm0, xmm4
        mulsd xmm0, xmm4
        subsd xmm10, xmm1
        movapd dqword[rbp - 80], xmm10
        unpcklpd xmm6, xmm10
        movdqa dqword[rbp - 48], xmm7
        mulpd xmm6, xmm7
        subpd xmm6, xmm2
        movapd dqword[rbp - 64], xmm6
        movapd xmm1, xmm3
        mulsd xmm1, xmm10
        movapd xmm2, xmm10
        mulsd xmm2, xmm10
        mulsd xmm7, xmm6
        subsd xmm7, xmm1
        movapd dqword[rbp - 16], xmm7
        movapd xmm1, xmm8
        mulsd xmm1, xmm6
        subsd xmm5, xmm1
        movapd dqword[rbp - 32], xmm5
        mulpd xmm6, xmm6
        movapd dqword[rbp - 112], xmm6
        addsd xmm0, xmm6
        addsd xmm0, xmm2
        call tgl_sqrt
        movapd dqword[rbp - 128], xmm0
        movapd xmm0, dqword[rbp - 112]
        unpckhpd xmm0, xmm0
        movapd xmm1, dqword[rbp - 16]
        mulsd xmm1, xmm1
        addsd xmm1, xmm0
        movapd xmm0, dqword[rbp - 32]
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call tgl_sqrt
        movapd xmm5, dqword[rbp - 128]
        unpcklpd xmm5, xmm0
        xorpd xmm0, xmm0
        movapd xmm1, xmm5
        cmpneqpd xmm1, xmm0
        movapd xmm7, dqword[rbp - 64]
        movapd xmm2, xmm7
        divpd xmm2, xmm5
        movapd xmm4, dqword[rbp - 144]
        unpcklpd xmm4, dqword[rbp - 16]
        movapd xmm3, xmm1
        andnpd xmm3, xmm4
        divpd xmm4, xmm5
        movapd xmm8, xmm5
        movapd xmm6, xmm4
        movapd xmm5, dqword[rbp - 80]
        unpcklpd xmm5, dqword[rbp - 32]
        movapd xmm4, xmm1
        andnpd xmm4, xmm5
        divpd xmm5, xmm8
        andpd xmm5, xmm1
        orpd xmm5, xmm4
        andpd xmm6, xmm1
        orpd xmm6, xmm3
        andpd xmm2, xmm1
        andnpd xmm1, xmm7
        orpd xmm1, xmm2
        cvtpd2ps xmm1, xmm1
        lea rdi, [rbp - 256]
        movlpd qword[rdi], xmm1
        cvtpd2ps xmm1, xmm6
        movlpd qword[rdi + 16], xmm1
        cvtpd2ps xmm1, xmm5
        movlpd qword[rdi + 32], xmm1
        cvtsd2ss xmm1, qword[rbp - 88]
        cvtsd2ss xmm2, qword[rbp - 160]
        movss dword[rdi + 8], xmm1
        movss dword[rdi + 24], xmm2
        cvtsd2ss xmm1, qword[rbp - 48]
        movss dword[rdi + 40], xmm1
        and dword[rdi + 12], 0
        and dword[rdi + 28], 0
        movupd dqword[rdi + 44], xmm0
        mov dword[rdi + 60], 1065353216
        call glMultMatrixf
        cvtsd2ss xmm0, qword[rbp - 96]
        movaps xmm3, dqword[tgl_LCPI207_0]
        cvtsd2ss xmm1, qword[rbp - 176]
        xorps xmm0, xmm3
        xorps xmm1, xmm3
        cvtsd2ss xmm2, qword[rbp - 192]
        xorps xmm2, xmm3
        add rsp, 256
        pop rbp
        jmp glTranslatef
gluNewQuadric:
        push rbp
        mov rbp, rsp
        push 4
        pop rdi
        call malloc
        mov dword[rax], 100012
        pop rbp
        ret
malloc:
        push rbp
        mov rbp, rsp
        mov rax, qword[arena_size]
        add rax, -16
        cmp rdi, rax
        ja tgl_LBB209_9
        add rdi, 15
        and rdi, -16
        lea rdx, [rdi + 16]
        lea rcx, [available]
tgl_LBB209_2:
        mov rax, qword[rcx]
        test rax, rax
        je tgl_LBB209_9
        mov rsi, qword[rax]
        cmp rsi, rdx
        jae tgl_LBB209_4
        add rax, 8
        mov rcx, rax
        jmp tgl_LBB209_2
tgl_LBB209_4:
        add rdi, 48
        cmp rsi, rdi
        jae tgl_LBB209_5
        mov rsi, qword[rax + 8]
        jmp tgl_LBB209_8
tgl_LBB209_5:
        lea rsi, [rax + rdx]
        mov rdi, qword[rax + 8]
        mov qword[rax + rdx + 8], rdi
        mov rdi, qword[rax]
        sub rdi, rdx
        mov qword[rax + rdx], rdi
        mov qword[rax], rdx
tgl_LBB209_8:
        mov qword[rcx], rsi
        add rax, 16
        pop rbp
        ret
tgl_LBB209_9:
        push 1
        pop rdi
        call exit
gluDeleteQuadric:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp free
free:
        test rdi, rdi
        je tgl_LBB211_11
        push rbp
        mov rbp, rsp
        lea rax, [rdi - 16]
        lea r8, [available]
        xor edx, edx
tgl_LBB211_2:
        mov rsi, r8
        mov rcx, rdx
        mov rdx, qword[r8]
        test rdx, rdx
        je tgl_LBB211_4
        lea r8, [rdx + 8]
        cmp rdx, rax
        jb tgl_LBB211_2
tgl_LBB211_4:
        mov qword[rdi - 8], rdx
        mov qword[rsi], rax
        mov rdx, qword[rdi - 8]
        test rdx, rdx
        je tgl_LBB211_7
        mov rsi, qword[rax]
        lea r8, [rax + rsi]
        cmp r8, rdx
        jne tgl_LBB211_7
        add rsi, qword[rdx]
        mov qword[rdi - 16], rsi
        mov rdx, qword[rdx + 8]
        mov qword[rdi - 8], rdx
tgl_LBB211_7:
        test rcx, rcx
        je tgl_LBB211_10
        mov rdx, qword[rcx]
        lea rsi, [rcx + rdx]
        cmp rsi, rax
        jne tgl_LBB211_10
        add rdx, qword[rdi - 16]
        mov qword[rcx], rdx
        mov rax, qword[rdi - 8]
        mov qword[rcx + 8], rax
tgl_LBB211_10:
        pop rbp
tgl_LBB211_11:
        ret
gluQuadricDrawStyle:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        lea ecx, [rsi - 100010]
        cmp ecx, 3
        setae cl
        or cl, al
        jne tgl_LBB212_2
        mov dword[rdi], esi
tgl_LBB212_2:
        pop rbp
        ret
        align 8
tgl_LCPI213_0:
        dq 0x400921fb54442d18
tgl_LCPI213_1:
        dq 0x401921fb54442d18
tgl_LCPI213_5:
        dq 0x3ff0000000000000
        align 4
tgl_LCPI213_2:
        dd 0x3f800000
tgl_LCPI213_3:
        dd 0x3f000000
tgl_LCPI213_6:
        dd 0xbf800000
        align 16
tgl_LCPI213_4:
        dq 0x8000000000000000
        dq 0x8000000000000000
tgl_LCPI213_7:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gluSphere:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14d, edx
        test rdi, rdi
        sete al
        xorps xmm1, xmm1
        movaps dqword[rbp - 176], xmm0
        ucomiss xmm1, xmm0
        setae cl
        cmp esi, 3
        setl dl
        or dl, al
        cmp r14d, 2
        setl al
        or al, dl
        or al, cl
        je tgl_LBB213_1
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB213_1:
        mov ebx, esi
        mov edi, dword[rdi]
        cmp edi, 100012
        jne tgl_LBB213_21
        cvtsi2ss xmm0, r14d
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[tgl_LCPI213_0]
        divsd xmm1, xmm0
        cvtsi2ss xmm0, ebx
        cvtsd2ss xmm1, xmm1
        movss dword[rbp - 88], xmm1
        cvtss2sd xmm0, xmm0
        movsd xmm1, qword[tgl_LCPI213_1]
        divsd xmm1, xmm0
        cvtsd2ss xmm0, xmm1
        movss dword[rbp - 96], xmm0
        push 6
        pop rdi
        call glBegin
        movss xmm2, dword[tgl_LCPI213_2]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glNormal3f
        movss xmm0, dword[tgl_LCPI213_3]
        xorps xmm1, xmm1
        call glTexCoord2f
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movaps xmm2, dqword[rbp - 176]
        call glVertex3f
        cvtss2sd xmm0, dword[rbp - 88]
        movsd qword[rbp - 152], xmm0
        xor r15d, r15d
tgl_LBB213_3:
        cmp r15d, ebx
        jg tgl_LBB213_7
        xorps xmm0, xmm0
        je tgl_LBB213_6
        cvtsi2ss xmm0, r15d
        mulss xmm0, dword[rbp - 96]
        cvtss2sd xmm0, xmm0
tgl_LBB213_6:
        movsd qword[rbp - 48], xmm0
        call tgl_sin
        xorps xmm0, dqword[tgl_LCPI213_4]
        movaps dqword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 152]
        call tgl_sin
        mulsd xmm0, qword[rbp - 80]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_cos
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 152]
        call tgl_sin
        mulsd xmm0, qword[rbp - 48]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 152]
        call tgl_cos
        cvtsd2ss xmm2, xmm0
        movss dword[rbp - 144], xmm2
        movss xmm0, dword[rbp - 80]
        movss xmm1, dword[rbp - 48]
        call glNormal3f
        movaps xmm3, dqword[rbp - 176]
        movss xmm0, dword[rbp - 80]
        mulss xmm0, xmm3
        movss xmm1, dword[rbp - 48]
        mulss xmm1, xmm3
        movss xmm2, dword[rbp - 144]
        mulss xmm2, xmm3
        call glVertex3f
        inc r15d
        jmp tgl_LBB213_3
tgl_LBB213_21:
        xorps xmm2, xmm2
        xor esi, esi
        movaps xmm0, dqword[rbp - 176]
        mov edx, ebx
        mov ecx, r14d
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp grid
tgl_LBB213_7:
        call glEnd
        cvtsi2sd xmm0, ebx
        movsd xmm1, qword[tgl_LCPI213_5]
        movapd xmm2, xmm1
        divsd xmm2, xmm0
        cvtsd2ss xmm0, xmm2
        movss dword[rbp - 116], xmm0
        cvtsi2sd xmm0, r14d
        divsd xmm1, xmm0
        cvtsd2ss xmm0, xmm1
        movss dword[rbp - 84], xmm0
        xor r12d, r12d
        push 8
        pop r15
        movss xmm0, dword[tgl_LCPI213_2]
        movss dword[rbp - 92], xmm0
tgl_LBB213_8:
        cmp r12d, r14d
        je tgl_LBB213_15
        cvtsi2ss xmm0, r12d
        mulss xmm0, dword[rbp - 88]
        movss dword[rbp - 80], xmm0
        mov edi, r15d
        call glBegin
        movss xmm3, dword[rbp - 80]
        cvtss2sd xmm0, xmm3
        movsd qword[rbp - 144], xmm0
        movss xmm0, dword[tgl_LCPI213_2]
        movaps xmm2, xmm0
        movss xmm1, dword[rbp - 92]
        subss xmm2, xmm1
        movss dword[rbp - 184], xmm2
        addss xmm3, dword[rbp - 88]
        cvtss2sd xmm2, xmm3
        movsd qword[rbp - 56], xmm2
        movss xmm2, dword[rbp - 84]
        subss xmm2, xmm1
        addss xmm2, xmm0
        movss dword[rbp - 180], xmm2
        xor r13d, r13d
        xorps xmm0, xmm0
        movss dword[rbp - 80], xmm0
tgl_LBB213_10:
        cmp r13d, ebx
        jg tgl_LBB213_14
        xorps xmm0, xmm0
        je tgl_LBB213_13
        cvtsi2ss xmm0, r13d
        mulss xmm0, dword[rbp - 96]
        cvtss2sd xmm0, xmm0
tgl_LBB213_13:
        movsd qword[rbp - 48], xmm0
        call tgl_sin
        movaps xmm1, xmm0
        movaps xmm0, dqword[tgl_LCPI213_4]
        xorps xmm1, xmm0
        movaps dqword[rbp - 112], xmm1
        movsd xmm0, qword[rbp - 144]
        call tgl_sin
        mulsd xmm0, qword[rbp - 112]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 112], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_cos
        movsd qword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 144]
        call tgl_sin
        mulsd xmm0, qword[rbp - 64]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 144]
        call tgl_cos
        cvtsd2ss xmm2, xmm0
        movss dword[rbp - 188], xmm2
        movss xmm0, dword[rbp - 112]
        movss xmm1, dword[rbp - 64]
        call glNormal3f
        movss xmm0, dword[rbp - 80]
        movss xmm1, dword[rbp - 184]
        call glTexCoord2f
        movaps xmm3, dqword[rbp - 176]
        movss xmm0, dword[rbp - 112]
        mulss xmm0, xmm3
        movss xmm1, dword[rbp - 64]
        mulss xmm1, xmm3
        movss xmm2, dword[rbp - 188]
        mulss xmm2, xmm3
        call glVertex3f
        movsd xmm0, qword[rbp - 48]
        call tgl_sin
        xorps xmm0, dqword[tgl_LCPI213_4]
        movaps dqword[rbp - 112], xmm0
        movsd xmm0, qword[rbp - 56]
        call tgl_sin
        mulsd xmm0, qword[rbp - 112]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 112], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_cos
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 56]
        call tgl_sin
        mulsd xmm0, qword[rbp - 48]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 56]
        call tgl_cos
        cvtsd2ss xmm2, xmm0
        movss dword[rbp - 64], xmm2
        movss xmm0, dword[rbp - 112]
        movss xmm1, dword[rbp - 48]
        call glNormal3f
        movss xmm0, dword[rbp - 80]
        movss xmm1, dword[rbp - 180]
        call glTexCoord2f
        movss xmm0, dword[rbp - 80]
        addss xmm0, dword[rbp - 116]
        movss dword[rbp - 80], xmm0
        movaps xmm0, dqword[rbp - 176]
        movss xmm3, dword[rbp - 112]
        mulss xmm3, xmm0
        movss xmm1, dword[rbp - 48]
        mulss xmm1, xmm0
        movss xmm2, dword[rbp - 64]
        mulss xmm2, xmm0
        movaps xmm0, xmm3
        call glVertex3f
        inc r13d
        jmp tgl_LBB213_10
tgl_LBB213_14:
        call glEnd
        movss xmm0, dword[rbp - 92]
        subss xmm0, dword[rbp - 84]
        movss dword[rbp - 92], xmm0
        inc r12d
        jmp tgl_LBB213_8
tgl_LBB213_15:
        push 6
        pop rdi
        call glBegin
        movss xmm2, dword[tgl_LCPI213_6]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glNormal3f
        movss xmm0, dword[tgl_LCPI213_3]
        movss xmm1, dword[tgl_LCPI213_2]
        call glTexCoord2f
        movaps xmm2, dqword[tgl_LCPI213_7]
        xorps xmm2, dqword[rbp - 176]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glVertex3f
        movsd xmm0, qword[tgl_LCPI213_0]
        subsd xmm0, qword[rbp - 152]
        cvtsd2ss xmm0, xmm0
        cvtss2sd xmm0, xmm0
        movsd qword[rbp - 48], xmm0
        movss xmm0, dword[tgl_LCPI213_2]
        movss dword[rbp - 80], xmm0
        movss xmm0, dword[tgl_LCPI213_2]
        subss xmm0, dword[rbp - 84]
        movss dword[rbp - 64], xmm0
        xor r14d, r14d
tgl_LBB213_16:
        mov eax, ebx
        add eax, r14d
        js tgl_LBB213_20
        xorps xmm0, xmm0
        sub r14d, 1
        jb tgl_LBB213_19
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[rbp - 96]
        cvtss2sd xmm0, xmm0
tgl_LBB213_19:
        movsd qword[rbp - 56], xmm0
        call tgl_sin
        xorps xmm0, dqword[tgl_LCPI213_4]
        movaps dqword[rbp - 144], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_sin
        mulsd xmm0, qword[rbp - 144]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 144], xmm0
        movsd xmm0, qword[rbp - 56]
        call tgl_cos
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_sin
        mulsd xmm0, qword[rbp - 56]
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_cos
        cvtsd2ss xmm2, xmm0
        movss dword[rbp - 112], xmm2
        movss xmm0, dword[rbp - 144]
        movss xmm1, dword[rbp - 56]
        call glNormal3f
        movss xmm0, dword[rbp - 80]
        movss xmm1, dword[rbp - 64]
        call glTexCoord2f
        movss xmm0, dword[rbp - 80]
        subss xmm0, dword[rbp - 116]
        movss dword[rbp - 80], xmm0
        movaps xmm3, dqword[rbp - 176]
        movss xmm0, dword[rbp - 144]
        mulss xmm0, xmm3
        movss xmm1, dword[rbp - 56]
        mulss xmm1, xmm3
        movss xmm2, dword[rbp - 112]
        mulss xmm2, xmm3
        call glVertex3f
        jmp tgl_LBB213_16
tgl_LBB213_20:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp glEnd
grid:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, ecx
        movss dword[rbp - 72], xmm2
        movss dword[rbp - 68], xmm1
        movss dword[rbp - 64], xmm0
        mov r15d, esi
        xor eax, eax
        mov dword[rbp - 48], edi
        cmp edi, 100010
        setne al
        add eax, eax
        mov dword[rbp - 76], eax
        cvtsi2ss xmm0, edx
        movss dword[rbp - 60], xmm0
        cvtsi2ss xmm0, ecx
        movss dword[rbp - 56], xmm0
        xor r12d, r12d
        test edx, edx
        cmovle edx, r12d
        mov dword[rbp - 52], edx
tgl_LBB214_1:
        cmp r12d, ebx
        jg tgl_LBB214_2
        xor r14d, r14d
        mov r13d, 0
        test r15d, r15d
        jne tgl_LBB214_10
        cmp dword[rbp - 48], 100011
        sete al
        test r12d, r12d
        sete cl
        cmp r12d, ebx
        sete r13b
        or r13b, cl
        test al, r13b
        jne tgl_LBB214_13
tgl_LBB214_10:
        mov edi, dword[rbp - 76]
        call glBegin
        cvtsi2ss xmm0, r12d
        divss xmm0, dword[rbp - 56]
        movss dword[rbp - 44], xmm0
        test r13b, 1
        mov r13d, dword[rbp - 52]
        push 1
        pop rax
        cmovne r13d, eax
tgl_LBB214_11:
        cmp r13d, r14d
        je tgl_LBB214_12
        cvtsi2ss xmm3, r14d
        divss xmm3, dword[rbp - 60]
        mov edi, r15d
        movss xmm0, dword[rbp - 64]
        movss xmm1, dword[rbp - 68]
        movss xmm2, dword[rbp - 72]
        movss xmm4, dword[rbp - 44]
        call gridVertex
        inc r14d
        jmp tgl_LBB214_11
tgl_LBB214_12:
        call glEnd
tgl_LBB214_13:
        inc r12d
        jmp tgl_LBB214_1
tgl_LBB214_2:
        cmp dword[rbp - 48], 100011
        jne tgl_LBB214_15
        xor r14d, r14d
        push 3
        pop r12
tgl_LBB214_4:
        cmp r14d, dword[rbp - 52]
        je tgl_LBB214_15
        mov edi, r12d
        call glBegin
        cvtsi2ss xmm0, r14d
        divss xmm0, dword[rbp - 60]
        movss dword[rbp - 44], xmm0
        xor r13d, r13d
tgl_LBB214_6:
        cmp r13d, ebx
        jg tgl_LBB214_7
        cvtsi2ss xmm4, r13d
        divss xmm4, dword[rbp - 56]
        mov edi, r15d
        movss xmm0, dword[rbp - 64]
        movss xmm1, dword[rbp - 68]
        movss xmm2, dword[rbp - 72]
        movss xmm3, dword[rbp - 44]
        call gridVertex
        inc r13d
        jmp tgl_LBB214_6
tgl_LBB214_7:
        call glEnd
        inc r14d
        jmp tgl_LBB214_4
tgl_LBB214_15:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
tgl_LCPI215_0:
        dq 0x3ff0000000000000
tgl_LCPI215_1:
        dq 0x401921fb54442d18
        align 16
tgl_LCPI215_2:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gluCylinder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov ebx, edx
        movapd xmm3, xmm0
        test rdi, rdi
        sete al
        xorpd xmm0, xmm0
        movapd xmm4, xmm1
        cmpltsd xmm1, xmm0
        movsd qword[rbp - 88], xmm3
        cmpltsd xmm3, xmm0
        orpd xmm3, xmm1
        movd ecx, xmm3
        ucomisd xmm0, xmm2
        setae dl
        or dl, al
        cmp esi, 3
        setl al
        or al, dl
        test ebx, ebx
        setle dl
        or dl, al
        or dl, cl
        test dl, 1
        je tgl_LBB215_1
tgl_LBB215_9:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB215_1:
        mov r14d, esi
        movapd xmm3, xmm2
        mov edi, dword[rdi]
        cmp edi, 100012
        jne tgl_LBB215_8
        cvtsi2sd xmm0, r14d
        movsd xmm2, qword[tgl_LCPI215_0]
        movapd xmm1, xmm2
        divsd xmm1, xmm0
        cvtsd2ss xmm1, xmm1
        movss dword[rbp - 100], xmm1
        cvtsi2sd xmm1, ebx
        divsd xmm2, xmm1
        cvtsd2ss xmm2, xmm2
        movss dword[rbp - 104], xmm2
        movsd xmm2, qword[tgl_LCPI215_1]
        divsd xmm2, xmm0
        movsd qword[rbp - 112], xmm2
        movsd xmm2, qword[rbp - 88]
        movapd xmm0, xmm2
        subsd xmm0, xmm4
        subsd xmm4, xmm2
        divsd xmm4, xmm1
        movsd qword[rbp - 120], xmm4
        divsd xmm0, xmm3
        divsd xmm3, xmm1
        movsd qword[rbp - 128], xmm3
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 80], xmm0
        xor r12d, r12d
        xorps xmm0, xmm0
        movsd qword[rbp - 96], xmm0
        xorps xmm0, xmm0
        movss dword[rbp - 60], xmm0
        push 8
        pop r15
tgl_LBB215_3:
        cmp r12d, r14d
        je tgl_LBB215_9
        movsd xmm0, qword[rbp - 112]
        mulsd xmm0, qword[rbp - 96]
        movsd qword[rbp - 56], xmm0
        call tgl_sin
        cvtsd2ss xmm1, xmm0
        movaps xmm0, dqword[tgl_LCPI215_2]
        xorps xmm1, xmm0
        movaps dqword[rbp - 192], xmm1
        movsd xmm0, qword[rbp - 56]
        call tgl_cos
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 76], xmm0
        movsd xmm0, qword[rbp - 96]
        addsd xmm0, qword[tgl_LCPI215_0]
        movsd qword[rbp - 96], xmm0
        inc r12d
        cvtsi2sd xmm0, r12d
        mulsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 56], xmm0
        call tgl_sin
        cvtsd2ss xmm0, xmm0
        xorps xmm0, dqword[tgl_LCPI215_2]
        movaps dqword[rbp - 176], xmm0
        movsd xmm0, qword[rbp - 56]
        call tgl_cos
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 72], xmm0
        mov edi, r15d
        call glBegin
        cvtss2sd xmm0, dword[rbp - 192]
        movsd qword[rbp - 160], xmm0
        cvtss2sd xmm0, dword[rbp - 76]
        movsd qword[rbp - 152], xmm0
        movss xmm0, dword[rbp - 60]
        addss xmm0, dword[rbp - 100]
        movss dword[rbp - 68], xmm0
        cvtss2sd xmm0, dword[rbp - 176]
        movsd qword[rbp - 144], xmm0
        cvtss2sd xmm0, dword[rbp - 72]
        movsd qword[rbp - 136], xmm0
        xor r13d, r13d
        xorps xmm0, xmm0
        movss dword[rbp - 44], xmm0
        xorpd xmm3, xmm3
        movsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 56], xmm0
tgl_LBB215_5:
        cmp r13d, ebx
        jg tgl_LBB215_7
        movaps xmm0, dqword[rbp - 192]
        movss xmm1, dword[rbp - 76]
        movss dword[rbp - 64], xmm3
        movss xmm2, dword[rbp - 80]
        call normal3f
        movss xmm0, dword[rbp - 60]
        movss xmm1, dword[rbp - 44]
        call glTexCoord2f
        movsd xmm1, qword[rbp - 56]
        movapd xmm0, xmm1
        mulsd xmm0, qword[rbp - 160]
        cvtsd2ss xmm0, xmm0
        mulsd xmm1, qword[rbp - 152]
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rbp - 64]
        call glVertex3f
        movaps xmm0, dqword[rbp - 176]
        movss xmm1, dword[rbp - 72]
        movss xmm2, dword[rbp - 80]
        call normal3f
        movss xmm0, dword[rbp - 68]
        movss xmm1, dword[rbp - 44]
        call glTexCoord2f
        movsd xmm1, qword[rbp - 56]
        movapd xmm0, xmm1
        mulsd xmm0, qword[rbp - 144]
        cvtsd2ss xmm0, xmm0
        mulsd xmm1, qword[rbp - 136]
        cvtsd2ss xmm1, xmm1
        movss xmm2, dword[rbp - 64]
        call glVertex3f
        cvtss2sd xmm0, dword[rbp - 64]
        addsd xmm0, qword[rbp - 128]
        cvtsd2ss xmm3, xmm0
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[rbp - 120]
        movsd qword[rbp - 56], xmm0
        movss xmm0, dword[rbp - 44]
        addss xmm0, dword[rbp - 104]
        movss dword[rbp - 44], xmm0
        inc r13d
        jmp tgl_LBB215_5
tgl_LBB215_7:
        call glEnd
        movss xmm0, dword[rbp - 68]
        movss dword[rbp - 60], xmm0
        jmp tgl_LBB215_3
tgl_LBB215_8:
        cvtsd2ss xmm0, qword[rbp - 88]
        cvtsd2ss xmm1, xmm4
        cvtsd2ss xmm2, xmm3
        push 1
        pop rsi
        mov edx, r14d
        mov ecx, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp grid
        align 4
tgl_LCPI216_0:
        dd 0x3f800000
tgl_LCPI216_2:
        dd 0x3f000000
        align 8
tgl_LCPI216_1:
        dq 0x401921fb54442d18
gluDisk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        test rdi, rdi
        je tgl_LBB216_13
        xorpd xmm2, xmm2
        ucomisd xmm2, xmm0
        ja tgl_LBB216_13
        mov ebx, edx
        mov r14d, esi
        ucomisd xmm0, xmm1
        setae al
        cmp esi, 3
        setl cl
        test edx, edx
        setle dl
        or dl, cl
        or dl, al
        je tgl_LBB216_3
tgl_LBB216_13:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tgl_LBB216_3:
        mov edi, dword[rdi]
        cmp edi, 100012
        jne tgl_LBB216_12
        movsd qword[rbp - 64], xmm0
        movss xmm2, dword[tgl_LCPI216_0]
        xorps xmm0, xmm0
        movsd qword[rbp - 48], xmm1
        xorps xmm1, xmm1
        call glNormal3f
        cvtsi2sd xmm0, r14d
        movsd xmm4, qword[rbp - 48]
        movapd xmm1, xmm4
        cvtsi2ss xmm2, ebx
        movsd xmm3, qword[rbp - 64]
        subsd xmm1, xmm3
        cvtss2sd xmm2, xmm2
        divsd xmm1, xmm2
        movsd xmm2, qword[tgl_LCPI216_1]
        cvtsd2ss xmm1, xmm1
        movss dword[rbp - 76], xmm1
        movapd xmm1, xmm4
        addsd xmm1, xmm4
        cvtsd2ss xmm1, xmm1
        movss dword[rbp - 72], xmm1
        cvtsd2ss xmm1, xmm3
        movss dword[rbp - 52], xmm1
        divsd xmm2, xmm0
        movsd qword[rbp - 96], xmm2
        xor r12d, r12d
        push 8
        pop r15
tgl_LBB216_5:
        cmp r12d, ebx
        je tgl_LBB216_13
        movss xmm0, dword[rbp - 52]
        addss xmm0, dword[rbp - 76]
        movss dword[rbp - 68], xmm0
        mov edi, r15d
        call glBegin
        xor r13d, r13d
tgl_LBB216_7:
        cmp r13d, r14d
        jg tgl_LBB216_11
        xorps xmm0, xmm0
        je tgl_LBB216_10
        cvtsi2sd xmm0, r13d
        mulsd xmm0, qword[rbp - 96]
tgl_LBB216_10:
        movsd qword[rbp - 48], xmm0
        call tgl_sin
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 48]
        call tgl_cos
        cvtsd2ss xmm3, xmm0
        movss dword[rbp - 48], xmm3
        movss xmm2, dword[rbp - 68]
        movaps xmm0, xmm2
        mulss xmm0, dword[rbp - 64]
        movss dword[rbp - 84], xmm0
        movss xmm4, dword[rbp - 72]
        divss xmm0, xmm4
        movss xmm5, dword[tgl_LCPI216_2]
        addss xmm0, xmm5
        movaps xmm1, xmm2
        mulss xmm1, xmm3
        movss dword[rbp - 80], xmm1
        divss xmm1, xmm4
        addss xmm1, xmm5
        call glTexCoord2f
        movss xmm0, dword[rbp - 84]
        movss xmm1, dword[rbp - 80]
        call glVertex2f
        movss xmm1, dword[rbp - 52]
        movss xmm0, dword[rbp - 64]
        mulss xmm0, xmm1
        movss dword[rbp - 64], xmm0
        movss xmm3, dword[rbp - 72]
        divss xmm0, xmm3
        movss xmm4, dword[tgl_LCPI216_2]
        addss xmm0, xmm4
        movss xmm2, dword[rbp - 48]
        mulss xmm2, xmm1
        movss dword[rbp - 48], xmm2
        movaps xmm1, xmm2
        divss xmm1, xmm3
        addss xmm1, xmm4
        call glTexCoord2f
        movss xmm0, dword[rbp - 64]
        movss xmm1, dword[rbp - 48]
        call glVertex2f
        inc r13d
        jmp tgl_LBB216_7
tgl_LBB216_11:
        call glEnd
        inc r12d
        movss xmm0, dword[rbp - 68]
        movss dword[rbp - 52], xmm0
        jmp tgl_LBB216_5
tgl_LBB216_12:
        cvtsd2ss xmm0, xmm0
        cvtsd2ss xmm1, xmm1
        push 2
        pop rsi
        xorpd xmm2, xmm2
        mov edx, r14d
        mov ecx, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp grid
calloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        test rsi, rsi
        je tgl_LBB217_3
        mov rax, qword[arena_size]
        xor edx, edx
        div rbx
        cmp rdi, rax
        ja tgl_LBB217_2
tgl_LBB217_3:
        imul rbx, rdi
        mov rdi, rbx
        call malloc
        mov rdi, rax
        xor esi, esi
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp memset
tgl_LBB217_2:
        push 1
        pop rdi
        call exit
tgl_open:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov qword[arena_size], r8
        mov qword[available], rcx
        mov qword[rcx], r8
        mov rax, qword[available]
        and qword[rax + 8], 0
        push 3
        pop rax
        mov edi, esi
        mov esi, edx
        mov edx, eax
        call ZB_open
        test rax, rax
        je tgl_LBB218_1
        mov qword[rax + 24], rbx
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp glInit
tgl_LBB218_1:
        push 1
        pop rdi
        call exit
glDrawArrays:
        test esi, esi
        sets al
        test edx, edx
        setle cl
        or cl, al
        mov eax, esi
        xor eax, 2147483647
        cmp edx, eax
        seta al
        or al, cl
        je tgl_LBB219_1
        ret
tgl_LBB219_1:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14d, esi
        call glBegin
tgl_LBB219_2:
        sub ebx, 1
        jb tgl_LBB219_5
        mov edi, r14d
        call glArrayElement
        inc r14d
        jmp tgl_LBB219_2
tgl_LBB219_5:
        pop rbx
        pop r14
        pop rbp
        jmp glEnd
        align 16
tgl_LCPI220_0:
        dd 0x47780000
        dd 0x477c0000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI220_1:
        dd 0x44800000
        dd 0x44000000
        db 4 dup 0
        db 4 dup 0
tgl_LCPI220_2:
        dd 0x4f000000
        dd 0x4f000000
        dd 0x4f000000
        dd 0x4f000000
        align 4
tgl_LCPI220_3:
        dd 0x47780000
tgl_LCPI220_4:
        dd 0x44800000
updateTmp:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        cmp dword[rdi + 2832], 7425
        movss xmm1, dword[rdx + 48]
        jne tgl_LBB220_2
        movss xmm2, dword[rcx + 48]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rbx + 48], xmm2
        movss xmm1, dword[rdx + 52]
        movss xmm2, dword[rcx + 52]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rbx + 52], xmm2
        movss xmm2, dword[rdx + 56]
        movss xmm1, dword[rcx + 56]
        subss xmm1, xmm2
        mulss xmm1, xmm0
        addss xmm1, xmm2
        jmp tgl_LBB220_3
tgl_LBB220_2:
        movss dword[rbx + 48], xmm1
        movss xmm1, dword[rdx + 52]
        movss dword[rbx + 52], xmm1
        movss xmm1, dword[rdx + 56]
tgl_LBB220_3:
        movss dword[rbx + 56], xmm1
        cmp dword[r14 + 2520], 0
        je tgl_LBB220_5
        movss xmm1, dword[rdx + 32]
        movss xmm2, dword[rcx + 32]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rbx + 32], xmm2
        movss xmm1, dword[rdx + 36]
        movss xmm2, dword[rcx + 36]
        subss xmm2, xmm1
        mulss xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rbx + 36], xmm2
tgl_LBB220_5:
        movss xmm0, dword[rbx + 80]
        movd xmm1, dword[rbx + 84]
        movd xmm2, dword[rbx + 88]
        movss xmm3, dword[rbx + 92]
        call gl_clipcode
        mov dword[rbx + 96], eax
        test eax, eax
        jne tgl_LBB220_7
        mov rdi, r14
        mov rsi, rbx
        call gl_transform_to_viewport
        movsd xmm0, qword[rbx + 48]
        mulps xmm0, dqword[tgl_LCPI220_0]
        addps xmm0, dqword[tgl_LCPI220_1]
        cvttps2dq xmm1, xmm0
        movdqa xmm2, xmm1
        psrad xmm2, 31
        subps xmm0, dqword[tgl_LCPI220_2]
        cvttps2dq xmm0, xmm0
        pand xmm0, xmm2
        por xmm0, xmm1
        movq qword[rbx + 120], xmm0
        movss xmm0, dword[rbx + 56]
        mulss xmm0, dword[tgl_LCPI220_3]
        addss xmm0, dword[tgl_LCPI220_4]
        cvttss2si rax, xmm0
        mov dword[rbx + 128], eax
tgl_LBB220_7:
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
tgl_LCPI221_0:
        dq 0x3ff0000a7c5ac472
        align 16
tgl_LCPI221_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
gl_clipcode:
        push rbp
        mov rbp, rsp
        cvtss2sd xmm3, xmm3
        mulsd xmm3, qword[tgl_LCPI221_0]
        cvtsd2ss xmm3, xmm3
        movaps xmm4, dqword[tgl_LCPI221_1]
        xorps xmm4, xmm3
        xor eax, eax
        ucomiss xmm4, xmm0
        seta al
        xor ecx, ecx
        ucomiss xmm0, xmm3
        seta cl
        xor edx, edx
        ucomiss xmm4, xmm1
        seta dl
        lea eax, [rax + 2*rcx]
        xor ecx, ecx
        ucomiss xmm1, xmm3
        lea eax, [rax + 4*rdx]
        seta cl
        xor edx, edx
        ucomiss xmm4, xmm2
        seta dl
        lea eax, [rax + 8*rcx]
        shl edx, 4
        or edx, eax
        xor eax, eax
        ucomiss xmm2, xmm3
        seta al
        shl eax, 5
        or eax, edx
        pop rbp
        ret
        align 8
tgl_LCPI222_0:
        dq 0x401921fb54442d18
tgl_LCPI222_2:
        dq 0x400921fb54442d18
        align 16
tgl_LCPI222_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
tgl_LCPI222_3:
        dd 0x3f800000
gridVertex:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 56
        movss dword[rbp - 24], xmm4
        movss dword[rbp - 36], xmm2
        movss dword[rbp - 12], xmm1
        movss dword[rbp - 40], xmm0
        mov ebx, edi
        cvtss2sd xmm0, xmm3
        mulsd xmm0, qword[tgl_LCPI222_0]
        movsd qword[rbp - 32], xmm0
        call tgl_sin
        cvtsd2ss xmm0, xmm0
        xorps xmm0, dqword[tgl_LCPI222_1]
        movaps dqword[rbp - 64], xmm0
        movsd xmm0, qword[rbp - 32]
        call tgl_cos
        movss xmm4, dword[rbp - 24]
        movss xmm2, dword[rbp - 40]
        cvtsd2ss xmm1, xmm0
        movss xmm0, dword[rbp - 12]
        movaps xmm3, xmm0
        subss xmm3, xmm2
        mulss xmm3, xmm4
        addss xmm3, xmm2
        cmp ebx, 1
        movss dword[rbp - 32], xmm1
        je tgl_LBB222_3
        test ebx, ebx
        jne tgl_LBB222_4
        cvtss2sd xmm0, xmm4
        mulsd xmm0, qword[tgl_LCPI222_2]
        movsd qword[rbp - 24], xmm0
        call tgl_sin
        cvtsd2ss xmm0, xmm0
        movss dword[rbp - 12], xmm0
        movsd xmm0, qword[rbp - 24]
        call tgl_cos
        cvtsd2ss xmm2, xmm0
        movss dword[rbp - 24], xmm2
        movaps xmm0, dqword[rbp - 64]
        movss xmm3, dword[rbp - 12]
        mulss xmm0, xmm3
        movss xmm1, dword[rbp - 32]
        mulss xmm1, xmm3
        call glNormal3f
        movaps xmm4, dqword[rbp - 64]
        movss xmm1, dword[rbp - 32]
        movss xmm3, dword[rbp - 12]
        movss xmm2, dword[rbp - 40]
        mulss xmm3, xmm2
        mulss xmm2, dword[rbp - 24]
        jmp tgl_LBB222_5
tgl_LBB222_3:
        subss xmm2, xmm0
        divss xmm2, dword[rbp - 36]
        movaps xmm0, dqword[rbp - 64]
        movss dword[rbp - 12], xmm3
        call normal3f
        movaps xmm4, dqword[rbp - 64]
        movss xmm1, dword[rbp - 32]
        movss xmm3, dword[rbp - 12]
        movss xmm2, dword[rbp - 24]
        mulss xmm2, dword[rbp - 36]
        jmp tgl_LBB222_5
tgl_LBB222_4:
        movss xmm2, dword[tgl_LCPI222_3]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss dword[rbp - 12], xmm3
        call glNormal3f
        movss xmm3, dword[rbp - 12]
        xorps xmm2, xmm2
        movaps xmm4, dqword[rbp - 64]
        movss xmm1, dword[rbp - 32]
tgl_LBB222_5:
        movaps xmm0, xmm3
        mulss xmm0, xmm4
        mulss xmm1, xmm3
        add rsp, 56
        pop rbx
        pop rbp
        jmp glVertex3f
        align 8
tgl_LCPI223_0:
        dq 0x3ee4f8b580000000
normal3f:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movaps dqword[rbp - 32], xmm2
        movaps dqword[rbp - 48], xmm0
        mulss xmm0, xmm0
        movss dword[rbp - 4], xmm1
        mulss xmm1, xmm1
        addss xmm1, xmm0
        movaps xmm0, xmm2
        mulss xmm0, xmm2
        addss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        call tgl_sqrt
        movapd xmm2, dqword[rbp - 32]
        ucomisd xmm0, qword[tgl_LCPI223_0]
        unpcklps xmm2, dqword[rbp - 48]
        jbe tgl_LBB223_1
        cvtps2pd xmm3, xmm2
        cvtss2sd xmm2, dword[rbp - 4]
        divsd xmm2, xmm0
        cvtsd2ss xmm1, xmm2
        unpcklpd xmm0, xmm0
        divpd xmm3, xmm0
        cvtpd2ps xmm2, xmm3
        jmp tgl_LBB223_3
tgl_LBB223_1:
        movss xmm1, dword[rbp - 4]
tgl_LBB223_3:
        movapd xmm0, xmm2
        shufps xmm0, xmm2, 85
        add rsp, 48
        pop rbp
        jmp glNormal3f
        align 16
op_table_size:
        dd 8
        dd 5
        dd 2
        dd 4
        dd 2
        dd 5
        dd 1
        dd 3
        dd 2
        dd 17
        dd 1
        dd 17
        dd 1
        dd 1
        dd 5
        dd 4
        dd 4
        dd 5
        dd 7
        dd 7
        dd 3
        dd 7
        dd 6
        dd 2
        dd 5
        dd 2
        dd 1
        dd 2
        dd 1
        dd 2
        dd 10
        dd 3
        dd 8
        dd 8
        dd 3
        dd 2
        dd 2
        dd 2
        dd 3
        dd 2
        dd 3
        dd 1
        dd 2
        dd 2
        dd 2
        dd 2
        dd 4
        dd 4
        dd 3
        dd 4
        dd 3
        align 16
op_table_func:
tgl_fixup_0:
        dq glopColor - MODULE_ORIGIN
tgl_fixup_1:
        dq glopTexCoord - MODULE_ORIGIN
tgl_fixup_2:
        dq glopEdgeFlag - MODULE_ORIGIN
tgl_fixup_3:
        dq glopNormal - MODULE_ORIGIN
tgl_fixup_4:
        dq glopBegin - MODULE_ORIGIN
tgl_fixup_5:
        dq glopVertex - MODULE_ORIGIN
tgl_fixup_6:
        dq glopEnd - MODULE_ORIGIN
tgl_fixup_7:
        dq glopEnableDisable - MODULE_ORIGIN
tgl_fixup_8:
        dq glopMatrixMode - MODULE_ORIGIN
tgl_fixup_9:
        dq glopLoadMatrix - MODULE_ORIGIN
tgl_fixup_10:
        dq glopLoadIdentity - MODULE_ORIGIN
tgl_fixup_11:
        dq glopMultMatrix - MODULE_ORIGIN
tgl_fixup_12:
        dq glopPushMatrix - MODULE_ORIGIN
tgl_fixup_13:
        dq glopPopMatrix - MODULE_ORIGIN
tgl_fixup_14:
        dq glopRotate - MODULE_ORIGIN
tgl_fixup_15:
        dq glopTranslate - MODULE_ORIGIN
tgl_fixup_16:
        dq glopScale - MODULE_ORIGIN
tgl_fixup_17:
        dq glopViewport - MODULE_ORIGIN
tgl_fixup_18:
        dq glopFrustum - MODULE_ORIGIN
tgl_fixup_19:
        dq glopMaterial - MODULE_ORIGIN
tgl_fixup_20:
        dq glopColorMaterial - MODULE_ORIGIN
tgl_fixup_21:
        dq glopLight - MODULE_ORIGIN
tgl_fixup_22:
        dq glopLightModel - MODULE_ORIGIN
tgl_fixup_23:
        dq glopClear - MODULE_ORIGIN
tgl_fixup_24:
        dq glopClearColor - MODULE_ORIGIN
tgl_fixup_25:
        dq glopClearDepth - MODULE_ORIGIN
tgl_fixup_26:
        dq glopInitNames - MODULE_ORIGIN
tgl_fixup_27:
        dq glopPushName - MODULE_ORIGIN
tgl_fixup_28:
        dq glopPopName - MODULE_ORIGIN
tgl_fixup_29:
        dq glopLoadName - MODULE_ORIGIN
tgl_fixup_30:
        dq glopTexImage2D - MODULE_ORIGIN
tgl_fixup_31:
        dq glopBindTexture - MODULE_ORIGIN
tgl_fixup_32:
        dq glopTexEnv - MODULE_ORIGIN
tgl_fixup_33:
        dq glopTexParameter - MODULE_ORIGIN
tgl_fixup_34:
        dq glopPixelStore - MODULE_ORIGIN
tgl_fixup_35:
        dq glopShadeModel - MODULE_ORIGIN
tgl_fixup_36:
        dq glopCullFace - MODULE_ORIGIN
tgl_fixup_37:
        dq glopFrontFace - MODULE_ORIGIN
tgl_fixup_38:
        dq glopPolygonMode - MODULE_ORIGIN
tgl_fixup_39:
        dq glopCallList - MODULE_ORIGIN
tgl_fixup_40:
        dq glopHint - MODULE_ORIGIN
tgl_fixup_41:
        dq glopEndList - MODULE_ORIGIN
tgl_fixup_42:
        dq glopNextBuffer - MODULE_ORIGIN
tgl_fixup_43:
        dq glopArrayElement - MODULE_ORIGIN
tgl_fixup_44:
        dq glopEnableClientState - MODULE_ORIGIN
tgl_fixup_45:
        dq glopDisableClientState - MODULE_ORIGIN
tgl_fixup_46:
        dq glopVertexPointer - MODULE_ORIGIN
tgl_fixup_47:
        dq glopColorPointer - MODULE_ORIGIN
tgl_fixup_48:
        dq glopNormalPointer - MODULE_ORIGIN
tgl_fixup_49:
        dq glopTexCoordPointer - MODULE_ORIGIN
tgl_fixup_50:
        dq glopPolygonOffset - MODULE_ORIGIN
align 16
align 4096
module_data:
        align 16
clip_proc:
tgl_fixup_51:
        dq clip_xmin - MODULE_ORIGIN
tgl_fixup_52:
        dq clip_xmax - MODULE_ORIGIN
tgl_fixup_53:
        dq clip_ymin - MODULE_ORIGIN
tgl_fixup_54:
        dq clip_ymax - MODULE_ORIGIN
tgl_fixup_55:
        dq clip_zmin - MODULE_ORIGIN
tgl_fixup_56:
        dq clip_zmax - MODULE_ORIGIN
module_file_end:
virtual at module_file_end
        align 8
gl_ctx:
        dq 0
        align 8
arena_size:
        rb 8
        align 8
available:
        rb 8
align 16
module_end = $
end virtual
