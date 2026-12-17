; Generated native x86-64 assembly.
hartley16:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 392
        mov rbx, rdi
        xor r15d, r15d
        lea r14, [rbp - 112]
        mov r12, rdi
fht4a_LBB0_1:
        cmp r15, 4
        je fht4a_LBB0_2
        xor eax, eax
fht4a_LBB0_10:
        cmp rax, 64
        je fht4a_LBB0_11
        movsd xmm0, qword[r12 + 2*rax]
        movaps dqword[rbp + rax - 112], xmm0
        add rax, 16
        jmp fht4a_LBB0_10
fht4a_LBB0_11:
        mov rax, r15
        shl rax, 6
        lea rsi, [rax + rbp]
        add rsi, -432
        mov rdi, r14
        call dft4
        inc r15
        add r12, 8
        jmp fht4a_LBB0_1
fht4a_LBB0_2:
        lea r12, [rbp - 432]
        xor r13d, r13d
        lea r15, [rbp - 176]
        xor r14d, r14d
fht4a_LBB0_3:
        cmp r14, 4
        je fht4a_LBB0_13
        lea rax, [hartley16.roots+8]
        xor ecx, ecx
fht4a_LBB0_5:
        cmp rcx, 64
        je fht4a_LBB0_6
        movapd xmm0, dqword[r12 + 4*rcx]
        movsd xmm1, qword[rax - 8]
        unpcklpd xmm1, xmm1
        mulpd xmm1, xmm0
        shufpd xmm0, xmm0, 1
        movsd xmm2, qword[rax]
        unpcklpd xmm2, xmm2
        mulpd xmm2, xmm0
        movapd xmm0, xmm1
        subpd xmm0, xmm2
        addpd xmm1, xmm2
        movsd xmm1, xmm0
        movapd dqword[rbp + rcx - 112], xmm1
        add rcx, 16
        add rax, r13
        jmp fht4a_LBB0_5
fht4a_LBB0_6:
        lea rdi, [rbp - 112]
        mov rsi, r15
        call dft4
        xor eax, eax
fht4a_LBB0_7:
        cmp rax, 64
        je fht4a_LBB0_8
        movsd xmm0, qword[rbp + rax - 176]
        subsd xmm0, qword[rbp + rax - 168]
        movsd qword[rbx + 2*rax], xmm0
        add rax, 16
        jmp fht4a_LBB0_7
fht4a_LBB0_8:
        inc r14
        add r12, 16
        add r13, 16
        add rbx, 8
        jmp fht4a_LBB0_3
fht4a_LBB0_13:
        add rsp, 392
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dft4:
        push rbp
        mov rbp, rsp
        movupd xmm0, dqword[rdi]
        movupd xmm1, dqword[rdi + 16]
        movupd xmm2, dqword[rdi + 32]
        movupd xmm3, dqword[rdi + 48]
        movapd xmm4, xmm0
        addpd xmm4, xmm2
        movapd xmm5, xmm1
        addpd xmm5, xmm3
        movapd xmm6, xmm4
        addpd xmm6, xmm5
        movupd dqword[rsi], xmm6
        subpd xmm0, xmm2
        subpd xmm1, xmm3
        shufpd xmm1, xmm1, 1
        movapd xmm2, xmm0
        addpd xmm2, xmm1
        subpd xmm0, xmm1
        movapd xmm1, xmm0
        movsd xmm1, xmm2
        movupd dqword[rsi + 16], xmm1
        subpd xmm4, xmm5
        movupd dqword[rsi + 32], xmm4
        shufpd xmm0, xmm2, 2
        movupd dqword[rsi + 48], xmm0
        pop rbp
        ret
        align 16
hartley16.roots:
        dq 0x3ff0000000000000
        dq 0x0000000000000000
        dq 0x3fed906bcf328d46
        dq 0xbfd87de2a6aea963
        dq 0x3fe6a09e667f3bcd
        dq 0xbfe6a09e667f3bcd
        dq 0x3fd87de2a6aea963
        dq 0xbfed906bcf328d46
        dq 0x0000000000000000
        dq 0xbff0000000000000
        dq 0xbfd87de2a6aea963
        dq 0xbfed906bcf328d46
        dq 0xbfe6a09e667f3bcd
        dq 0xbfe6a09e667f3bcd
        dq 0xbfed906bcf328d46
        dq 0xbfd87de2a6aea963
        dq 0xbff0000000000000
        dq 0x0000000000000000
        dq 0xbfed906bcf328d46
        dq 0x3fd87de2a6aea963
virtual at fht4a_bss

end virtual
