; Generated native x86-64 assembly.
        align 4
cubeline_LCPI0_0:
        dd 0x3dcccccd
cubeline_LCPI0_1:
        dd 0x3a83126f
cubeline_LCPI0_2:
        dd 0x43b40000
cubeline_LCPI0_3:
        dd 0x3c8efa35
cubeline_LCPI0_4:
        dd 0xbf000000
cubeline_LCPI0_5:
        dd 0x3f000000
cubeline_LCPI0_6:
        dd 0x437f0000
        align 8
cubeline_LCPI0_7:
        dq 0x3fb999999999999a
cubeline_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov byte[fullscreen], 0
        mov eax, 400
        mov dword[height], eax
        mov dword[width], eax
        lea rax, [frame]
        mov qword[pixels], rax
        lea rax, [window_depth]
        mov qword[depth], rax
        xorps xmm0, xmm0
        movaps dqword[rbp - 112], xmm0
        mov qword[rbp - 80], 0
        call clock_ticks
        push 10
        pop rbx
        mov r15d, 255
        xor r12d, r12d
        mov qword[rbp - 72], rax
        mov r14, rax
cubeline_LBB0_1:
        call clock_ticks
        mov rsi, rax
        sub rax, r14
        cvtsi2ss xmm0, rax
        mulss xmm0, dword[cubeline_LCPI0_0]
        addss xmm0, dword[cubeline_LCPI0_1]
        mov rcx, rsi
        sub rcx, qword[rbp - 72]
        cmp rcx, 100
        mov qword[rbp - 120], rsi
        jl cubeline_LBB0_2
        imul eax, r12d, 100
        mov qword[rbp - 88], 0
        xor edx, edx
        div rcx
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rsi
        jmp cubeline_LBB0_4
cubeline_LBB0_2:
        mov qword[rbp - 88], r12
cubeline_LBB0_4:
        movaps xmm1, dqword[rbp - 112]
        addss xmm1, xmm0
        movss xmm0, dword[cubeline_LCPI0_2]
        cmpnless xmm0, xmm1
        andps xmm1, xmm0
        movaps dqword[rbp - 112], xmm1
        lea r13, [sine]
        lea r12, [cosine]
        push -3
        pop r14
cubeline_LBB0_5:
        test r14, r14
        je cubeline_LBB0_6
        lea eax, [r14 + 4]
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[cubeline_LCPI0_3]
        mulss xmm0, dword[rbp - 112]
        mov rdi, r13
        mov rsi, r12
        call angle_sincos
        inc r14
        add r12, 4
        add r13, 4
        jmp cubeline_LBB0_5
cubeline_LBB0_6:
        mov rdi, qword[pixels]
        mov esi, dword[height]
        imul esi, dword[width]
        call clear_pixels
        mov rdi, qword[depth]
        mov esi, dword[height]
        imul esi, dword[width]
        call clear_pixels
        and dword[have_first], 0
        movss xmm1, dword[cubeline_LCPI0_4]
cubeline_LBB0_7:
        movss xmm3, dword[cubeline_LCPI0_5]
        ucomiss xmm3, xmm1
        jb cubeline_LBB0_8
        cvtss2sd xmm0, xmm1
        movsd qword[rbp - 56], xmm0
        movaps xmm0, xmm1
        addss xmm0, xmm3
        and dword[red], 0
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm3
        cvttss2si r12d, xmm0
        mov dword[green], r12d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_4]
        movss dword[rbp - 44], xmm1
        movaps xmm2, xmm0
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        and dword[red], 0
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        and dword[red], 0
        mov dword[green], r12d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        and dword[red], 0
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm1, xmm0
        jmp cubeline_LBB0_7
cubeline_LBB0_8:
        movss xmm0, dword[cubeline_LCPI0_4]
cubeline_LBB0_9:
        ucomiss xmm3, xmm0
        jb cubeline_LBB0_10
        cvtss2sd xmm1, xmm0
        movsd qword[rbp - 56], xmm1
        movaps xmm1, xmm0
        movss dword[rbp - 44], xmm0
        addss xmm0, xmm3
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm3
        cvttss2si r12d, xmm0
        mov dword[red], r12d
        mov dword[green], r15d
        and dword[blue], 0
        movaps xmm0, xmm1
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        and dword[green], 0
        mov dword[red], r12d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movaps xmm2, xmm1
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        mov dword[blue], r15d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r12d
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        mov dword[blue], r15d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        and dword[green], 0
        mov dword[red], r12d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movaps xmm2, xmm1
        call glVertex3f
        mov dword[red], r12d
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        movss xmm3, dword[cubeline_LCPI0_5]
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm0, xmm0
        jmp cubeline_LBB0_9
cubeline_LBB0_10:
        movss xmm2, dword[cubeline_LCPI0_4]
cubeline_LBB0_11:
        ucomiss xmm3, xmm2
        jb cubeline_LBB0_14
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 56], xmm0
        and dword[red], 0
        movaps xmm0, xmm2
        addss xmm0, xmm3
        mov dword[green], r15d
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm3
        cvttss2si r12d, xmm0
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss dword[rbp - 44], xmm2
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movaps xmm1, xmm0
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r15d
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r15d
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movaps xmm1, xmm0
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        movss xmm3, dword[cubeline_LCPI0_5]
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm2, xmm0
        jmp cubeline_LBB0_11
cubeline_LBB0_14:
        push 8
        pop rdi
        lea rsi, [cubeline_L_str]
        push 1
        pop r14
        mov edx, r14d
        call caption_at
        mov edi, 180
        lea rsi, [cubeline_L_str_1]
        xor edx, edx
        call caption_at
        mov edi, 300
        lea rsi, [cubeline_L_str_2]
        mov edx, r14d
        call caption_at
        mov edi, 600
        lea rsi, [cubeline_L_str_3]
        xor edx, edx
        call caption_at
        mov byte[rbp - 57], 0
        mov rax, qword[rbp - 80]
        push 3
        pop rcx
cubeline_LBB0_15:
        test ecx, ecx
        js cubeline_LBB0_16
        xor edx, edx
        div ebx
        or dl, 48
        mov esi, ecx
        mov byte[rbp + rsi - 61], dl
        dec ecx
        jmp cubeline_LBB0_15
cubeline_LBB0_16:
        mov edi, 330
        lea rsi, [rbp - 61]
        xor edx, edx
        call caption_at
        cmp byte[fullscreen], 0
        je cubeline_LBB0_20
        mov rdi, qword[pixels]
        call upload_full
        test rax, rax
        js cubeline_LBB0_19
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns cubeline_LBB0_21
cubeline_LBB0_19:
        call toggle_full
        jmp cubeline_LBB0_21
cubeline_LBB0_20:
        mov edi, dword[width]
        mov esi, dword[height]
        call present
cubeline_LBB0_21:
        push 15
        pop rdi
        push 3
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12b, 2
        je cubeline_LBB0_23
        call click_event
cubeline_LBB0_23:
        test r12b, 1
        mov r12, qword[rbp - 88]
        je cubeline_LBB0_28
        call key_event
        sar eax, 8
        cmp eax, 33
        je cubeline_LBB0_27
        cmp eax, 1
        je cubeline_LBB0_26
        jmp cubeline_LBB0_28
cubeline_LBB0_27:
        call toggle_full
cubeline_LBB0_28:
        inc r12d
        mov r14, qword[rbp - 120]
        jmp cubeline_LBB0_1
cubeline_LBB0_26:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
caption_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 32
        xor ecx, ecx
        test edx, edx
        push 9
        pop r8
        push 16
        pop rax
        cmove eax, r8d
        setne cl
        movsxd r8, dword[width]
        lea r9, [small_font]
        lea r10, [font]
        cmove r10, r9
        mov qword[rbp - 56], r10
        mov edi, edi
        mov r9, r8
        shl r9, 5
        lea r13, [r9 + 4*rdi]
        add r13, qword[pixels]
        lea r11, [2*rcx + 6]
        lea ecx, [4*r11]
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], r8
        lea r14, [4*r8]
        push 1
        pop r10
cubeline_LBB1_1:
        movzx r12d, byte[rsi]
        test r12, r12
        je cubeline_LBB1_11
        add rdi, r11
        cmp rdi, qword[rbp - 64]
        jg cubeline_LBB1_11
        imul r12, rax
        add r12, qword[rbp - 56]
        mov qword[rbp - 72], r13
        xor r9d, r9d
cubeline_LBB1_4:
        cmp r9, rax
        je cubeline_LBB1_12
        movzx ebx, byte[r12 + r9]
        xor ecx, ecx
cubeline_LBB1_6:
        cmp r11, rcx
        je cubeline_LBB1_7
        mov r8d, 128
        shr r8d, cl
        mov r15d, r10d
        shl r15d, cl
        test edx, edx
        cmovne r15d, r8d
        test r15d, ebx
        je cubeline_LBB1_10
        mov dword[r13 + 4*rcx], 16777215
cubeline_LBB1_10:
        inc rcx
        jmp cubeline_LBB1_6
cubeline_LBB1_7:
        inc r9
        add r13, r14
        jmp cubeline_LBB1_4
cubeline_LBB1_12:
        inc rsi
        mov r13, qword[rbp - 72]
        add r13, qword[rbp - 48]
        jmp cubeline_LBB1_1
cubeline_LBB1_11:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
toggle_full:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[fullscreen], 1
        jne cubeline_LBB2_2
        push 13
        pop rbx
        push 28
        pop rsi
        push 3
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[fullscreen], 0
        mov eax, 400
        mov dword[height], eax
        mov dword[width], eax
        lea rax, [frame]
        mov qword[pixels], rax
        lea rax, [window_depth]
        mov qword[depth], rax
        push 57
        pop rsi
        mov rdi, rbx
cubeline_LBB2_5:
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
cubeline_LBB2_2:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 6291456
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cubeline_LBB2_7
        mov rbx, rax
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cubeline_LBB2_4
        mov byte[fullscreen], 1
        mov dword[width], 1024
        mov dword[height], 768
        mov qword[pixels], rbx
        add rbx, 3145728
        mov qword[depth], rbx
cubeline_LBB2_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cubeline_LBB2_4:
        push 13
        pop rdi
        push 57
        pop rsi
        jmp cubeline_LBB2_5
        align 4
cubeline_LCPI3_0:
        dd 0x40400000
cubeline_LCPI3_1:
        dd 0x3f800000
cubeline_LCPI3_2:
        dd 0x3f9a827a
cubeline_LCPI3_3:
        dd 0x3f000000
cubeline_LCPI3_4:
        dd 0x4b800000
glVertex3f:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 4
        movss xmm3, dword[cosine+8]
        movaps xmm4, xmm0
        mulss xmm4, xmm3
        movss xmm5, dword[sine+8]
        movaps xmm6, xmm1
        mulss xmm6, xmm5
        subss xmm4, xmm6
        mulss xmm0, xmm5
        mulss xmm1, xmm3
        addss xmm1, xmm0
        movss xmm0, dword[cosine+4]
        movaps xmm5, xmm2
        mulss xmm2, xmm0
        mulss xmm0, xmm4
        movss xmm3, dword[sine+4]
        mulss xmm5, xmm3
        addss xmm5, xmm0
        mulss xmm4, xmm3
        subss xmm2, xmm4
        movss xmm0, dword[cosine]
        movaps xmm4, xmm1
        mulss xmm4, xmm0
        movss xmm3, dword[sine]
        mulss xmm0, xmm2
        mulss xmm2, xmm3
        mulss xmm1, xmm3
        addss xmm1, xmm0
        movss xmm6, dword[cubeline_LCPI3_0]
        subss xmm6, xmm1
        movss xmm3, dword[cubeline_LCPI3_1]
        movaps xmm0, xmm3
        divss xmm0, xmm6
        movss xmm6, dword[cubeline_LCPI3_2]
        mov eax, dword[width]
        cvtsi2ss xmm7, eax
        mov ecx, dword[height]
        cvtsi2ss xmm8, ecx
        mulss xmm6, xmm0
        mulss xmm8, xmm5
        movss xmm1, dword[cubeline_LCPI3_3]
        mulss xmm7, xmm1
        mulss xmm8, xmm6
        addss xmm8, xmm7
        cvttss2si esi, xmm8
        lea edx, [rcx + 20]
        cvtsi2ss xmm5, edx
        lea edx, [rcx - 20]
        cvtsi2ss xmm7, edx
        subss xmm4, xmm2
        mulss xmm5, xmm1
        mulss xmm7, xmm4
        mulss xmm7, xmm6
        subss xmm5, xmm7
        cvttss2si r15d, xmm5
        mov r11d, dword[red]
        mov r10d, dword[green]
        mov r9d, dword[blue]
        mov edx, dword[have_first]
        test edx, edx
        je cubeline_LBB3_11
        mov r8d, dword[first.0]
        mov edi, esi
        sub edi, r8d
        mov ebx, dword[first.1]
        mov r14d, r15d
        sub r14d, ebx
        mov r12d, r8d
        sub r12d, esi
        cmovl r12d, edi
        mov esi, ebx
        sub esi, r15d
        cmovl esi, r14d
        cmp r12d, esi
        cmova esi, r12d
        xorps xmm2, xmm2
        test esi, esi
        je cubeline_LBB3_3
        cvtsi2ss xmm2, esi
        divss xmm3, xmm2
        movaps xmm2, xmm3
cubeline_LBB3_3:
        cvtsi2ss xmm3, edi
        cvtsi2ss xmm4, r14d
        movss xmm5, dword[first.5]
        mov rdi, qword[depth]
        cvtsi2ss xmm6, r8d
        mov r8, qword[pixels]
        cvtsi2ss xmm7, ebx
        mov ebx, dword[first.2]
        cvtsi2ss xmm8, ebx
        movss dword[rbp - 36], xmm8
        sub r11d, ebx
        cvtsi2ss xmm9, r11d
        mov r11d, dword[first.3]
        cvtsi2ss xmm10, r11d
        sub r10d, r11d
        cvtsi2ss xmm11, r10d
        mov r10d, dword[first.4]
        cvtsi2ss xmm12, r10d
        sub r9d, r10d
        cvtsi2ss xmm13, r9d
        inc esi
        subss xmm0, xmm5
        xor r9d, r9d
        movss xmm14, dword[cubeline_LCPI3_4]
cubeline_LBB3_4:
        cmp esi, r9d
        je cubeline_LBB3_12
        cvtsi2ss xmm8, r9d
        mulss xmm8, xmm2
        movaps xmm15, xmm8
        mulss xmm15, xmm3
        addss xmm15, xmm6
        addss xmm15, xmm1
        cvttss2si r11d, xmm15
        cmp eax, r11d
        jbe cubeline_LBB3_10
        movaps xmm15, xmm8
        mulss xmm15, xmm4
        addss xmm15, xmm7
        addss xmm15, xmm1
        cvttss2si r10d, xmm15
        cmp r10d, 20
        jl cubeline_LBB3_10
        cmp ecx, r10d
        jle cubeline_LBB3_10
        imul r10d, eax
        add r10d, r11d
        movaps xmm15, xmm0
        mulss xmm15, xmm8
        addss xmm15, xmm5
        mulss xmm15, xmm14
        cvttss2si r11, xmm15
        cmp dword[rdi + 4*r10], r11d
        jae cubeline_LBB3_10
        mov dword[rdi + 4*r10], r11d
        movaps xmm15, xmm8
        mulss xmm15, xmm9
        addss xmm15, dword[rbp - 36]
        addss xmm15, xmm1
        cvttss2si r11d, xmm15
        movaps xmm15, xmm8
        mulss xmm15, xmm11
        addss xmm15, xmm10
        addss xmm15, xmm1
        cvttss2si ebx, xmm15
        mulss xmm8, xmm13
        addss xmm8, xmm12
        addss xmm8, xmm1
        cvttss2si r14d, xmm8
        shl r11d, 16
        shl ebx, 8
        or ebx, r11d
        or ebx, r14d
        mov dword[r8 + 4*r10], ebx
cubeline_LBB3_10:
        inc r9d
        jmp cubeline_LBB3_4
cubeline_LBB3_11:
        mov dword[first.0], esi
        mov dword[first.1], r15d
        mov dword[first.2], r11d
        mov dword[first.3], r10d
        mov dword[first.4], r9d
        movss dword[first.5], xmm0
cubeline_LBB3_12:
        xor eax, eax
        test edx, edx
        sete al
        mov dword[have_first], eax
        add rsp, 4
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cubeline_L_str:
        db 84,105,110,121,71,76,32,105,110,32,75,111,108,105,98,114,105,79,83,0
cubeline_L_str_1:
        db 70,32,102,117,108,108,32,115,99,114,101,101,110,0
cubeline_L_str_2:
        db 70,80,83,58,0
cubeline_L_str_3:
        db 69,83,67,32,45,32,101,120,105,116,0
virtual at cubeline_bss
        align 4
sine:
        rb 12
        align 4
cosine:
        rb 12
        align 8
pixels:
        rb 8
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 8
depth:
        rb 8
        align 4
fullscreen:
        rb 1
        align 4
have_first:
        rb 4
        align 4
red:
        rb 4
        align 4
green:
        rb 4
        align 4
blue:
        rb 4
        align 4
first.0:
        rb 4
        align 4
first.1:
        rb 4
        align 4
first.2:
        rb 4
        align 4
first.3:
        rb 4
        align 4
first.4:
        rb 4
        align 4
first.5:
        rb 4
end virtual
