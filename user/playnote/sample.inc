; Generated native x86-64 assembly.
play_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2136
        mov rbx, rdi
        push 8
        pop rdi
        lea rdx, [rbp - 128]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop r15
        test rax, rax
        js sample_LBB0_28
        test byte[rbp - 120], 16
        jne sample_LBB0_28
        cmp qword[rbp - 128], 0
        je sample_LBB0_28
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        js sample_LBB0_28
        mov rbx, qword[rbp - 128]
        lea r13, [rbp - 2176]
        mov r14, rbx
sample_LBB0_5:
        test r14, r14
        je sample_LBB0_27
        mov eax, 2048
        cmp r14, rax
        mov r12d, 2048
        cmovb r12, r14
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov rdx, r12
        call read_all
        test eax, eax
        je sample_LBB0_7
        cmp r14, rbx
        jne sample_LBB0_24
        cmp r14, 4
        jb sample_LBB0_24
        cmp dword[rbp - 2176], 1262702667
        je sample_LBB0_11
sample_LBB0_24:
        test bl, 1
        jne sample_LBB0_7
        mov rdi, r13
        mov rsi, r12
        call submit_pcm
        sub r14, r12
        xor r15d, r15d
        test eax, eax
        je sample_LBB0_5
        mov r15d, eax
        jmp sample_LBB0_27
sample_LBB0_11:
        cmp rbx, 16
        jb sample_LBB0_7
        cmp dword[rbp - 2168], 1
        jne sample_LBB0_7
        mov ecx, dword[rbp - 2172]
        test rcx, rcx
        je sample_LBB0_7
        cmp ecx, 67108864
        ja sample_LBB0_7
        mov eax, ecx
        and eax, 1
        jne sample_LBB0_7
        mov eax, 67108864
        sub rax, rcx
        cmp rax, rbx
        jb sample_LBB0_7
        mov qword[rbp - 56], rcx
        lea rdx, [rbx + rcx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop r15
        test rax, rax
        js sample_LBB0_27
        mov r13, rax
        mov eax, 2048
        cmp r14, rax
        cmovb rax, r14
        xor ecx, ecx
sample_LBB0_19:
        cmp rax, rcx
        je sample_LBB0_20
        mov dl, byte[rbp + rcx - 2176]
        mov byte[r13 + rcx], dl
        inc rcx
        jmp sample_LBB0_19
sample_LBB0_7:
        push 2
        pop r15
sample_LBB0_27:
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
sample_LBB0_28:
        mov eax, r15d
        add rsp, 2136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sample_LBB0_20:
        lea rsi, [r12 + r13]
        mov rdx, rbx
        sub rdx, r12
        mov rdi, qword[rbp - 48]
        call read_all
        push 2
        pop r15
        test eax, eax
        je sample_LBB0_23
        movd xmm0, dword[r13 + 12]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        pshuflw xmm0, xmm0, 27
        packuswb xmm0, xmm0
        movd dword[r13 + 12], xmm0
        lea r12, [rbx + r13]
        add r13, 11
        add ebx, -11
        mov rdi, r12
        mov r14, qword[rbp - 56]
        mov esi, r14d
        mov rdx, r13
        mov ecx, ebx
        call decode_kp
        test eax, eax
        je sample_LBB0_23
        mov rdi, r12
        mov rsi, r14
        call submit_pcm
        mov r15d, eax
sample_LBB0_23:
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp sample_LBB0_27
read_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 5
        pop r12
sample_LBB1_1:
        test rbx, rbx
        je sample_LBB1_2
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        sub rbx, rax
        setb cl
        test rax, rax
        jle sample_LBB1_5
        add r14, rax
        test cl, cl
        je sample_LBB1_1
        jmp sample_LBB1_5
sample_LBB1_2:
        push 1
        pop rax
        mov r13d, eax
sample_LBB1_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
sample_LBB2_1:
        cmp r14, rax
        mov r13d, 2048
        cmovb r13, r14
sample_LBB2_2:
        test r14, r14
        je sample_LBB2_3
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r15
        mov rcx, r13
        mov r8, rbx
        call native_call
        cmp rax, -12
        jne sample_LBB2_7
        mov rdi, r12
        xor esi, esi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp sample_LBB2_2
sample_LBB2_7:
        cmp rax, r13
        ja sample_LBB2_8
        test rax, rax
        jle sample_LBB2_8
        mov ecx, eax
        and ecx, 1
        jne sample_LBB2_8
        add r15, rax
        sub r14, rax
        mov eax, 2048
        jmp sample_LBB2_1
sample_LBB2_3:
        xor eax, eax
sample_LBB2_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sample_LBB2_8:
        push 3
        pop rax
        jmp sample_LBB2_4
virtual at sample_bss

sample_bss_end = $
end virtual
