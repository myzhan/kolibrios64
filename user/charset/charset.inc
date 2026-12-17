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
        je chars_LBB0_1
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop rbx
        lea rdx, [paths]
        xor esi, esi
chars_LBB0_3:
        mov r9b, byte[rdi]
        test r9b, r9b
        je chars_LBB0_23
        lea r8, [rcx + rsi]
chars_LBB0_5:
        cmp r9b, 9
        je chars_LBB0_61
        movzx r10d, r9b
        cmp r10d, 32
        jne chars_LBB0_7
chars_LBB0_61:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp chars_LBB0_5
chars_LBB0_7:
        test r10d, r10d
        je chars_LBB0_23
        xor r11d, r11d
        mov r10, rsi
chars_LBB0_9:
        test r9b, r9b
        je chars_LBB0_20
        test r11d, r11d
        je chars_LBB0_11
        cmp r9b, 34
        jne chars_LBB0_14
        jmp chars_LBB0_18
chars_LBB0_11:
        cmp r9b, 34
        je chars_LBB0_18
        movzx r14d, r9b
        cmp r14d, 9
        je chars_LBB0_20
        cmp r14d, 32
        je chars_LBB0_20
chars_LBB0_14:
        cmp r9b, 32
        jb chars_LBB0_28
        cmp r10, 4094
        jg chars_LBB0_28
        mov byte[r10 + rcx], r9b
        inc r10
        jmp chars_LBB0_19
chars_LBB0_18:
        xor r11d, 1
chars_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp chars_LBB0_9
chars_LBB0_20:
        test r11d, r11d
        jne chars_LBB0_28
        cmp r10, rsi
        je chars_LBB0_28
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp chars_LBB0_3
chars_LBB0_23:
        mov ebx, eax
        cmp eax, 3
        jne chars_LBB0_28
        mov rbx, qword[paths]
        lea rsi, [chars_L_str]
        mov rdi, rbx
        call same
        test eax, eax
        jne chars_LBB0_31
        lea rsi, [chars_L_str_1]
        mov rdi, rbx
        call same
        test eax, eax
        jne chars_LBB0_31
        lea rsi, [chars_L_str_2]
        mov rdi, rbx
        call same
        test eax, eax
        je chars_LBB0_27
chars_LBB0_31:
        lea rdx, [chars_L_str_5]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle chars_LBB0_32
        mov rbx, rax
        lea rcx, [chars_L_str_7]
        push 10
        pop r15
        push 29
        pop r12
        mov rdi, r15
        mov rsi, r12
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rcx, qword[paths]
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r14, r14
        setle al
        test r15, r15
        setle cl
        or cl, al
        jne chars_LBB0_35
        call r14
        cmp eax, 1
        jne chars_LBB0_35
        mov rsi, qword[paths+8]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        js chars_LBB0_38
        mov r14, qword[paths+16]
        push 11
        pop rdi
        push 6
        pop rsi
        push 1
        pop rcx
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js chars_LBB0_40
        mov qword[rbp - 56], r14
        lea r13, [data]
chars_LBB0_42:
        mov ecx, 4096
        push 5
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rdx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        je chars_LBB0_53
        js chars_LBB0_44
        mov r12, rax
        mov byte[rax + r13], 0
        xor r14d, r14d
chars_LBB0_46:
        cmp r14, r12
        jge chars_LBB0_51
        mov rdi, r14
        xor eax, eax
chars_LBB0_48:
        lea rcx, [rdi + rax]
        inc rax
        cmp byte[r13 + rcx], 0
        jne chars_LBB0_48
        lea r14, [rdi + rax]
        cmp rax, 1
        je chars_LBB0_46
        add rdi, r13
        mov rsi, rdi
        call r15
        jmp chars_LBB0_46
chars_LBB0_51:
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jns chars_LBB0_42
        lea r14, [chars_L_str_12]
        jmp chars_LBB0_55
chars_LBB0_1:
        xor ebx, ebx
chars_LBB0_28:
        lea rdi, [chars_L_str_3]
        call print
        cmp ebx, 1
        jne chars_LBB0_29
        mov rdi, qword[paths]
        lea rsi, [chars_L_str_4]
        call same
        mov r15d, eax
        xor r15d, 1
        jmp chars_LBB0_60
chars_LBB0_35:
        lea rdi, [chars_L_str_8]
chars_LBB0_36:
        call print
        push 1
        pop r15
chars_LBB0_59:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp chars_LBB0_60
chars_LBB0_32:
        lea rdi, [chars_L_str_6]
        call print
chars_LBB0_29:
        push 1
        pop r15
chars_LBB0_60:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
chars_LBB0_38:
        lea rdi, [chars_L_str_9]
        jmp chars_LBB0_36
chars_LBB0_27:
        push 3
        pop rbx
        jmp chars_LBB0_28
chars_LBB0_40:
        push 1
        pop r15
        lea rdi, [chars_L_str_10]
        jmp chars_LBB0_58
chars_LBB0_53:
        xor r15d, r15d
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js chars_LBB0_54
        lea rdi, [chars_L_str_15]
        call print
        mov rdi, qword[rbp - 56]
        jmp chars_LBB0_57
chars_LBB0_44:
        lea r14, [chars_L_str_11]
        jmp chars_LBB0_55
chars_LBB0_54:
        lea r14, [chars_L_str_13]
chars_LBB0_55:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r15
        mov rdi, r14
chars_LBB0_57:
        call print
        lea rdi, [chars_L_str_14]
chars_LBB0_58:
        call print
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp chars_LBB0_59
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
chars_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je chars_LBB1_4
        cmp cl, dl
        jne chars_LBB1_4
        inc rax
        jmp chars_LBB1_1
chars_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
chars_LBB2_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne chars_LBB2_1
        jmp chars_LBB2_2
chars_LBB2_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle chars_LBB2_4
chars_LBB2_2:
        test r14, r14
        jne chars_LBB2_3
chars_LBB2_4:
        pop rbx
        pop r14
        pop rbp
        ret
chars_L_str:
        db 100,111,115,50,119,105,110,0
chars_L_str_1:
        db 119,105,110,50,100,111,115,0
chars_L_str_2:
        db 107,111,105,50,100,111,115,0
chars_L_str_3:
        db 99,104,97,114,115,101,116,32,100,111,115,50,119,105,110,124,119,105,110,50,100,111,115,124,107,111,105,50,100,111,115,32,73,78,80,85,84,32,79,85,84,80,85,84,10,68,79,83,32,61,32,67,80,56,54,54,44,32,87,73,78,32,61,32,67,80,49,50,53,49,44,32,75,79,73,32,61,32,75,79,73,56,45,82,46,32,67,114,101,97,116,101,115,32,97,32,110,101,119,32,102,105,108,101,46,10,79,114,105,103,105,110,97,108,32,108,111,115,115,121,32,116,97,98,108,101,115,46,32,85,115,101,32,105,99,111,110,118,32,102,111,114,32,115,116,114,105,99,116,32,99,111,110,118,101,114,115,105,111,110,46,10,0
chars_L_str_4:
        db 45,45,104,101,108,112,0
chars_L_str_5:
        db 47,76,73,66,47,67,72,65,82,83,69,84,46,75,54,52,0
chars_L_str_6:
        db 67,97,110,110,111,116,32,108,111,97,100,32,67,72,65,82,83,69,84,46,75,54,52,10,0
chars_L_str_7:
        db 118,101,114,115,105,111,110,0
chars_L_str_8:
        db 85,110,115,117,112,112,111,114,116,101,100,32,67,72,65,82,83,69,84,46,75,54,52,10,0
chars_L_str_9:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,10,0
chars_L_str_10:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
chars_L_str_11:
        db 82,101,97,100,32,102,97,105,108,101,100,0
chars_L_str_12:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
chars_L_str_13:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,0
chars_L_str_14:
        db 10,0
chars_L_str_15:
        db 83,97,118,101,100,32,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
        align 16
data:
        rb 4097
end virtual
