; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2168
        test rdi, rdi
        je cli_LBB0_24
        xor r15d, r15d
        lea rax, [arguments]
        lea rbx, [paths]
        xor ecx, ecx
cli_LBB0_2:
        mov sil, byte[rdi]
        test sil, sil
        je cli_LBB0_23
        lea rdx, [rax + rcx]
        jmp cli_LBB0_5
cli_LBB0_4:
        mov sil, byte[rdi + 1]
        inc rdi
cli_LBB0_5:
        cmp sil, 9
        je cli_LBB0_4
        movzx r8d, sil
        cmp r8d, 32
        je cli_LBB0_4
        test r8d, r8d
        je cli_LBB0_23
        xor r9d, r9d
        mov r8, rcx
cli_LBB0_9:
        test sil, sil
        je cli_LBB0_20
        test r9d, r9d
        je cli_LBB0_12
        cmp sil, 34
        jne cli_LBB0_15
        jmp cli_LBB0_18
cli_LBB0_12:
        cmp sil, 34
        je cli_LBB0_18
        movzx r10d, sil
        cmp r10d, 9
        je cli_LBB0_20
        cmp r10d, 32
        je cli_LBB0_20
cli_LBB0_15:
        cmp sil, 32
        jb cli_LBB0_24
        cmp r8, 4094
        jg cli_LBB0_24
        mov byte[r8 + rax], sil
        inc r8
        jmp cli_LBB0_19
cli_LBB0_18:
        xor r9d, 1
cli_LBB0_19:
        mov sil, byte[rdi + 1]
        inc rdi
        jmp cli_LBB0_9
cli_LBB0_20:
        test r9d, r9d
        jne cli_LBB0_24
        cmp r8, rcx
        je cli_LBB0_24
        mov byte[r8 + rax], 0
        inc r8
        mov qword[rbx + 8*r15], rdx
        inc r15
        mov rcx, r8
        jmp cli_LBB0_2
cli_LBB0_23:
        lea eax, [r15 - 5]
        cmp eax, -4
        ja cli_LBB0_27
cli_LBB0_24:
        call usage
cli_LBB0_25:
        push 1
        pop rax
cli_LBB0_26:
        add rsp, 2168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cli_LBB0_27:
        lea rdx, [cli_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 64], rax
        test rax, rax
        js cli_LBB0_34
        mov r14, qword[paths]
        mov r12, qword[paths+8]
        lea rsi, [cli_L_str_4]
        mov rdi, r14
        call same
        cmp r15d, 4
        setb cl
        and cl, al
        cmp cl, 1
        jne cli_LBB0_35
        mov qword[rbp - 72], r12
        lea rcx, [cli_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rbx, qword[rbp - 64]
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        push -1
        pop r13
        test rax, rax
        jle cli_LBB0_53
        mov r12, rax
        lea rcx, [cli_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_53
        mov r14, rax
        lea rcx, [cli_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_53
        cmp r15d, 3
        mov qword[rbp - 56], rax
        jne cli_LBB0_44
        mov rsi, qword[paths+16]
        jmp cli_LBB0_45
cli_LBB0_34:
        lea rdi, [cli_L_str_1]
        call print
        jmp cli_LBB0_25
cli_LBB0_35:
        lea rsi, [cli_L_str_13]
        mov rdi, r14
        call same
        cmp r15d, 2
        jne cli_LBB0_40
        test eax, eax
        je cli_LBB0_40
        lea rcx, [cli_L_str_14]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rbx, qword[rbp - 64]
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        push -1
        pop r13
        test rax, rax
        jle cli_LBB0_53
        mov rdi, r12
        call rax
        test rax, rax
        js cli_LBB0_53
        mov rdi, rax
        call number
        lea rdi, [cli_L_str_15]
        call print
        xor r13d, r13d
        jmp cli_LBB0_53
cli_LBB0_40:
        mov qword[rbp - 72], r12
        lea rsi, [cli_L_str_16]
        mov rdi, r14
        call same
        mov r13d, eax
        lea rsi, [cli_L_str_17]
        mov rdi, r14
        call same
        mov dword[rbp - 56], eax
        lea rsi, [cli_L_str_18]
        mov rdi, r14
        call same
        mov dword[rbp - 48], eax
        lea rsi, [cli_L_str_19]
        mov rdi, r14
        call same
        mov r12d, eax
        lea rsi, [cli_L_str_20]
        mov rdi, r14
        call same
        and qword[rbp - 96], 0
        mov r14d, eax
        mov rax, 9223372036854775807
        mov qword[rbp - 88], rax
        cmp r15d, 3
        jb cli_LBB0_43
        mov eax, r13d
        or eax, dword[rbp - 56]
        setne dl
        mov ecx, dword[rbp - 48]
        or ecx, r12d
        or ecx, eax
        or ecx, r14d
        je cli_LBB0_43
        xor eax, eax
        mov ecx, r14d
        or ecx, r13d
        sete al
        cmp r15d, 4
        cmovne eax, r14d
        test al, al
        je cli_LBB0_57
cli_LBB0_43:
        call usage
        push 1
        pop r13
        jmp cli_LBB0_52
cli_LBB0_44:
        lea rsi, [cli_L_str_8]
cli_LBB0_45:
        push 63
        pop rdx
        mov rdi, qword[rbp - 72]
        call r12
        test rax, rax
        je cli_LBB0_56
        mov r12, rax
        mov r13, rax
        add r13, 40
        lea r15, [cli_L_str_10]
        lea rbx, [cli_L_str_12]
cli_LBB0_47:
        mov rdi, r13
        call print
        mov rdi, r15
        call print
        test byte[r12], 16
        jne cli_LBB0_49
        mov rdi, qword[r12 + 32]
        call number
        jmp cli_LBB0_50
cli_LBB0_49:
        lea rdi, [cli_L_str_11]
        call print
cli_LBB0_50:
        mov rdi, rbx
        call print
        mov rdi, r12
        call r14
        test rax, rax
        jne cli_LBB0_47
        mov rdi, r12
        call qword[rbp - 56]
        mov r13d, eax
cli_LBB0_52:
        mov rbx, qword[rbp - 64]
cli_LBB0_53:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13d, r13d
        jns cli_LBB0_55
        lea rdi, [cli_L_str_2]
        call print
cli_LBB0_55:
        xor eax, eax
        test r13d, r13d
        setne al
        jmp cli_LBB0_26
cli_LBB0_56:
        lea rdi, [cli_L_str_9]
        call print
        push 1
        pop r13
        jmp cli_LBB0_53
cli_LBB0_57:
        test r12d, r12d
        mov byte[rbp - 41], dl
        jne cli_LBB0_59
        mov rdi, qword[paths+16]
        lea rsi, [rbp - 96]
        call parse
        test eax, eax
        je cli_LBB0_43
cli_LBB0_59:
        cmp r15d, 4
        setne al
        test r13d, r13d
        sete cl
        or cl, al
        jne cli_LBB0_61
        mov rdi, qword[paths+24]
        lea rsi, [rbp - 88]
        call parse
        test eax, eax
        je cli_LBB0_43
cli_LBB0_61:
        mov dword[rbp - 76], r13d
        push -1
        pop r13
        lea rcx, [cli_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov r15, qword[rbp - 64]
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 160], rax
        lea rcx, [cli_L_str_22]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 152], rax
        lea rcx, [cli_L_str_23]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 144], rax
        lea rcx, [cli_L_str_24]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 136], rax
        lea rcx, [cli_L_str_25]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 128], rax
        lea rcx, [cli_L_str_26]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[rbp - 120], rax
        test rax, rax
        jle cli_LBB0_52
        lea rcx, [cli_L_str_27]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov qword[rbp - 112], rax
        test rax, rax
        jle cli_LBB0_52
        lea rcx, [cli_L_str_28]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cli_LBB0_52
        mov qword[rbp - 104], rax
        xor eax, eax
        cmp dword[rbp - 48], 0
        sete al
        lea eax, [4*rax + 2]
        cmp byte[rbp - 41], 0
        push 1
        pop rsi
        cmove esi, eax
        mov rdi, qword[rbp - 72]
        call qword[rbp - 160]
        test rax, rax
        je cli_LBB0_52
        mov rdi, rax
        mov rsi, qword[rbp - 96]
        xor edx, edx
        mov eax, dword[rbp - 56]
        or eax, r12d
        setne dl
        add edx, edx
        mov r12, rdi
        call qword[rbp - 144]
        mov r15d, eax
        test eax, eax
        jne cli_LBB0_83
        cmp dword[rbp - 48], 0
        je cli_LBB0_73
        mov rdi, r12
        call qword[rbp - 104]
        mov r15d, eax
        jmp cli_LBB0_83
cli_LBB0_73:
        cmp byte[rbp - 41], 0
        je cli_LBB0_82
        mov r14, qword[rbp - 88]
        push -1
        pop r15
cli_LBB0_75:
        test r14, r14
        je cli_LBB0_88
        mov eax, 2048
        cmp r14, rax
        mov edx, 2048
        cmovl rdx, r14
        mov rdi, r12
        lea rsi, [rbp - 2208]
        call qword[rbp - 120]
        test rax, rax
        js cli_LBB0_83
        je cli_LBB0_88
        mov rbx, rax
        xor r13d, r13d
cli_LBB0_79:
        mov rsi, rbx
        sub rsi, r13
        jle cli_LBB0_81
        lea rdi, [1*r13 - 2208]
        add rdi, rbp
        call console_out
        add r13, rax
        test rax, rax
        jg cli_LBB0_79
        jmp cli_LBB0_83
cli_LBB0_81:
        sub r14, rbx
        jmp cli_LBB0_75
cli_LBB0_82:
        mov eax, r14d
        mov rbx, qword[rbx + 8*rax + 16]
        mov rdi, rbx
        call length
        mov r14d, eax
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call qword[rbp - 112]
        xor r15d, r15d
        cmp rax, r14
        setne r15b
        neg r15d
cli_LBB0_83:
        mov eax, dword[rbp - 76]
        or eax, r15d
        or eax, dword[rbp - 56]
        jne cli_LBB0_87
        mov rdi, r12
        call qword[rbp - 136]
        mov rbx, rax
        mov rdi, r12
        call qword[rbp - 128]
        mov r14d, eax
        test rbx, rbx
        sets al
        test r14d, r14d
        sets cl
        or cl, al
        je cli_LBB0_86
        push -1
        pop r15
        jmp cli_LBB0_87
cli_LBB0_86:
        lea rdi, [cli_L_str_29]
        call print
        mov rdi, rbx
        call number
        test r14d, r14d
        lea rax, [cli_L_str_12]
        lea rdi, [cli_L_str_30]
        cmove rdi, rax
        call print
        xor r15d, r15d
cli_LBB0_87:
        mov rdi, r12
        call qword[rbp - 152]
        xor r13d, r13d
        neg eax
        sbb r13d, r13d
        or r13d, r15d
        jmp cli_LBB0_52
cli_LBB0_88:
        lea rdi, [cli_L_str_12]
        call print
        xor r15d, r15d
        jmp cli_LBB0_83
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [cli_L_str_3]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
cli_LBB2_1:
        test r14, r14
        je cli_LBB2_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg cli_LBB2_1
cli_LBB2_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cli_LBB3_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne cli_LBB3_1
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
cli_LBB4_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cli_LBB4_4
        cmp cl, dl
        jne cli_LBB4_4
        inc rax
        jmp cli_LBB4_1
cli_LBB4_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rcx, rdi
        lea rdi, [rbp - 12]
        mov byte[rdi], 0
        push 10
        pop rsi
cli_LBB5_1:
        mov rax, rcx
        xor edx, edx
        div rsi
        or dl, 48
        mov byte[rdi - 1], dl
        dec rdi
        cmp rcx, 9
        mov rcx, rax
        ja cli_LBB5_1
        call print
        add rsp, 32
        pop rbp
        ret
parse:
        mov al, byte[rdi]
        test al, al
        je cli_LBB6_1
        push rbp
        mov rbp, rsp
        inc rdi
        xor r8d, r8d
        mov r9, 9223372036854775806
        push 10
        pop r10
cli_LBB6_5:
        test al, al
        je cli_LBB6_8
        movsx eax, al
        add eax, -48
        cmp eax, 9
        ja cli_LBB6_7
        mov r11d, eax
        mov rax, r11
        xor rax, r9
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r8, rax
        jg cli_LBB6_10
        imul r8, r8, 10
        add r8, r11
        mov al, byte[rdi]
        inc rdi
        jmp cli_LBB6_5
cli_LBB6_1:
        xor ecx, ecx
        jmp cli_LBB6_2
cli_LBB6_8:
        mov qword[rsi], r8
        push 1
        pop rcx
        jmp cli_LBB6_10
cli_LBB6_7:
        xor ecx, ecx
cli_LBB6_10:
        pop rbp
cli_LBB6_2:
        mov eax, ecx
        ret
cli_L_str:
        db 47,76,73,66,47,76,73,66,73,79,46,75,54,52,0
cli_L_str_1:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,76,73,66,73,79,46,75,54,52,10,0
cli_L_str_2:
        db 70,105,108,101,32,111,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,10,0
cli_L_str_3:
        db 102,105,108,101,105,111,32,108,105,115,116,32,68,73,82,32,91,77,65,83,75,93,32,32,32,32,32,32,32,32,42,32,63,32,91,97,45,122,93,32,91,94,97,98,99,93,10,102,105,108,101,105,111,32,115,105,122,101,32,70,73,76,69,10,102,105,108,101,105,111,32,114,101,97,100,32,70,73,76,69,32,79,70,70,83,69,84,32,91,66,89,84,69,83,93,10,102,105,108,101,105,111,32,116,97,105,108,32,70,73,76,69,32,66,89,84,69,83,10,102,105,108,101,105,111,32,112,117,116,32,70,73,76,69,32,79,70,70,83,69,84,32,84,69,88,84,32,32,32,119,114,105,116,101,32,105,110,32,112,108,97,99,101,44,32,99,114,101,97,116,101,32,105,102,32,97,98,115,101,110,116,10,102,105,108,101,105,111,32,97,112,112,101,110,100,32,70,73,76,69,32,84,69,88,84,10,102,105,108,101,105,111,32,99,117,116,32,70,73,76,69,32,83,73,90,69,32,32,32,32,32,32,32,32,32,32,114,101,115,105,122,101,32,116,111,32,101,120,97,99,116,32,98,121,116,101,32,108,101,110,103,116,104,10,0
cli_L_str_4:
        db 108,105,115,116,0
cli_L_str_5:
        db 102,105,108,101,95,102,105,110,100,95,102,105,114,115,116,0
cli_L_str_6:
        db 102,105,108,101,95,102,105,110,100,95,110,101,120,116,0
cli_L_str_7:
        db 102,105,108,101,95,102,105,110,100,95,99,108,111,115,101,0
cli_L_str_8:
        db 42,0
cli_L_str_9:
        db 78,111,32,109,97,116,99,104,105,110,103,32,101,110,116,114,105,101,115,10,0
cli_L_str_10:
        db 32,32,0
cli_L_str_11:
        db 60,68,73,82,62,0
cli_L_str_12:
        db 10,0
cli_L_str_13:
        db 115,105,122,101,0
cli_L_str_14:
        db 102,105,108,101,95,115,105,122,101,0
cli_L_str_15:
        db 32,98,121,116,101,115,10,0
cli_L_str_16:
        db 114,101,97,100,0
cli_L_str_17:
        db 116,97,105,108,0
cli_L_str_18:
        db 99,117,116,0
cli_L_str_19:
        db 97,112,112,101,110,100,0
cli_L_str_20:
        db 112,117,116,0
cli_L_str_21:
        db 102,105,108,101,95,111,112,101,110,0
cli_L_str_22:
        db 102,105,108,101,95,99,108,111,115,101,0
cli_L_str_23:
        db 102,105,108,101,95,115,101,101,107,0
cli_L_str_24:
        db 102,105,108,101,95,116,101,108,108,0
cli_L_str_25:
        db 102,105,108,101,95,105,115,101,111,102,0
cli_L_str_26:
        db 102,105,108,101,95,114,101,97,100,0
cli_L_str_27:
        db 102,105,108,101,95,119,114,105,116,101,0
cli_L_str_28:
        db 102,105,108,101,95,116,114,117,110,99,97,116,101,0
cli_L_str_29:
        db 80,111,115,105,116,105,111,110,32,0
cli_L_str_30:
        db 32,69,79,70,10,0
virtual at tool_bss
        align 16
arguments:
        rb 4096
        align 16
paths:
        rb 16384
end virtual
