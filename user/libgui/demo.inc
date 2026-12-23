; Generated native x86-64 assembly.
        align 16
bcc_LCPI0_0:
        dd 24
        dd 60
        dd 110
        dd 34
bcc_LCPI0_1:
        dd 24
        dd 118
        dd 272
        dd 26
bcc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        call LibGUIversion
        push 1
        pop r13
        cmp eax, 91025
        jne bcc_LBB0_5
        call InitLibGUI
        test eax, eax
        jne bcc_LBB0_5
        call CreateWindow
        mov rcx, 85899345944
        lea rdi, [rbp - 136]
        mov qword[rdi], rcx
        and qword[rdi + 8], 0
        mov qword[rdi + 16], 1651789
        mov byte[rdi + 24], 0
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        mov rbx, rax
        lea rax, [bcc_L_str]
        mov qword[rdi + 32], rax
        call CreateText
        mov r15, rax
        movaps xmm0, dqword[bcc_LCPI0_0]
        lea rdi, [rbp - 64]
        movaps dqword[rdi], xmm0
        lea rsi, [bcc_L_str_1]
        call CreateButtonWithText
        mov r14, rax
        movaps xmm0, dqword[bcc_LCPI0_1]
        lea rdi, [rbp - 96]
        movaps dqword[rdi], xmm0
        mov dword[rdi + 16], 1048576000
        call CreateProgressBar
        mov r12, rax
        movq xmm0, r14
        movq xmm1, rax
        punpcklqdq xmm0, xmm1
        movq xmm1, rbx
        movq xmm2, r15
        punpcklqdq xmm1, xmm2
        pxor xmm2, xmm2
        pcmpeqd xmm1, xmm2
        pcmpeqd xmm0, xmm2
        movdqa xmm2, xmm1
        shufps xmm2, xmm0, 221
        shufps xmm1, xmm0, 136
        andps xmm1, xmm2
        movmskps eax, xmm1
        push 2
        pop r13
        test eax, eax
        jne bcc_LBB0_5
        lea rdx, [advance]
        push 31
        pop rsi
        mov rdi, r14
        mov rcx, r12
        call SetCallbackFunction
        test rax, rax
        je bcc_LBB0_5
        mov rdi, rbx
        mov rsi, r15
        call PackControls
        mov rdi, rbx
        mov rsi, r14
        call PackControls
        mov rdi, rbx
        mov rsi, r12
        call PackControls
        mov rdi, r14
        call SetFocuse
        mov rdi, rbx
        call LibGUImain
        mov rdi, rbx
        call DestroyControl
        xor r13d, r13d
bcc_LBB0_5:
        mov eax, r13d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
advance:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        lea rsi, [bcc_L_str_2]
        mov rdi, rbx
        call ProgressBarSetText
        push 5
        pop rsi
        mov rdi, rbx
        call SetProgressBarPulse
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp RedrawControl
bcc_L_str:
        db 78,97,116,105,118,101,32,108,105,98,71,85,73,0
bcc_L_str_1:
        db 83,116,97,114,116,0
bcc_L_str_2:
        db 67,108,105,99,107,101,100,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
