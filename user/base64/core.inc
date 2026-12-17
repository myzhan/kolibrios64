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
        xor r13d, r13d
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
        lea r12, [paths]
        lea r14, [cli_L_str]
        mov qword[rbp - 72], 0
        mov qword[rbp - 56], 0
        mov dword[rbp - 44], 0
cli_LBB0_25:
        cmp r13d, ebx
        jge cli_LBB0_42
        movsxd rax, r13d
        mov r15, qword[r12 + 8*rax]
        mov rdi, r15
        mov rsi, r14
        call same
        test eax, eax
        jne cli_LBB0_47
        mov rdi, r15
        lea rsi, [cli_L_str_1]
        call same
        test eax, eax
        jne cli_LBB0_29
        mov rdi, r15
        lea rsi, [cli_L_str_2]
        call same
        test eax, eax
        je cli_LBB0_31
cli_LBB0_29:
        push 1
        pop rax
        mov dword[rbp - 44], eax
cli_LBB0_30:
        inc r13d
        jmp cli_LBB0_25
cli_LBB0_31:
        mov rdi, r15
        lea rsi, [cli_L_str_3]
        call same
        test eax, eax
        je cli_LBB0_37
        inc r13d
        cmp r13d, ebx
        je cli_LBB0_45
        and dword[wrap], 0
        movsxd rax, r13d
        mov rax, qword[r12 + 8*rax]
        xor ecx, ecx
cli_LBB0_34:
        movzx edx, byte[rax]
        test edx, edx
        je cli_LBB0_40
        lea esi, [rdx - 58]
        cmp sil, -11
        jbe cli_LBB0_45
        imul ecx, ecx, 10
        lea esi, [rcx + rdx]
        add ecx, edx
        add ecx, -48
        mov dword[wrap], ecx
        inc rax
        cmp esi, 4145
        jge cli_LBB0_45
        jmp cli_LBB0_34
cli_LBB0_37:
        cmp byte[r15], 45
        je cli_LBB0_45
        cmp qword[rbp - 56], 0
        je cli_LBB0_41
        cmp qword[rbp - 72], 0
        mov qword[rbp - 72], r15
        jne cli_LBB0_45
        jmp cli_LBB0_30
cli_LBB0_40:
        test ecx, ecx
        sete al
        cmp ecx, 4
        setge cl
        or cl, al
        je cli_LBB0_45
        jmp cli_LBB0_30
cli_LBB0_41:
        mov qword[rbp - 56], r15
        jmp cli_LBB0_30
cli_LBB0_42:
        cmp qword[rbp - 56], 0
        je cli_LBB0_45
        cmp dword[rbp - 44], 0
        je cli_LBB0_49
        cmp dword[wrap], 0
        je cli_LBB0_49
cli_LBB0_45:
        call help
cli_LBB0_46:
        push 1
        pop rbx
        jmp cli_LBB0_48
cli_LBB0_47:
        call help
        xor ebx, ebx
cli_LBB0_48:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_49:
        lea rdx, [cli_L_str_4]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_77
        mov r15, rax
        cmp dword[rbp - 44], 0
        lea rax, [cli_L_str_6]
        lea rcx, [cli_L_str_7]
        cmovne rcx, rax
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[rbp - 104], rax
        test rax, rax
        jle cli_LBB0_78
        push 4
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_79
        mov r12, rax
        mov dword[rbp - 48], 0
        mov rdx, qword[rbp - 72]
        test rdx, rdx
        setne bl
        je cli_LBB0_54
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_95
cli_LBB0_54:
        mov qword[rbp - 64], r15
        mov eax, dword[rbp - 48]
        mov al, bl
        mov dword[rbp - 48], eax
        mov qword[rbp - 88], r12
        movsxd rax, r12d
        mov qword[rbp - 96], rax
        cmp dword[rbp - 44], 1
        push 3
        pop rax
        sbb eax, -1
        mov dword[rbp - 76], eax
        xor r14d, r14d
        lea r12, [input]
        xor r15d, r15d
cli_LBB0_55:
        movsxd rbx, r15d
        lea rdx, [r12 + rbx]
        mov ecx, 3072
        sub rcx, rbx
        push 5
        pop rdi
        mov rsi, qword[rbp - 96]
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_96
        mov r13, rax
        cmp dword[rbp - 44], 0
        mov qword[rbp - 56], r14
        je cli_LBB0_64
        lea rax, [rbx + r13]
        mov rsi, 4294983168
cli_LBB0_58:
        cmp rax, rbx
        jle cli_LBB0_65
        movzx ecx, byte[rbx + r12]
        cmp rcx, 32
        ja cli_LBB0_62
        bt rsi, rcx
        jae cli_LBB0_62
cli_LBB0_61:
        inc rbx
        jmp cli_LBB0_58
cli_LBB0_62:
        test r14d, r14d
        jne cli_LBB0_81
        movsxd rdx, r15d
        inc r15d
        mov byte[rdx + r12], cl
        jmp cli_LBB0_61
cli_LBB0_64:
        add r15d, r13d
cli_LBB0_65:
        mov r14d, r15d
        test r13, r13
        je cli_LBB0_67
        mov eax, r15d
        cdq
        idiv dword[rbp - 76]
        mov r14d, r15d
        sub r14d, edx
cli_LBB0_67:
        mov rdi, r12
        lea rsi, [output]
        mov edx, r14d
        call qword[rbp - 104]
        test eax, eax
        js cli_LBB0_81
        movsxd rbx, r14d
        cmp dword[rbp - 44], 0
        je cli_LBB0_72
        test r14d, r14d
        je cli_LBB0_72
        cmp byte[rbx + r12 - 1], 61
        jne cli_LBB0_72
        push 1
        pop rcx
        mov qword[rbp - 56], rcx
        cmp r15d, r14d
        jne cli_LBB0_81
cli_LBB0_72:
        lea rdi, [output]
        mov esi, eax
        mov edx, dword[rbp - 48]
        call write_filtered
        test r13, r13
        je cli_LBB0_103
        test eax, eax
        je cli_LBB0_103
        sub r15d, r14d
        test r15d, r15d
        mov eax, 0
        cmovg eax, r15d
        xor ecx, ecx
        mov r14, qword[rbp - 56]
cli_LBB0_75:
        cmp rax, rcx
        je cli_LBB0_55
        lea rdx, [rbx + rcx]
        mov dl, byte[r12 + rdx]
        mov byte[rcx + r12], dl
        inc rcx
        jmp cli_LBB0_75
cli_LBB0_77:
        lea rdi, [cli_L_str_5]
        call print
        jmp cli_LBB0_46
cli_LBB0_78:
        lea rdi, [cli_L_str_8]
        jmp cli_LBB0_80
cli_LBB0_79:
        lea rdi, [cli_L_str_9]
cli_LBB0_80:
        call print
        push 1
        pop rbx
        jmp cli_LBB0_102
cli_LBB0_81:
        lea r13, [cli_L_str_13]
cli_LBB0_82:
        mov r15, qword[rbp - 64]
cli_LBB0_83:
        test r13, r13
        mov r14, qword[rbp - 72]
        mov r12, qword[rbp - 88]
        jne cli_LBB0_87
        cmp dword[wrap], 0
        je cli_LBB0_87
        cmp dword[column], 0
        je cli_LBB0_87
        and dword[wrap], 0
        lea rdi, [cli_L_str_15]
        push 1
        pop rsi
        mov edx, dword[rbp - 48]
        call write_filtered
        xor r13d, r13d
        test eax, eax
        lea rax, [cli_L_str_14]
        cmove r13, rax
cli_LBB0_87:
        test r14, r14
        je cli_LBB0_91
        test r13, r13
        jne cli_LBB0_91
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns cli_LBB0_98
        lea r13, [cli_L_str_16]
        jmp cli_LBB0_93
cli_LBB0_91:
        test r13, r13
        je cli_LBB0_97
        test r14, r14
        je cli_LBB0_94
cli_LBB0_93:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_94:
        push 1
        pop rbx
        mov r14, r13
        jmp cli_LBB0_99
cli_LBB0_95:
        push 1
        pop rbx
        lea rdi, [cli_L_str_11]
        jmp cli_LBB0_100
cli_LBB0_96:
        mov r15, qword[rbp - 64]
        lea r13, [cli_L_str_12]
        jmp cli_LBB0_83
cli_LBB0_97:
        test r14, r14
        je cli_LBB0_104
cli_LBB0_98:
        lea rdi, [cli_L_str_17]
        call print
        xor ebx, ebx
cli_LBB0_99:
        mov rdi, r14
        call print
        lea rdi, [cli_L_str_15]
cli_LBB0_100:
        call print
cli_LBB0_101:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_102:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp cli_LBB0_48
cli_LBB0_103:
        xor r13d, r13d
        test eax, eax
        lea rax, [cli_L_str_14]
        cmove r13, rax
        jmp cli_LBB0_82
cli_LBB0_104:
        xor ebx, ebx
        jmp cli_LBB0_101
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
        lea rdi, [cli_L_str_10]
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
write_filtered:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop rbx
        test esi, esi
        je cli_LBB4_14
        mov r15d, esi
        mov eax, dword[wrap]
        test eax, eax
        je cli_LBB4_2
        mov r8d, dword[column]
        mov ecx, r15d
        xor esi, esi
        lea r14, [wrapped]
        xor r15d, r15d
cli_LBB4_4:
        cmp rcx, rsi
        je cli_LBB4_8
        mov r10b, byte[rdi + rsi]
        movsxd r9, r15d
        mov byte[r9 + r14], r10b
        inc r9
        inc r8d
        cmp r8d, eax
        jne cli_LBB4_7
        add r15d, 2
        mov byte[r9 + r14], 10
        xor r8d, r8d
        mov r9d, r15d
cli_LBB4_7:
        inc rsi
        mov r15d, r9d
        jmp cli_LBB4_4
cli_LBB4_8:
        mov dword[column], r8d
        jmp cli_LBB4_9
cli_LBB4_2:
        mov r14, rdi
cli_LBB4_9:
        test edx, edx
        je cli_LBB4_11
        movsxd rcx, r15d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call native_call
        xor ebx, ebx
        test rax, rax
        setns bl
        jmp cli_LBB4_14
cli_LBB4_12:
        movsxd rsi, r15d
        mov rdi, r14
        call console_out
        add r14, rax
        sub r15d, eax
        test rax, rax
        jle cli_LBB4_13
cli_LBB4_11:
        test r15d, r15d
        je cli_LBB4_14
        jmp cli_LBB4_12
cli_LBB4_13:
        xor ebx, ebx
cli_LBB4_14:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cli_L_str:
        db 45,45,104,101,108,112,0
cli_L_str_1:
        db 45,100,0
cli_L_str_2:
        db 45,45,100,101,99,111,100,101,0
cli_L_str_3:
        db 45,119,0
cli_L_str_4:
        db 47,76,73,66,47,66,65,83,69,54,52,46,75,54,52,0
cli_L_str_5:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,66,65,83,69,54,52,46,75,54,52,10,0
cli_L_str_6:
        db 98,97,115,101,54,52,95,100,101,99,111,100,101,0
cli_L_str_7:
        db 98,97,115,101,54,52,95,101,110,99,111,100,101,0
cli_L_str_8:
        db 66,65,83,69,54,52,32,101,120,112,111,114,116,32,109,105,115,115,105,110,103,10,0
cli_L_str_9:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,10,0
cli_L_str_10:
        db 85,115,97,103,101,58,32,98,97,115,101,54,52,32,91,45,100,93,32,91,45,119,32,87,73,68,84,72,93,32,73,78,80,85,84,32,91,79,85,84,80,85,84,93,10,45,100,32,100,101,99,111,100,101,115,46,32,45,119,32,119,114,97,112,115,32,101,110,99,111,100,101,100,32,108,105,110,101,115,32,97,116,32,52,46,46,52,48,57,54,32,99,111,108,117,109,110,115,32,40,48,32,100,105,115,97,98,108,101,115,41,46,10,79,109,105,116,32,79,85,84,80,85,84,32,116,111,32,119,114,105,116,101,32,116,111,32,116,104,101,32,116,101,114,109,105,110,97,108,46,10,0
cli_L_str_11:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
cli_L_str_12:
        db 82,101,97,100,32,102,97,105,108,101,100,0
cli_L_str_13:
        db 73,110,118,97,108,105,100,32,66,97,115,101,54,52,0
cli_L_str_14:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
cli_L_str_15:
        db 10,0
cli_L_str_16:
        db 67,111,109,109,105,116,32,102,97,105,108,101,100,0
cli_L_str_17:
        db 83,97,118,101,100,32,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 4
wrap:
        rb 4
        align 16
arguments:
        rb 4096
        align 16
input:
        rb 3072
        align 16
output:
        rb 4097
        align 4
column:
        rb 4
        align 16
wrapped:
        rb 5120
end virtual
