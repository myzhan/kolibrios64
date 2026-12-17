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
        test rdi, rdi
        je gif_LBB0_1
        xor eax, eax
        lea rcx, [arguments]
        push -1
        pop r14
        lea rdx, [paths]
        xor esi, esi
gif_LBB0_3:
        mov r9b, byte[rdi]
        test r9b, r9b
        je gif_LBB0_23
        lea r8, [rcx + rsi]
        jmp gif_LBB0_5
gif_LBB0_50:
        mov r9b, byte[rdi + 1]
        inc rdi
gif_LBB0_5:
        cmp r9b, 9
        je gif_LBB0_50
        movzx r10d, r9b
        cmp r10d, 32
        je gif_LBB0_50
        test r10d, r10d
        je gif_LBB0_23
        xor r11d, r11d
        mov r10, rsi
gif_LBB0_9:
        test r9b, r9b
        je gif_LBB0_20
        test r11d, r11d
        je gif_LBB0_11
        cmp r9b, 34
        jne gif_LBB0_14
        jmp gif_LBB0_18
gif_LBB0_11:
        cmp r9b, 34
        je gif_LBB0_18
        movzx ebx, r9b
        cmp ebx, 9
        je gif_LBB0_20
        cmp ebx, 32
        je gif_LBB0_20
gif_LBB0_14:
        cmp r9b, 32
        jb gif_LBB0_24
        cmp r10, 4094
        jg gif_LBB0_24
        mov byte[r10 + rcx], r9b
        inc r10
        jmp gif_LBB0_19
gif_LBB0_18:
        xor r11d, 1
gif_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp gif_LBB0_9
gif_LBB0_20:
        test r11d, r11d
        jne gif_LBB0_24
        cmp r10, rsi
        je gif_LBB0_24
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov rsi, r10
        jmp gif_LBB0_3
gif_LBB0_23:
        mov r14d, eax
        jmp gif_LBB0_24
gif_LBB0_1:
        xor r14d, r14d
gif_LBB0_24:
        test r14d, r14d
        setg al
        test r14b, 1
        sete cl
        test al, cl
        je gif_LBB0_25
        lea rsi, [gif_L_str_1]
        push 23
        pop rdi
        xor edx, edx
        call process_call
        test rax, rax
        jle gif_LBB0_28
        mov rbx, rax
        mov dword[rbp - 48], r14d
        lea rdx, [gif_L_str_3]
        push 29
        pop r12
        mov rdi, r12
        mov rsi, rax
        call process_call
        mov r14, rax
        lea rdx, [gif_L_str_4]
        mov rdi, r12
        mov rsi, rbx
        call process_call
        mov r13, rax
        lea rdx, [gif_L_str_5]
        mov rdi, r12
        mov rsi, rbx
        call process_call
        mov r15, rax
        lea rdx, [gif_L_str_6]
        mov rdi, r12
        mov rsi, rbx
        call process_call
        mov qword[rbp - 104], r14
        test r14, r14
        setle cl
        mov qword[rbp - 96], r13
        test r13, r13
        setle dl
        or dl, cl
        test r15, r15
        setle cl
        test rax, rax
        setle sil
        or sil, cl
        or sil, dl
        jne gif_LBB0_47
        cmp dword[r15], 65538
        jne gif_LBB0_47
        xor ecx, ecx
        lea rdx, [gif_L_str_7]
gif_LBB0_32:
        mov sil, byte[rax + rcx + 4]
        mov dil, byte[rcx + rdx]
        test sil, sil
        je gif_LBB0_35
        cmp sil, dil
        jne gif_LBB0_35
        inc rcx
        jmp gif_LBB0_32
gif_LBB0_25:
        lea rdi, [gif_L_str]
        jmp gif_LBB0_26
gif_LBB0_28:
        lea rdi, [gif_L_str_2]
gif_LBB0_26:
        call print
        push 1
        pop r12
        jmp gif_LBB0_49
gif_LBB0_35:
        cmp sil, dil
        jne gif_LBB0_47
        mov qword[rbp - 80], rbx
        mov eax, dword[rbp - 48]
        mov qword[rbp - 48], rax
        xor r14d, r14d
        xor r12d, r12d
gif_LBB0_37:
        cmp r14, qword[rbp - 48]
        jae gif_LBB0_38
        lea rax, [paths]
        mov rsi, qword[rax + 8*r14]
        mov rbx, qword[rax + 8*r14 + 8]
        push 51
        pop rdi
        xor edx, edx
        call process_call
        test rax, rax
        jle gif_LBB0_40
        mov r15, rax
        mov qword[rbp - 72], rax
        and qword[rbp - 64], 0
        and dword[rbp - 56], 0
        mov dword[rbp - 52], edx
        lea rdi, [rbp - 72]
        call qword[rbp - 104]
        test eax, eax
        jne gif_LBB0_51
        lea rdi, [rbp - 72]
        call qword[rbp - 96]
        or eax, dword[rbp - 56]
        je gif_LBB0_43
gif_LBB0_51:
        push 49
        pop rdi
        mov rsi, r15
        xor edx, edx
        call process_call
        lea rdi, [gif_L_str_10]
        push 1
        pop rax
        mov r13d, eax
gif_LBB0_45:
        call print
        jmp gif_LBB0_46
gif_LBB0_40:
        lea rdi, [gif_L_str_9]
        call print
        push 1
        pop rax
        mov r13d, eax
gif_LBB0_46:
        or r12d, r13d
        add r14, 2
        jmp gif_LBB0_37
gif_LBB0_43:
        mov rax, qword[rbp - 64]
        mov qword[rbp - 88], rax
        push 49
        pop rdi
        mov rsi, r15
        xor edx, edx
        call process_call
        lea rdi, [gif_L_str_10]
        push 1
        pop rax
        mov r13d, eax
        cmp qword[rbp - 88], 0
        je gif_LBB0_45
        mov r15, qword[rbp - 64]
        mov eax, dword[r15 + 4]
        shl rax, 4
        mov eax, dword[r15 + rax]
        mov ecx, dword[r15 + rax + 28]
        mov edx, dword[r15 + rax + 32]
        add rcx, rax
        add rdx, rcx
        mov rdi, rbx
        mov rsi, r15
        call save_output
        mov rbx, rax
        mov r13, rax
        shr r13, 63
        push 49
        pop rdi
        mov rsi, r15
        xor edx, edx
        call process_call
        test rbx, rbx
        lea rdi, [gif_L_str_12]
        lea rax, [gif_L_str_11]
        cmovs rdi, rax
        jmp gif_LBB0_45
gif_LBB0_47:
        lea rdi, [gif_L_str_8]
        call print
        push 1
        pop r12
gif_LBB0_48:
        push 25
        pop rdi
        mov rsi, rbx
        xor edx, edx
        call process_call
gif_LBB0_49:
        mov eax, r12d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gif_LBB0_38:
        mov rbx, qword[rbp - 80]
        jmp gif_LBB0_48
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
gif_LBB1_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne gif_LBB1_1
        jmp gif_LBB1_2
gif_LBB1_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle gif_LBB1_4
gif_LBB1_2:
        test r14, r14
        jne gif_LBB1_3
gif_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        ret
gif_L_str:
        db 103,105,102,50,114,97,119,32,73,78,80,85,84,46,71,73,70,32,79,85,84,80,85,84,46,82,65,87,32,91,73,78,80,85,84,46,71,73,70,32,79,85,84,80,85,84,46,82,65,87,32,46,46,46,93,10,0
gif_L_str_1:
        db 47,76,73,66,47,67,78,86,95,71,73,70,46,75,54,52,0
gif_L_str_2:
        db 67,97,110,110,111,116,32,108,111,97,100,32,67,78,86,95,71,73,70,46,75,54,52,10,0
gif_L_str_3:
        db 67,104,101,99,107,95,72,101,97,100,101,114,0
gif_L_str_4:
        db 83,84,65,82,84,0
gif_L_str_5:
        db 118,101,114,115,105,111,110,0
gif_L_str_6:
        db 65,115,115,111,99,105,97,116,105,111,110,115,0
gif_L_str_7:
        db 71,73,70,0
gif_L_str_8:
        db 73,110,118,97,108,105,100,32,67,78,86,95,71,73,70,46,75,54,52,10,0
gif_L_str_9:
        db 67,97,110,110,111,116,32,114,101,97,100,32,71,73,70,10,0
gif_L_str_10:
        db 73,110,118,97,108,105,100,32,71,73,70,32,111,114,32,105,110,115,117,102,102,105,99,105,101,110,116,32,109,101,109,111,114,121,10,0
gif_L_str_11:
        db 67,97,110,110,111,116,32,119,114,105,116,101,32,82,65,87,10,0
gif_L_str_12:
        db 67,111,110,118,101,114,116,101,100,32,71,73,70,32,116,111,32,82,65,87,10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
arguments:
        rb 4096
end virtual
