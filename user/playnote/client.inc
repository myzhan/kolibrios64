; Generated native x86-64 assembly.
play_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2120
        push 1
        pop rbx
        test rdi, rdi
        je playnote_LBB0_28
        mov r14, rdi
        cmp byte[rdi], 0
        je playnote_LBB0_28
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop rbx
        test rax, rax
        js playnote_LBB0_28
        test byte[rbp - 104], 16
        jne playnote_LBB0_28
        mov r15d, dword[rbp - 112]
        test r15, r15
        je playnote_LBB0_28
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js playnote_LBB0_28
        mov r14, rax
        push 5
        pop rdi
        lea rdx, [rbp - 2160]
        mov ecx, 2048
        mov rsi, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        js playnote_LBB0_27
        mov r12, rax
        cmp rax, 16
        jb playnote_LBB0_19
        cmp dword[rbp - 2160], 1262702667
        jne playnote_LBB0_19
        cmp dword[rbp - 2152], 1
        jne playnote_LBB0_27
        mov r12d, dword[rbp - 2156]
        test r12d, r12d
        je playnote_LBB0_27
        mov eax, r12d
        and eax, 1
        jne playnote_LBB0_27
        lea rdx, [r12 + r15]
        cmp rdx, 67108864
        ja playnote_LBB0_27
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js playnote_LBB0_27
        mov r13, rax
        mov qword[rbp - 48], r12
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js playnote_LBB0_27
playnote_LBB0_15:
        mov ecx, r15d
        sub ecx, r12d
        jbe playnote_LBB0_17
        mov edx, r12d
        add rdx, r13
        push 5
        pop rdi
        mov rsi, r14
        xor r8d, r8d
        call native_call
        add r12d, eax
        test rax, rax
        jg playnote_LBB0_15
        jmp playnote_LBB0_27
playnote_LBB0_19:
        test r15b, 1
        jne playnote_LBB0_27
        mov qword[rbp - 48], r14
        xor r13d, r13d
        push 3
        pop rbx
playnote_LBB0_21:
        test r12, r12
        jle playnote_LBB0_25
        test r12b, 1
        jne playnote_LBB0_26
        lea r14, [rbp - 2160]
        mov rdi, r14
        mov rsi, r12
        call submit_pcm
        test eax, eax
        je playnote_LBB0_26
        add r13d, r12d
        mov ecx, 2048
        push 5
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rdx, r14
        xor r8d, r8d
        call native_call
        mov r12, rax
        jmp playnote_LBB0_21
playnote_LBB0_25:
        xor eax, eax
        cmp r13d, r15d
        setne al
        add eax, eax
        test r12, r12
        push 2
        pop rbx
        cmove ebx, eax
playnote_LBB0_26:
        mov r14, qword[rbp - 48]
playnote_LBB0_27:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
playnote_LBB0_28:
        mov eax, ebx
        add rsp, 2120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
playnote_LBB0_17:
        mov eax, r15d
        movd xmm0, dword[r13 + 12]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        pshuflw xmm0, xmm0, 27
        packuswb xmm0, xmm0
        movd dword[r13 + 12], xmm0
        add r15, r13
        add r13, 11
        lea ecx, [rax - 11]
        mov rdi, r15
        mov r12, qword[rbp - 48]
        mov esi, r12d
        mov rdx, r13
        call decode_kp
        test eax, eax
        je playnote_LBB0_27
        mov rdi, r15
        mov rsi, r12
        call submit_pcm
        xor ecx, ecx
        test eax, eax
        sete cl
        lea ebx, [rcx + 2*rcx]
        jmp playnote_LBB0_27
submit_pcm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        mov eax, 2048
        push 1
        pop rbx
        push 15
        pop r12
playnote_LBB1_1:
        cmp r14, rax
        mov r13d, 2048
        cmovb r13, r14
playnote_LBB1_2:
        test r14, r14
        je playnote_LBB1_3
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r15
        mov rcx, r13
        mov r8, rbx
        call native_call
        cmp rax, -12
        jne playnote_LBB1_6
        mov rdi, r12
        xor esi, esi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp playnote_LBB1_2
playnote_LBB1_6:
        cmp rax, r13
        jne playnote_LBB1_7
        add r15, r13
        sub r14, r13
        mov eax, 2048
        jmp playnote_LBB1_1
playnote_LBB1_3:
        push 1
        pop rax
playnote_LBB1_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
playnote_LBB1_7:
        xor eax, eax
        jmp playnote_LBB1_8
virtual at playnote_bss

playnote_bss_end = $
end virtual
