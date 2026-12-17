; Generated native x86-64 assembly.
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rdx, [rw_L_str]
        xor r15d, r15d
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB0_19
        mov rbx, rax
        lea rcx, [rw_L_str_1]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB0_18
        mov r14, rax
        lea rcx, [rw_L_str_2]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB0_18
        mov r12, rax
        lea rcx, [rw_L_str_3]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB0_18
        mov r13, rax
        lea rcx, [rw_L_str_4]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        jle rw_LBB0_18
        lea rcx, [rw_L_str_5]
        xor r15d, r15d
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne rw_LBB0_18
        lea rdi, [rw_L_str_6]
        push -1
        pop rsi
        call r12
        cmp eax, 14
        jne rw_LBB0_7
        push 24
        pop rsi
        mov edi, 768
        call r13
        cmp eax, 14
        jb rw_LBB0_7
        push 14
        pop rdi
        push 24
        pop rsi
        call qword[rbp - 48]
        cmp eax, 168
        jne rw_LBB0_7
        xor r15d, r15d
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 589832
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB0_18
        mov rcx, 1099511628544
        mov qword[rax], rcx
        push 8
        pop rcx
rw_LBB0_12:
        cmp rcx, 589832
        je rw_LBB0_13
        mov byte[rax + rcx], -1
        inc rcx
        jmp rw_LBB0_12
rw_LBB0_7:
        xor r15d, r15d
rw_LBB0_18:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
rw_LBB0_19:
        mov rax, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rw_LBB0_13:
        lea r12, [rw_L__const_demo_main_styles]
        xor r15d, r15d
        xor r13d, r13d
        mov qword[rbp - 48], rax
rw_LBB0_14:
        cmp r13, 192
        je rw_LBB0_15
        mov ecx, dword[r12]
        mov dword[rsp], ecx
        mov rdi, rax
        push 5
        pop rsi
        mov edx, r13d
        lea rcx, [rw_L_str_6]
        push 14
        pop r8
        mov r9d, -16777216
        call r14
        cmp rdx, 5
        jne rw_LBB0_18
        xor ecx, ecx
        cmp r13, 160
        sete cl
        lea rcx, [8*rcx + 12]
        add r13, 32
        add r12, 4
        cmp rax, rcx
        mov rax, qword[rbp - 48]
        je rw_LBB0_14
        jmp rw_LBB0_18
rw_LBB0_15:
        mov r15, rax
        jmp rw_LBB0_18
rw_L_str:
        db 47,76,73,66,47,82,65,83,84,69,82,87,79,82,75,83,46,75,54,52,0
rw_L_str_1:
        db 100,114,97,119,84,101,120,116,0
rw_L_str_2:
        db 99,110,116,85,84,70,45,56,0
rw_L_str_3:
        db 99,104,97,114,115,70,105,116,0
rw_L_str_4:
        db 115,116,114,87,105,100,116,104,0
rw_L_str_5:
        db 99,111,117,110,116,85,84,70,56,90,0
rw_L_str_6:
        db 208,159,209,128,208,184,208,188,208,181,209,128,47,69,120,97,109,112,108,101,0
        align 16
rw_L__const_demo_main_styles:
        dd 199704
        dd 16976920
        dd 33754136
        dd 67308568
        dd 134417432
        dd 251860008
virtual at demo_bss

assert $ - demo_bss <= 65536
end virtual
