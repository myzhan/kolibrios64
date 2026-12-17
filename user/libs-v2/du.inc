; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je v2_LBB0_31
        xor eax, eax
        lea rcx, [arguments]
        lea r14, [paths]
        xor edx, edx
v2_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je v2_LBB0_22
        lea rsi, [rcx + rdx]
        jmp v2_LBB0_4
v2_LBB0_46:
        mov r8b, byte[rdi + 1]
        inc rdi
v2_LBB0_4:
        cmp r8b, 9
        je v2_LBB0_46
        movzx r9d, r8b
        cmp r9d, 32
        je v2_LBB0_46
        test r9d, r9d
        je v2_LBB0_22
        xor r10d, r10d
        mov r9, rdx
v2_LBB0_8:
        test r8b, r8b
        je v2_LBB0_19
        test r10d, r10d
        je v2_LBB0_10
        cmp r8b, 34
        jne v2_LBB0_13
        jmp v2_LBB0_17
v2_LBB0_10:
        cmp r8b, 34
        je v2_LBB0_17
        movzx r11d, r8b
        cmp r11d, 9
        je v2_LBB0_19
        cmp r11d, 32
        je v2_LBB0_19
v2_LBB0_13:
        cmp r8b, 32
        jb v2_LBB0_31
        cmp r9, 4094
        jg v2_LBB0_31
        mov byte[r9 + rcx], r8b
        inc r9
        jmp v2_LBB0_18
v2_LBB0_17:
        xor r10d, 1
v2_LBB0_18:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp v2_LBB0_8
v2_LBB0_19:
        test r10d, r10d
        jne v2_LBB0_31
        cmp r9, rdx
        je v2_LBB0_31
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[r14 + 8*rax], rsi
        inc rax
        mov rdx, r9
        jmp v2_LBB0_2
v2_LBB0_22:
        test eax, eax
        jle v2_LBB0_23
        mov rcx, qword[paths]
        xor edx, edx
        lea rsi, [v2_L_str]
v2_LBB0_25:
        mov dil, byte[rcx + rdx]
        mov r8b, byte[rdx + rsi]
        test dil, dil
        je v2_LBB0_28
        cmp dil, r8b
        jne v2_LBB0_28
        inc rdx
        jmp v2_LBB0_25
v2_LBB0_28:
        xor r12d, r12d
        cmp dil, r8b
        sete r12b
        jmp v2_LBB0_29
v2_LBB0_23:
        xor r12d, r12d
v2_LBB0_29:
        lea ecx, [r12 + 1]
        cmp ecx, eax
        jne v2_LBB0_31
        mov r15d, r12d
        mov rax, qword[r14 + 8*r15]
        cmp byte[rax], 45
        jne v2_LBB0_32
v2_LBB0_31:
        lea rdi, [v2_L_str_1]
v2_LBB0_44:
        call print
        push 1
        pop r14
v2_LBB0_45:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
v2_LBB0_32:
        lea rdx, [v2_L_str_2]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js v2_LBB0_33
        mov rbx, rax
        mov rax, qword[r14 + 8*r15]
        mov qword[rbp - 48], rax
        lea rcx, [v2_L_str_5]
        push 10
        pop r15
        push 29
        pop r14
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r13, rax
        lea rcx, [v2_L_str_6]
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        lea rcx, [v2_L_str_7]
        mov rdi, r15
        mov rsi, r14
        mov r14, rax
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r13, r13
        setle al
        test r14, r14
        setle cl
        or cl, al
        test r15, r15
        setle al
        or al, cl
        jne v2_LBB0_43
        lea rdi, [v2_L_str_8]
        call r13
        test eax, eax
        je v2_LBB0_43
        lea rdi, [v2_L_str_9]
        call r14
        mov r13, rax
        lea rdi, [v2_L_str_10]
        call r14
        test r13, r13
        setne cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne v2_LBB0_42
        test r12d, r12d
        je v2_LBB0_39
        lea rdx, [report]
        lea rsi, [rbp - 64]
        mov rdi, qword[rbp - 48]
        call rax
        jmp v2_LBB0_40
v2_LBB0_33:
        lea rdi, [v2_L_str_3]
        jmp v2_LBB0_44
v2_LBB0_39:
        lea rsi, [rbp - 64]
        mov rdi, qword[rbp - 48]
        call r13
v2_LBB0_40:
        test rax, rax
        js v2_LBB0_42
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        call report
        call r15
        xor r14d, r14d
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp v2_LBB0_45
v2_LBB0_42:
        call r15
v2_LBB0_43:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [v2_L_str_4]
        jmp v2_LBB0_44
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
v2_LBB1_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne v2_LBB1_1
        jmp v2_LBB1_2
v2_LBB1_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle v2_LBB1_4
v2_LBB1_2:
        test r14, r14
        jne v2_LBB1_3
v2_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        ret
report:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rcx
        mov r15, rdx
        mov rbx, rdi
        mov rdi, rsi
        call number
        lea rdi, [v2_L_str_11]
        call print
        mov rdi, r15
        call number
        lea rdi, [v2_L_str_12]
        call print
        mov rdi, r14
        call number
        lea rdi, [v2_L_str_13]
        call print
        mov rdi, rbx
        call print
        lea rdi, [v2_L_str_14]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp print
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rcx, rdi
        lea rdi, [rbp - 12]
        mov byte[rdi], 0
        push 10
        pop rsi
v2_LBB3_1:
        mov rax, rcx
        xor edx, edx
        div rsi
        or dl, 48
        mov byte[rdi - 1], dl
        dec rdi
        cmp rcx, 9
        mov rcx, rax
        ja v2_LBB3_1
        call print
        add rsp, 32
        pop rbp
        ret
v2_L_str:
        db 45,97,0
v2_L_str_1:
        db 100,117,32,91,45,97,93,32,80,65,84,72,10,83,104,111,119,32,116,111,116,97,108,32,102,105,108,101,32,98,121,116,101,115,32,98,101,108,111,119,32,80,65,84,72,46,32,45,97,32,108,105,115,116,115,32,101,97,99,104,32,101,110,116,114,121,46,10,0
v2_L_str_2:
        db 47,76,73,66,47,76,73,66,82,65,82,89,46,75,54,52,0
v2_L_str_3:
        db 67,97,110,110,111,116,32,108,111,97,100,32,76,73,66,82,65,82,89,46,75,54,52,10,0
v2_L_str_4:
        db 67,97,110,110,111,116,32,109,101,97,115,117,114,101,32,112,97,116,104,10,0
v2_L_str_5:
        db 108,105,98,114,97,114,121,46,108,111,97,100,0
v2_L_str_6:
        db 108,105,98,114,97,114,121,46,103,101,116,0
v2_L_str_7:
        db 108,105,98,114,97,114,121,46,99,108,111,115,101,95,97,108,108,0
v2_L_str_8:
        db 102,115,0
v2_L_str_9:
        db 102,115,46,103,101,116,95,115,105,122,101,0
v2_L_str_10:
        db 102,115,46,119,97,108,107,0
v2_L_str_11:
        db 32,98,121,116,101,115,32,32,0
v2_L_str_12:
        db 32,102,105,108,101,115,32,32,0
v2_L_str_13:
        db 32,100,105,114,115,32,32,0
v2_L_str_14:
        db 10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
