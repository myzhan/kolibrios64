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
        xor r13d, r13d
        call clock_ticks
        push 10
        pop r14
        mov r12d, 255
        mov qword[rbp - 64], 0
        mov qword[rbp - 80], rax
        mov rbx, rax
cubeline_LBB0_1:
        call clock_ticks
        mov rsi, rax
        sub rax, rbx
        cvtsi2ss xmm0, rax
        mulss xmm0, dword[cubeline_LCPI0_0]
        addss xmm0, dword[cubeline_LCPI0_1]
        mov rcx, rsi
        sub rcx, qword[rbp - 80]
        cmp rcx, 100
        mov qword[rbp - 120], rsi
        jl cubeline_LBB0_2
        imul eax, dword[rbp - 64], 100
        mov qword[rbp - 64], 0
        xor edx, edx
        div rcx
        mov qword[rbp - 88], rax
        mov qword[rbp - 80], rsi
        jmp cubeline_LBB0_4
cubeline_LBB0_2:
        mov qword[rbp - 88], r13
cubeline_LBB0_4:
        movaps xmm1, dqword[rbp - 112]
        addss xmm1, xmm0
        movss xmm0, dword[cubeline_LCPI0_2]
        cmpnless xmm0, xmm1
        andps xmm1, xmm0
        movaps dqword[rbp - 112], xmm1
        lea r15, [sine]
        lea r13, [cosine]
        push -3
        pop rbx
cubeline_LBB0_5:
        test rbx, rbx
        je cubeline_LBB0_6
        lea eax, [rbx + 4]
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[cubeline_LCPI0_3]
        mulss xmm0, dword[rbp - 112]
        mov rdi, r15
        mov rsi, r13
        call angle_sincos
        inc rbx
        add r13, 4
        add r15, 4
        jmp cubeline_LBB0_5
cubeline_LBB0_6:
        xor r15d, r15d
        mov r13, qword[rbp - 88]
cubeline_LBB0_7:
        mov dword[top], r15d
        mov esi, dword[height]
        cmp r15d, esi
        jge cubeline_LBB0_23
        lea eax, [r15 + 512]
        cmp eax, esi
        cmovl esi, eax
        mov dword[bottom], esi
        mov rdi, qword[pixels]
        movsxd rax, dword[width]
        sub esi, r15d
        movsxd rsi, esi
        imul rsi, rax
        call clear_pixels
        mov rdi, qword[depth]
        movsxd rax, dword[width]
        movsxd rsi, dword[bottom]
        movsxd rcx, dword[top]
        sub rsi, rcx
        imul rsi, rax
        call clear_pixels
        and dword[have_first], 0
        movss xmm0, dword[cubeline_LCPI0_4]
cubeline_LBB0_9:
        movss xmm1, dword[cubeline_LCPI0_5]
        ucomiss xmm1, xmm0
        jb cubeline_LBB0_10
        cvtss2sd xmm2, xmm0
        movsd qword[rbp - 56], xmm2
        movaps xmm2, xmm0
        movss dword[rbp - 44], xmm0
        addss xmm0, xmm1
        and dword[red], 0
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm1
        cvttss2si r15d, xmm0
        mov dword[green], r15d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_4]
        movaps xmm1, xmm2
        movaps xmm2, xmm0
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        and dword[red], 0
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        and dword[red], 0
        mov dword[green], r15d
        and dword[blue], 0
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movaps xmm2, xmm0
        call glVertex3f
        and dword[red], 0
        mov dword[green], r15d
        mov dword[blue], r12d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[rbp - 44]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm0, xmm0
        jmp cubeline_LBB0_9
cubeline_LBB0_10:
        movss xmm0, dword[cubeline_LCPI0_4]
cubeline_LBB0_11:
        ucomiss xmm1, xmm0
        jb cubeline_LBB0_12
        cvtss2sd xmm2, xmm0
        movsd qword[rbp - 56], xmm2
        movaps xmm2, xmm0
        movss dword[rbp - 44], xmm0
        addss xmm0, xmm1
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm1
        cvttss2si r15d, xmm0
        mov dword[red], r15d
        mov dword[green], r12d
        and dword[blue], 0
        movaps xmm0, xmm2
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        and dword[green], 0
        mov dword[red], r15d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movaps xmm2, xmm1
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        mov dword[blue], r12d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r15d
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_4]
        call glVertex3f
        mov dword[red], r15d
        mov dword[green], r12d
        mov dword[blue], r12d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        and dword[green], 0
        mov dword[red], r15d
        and dword[blue], 0
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movaps xmm2, xmm1
        call glVertex3f
        mov dword[red], r15d
        and dword[green], 0
        mov dword[blue], r12d
        movss xmm0, dword[rbp - 44]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[cubeline_LCPI0_5]
        call glVertex3f
        movss xmm1, dword[cubeline_LCPI0_5]
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm0, xmm0
        jmp cubeline_LBB0_11
cubeline_LBB0_12:
        movss xmm2, dword[cubeline_LCPI0_4]
cubeline_LBB0_13:
        ucomiss xmm1, xmm2
        jb cubeline_LBB0_15
        cvtss2sd xmm0, xmm2
        movsd qword[rbp - 56], xmm0
        and dword[red], 0
        movaps xmm0, xmm2
        addss xmm0, xmm1
        mov dword[green], r12d
        mulss xmm0, dword[cubeline_LCPI0_6]
        addss xmm0, xmm1
        cvttss2si r15d, xmm0
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss dword[rbp - 44], xmm2
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movaps xmm1, xmm0
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r12d
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r12d
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        mov dword[red], r12d
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_5]
        movss xmm1, dword[cubeline_LCPI0_4]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        mov dword[green], r12d
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movss xmm1, dword[cubeline_LCPI0_5]
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        and dword[red], 0
        and dword[green], 0
        mov dword[blue], r15d
        movss xmm0, dword[cubeline_LCPI0_4]
        movaps xmm1, xmm0
        movss xmm2, dword[rbp - 44]
        call glVertex3f
        movss xmm1, dword[cubeline_LCPI0_5]
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[cubeline_LCPI0_7]
        cvtsd2ss xmm2, xmm0
        jmp cubeline_LBB0_13
cubeline_LBB0_15:
        mov r15d, dword[top]
        test r15d, r15d
        jne cubeline_LBB0_19
        push 8
        pop rdi
        lea rsi, [cubeline_L_str]
        push 1
        pop rbx
        mov edx, ebx
        call caption_at
        mov edi, 180
        lea rsi, [cubeline_L_str_1]
        xor edx, edx
        call caption_at
        mov edi, 300
        lea rsi, [cubeline_L_str_2]
        mov edx, ebx
        call caption_at
        mov edi, 600
        lea rsi, [cubeline_L_str_3]
        xor edx, edx
        call caption_at
        mov byte[rbp - 65], 0
        mov eax, r13d
        push 3
        pop rcx
cubeline_LBB0_17:
        test ecx, ecx
        js cubeline_LBB0_18
        xor edx, edx
        div r14d
        or dl, 48
        mov esi, ecx
        mov byte[rbp + rsi - 69], dl
        dec ecx
        jmp cubeline_LBB0_17
cubeline_LBB0_18:
        mov edi, 330
        lea rsi, [rbp - 69]
        xor edx, edx
        call caption_at
cubeline_LBB0_19:
        cmp byte[fullscreen], 1
        jne cubeline_LBB0_22
        mov rdi, qword[pixels]
        mov edx, dword[bottom]
        sub edx, r15d
        mov esi, r15d
        call upload_band
        test rax, rax
        js cubeline_LBB0_27
        mov r15d, dword[top]
cubeline_LBB0_22:
        add r15d, 512
        jmp cubeline_LBB0_7
cubeline_LBB0_23:
        cmp byte[fullscreen], 0
        je cubeline_LBB0_24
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
        test eax, eax
        jns cubeline_LBB0_28
cubeline_LBB0_27:
        call toggle_full
        jmp cubeline_LBB0_28
cubeline_LBB0_24:
        mov edi, dword[width]
        call present
cubeline_LBB0_28:
        push 15
        pop rdi
        push 3
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 2
        je cubeline_LBB0_30
        call click_event
cubeline_LBB0_30:
        mov rax, qword[rbp - 64]
        inc eax
        mov qword[rbp - 64], rax
        test r15b, 1
        mov rbx, qword[rbp - 120]
        je cubeline_LBB0_1
        call key_event
        sar eax, 8
        cmp eax, 33
        je cubeline_LBB0_37
        cmp eax, 1
        jne cubeline_LBB0_1
        jmp cubeline_LBB0_33
cubeline_LBB0_37:
        call toggle_full
        jmp cubeline_LBB0_1
cubeline_LBB0_33:
        add rsp, 88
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
        push r15
        push r14
        push rbx
        push rax
        cmp byte[fullscreen], 1
        jne cubeline_LBB1_2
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
        xor edx, edx
cubeline_LBB1_5:
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp native_call
cubeline_LBB1_2:
        call acquire_screen
        test rax, rax
        js cubeline_LBB1_7
        mov rbx, rax
        movzx r14d, bx
        shr rbx, 16
        mov r15d, 512
        cmp ebx, r15d
        cmovl r15d, ebx
        imul r15d, r14d
        lea eax, [r15 + r15]
        movsxd rdx, eax
        shl rdx, 2
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cubeline_LBB1_4
        mov byte[fullscreen], 1
        mov dword[width], r14d
        mov dword[height], ebx
        mov qword[pixels], rax
        movsxd rcx, r15d
        lea rax, [rax + 4*rcx]
        mov qword[depth], rax
cubeline_LBB1_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cubeline_LBB1_4:
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        jmp cubeline_LBB1_5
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
cubeline_LBB2_1:
        movzx r12d, byte[rsi]
        test r12, r12
        je cubeline_LBB2_11
        add rdi, r11
        cmp rdi, qword[rbp - 64]
        jg cubeline_LBB2_11
        imul r12, rax
        add r12, qword[rbp - 56]
        mov qword[rbp - 72], r13
        xor r9d, r9d
cubeline_LBB2_4:
        cmp r9, rax
        je cubeline_LBB2_12
        movzx ebx, byte[r12 + r9]
        xor ecx, ecx
cubeline_LBB2_6:
        cmp r11, rcx
        je cubeline_LBB2_7
        mov r8d, 128
        shr r8d, cl
        mov r15d, r10d
        shl r15d, cl
        test edx, edx
        cmovne r15d, r8d
        test r15d, ebx
        je cubeline_LBB2_10
        mov dword[r13 + 4*rcx], 16777215
cubeline_LBB2_10:
        inc rcx
        jmp cubeline_LBB2_6
cubeline_LBB2_7:
        inc r9
        add r13, r14
        jmp cubeline_LBB2_4
cubeline_LBB2_12:
        inc rsi
        mov r13, qword[rbp - 72]
        add r13, qword[rbp - 48]
        jmp cubeline_LBB2_1
cubeline_LBB2_11:
        add rsp, 32
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        cvttss2si edi, xmm8
        lea edx, [rcx + 20]
        cvtsi2ss xmm5, edx
        add ecx, -20
        cvtsi2ss xmm7, ecx
        subss xmm4, xmm2
        mulss xmm5, xmm1
        mulss xmm7, xmm4
        mulss xmm7, xmm6
        subss xmm5, xmm7
        cvttss2si r9d, xmm5
        mov ebx, dword[red]
        mov r11d, dword[green]
        mov r10d, dword[blue]
        mov ecx, dword[have_first]
        test ecx, ecx
        je cubeline_LBB3_15
        mov r8d, dword[first.1]
        mov edx, dword[top]
        cmp r8d, edx
        jge cubeline_LBB3_3
        cmp edx, r9d
        jg cubeline_LBB3_16
cubeline_LBB3_3:
        mov esi, dword[bottom]
        cmp r8d, esi
        jl cubeline_LBB3_5
        cmp esi, r9d
        jle cubeline_LBB3_16
cubeline_LBB3_5:
        mov r14d, dword[first.0]
        mov r15d, edi
        sub r15d, r14d
        mov r12d, r14d
        sub r12d, edi
        cmovl r12d, r15d
        mov edi, r9d
        sub edi, r8d
        sub r8d, r9d
        cmovge edi, r8d
        neg r8d
        cmp r12d, edi
        cmova edi, r12d
        xorps xmm2, xmm2
        test edi, edi
        je cubeline_LBB3_7
        cvtsi2ss xmm2, edi
        divss xmm3, xmm2
        movaps xmm2, xmm3
cubeline_LBB3_7:
        cvtsi2ss xmm3, r15d
        cvtsi2ss xmm4, r8d
        movss xmm5, dword[first.5]
        mov r8, qword[depth]
        cvtsi2ss xmm6, r14d
        mov r9, qword[pixels]
        cvtsi2ss xmm7, dword[first.1]
        mov r14d, dword[first.2]
        cvtsi2ss xmm8, r14d
        movss dword[rbp - 36], xmm8
        sub ebx, r14d
        cvtsi2ss xmm9, ebx
        mov ebx, dword[first.3]
        cvtsi2ss xmm10, ebx
        sub r11d, ebx
        cvtsi2ss xmm11, r11d
        mov r11d, dword[first.4]
        cvtsi2ss xmm12, r11d
        sub r10d, r11d
        cvtsi2ss xmm13, r10d
        inc edi
        subss xmm0, xmm5
        xor r10d, r10d
        movss xmm14, dword[cubeline_LCPI3_4]
cubeline_LBB3_8:
        cmp edi, r10d
        je cubeline_LBB3_16
        cvtsi2ss xmm8, r10d
        mulss xmm8, xmm2
        movaps xmm15, xmm8
        mulss xmm15, xmm3
        addss xmm15, xmm6
        addss xmm15, xmm1
        cvttss2si r11d, xmm15
        cmp eax, r11d
        jbe cubeline_LBB3_14
        movaps xmm15, xmm8
        mulss xmm15, xmm4
        addss xmm15, xmm7
        addss xmm15, xmm1
        cvttss2si r14d, xmm15
        cmp r14d, 20
        jl cubeline_LBB3_14
        mov ebx, r14d
        sub ebx, edx
        setl r15b
        cmp esi, r14d
        setle r14b
        or r14b, r15b
        jne cubeline_LBB3_14
        imul ebx, eax
        movaps xmm15, xmm0
        mulss xmm15, xmm8
        addss xmm15, xmm5
        mulss xmm15, xmm14
        cvttss2si r14, xmm15
        add ebx, r11d
        movsxd r11, ebx
        cmp dword[r8 + 4*r11], r14d
        jae cubeline_LBB3_14
        mov dword[r8 + 4*r11], r14d
        movaps xmm15, xmm8
        mulss xmm15, xmm9
        addss xmm15, dword[rbp - 36]
        addss xmm15, xmm1
        cvttss2si ebx, xmm15
        movaps xmm15, xmm8
        mulss xmm15, xmm11
        addss xmm15, xmm10
        addss xmm15, xmm1
        cvttss2si r14d, xmm15
        mulss xmm8, xmm13
        addss xmm8, xmm12
        addss xmm8, xmm1
        cvttss2si r15d, xmm8
        shl ebx, 16
        shl r14d, 8
        or r14d, ebx
        or r14d, r15d
        mov dword[r9 + 4*r11], r14d
cubeline_LBB3_14:
        inc r10d
        jmp cubeline_LBB3_8
cubeline_LBB3_15:
        mov dword[first.0], edi
        mov dword[first.1], r9d
        mov dword[first.2], ebx
        mov dword[first.3], r11d
        mov dword[first.4], r10d
        movss dword[first.5], xmm0
cubeline_LBB3_16:
        xor eax, eax
        test ecx, ecx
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
        align 4
fullscreen:
        rb 1
        align 4
height:
        rb 4
        align 4
width:
        rb 4
        align 8
pixels:
        rb 8
        align 8
depth:
        rb 8
        align 4
top:
        rb 4
        align 4
bottom:
        rb 4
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
