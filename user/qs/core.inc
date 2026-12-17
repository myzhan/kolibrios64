; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdi, rdi
        je cli_LBB0_30
        push 1
        pop rbx
        xor eax, eax
        lea rcx, [arguments]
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
        jb cli_LBB0_49
        cmp r10, 4094
        jg cli_LBB0_49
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
        jne cli_LBB0_49
        cmp r10, rsi
        je cli_LBB0_49
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp cli_LBB0_2
cli_LBB0_23:
        test eax, eax
        je cli_LBB0_31
        cmp eax, 3
        je cli_LBB0_31
        cmp eax, 1
        jne cli_LBB0_49
        mov rax, qword[paths]
        xor ecx, ecx
        lea rdx, [cli_L_str]
cli_LBB0_27:
        mov sil, byte[rax + rcx]
        mov dil, byte[rcx + rdx]
        test sil, sil
        je cli_LBB0_47
        cmp sil, dil
        jne cli_LBB0_47
        inc rcx
        jmp cli_LBB0_27
cli_LBB0_30:
        lea rax, [cli_L_str_1]
        xor r15d, r15d
        jmp cli_LBB0_34
cli_LBB0_31:
        test eax, eax
        setne r15b
        je cli_LBB0_33
        mov rax, qword[paths]
        jmp cli_LBB0_34
cli_LBB0_33:
        lea rax, [cli_L_str_1]
cli_LBB0_34:
        mov word[rbp - 45], 29553
        mov cl, byte[rax]
        mov byte[rbp - 43], cl
        mov cl, byte[rax + 1]
        mov byte[rbp - 42], cl
        mov byte[rbp - 41], 0
        movzx ecx, byte[rax + 1]
        mov dl, byte[rax]
        test ecx, ecx
        je cli_LBB0_39
        cmp dl, 117
        jne cli_LBB0_45
        cmp byte[rax + 2], 0
        jne cli_LBB0_45
        mov eax, ecx
        or eax, 2
        cmp eax, 102
        je cli_LBB0_45
        mov edx, ecx
cli_LBB0_39:
        cmp dl, 99
        je cli_LBB0_51
        movzx eax, dl
        cmp eax, 100
        je cli_LBB0_50
        push 4
        pop r13
        cmp eax, 102
        je cli_LBB0_53
        cmp eax, 105
        je cli_LBB0_53
        cmp eax, 115
        jne cli_LBB0_45
        push 2
        jmp cli_LBB0_52
cli_LBB0_45:
        call help
cli_LBB0_46:
        push 1
        pop rbx
        jmp cli_LBB0_90
cli_LBB0_47:
        cmp sil, dil
        jne cli_LBB0_49
        call help
        xor ebx, ebx
        jmp cli_LBB0_90
cli_LBB0_49:
        call help
        jmp cli_LBB0_90
cli_LBB0_50:
        push 8
        jmp cli_LBB0_52
cli_LBB0_51:
        push 1
cli_LBB0_52:
        pop r13
cli_LBB0_53:
        lea rdx, [cli_L_str_2]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_60
        mov r14, rax
        push 10
        pop rdi
        push 29
        pop rsi
        lea rcx, [rbp - 45]
        mov rdx, rax
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        jle cli_LBB0_61
        mov r12, rax
        test r15b, r15b
        je cli_LBB0_62
        mov rsi, qword[paths+8]
        mov r15, qword[paths+16]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_70
        mov qword[rbp - 80], r15
        push 7
        pop rdi
        push 2
        pop rcx
        mov r15, rax
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 67108864
        ja cli_LBB0_59
        push 7
        pop rdi
        mov rsi, r15
        mov qword[rbp - 64], rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, qword[rbp - 64]
        test rax, rax
        je cli_LBB0_71
cli_LBB0_59:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [cli_L_str_10]
        jmp cli_LBB0_89
cli_LBB0_60:
        lea rdi, [cli_L_str_3]
        call print
        jmp cli_LBB0_46
cli_LBB0_61:
        lea rdi, [cli_L_str_4]
        jmp cli_LBB0_89
cli_LBB0_62:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 80000
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_83
        mov r15, rax
        xor r13d, r13d
        call ticks
        mov ecx, eax
        mov esi, 10000
cli_LBB0_64:
        cmp r13, 20000
        je cli_LBB0_66
        imul ecx, ecx, 1664525
        add ecx, 1013904223
        mov eax, ecx
        shr eax, 8
        xor edx, edx
        div esi
        mov dword[r15 + 4*r13], edx
        inc r13
        jmp cli_LBB0_64
cli_LBB0_66:
        mov rdi, r15
        call sample
        mov rdi, r15
        mov esi, 20000
        call r12
        mov rdi, r15
        call sample
        push 1
        pop rcx
        lea rdi, [cli_L_str_8]
        lea rax, [cli_L_str_7]
cli_LBB0_67:
        cmp rcx, 20000
        je cli_LBB0_88
        mov edx, dword[r15 + 4*rcx]
        cmp edx, dword[r15 + 4*rcx - 4]
        lea rcx, [rcx + 1]
        jge cli_LBB0_67
        mov rdi, rax
        jmp cli_LBB0_89
cli_LBB0_70:
        lea rdi, [cli_L_str_9]
        jmp cli_LBB0_89
cli_LBB0_71:
        mov qword[rbp - 56], r15
        lea eax, [r13 + 134217727]
        test eax, edx
        je cli_LBB0_73
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [cli_L_str_11]
        jmp cli_LBB0_89
cli_LBB0_73:
        cmp rdx, 1
        adc rdx, 0
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 72], rax
        test rax, rax
        jle cli_LBB0_82
        xor ecx, ecx
        mov rsi, qword[rbp - 56]
cli_LBB0_75:
        mov r15, rcx
        mov rcx, qword[rbp - 64]
        sub rcx, r15
        jle cli_LBB0_77
        mov rax, qword[rbp - 72]
        lea rdx, [rax + r15]
        push 5
        pop rdi
        mov rsi, qword[rbp - 56]
        xor r8d, r8d
        call native_call
        mov rsi, qword[rbp - 56]
        lea rcx, [rax + r15]
        test rax, rax
        jg cli_LBB0_75
cli_LBB0_77:
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[rbp - 64]
        cmp rsi, r15
        jne cli_LBB0_84
        bsf ecx, r13d
        shr rsi, cl
        mov rdi, qword[rbp - 72]
        call r12
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, qword[rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_85
        xor r15d, r15d
        mov r12d, 32768
cli_LBB0_80:
        mov r13, qword[rbp - 64]
        sub r13, r15
        jle cli_LBB0_86
        cmp r13, r12
        cmovge r13, r12
        mov rax, qword[rbp - 72]
        lea rdx, [rax + r15]
        push 11
        pop rdi
        push 7
        pop rsi
        mov rcx, r13
        xor r8d, r8d
        call native_call
        add r15, r13
        test rax, rax
        jns cli_LBB0_80
        jmp cli_LBB0_91
cli_LBB0_82:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_83:
        lea rdi, [cli_L_str_6]
        jmp cli_LBB0_89
cli_LBB0_84:
        lea rdi, [cli_L_str_12]
        jmp cli_LBB0_89
cli_LBB0_85:
        lea rdi, [cli_L_str_13]
        jmp cli_LBB0_89
cli_LBB0_86:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cli_LBB0_91
        lea rdi, [cli_L_str_15]
        call print
        mov rdi, qword[rbp - 80]
        call print
        lea rdi, [cli_L_str_16]
cli_LBB0_88:
        xor ebx, ebx
cli_LBB0_89:
        call print
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cli_LBB0_90:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_91:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [cli_L_str_14]
        jmp cli_LBB0_89
help:
        push rbp
        mov rbp, rsp
        lea rdi, [cli_L_str_5]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
cli_LBB2_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne cli_LBB2_1
        jmp cli_LBB2_2
cli_LBB2_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle cli_LBB2_4
cli_LBB2_2:
        test r14, r14
        jne cli_LBB2_3
cli_LBB2_4:
        pop rbx
        pop r14
        pop rbp
        ret
sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        lea r15, [rbp - 144]
        xor r12d, r12d
        lea r14, [rbp - 64]
        xor r13d, r13d
cli_LBB3_1:
        cmp r13d, 5
        je cli_LBB3_4
        cmp r13d, 10
        je cli_LBB3_3
        jmp cli_LBB3_5
cli_LBB3_4:
        mov dword[r15], 774778400
        add r15, 4
cli_LBB3_5:
        lea eax, [r13 + 19990]
        cmp r13d, 5
        cmovb eax, r13d
        mov esi, dword[rbx + 4*rax]
        mov rdi, r14
        call number
        sub eax, r14d
        mov ecx, eax
cli_LBB3_6:
        cmp ecx, 7
        jge cli_LBB3_7
        mov byte[r15], 32
        inc r15
        inc ecx
        jmp cli_LBB3_6
cli_LBB3_7:
        test eax, eax
        cmovle eax, r12d
        xor ecx, ecx
cli_LBB3_8:
        cmp rax, rcx
        je cli_LBB3_9
        mov dl, byte[rbp + rcx - 64]
        mov byte[r15 + rcx], dl
        inc rcx
        jmp cli_LBB3_8
cli_LBB3_9:
        inc r13d
        add r15, rcx
        jmp cli_LBB3_1
cli_LBB3_3:
        mov word[r15], 10
        lea rdi, [rbp - 144]
        call print
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb cli_LBB4_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call number
        mov rdi, rax
cli_LBB4_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
cli_L_str:
        db 45,45,104,101,108,112,0
cli_L_str_1:
        db 105,0
cli_L_str_2:
        db 47,76,73,66,47,81,83,46,75,54,52,0
cli_L_str_3:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,81,83,46,75,54,52,10,0
cli_L_str_4:
        db 67,97,110,110,111,116,32,114,101,115,111,108,118,101,32,115,111,114,116,32,102,117,110,99,116,105,111,110,10,0
cli_L_str_5:
        db 113,115,32,91,84,89,80,69,32,73,78,80,85,84,32,79,85,84,80,85,84,93,32,32,32,83,111,114,116,32,108,105,116,116,108,101,45,101,110,100,105,97,110,32,98,105,110,97,114,121,32,110,117,109,98,101,114,115,10,105,47,115,47,99,58,32,115,105,103,110,101,100,32,51,50,47,49,54,47,56,45,98,105,116,32,32,32,117,105,47,117,115,47,117,99,58,32,117,110,115,105,103,110,101,100,32,51,50,47,49,54,47,56,45,98,105,116,10,102,47,100,58,32,102,108,111,97,116,47,100,111,117,98,108,101,44,32,78,97,78,115,32,108,97,115,116,46,32,78,111,32,97,114,103,117,109,101,110,116,115,58,32,114,117,110,32,116,104,101,32,81,83,32,101,120,97,109,112,108,101,46,10,0
cli_L_str_6:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,10,0
cli_L_str_7:
        db 83,111,114,116,32,102,97,105,108,101,100,10,0
cli_L_str_8:
        db 83,111,114,116,101,100,32,50,48,48,48,48,32,105,110,116,101,103,101,114,115,10,0
cli_L_str_9:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,10,0
cli_L_str_10:
        db 69,120,112,101,99,116,101,100,32,97,32,102,105,108,101,32,111,102,32,97,116,32,109,111,115,116,32,54,52,32,77,105,66,10,0
cli_L_str_11:
        db 73,110,99,111,109,112,108,101,116,101,32,101,108,101,109,101,110,116,10,0
cli_L_str_12:
        db 82,101,97,100,32,102,97,105,108,101,100,10,0
cli_L_str_13:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
cli_L_str_14:
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
cli_L_str_15:
        db 83,97,118,101,100,32,0
cli_L_str_16:
        db 10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
