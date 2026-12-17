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
        xor r14d, r14d
        mov r12d, 0
        test rdi, rdi
        je cli_LBB0_24
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop r12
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
        mov r12d, eax
cli_LBB0_24:
        test r12d, r12d
        mov eax, 0
        mov qword[rbp - 64], rax
        cmovle r12d, r14d
        shl r12, 3
        lea rbx, [paths]
        lea r14, [cli_L_str]
        xor r15d, r15d
        mov qword[rbp - 56], 0
        mov qword[rbp - 72], 0
        mov dword[rbp - 48], 0
cli_LBB0_25:
        cmp r12, r15
        je cli_LBB0_47
        mov r13, qword[r15 + rbx]
        mov rdi, r13
        mov rsi, r14
        call same
        test eax, eax
        jne cli_LBB0_51
        mov rdi, r13
        lea rsi, [cli_L_str_1]
        call same
        test eax, eax
        je cli_LBB0_29
        push 1
        pop rax
        mov qword[rbp - 64], rax
        jmp cli_LBB0_46
cli_LBB0_29:
        mov rdi, r13
        lea rsi, [cli_L_str_2]
        call same
        test eax, eax
        je cli_LBB0_31
        mov dword[rbp - 48], 0
        jmp cli_LBB0_46
cli_LBB0_31:
        mov rdi, r13
        lea rsi, [cli_L_str_3]
        call same
        test eax, eax
        je cli_LBB0_34
        push 2
        jmp cli_LBB0_33
cli_LBB0_34:
        mov rdi, r13
        lea rsi, [cli_L_str_4]
        call same
        test eax, eax
        je cli_LBB0_36
        push 4
        jmp cli_LBB0_33
cli_LBB0_36:
        mov rdi, r13
        lea rsi, [cli_L_str_5]
        call same
        test eax, eax
        je cli_LBB0_38
        push 6
        jmp cli_LBB0_33
cli_LBB0_38:
        mov rdi, r13
        lea rsi, [cli_L_str_6]
        call same
        test eax, eax
        je cli_LBB0_40
        push 10
        jmp cli_LBB0_33
cli_LBB0_40:
        mov rdi, r13
        lea rsi, [cli_L_str_7]
        call same
        test eax, eax
        je cli_LBB0_42
        push 12
cli_LBB0_33:
        pop rax
        mov dword[rbp - 48], eax
cli_LBB0_46:
        add r15, 8
        jmp cli_LBB0_25
cli_LBB0_42:
        cmp byte[r13], 45
        je cli_LBB0_52
        cmp qword[rbp - 72], 0
        je cli_LBB0_45
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r13
        je cli_LBB0_46
        jmp cli_LBB0_52
cli_LBB0_45:
        mov qword[rbp - 72], r13
        jmp cli_LBB0_46
cli_LBB0_47:
        mov r12, qword[rbp - 72]
        test r12, r12
        je cli_LBB0_52
        lea rdx, [cli_L_str_8]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_54
        mov rbx, rax
        lea rcx, [cli_L_str_10]
        push 10
        pop r14
        push 29
        pop r15
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov r13, rax
        lea rcx, [cli_L_str_11]
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test r13, r13
        setle al
        test r14, r14
        setle cl
        or cl, al
        cmp cl, 1
        jne cli_LBB0_55
        lea rdi, [cli_L_str_12]
        call print
        push 1
        pop r15
        jmp cli_LBB0_65
cli_LBB0_51:
        call help
        xor r15d, r15d
        jmp cli_LBB0_66
cli_LBB0_52:
        call help
        jmp cli_LBB0_53
cli_LBB0_54:
        lea rdi, [cli_L_str_9]
        call print
cli_LBB0_53:
        push 1
        pop r15
        jmp cli_LBB0_66
cli_LBB0_55:
        push 1
        pop r15
        mov edi, r15d
        call r13
        lea rsi, [rbp - 112]
        mov rdi, r12
        xor edx, edx
        call read_folder
        test rax, rax
        js cli_LBB0_62
        mov r13d, dword[rbp - 104]
        imul rdx, r13, 304
        add rdx, 32
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_63
        mov rdi, r12
        mov rsi, rax
        mov edx, r13d
        mov r12, rax
        call read_folder
        lea rdi, [cli_L_str_16]
        test rax, rax
        js cli_LBB0_64
        cmp dword[r12 + 4], r13d
        jne cli_LBB0_64
        mov rax, r12
        cmp dword[r12 + 8], r13d
        jne cli_LBB0_64
        mov edx, dword[rbp - 48]
        add edx, dword[rbp - 64]
        lea r12, [rax + 32]
        mov rdi, r12
        mov esi, r13d
        mov qword[rbp - 64], rax
        call r14
        test eax, eax
        je cli_LBB0_67
        lea rdi, [cli_L_str_17]
        jmp cli_LBB0_64
cli_LBB0_62:
        lea rdi, [cli_L_str_14]
        jmp cli_LBB0_64
cli_LBB0_63:
        lea rdi, [cli_L_str_15]
cli_LBB0_64:
        call print
cli_LBB0_65:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_66:
        mov eax, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_67:
        mov qword[rbp - 48], rbx
        xor eax, eax
        mov r14, qword[rbp - 64]
        mov rbx, r14
        mov rdx, qword[rbp - 56]
cli_LBB0_68:
        cmp rax, r13
        je cli_LBB0_75
        imul ecx, eax, 304
        lea r8, [r12 + rcx]
        add r8, 40
        mov cl, byte[r8 - 40]
cli_LBB0_70:
        mov sil, byte[r8]
        test sil, sil
        je cli_LBB0_72
        inc r8
        mov byte[rbx], sil
        inc rbx
        jmp cli_LBB0_70
cli_LBB0_72:
        test cl, 16
        je cli_LBB0_74
        mov byte[rbx], 47
        inc rbx
cli_LBB0_74:
        mov byte[rbx], 10
        inc rbx
        inc rax
        jmp cli_LBB0_68
cli_LBB0_75:
        sub rbx, r14
        test rdx, rdx
        je cli_LBB0_80
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_83
        push 7
        pop r13
cli_LBB0_78:
        test rbx, rbx
        je cli_LBB0_84
        mov eax, 32768
        cmp rbx, rax
        cmovl rax, rbx
        movsxd r12, eax
        push 11
        pop rdi
        mov rsi, r13
        mov rdx, r14
        mov rcx, r12
        xor r8d, r8d
        call native_call
        add r14, r12
        sub rbx, r12
        test rax, rax
        jns cli_LBB0_78
        jmp cli_LBB0_86
cli_LBB0_80:
        push 1
        pop r15
cli_LBB0_81:
        test rbx, rbx
        je cli_LBB0_88
        mov rdi, r14
        mov rsi, rbx
        call console_out
        add r14, rax
        sub rbx, rax
        test rax, rax
        jg cli_LBB0_81
        jmp cli_LBB0_89
cli_LBB0_83:
        lea rdi, [cli_L_str_18]
        jmp cli_LBB0_87
cli_LBB0_84:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_86
        lea rdi, [cli_L_str_20]
        call print
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [cli_L_str_21]
        xor r15d, r15d
        jmp cli_LBB0_87
cli_LBB0_86:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [cli_L_str_19]
cli_LBB0_87:
        mov rbx, qword[rbp - 48]
        jmp cli_LBB0_64
cli_LBB0_88:
        xor r15d, r15d
cli_LBB0_89:
        mov rbx, qword[rbp - 48]
        jmp cli_LBB0_65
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
        lea rdi, [cli_L_str_13]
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
        db 45,45,104,101,108,112,0
cli_L_str_1:
        db 45,114,0
cli_L_str_2:
        db 45,110,0
cli_L_str_3:
        db 45,101,0
cli_L_str_4:
        db 45,109,0
cli_L_str_5:
        db 45,115,0
cli_L_str_6:
        db 45,99,0
cli_L_str_7:
        db 45,97,0
cli_L_str_8:
        db 47,76,73,66,47,83,79,82,84,46,75,54,52,0
cli_L_str_9:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,83,79,82,84,46,75,54,52,10,0
cli_L_str_10:
        db 83,84,65,82,84,0
cli_L_str_11:
        db 83,111,114,116,68,105,114,0
cli_L_str_12:
        db 77,105,115,115,105,110,103,32,83,79,82,84,32,101,120,112,111,114,116,115,10,0
cli_L_str_13:
        db 85,115,97,103,101,58,32,115,111,114,116,100,105,114,32,91,45,114,93,32,91,45,110,124,45,101,124,45,109,124,45,115,124,45,99,124,45,97,93,32,68,73,82,69,67,84,79,82,89,32,91,76,73,83,84,46,84,88,84,93,10,78,97,109,101,44,32,101,120,116,101,110,115,105,111,110,44,32,109,111,100,105,102,105,101,100,44,32,115,105,122,101,44,32,99,114,101,97,116,101,100,32,111,114,32,97,99,99,101,115,115,101,100,46,10,76,97,114,103,101,115,116,47,110,101,119,101,115,116,32,102,105,114,115,116,46,32,45,114,32,114,101,118,101,114,115,101,115,32,111,114,100,101,114,46,32,68,105,114,101,99,116,111,114,105,101,115,32,97,108,119,97,121,115,32,102,105,114,115,116,46,10,79,117,116,112,117,116,32,110,97,109,101,115,32,117,115,101,32,67,80,56,54,54,46,32,79,109,105,116,32,76,73,83,84,46,84,88,84,32,116,111,32,112,114,105,110,116,32,116,111,32,116,104,101,32,116,101,114,109,105,110,97,108,46,10,0
cli_L_str_14:
        db 67,97,110,110,111,116,32,111,112,101,110,32,100,105,114,101,99,116,111,114,121,10,0
cli_L_str_15:
        db 68,105,114,101,99,116,111,114,121,32,116,111,111,32,108,97,114,103,101,10,0
cli_L_str_16:
        db 82,101,97,100,32,102,97,105,108,101,100,32,111,114,32,100,105,114,101,99,116,111,114,121,32,99,104,97,110,103,101,100,10,0
cli_L_str_17:
        db 67,97,110,110,111,116,32,115,111,114,116,32,114,101,99,111,114,100,115,10,0
cli_L_str_18:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,108,105,115,116,105,110,103,10,0
cli_L_str_19:
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
cli_L_str_20:
        db 83,97,118,101,100,32,0
cli_L_str_21:
        db 10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
