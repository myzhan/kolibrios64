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
        xor r14d, r14d
        mov r13d, 0
        test rdi, rdi
        je cli_LBB0_24
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop r13
        lea rdx, [paths]
        xor esi, esi
cli_LBB0_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je cli_LBB0_23
        lea r8, [rcx + rsi]
        jmp cli_LBB0_5
cli_LBB0_4:
        mov r9b, byte[rdi + 1]
        inc rdi
cli_LBB0_5:
        cmp r9b, 9
        je cli_LBB0_4
        movzx r10d, r9b
        cmp r10d, 32
        je cli_LBB0_4
        test r10d, r10d
        je cli_LBB0_23
        xor r11d, r11d
        mov r10, rsi
cli_LBB0_9:
        test r9b, r9b
        je cli_LBB0_20
        test r11d, r11d
        je cli_LBB0_12
        cmp r9b, 34
        jne cli_LBB0_15
        jmp cli_LBB0_18
cli_LBB0_12:
        cmp r9b, 34
        je cli_LBB0_18
        movzx ebx, r9b
        cmp ebx, 9
        je cli_LBB0_20
        cmp ebx, 32
        je cli_LBB0_20
cli_LBB0_15:
        cmp r9b, 32
        jb cli_LBB0_24
        cmp r10, 4094
        jg cli_LBB0_24
        mov byte[r10 + rcx], r9b
        inc r10
        jmp cli_LBB0_19
cli_LBB0_18:
        xor r11d, 1
cli_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp cli_LBB0_9
cli_LBB0_20:
        test r11d, r11d
        jne cli_LBB0_24
        cmp r10, rsi
        je cli_LBB0_24
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp cli_LBB0_2
cli_LBB0_23:
        mov r13d, eax
cli_LBB0_24:
        test r13d, r13d
        mov r15d, 0
        cmovle r13d, r14d
        shl r13, 3
        lea r12, [cli_L_str]
        xor ebx, ebx
        mov qword[rbp - 56], 0
        mov qword[rbp - 48], 0
cli_LBB0_25:
        cmp r13, rbx
        je cli_LBB0_36
        lea rax, [paths]
        mov r14, qword[rbx + rax]
        mov rdi, r14
        mov rsi, r12
        call same
        test eax, eax
        je cli_LBB0_28
        or r15d, 1
        jmp cli_LBB0_35
cli_LBB0_28:
        mov rdi, r14
        lea rsi, [cli_L_str_1]
        call same
        test eax, eax
        je cli_LBB0_30
        or r15d, 2
        jmp cli_LBB0_35
cli_LBB0_30:
        mov rdi, r14
        lea rsi, [cli_L_str_2]
        call same
        test eax, eax
        jne cli_LBB0_55
        cmp byte[r14], 45
        je cli_LBB0_52
        cmp qword[rbp - 48], 0
        je cli_LBB0_34
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r14
        je cli_LBB0_35
        jmp cli_LBB0_52
cli_LBB0_34:
        mov qword[rbp - 48], r14
cli_LBB0_35:
        add rbx, 8
        jmp cli_LBB0_25
cli_LBB0_36:
        mov r13, qword[rbp - 56]
        test r13, r13
        je cli_LBB0_52
        xor ecx, ecx
        mov r14, qword[rbp - 48]
cli_LBB0_38:
        mov rax, rcx
        movsx edx, byte[r14 + rcx]
        test edx, edx
        je cli_LBB0_41
        movsx ecx, byte[r13 + rax]
        test ecx, ecx
        je cli_LBB0_41
        lea esi, [rdx - 65]
        mov edi, edx
        or edi, 32
        cmp sil, 26
        cmovae edi, edx
        lea edx, [rcx - 65]
        mov esi, ecx
        or esi, 32
        cmp dl, 26
        cmovae esi, ecx
        lea rcx, [rax + 1]
        cmp edi, esi
        je cli_LBB0_38
cli_LBB0_41:
        mov eax, eax
        cmp byte[r14 + rax], 0
        mov rbx, r15
        jne cli_LBB0_43
        cmp byte[r13 + rax], 0
        je cli_LBB0_57
cli_LBB0_43:
        lea rdx, [cli_L_str_4]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_54
        mov r15, rax
        lea rcx, [cli_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        push 1
        pop r12
        test rax, rax
        jle cli_LBB0_56
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        mov ecx, ebx
        mov qword[rbp - 64], rax
        call rax
        test rax, rax
        js cli_LBB0_59
        mov r12, rax
        cmp rax, 1
        mov rdx, rax
        adc rdx, 0
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_60
        mov r14, rax
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov rdx, r12
        mov ecx, ebx
        call qword[rbp - 64]
        cmp rax, r12
        jne cli_LBB0_61
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_62
        mov qword[rbp - 48], r15
        mov r13d, 32768
        push 7
        pop r15
cli_LBB0_50:
        test r12, r12
        je cli_LBB0_63
        cmp r12, r13
        mov eax, 32768
        cmovl rax, r12
        movsxd rbx, eax
        push 11
        pop rdi
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        add r14, rbx
        sub r12, rbx
        test rax, rax
        jns cli_LBB0_50
        jmp cli_LBB0_65
cli_LBB0_52:
        call help
        jmp cli_LBB0_53
cli_LBB0_54:
        lea rdi, [cli_L_str_5]
        jmp cli_LBB0_58
cli_LBB0_55:
        call help
        xor r12d, r12d
        jmp cli_LBB0_68
cli_LBB0_56:
        lea rdi, [cli_L_str_7]
        jmp cli_LBB0_67
cli_LBB0_57:
        lea rdi, [cli_L_str_3]
cli_LBB0_58:
        call print
cli_LBB0_53:
        push 1
        pop r12
        jmp cli_LBB0_68
cli_LBB0_59:
        lea rdi, [cli_L_str_9]
        jmp cli_LBB0_67
cli_LBB0_60:
        lea rdi, [cli_L_str_10]
        jmp cli_LBB0_66
cli_LBB0_61:
        lea rdi, [cli_L_str_11]
        jmp cli_LBB0_66
cli_LBB0_62:
        lea rdi, [cli_L_str_12]
        jmp cli_LBB0_66
cli_LBB0_63:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_65
        lea rdi, [cli_L_str_14]
        call print
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [cli_L_str_15]
        xor r12d, r12d
        mov r15, qword[rbp - 48]
        jmp cli_LBB0_67
cli_LBB0_65:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [cli_L_str_13]
        mov r15, qword[rbp - 48]
cli_LBB0_66:
        push 1
        pop r12
cli_LBB0_67:
        call print
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_68:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
cli_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cli_LBB1_4
        cmp cl, dl
        jne cli_LBB1_4
        inc rax
        jmp cli_LBB1_1
cli_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
help:
        push rbp
        mov rbp, rsp
        lea rdi, [cli_L_str_8]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
cli_LBB3_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne cli_LBB3_1
        jmp cli_LBB3_2
cli_LBB3_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle cli_LBB3_4
cli_LBB3_2:
        test r14, r14
        jne cli_LBB3_3
cli_LBB3_4:
        pop rbx
        pop r14
        pop rbp
        ret
cli_L_str:
        db 45,117,0
cli_L_str_1:
        db 45,114,0
cli_L_str_2:
        db 45,45,104,101,108,112,0
cli_L_str_3:
        db 67,104,111,111,115,101,32,97,110,111,116,104,101,114,32,111,117,116,112,117,116,32,112,97,116,104,10,0
cli_L_str_4:
        db 47,76,73,66,47,87,87,79,82,68,46,75,54,52,0
cli_L_str_5:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,87,87,79,82,68,46,75,54,52,10,0
cli_L_str_6:
        db 99,111,110,118,101,114,116,95,101,120,0
cli_L_str_7:
        db 77,105,115,115,105,110,103,32,87,87,79,82,68,32,101,120,112,111,114,116,10,0
cli_L_str_8:
        db 85,115,97,103,101,58,32,100,111,99,50,116,120,116,32,91,45,117,93,32,91,45,114,93,32,73,78,80,85,84,46,68,79,67,32,79,85,84,80,85,84,46,84,88,84,10,87,111,114,100,32,57,55,47,50,48,48,48,32,109,97,105,110,32,116,101,120,116,32,116,111,32,67,80,56,54,54,46,32,45,117,32,119,114,105,116,101,115,32,85,84,70,45,56,46,10,45,114,32,115,101,108,101,99,116,115,32,116,104,101,32,111,114,105,103,105,110,97,108,32,102,108,97,116,32,85,84,70,45,49,54,76,69,32,108,97,121,111,117,116,32,97,116,32,48,120,54,48,48,46,10,0
cli_L_str_9:
        db 67,97,110,110,111,116,32,114,101,97,100,32,87,111,114,100,32,100,111,99,117,109,101,110,116,10,0
cli_L_str_10:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,10,0
cli_L_str_11:
        db 68,111,99,117,109,101,110,116,32,99,104,97,110,103,101,100,10,0
cli_L_str_12:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
cli_L_str_13:
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
cli_L_str_14:
        db 83,97,118,101,100,32,0
cli_L_str_15:
        db 10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
