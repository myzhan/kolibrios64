; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        xor r12d, r12d
        mov ebx, 0
        test rdi, rdi
        je cli_LBB0_24
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop rbx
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
        movzx r14d, r9b
        cmp r14d, 9
        je cli_LBB0_20
        cmp r14d, 32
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
        mov ebx, eax
cli_LBB0_24:
        lea rax, [cli_L_str]
        lea r15, [paths]
        lea r14, [cli_L_str_1]
        mov qword[rbp - 56], 0
        mov qword[rbp - 48], 0
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rax
        mov dword[rbp - 60], 0
cli_LBB0_25:
        cmp r12d, ebx
        jge cli_LBB0_46
        movsxd rax, r12d
        mov r13, qword[r15 + 8*rax]
        mov rdi, r13
        mov rsi, r14
        call same
        test eax, eax
        jne cli_LBB0_45
        mov rdi, r13
        lea rsi, [cli_L_str_2]
        call same
        test eax, eax
        jne cli_LBB0_45
        mov rdi, r13
        lea rsi, [cli_L_str_3]
        call same
        test eax, eax
        je cli_LBB0_31
        push 1
        pop rax
        mov dword[rbp - 60], eax
cli_LBB0_30:
        inc r12d
        jmp cli_LBB0_25
cli_LBB0_31:
        mov rdi, r13
        lea rsi, [cli_L_str_4]
        call same
        test eax, eax
        jne cli_LBB0_34
        mov rdi, r13
        lea rsi, [cli_L_str_5]
        call same
        test eax, eax
        jne cli_LBB0_34
        mov rdi, r13
        lea rsi, [cli_L_str_6]
        call same
        test eax, eax
        je cli_LBB0_41
cli_LBB0_34:
        inc r12d
        cmp r12d, ebx
        je cli_LBB0_76
        movzx ecx, byte[r13 + 1]
        movsxd rax, r12d
        cmp ecx, 116
        je cli_LBB0_38
        cmp ecx, 102
        jne cli_LBB0_39
        mov rax, qword[r15 + 8*rax]
        mov qword[rbp - 72], rax
        jmp cli_LBB0_30
cli_LBB0_38:
        mov rax, qword[r15 + 8*rax]
        mov qword[rbp - 80], rax
        jmp cli_LBB0_30
cli_LBB0_39:
        cmp qword[rbp - 56], 0
        jne cli_LBB0_76
        mov rax, qword[r15 + 8*rax]
        mov qword[rbp - 56], rax
        jmp cli_LBB0_30
cli_LBB0_41:
        cmp byte[r13], 45
        je cli_LBB0_76
        cmp qword[rbp - 48], 0
        je cli_LBB0_44
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r13
        je cli_LBB0_30
        jmp cli_LBB0_76
cli_LBB0_44:
        mov qword[rbp - 48], r13
        jmp cli_LBB0_30
cli_LBB0_45:
        call help
        xor ebx, ebx
        jmp cli_LBB0_84
cli_LBB0_46:
        cmp qword[rbp - 48], 0
        je cli_LBB0_76
        cmp qword[rbp - 56], 0
        je cli_LBB0_76
        lea rdx, [cli_L_str_7]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_78
        mov r12, rax
        lea rcx, [cli_L_str_9]
        push 10
        pop r14
        push 29
        pop r15
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov rbx, rax
        cmp dword[rbp - 60], 0
        lea rax, [cli_L_str_11]
        lea rcx, [cli_L_str_10]
        cmove rcx, rax
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        xor r8d, r8d
        call native_call
        test rbx, rbx
        jle cli_LBB0_79
        mov r14, rax
        test rax, rax
        jle cli_LBB0_79
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        call rbx
        test eax, eax
        js cli_LBB0_80
        mov ebx, eax
        push 4
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_81
        mov r15, rax
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_85
        mov qword[rbp - 72], r12
        mov qword[rbp - 48], r15
        movsxd rax, r15d
        mov qword[rbp - 80], rax
        xor r15d, r15d
        mov r12d, 4096
cli_LBB0_55:
        xor r13d, r13d
cli_LBB0_56:
        test r13, r13
        jne cli_LBB0_89
        lea rax, [input]
        lea rdx, [rax + r15]
        mov ecx, 4096
        sub rcx, r15
        push 5
        pop rdi
        mov rsi, qword[rbp - 80]
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_86
        je cli_LBB0_87
        lea rcx, [input]
        mov qword[rbp - 104], rcx
        add rax, r15
        mov qword[rbp - 88], rax
        lea r15, [output]
cli_LBB0_60:
        test rax, rax
        je cli_LBB0_72
        mov qword[rbp - 112], r15
        mov qword[rbp - 96], r12
        mov edi, ebx
        lea rsi, [rbp - 104]
        lea rdx, [rbp - 88]
        lea rcx, [rbp - 112]
        lea r8, [rbp - 96]
        call r14
        mov r13, rax
        mov rax, qword[rbp - 96]
        cmp rax, r12
        je cli_LBB0_63
        mov ecx, 4096
        sub rcx, rax
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_69
cli_LBB0_63:
        cmp r13, -12
        je cli_LBB0_65
        test r13, r13
        jne cli_LBB0_66
cli_LBB0_65:
        mov rax, qword[rbp - 88]
        jmp cli_LBB0_60
cli_LBB0_66:
        cmp r13, -13
        jne cli_LBB0_70
        mov r15, qword[rbp - 88]
        cmp r15, 3
        jbe cli_LBB0_73
        xor r15d, r15d
        lea r13, [cli_L_str_21]
        jmp cli_LBB0_56
cli_LBB0_69:
        xor r15d, r15d
        lea r13, [cli_L_str_19]
        jmp cli_LBB0_56
cli_LBB0_70:
        cmp dword[rbp - 60], 0
        setne al
        cmp r13, -10
        sete cl
        and cl, al
        mov r15, qword[rbp - 88]
        cmp r15, 4
        setb al
        test cl, al
        jne cli_LBB0_73
        cmp r13, -11
        lea r13, [cli_L_str_21]
        lea rax, [cli_L_str_20]
        cmove r13, rax
        xor r15d, r15d
        jmp cli_LBB0_56
cli_LBB0_72:
        xor r15d, r15d
        jmp cli_LBB0_55
cli_LBB0_73:
        mov rax, qword[rbp - 104]
        xor ecx, ecx
cli_LBB0_74:
        cmp r15, rcx
        je cli_LBB0_55
        mov dl, byte[rax + rcx]
        lea rsi, [input]
        mov byte[rcx + rsi], dl
        inc rcx
        jmp cli_LBB0_74
cli_LBB0_76:
        call help
cli_LBB0_77:
        push 1
        pop rbx
        jmp cli_LBB0_84
cli_LBB0_78:
        lea rdi, [cli_L_str_8]
        call print
        jmp cli_LBB0_77
cli_LBB0_79:
        lea rdi, [cli_L_str_12]
        jmp cli_LBB0_82
cli_LBB0_80:
        lea rdi, [cli_L_str_13]
        jmp cli_LBB0_82
cli_LBB0_81:
        lea rdi, [cli_L_str_14]
cli_LBB0_82:
        call print
        push 1
        pop rbx
cli_LBB0_83:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_84:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_85:
        lea rdi, [cli_L_str_16]
        call print
        push 1
        pop rbx
        jmp cli_LBB0_91
cli_LBB0_86:
        lea r13, [cli_L_str_17]
        jmp cli_LBB0_89
cli_LBB0_87:
        test r15, r15
        je cli_LBB0_92
        lea r13, [cli_L_str_18]
cli_LBB0_89:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r13
        call print
        lea rdi, [cli_L_str_23]
        call print
        push 1
        pop rbx
cli_LBB0_90:
        mov r12, qword[rbp - 72]
        mov r15, qword[rbp - 48]
cli_LBB0_91:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp cli_LBB0_83
cli_LBB0_92:
        xor ebx, ebx
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_94
        lea rdi, [cli_L_str_24]
        call print
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [cli_L_str_23]
        call print
        jmp cli_LBB0_90
cli_LBB0_94:
        lea r13, [cli_L_str_22]
        jmp cli_LBB0_89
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
        lea rdi, [cli_L_str_15]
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
        db 85,84,70,45,56,0
cli_L_str_1:
        db 45,108,0
cli_L_str_2:
        db 45,45,104,101,108,112,0
cli_L_str_3:
        db 45,99,0
cli_L_str_4:
        db 45,102,0
cli_L_str_5:
        db 45,116,0
cli_L_str_6:
        db 45,111,0
cli_L_str_7:
        db 47,76,73,66,47,73,67,79,78,86,46,75,54,52,0
cli_L_str_8:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,73,67,79,78,86,46,75,54,52,10,0
cli_L_str_9:
        db 105,99,111,110,118,95,111,112,101,110,0
cli_L_str_10:
        db 105,99,111,110,118,0
cli_L_str_11:
        db 105,99,111,110,118,95,115,116,114,105,99,116,0
cli_L_str_12:
        db 73,67,79,78,86,32,101,120,112,111,114,116,115,32,109,105,115,115,105,110,103,10,0
cli_L_str_13:
        db 85,110,107,110,111,119,110,32,99,104,97,114,97,99,116,101,114,32,115,101,116,10,0
cli_L_str_14:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,10,0
cli_L_str_15:
        db 85,115,97,103,101,58,32,105,99,111,110,118,32,91,45,99,93,32,91,45,102,32,70,82,79,77,93,32,91,45,116,32,84,79,93,32,73,78,80,85,84,32,91,45,111,93,32,79,85,84,80,85,84,10,85,84,70,45,56,32,40,100,101,102,97,117,108,116,41,44,32,85,84,70,45,49,54,76,69,44,32,67,80,56,54,54,44,32,67,80,49,50,53,49,44,32,67,80,49,50,53,50,44,32,75,79,73,56,45,82,85,44,32,75,79,73,56,45,82,44,10,73,83,79,45,56,56,53,57,45,53,44,32,73,83,79,45,56,56,53,57,45,49,46,32,85,115,101,32,45,99,32,116,111,32,100,114,111,112,32,117,110,114,101,112,114,101,115,101,110,116,97,98,108,101,32,99,104,97,114,97,99,116,101,114,115,46,10,0
cli_L_str_16:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
cli_L_str_17:
        db 82,101,97,100,32,102,97,105,108,101,100,0
cli_L_str_18:
        db 84,114,117,110,99,97,116,101,100,32,105,110,112,117,116,0
cli_L_str_19:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
cli_L_str_20:
        db 85,110,114,101,112,114,101,115,101,110,116,97,98,108,101,32,99,104,97,114,97,99,116,101,114,0
cli_L_str_21:
        db 73,110,118,97,108,105,100,32,105,110,112,117,116,0
cli_L_str_22:
        db 67,111,109,109,105,116,32,102,97,105,108,101,100,0
cli_L_str_23:
        db 10,0
cli_L_str_24:
        db 83,97,118,101,100,32,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
        align 16
input:
        rb 4096
        align 16
output:
        rb 4096
end virtual
