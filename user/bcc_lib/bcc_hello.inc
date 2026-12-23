; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov word[rbp - 36], 111
        mov dword[rbp - 40], 1819043176
        xor ebx, ebx
        push 5
        pop r15
        push 1
        pop r14
        xor r12d, r12d
bcc_hello_LBB0_1:
        cmp r12, 4
        jg bcc_hello_LBB0_4
        lea rdi, [r12 + rbp]
        add rdi, -40
        mov rsi, r15
        sub rsi, r12
        call console_out
        add r12, rax
        test rax, rax
        jg bcc_hello_LBB0_1
        mov ebx, r14d
bcc_hello_LBB0_4:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bcc_hello_L__const_tool_main_text:
        db 104,101,108,108,111,0
virtual at tool_bss

end virtual
