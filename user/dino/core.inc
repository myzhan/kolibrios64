; Generated native x86-64 assembly.
runnerInit:
        push rbp
        mov rbp, rsp
        mov rax, 4618441417868443648
        mov qword[runner+24], rax
        call graphicsFillBackground
        call horizonInit
        call distanceMeterInit
        call trexInit
        pop rbp
        jmp runnerUpdate
runnerOnKeyDown:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[runner+34], 0
        jne dino_LBB1_8
        cmp ebx, 328
        je dino_LBB1_3
        cmp ebx, 57
        jne dino_LBB1_8
dino_LBB1_3:
        cmp byte[runner+33], 0
        jne dino_LBB1_5
        mov byte[runner+33], 1
        call runnerUpdate
dino_LBB1_5:
        cmp byte[trex+44], 0
        jne dino_LBB1_8
        cmp byte[trex+45], 0
        jne dino_LBB1_8
        movsd xmm0, qword[runner+24]
        call trexStartJump
dino_LBB1_8:
        cmp ebx, 336
        jne dino_LBB1_14
        cmp byte[runner+33], 0
        je dino_LBB1_14
        cmp byte[runner+34], 0
        jne dino_LBB1_14
        cmp byte[trex+44], 1
        jne dino_LBB1_13
        mov byte[trex+57], 1
        mov rax, 4607182418800017408
        mov qword[trex+48], rax
        jmp dino_LBB1_14
dino_LBB1_13:
        cmp byte[trex+45], 0
        je dino_LBB1_15
dino_LBB1_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
dino_LBB1_15:
        push 1
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp trexSetDuck
        align 8
dino_LCPI2_0:
        dq 0xc024000000000000
trexStartJump:
        cmp byte[trex+44], 0
        jne dino_LBB2_2
        push rbp
        mov rbp, rsp
        sub rsp, 16
        push 3
        pop rsi
        xor edi, edi
        movsd qword[rbp - 8], xmm0
        call trexUpdate
        movsd xmm0, qword[dino_LCPI2_0]
        movsd xmm1, qword[rbp - 8]
        divsd xmm1, xmm0
        addsd xmm1, xmm0
        movsd qword[trex+48], xmm1
        mov byte[trex+44], 1
        and word[trex+56], 0
        add rsp, 16
        pop rbp
dino_LBB2_2:
        ret
trexSetDuck:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[trex+40]
        cmp eax, 4
        setne cl
        test dil, cl
        je dino_LBB3_2
        mov bl, 1
        push 4
        pop rsi
        jmp dino_LBB3_4
dino_LBB3_2:
        cmp eax, 4
        jne dino_LBB3_5
        push 1
        pop rsi
        xor ebx, ebx
dino_LBB3_4:
        xor edi, edi
        call trexUpdate
        mov byte[trex+45], bl
dino_LBB3_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 8
dino_LCPI4_0:
        dq 0xc014000000000000
runnerOnKeyUp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[runner+33], 1
        jne dino_LBB4_7
        cmp ebx, 57
        je dino_LBB4_4
        cmp ebx, 336
        je dino_LBB4_14
        cmp ebx, 328
        jne dino_LBB4_8
dino_LBB4_4:
        cmp byte[trex+56], 1
        jne dino_LBB4_13
        movsd xmm0, qword[dino_LCPI4_0]
        ucomisd xmm0, qword[trex+48]
        jbe dino_LBB4_13
        mov rax, -4606056518893174784
        mov qword[trex+48], rax
        jmp dino_LBB4_13
dino_LBB4_7:
        cmp ebx, 336
        jne dino_LBB4_8
dino_LBB4_14:
        mov byte[trex+57], 0
        xor edi, edi
        add rsp, 8
        pop rbx
        pop rbp
        jmp trexSetDuck
dino_LBB4_8:
        cmp byte[runner+34], 1
        jne dino_LBB4_13
        xor eax, eax
        call getTimeStamp
        cmp ebx, 28
        jne dino_LBB4_10
dino_LBB4_15:
        add rsp, 8
        pop rbx
        pop rbp
        jmp runnerRestart
dino_LBB4_10:
        sub eax, dword[runner+12]
        cmp eax, 750
        jl dino_LBB4_13
        cmp ebx, 328
        je dino_LBB4_15
        cmp ebx, 57
        je dino_LBB4_15
dino_LBB4_13:
        add rsp, 8
        pop rbx
        pop rbp
        ret
runnerClearCanvas:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp graphicsFillBackground
        align 8
dino_LCPI6_0:
        dq 0x4030aaaaaaaaaaab
dino_LCPI6_1:
        dq 0x402a000000000000
dino_LCPI6_2:
        dq 0x3f50624dd2f1a9fc
runnerUpdate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor eax, eax
        call getTimeStamp
        mov ecx, eax
        sub ecx, dword[runner+12]
        push 20
        pop r14
        cmovns r14d, ecx
        mov dword[runner+12], eax
        cmp byte[runner+33], 0
        je dino_LBB6_1
        call graphicsFillBackground
        cmp byte[trex+44], 1
        jne dino_LBB6_4
        mov edi, r14d
        call trexUpdateJump
dino_LBB6_4:
        mov r15d, dword[runner+16]
        add r15d, r14d
        mov dword[runner+16], r15d
        cmp dword[trex+60], 1
        setne cl
        mov al, byte[runner+35]
        or cl, al
        test cl, 1
        jne dino_LBB6_6
        call runnerPlayIntro
        mov al, byte[runner+35]
dino_LBB6_6:
        xor esi, esi
        cmp r15d, 3001
        setge sil
        xor edi, edi
        cmp byte[runner+32], 0
        mov ebx, 0
        cmovne ebx, r14d
        test al, 1
        cmove edi, ebx
        cmovne ebx, r14d
        movsd xmm0, qword[runner+24]
        call horizonUpdate
        cmp r15d, 3001
        jl dino_LBB6_9
        cmp dword[horizon+832], 0
        jle dino_LBB6_9
        lea rdi, [horizon]
        call runnerCheckForCollision
        test al, al
        je dino_LBB6_9
        call runnerGameOver
        movsd xmm0, qword[runner]
        jmp dino_LBB6_12
dino_LBB6_1:
        mov byte[runner+36], 0
        mov ebx, r14d
        jmp dino_LBB6_13
dino_LBB6_9:
        movsd xmm1, qword[runner+24]
        cvtsi2sd xmm0, ebx
        mulsd xmm0, xmm1
        divsd xmm0, qword[dino_LCPI6_0]
        addsd xmm0, qword[runner]
        movsd qword[runner], xmm0
        movsd xmm2, qword[dino_LCPI6_1]
        ucomisd xmm2, xmm1
        jbe dino_LBB6_12
        addsd xmm1, qword[dino_LCPI6_2]
        movsd qword[runner+24], xmm1
dino_LBB6_12:
        cvttsd2si eax, xmm0
        cvttpd2dq xmm1, xmm0
        cvtdq2pd xmm1, xmm1
        xor esi, esi
        ucomisd xmm0, xmm1
        seta sil
        add esi, eax
        mov edi, ebx
        call distanceMeterUpdate
        mov byte[runner+36], 0
        cmp byte[runner+33], 0
        jne dino_LBB6_15
dino_LBB6_13:
        cmp byte[runner+32], 0
        jne dino_LBB6_16
        cmp dword[trex+28], 2
        jg dino_LBB6_16
dino_LBB6_15:
        push -1
        pop rsi
        mov edi, ebx
        call trexUpdate
        mov byte[runner+36], 1
dino_LBB6_16:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp graphicsRender
        align 8
dino_LCPI7_0:
        dq 0x4008000000000000
dino_LCPI7_2:
        dq 0x3fe3333333333333
dino_LCPI7_3:
        dq 0xc014000000000000
        align 8
dino_LCPI7_1:
        dq 0x3fe0000000000000
        dq 0xbfe0000000000000
trexUpdateJump:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov eax, dword[trex+40]
        shl rax, 4
        cvtsi2sd xmm0, edi
        lea rcx, [trexAnimFrames]
        divsd xmm0, qword[rax + rcx + 8]
        mov cl, byte[trex+57]
        mov eax, ecx
        xor al, 1
        movsd xmm1, qword[trex+48]
        test cl, cl
        jne dino_LBB7_1
        movapd xmm2, xmm1
        jmp dino_LBB7_3
dino_LBB7_1:
        movsd xmm2, qword[dino_LCPI7_0]
        mulsd xmm2, xmm1
dino_LBB7_3:
        mulsd xmm2, xmm0
        xorpd xmm3, xmm3
        xor ecx, ecx
        ucomisd xmm3, xmm2
        seta cl
        lea rdx, [dino_LCPI7_1]
        addsd xmm2, qword[rdx + 8*rcx]
        cvttsd2si ecx, xmm2
        add ecx, dword[trex+4]
        mov dword[trex+4], ecx
        mulsd xmm0, qword[dino_LCPI7_2]
        addsd xmm0, xmm1
        movsd qword[trex+48], xmm0
        cmp ecx, dword[trex+64]
        setge dl
        test dl, al
        jne dino_LBB7_5
        mov byte[trex+56], 1
dino_LBB7_5:
        cmp ecx, 30
        setge dl
        test dl, al
        jne dino_LBB7_9
        movsd xmm1, qword[dino_LCPI7_3]
        ucomisd xmm1, xmm0
        jbe dino_LBB7_9
        cmp byte[trex+56], 0
        je dino_LBB7_9
        mov rax, -4606056518893174784
        mov qword[trex+48], rax
dino_LBB7_9:
        cmp ecx, dword[trex+8]
        jle dino_LBB7_11
        call trexReset
        inc dword[trex+60]
dino_LBB7_11:
        push -1
        pop rsi
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp trexUpdate
horizonUpdate:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov r14d, esi
        movsd qword[rbp - 24], xmm0
        mov ebx, edi
        call horizonLineUpdate
        mov edi, ebx
        movsd xmm0, qword[rbp - 24]
        call horizonUpdateClouds
        test r14d, r14d
        je dino_LBB8_1
        mov edi, ebx
        movsd xmm0, qword[rbp - 24]
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp horizonUpdateObstacles
dino_LBB8_1:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
runnerCheckForCollision:
        mov eax, dword[trex]
        lea ecx, [rax + 1]
        mov r9d, dword[trex+4]
        lea edx, [r9 + 1]
        mov esi, dword[rdi + 72]
        mov r8d, dword[rdi + 76]
        movsx r10d, word[rdi + 2]
        imul r10d, dword[rdi + 64]
        movsx r11d, word[rdi + 4]
        add r10d, esi
        dec r10d
        cmp ecx, r10d
        setl r10b
        add eax, 42
        cmp eax, esi
        setg al
        add r11d, r8d
        dec r11d
        cmp edx, r11d
        setl r11b
        and r11b, al
        add r9d, 45
        cmp r9d, r8d
        setg r9b
        and r9b, r11b
        and r9b, r10b
        xor eax, eax
        cmp r9b, 1
        jne dino_LBB9_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        inc esi
        inc r8d
        movzx r10d, byte[trex+45]
        lea r11, [trexDuckingCollisionBox]
        lea r9, [trexRunningCollisionBox]
        test r10, r10
        cmovne r9, r11
        mov r11d, dword[rdi + 24]
        test r11w, r11w
        cmovle r11d, eax
        xor r10, 1
        lea r10, [r10 + 4*r10]
        inc r10
        movzx r11d, r11w
dino_LBB9_2:
        cmp rax, r10
        je dino_LBB9_3
        xor ebx, ebx
dino_LBB9_7:
        cmp r11, rbx
        je dino_LBB9_13
        mov r14, rbx
        movsx r15d, byte[r9 + 4*rax]
        add r15d, ecx
        movsx r12d, byte[rdi + 4*rbx + 26]
        add r12d, esi
        movsx r13d, byte[rdi + 4*rbx + 28]
        add r13d, r12d
        inc rbx
        cmp r15d, r13d
        jge dino_LBB9_7
        movsx r13d, byte[r9 + 4*rax + 2]
        add r15d, r13d
        cmp r15d, r12d
        jle dino_LBB9_7
        movsx r15d, byte[r9 + 4*rax + 1]
        add r15d, edx
        movsx r12d, byte[rdi + 4*r14 + 27]
        add r12d, r8d
        movsx r14d, byte[rdi + 4*r14 + 29]
        add r14d, r12d
        cmp r15d, r14d
        jge dino_LBB9_7
        movsx r14d, byte[r9 + 4*rax + 3]
        add r15d, r14d
        cmp r15d, r12d
        jle dino_LBB9_7
        jmp dino_LBB9_12
dino_LBB9_13:
        inc rax
        jmp dino_LBB9_2
dino_LBB9_12:
        mov al, 1
dino_LBB9_4:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
dino_LBB9_5:
        ret
dino_LBB9_3:
        xor eax, eax
        jmp dino_LBB9_4
distanceMeterUpdate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp byte[distanceMeter+40], 0
        je dino_LBB10_5
        mov eax, dword[distanceMeter+48]
        cmp eax, 3
        jg dino_LBB10_11
        add edi, dword[distanceMeter+44]
        mov dword[distanceMeter+44], edi
        cmp edi, 250
        jge dino_LBB10_18
        xor ebx, ebx
dino_LBB10_4:
        call distanceMeterDrawHighScore
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dino_LBB10_5:
        mov ecx, esi
        lea eax, [rcx + 20]
        push 40
        pop rsi
        cdq
        idiv esi
        mov edi, eax
        mov eax, dword[distanceMeter]
        cmp edi, eax
        setg dl
        mov esi, dword[distanceMeter+52]
        cmp esi, 5
        sete r8b
        and r8b, dl
        cmp r8b, 1
        jne dino_LBB10_7
        mov dword[distanceMeter+52], 6
        imul eax, eax, 10
        add eax, 9
        mov dword[distanceMeter], eax
        push 6
        pop rsi
dino_LBB10_7:
        cmp ecx, 20
        jl dino_LBB10_13
        push 100
        pop rcx
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        sete bl
        jne dino_LBB10_10
        mov byte[distanceMeter+40], 1
        and dword[distanceMeter+44], 0
dino_LBB10_10:
        lea rdx, [distanceMeter+4]
        jmp dino_LBB10_14
dino_LBB10_11:
        mov byte[distanceMeter+40], 0
        and qword[distanceMeter+44], 0
dino_LBB10_12:
        xor ebx, ebx
        jmp dino_LBB10_15
dino_LBB10_13:
        lea rdx, [distanceMeter+4]
        xor ebx, ebx
        xor edi, edi
dino_LBB10_14:
        call intToStr
dino_LBB10_15:
        mov r14d, dword[distanceMeter+52]
        lea r15, [distanceMeter]
dino_LBB10_16:
        test r14d, r14d
        jle dino_LBB10_4
        dec r14
        mov eax, r14d
        movsx esi, byte[rax + r15 + 4]
        add esi, -48
        mov edi, r14d
        xor edx, edx
        call distanceMeterDraw
        jmp dino_LBB10_16
dino_LBB10_18:
        cmp edi, 501
        jb dino_LBB10_12
        and dword[distanceMeter+44], 0
        inc eax
        mov dword[distanceMeter+48], eax
        jmp dino_LBB10_12
        align 8
dino_LCPI11_0:
        dq 0x3fa1111111111111
        align 8
dino_LCPI11_1:
        dq 0x3fe0000000000000
        dq 0xbfe0000000000000
trexUpdate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        add dword[trex+36], edi
        cmp esi, -1
        je dino_LBB11_3
        mov dword[trex+40], esi
        and dword[trex+12], 0
        movsxd rax, esi
        shl rax, 4
        lea rcx, [trexAnimFrames]
        add rcx, rax
        mov qword[trex+16], rcx
        test esi, esi
        jne dino_LBB11_3
        xor eax, eax
        call getTimeStamp
        mov dword[trex+32], eax
        call trexSetBlinkDelay
dino_LBB11_3:
        cmp byte[trex+68], 1
        jne dino_LBB11_7
        mov eax, dword[trex]
        cmp eax, 24
        jg dino_LBB11_6
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[dino_LCPI11_0]
        xorpd xmm1, xmm1
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        lea rdx, [dino_LCPI11_1]
        addsd xmm0, qword[rdx + 8*rcx]
        push 1
        pop rcx
        cvttsd2si edx, xmm0
        cmp edx, 2
        cmovge ecx, edx
        add eax, ecx
        mov dword[trex], eax
        jmp dino_LBB11_7
dino_LBB11_6:
        and dword[runner+16], 0
        xor eax, eax
        mov byte[runner+35], al
        mov byte[trex+68], al
dino_LBB11_7:
        cmp dword[trex+40], 0
        je dino_LBB11_8
        mov rax, qword[trex+16]
        movsxd rcx, dword[trex+12]
        movsx edi, word[rax + 2*rcx + 2]
        call trexDraw
        jmp dino_LBB11_10
dino_LBB11_8:
        xor eax, eax
        call getTimeStamp
        mov edi, eax
        call trexBlink
dino_LBB11_10:
        cvtsi2sd xmm0, dword[trex+36]
        mov rax, qword[trex+16]
        ucomisd xmm0, qword[rax + 8]
        jb dino_LBB11_12
        mov ecx, dword[trex+12]
        movsx eax, word[rax]
        dec eax
        lea edx, [rcx + 1]
        xor esi, esi
        cmp ecx, eax
        cmovne esi, edx
        mov dword[trex+12], esi
        and dword[trex+36], 0
dino_LBB11_12:
        cmp byte[trex+57], 1
        jne dino_LBB11_14
        mov eax, dword[trex+4]
        cmp eax, dword[trex+8]
        jne dino_LBB11_14
        mov byte[trex+57], 0
        push 1
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp trexSetDuck
dino_LBB11_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
runnerGameOver:
        push rbp
        mov rbp, rsp
        mov word[runner+33], 256
        mov byte[distanceMeter+40], 0
        push 100
        pop rdi
        push 2
        pop rsi
        call trexUpdate
        call gameOverPanelDraw
        movsd xmm0, qword[runner]
        cvtsi2sd xmm1, dword[runner+8]
        ucomisd xmm0, xmm1
        jbe dino_LBB12_2
        cvttsd2si eax, xmm0
        cvttpd2dq xmm1, xmm0
        cvtdq2pd xmm1, xmm1
        xor edi, edi
        ucomisd xmm0, xmm1
        seta dil
        add edi, eax
        mov dword[runner+8], edi
        call distanceMeterSetHighScore
dino_LBB12_2:
        xor eax, eax
        call getTimeStamp
        mov dword[runner+12], eax
        pop rbp
        ret
distanceMeterSetHighScore:
        push rbp
        mov rbp, rsp
        lea eax, [rdi + 20]
        push 40
        pop rcx
        cdq
        idiv ecx
        mov word[distanceMeter+20], 2826
        mov byte[distanceMeter+22], 12
        mov esi, dword[distanceMeter+52]
        lea rdx, [distanceMeter+23]
        mov edi, eax
        call intToStr
        mov eax, dword[distanceMeter+52]
        add eax, 3
        mov dword[distanceMeter+36], eax
        pop rbp
        ret
runnerStop:
        push rbp
        mov rbp, rsp
        mov byte[runner+33], 0
        pop rbp
        ret
runnerRestart:
        push rbp
        mov rbp, rsp
        and dword[runner+16], 0
        mov word[runner+33], 1
        and qword[runner], 0
        mov rax, 4618441417868443648
        mov qword[runner+24], rax
        xor eax, eax
        call getTimeStamp
        mov dword[runner+12], eax
        call graphicsFillBackground
        call distanceMeterReset
        and dword[horizon+832], 0
        mov rax, 2576980377600
        mov qword[horizonLine+8], rax
        call trexReset
        pop rbp
        jmp runnerUpdate
runnerPlayIntro:
        push rbp
        mov rbp, rsp
        mov al, byte[runner+34]
        mov cl, byte[runner+32]
        or cl, al
        test cl, 1
        je dino_LBB16_1
        test al, 1
        je dino_LBB16_3
        pop rbp
        jmp runnerRestart
dino_LBB16_1:
        mov al, 1
        mov byte[runner+35], al
        mov byte[trex+68], al
        mov word[runner+32], 257
dino_LBB16_3:
        pop rbp
        ret
runnerStartGame:
        push rbp
        mov rbp, rsp
        and dword[runner+16], 0
        xor eax, eax
        mov byte[runner+35], al
        mov byte[trex+68], al
        pop rbp
        ret
trexInit:
        push rbp
        mov rbp, rsp
        mov rax, 399431958621
        mov qword[trex+4], rax
        mov dword[trex+64], 63
        xor edi, edi
        call trexDraw
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp trexUpdate
trexDraw:
        push rbp
        mov rbp, rsp
        mov al, byte[trex+45]
        mov ecx, dword[trex+40]
        cmp ecx, 2
        sete sil
        and sil, al
        mov edx, dword[trex]
        cmp sil, 1
        jne dino_LBB19_2
        inc edx
        mov dword[trex], edx
dino_LBB19_2:
        add edi, 848
        cmp ecx, 2
        push 59
        pop r8
        push 44
        pop rcx
        cmove r8d, ecx
        test al, al
        cmove r8d, ecx
        mov ecx, dword[trex+4]
        push 2
        pop rsi
        push 47
        pop r9
        pop rbp
        jmp graphicsBlitAtlasImage
trexBlink:
        mov eax, edi
        sub eax, dword[trex+32]
        push 20
        pop rcx
        cmovns ecx, eax
        cmp ecx, dword[trex+24]
        jl dino_LBB20_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov rax, qword[trex+16]
        movsxd rcx, dword[trex+12]
        movsx edi, word[rax + 2*rcx + 2]
        call trexDraw
        cmp dword[trex+12], 1
        jne dino_LBB20_3
        call trexSetBlinkDelay
        mov dword[trex+32], ebx
        inc dword[trex+28]
dino_LBB20_3:
        add rsp, 8
        pop rbx
        pop rbp
dino_LBB20_4:
        ret
trexSetBlinkDelay:
        push rbp
        mov rbp, rsp
        call rand
        mov ecx, 7000
        cdq
        idiv ecx
        inc edx
        mov dword[trex+24], edx
        pop rbp
        ret
getRandomNumber:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        call rand
        sub ebx, r14d
        inc ebx
        cdq
        idiv ebx
        add r14d, edx
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
dino_LCPI23_0:
        dq 0xc014000000000000
trexEndJump:
        cmp byte[trex+56], 1
        jne dino_LBB23_4
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[dino_LCPI23_0]
        ucomisd xmm0, qword[trex+48]
        jbe dino_LBB23_3
        mov rax, -4606056518893174784
        mov qword[trex+48], rax
dino_LBB23_3:
        pop rbp
dino_LBB23_4:
        ret
trexSetSpeedDrop:
        push rbp
        mov rbp, rsp
        mov byte[trex+57], 1
        mov rax, 4607182418800017408
        mov qword[trex+48], rax
        pop rbp
        ret
trexReset:
        push rbp
        mov rbp, rsp
        mov eax, dword[trex+8]
        mov dword[trex+4], eax
        and qword[trex+48], 0
        and word[trex+44], 0
        push 1
        pop rsi
        xor edi, edi
        call trexUpdate
        mov byte[trex+57], 0
        and dword[trex+60], 0
        pop rbp
        ret
cloudInit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi], 600
        mov byte[rdi + 8], 0
        call rand
        mov ecx, 301
        cdq
        idiv ecx
        add edx, 100
        mov dword[rbx + 12], edx
        call rand
        push 42
        pop rcx
        cdq
        idiv ecx
        add edx, 30
        mov dword[rbx + 4], edx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp cloudDraw
cloudDraw:
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi]
        mov ecx, dword[rdi + 4]
        push 86
        pop rdi
        push 2
        pop rsi
        push 46
        pop r8
        push 14
        pop r9
        pop rbp
        jmp graphicsBlitAtlasImage
cloudUpdate:
        cmp byte[rdi + 8], 0
        jne dino_LBB28_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cvttsd2si eax, xmm0
        cvttpd2dq xmm1, xmm0
        cvtdq2pd xmm1, xmm1
        xor ecx, ecx
        ucomisd xmm0, xmm1
        seta cl
        add ecx, eax
        sub dword[rdi], ecx
        call cloudDraw
        cmp dword[rbx], -46
        jg dino_LBB28_3
        mov byte[rbx + 8], 1
dino_LBB28_3:
        add rsp, 8
        pop rbx
        pop rbp
dino_LBB28_4:
        ret
cloudIsVisible:
        push rbp
        mov rbp, rsp
        cmp dword[rdi], -45
        setge al
        pop rbp
        ret
horizonInit:
        push rbp
        mov rbp, rsp
        call horizonAddCloud
        pop rbp
        jmp horizonLineInit
        align 8
dino_LCPI31_0:
        dq 0x3faeb851eb851eb8
horizonLineUpdate:
        push rbp
        mov rbp, rsp
        mulsd xmm0, qword[dino_LCPI31_0]
        cvtsi2sd xmm1, edi
        mulsd xmm1, xmm0
        cvttsd2si esi, xmm1
        xor edi, edi
        cmp dword[horizonLine+8], 0
        setg dil
        call horizonLineUpdateXPos
        pop rbp
        jmp horizonLineDraw
        align 8
dino_LCPI32_0:
        dq 0x3f2a36e2eb1c432d
horizonUpdateClouds:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, dword[horizon+944]
        test r15, r15
        je dino_LBB32_14
        cvtsi2sd xmm1, edi
        mulsd xmm1, qword[dino_LCPI32_0]
        mulsd xmm0, xmm1
        movsd qword[rbp - 32], xmm0
        mov rax, r15
        shl rax, 4
        lea r14, [horizon]
        lea rbx, [rax + r14]
        add rbx, 832
dino_LBB32_2:
        test r15d, r15d
        jle dino_LBB32_3
        mov rdi, rbx
        movsd xmm0, qword[rbp - 32]
        call cloudUpdate
        dec r15d
        add rbx, -16
        jmp dino_LBB32_2
dino_LBB32_3:
        movsxd rax, dword[horizon+944]
        cmp rax, 6
        jge dino_LBB32_7
        shl rax, 4
        mov ecx, 600
        sub ecx, dword[rax + r14 + 832]
        cmp ecx, dword[rax + r14 + 844]
        jle dino_LBB32_7
        call rand
        cmp eax, 1073741823
        jg dino_LBB32_7
        call horizonAddCloud
dino_LBB32_7:
        xor eax, eax
        lea rcx, [horizon+856]
        mov esi, dword[horizon+944]
        xor edx, edx
dino_LBB32_8:
        movsxd rdi, esi
        cmp rax, rdi
        jge dino_LBB32_16
        cmp byte[rcx], 0
        jne dino_LBB32_13
        mov edi, edx
        cmp rax, rdi
        je dino_LBB32_12
        lea rsi, [rcx - 8]
        movsxd rdi, edx
        shl rdi, 4
        movupd xmm0, dqword[rsi]
        movupd dqword[rdi + r14 + 848], xmm0
        mov esi, dword[horizon+944]
dino_LBB32_12:
        inc edx
dino_LBB32_13:
        inc rax
        add rcx, 16
        jmp dino_LBB32_8
dino_LBB32_16:
        mov dword[horizon+944], edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dino_LBB32_14:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp horizonAddCloud
horizonUpdateObstacles:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movsd qword[rbp - 32], xmm0
        mov ebx, edi
        lea r14, [horizon]
        xor r15d, r15d
dino_LBB33_1:
        movsxd rcx, dword[horizon+832]
        cmp r15, rcx
        jge dino_LBB33_2
        mov rdi, r14
        mov esi, ebx
        movsd xmm0, qword[rbp - 32]
        call obstacleUpdate
        inc r15
        add r14, 104
        jmp dino_LBB33_1
dino_LBB33_2:
        xor r9d, r9d
        lea r10, [horizon]
        push 104
        pop rax
        mov rdx, r10
        xor r8d, r8d
dino_LBB33_3:
        movsxd rsi, ecx
        cmp r9, rsi
        jge dino_LBB33_4
        cmp byte[rdx + 68], 0
        jne dino_LBB33_14
        mov esi, r8d
        cmp r9, rsi
        je dino_LBB33_13
        movsxd rcx, r8d
        imul rdi, rcx, 104
        add rdi, r10
        mov rcx, rax
        mov rsi, rdx
        rep movsb
        mov ecx, dword[horizon+832]
dino_LBB33_13:
        inc r8d
dino_LBB33_14:
        inc r9
        add rdx, 104
        jmp dino_LBB33_3
dino_LBB33_4:
        mov dword[horizon+832], r8d
        test r8d, r8d
        jle dino_LBB33_15
        dec r8d
        imul rax, r8, 104
        lea rbx, [horizon]
        cmp byte[rax + rbx + 96], 0
        jne dino_LBB33_9
        add rbx, rax
        mov eax, dword[rbx + 80]
        add eax, dword[rbx + 72]
        jle dino_LBB33_9
        add eax, dword[rbx + 84]
        cmp eax, 599
        jg dino_LBB33_9
        movsd xmm0, qword[rbp - 32]
        call horizonAddNewObstacle
        mov byte[rbx + 96], 1
dino_LBB33_9:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dino_LBB33_15:
        movsd xmm0, qword[rbp - 32]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp horizonAddNewObstacle
        align 8
dino_LCPI34_0:
        dq 0x404e000000000000
dino_LCPI34_1:
        dq 0x408f400000000000
obstacleUpdate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi + 68], 0
        jne dino_LBB34_2
        addsd xmm0, qword[rbx + 56]
        mulsd xmm0, qword[dino_LCPI34_0]
        divsd xmm0, qword[dino_LCPI34_1]
        cvtsi2sd xmm1, esi
        mulsd xmm1, xmm0
        cvttsd2si eax, xmm1
        sub dword[rbx + 72], eax
dino_LBB34_2:
        movsx eax, word[rbx + 46]
        cmp eax, 2
        jl dino_LBB34_5
        add esi, dword[rbx + 92]
        cvtsi2ss xmm0, esi
        mov dword[rbx + 92], esi
        ucomiss xmm0, dword[rbx + 48]
        jb dino_LBB34_5
        mov ecx, dword[rbx + 88]
        dec eax
        lea edx, [rcx + 1]
        xor esi, esi
        cmp ecx, eax
        cmovne esi, edx
        mov dword[rbx + 88], esi
        and dword[rbx + 92], 0
dino_LBB34_5:
        mov rdi, rbx
        call obstacleDraw
        mov eax, dword[rbx + 80]
        add eax, dword[rbx + 72]
        jg dino_LBB34_7
        mov byte[rbx + 68], 1
dino_LBB34_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
obstacleIsVisible:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 80]
        add eax, dword[rdi + 72]
        setg al
        pop rbp
        ret
horizonAddNewObstacle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movsd qword[rbp - 32], xmm0
        push 3
        pop r14
        lea r15, [obstacleTypeConfigs]
dino_LBB36_1:
        cmp dword[horizon+832], 7
        jg dino_LBB36_6
        call rand
        cdq
        idiv r14d
        movsxd rax, edx
        shl rax, 6
        lea rbx, [r15 + rax]
        movsx edi, word[rax + r15]
        call horizonDuplicateObstacleCheck
        test al, al
        jne dino_LBB36_1
        cvtss2sd xmm0, dword[rbx + 20]
        ucomisd xmm0, qword[rbp - 32]
        ja dino_LBB36_1
        lea rax, [horizon]
        movsxd rcx, dword[horizon+832]
        imul rdi, rcx, 104
        add rdi, rax
        movsx edx, word[rbx + 2]
        mov rsi, rbx
        movsd xmm0, qword[rbp - 32]
        call obstacleInit
        inc dword[horizon+832]
        mov eax, dword[horizon+836]
        mov dword[horizon+840], eax
        movsx eax, word[rbx]
        mov dword[horizon+836], eax
        mov eax, dword[horizon+844]
        cmp eax, 1
        jg dino_LBB36_6
        inc eax
        mov dword[horizon+844], eax
dino_LBB36_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
horizonDuplicateObstacleCheck:
        push rbp
        mov rbp, rsp
        mov eax, dword[horizon+844]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea rdx, [horizon]
        xor r8d, r8d
        xor esi, esi
dino_LBB37_1:
        cmp rax, r8
        je dino_LBB37_2
        inc esi
        cmp dword[rdx + 4*r8 + 836], edi
        cmovne esi, ecx
        inc r8
        jmp dino_LBB37_1
dino_LBB37_2:
        cmp esi, 2
        setge al
        pop rbp
        ret
        align 16
dino_LCPI38_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
obstacleInit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov r14d, edx
        movsd qword[rbp - 24], xmm0
        mov rbx, rdi
        movupd xmm0, dqword[rsi]
        movups xmm1, dqword[rsi + 16]
        movups xmm2, dqword[rsi + 32]
        movups xmm3, dqword[rsi + 48]
        movups dqword[rdi + 48], xmm3
        movups dqword[rdi + 32], xmm2
        movups dqword[rdi + 16], xmm1
        movupd dqword[rdi], xmm0
        call rand
        movsd xmm1, qword[rbp - 24]
        push 3
        pop rcx
        cdq
        idiv ecx
        lea eax, [rdx + 1]
        mov dword[rbx + 64], eax
        xor ecx, ecx
        mov byte[rbx + 68], cl
        add r14d, 600
        mov dword[rbx + 72], r14d
        and dword[rbx + 76], 0
        and qword[rbx + 88], 0
        mov byte[rbx + 96], cl
        test edx, edx
        jle dino_LBB38_3
        movsx ecx, word[rbx + 16]
        cvtsi2sd xmm0, ecx
        ucomisd xmm0, xmm1
        jbe dino_LBB38_3
        mov dword[rbx + 64], 1
        push 1
        pop rax
dino_LBB38_3:
        movsx ecx, word[rbx + 2]
        imul ecx, eax
        mov dword[rbx + 80], ecx
        movzx eax, word[rbx + 6]
        cmp ax, -1
        jne dino_LBB38_5
        movsx r14d, word[rbx + 8]
        call rand
        cdq
        idiv r14d
        movsxd rax, edx
        movzx eax, word[rbx + 2*rax + 10]
dino_LBB38_5:
        cwde
        mov dword[rbx + 76], eax
        mov rdi, rbx
        call obstacleDraw
        cmp dword[rbx + 64], 2
        jl dino_LBB38_7
        mov eax, dword[rbx + 80]
        movzx ecx, byte[rbx + 28]
        movzx edx, byte[rbx + 36]
        add ecx, edx
        mov esi, eax
        sub esi, ecx
        mov byte[rbx + 32], sil
        sub al, dl
        mov byte[rbx + 34], al
dino_LBB38_7:
        movsd xmm0, qword[rbx + 56]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        movsd xmm0, qword[rbp - 24]
        jne dino_LBB38_8
        jnp dino_LBB38_11
dino_LBB38_8:
        call rand
        movsd xmm0, qword[rbx + 56]
        cmp eax, 1073741824
        jge dino_LBB38_10
        xorps xmm0, dqword[dino_LCPI38_0]
dino_LBB38_10:
        movsd qword[rbx + 56], xmm0
        movsd xmm0, qword[rbp - 24]
dino_LBB38_11:
        mov rdi, rbx
        call obstacleGetGap
        mov dword[rbx + 84], eax
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
horizonReset:
        push rbp
        mov rbp, rsp
        and dword[horizon+832], 0
        mov rax, 2576980377600
        mov qword[horizonLine+8], rax
        pop rbp
        ret
horizonAddCloud:
        movsxd rax, dword[horizon+944]
        cmp rax, 5
        jg dino_LBB40_2
        push rbp
        mov rbp, rsp
        shl rax, 4
        lea rcx, [horizon]
        lea rdi, [rax + rcx]
        add rdi, 848
        call cloudInit
        inc dword[horizon+944]
        pop rbp
dino_LBB40_2:
        ret
horizonLineInit:
        push rbp
        mov rbp, rsp
        mov rax, 2585570312194
        mov qword[horizonLine], rax
        mov dword[horizonLine+12], 600
        pop rbp
        jmp horizonLineDraw
horizonLineDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edi, dword[horizonLine]
        mov edx, dword[horizonLine+8]
        push 54
        pop rbx
        push 127
        pop r14
        push 12
        pop r15
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 600
        mov r9d, r15d
        call graphicsBlitAtlasImage
        mov edi, dword[horizonLine+4]
        mov edx, dword[horizonLine+12]
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 600
        mov r9d, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp graphicsBlitAtlasImage
horizonLineGetRandomType:
        push rbp
        mov rbp, rsp
        call rand
        xor ecx, ecx
        cmp eax, 1073741824
        mov eax, 600
        cmovl eax, ecx
        pop rbp
        ret
horizonLineUpdateXPos:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        test edi, edi
        sete al
        movsxd rbx, edi
        lea r14, [horizonLine]
        mov ecx, dword[r14 + 4*rbx + 8]
        sub ecx, esi
        mov dword[r14 + 4*rbx + 8], ecx
        add ecx, 600
        mov dword[r14 + 4*rax + 8], ecx
        mov ecx, dword[r14 + 4*rbx + 8]
        cmp ecx, -600
        jg dino_LBB44_2
        lea edx, [rcx + 1200]
        mov dword[r14 + 4*rbx + 8], edx
        add ecx, 600
        mov dword[r14 + 4*rax + 8], ecx
        call horizonLineGetRandomType
        add eax, 2
        mov dword[r14 + 4*rbx], eax
dino_LBB44_2:
        pop rbx
        pop r14
        pop rbp
        ret
horizonLineReset:
        push rbp
        mov rbp, rsp
        mov rax, 2576980377600
        mov qword[horizonLine+8], rax
        pop rbp
        ret
obstacleDraw:
        push rbp
        mov rbp, rsp
        push rbx
        movsx ecx, word[rdi + 2]
        movsx r9d, word[rdi + 4]
        mov eax, dword[rdi + 64]
        mov r10d, dword[rdi + 72]
        mov r8d, eax
        imul r8d, ecx
        dec eax
        imul eax, r8d
        push 2
        pop rsi
        cdq
        idiv esi
        movsx rsi, word[rdi]
        lea rdx, [obstacleSpritePosX]
        movsx r11d, word[rdx + 2*rsi]
        mov ebx, dword[rdi + 88]
        imul ecx, ebx
        xor edx, edx
        test ebx, ebx
        cmovg edx, ecx
        add edx, r11d
        add edx, eax
        lea rax, [obstacleSpritePosY]
        movsx esi, word[rax + 2*rsi]
        mov ecx, dword[rdi + 76]
        mov edi, edx
        mov edx, r10d
        pop rbx
        pop rbp
        jmp graphicsBlitAtlasImage
        align 8
dino_LCPI47_0:
        dq 0x3fe3333333333333
dino_LCPI47_1:
        dq 0xbfe0000000000000
dino_LCPI47_2:
        dq 0x3fe0000000000000
dino_LCPI47_3:
        dq 0x3ff8000000000000
obstacleGetGap:
        push rbp
        mov rbp, rsp
        cvtsi2sd xmm1, dword[rdi + 80]
        movsx eax, word[rdi + 18]
        cvtsi2sd xmm2, eax
        mulsd xmm1, xmm0
        mulsd xmm2, qword[dino_LCPI47_0]
        addsd xmm2, xmm1
        xorpd xmm0, xmm0
        movapd xmm1, xmm2
        cmpltsd xmm1, xmm0
        movsd xmm3, qword[dino_LCPI47_1]
        movapd xmm4, xmm1
        andpd xmm4, xmm3
        movsd xmm5, qword[dino_LCPI47_2]
        andnpd xmm1, xmm5
        orpd xmm1, xmm4
        addsd xmm1, xmm2
        cvttsd2si edi, xmm1
        cvttpd2dq xmm1, xmm1
        cvtdq2pd xmm1, xmm1
        mulsd xmm1, qword[dino_LCPI47_3]
        movapd xmm2, xmm1
        cmpltsd xmm2, xmm0
        andpd xmm3, xmm2
        andnpd xmm2, xmm5
        orpd xmm2, xmm3
        addsd xmm2, xmm1
        cvttsd2si esi, xmm2
        pop rbp
        jmp getRandomNumber
gameOverPanelDraw:
        push rbp
        mov rbp, rsp
        push 15
        pop rsi
        push 41
        pop rcx
        push 11
        pop r9
        mov edi, 655
        mov edx, 205
        mov r8d, 191
        call graphicsBlitAtlasImage
        push 2
        pop rdi
        push 75
        pop rcx
        push 36
        pop r8
        push 32
        pop r9
        mov esi, edi
        mov edx, 282
        pop rbp
        jmp graphicsBlitAtlasImage
distanceMeterInit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[distanceMeter], 99999
        mov dword[distanceMeter+52], 5
        xor ebx, ebx
        push 5
        pop rax
dino_LBB49_1:
        cmp ebx, eax
        jge dino_LBB49_2
        mov edi, ebx
        xor esi, esi
        xor edx, edx
        call distanceMeterDraw
        inc ebx
        mov eax, dword[distanceMeter+52]
        jmp dino_LBB49_1
dino_LBB49_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
distanceMeterDraw:
        push rbp
        mov rbp, rsp
        imul ecx, dword[distanceMeter+52], -20
        mov eax, 534
        add ecx, eax
        test edx, edx
        cmove ecx, eax
        imul eax, esi, 10
        add eax, 655
        imul edx, edi, 11
        add edx, ecx
        push 2
        pop rsi
        push 10
        pop rcx
        push 13
        pop r9
        mov edi, eax
        mov r8d, ecx
        pop rbp
        jmp graphicsBlitAtlasImage
distanceMeterDrawHighScore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, dword[distanceMeter+36]
        lea r15, [distanceMeter]
        push 1
        pop r14
dino_LBB51_1:
        test ebx, ebx
        jle dino_LBB51_2
        dec rbx
        mov eax, ebx
        movsx eax, byte[rax + r15 + 20]
        lea esi, [rax - 48]
        cmp eax, 13
        cmovl esi, eax
        mov edi, ebx
        mov edx, r14d
        call distanceMeterDraw
        jmp dino_LBB51_1
dino_LBB51_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
distanceMeterGetActualDistance:
        push rbp
        mov rbp, rsp
        lea eax, [rdi + 20]
        push 40
        pop rcx
        cdq
        idiv ecx
        pop rbp
        ret
intToStr:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov eax, edi
        movsxd rdx, esi
        mov byte[rcx + rdx], 0
        mov edi, edx
        push 10
        pop rsi
dino_LBB53_1:
        test edi, edi
        jle dino_LBB53_2
        cdq
        idiv esi
        add dl, 48
        mov byte[rcx + rdi - 1], dl
        dec rdi
        jmp dino_LBB53_1
dino_LBB53_2:
        pop rbp
        ret
distanceMeterReset:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        call distanceMeterUpdate
        mov byte[distanceMeter+40], 0
        pop rbp
        ret
frameScheduled:
        push rbp
        mov rbp, rsp
        movzx eax, byte[runner+36]
        pop rbp
        ret
trexDuckingCollisionBox:
        db 1
        db 18
        db 55
        db 25
        align 16
trexRunningCollisionBox:
        db 22
        db 0
        db 17
        db 16
        db 1
        db 18
        db 30
        db 9
        db 10
        db 35
        db 14
        db 8
        db 1
        db 24
        db 29
        db 5
        db 5
        db 30
        db 21
        db 4
        db 9
        db 34
        db 15
        db 4
        align 16
trexAnimFrames:
        dw 2
        dw 44
        dw 0
        db 2 dup 0
        dq 0x4074d55555555555
        dw 2
        dw 88
        dw 132
        db 2 dup 0
        dq 0x4054d55555555555
        dw 1
        dw 220
        dw 0
        db 2 dup 0
        dq 0x4030aaaaaaaaaaab
        dw 1
        db 4 dup 0
        db 2 dup 0
        dq 0x4030aaaaaaaaaaab
        dw 2
        dw 264
        dw 323
        db 2 dup 0
        dq 0x405f400000000000
        align 16
obstacleTypeConfigs:
        dw 0
        dw 17
        dw 35
        dw 105
        dw 0
        db 6 dup 0
        dw 4
        dw 120
        dd 0x00000000
        dw 3
        db 0
        db 7
        db 5
        db 27
        db 4
        db 0
        db 6
        db 34
        db 10
        db 4
        db 7
        db 14
        db 4 dup 0
        db 4 dup 0
        dw 1
        dd 0x00000000
        db 4 dup 0
        dq 0x0000000000000000
        dw 1
        dw 25
        dw 50
        dw 90
        dw 0
        db 6 dup 0
        dw 7
        dw 120
        dd 0x00000000
        dw 3
        db 0
        db 12
        db 7
        db 38
        db 8
        db 0
        db 7
        db 49
        db 13
        db 10
        db 10
        db 38
        db 4 dup 0
        db 4 dup 0
        dw 1
        dd 0x00000000
        db 4 dup 0
        dq 0x0000000000000000
        dw 2
        dw 46
        dw 40
        dw 65535
        dw 3
        dw 100
        dw 75
        dw 50
        dw 999
        dw 150
        dd 0x41080000
        dw 5
        db 15
        db 15
        db 16
        db 5
        db 18
        db 21
        db 24
        db 6
        db 2
        db 14
        db 4
        db 3
        db 6
        db 10
        db 4
        db 7
        db 10
        db 8
        db 6
        db 9
        dw 2
        dd 0x4326aaab
        db 4 dup 0
        dq 0x3fe999999999999a
        align 2
obstacleSpritePosX:
        dw 228
        dw 332
        dw 134
        align 2
obstacleSpritePosY:
        dw 2
        dw 2
        dw 2
virtual at dino_bss
        align 8
runner:
        rb 40
        align 8
trex:
        rb 72
        align 8
horizon:
        rb 952
        align 4
distanceMeter:
        rb 56
        align 4
horizonLine:
        rb 16
end virtual
