; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        test rdi, rdi
        je rot_LBB0_1
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop r14
        lea rdx, [paths]
        xor esi, esi
rot_LBB0_3:
        mov r9b, byte[rdi]
        test r9b, r9b
        je rot_LBB0_23
        lea r8, [rcx + rsi]
        jmp rot_LBB0_5
rot_LBB0_54:
        mov r9b, byte[rdi + 1]
        inc rdi
rot_LBB0_5:
        cmp r9b, 9
        je rot_LBB0_54
        movzx r10d, r9b
        cmp r10d, 32
        je rot_LBB0_54
        test r10d, r10d
        je rot_LBB0_23
        xor r11d, r11d
        mov r10, rsi
rot_LBB0_9:
        test r9b, r9b
        je rot_LBB0_20
        test r11d, r11d
        je rot_LBB0_11
        cmp r9b, 34
        jne rot_LBB0_14
        jmp rot_LBB0_18
rot_LBB0_11:
        cmp r9b, 34
        je rot_LBB0_18
        movzx ebx, r9b
        cmp ebx, 9
        je rot_LBB0_20
        cmp ebx, 32
        je rot_LBB0_20
rot_LBB0_14:
        cmp r9b, 32
        jb rot_LBB0_24
        cmp r10, 4094
        jg rot_LBB0_24
        mov byte[r10 + rcx], r9b
        inc r10
        jmp rot_LBB0_19
rot_LBB0_18:
        xor r11d, 1
rot_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp rot_LBB0_9
rot_LBB0_20:
        test r11d, r11d
        jne rot_LBB0_24
        cmp r10, rsi
        je rot_LBB0_24
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp rot_LBB0_3
rot_LBB0_23:
        mov r14d, eax
        jmp rot_LBB0_24
rot_LBB0_1:
        xor r14d, r14d
rot_LBB0_24:
        push 3
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        test r14d, r14d
        jle rot_LBB0_26
        test edx, edx
        jne rot_LBB0_26
        lea rsi, [rot_L_str_1]
        push 23
        pop rdi
        xor edx, edx
        call process_call
        test rax, rax
        jle rot_LBB0_29
        mov rbx, rax
        lea rdx, [rot_L_str_3]
        push 29
        pop rdi
        mov rsi, rax
        call process_call
        mov qword[rbp - 88], rax
        test rax, rax
        jle rot_LBB0_51
        mov qword[rbp - 80], rbx
        mov ebx, r14d
        xor r12d, r12d
        lea r13, [paths]
        xor r14d, r14d
        mov qword[rbp - 48], rbx
rot_LBB0_32:
        cmp r12, rbx
        jae rot_LBB0_33
        mov rax, qword[r13 + 8*r12]
        cmp byte[rax + 1], 0
        jne rot_LBB0_36
        mov al, byte[rax]
        add al, -53
        cmp al, -5
        ja rot_LBB0_37
rot_LBB0_36:
        lea rdi, [rot_L_str_5]
        call print
        push 1
        pop rax
        mov r15d, eax
rot_LBB0_50:
        or r14d, r15d
        add r12, 3
        jmp rot_LBB0_32
rot_LBB0_37:
        mov rsi, qword[r13 + 8*r12 + 8]
        push 51
        pop rdi
        xor edx, edx
        call process_call
        test rax, rax
        jle rot_LBB0_38
        mov rbx, rax
        lea rax, [8*r12]
        and qword[rbp - 72], 0
        mov qword[rbp - 64], rbx
        and dword[rbp - 56], 0
        mov dword[rbp - 52], edx
        mov rax, qword[rax + r13]
        movsx esi, byte[rax]
        add esi, -48
        lea rdi, [rbp - 72]
        call qword[rbp - 88]
        test eax, eax
        je rot_LBB0_43
        lea rdi, [rot_L_str_7]
        cmp eax, 2
        push 49
        pop r13
        je rot_LBB0_42
        lea rdi, [rot_L_str_8]
rot_LBB0_42:
        push 1
        pop rax
        mov r15d, eax
        jmp rot_LBB0_46
rot_LBB0_38:
        lea rdi, [rot_L_str_6]
        call print
        push 1
        pop rax
        mov r15d, eax
        jmp rot_LBB0_49
rot_LBB0_43:
        mov rdi, qword[r13 + 8*r12 + 16]
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 52]
        call save_output
        mov r15, rax
        lea rdi, [rot_L_str_9]
        test rax, rax
        js rot_LBB0_45
        lea rdi, [rot_L_str_10]
rot_LBB0_45:
        shr r15, 63
        push 49
        pop r13
rot_LBB0_46:
        call print
        mov rsi, qword[rbp - 64]
        cmp rsi, rbx
        je rot_LBB0_48
        mov rdi, r13
        xor edx, edx
        call process_call
rot_LBB0_48:
        mov rdi, r13
        mov rsi, rbx
        xor edx, edx
        call process_call
        lea r13, [paths]
rot_LBB0_49:
        mov rbx, qword[rbp - 48]
        jmp rot_LBB0_50
rot_LBB0_26:
        lea rdi, [rot_L_str]
        jmp rot_LBB0_27
rot_LBB0_33:
        mov rbx, qword[rbp - 80]
        jmp rot_LBB0_52
rot_LBB0_29:
        lea rdi, [rot_L_str_2]
rot_LBB0_27:
        call print
        push 1
        pop r14
        jmp rot_LBB0_53
rot_LBB0_51:
        lea rdi, [rot_L_str_4]
        call print
        push 1
        pop r14
rot_LBB0_52:
        push 25
        pop rdi
        mov rsi, rbx
        xor edx, edx
        call process_call
rot_LBB0_53:
        mov eax, r14d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
rot_LBB1_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne rot_LBB1_1
        jmp rot_LBB1_2
rot_LBB1_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle rot_LBB1_4
rot_LBB1_2:
        test r14, r14
        jne rot_LBB1_3
rot_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        ret
rot_L_str:
        db 114,97,119,114,111,116,32,68,73,82,69,67,84,73,79,78,32,73,78,80,85,84,46,82,65,87,32,79,85,84,80,85,84,46,82,65,87,32,91,46,46,46,93,10,49,32,99,108,111,99,107,119,105,115,101,44,32,50,32,99,111,117,110,116,101,114,99,108,111,99,107,119,105,115,101,44,32,51,32,109,105,114,114,111,114,32,108,101,102,116,47,114,105,103,104,116,44,32,52,32,102,108,105,112,32,117,112,47,100,111,119,110,10,82,65,87,32,97,110,100,32,82,65,87,49,32,119,105,116,104,32,49,44,32,50,44,32,52,44,32,56,44,32,49,53,44,32,49,54,44,32,50,52,44,32,51,50,44,32,52,56,32,111,114,32,54,52,32,98,105,116,115,32,112,101,114,32,112,105,120,101,108,10,0
rot_L_str_1:
        db 47,76,73,66,47,82,79,84,65,84,69,46,75,54,52,0
rot_L_str_2:
        db 67,97,110,110,111,116,32,108,111,97,100,32,82,79,84,65,84,69,46,75,54,52,10,0
rot_L_str_3:
        db 83,84,65,82,84,0
rot_L_str_4:
        db 77,105,115,115,105,110,103,32,82,79,84,65,84,69,32,101,110,116,114,121,10,0
rot_L_str_5:
        db 73,110,118,97,108,105,100,32,100,105,114,101,99,116,105,111,110,10,0
rot_L_str_6:
        db 67,97,110,110,111,116,32,114,101,97,100,32,82,65,87,10,0
rot_L_str_7:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,10,0
rot_L_str_8:
        db 73,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,82,65,87,10,0
rot_L_str_9:
        db 67,97,110,110,111,116,32,119,114,105,116,101,32,82,65,87,10,0
rot_L_str_10:
        db 84,114,97,110,115,102,111,114,109,101,100,32,82,65,87,10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
